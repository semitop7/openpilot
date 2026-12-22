#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6708435745462895230);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4569324945597319800);
void pose_H_mod_fun(double *state, double *out_4477476962061409293);
void pose_f_fun(double *state, double dt, double *out_3562404136152421253);
void pose_F_fun(double *state, double dt, double *out_943040782349454985);
void pose_h_4(double *state, double *unused, double *out_7389796664163867018);
void pose_H_4(double *state, double *unused, double *out_4260719270021579845);
void pose_h_10(double *state, double *unused, double *out_7069663932313445019);
void pose_H_10(double *state, double *unused, double *out_5112678094950512916);
void pose_h_13(double *state, double *unused, double *out_3115106530276370463);
void pose_H_13(double *state, double *unused, double *out_7472993095353912646);
void pose_h_14(double *state, double *unused, double *out_5077183109322591316);
void pose_H_14(double *state, double *unused, double *out_1177930837726207549);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}