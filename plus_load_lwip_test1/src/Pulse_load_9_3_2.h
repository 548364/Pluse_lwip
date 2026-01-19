/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Pulse_load_9_3_2.h
 *
 * Code generated for Simulink model 'Pulse_load_9_3_2'.
 *
 * Model version                  : 1.10
 * Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
 * C/C++ source code generated on : Thu Sep  4 20:07:14 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef RTW_HEADER_Pulse_load_9_3_2_h_
#define RTW_HEADER_Pulse_load_9_3_2_h_
#ifndef Pulse_load_9_3_2_COMMON_INCLUDES_
#define Pulse_load_9_3_2_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* Pulse_load_9_3_2_COMMON_INCLUDES_ */

#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#define Pulse_load_9_3_2_M             (rtM)

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  real_T fractions[3];
  real_T Delay3_DSTATE;                /* '<S12>/Delay3' */
  real_T Delay2_DSTATE;                /* '<S12>/Delay2' */
  real_T UnitDelay_DSTATE;             /* '<S12>/Unit Delay' */
  real_T Delay1_DSTATE;                /* '<S12>/Delay1' */
  real_T Delay_DSTATE_p;               /* '<S18>/Delay' */
  real_T Delay1_DSTATE_b;              /* '<S14>/Delay1' */
  real_T Delay3_DSTATE_c;              /* '<S14>/Delay3' */
  real_T Delay2_DSTATE_e;              /* '<S14>/Delay2' */
  real_T Delay_DSTATE_f;               /* '<S15>/Delay' */
  real_T Delay1_DSTATE_j;              /* '<S15>/Delay1' */
  real_T Delay_DSTATE_j;               /* '<S14>/Delay' */
  real_T UnitDelay_DSTATE_o;           /* '<S15>/Unit Delay' */
  real_T Delay4_DSTATE;                /* '<S6>/Delay4' */
  real_T Delay3_DSTATE_f;              /* '<S6>/Delay3' */
  real_T Delay_DSTATE_e;               /* '<S12>/Delay' */
  real_T Delay3_DSTATE_p;              /* '<S17>/Delay3' */
  real_T Delay_DSTATE_a;               /* '<S17>/Delay' */
  real_T Delay4_DSTATE_f;              /* '<S3>/Delay4' */
  real_T Delay3_DSTATE_e;              /* '<S3>/Delay3' */
  real_T Delay2_DSTATE_h;              /* '<S17>/Delay2' */
  real_T Delay1_DSTATE_m;              /* '<S17>/Delay1' */
  real_T Delay4_DSTATE_l;              /* '<S10>/Delay4' */
  real_T Delay3_DSTATE_cg;             /* '<S10>/Delay3' */
  real_T Delay2_DSTATE_n;              /* '<S11>/Delay2' */
  real_T Delay1_DSTATE_l;              /* '<S11>/Delay1' */
  real_T u_n0;                         /* '<S12>/Product' */
  real_T Product3;                     /* '<S12>/Product3' */
  real_T C1;                           /* '<S14>/C1' */
  real_T u;                            /* '<S12>/Add4' */
  real_T Add1;                         /* '<S14>/Add1' */
  real_T Divide3;                      /* '<S14>/Divide3' */
  real_T R0;                           /* '<S14>/R0' */
  real_T CapVolt;                      /* '<S14>/Add5' */
  real_T Product1_a;                   /* '<S14>/Product1' */
  real_T R1;                           /* '<S14>/R1' */
  real_T Add4;                         /* '<S14>/Add4' */
  real_T Product1;                     /* '<S15>/Product1' */
  real_T Vt;                           /* '<S6>/Add9' */
  real_T Product15;                    /* '<S6>/Product15' */
  int32_T clockTickCounter;            /* '<S18>/Pulse Generator' */
  int32_T clockTickCounter_f;          /* '<S19>/Pulse Generator' */
  uint32_T bpIndices[3];
} DW;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: Em
   * Referenced by: '<S14>/Em1'
   */
  real_T Em1_tableData[22];

  /* Pooled Parameter (Expression: SOC_BP)
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  real_T pooled1[11];

  /* Pooled Parameter (Expression: Temperature_BP)
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Capacity'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  real_T pooled2[2];

  /* Expression: Cap
   * Referenced by: '<S14>/Capacity'
   */
  real_T Capacity_tableData[2];

  /* Expression: R0
   * Referenced by: '<S14>/R0'
   */
  real_T R0_tableData[22];

  /* Expression: C
   * Referenced by: '<S14>/C1'
   */
  real_T C1_tableData[22];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S12>/3-D Lookup Table1'
   *   '<S15>/3-D Lookup Table1'
   */
  real_T pooled26[75];

  /* Expression: ploss_table
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  real_T uDLookupTable1_tableData[60];

  /* Expression: w_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  real_T uDLookupTable1_bp01Data[5];

  /* Expression: T_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  real_T uDLookupTable1_bp02Data[4];

  /* Expression: Temp_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  real_T uDLookupTable1_bp03Data[3];

  /* Expression: R
   * Referenced by: '<S14>/R1'
   */
  real_T R1_tableData[22];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  uint32_T pooled31[2];

  /* Computed Parameter: uDLookupTable1_maxIndex
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  uint32_T uDLookupTable1_maxIndex[3];

  /* Computed Parameter: uDLookupTable1_dimSizes
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  uint32_T uDLookupTable1_dimSizes[3];
} ConstP;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* Constant parameters (default storage) */
extern const ConstP rtConstP;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real_T Pload_req;               /* '<S19>/Switch' */
extern real_T Iload_req;               /* '<S19>/Min' */
extern real_T Vdcdc_out;               /* '<S15>/Add4' */
extern real_T Pdcdc_out;               /* '<S15>/Product2' */
extern real_T Pdcdc_req;               /* '<S15>/Add3' */
extern real_T Idcdc_req;               /* '<S15>/Product4' */
extern real_T DCDC_Temp;               /* '<S6>/Add1' */
extern real_T DCDC_xiaolu;             /* '<S15>/3-D Lookup Table1' */
extern real_T ACDC_Temp;               /* '<S3>/Add1' */
extern real_T ACDC_xiaolu;             /* '<S12>/3-D Lookup Table1' */
extern real_T G_Temp;                  /* '<S10>/Add1' */
extern real_T G_xiaolu;                /* '<S17>/2-D Lookup Table1' */
extern real_T Battery_Temp;            /* '<S11>/Add' */

