
#include "xparameters.h"
#include "xil_printf.h"
#include "xil_exception.h"
#include "xttcps.h"
#include "xscugic.h"
#include "Pulse_load_9_3_2.h"
#include "rtwtypes.h"
#include "xil_cache.h"
#include "xgpio.h"
#include "xil_io.h"
/*缓冲区空间定义*/
#define BUF_BASE_SIZE   0x08000000
#define BUF_RANG_SIZE   0x100000        // 每个缓冲区大小：1MB
#define BUF1_ADDR       (BUF_BASE_SIZE + BUF_RANG_SIZE * 0)
#define POINTS 65536

typedef struct dac8_data_s {
    uint16_t ch[2];  // 每个点有8路通道数据
} dac8_data_s;
dac8_data_s *UIFDMA_DBUF[1] __attribute__ ((__aligned__(32)));

// GPIO设备
static XGpio gpio_user_rstn;
static XGpio gpio_user_start;
static XGpio uifdma_dbuf_ctr;

/*simulink变量声明*/
extern real_T Pload_req;
extern real_T Iload_req;
extern real_T Vdcdc_out;
extern real_T Pdcdc_out;
extern real_T Pdcdc_req;
extern real_T Idcdc_req;
extern real_T DCDC_Temp;
extern real_T DCDC_xiaolu;
extern real_T ACDC_Temp;
extern real_T ACDC_xiaolu;
extern real_T G_Temp;
extern real_T G_xiaolu;
extern real_T Battery_Temp;

/* 定义 Timer0/Timer1 相关参数 */
#define TIMER0_DEVICE_ID      XPAR_XTTCPS_0_DEVICE_ID
#define TIMER0_INTR_ID        XPAR_XTTCPS_0_INTR
#define TIMER0_HZ             1          // 1s周期 (1Hz)

#define TIMER1_DEVICE_ID      XPAR_XTTCPS_1_DEVICE_ID
#define TIMER1_INTR_ID        XPAR_XTTCPS_1_INTR
#define TIMER1_HZ             10000       // 0.1ms周期 (10kHz)

#define INTC_DEVICE_ID        XPAR_SCUGIC_SINGLE_DEVICE_ID

/* TTC 实例 */
static XTtcPs TimerInst[2];
static XScuGic IntcInst;

/* Timer0/1 触发计数 */
static volatile u32 Timer0Count = 0;
static volatile u32 Timer1Count = 0;
static volatile u32 i=0,y=0;
static volatile u8 data_ready = 0;

double test_wave_step = 8192/4;
double test_wave = 0;

/*函数声明*/
void gpio_init(void);//GPIO初始化
void tran_init(void);//PS-->PL发送配置初始化
int SetupInterruptSystem(void);
int SetupTimer(u16 DeviceId, XTtcPs *TtcInst, u32 FreqHz, void (*Handler)(void*,u32), u16 IntrId);
void Timer0Handler(void *CallBackRef, u32 StatusEvent);
void Timer1Handler(void *CallBackRef, u32 StatusEvent);
void step(void);//每一步需要执行的程序
void data_copy(void);//数据复制到PS-->PL发送缓冲区
/* 主程序 */
int main(void)
{
    int Status;
    gpio_init();
    tran_init();
    Pulse_load_9_3_2_initialize();
    /*检查中断启动状态是否异常*/
    Status = SetupInterruptSystem();
    if (Status != XST_SUCCESS) {
        xil_printf("Interrupt system setup failed\r\n");
        return XST_FAILURE;
    }
    /*检查定时器0启动状态*/
    Status = SetupTimer(TIMER0_DEVICE_ID, &TimerInst[0], TIMER0_HZ, Timer0Handler, TIMER0_INTR_ID);
    if (Status != XST_SUCCESS) {
        xil_printf("Timer0 setup failed\r\n");
        return XST_FAILURE;
    }
    /*检查定时器1启动状态*/
    Status = SetupTimer(TIMER1_DEVICE_ID, &TimerInst[1], TIMER1_HZ, Timer1Handler, TIMER1_INTR_ID);
    if (Status != XST_SUCCESS) {
        xil_printf("Timer1 setup failed\r\n");
        return XST_FAILURE;
    }

    /* 启动定时器 */
    XTtcPs_Start(&TimerInst[0]);
    XTtcPs_Start(&TimerInst[1]);

    /* 空循环等待中断 */
    while (1) {
        if(data_ready) {
            data_ready = 0;
            step();
        }
    }

    return XST_SUCCESS;
}
void gpio_init(void)
{
    XGpio_Initialize(&gpio_user_rstn, XPAR_GPIO_USER_RSTN_DEVICE_ID);
    XGpio_SetDataDirection(&gpio_user_rstn, 1, 0x0);
    XGpio_DiscreteWrite(&gpio_user_rstn, 1, 0x0);  // 复位用户逻辑

    XGpio_Initialize(&gpio_user_start, XPAR_GPIO_USER_START_DEVICE_ID);
    XGpio_SetDataDirection(&gpio_user_start, 1, 0x0);
    XGpio_DiscreteWrite(&gpio_user_start, 1, 0x0);  // 停止传输

    XGpio_Initialize(&uifdma_dbuf_ctr, XPAR_UIFDMA_DBUF_CTR_DEVICE_ID);
    XGpio_SetDataDirection(&uifdma_dbuf_ctr, 1, 0x0);
    XGpio_DiscreteWrite(&uifdma_dbuf_ctr, 1, 0x0);

    XGpio_DiscreteWrite(&gpio_user_rstn, 1, 0x1);  // 释放复位
}
void tran_init(void)
{
    // Buffer 初始化
    UIFDMA_DBUF[0] = (dac8_data_s *)BUF1_ADDR;
	memset((u8*)UIFDMA_DBUF[0], 0, 65536*4);//Initialize frame buffers
    // Cache 刷新
    Xil_DCacheFlushRange((INTPTR)UIFDMA_DBUF[0], POINTS * sizeof(dac8_data_s));
    // 启动传输
    XGpio_DiscreteWrite(&gpio_user_start, 1, 0x1);
    // 切换读Buffer
    XGpio_DiscreteWrite(&uifdma_dbuf_ctr, 1, 0);
}

