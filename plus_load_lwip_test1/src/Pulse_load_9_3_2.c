/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Pulse_load_9_3_2.c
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

#include "Pulse_load_9_3_2.h"
#include "rtwtypes.h"
#include <stddef.h>
#define NumBitsPerChar                 8U

/* Exported block signals */
real_T Pload_req;                      /* '<S19>/Switch' */
real_T Iload_req;                      /* '<S19>/Min' */
real_T Vdcdc_out;                      /* '<S15>/Add4' */
real_T Pdcdc_out;                      /* '<S15>/Product2' */
real_T Pdcdc_req;                      /* '<S15>/Add3' */
real_T Idcdc_req;                      /* '<S15>/Product4' */
real_T DCDC_Temp;                      /* '<S6>/Add1' */
real_T DCDC_xiaolu;                    /* '<S15>/3-D Lookup Table1' */
real_T ACDC_Temp;                      /* '<S3>/Add1' */
real_T ACDC_xiaolu;                    /* '<S12>/3-D Lookup Table1' */
real_T G_Temp;                         /* '<S10>/Add1' */
real_T G_xiaolu;                       /* '<S17>/2-D Lookup Table1' */
real_T Battery_Temp;                   /* '<S11>/Add' */

/* Block signals and states (default storage) */
DW rtDW;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
static real_T look1_binlca(real_T u0, const real_T bp0[], const real_T table[],
  uint32_T maxIndex);
static real_T look2_binlca(real_T u0, real_T u1, const real_T bp0[], const
  real_T bp1[], const real_T table[], const uint32_T maxIndex[], uint32_T stride);
static uint32_T plook_u32d_evencka(real_T u, real_T bp0, real_T bpSpace,
  uint32_T maxIndex);
static uint32_T plook_binca(real_T u, const real_T bp[], uint32_T maxIndex,
  real_T *fraction);
static real_T intrp3d_la(const uint32_T bpIndex[], const real_T frac[], const
  real_T table[], const uint32_T stride[], const uint32_T maxIndex[]);
static uint32_T binsearch_u32d(real_T u, const real_T bp[], uint32_T startIndex,
  uint32_T maxIndex);

#define NOT_USING_NONFINITE_LITERALS   1

extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static void rt_InitInfAndNaN(size_t realSize);
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
typedef struct {
  struct {
    uint32_T wordH;
    uint32_T wordL;
  } words;
} BigEndianIEEEDouble;

typedef struct {
  struct {
    uint32_T wordL;
    uint32_T wordH;
  } words;
} LittleEndianIEEEDouble;

typedef struct {
  union {
    real32_T wordLreal;
    uint32_T wordLuint;
  } wordL;
} IEEESingle;

real_T rtInf;
real_T rtMinusInf;
real_T rtNaN;
real32_T rtInfF;
real32_T rtMinusInfF;
real32_T rtNaNF;
static real_T rtGetInf(void);
static real32_T rtGetInfF(void);
static real_T rtGetMinusInf(void);
static real32_T rtGetMinusInfF(void);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);

/*
 * Initialize the rtInf, rtMinusInf, and rtNaN needed by the
 * generated code. NaN is initialized as non-signaling. Assumes IEEE.
 */
static void rt_InitInfAndNaN(size_t realSize)
{
  (void) (realSize);
  rtNaN = rtGetNaN();
  rtNaNF = rtGetNaNF();
  rtInf = rtGetInf();
  rtInfF = rtGetInfF();
  rtMinusInf = rtGetMinusInf();
  rtMinusInfF = rtGetMinusInfF();
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)((value==rtInf || value==rtMinusInf) ? 1U : 0U);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)(((value)==rtInfF || (value)==rtMinusInfF) ? 1U : 0U);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  boolean_T result = (boolean_T) 0;
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  if (bitsPerReal == 32U) {
    result = rtIsNaNF((real32_T)value);
  } else {
    union {
      LittleEndianIEEEDouble bitVal;
      real_T fltVal;
    } tmpVal;

    tmpVal.fltVal = value;
    result = (boolean_T)((tmpVal.bitVal.words.wordH & 0x7FF00000) == 0x7FF00000 &&
                         ( (tmpVal.bitVal.words.wordH & 0x000FFFFF) != 0 ||
                          (tmpVal.bitVal.words.wordL != 0) ));
  }

  return result;
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  IEEESingle tmp;
  tmp.wordL.wordLreal = value;
  return (boolean_T)( (tmp.wordL.wordLuint & 0x7F800000) == 0x7F800000 &&
                     (tmp.wordL.wordLuint & 0x007FFFFF) != 0 );
}

