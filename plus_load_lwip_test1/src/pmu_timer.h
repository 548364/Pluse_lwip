#ifndef PMU_TIMER_H
#define PMU_TIMER_H

#include <stdint.h>

// 初始化 PMU，必须在使用前调用一次
void PMU_Init(void);

// 获取当前 cycle counter (32-bit 原始值)
uint32_t PMU_GetCycleCount(void);

// 获取扩展的 64-bit cycle counter（自动处理溢出）
uint64_t PMU_GetCycleCount64(void);

// 将 cycle 差值转换为纳秒（自动获取 CPU 主频）
double PMU_CyclesToTimeNs(uint64_t start, uint64_t end);

#endif // PMU_TIMER_H