void step(void)
{
    Pulse_load_9_3_2_step();
    data_copy();
}
void data_copy(void)
{
    // 更新测试波形
    test_wave += test_wave_step;
    if(test_wave > 16383) test_wave = 0;  // 16位DAC范围0-16383

        UIFDMA_DBUF[0][i+y*16384].ch[0] = test_wave;//Pload_req/500000*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[1] = Iload_req/2000*8192+8191;
        /*
        UIFDMA_DBUF[0][i+y*16384].ch[2] = Vdcdc_out/300*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[3] = Pdcdc_out/500000*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[4] = Pdcdc_req/510000*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[5] = Idcdc_req/1000*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[6] = DCDC_Temp/400*8192+8191;
        UIFDMA_DBUF[0][i+y*16384].ch[7] = ACDC_Temp/400*8192+8191;
        */
        i++;
        if(i>=16384){
        	y++;
        	i=0;
        	if(y>=16){
        		y=0;
        		Xil_DCacheFlushRange((INTPTR)UIFDMA_DBUF[0], POINTS * 16);
        	}
        }
}
/* 初始化中断控制器 */
int SetupInterruptSystem(void)
{
    int Status;
    XScuGic_Config *IntcConfig;

    IntcConfig = XScuGic_LookupConfig(INTC_DEVICE_ID);
    if (!IntcConfig) return XST_FAILURE;

    Status = XScuGic_CfgInitialize(&IntcInst, IntcConfig, IntcConfig->CpuBaseAddress);
    if (Status != XST_SUCCESS) return XST_FAILURE;

    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT, (Xil_ExceptionHandler)XScuGic_InterruptHandler, &IntcInst);
    Xil_ExceptionEnable();

    return XST_SUCCESS;
}
/* 初始化 TTC 定时器 */
int SetupTimer(u16 DeviceId, XTtcPs *TtcInst, u32 FreqHz, void (*Handler)(void*,u32), u16 IntrId)
{
    XTtcPs_Config *Config;
    int Status;
    u32 Interval, Prescaler;

    Config = XTtcPs_LookupConfig(DeviceId);
    if (!Config) return XST_FAILURE;

    Status = XTtcPs_CfgInitialize(TtcInst, Config, Config->BaseAddress);
    if (Status != XST_SUCCESS) return XST_FAILURE;

    /* 使用内部时钟 */
    XTtcPs_SetOptions(TtcInst, XTTCPS_OPTION_INTERVAL_MODE | XTTCPS_OPTION_WAVE_DISABLE);

    /* 根据频率计算 Interval 和 Prescaler */
    XTtcPs_CalcIntervalFromFreq(TtcInst, FreqHz, &Interval, &Prescaler);
    XTtcPs_SetInterval(TtcInst, Interval);
    XTtcPs_SetPrescaler(TtcInst, Prescaler);

    /* 设置中断处理函数 */
    XTtcPs_SetStatusHandler(TtcInst, TtcInst, Handler);

    /* 使能中断 */
    XTtcPs_EnableInterrupts(TtcInst, XTTCPS_IXR_INTERVAL_MASK);

    /* 连接到中断控制器 */
    Status = XScuGic_Connect(&IntcInst, IntrId, (Xil_ExceptionHandler)XTtcPs_InterruptHandler, TtcInst);
    if (Status != XST_SUCCESS) return XST_FAILURE;
    XScuGic_Enable(&IntcInst, IntrId);

    return XST_SUCCESS;
}
/* Timer0 中断处理 */
void Timer0Handler(void *CallBackRef, u32 StatusEvent)
{
    if (StatusEvent & XTTCPS_IXR_INTERVAL_MASK) {
        Timer0Count++;
        xil_printf("[T0] Interval event! Count=%d\r\n", Timer0Count);

        if (Timer0Count >= 600) {
            XTtcPs_Stop(&TimerInst[0]);
            XTtcPs_Stop(&TimerInst[1]);
            XScuGic_Disable(&IntcInst, TIMER0_INTR_ID);
            XScuGic_Disable(&IntcInst, TIMER1_INTR_ID);
            xil_printf("[T0] 60 counts reached, timers disabled\r\n");
        }
    }
}

/* Timer1 中断处理 */
void Timer1Handler(void *CallBackRef, u32 StatusEvent)
{
    if (StatusEvent & XTTCPS_IXR_INTERVAL_MASK) {
    	Timer1Count++;

        // 只设置标志，在主循环中处理
        data_ready = 1;

    }
}
