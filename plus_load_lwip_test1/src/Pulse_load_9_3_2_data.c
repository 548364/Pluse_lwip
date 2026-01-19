/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Pulse_load_9_3_2_data.c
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

/* Constant parameters (default storage) */
const ConstP rtConstP = {
  /* Expression: Em
   * Referenced by: '<S14>/Em1'
   */
  { 3.5042, 3.5573, 3.6009, 3.6393, 3.6742, 3.7121, 3.7937, 3.8753, 3.97, 4.0764,
    4.1924, 3.5136, 3.5646, 3.6153, 3.6565, 3.6889, 3.7214, 3.8078, 3.8945,
    3.9859, 4.0821, 4.193 },

  /* Pooled Parameter (Expression: SOC_BP)
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  { 0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0 },

  /* Pooled Parameter (Expression: Temperature_BP)
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Capacity'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  { 293.15, 313.15 },

  /* Expression: Cap
   * Referenced by: '<S14>/Capacity'
   */
  { 0.6, 0.6 },

  /* Expression: R0
   * Referenced by: '<S14>/R0'
   */
  { 0.011448, 0.011038, 0.011281, 0.011236, 0.010959, 0.010714, 0.010698,
    0.010712, 0.010917, 0.011304, 0.011603, 0.0090006, 0.0089655, 0.0091261,
    0.0091099, 0.008957, 0.0087969, 0.0089126, 0.0090517, 0.0090444, 0.0088992,
    0.0089015 },

  /* Expression: C
   * Referenced by: '<S14>/C1'
   */
  { 2287.7, 6122.0, 18460.0, 20975.0, 15254.0, 10440.0, 13903.0, 16694.0,
    15784.0, 12165.0, 9118.0, 11897.0, 24515.0, 42098.0, 44453.0, 33098.0,
    24492.0, 32975.0, 40007.0, 35937.0, 26430.0, 24795.0 },

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S12>/3-D Lookup Table1'
   *   '<S15>/3-D Lookup Table1'
   */
  { 0.95, 0.94524999999999992, 0.9405, 0.93575, 0.93099999999999994, 0.94905,
    0.94429999999999992, 0.93955, 0.9348, 0.93004999999999993, 0.93955,
    0.94334999999999991, 0.9386, 0.93385, 0.92909999999999993,
    0.94714999999999994, 0.9423999999999999, 0.93765, 0.9329,
    0.92814999999999992, 0.94619999999999993, 0.9414499999999999, 0.9367,
    0.93195, 0.92719999999999991, 1.0, 0.995, 0.99, 0.985, 0.98, 0.999, 0.994,
    0.989, 0.984, 0.979, 0.989, 0.993, 0.988, 0.983, 0.978, 0.997, 0.992, 0.987,
    0.982, 0.977, 0.996, 0.991, 0.986, 0.981, 0.976, 0.92, 0.9154, 0.9108,
    0.9062, 0.90160000000000007, 0.91908, 0.91448000000000007, 0.90988, 0.90528,
    0.90068, 0.90988, 0.91356, 0.90896, 0.90436, 0.89976, 0.91724, 0.91264,
    0.90804000000000007, 0.90344, 0.89884, 0.91632, 0.91172000000000009, 0.90712,
    0.90252, 0.89792 },

  /* Expression: ploss_table
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { 1.49, 0.42, 0.06, 0.42, 1.49, 1.67, 0.69, 0.24, 0.69, 1.67, 2.21, 1.14, 0.78,
    1.14, 2.21, 3.1, 2.03, 1.68, 2.03, 3.1, 1.49, 0.42, 0.06, 0.42, 1.49, 1.67,
    0.69, 0.24, 0.69, 1.67, 2.21, 1.14, 0.78, 1.14, 2.21, 3.1, 2.03, 1.68, 2.03,
    3.1, 1.49, 0.42, 0.06, 0.42, 1.49, 1.67, 0.69, 0.24, 0.69, 1.67, 2.21, 1.14,
    0.78, 1.14, 2.21, 3.1, 2.03, 1.68, 2.03, 3.1 },

  /* Expression: w_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { -800.0, -400.0, 0.0, 400.0, 800.0 },

  /* Expression: T_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { 0.0, 100.0, 200.0, 300.0 },

  /* Expression: Temp_eff_bp
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { 233.15, 293.15, 373.15 },

  /* Expression: R
   * Referenced by: '<S14>/R1'
   */
  { 0.010342, 0.0067316, 0.0051156, 0.0043447, 0.0038826, 0.0034226, 0.003346,
    0.0033222, 0.0033201, 0.0032886, 0.0028114, 0.0012244, 0.0011396, 0.0012661,
    0.0012265, 0.0011163, 0.0009968, 0.0011458, 0.001345, 0.0013091, 0.0010986,
    0.0010309 },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S14>/C1'
   *   '<S14>/Em1'
   *   '<S14>/R0'
   *   '<S14>/R1'
   */
  { 10U, 1U },

  /* Computed Parameter: uDLookupTable1_maxIndex
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { 4U, 3U, 2U },

  /* Computed Parameter: uDLookupTable1_dimSizes
   * Referenced by: '<S17>/2-D Lookup Table1'
   */
  { 1U, 5U, 20U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
