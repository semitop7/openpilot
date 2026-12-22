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
void car_err_fun(double *nom_x, double *delta_x, double *out_7134159227937783333);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4189287974749805278);
void car_H_mod_fun(double *state, double *out_8459768018139302532);
void car_f_fun(double *state, double dt, double *out_8011429851360486904);
void car_F_fun(double *state, double dt, double *out_3325921800242002828);
void car_h_25(double *state, double *unused, double *out_4814966768617694276);
void car_H_25(double *state, double *unused, double *out_2065638022596389279);
void car_h_24(double *state, double *unused, double *out_2770565828196483652);
void car_H_24(double *state, double *unused, double *out_1492287576205933857);
void car_h_30(double *state, double *unused, double *out_3824910708100847608);
void car_H_30(double *state, double *unused, double *out_452694935910859348);
void car_h_26(double *state, double *unused, double *out_8826583975761693253);
void car_H_26(double *state, double *unused, double *out_5807141341470445503);
void car_h_27(double *state, double *unused, double *out_5043614623287015932);
void car_H_27(double *state, double *unused, double *out_1722068375889565563);
void car_h_29(double *state, double *unused, double *out_4768420561002510043);
void car_H_29(double *state, double *unused, double *out_962926280225251532);
void car_h_28(double *state, double *unused, double *out_4440298738610538415);
void car_H_28(double *state, double *unused, double *out_4119472736844279042);
void car_h_31(double *state, double *unused, double *out_4764006654507667689);
void car_H_31(double *state, double *unused, double *out_6433349443703796979);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}