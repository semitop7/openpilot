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
void err_fun(double *nom_x, double *delta_x, double *out_886744000983135759) {
   out_886744000983135759[0] = delta_x[0] + nom_x[0];
   out_886744000983135759[1] = delta_x[1] + nom_x[1];
   out_886744000983135759[2] = delta_x[2] + nom_x[2];
   out_886744000983135759[3] = delta_x[3] + nom_x[3];
   out_886744000983135759[4] = delta_x[4] + nom_x[4];
   out_886744000983135759[5] = delta_x[5] + nom_x[5];
   out_886744000983135759[6] = delta_x[6] + nom_x[6];
   out_886744000983135759[7] = delta_x[7] + nom_x[7];
   out_886744000983135759[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_944639074607122687) {
   out_944639074607122687[0] = -nom_x[0] + true_x[0];
   out_944639074607122687[1] = -nom_x[1] + true_x[1];
   out_944639074607122687[2] = -nom_x[2] + true_x[2];
   out_944639074607122687[3] = -nom_x[3] + true_x[3];
   out_944639074607122687[4] = -nom_x[4] + true_x[4];
   out_944639074607122687[5] = -nom_x[5] + true_x[5];
   out_944639074607122687[6] = -nom_x[6] + true_x[6];
   out_944639074607122687[7] = -nom_x[7] + true_x[7];
   out_944639074607122687[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7950917044003784872) {
   out_7950917044003784872[0] = 1.0;
   out_7950917044003784872[1] = 0.0;
   out_7950917044003784872[2] = 0.0;
   out_7950917044003784872[3] = 0.0;
   out_7950917044003784872[4] = 0.0;
   out_7950917044003784872[5] = 0.0;
   out_7950917044003784872[6] = 0.0;
   out_7950917044003784872[7] = 0.0;
   out_7950917044003784872[8] = 0.0;
   out_7950917044003784872[9] = 0.0;
   out_7950917044003784872[10] = 1.0;
   out_7950917044003784872[11] = 0.0;
   out_7950917044003784872[12] = 0.0;
   out_7950917044003784872[13] = 0.0;
   out_7950917044003784872[14] = 0.0;
   out_7950917044003784872[15] = 0.0;
   out_7950917044003784872[16] = 0.0;
   out_7950917044003784872[17] = 0.0;
   out_7950917044003784872[18] = 0.0;
   out_7950917044003784872[19] = 0.0;
   out_7950917044003784872[20] = 1.0;
   out_7950917044003784872[21] = 0.0;
   out_7950917044003784872[22] = 0.0;
   out_7950917044003784872[23] = 0.0;
   out_7950917044003784872[24] = 0.0;
   out_7950917044003784872[25] = 0.0;
   out_7950917044003784872[26] = 0.0;
   out_7950917044003784872[27] = 0.0;
   out_7950917044003784872[28] = 0.0;
   out_7950917044003784872[29] = 0.0;
   out_7950917044003784872[30] = 1.0;
   out_7950917044003784872[31] = 0.0;
   out_7950917044003784872[32] = 0.0;
   out_7950917044003784872[33] = 0.0;
   out_7950917044003784872[34] = 0.0;
   out_7950917044003784872[35] = 0.0;
   out_7950917044003784872[36] = 0.0;
   out_7950917044003784872[37] = 0.0;
   out_7950917044003784872[38] = 0.0;
   out_7950917044003784872[39] = 0.0;
   out_7950917044003784872[40] = 1.0;
   out_7950917044003784872[41] = 0.0;
   out_7950917044003784872[42] = 0.0;
   out_7950917044003784872[43] = 0.0;
   out_7950917044003784872[44] = 0.0;
   out_7950917044003784872[45] = 0.0;
   out_7950917044003784872[46] = 0.0;
   out_7950917044003784872[47] = 0.0;
   out_7950917044003784872[48] = 0.0;
   out_7950917044003784872[49] = 0.0;
   out_7950917044003784872[50] = 1.0;
   out_7950917044003784872[51] = 0.0;
   out_7950917044003784872[52] = 0.0;
   out_7950917044003784872[53] = 0.0;
   out_7950917044003784872[54] = 0.0;
   out_7950917044003784872[55] = 0.0;
   out_7950917044003784872[56] = 0.0;
   out_7950917044003784872[57] = 0.0;
   out_7950917044003784872[58] = 0.0;
   out_7950917044003784872[59] = 0.0;
   out_7950917044003784872[60] = 1.0;
   out_7950917044003784872[61] = 0.0;
   out_7950917044003784872[62] = 0.0;
   out_7950917044003784872[63] = 0.0;
   out_7950917044003784872[64] = 0.0;
   out_7950917044003784872[65] = 0.0;
   out_7950917044003784872[66] = 0.0;
   out_7950917044003784872[67] = 0.0;
   out_7950917044003784872[68] = 0.0;
   out_7950917044003784872[69] = 0.0;
   out_7950917044003784872[70] = 1.0;
   out_7950917044003784872[71] = 0.0;
   out_7950917044003784872[72] = 0.0;
   out_7950917044003784872[73] = 0.0;
   out_7950917044003784872[74] = 0.0;
   out_7950917044003784872[75] = 0.0;
   out_7950917044003784872[76] = 0.0;
   out_7950917044003784872[77] = 0.0;
   out_7950917044003784872[78] = 0.0;
   out_7950917044003784872[79] = 0.0;
   out_7950917044003784872[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2011891347940095399) {
   out_2011891347940095399[0] = state[0];
   out_2011891347940095399[1] = state[1];
   out_2011891347940095399[2] = state[2];
   out_2011891347940095399[3] = state[3];
   out_2011891347940095399[4] = state[4];
   out_2011891347940095399[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_2011891347940095399[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2011891347940095399[7] = state[7];
   out_2011891347940095399[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2546555932879538430) {
   out_2546555932879538430[0] = 1;
   out_2546555932879538430[1] = 0;
   out_2546555932879538430[2] = 0;
   out_2546555932879538430[3] = 0;
   out_2546555932879538430[4] = 0;
   out_2546555932879538430[5] = 0;
   out_2546555932879538430[6] = 0;
   out_2546555932879538430[7] = 0;
   out_2546555932879538430[8] = 0;
   out_2546555932879538430[9] = 0;
   out_2546555932879538430[10] = 1;
   out_2546555932879538430[11] = 0;
   out_2546555932879538430[12] = 0;
   out_2546555932879538430[13] = 0;
   out_2546555932879538430[14] = 0;
   out_2546555932879538430[15] = 0;
   out_2546555932879538430[16] = 0;
   out_2546555932879538430[17] = 0;
   out_2546555932879538430[18] = 0;
   out_2546555932879538430[19] = 0;
   out_2546555932879538430[20] = 1;
   out_2546555932879538430[21] = 0;
   out_2546555932879538430[22] = 0;
   out_2546555932879538430[23] = 0;
   out_2546555932879538430[24] = 0;
   out_2546555932879538430[25] = 0;
   out_2546555932879538430[26] = 0;
   out_2546555932879538430[27] = 0;
   out_2546555932879538430[28] = 0;
   out_2546555932879538430[29] = 0;
   out_2546555932879538430[30] = 1;
   out_2546555932879538430[31] = 0;
   out_2546555932879538430[32] = 0;
   out_2546555932879538430[33] = 0;
   out_2546555932879538430[34] = 0;
   out_2546555932879538430[35] = 0;
   out_2546555932879538430[36] = 0;
   out_2546555932879538430[37] = 0;
   out_2546555932879538430[38] = 0;
   out_2546555932879538430[39] = 0;
   out_2546555932879538430[40] = 1;
   out_2546555932879538430[41] = 0;
   out_2546555932879538430[42] = 0;
   out_2546555932879538430[43] = 0;
   out_2546555932879538430[44] = 0;
   out_2546555932879538430[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2546555932879538430[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2546555932879538430[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2546555932879538430[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2546555932879538430[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2546555932879538430[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2546555932879538430[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2546555932879538430[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2546555932879538430[53] = -9.8100000000000005*dt;
   out_2546555932879538430[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2546555932879538430[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2546555932879538430[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2546555932879538430[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2546555932879538430[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2546555932879538430[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2546555932879538430[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2546555932879538430[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2546555932879538430[62] = 0;
   out_2546555932879538430[63] = 0;
   out_2546555932879538430[64] = 0;
   out_2546555932879538430[65] = 0;
   out_2546555932879538430[66] = 0;
   out_2546555932879538430[67] = 0;
   out_2546555932879538430[68] = 0;
   out_2546555932879538430[69] = 0;
   out_2546555932879538430[70] = 1;
   out_2546555932879538430[71] = 0;
   out_2546555932879538430[72] = 0;
   out_2546555932879538430[73] = 0;
   out_2546555932879538430[74] = 0;
   out_2546555932879538430[75] = 0;
   out_2546555932879538430[76] = 0;
   out_2546555932879538430[77] = 0;
   out_2546555932879538430[78] = 0;
   out_2546555932879538430[79] = 0;
   out_2546555932879538430[80] = 1;
}
void h_25(double *state, double *unused, double *out_1305028735981976704) {
   out_1305028735981976704[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1242271181908452365) {
   out_1242271181908452365[0] = 0;
   out_1242271181908452365[1] = 0;
   out_1242271181908452365[2] = 0;
   out_1242271181908452365[3] = 0;
   out_1242271181908452365[4] = 0;
   out_1242271181908452365[5] = 0;
   out_1242271181908452365[6] = 1;
   out_1242271181908452365[7] = 0;
   out_1242271181908452365[8] = 0;
}
void h_24(double *state, double *unused, double *out_2953563750869838958) {
   out_2953563750869838958[0] = state[4];
   out_2953563750869838958[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3414920780913951931) {
   out_3414920780913951931[0] = 0;
   out_3414920780913951931[1] = 0;
   out_3414920780913951931[2] = 0;
   out_3414920780913951931[3] = 0;
   out_3414920780913951931[4] = 1;
   out_3414920780913951931[5] = 0;
   out_3414920780913951931[6] = 0;
   out_3414920780913951931[7] = 0;
   out_3414920780913951931[8] = 0;
   out_3414920780913951931[9] = 0;
   out_3414920780913951931[10] = 0;
   out_3414920780913951931[11] = 0;
   out_3414920780913951931[12] = 0;
   out_3414920780913951931[13] = 0;
   out_3414920780913951931[14] = 1;
   out_3414920780913951931[15] = 0;
   out_3414920780913951931[16] = 0;
   out_3414920780913951931[17] = 0;
}
void h_30(double *state, double *unused, double *out_6379763976441390923) {
   out_6379763976441390923[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5674419159583164390) {
   out_5674419159583164390[0] = 0;
   out_5674419159583164390[1] = 0;
   out_5674419159583164390[2] = 0;
   out_5674419159583164390[3] = 0;
   out_5674419159583164390[4] = 1;
   out_5674419159583164390[5] = 0;
   out_5674419159583164390[6] = 0;
   out_5674419159583164390[7] = 0;
   out_5674419159583164390[8] = 0;
}
void h_26(double *state, double *unused, double *out_3775358655632693272) {
   out_3775358655632693272[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4983774500782508589) {
   out_4983774500782508589[0] = 0;
   out_4983774500782508589[1] = 0;
   out_4983774500782508589[2] = 0;
   out_4983774500782508589[3] = 0;
   out_4983774500782508589[4] = 0;
   out_4983774500782508589[5] = 0;
   out_4983774500782508589[6] = 0;
   out_4983774500782508589[7] = 1;
   out_4983774500782508589[8] = 0;
}
void h_27(double *state, double *unused, double *out_6449918799097624241) {
   out_6449918799097624241[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3499655847782739479) {
   out_3499655847782739479[0] = 0;
   out_3499655847782739479[1] = 0;
   out_3499655847782739479[2] = 0;
   out_3499655847782739479[3] = 1;
   out_3499655847782739479[4] = 0;
   out_3499655847782739479[5] = 0;
   out_3499655847782739479[6] = 0;
   out_3499655847782739479[7] = 0;
   out_3499655847782739479[8] = 0;
}
void h_29(double *state, double *unused, double *out_6725112861382130130) {
   out_6725112861382130130[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1786293120913188446) {
   out_1786293120913188446[0] = 0;
   out_1786293120913188446[1] = 1;
   out_1786293120913188446[2] = 0;
   out_1786293120913188446[3] = 0;
   out_1786293120913188446[4] = 0;
   out_1786293120913188446[5] = 0;
   out_1786293120913188446[6] = 0;
   out_1786293120913188446[7] = 0;
   out_1786293120913188446[8] = 0;
}
void h_28(double *state, double *unused, double *out_6995152006951081730) {
   out_6995152006951081730[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3296105896156342128) {
   out_3296105896156342128[0] = 1;
   out_3296105896156342128[1] = 0;
   out_3296105896156342128[2] = 0;
   out_3296105896156342128[3] = 0;
   out_3296105896156342128[4] = 0;
   out_3296105896156342128[5] = 0;
   out_3296105896156342128[6] = 0;
   out_3296105896156342128[7] = 0;
   out_3296105896156342128[8] = 0;
}
void h_31(double *state, double *unused, double *out_8501837861009033028) {
   out_8501837861009033028[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1211625220031491937) {
   out_1211625220031491937[0] = 0;
   out_1211625220031491937[1] = 0;
   out_1211625220031491937[2] = 0;
   out_1211625220031491937[3] = 0;
   out_1211625220031491937[4] = 0;
   out_1211625220031491937[5] = 0;
   out_1211625220031491937[6] = 0;
   out_1211625220031491937[7] = 0;
   out_1211625220031491937[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_886744000983135759) {
  err_fun(nom_x, delta_x, out_886744000983135759);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_944639074607122687) {
  inv_err_fun(nom_x, true_x, out_944639074607122687);
}
void car_H_mod_fun(double *state, double *out_7950917044003784872) {
  H_mod_fun(state, out_7950917044003784872);
}
void car_f_fun(double *state, double dt, double *out_2011891347940095399) {
  f_fun(state,  dt, out_2011891347940095399);
}
void car_F_fun(double *state, double dt, double *out_2546555932879538430) {
  F_fun(state,  dt, out_2546555932879538430);
}
void car_h_25(double *state, double *unused, double *out_1305028735981976704) {
  h_25(state, unused, out_1305028735981976704);
}
void car_H_25(double *state, double *unused, double *out_1242271181908452365) {
  H_25(state, unused, out_1242271181908452365);
}
void car_h_24(double *state, double *unused, double *out_2953563750869838958) {
  h_24(state, unused, out_2953563750869838958);
}
void car_H_24(double *state, double *unused, double *out_3414920780913951931) {
  H_24(state, unused, out_3414920780913951931);
}
void car_h_30(double *state, double *unused, double *out_6379763976441390923) {
  h_30(state, unused, out_6379763976441390923);
}
void car_H_30(double *state, double *unused, double *out_5674419159583164390) {
  H_30(state, unused, out_5674419159583164390);
}
void car_h_26(double *state, double *unused, double *out_3775358655632693272) {
  h_26(state, unused, out_3775358655632693272);
}
void car_H_26(double *state, double *unused, double *out_4983774500782508589) {
  H_26(state, unused, out_4983774500782508589);
}
void car_h_27(double *state, double *unused, double *out_6449918799097624241) {
  h_27(state, unused, out_6449918799097624241);
}
void car_H_27(double *state, double *unused, double *out_3499655847782739479) {
  H_27(state, unused, out_3499655847782739479);
}
void car_h_29(double *state, double *unused, double *out_6725112861382130130) {
  h_29(state, unused, out_6725112861382130130);
}
void car_H_29(double *state, double *unused, double *out_1786293120913188446) {
  H_29(state, unused, out_1786293120913188446);
}
void car_h_28(double *state, double *unused, double *out_6995152006951081730) {
  h_28(state, unused, out_6995152006951081730);
}
void car_H_28(double *state, double *unused, double *out_3296105896156342128) {
  H_28(state, unused, out_3296105896156342128);
}
void car_h_31(double *state, double *unused, double *out_8501837861009033028) {
  h_31(state, unused, out_8501837861009033028);
}
void car_H_31(double *state, double *unused, double *out_1211625220031491937) {
  H_31(state, unused, out_1211625220031491937);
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