/*
 * Initialize rtInf needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetInf(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T inf = 0.0;
  if (bitsPerReal == 32U) {
    inf = rtGetInfF();
  } else {
    union {
      LittleEndianIEEEDouble bitVal;
      real_T fltVal;
    } tmpVal;

    tmpVal.bitVal.words.wordH = 0x7FF00000U;
    tmpVal.bitVal.words.wordL = 0x00000000U;
    inf = tmpVal.fltVal;
  }

  return inf;
}

/*
 * Initialize rtInfF needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetInfF(void)
{
  IEEESingle infF;
  infF.wordL.wordLuint = 0x7F800000U;
  return infF.wordL.wordLreal;
}

/*
 * Initialize rtMinusInf needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetMinusInf(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T minf = 0.0;
  if (bitsPerReal == 32U) {
    minf = rtGetMinusInfF();
  } else {
    union {
      LittleEndianIEEEDouble bitVal;
      real_T fltVal;
    } tmpVal;

    tmpVal.bitVal.words.wordH = 0xFFF00000U;
    tmpVal.bitVal.words.wordL = 0x00000000U;
    minf = tmpVal.fltVal;
  }

  return minf;
}

/*
 * Initialize rtMinusInfF needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetMinusInfF(void)
{
  IEEESingle minfF;
  minfF.wordL.wordLuint = 0xFF800000U;
  return minfF.wordL.wordLreal;
}

/*
 * Initialize rtNaN needed by the generated code.
 * NaN is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetNaN(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T nan = 0.0;
  if (bitsPerReal == 32U) {
    nan = rtGetNaNF();
  } else {
    union {
      LittleEndianIEEEDouble bitVal;
      real_T fltVal;
    } tmpVal;

    tmpVal.bitVal.words.wordH = 0xFFF80000U;
    tmpVal.bitVal.words.wordL = 0x00000000U;
    nan = tmpVal.fltVal;
  }

  return nan;
}

/*
 * Initialize rtNaNF needed by the generated code.
 * NaN is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetNaNF(void)
{
  IEEESingle nanF = { { 0.0F } };

  nanF.wordL.wordLuint = 0xFFC00000U;
  return nanF.wordL.wordLreal;
}

static real_T look1_binlca(real_T u0, const real_T bp0[], const real_T table[],
  uint32_T maxIndex)
{
  real_T frac;
  real_T y;
  real_T yL_0d0;
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex;
    frac = 0.0;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'wrapping'
   */
  if (iLeft == maxIndex) {
    y = table[iLeft];
  } else {
    yL_0d0 = table[iLeft];
    y = (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
  }

  return y;
}

