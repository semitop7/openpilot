#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_886744000983135759);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_944639074607122687);
void car_H_mod_fun(double *state, double *out_7950917044003784872);
void car_f_fun(double *state, double dt, double *out_2011891347940095399);
void car_F_fun(double *state, double dt, double *out_2546555932879538430);
void car_h_25(double *state, double *unused, double *out_1305028735981976704);
void car_H_25(double *state, double *unused, double *out_1242271181908452365);
void car_h_24(double *state, double *unused, double *out_2953563750869838958);
void car_H_24(double *state, double *unused, double *out_3414920780913951931);
void car_h_30(double *state, double *unused, double *out_6379763976441390923);
void car_H_30(double *state, double *unused, double *out_5674419159583164390);
void car_h_26(double *state, double *unused, double *out_3775358655632693272);
void car_H_26(double *state, double *unused, double *out_4983774500782508589);
void car_h_27(double *state, double *unused, double *out_6449918799097624241);
void car_H_27(double *state, double *unused, double *out_3499655847782739479);
void car_h_29(double *state, double *unused, double *out_6725112861382130130);
void car_H_29(double *state, double *unused, double *out_1786293120913188446);
void car_h_28(double *state, double *unused, double *out_6995152006951081730);
void car_H_28(double *state, double *unused, double *out_3296105896156342128);
void car_h_31(double *state, double *unused, double *out_8501837861009033028);
void car_H_31(double *state, double *unused, double *out_1211625220031491937);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}