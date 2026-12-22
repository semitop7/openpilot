#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7134159227937783333) {
   out_7134159227937783333[0] = delta_x[0] + nom_x[0];
   out_7134159227937783333[1] = delta_x[1] + nom_x[1];
   out_7134159227937783333[2] = delta_x[2] + nom_x[2];
   out_7134159227937783333[3] = delta_x[3] + nom_x[3];
   out_7134159227937783333[4] = delta_x[4] + nom_x[4];
   out_7134159227937783333[5] = delta_x[5] + nom_x[5];
   out_7134159227937783333[6] = delta_x[6] + nom_x[6];
   out_7134159227937783333[7] = delta_x[7] + nom_x[7];
   out_7134159227937783333[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4189287974749805278) {
   out_4189287974749805278[0] = -nom_x[0] + true_x[0];
   out_4189287974749805278[1] = -nom_x[1] + true_x[1];
   out_4189287974749805278[2] = -nom_x[2] + true_x[2];
   out_4189287974749805278[3] = -nom_x[3] + true_x[3];
   out_4189287974749805278[4] = -nom_x[4] + true_x[4];
   out_4189287974749805278[5] = -nom_x[5] + true_x[5];
   out_4189287974749805278[6] = -nom_x[6] + true_x[6];
   out_4189287974749805278[7] = -nom_x[7] + true_x[7];
   out_4189287974749805278[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8459768018139302532) {
   out_8459768018139302532[0] = 1.0;
   out_8459768018139302532[1] = 0.0;
   out_8459768018139302532[2] = 0.0;
   out_8459768018139302532[3] = 0.0;
   out_8459768018139302532[4] = 0.0;
   out_8459768018139302532[5] = 0.0;
   out_8459768018139302532[6] = 0.0;
   out_8459768018139302532[7] = 0.0;
   out_8459768018139302532[8] = 0.0;
   out_8459768018139302532[9] = 0.0;
   out_8459768018139302532[10] = 1.0;
   out_8459768018139302532[11] = 0.0;
   out_8459768018139302532[12] = 0.0;
   out_8459768018139302532[13] = 0.0;
   out_8459768018139302532[14] = 0.0;
   out_8459768018139302532[15] = 0.0;
   out_8459768018139302532[16] = 0.0;
   out_8459768018139302532[17] = 0.0;
   out_8459768018139302532[18] = 0.0;
   out_8459768018139302532[19] = 0.0;
   out_8459768018139302532[20] = 1.0;
   out_8459768018139302532[21] = 0.0;
   out_8459768018139302532[22] = 0.0;
   out_8459768018139302532[23] = 0.0;
   out_8459768018139302532[24] = 0.0;
   out_8459768018139302532[25] = 0.0;
   out_8459768018139302532[26] = 0.0;
   out_8459768018139302532[27] = 0.0;
   out_8459768018139302532[28] = 0.0;
   out_8459768018139302532[29] = 0.0;
   out_8459768018139302532[30] = 1.0;
   out_8459768018139302532[31] = 0.0;
   out_8459768018139302532[32] = 0.0;
   out_8459768018139302532[33] = 0.0;
   out_8459768018139302532[34] = 0.0;
   out_8459768018139302532[35] = 0.0;
   out_8459768018139302532[36] = 0.0;
   out_8459768018139302532[37] = 0.0;
   out_8459768018139302532[38] = 0.0;
   out_8459768018139302532[39] = 0.0;
   out_8459768018139302532[40] = 1.0;
   out_8459768018139302532[41] = 0.0;
   out_8459768018139302532[42] = 0.0;
   out_8459768018139302532[43] = 0.0;
   out_8459768018139302532[44] = 0.0;
   out_8459768018139302532[45] = 0.0;
   out_8459768018139302532[46] = 0.0;
   out_8459768018139302532[47] = 0.0;
   out_8459768018139302532[48] = 0.0;
   out_8459768018139302532[49] = 0.0;
   out_8459768018139302532[50] = 1.0;
   out_8459768018139302532[51] = 0.0;
   out_8459768018139302532[52] = 0.0;
   out_8459768018139302532[53] = 0.0;
   out_8459768018139302532[54] = 0.0;
   out_8459768018139302532[55] = 0.0;
   out_8459768018139302532[56] = 0.0;
   out_8459768018139302532[57] = 0.0;
   out_8459768018139302532[58] = 0.0;
   out_8459768018139302532[59] = 0.0;
   out_8459768018139302532[60] = 1.0;
   out_8459768018139302532[61] = 0.0;
   out_8459768018139302532[62] = 0.0;
   out_8459768018139302532[63] = 0.0;
   out_8459768018139302532[64] = 0.0;
   out_8459768018139302532[65] = 0.0;
   out_8459768018139302532[66] = 0.0;
   out_8459768018139302532[67] = 0.0;
   out_8459768018139302532[68] = 0.0;
   out_8459768018139302532[69] = 0.0;
   out_8459768018139302532[70] = 1.0;
   out_8459768018139302532[71] = 0.0;
   out_8459768018139302532[72] = 0.0;
   out_8459768018139302532[73] = 0.0;
   out_8459768018139302532[74] = 0.0;
   out_8459768018139302532[75] = 0.0;
   out_8459768018139302532[76] = 0.0;
   out_8459768018139302532[77] = 0.0;
   out_8459768018139302532[78] = 0.0;
   out_8459768018139302532[79] = 0.0;
   out_8459768018139302532[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8011429851360486904) {
   out_8011429851360486904[0] = state[0];
   out_8011429851360486904[1] = state[1];
   out_8011429851360486904[2] = state[2];
   out_8011429851360486904[3] = state[3];
   out_8011429851360486904[4] = state[4];
   out_8011429851360486904[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_8011429851360486904[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8011429851360486904[7] = state[7];
   out_8011429851360486904[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3325921800242002828) {
   out_3325921800242002828[0] = 1;
   out_3325921800242002828[1] = 0;
   out_3325921800242002828[2] = 0;
   out_3325921800242002828[3] = 0;
   out_3325921800242002828[4] = 0;
   out_3325921800242002828[5] = 0;
   out_3325921800242002828[6] = 0;
   out_3325921800242002828[7] = 0;
   out_3325921800242002828[8] = 0;
   out_3325921800242002828[9] = 0;
   out_3325921800242002828[10] = 1;
   out_3325921800242002828[11] = 0;
   out_3325921800242002828[12] = 0;
   out_3325921800242002828[13] = 0;
   out_3325921800242002828[14] = 0;
   out_3325921800242002828[15] = 0;
   out_3325921800242002828[16] = 0;
   out_3325921800242002828[17] = 0;
   out_3325921800242002828[18] = 0;
   out_3325921800242002828[19] = 0;
   out_3325921800242002828[20] = 1;
   out_3325921800242002828[21] = 0;
   out_3325921800242002828[22] = 0;
   out_3325921800242002828[23] = 0;
   out_3325921800242002828[24] = 0;
   out_3325921800242002828[25] = 0;
   out_3325921800242002828[26] = 0;
   out_3325921800242002828[27] = 0;
   out_3325921800242002828[28] = 0;
   out_3325921800242002828[29] = 0;
   out_3325921800242002828[30] = 1;
   out_3325921800242002828[31] = 0;
   out_3325921800242002828[32] = 0;
   out_3325921800242002828[33] = 0;
   out_3325921800242002828[34] = 0;
   out_3325921800242002828[35] = 0;
   out_3325921800242002828[36] = 0;
   out_3325921800242002828[37] = 0;
   out_3325921800242002828[38] = 0;
   out_3325921800242002828[39] = 0;
   out_3325921800242002828[40] = 1;
   out_3325921800242002828[41] = 0;
   out_3325921800242002828[42] = 0;
   out_3325921800242002828[43] = 0;
   out_3325921800242002828[44] = 0;
   out_3325921800242002828[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_3325921800242002828[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_3325921800242002828[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_3325921800242002828[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_3325921800242002828[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_3325921800242002828[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_3325921800242002828[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_3325921800242002828[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_3325921800242002828[53] = -9.8100000000000005*dt;
   out_3325921800242002828[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3325921800242002828[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3325921800242002828[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3325921800242002828[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3325921800242002828[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3325921800242002828[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3325921800242002828[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3325921800242002828[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3325921800242002828[62] = 0;
   out_3325921800242002828[63] = 0;
   out_3325921800242002828[64] = 0;
   out_3325921800242002828[65] = 0;
   out_3325921800242002828[66] = 0;
   out_3325921800242002828[67] = 0;
   out_3325921800242002828[68] = 0;
   out_3325921800242002828[69] = 0;
   out_3325921800242002828[70] = 1;
   out_3325921800242002828[71] = 0;
   out_3325921800242002828[72] = 0;
   out_3325921800242002828[73] = 0;
   out_3325921800242002828[74] = 0;
   out_3325921800242002828[75] = 0;
   out_3325921800242002828[76] = 0;
   out_3325921800242002828[77] = 0;
   out_3325921800242002828[78] = 0;
   out_3325921800242002828[79] = 0;
   out_3325921800242002828[80] = 1;
}
void h_25(double *state, double *unused, double *out_4814966768617694276) {
   out_4814966768617694276[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2065638022596389279) {
   out_2065638022596389279[0] = 0;
   out_2065638022596389279[1] = 0;
   out_2065638022596389279[2] = 0;
   out_2065638022596389279[3] = 0;
   out_2065638022596389279[4] = 0;
   out_2065638022596389279[5] = 0;
   out_2065638022596389279[6] = 1;
   out_2065638022596389279[7] = 0;
   out_2065638022596389279[8] = 0;
}
void h_24(double *state, double *unused, double *out_2770565828196483652) {
   out_2770565828196483652[0] = state[4];
   out_2770565828196483652[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1492287576205933857) {
   out_1492287576205933857[0] = 0;
   out_1492287576205933857[1] = 0;
   out_1492287576205933857[2] = 0;
   out_1492287576205933857[3] = 0;
   out_1492287576205933857[4] = 1;
   out_1492287576205933857[5] = 0;
   out_1492287576205933857[6] = 0;
   out_1492287576205933857[7] = 0;
   out_1492287576205933857[8] = 0;
   out_1492287576205933857[9] = 0;
   out_1492287576205933857[10] = 0;
   out_1492287576205933857[11] = 0;
   out_1492287576205933857[12] = 0;
   out_1492287576205933857[13] = 0;
   out_1492287576205933857[14] = 1;
   out_1492287576205933857[15] = 0;
   out_1492287576205933857[16] = 0;
   out_1492287576205933857[17] = 0;
}
void h_30(double *state, double *unused, double *out_3824910708100847608) {
   out_3824910708100847608[0] = state[4];
}
void H_30(double *state, double *unused, double *out_452694935910859348) {
   out_452694935910859348[0] = 0;
   out_452694935910859348[1] = 0;
   out_452694935910859348[2] = 0;
   out_452694935910859348[3] = 0;
   out_452694935910859348[4] = 1;
   out_452694935910859348[5] = 0;
   out_452694935910859348[6] = 0;
   out_452694935910859348[7] = 0;
   out_452694935910859348[8] = 0;
}
void h_26(double *state, double *unused, double *out_8826583975761693253) {
   out_8826583975761693253[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5807141341470445503) {
   out_5807141341470445503[0] = 0;
   out_5807141341470445503[1] = 0;
   out_5807141341470445503[2] = 0;
   out_5807141341470445503[3] = 0;
   out_5807141341470445503[4] = 0;
   out_5807141341470445503[5] = 0;
   out_5807141341470445503[6] = 0;
   out_5807141341470445503[7] = 1;
   out_5807141341470445503[8] = 0;
}
void h_27(double *state, double *unused, double *out_5043614623287015932) {
   out_5043614623287015932[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1722068375889565563) {
   out_1722068375889565563[0] = 0;
   out_1722068375889565563[1] = 0;
   out_1722068375889565563[2] = 0;
   out_1722068375889565563[3] = 1;
   out_1722068375889565563[4] = 0;
   out_1722068375889565563[5] = 0;
   out_1722068375889565563[6] = 0;
   out_1722068375889565563[7] = 0;
   out_1722068375889565563[8] = 0;
}
void h_29(double *state, double *unused, double *out_4768420561002510043) {
   out_4768420561002510043[0] = state[1];
}
void H_29(double *state, double *unused, double *out_962926280225251532) {
   out_962926280225251532[0] = 0;
   out_962926280225251532[1] = 1;
   out_962926280225251532[2] = 0;
   out_962926280225251532[3] = 0;
   out_962926280225251532[4] = 0;
   out_962926280225251532[5] = 0;
   out_962926280225251532[6] = 0;
   out_962926280225251532[7] = 0;
   out_962926280225251532[8] = 0;
}
void h_28(double *state, double *unused, double *out_4440298738610538415) {
   out_4440298738610538415[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4119472736844279042) {
   out_4119472736844279042[0] = 1;
   out_4119472736844279042[1] = 0;
   out_4119472736844279042[2] = 0;
   out_4119472736844279042[3] = 0;
   out_4119472736844279042[4] = 0;
   out_4119472736844279042[5] = 0;
   out_4119472736844279042[6] = 0;
   out_4119472736844279042[7] = 0;
   out_4119472736844279042[8] = 0;
}
void h_31(double *state, double *unused, double *out_4764006654507667689) {
   out_4764006654507667689[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6433349443703796979) {
   out_6433349443703796979[0] = 0;
   out_6433349443703796979[1] = 0;
   out_6433349443703796979[2] = 0;
   out_6433349443703796979[3] = 0;
   out_6433349443703796979[4] = 0;
   out_6433349443703796979[5] = 0;
   out_6433349443703796979[6] = 0;
   out_6433349443703796979[7] = 0;
   out_6433349443703796979[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7134159227937783333) {
  err_fun(nom_x, delta_x, out_7134159227937783333);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4189287974749805278) {
  inv_err_fun(nom_x, true_x, out_4189287974749805278);
}
void car_H_mod_fun(double *state, double *out_8459768018139302532) {
  H_mod_fun(state, out_8459768018139302532);
}
void car_f_fun(double *state, double dt, double *out_8011429851360486904) {
  f_fun(state,  dt, out_8011429851360486904);
}
void car_F_fun(double *state, double dt, double *out_3325921800242002828) {
  F_fun(state,  dt, out_3325921800242002828);
}
void car_h_25(double *state, double *unused, double *out_4814966768617694276) {
  h_25(state, unused, out_4814966768617694276);
}
void car_H_25(double *state, double *unused, double *out_2065638022596389279) {
  H_25(state, unused, out_2065638022596389279);
}
void car_h_24(double *state, double *unused, double *out_2770565828196483652) {
  h_24(state, unused, out_2770565828196483652);
}
void car_H_24(double *state, double *unused, double *out_1492287576205933857) {
  H_24(state, unused, out_1492287576205933857);
}
void car_h_30(double *state, double *unused, double *out_3824910708100847608) {
  h_30(state, unused, out_3824910708100847608);
}
void car_H_30(double *state, double *unused, double *out_452694935910859348) {
  H_30(state, unused, out_452694935910859348);
}
void car_h_26(double *state, double *unused, double *out_8826583975761693253) {
  h_26(state, unused, out_8826583975761693253);
}
void car_H_26(double *state, double *unused, double *out_5807141341470445503) {
  H_26(state, unused, out_5807141341470445503);
}
void car_h_27(double *state, double *unused, double *out_5043614623287015932) {
  h_27(state, unused, out_5043614623287015932);
}
void car_H_27(double *state, double *unused, double *out_1722068375889565563) {
  H_27(state, unused, out_1722068375889565563);
}
void car_h_29(double *state, double *unused, double *out_4768420561002510043) {
  h_29(state, unused, out_4768420561002510043);
}
void car_H_29(double *state, double *unused, double *out_962926280225251532) {
  H_29(state, unused, out_962926280225251532);
}
void car_h_28(double *state, double *unused, double *out_4440298738610538415) {
  h_28(state, unused, out_4440298738610538415);
}
void car_H_28(double *state, double *unused, double *out_4119472736844279042) {
  H_28(state, unused, out_4119472736844279042);
}
void car_h_31(double *state, double *unused, double *out_4764006654507667689) {
  h_31(state, unused, out_4764006654507667689);
}
void car_H_31(double *state, double *unused, double *out_6433349443703796979) {
  H_31(state, unused, out_6433349443703796979);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
