#include "pmu_timer.h"
#include "xtime_l.h"   // 提供 Xil_GetCpuFreq()
#include "xil_printf.h"

static uint32_t last_ccnt = 0;
static uint64_t high_bits = 0;

// 初始化 PMU
void PMU_Init(void)
{
    unsigned int value = 0;

    // 允许用户模式访问 Performance Monitor 寄存器
    asm volatile("MRC p15, 0, %0, c9, c14, 0" : "=r"(value));
    value |= 1;
    asm volatile("MCR p15, 0, %0, c9, c14, 0" : : "r"(value));

    // 使能所有计数器
    asm volatile("MRC p15, 0, %0, c9, c12, 0" : "=r"(value));
    value |= 1;
    asm volatile("MCR p15, 0, %0, c9, c12, 0" : : "r"(value));

    // 使能 cycle counter
    asm volatile("MRC p15, 0, %0, c9, c12, 1" : "=r"(value));
    value |= 0x80000000;
    asm volatile("MCR p15, 0, %0, c9, c12, 1" : : "r"(value));

    // 清零 cycle counter
    asm volatile("MCR p15, 0, %0, c9, c12, 2" : : "r"(0));

    last_ccnt = 0;
    high_bits = 0;
}

// 获取 cycle counter (32-bit 原始值)
uint32_t PMU_GetCycleCount(void)
{
    unsigned int value;
    asm volatile("MRC p15, 0, %0, c9, c13, 0" : "=r"(value));
    return value;
}

// 获取扩展的 64-bit cycle counter（处理溢出）
uint64_t PMU_GetCycleCount64(void)
{
    uint32_t curr = PMU_GetCycleCount();

    // 检查是否溢出
    if (curr < last_ccnt) {
        high_bits += (1ULL << 32);
    }

    last_ccnt = curr;
    return high_bits | curr;
}

// 将 cycle 数转换为纳秒
double PMU_CyclesToTimeNs(uint64_t start, uint64_t end)
{
    uint64_t cycles = end - start;

    double time_ns = (double)cycles * 1e9 / 666666666.0;

    return time_ns;
}

