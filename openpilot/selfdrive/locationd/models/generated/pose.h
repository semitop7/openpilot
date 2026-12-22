#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2445015302538404583);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5205037265155441451);
void pose_H_mod_fun(double *state, double *out_8350303718465340662);
void pose_f_fun(double *state, double dt, double *out_4093312174295982683);
void pose_F_fun(double *state, double dt, double *out_6328896915899030950);
void pose_h_4(double *state, double *unused, double *out_3885480977496882735);
void pose_H_4(double *state, double *unused, double *out_7596142716410628055);
void pose_h_10(double *state, double *unused, double *out_5033108048223406375);
void pose_H_10(double *state, double *unused, double *out_3099917749930646517);
void pose_h_13(double *state, double *unused, double *out_2935052420330556100);
void pose_H_13(double *state, double *unused, double *out_4383868891078295254);
void pose_h_14(double *state, double *unused, double *out_7460538762260239532);
void pose_H_14(double *state, double *unused, double *out_7767812925003551265);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}