static real_T look2_binlca(real_T u0, real_T u1, const real_T bp0[], const
  real_T bp1[], const real_T table[], const uint32_T maxIndex[], uint32_T stride)
{
  real_T fractions[2];
  real_T frac;
  real_T y;
  real_T yL_0d0;
  uint32_T bpIndices[2];
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search */
    bpIdx = maxIndex[0U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[0U];
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex[0U];
    frac = 0.0;
  }

  fractions[0U] = frac;
  bpIndices[0U] = iLeft;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search */
    bpIdx = maxIndex[1U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[1U];
    while (iRght - iLeft > 1U) {
      if (u1 < bp1[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u1 - bp1[iLeft]) / (bp1[iLeft + 1U] - bp1[iLeft]);
  } else {
    iLeft = maxIndex[1U];
    frac = 0.0;
  }

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'wrapping'
   */
  bpIdx = iLeft * stride + bpIndices[0U];
  if (bpIndices[0U] == maxIndex[0U]) {
    y = table[bpIdx];
  } else {
    yL_0d0 = table[bpIdx];
    y = (table[bpIdx + 1U] - yL_0d0) * fractions[0U] + yL_0d0;
  }

  if (iLeft == maxIndex[1U]) {
  } else {
    bpIdx += stride;
    if (bpIndices[0U] == maxIndex[0U]) {
      yL_0d0 = table[bpIdx];
    } else {
      yL_0d0 = table[bpIdx];
      yL_0d0 += (table[bpIdx + 1U] - yL_0d0) * fractions[0U];
    }

    y += (yL_0d0 - y) * frac;
  }

  return y;
}

static uint32_T plook_u32d_evencka(real_T u, real_T bp0, real_T bpSpace,
  uint32_T maxIndex)
{
  real_T fbpIndex;
  uint32_T bpIndex;

  /* Prelookup - Index only
     Index Search method: 'even'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u <= bp0) {
    bpIndex = 0U;
  } else {
    fbpIndex = (u - bp0) * (1.0 / bpSpace);
    if (fbpIndex < maxIndex) {
      bpIndex = (uint32_T)fbpIndex;
    } else {
      bpIndex = maxIndex;
    }
  }

  return bpIndex;
}

static uint32_T plook_binca(real_T u, const real_T bp[], uint32_T maxIndex,
  real_T *fraction)
{
  uint32_T bpIndex;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u <= bp[0U]) {
    bpIndex = 0U;
    *fraction = 0.0;
  } else if (u < bp[maxIndex]) {
    bpIndex = binsearch_u32d(u, bp, maxIndex >> 1U, maxIndex);
    *fraction = (u - bp[bpIndex]) / (bp[bpIndex + 1U] - bp[bpIndex]);
  } else {
    bpIndex = maxIndex;
    *fraction = 0.0;
  }

  return bpIndex;
}

static real_T intrp3d_la(const uint32_T bpIndex[], const real_T frac[], const
  real_T table[], const uint32_T stride[], const uint32_T maxIndex[])
{
  real_T y;
  real_T yL_0d0;
  real_T yL_1d;
  uint32_T offset_0d;
  uint32_T offset_2d;

  /* Column-major Interpolation 3-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'wrapping'
   */
  offset_2d = (bpIndex[2U] * stride[2U] + bpIndex[1U] * stride[1U]) + bpIndex[0U];
  if (bpIndex[0U] == maxIndex[0U]) {
    y = table[offset_2d];
  } else {
    yL_0d0 = table[offset_2d];
    y = (table[offset_2d + 1U] - yL_0d0) * frac[0U] + yL_0d0;
  }

  if (bpIndex[1U] == maxIndex[1U]) {
  } else {
    offset_0d = offset_2d + stride[1U];
    if (bpIndex[0U] == maxIndex[0U]) {
      yL_0d0 = table[offset_0d];
    } else {
      yL_0d0 = table[offset_0d];
      yL_0d0 += (table[offset_0d + 1U] - yL_0d0) * frac[0U];
    }

    y += (yL_0d0 - y) * frac[1U];
  }

  if (bpIndex[2U] == maxIndex[2U]) {
  } else {
    offset_2d += stride[2U];
    if (bpIndex[0U] == maxIndex[0U]) {
      yL_1d = table[offset_2d];
    } else {
      yL_0d0 = table[offset_2d];
      yL_1d = (table[offset_2d + 1U] - yL_0d0) * frac[0U] + yL_0d0;
    }

    if (bpIndex[1U] == maxIndex[1U]) {
    } else {
      offset_0d = offset_2d + stride[1U];
      if (bpIndex[0U] == maxIndex[0U]) {
        yL_0d0 = table[offset_0d];
      } else {
        yL_0d0 = table[offset_0d];
        yL_0d0 += (table[offset_0d + 1U] - yL_0d0) * frac[0U];
      }

      yL_1d += (yL_0d0 - yL_1d) * frac[1U];
    }

    y += (yL_1d - y) * frac[2U];
  }

  return y;
}

static uint32_T binsearch_u32d(real_T u, const real_T bp[], uint32_T startIndex,
  uint32_T maxIndex)
{
  uint32_T bpIdx;
  uint32_T bpIndex;
  uint32_T iRght;

  /* Binary Search */
  bpIdx = startIndex;
  bpIndex = 0U;
  iRght = maxIndex;
  while (iRght - bpIndex > 1U) {
    if (u < bp[bpIdx]) {
      iRght = bpIdx;
    } else {
      bpIndex = bpIdx;
    }

    bpIdx = (iRght + bpIndex) >> 1U;
  }

  return bpIndex;
}

/* Model step function */
void Pulse_load_9_3_2_step(void)
{
  real_T rtb_Product15_e;
  real_T rtb_Product15_l;
  real_T rtb_Vt_d;
  real_T rtb_Vt_h;
  real_T rtb_u_c;
  real_T rtb_u_e;
  real_T rtb_u_p;
  int32_T rtb_Product_p;

  /* S-Function (fcgen): '<Root>/Function-Call Generator' incorporates:
   *  SubSystem: '<Root>/Subsystem'
   */
  /* Switch: '<S12>/Switch' incorporates:
   *  Constant: '<S12>/Constant'
   *  Delay: '<S12>/Delay3'
   */
  if (rtDW.Delay3_DSTATE != 0.0) {
    rtDW.u_n0 = rtDW.Delay3_DSTATE;
  } else {
    rtDW.u_n0 = 0.001;
  }

  /* End of Switch: '<S12>/Switch' */

  /* Product: '<S12>/Product3' incorporates:
   *  Delay: '<S12>/Delay2'
   */
  rtDW.Product3 = rtDW.Delay2_DSTATE / rtDW.u_n0;

  /* Switch: '<S12>/Switch1' incorporates:
   *  Constant: '<S13>/Constant'
   *  RelationalOperator: '<S13>/Compare'
   *  Sum: '<S12>/Add2'
   *  UnitDelay: '<S12>/Unit Delay'
   */
  if (rtDW.Product3 - rtDW.UnitDelay_DSTATE >= 200.0) {
    /* Product: '<S12>/Product4' incorporates:
     *  Constant: '<S12>/Constant3'
     */
    rtDW.C1 = 510000.0 / rtDW.u_n0;

    /* MinMax: '<S12>/Min1' */
    if ((!(rtDW.C1 <= rtDW.Product3)) && (!rtIsNaN(rtDW.Product3))) {
      rtDW.C1 = rtDW.Product3;
    }

    /* End of MinMax: '<S12>/Min1' */
  } else {
    /* Product: '<S12>/Product4' incorporates:
     *  Constant: '<S12>/Constant3'
     */
    rtDW.C1 = 510000.0 / rtDW.u_n0;

    /* MinMax: '<S12>/Min' */
    if ((rtDW.C1 >= 650.0) || rtIsNaN(rtDW.C1)) {
      rtDW.C1 = 650.0;
    }

    if ((!(rtDW.C1 <= rtDW.Product3)) && (!rtIsNaN(rtDW.Product3))) {
      rtDW.C1 = rtDW.Product3;
    }

    /* End of MinMax: '<S12>/Min' */
  }

  /* End of Switch: '<S12>/Switch1' */

  /* Sum: '<S12>/Add4' incorporates:
   *  Delay: '<S12>/Delay1'
   *  Gain: '<S12>/Gain2'
   *  Gain: '<S12>/Gain3'
   */
  rtDW.u = 0.99950024987506247 * rtDW.Delay1_DSTATE + 0.00049975012493753122 *
    rtDW.C1;

  /* Sum: '<S14>/Add1' incorporates:
   *  Delay: '<S14>/Delay1'
   *  Delay: '<S18>/Delay'
   *  Gain: '<S14>/Convert to Ah1'
   *  Gain: '<S14>/Gain1'
   */
  rtDW.Add1 = -0.00027777777777777778 * rtDW.Delay_DSTATE_p * 0.0001 +
    rtDW.Delay1_DSTATE_b;

  /* Product: '<S14>/Divide3' incorporates:
   *  Delay: '<S4>/Delay'
   *  Lookup_n-D: '<S14>/Capacity'
   */
  rtDW.Divide3 = rtDW.Add1 / look1_binlca(Battery_Temp, rtConstP.pooled2,
    rtConstP.Capacity_tableData, 1U);

  /* Lookup_n-D: '<S14>/R0' incorporates:
   *  Delay: '<S4>/Delay'
   *  Product: '<S14>/Divide3'
   */
  rtDW.R0 = look2_binlca(rtDW.Divide3, Battery_Temp, rtConstP.pooled1,
    rtConstP.pooled2, rtConstP.R0_tableData, rtConstP.pooled31, 11U);

  /* Lookup_n-D: '<S14>/C1' incorporates:
   *  Delay: '<S4>/Delay'
   *  Product: '<S14>/Divide3'
   */
  rtDW.C1 = look2_binlca(rtDW.Divide3, Battery_Temp, rtConstP.pooled1,
    rtConstP.pooled2, rtConstP.C1_tableData, rtConstP.pooled31, 11U);

  /* Sum: '<S14>/Add5' incorporates:
   *  Delay: '<S14>/Delay2'
   *  Delay: '<S14>/Delay3'
   *  Delay: '<S18>/Delay'
   *  Gain: '<S14>/Gain4'
   *  Product: '<S14>/Divide1'
   *  Sum: '<S14>/Subtract'
   */
  rtDW.CapVolt = (rtDW.Delay_DSTATE_p / rtDW.C1 - rtDW.Delay3_DSTATE_c) * 0.0001
    + rtDW.Delay2_DSTATE_e;

  /* DiscretePulseGenerator: '<S18>/Pulse Generator' */
  rtb_Product_p = ((rtDW.clockTickCounter < 200000) && (rtDW.clockTickCounter >=
    0));
  if (rtDW.clockTickCounter >= 249999) {
    rtDW.clockTickCounter = 0;
  } else {
    rtDW.clockTickCounter++;
  }

  /* End of DiscretePulseGenerator: '<S18>/Pulse Generator' */

  /* Switch: '<S18>/Switch' */
  rtb_Product_p = (rtb_Product_p <= 0);

  /* Switch: '<S18>/Switch2' incorporates:
   *  Constant: '<S14>/Constant'
   *  Delay: '<S18>/Delay'
   *  Delay: '<S4>/Delay'
   *  Gain: '<S14>/Gain'
   *  Gain: '<S18>/Gain3'
   *  Lookup_n-D: '<S14>/Em1'
   *  Product: '<S14>/Divide3'
   *  Product: '<S14>/Product'
   *  Sum: '<S14>/Add'
   *  Sum: '<S14>/Add2'
   *  Sum: '<S18>/Add1'
   */
  if (rtb_Product_p > 0) {
    rtDW.Product1_a = ((((look2_binlca(rtDW.Divide3, Battery_Temp,
      rtConstP.pooled1, rtConstP.pooled2, rtConstP.Em1_tableData,
      rtConstP.pooled31, 11U) - rtDW.R0 * rtDW.Delay_DSTATE_p) - rtDW.CapVolt) *
                        10.0 + 610.0) + rtDW.u) * 0.5;
  } else {
    rtDW.Product1_a = rtDW.u;
  }

  /* End of Switch: '<S18>/Switch2' */

  /* Switch: '<S15>/Switch2' incorporates:
   *  Constant: '<S15>/Constant3'
   */
  if (!(rtDW.Product1_a != 0.0)) {
    rtDW.Product1_a = 0.001;
  }

  /* End of Switch: '<S15>/Switch2' */

  /* DiscretePulseGenerator: '<S19>/Pulse Generator' */
  rtDW.R1 = ((rtDW.clockTickCounter_f < 200000) && (rtDW.clockTickCounter_f >= 0));
  if (rtDW.clockTickCounter_f >= 249999) {
    rtDW.clockTickCounter_f = 0;
  } else {
    rtDW.clockTickCounter_f++;
  }

  /* End of DiscretePulseGenerator: '<S19>/Pulse Generator' */

  /* Switch: '<S19>/Switch' */
  if (rtDW.R1 > 0.0) {
    /* Switch: '<S19>/Switch' incorporates:
     *  Constant: '<S19>/Constant1'
     */
    Pload_req = 100000.0;
  } else {
    /* Switch: '<S19>/Switch' incorporates:
     *  Constant: '<S19>/Constant'
     */
    Pload_req = 500000.0;
  }

  /* End of Switch: '<S19>/Switch' */

  /* MinMax: '<S19>/Min' incorporates:
   *  Constant: '<S19>/Constant2'
   *  Product: '<S19>/Product2'
   */
  Iload_req = Pload_req / 270.0;

  /* Product: '<S12>/Product' */
  rtDW.u_n0 *= rtDW.u;

  /* Switch: '<S18>/Switch6' incorporates:
   *  Constant: '<S18>/Constant7'
   */
  if (rtb_Product_p > 0) {
    rtb_Product_p = 40000;
  } else {
    rtb_Product_p = -10000;
  }

  /* End of Switch: '<S18>/Switch6' */

  /* Sum: '<S14>/Add4' incorporates:
   *  Delay: '<S14>/Delay'
   *  Gain: '<S14>/Gain2'
   *  Gain: '<S14>/Gain3'
   */
  rtDW.Add4 = 0.0099009900990099011 * (real_T)rtb_Product_p + 0.9900990099009902
    * rtDW.Delay_DSTATE_j;

  /* Product: '<S15>/Product1' incorporates:
   *  Sum: '<S18>/Add'
   */
  rtDW.Product1 = 1.0 / Iload_req * (rtDW.u_n0 + rtDW.Add4);

  /* Switch: '<S15>/Switch1' incorporates:
   *  Constant: '<S16>/Constant'
   *  RelationalOperator: '<S16>/Compare'
   *  Sum: '<S15>/Add1'
   *  UnitDelay: '<S15>/Unit Delay'
   */
  if (rtDW.Product1 - rtDW.UnitDelay_DSTATE_o >= 2.0) {
    /* Product: '<S15>/Product' incorporates:
     *  Constant: '<S15>/Constant'
     */
    rtDW.R1 = 500000.0 / Iload_req;

    /* MinMax: '<S15>/Min1' */
    if ((!(rtDW.R1 <= rtDW.Product1)) && (!rtIsNaN(rtDW.Product1))) {
      rtDW.R1 = rtDW.Product1;
    }

    /* End of MinMax: '<S15>/Min1' */
  } else {
    /* Product: '<S15>/Product' incorporates:
     *  Constant: '<S15>/Constant'
     */
    rtDW.R1 = 500000.0 / Iload_req;

    /* MinMax: '<S15>/Min' */
    if ((!(rtDW.R1 <= rtDW.Product1)) && (!rtIsNaN(rtDW.Product1))) {
      rtDW.R1 = rtDW.Product1;
    }

    if (!(rtDW.R1 <= 270.0)) {
      rtDW.R1 = 270.0;
    }

    /* End of MinMax: '<S15>/Min' */
  }

  /* End of Switch: '<S15>/Switch1' */

  /* Sum: '<S15>/Add4' incorporates:
   *  Delay: '<S15>/Delay1'
   *  Gain: '<S15>/Gain2'
   *  Gain: '<S15>/Gain3'
   */
  Vdcdc_out = 0.99980003999200162 * rtDW.Delay1_DSTATE_j +
    0.00019996000799840034 * rtDW.R1;

  /* Product: '<S15>/Product2' */
  Pdcdc_out = Vdcdc_out * Iload_req;

  /* Sum: '<S15>/Add3' incorporates:
   *  Delay: '<S15>/Delay'
   */
  Pdcdc_req = rtDW.Delay_DSTATE_f + Pdcdc_out;

  /* Product: '<S15>/Product4' */
  Idcdc_req = Pdcdc_req / rtDW.Product1_a;

  /* Sum: '<S6>/Add9' incorporates:
   *  Delay: '<S6>/Delay3'
   *  Delay: '<S6>/Delay4'
   *  Product: '<S6>/Product19'
   *  Product: '<S6>/Product4'
   */
  rtDW.Vt = (rtDW.Delay4_DSTATE / 0.080010000000000012 * 8.0000000000000007E-7 +
             0.0049993750781152351) + 0.999865016872891 * rtDW.Delay3_DSTATE_f;

  /* Sum: '<S6>/Add1' incorporates:
   *  Constant: '<S6>/Constant1'
   */
  DCDC_Temp = rtDW.Vt + 273.0;

  /* Lookup_n-D: '<S15>/3-D Lookup Table1' incorporates:
   *  MinMax: '<S19>/Min'
   *  Sum: '<S15>/Add4'
   *  Sum: '<S6>/Add1'
   */
  DCDC_xiaolu = rtConstP.pooled26[(plook_u32d_evencka(Iload_req, -200.0, 100.0,
    4U) * 5U + plook_u32d_evencka(Vdcdc_out, -1000.0, 500.0, 4U)) +
    plook_u32d_evencka(DCDC_Temp, 213.15, 79.999999999999972, 2U) * 25U];

  /* Product: '<S6>/Product15' incorporates:
   *  Delay: '<S15>/Delay'
   */
  rtDW.Product15 = rtDW.Delay_DSTATE_f * 4.999975000125E-7;

  /* Sum: '<S12>/Add' incorporates:
   *  Delay: '<S12>/Delay'
   */
  rtDW.R1 = rtDW.u_n0 + rtDW.Delay_DSTATE_e;

  /* Gain: '<S17>/Gain' incorporates:
   *  Delay: '<S17>/Delay3'
   */
  rtDW.Product1_a = 1.7320508075688772 * rtDW.Delay3_DSTATE_p;

  /* Switch: '<S17>/Switch' incorporates:
   *  Constant: '<S17>/Constant1'
   */
  if (!(rtDW.Product1_a != 0.0)) {
    rtDW.Product1_a = 0.001;
  }

  /* End of Switch: '<S17>/Switch' */

  /* Product: '<S17>/Product' */
  rtb_u_c = rtDW.R1 / rtDW.Product1_a;

  /* Product: '<S17>/Product1' incorporates:
   *  Constant: '<S17>/Constant'
   */
  rtDW.Product1_a = 1.0 / rtDW.Product1_a * 460000.0;

  /* MinMax: '<S17>/Min' */
  if ((rtb_u_c <= rtDW.Product1_a) || rtIsNaN(rtDW.Product1_a)) {
    rtDW.Product1_a = rtb_u_c;
  }

  /* Sum: '<S17>/Add4' incorporates:
   *  Delay: '<S17>/Delay'
   *  Gain: '<S17>/Gain3'
   *  Gain: '<S17>/Gain4'
   *  MinMax: '<S17>/Min'
   */
  rtb_u_c = 0.5 * rtDW.Product1_a + 0.5 * rtDW.Delay_DSTATE_a;

  /* Saturate: '<S12>/Saturation2' */
  if (rtb_u_c > 550.0) {
    rtDW.Product1_a = 550.0;
  } else if (rtb_u_c < 550.0) {
    rtDW.Product1_a = 550.0;
  } else {
    rtDW.Product1_a = rtb_u_c;
  }

  /* Gain: '<S12>/Gain' incorporates:
   *  Delay: '<S12>/Delay2'
   *  Product: '<S12>/Product1'
   *  Saturate: '<S12>/Saturation2'
   */
  rtb_u_e = 1.0 / rtDW.Product1_a * rtDW.Delay2_DSTATE * 0.57735026918962584;

  /* Sum: '<S3>/Add9' incorporates:
   *  Delay: '<S3>/Delay3'
   *  Delay: '<S3>/Delay4'
   *  Product: '<S3>/Product19'
   *  Product: '<S3>/Product4'
   */
  rtb_Vt_d = (rtDW.Delay4_DSTATE_f / 0.080010000000000012 *
              8.0000000000000007E-7 + 0.0049993750781152351) + 0.999865016872891
    * rtDW.Delay3_DSTATE_e;

  /* Sum: '<S3>/Add1' incorporates:
   *  Constant: '<S3>/Constant1'
   */
  ACDC_Temp = rtb_Vt_d + 273.0;

  /* Lookup_n-D: '<S12>/3-D Lookup Table1' incorporates:
   *  Gain: '<S12>/Gain'
   *  Sum: '<S17>/Add4'
   *  Sum: '<S3>/Add1'
   */
  ACDC_xiaolu = rtConstP.pooled26[(plook_u32d_evencka(rtb_u_e, -200.0, 100.0, 4U)
    * 5U + plook_u32d_evencka(rtb_u_c, -1000.0, 500.0, 4U)) + plook_u32d_evencka
    (ACDC_Temp, 213.15, 79.999999999999972, 2U) * 25U];

  /* Product: '<S3>/Product15' incorporates:
   *  Delay: '<S12>/Delay'
   */
  rtb_Product15_e = rtDW.Delay_DSTATE_e * 6.6666222225185178E-7;

  /* Sum: '<S17>/Add2' incorporates:
   *  Delay: '<S17>/Delay2'
   *  Gain: '<S17>/Gain2'
   *  Gain: '<S17>/Gain5'
   */
  rtb_u_p = 0.5 * rtDW.Delay2_DSTATE_h + 0.5 * rtDW.R1;

  /* Sum: '<S10>/Add8' incorporates:
   *  Delay: '<S10>/Delay3'
   *  Delay: '<S10>/Delay4'
   *  Product: '<S10>/Product19'
   *  Product: '<S10>/Product4'
   */
  rtb_Vt_h = (rtDW.Delay4_DSTATE_l / 4.0080000000000009 * 0.001 +
              0.079840319361277431) + 0.99775449101796387 *
    rtDW.Delay3_DSTATE_cg;

  /* Sum: '<S10>/Add1' incorporates:
   *  Constant: '<S10>/Constant1'
   */
  G_Temp = rtb_Vt_h + 273.0;

  /* Lookup_n-D: '<S17>/2-D Lookup Table1' incorporates:
   *  Constant: '<S7>/Constant'
   *  Delay: '<S17>/Delay1'
   *  Product: '<S17>/Product2'
   *  Sum: '<S10>/Add1'
   *  Sum: '<S17>/Add'
   */
  rtDW.bpIndices[0U] = plook_binca(1500.0, rtConstP.uDLookupTable1_bp01Data, 4U,
    &rtDW.Product1_a);
  rtDW.fractions[0U] = rtDW.Product1_a;
  rtDW.bpIndices[1U] = plook_binca((rtDW.Delay1_DSTATE_m + rtb_u_p) *
    0.00066666666666666664, rtConstP.uDLookupTable1_bp02Data, 3U,
    &rtDW.Product1_a);
  rtDW.fractions[1U] = rtDW.Product1_a;
  rtDW.bpIndices[2U] = plook_binca(G_Temp, rtConstP.uDLookupTable1_bp03Data, 2U,
    &rtDW.Product1_a);
  rtDW.fractions[2U] = rtDW.Product1_a;

  /* Lookup_n-D: '<S17>/2-D Lookup Table1' */
  G_xiaolu = intrp3d_la(rtDW.bpIndices, rtDW.fractions,
                        rtConstP.uDLookupTable1_tableData,
                        rtConstP.uDLookupTable1_dimSizes,
                        rtConstP.uDLookupTable1_maxIndex);

  /* Product: '<S10>/Product15' incorporates:
   *  Delay: '<S17>/Delay1'
   */
  rtb_Product15_l = rtDW.Delay1_DSTATE_m * 0.00099998750015624816;

  /* Lookup_n-D: '<S14>/R1' incorporates:
   *  Delay: '<S4>/Delay'
   *  Product: '<S14>/Divide3'
   */
  rtDW.R1 = look2_binlca(rtDW.Divide3, Battery_Temp, rtConstP.pooled1,
    rtConstP.pooled2, rtConstP.R1_tableData, rtConstP.pooled31, 11U);

  /* Product: '<S14>/Product1' incorporates:
   *  Delay: '<S18>/Delay'
   */
  rtDW.Product1_a = rtDW.Delay_DSTATE_p * rtDW.Delay_DSTATE_p;

  /* Sum: '<S11>/Add5' incorporates:
   *  Delay: '<S11>/Delay1'
   *  Delay: '<S11>/Delay2'
   *  Product: '<S11>/Product'
   *  Product: '<S11>/Product9'
   */
  rtDW.Divide3 = (rtDW.Delay2_DSTATE_n / 5.0005 * 0.0002 + 0.003999600039996) +
    0.99986001399860014 * rtDW.Delay1_DSTATE_l;

  /* Sum: '<S11>/Add' incorporates:
   *  Constant: '<S11>/Constant'
   */
  Battery_Temp = rtDW.Divide3 + 273.0;

  /* Update for Delay: '<S12>/Delay3' incorporates:
   *  Constant: '<S18>/Constant3'
   *  Product: '<S18>/Product1'
   *  Sum: '<S18>/Add3'
   */
  rtDW.Delay3_DSTATE = (Pdcdc_req - (real_T)rtb_Product_p) / 650.0;

  /* Update for Delay: '<S12>/Delay2' */
  rtDW.Delay2_DSTATE = rtb_u_p;

  /* Update for UnitDelay: '<S12>/Unit Delay' */
  rtDW.UnitDelay_DSTATE = rtDW.Product3;

  /* Update for Delay: '<S12>/Delay1' */
  rtDW.Delay1_DSTATE = rtDW.u;

  /* Update for Delay: '<S18>/Delay' incorporates:
   *  Constant: '<S18>/Constant2'
   *  Product: '<S18>/Product'
   */
  rtDW.Delay_DSTATE_p = (real_T)rtb_Product_p / 650.0;

  /* Update for Delay: '<S14>/Delay1' */
  rtDW.Delay1_DSTATE_b = rtDW.Add1;

  /* Update for Delay: '<S14>/Delay3' incorporates:
   *  Product: '<S14>/Divide2'
   */
  rtDW.Delay3_DSTATE_c = 1.0 / rtDW.R1 / rtDW.C1 * rtDW.CapVolt;

  /* Update for Delay: '<S14>/Delay2' */
  rtDW.Delay2_DSTATE_e = rtDW.CapVolt;

  /* Update for Delay: '<S15>/Delay' incorporates:
   *  Constant: '<S15>/Constant2'
   *  Product: '<S15>/Product3'
   *  Sum: '<S15>/Add2'
   */
  rtDW.Delay_DSTATE_f = (1.0 - DCDC_xiaolu) * Pdcdc_out;

  /* Update for Delay: '<S15>/Delay1' */
  rtDW.Delay1_DSTATE_j = Vdcdc_out;

  /* Update for Delay: '<S14>/Delay' */
  rtDW.Delay_DSTATE_j = rtDW.Add4;

  /* Update for UnitDelay: '<S15>/Unit Delay' */
  rtDW.UnitDelay_DSTATE_o = rtDW.Product1;

  /* Update for Delay: '<S6>/Delay4' incorporates:
   *  Product: '<S6>/Product7'
   *  Product: '<S6>/Product8'
   *  Sum: '<S6>/Add7'
   */
  rtDW.Delay4_DSTATE = (4.9999750001249995E-6 * rtDW.Vt + rtDW.Product15) +
    0.999995000025 * rtDW.Delay4_DSTATE;

  /* Update for Delay: '<S6>/Delay3' */
  rtDW.Delay3_DSTATE_f = rtDW.Vt;

  /* Update for Delay: '<S12>/Delay' incorporates:
   *  Constant: '<S12>/Constant1'
   *  Product: '<S12>/Product2'
   *  Sum: '<S12>/Add1'
   */
  rtDW.Delay_DSTATE_e = (1.0 - ACDC_xiaolu) * rtDW.u_n0;

  /* Update for Delay: '<S17>/Delay3' */
  rtDW.Delay3_DSTATE_p = rtb_u_e;

  /* Update for Delay: '<S17>/Delay' */
  rtDW.Delay_DSTATE_a = rtb_u_c;

  /* Update for Delay: '<S3>/Delay4' incorporates:
   *  Product: '<S3>/Product7'
   *  Product: '<S3>/Product8'
   *  Sum: '<S3>/Add7'
   */
  rtDW.Delay4_DSTATE_f = (6.6666222225185173E-6 * rtb_Vt_d + rtb_Product15_e) +
    0.99999333337777763 * rtDW.Delay4_DSTATE_f;

  /* Update for Delay: '<S3>/Delay3' */
  rtDW.Delay3_DSTATE_e = rtb_Vt_d;

  /* Update for Delay: '<S17>/Delay2' */
  rtDW.Delay2_DSTATE_h = rtb_u_p;

  /* Update for Delay: '<S17>/Delay1' */
  rtDW.Delay1_DSTATE_m = G_xiaolu;

  /* Update for Delay: '<S10>/Delay4' incorporates:
   *  Product: '<S10>/Product7'
   *  Product: '<S10>/Product8'
   *  Sum: '<S10>/Add6'
   */
  rtDW.Delay4_DSTATE_l = (1.2499843751953102E-5 * rtb_Vt_h + rtb_Product15_l) +
    0.999987500156248 * rtDW.Delay4_DSTATE_l;

  /* Update for Delay: '<S10>/Delay3' */
  rtDW.Delay3_DSTATE_cg = rtb_Vt_h;

  /* Update for Delay: '<S11>/Delay2' incorporates:
   *  Product: '<S11>/Product11'
   *  Product: '<S11>/Product12'
   *  Product: '<S11>/Product13'
   *  Product: '<S14>/Product2'
   *  Product: '<S14>/Product3'
   *  Sum: '<S11>/Add11'
   *  Sum: '<S14>/Add3'
   */
  rtDW.Delay2_DSTATE_n = ((rtDW.Product1_a * rtDW.R1 + rtDW.Product1_a * rtDW.R0)
    * 1.999992000032E-5 + 3.9999840000639995E-6 * rtDW.Divide3) + 0.999996000016
    * rtDW.Delay2_DSTATE_n;

  /* Update for Delay: '<S11>/Delay1' */
  rtDW.Delay1_DSTATE_l = rtDW.Divide3;

  /* End of Outputs for S-Function (fcgen): '<Root>/Function-Call Generator' */
}

/* Model initialize function */
void Pulse_load_9_3_2_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* SystemInitialize for S-Function (fcgen): '<Root>/Function-Call Generator' incorporates:
   *  SubSystem: '<Root>/Subsystem'
   */
  /* InitializeConditions for UnitDelay: '<S12>/Unit Delay' */
  rtDW.UnitDelay_DSTATE = 4.0E+8;

  /* InitializeConditions for Delay: '<S12>/Delay1' */
  rtDW.Delay1_DSTATE = 650.0;

  /* InitializeConditions for Delay: '<S14>/Delay1' */
  rtDW.Delay1_DSTATE_b = 0.4;

  /* InitializeConditions for Delay: '<S15>/Delay1' */
  rtDW.Delay1_DSTATE_j = 270.0;

  /* InitializeConditions for Delay: '<S6>/Delay4' */
  rtDW.Delay4_DSTATE = 40.0;

  /* InitializeConditions for Delay: '<S6>/Delay3' */
  rtDW.Delay3_DSTATE_f = 40.0;

  /* InitializeConditions for Delay: '<S12>/Delay' */
  rtDW.Delay_DSTATE_e = 10757.0;

  /* InitializeConditions for Delay: '<S17>/Delay' */
  rtDW.Delay_DSTATE_a = 550.0;

  /* InitializeConditions for Delay: '<S3>/Delay4' */
  rtDW.Delay4_DSTATE_f = 40.0;

  /* InitializeConditions for Delay: '<S3>/Delay3' */
  rtDW.Delay3_DSTATE_e = 40.0;

  /* InitializeConditions for Delay: '<S17>/Delay2' */
  rtDW.Delay2_DSTATE_h = 550.0;

  /* InitializeConditions for Delay: '<S17>/Delay1' */
  rtDW.Delay1_DSTATE_m = 1.6366;

  /* InitializeConditions for Delay: '<S10>/Delay4' */
  rtDW.Delay4_DSTATE_l = 40.0;

  /* InitializeConditions for Delay: '<S10>/Delay3' */
  rtDW.Delay3_DSTATE_cg = 40.0;

  /* InitializeConditions for Delay: '<S11>/Delay2' */
  rtDW.Delay2_DSTATE_n = 40.0;

  /* InitializeConditions for Delay: '<S11>/Delay1' */
  rtDW.Delay1_DSTATE_l = 40.0;

  /* End of SystemInitialize for S-Function (fcgen): '<Root>/Function-Call Generator' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