/* Model entry point functions */
extern void Pulse_load_9_3_2_initialize(void);
extern void Pulse_load_9_3_2_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S2>/Add' : Unused code path elimination
 * Block '<S2>/Scope' : Unused code path elimination
 * Block '<S2>/Scope1' : Unused code path elimination
 * Block '<S2>/Scope2' : Unused code path elimination
 * Block '<S2>/Scope4' : Unused code path elimination
 * Block '<S3>/Scope2' : Unused code path elimination
 * Block '<S3>/Scope3' : Unused code path elimination
 * Block '<S4>/Product' : Unused code path elimination
 * Block '<S4>/Scope' : Unused code path elimination
 * Block '<S4>/Scope1' : Unused code path elimination
 * Block '<S4>/Scope4' : Unused code path elimination
 * Block '<S4>/Scope5' : Unused code path elimination
 * Block '<S4>/Scope7' : Unused code path elimination
 * Block '<S4>/Scope8' : Unused code path elimination
 * Block '<S14>/Scope1' : Unused code path elimination
 * Block '<S5>/Scope' : Unused code path elimination
 * Block '<S5>/Scope1' : Unused code path elimination
 * Block '<S5>/Scope2' : Unused code path elimination
 * Block '<S5>/Scope8' : Unused code path elimination
 * Block '<S15>/Scope' : Unused code path elimination
 * Block '<S15>/Scope4' : Unused code path elimination
 * Block '<S6>/Scope2' : Unused code path elimination
 * Block '<S6>/Scope3' : Unused code path elimination
 * Block '<S7>/Scope' : Unused code path elimination
 * Block '<S7>/Scope3' : Unused code path elimination
 * Block '<S8>/Scope1' : Unused code path elimination
 * Block '<S8>/Scope2' : Unused code path elimination
 * Block '<S18>/Add4' : Unused code path elimination
 * Block '<S18>/Scope' : Unused code path elimination
 * Block '<S18>/Scope1' : Unused code path elimination
 * Block '<S18>/Scope2' : Unused code path elimination
 * Block '<S18>/Scope4' : Unused code path elimination
 * Block '<S9>/Scope2' : Unused code path elimination
 * Block '<S19>/Scope' : Unused code path elimination
 * Block '<S10>/Scope2' : Unused code path elimination
 * Block '<S10>/Scope3' : Unused code path elimination
 * Block '<S11>/Scope1' : Unused code path elimination
 * Block '<S11>/Scope12' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Pulse_load_9_3_2'
 * '<S1>'   : 'Pulse_load_9_3_2/Subsystem'
 * '<S2>'   : 'Pulse_load_9_3_2/Subsystem/AC-DC'
 * '<S3>'   : 'Pulse_load_9_3_2/Subsystem/AC-DC等值热网络'
 * '<S4>'   : 'Pulse_load_9_3_2/Subsystem/Battery'
 * '<S5>'   : 'Pulse_load_9_3_2/Subsystem/DC-DC'
 * '<S6>'   : 'Pulse_load_9_3_2/Subsystem/DC-DC等值热网络'
 * '<S7>'   : 'Pulse_load_9_3_2/Subsystem/Generator'
 * '<S8>'   : 'Pulse_load_9_3_2/Subsystem/Power allocation'
 * '<S9>'   : 'Pulse_load_9_3_2/Subsystem/Pulse load'
 * '<S10>'  : 'Pulse_load_9_3_2/Subsystem/发电机等值热网络'
 * '<S11>'  : 'Pulse_load_9_3_2/Subsystem/电池等值热网络'
 * '<S12>'  : 'Pulse_load_9_3_2/Subsystem/AC-DC/Subsystem'
 * '<S13>'  : 'Pulse_load_9_3_2/Subsystem/AC-DC/Subsystem/Compare To Constant'
 * '<S14>'  : 'Pulse_load_9_3_2/Subsystem/Battery/电池'
 * '<S15>'  : 'Pulse_load_9_3_2/Subsystem/DC-DC/Subsystem1'
 * '<S16>'  : 'Pulse_load_9_3_2/Subsystem/DC-DC/Subsystem1/Compare To Constant'
 * '<S17>'  : 'Pulse_load_9_3_2/Subsystem/Generator/Subsystem'
 * '<S18>'  : 'Pulse_load_9_3_2/Subsystem/Power allocation/功率分配器'
 * '<S19>'  : 'Pulse_load_9_3_2/Subsystem/Pulse load/Subsystem'
 */
#endif                                 /* RTW_HEADER_Pulse_load_9_3_2_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
