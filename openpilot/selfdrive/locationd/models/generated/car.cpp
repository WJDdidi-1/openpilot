#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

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
void err_fun(double *nom_x, double *delta_x, double *out_3466678761338359201) {
   out_3466678761338359201[0] = delta_x[0] + nom_x[0];
   out_3466678761338359201[1] = delta_x[1] + nom_x[1];
   out_3466678761338359201[2] = delta_x[2] + nom_x[2];
   out_3466678761338359201[3] = delta_x[3] + nom_x[3];
   out_3466678761338359201[4] = delta_x[4] + nom_x[4];
   out_3466678761338359201[5] = delta_x[5] + nom_x[5];
   out_3466678761338359201[6] = delta_x[6] + nom_x[6];
   out_3466678761338359201[7] = delta_x[7] + nom_x[7];
   out_3466678761338359201[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5553956639329172895) {
   out_5553956639329172895[0] = -nom_x[0] + true_x[0];
   out_5553956639329172895[1] = -nom_x[1] + true_x[1];
   out_5553956639329172895[2] = -nom_x[2] + true_x[2];
   out_5553956639329172895[3] = -nom_x[3] + true_x[3];
   out_5553956639329172895[4] = -nom_x[4] + true_x[4];
   out_5553956639329172895[5] = -nom_x[5] + true_x[5];
   out_5553956639329172895[6] = -nom_x[6] + true_x[6];
   out_5553956639329172895[7] = -nom_x[7] + true_x[7];
   out_5553956639329172895[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4373154875101647868) {
   out_4373154875101647868[0] = 1.0;
   out_4373154875101647868[1] = 0.0;
   out_4373154875101647868[2] = 0.0;
   out_4373154875101647868[3] = 0.0;
   out_4373154875101647868[4] = 0.0;
   out_4373154875101647868[5] = 0.0;
   out_4373154875101647868[6] = 0.0;
   out_4373154875101647868[7] = 0.0;
   out_4373154875101647868[8] = 0.0;
   out_4373154875101647868[9] = 0.0;
   out_4373154875101647868[10] = 1.0;
   out_4373154875101647868[11] = 0.0;
   out_4373154875101647868[12] = 0.0;
   out_4373154875101647868[13] = 0.0;
   out_4373154875101647868[14] = 0.0;
   out_4373154875101647868[15] = 0.0;
   out_4373154875101647868[16] = 0.0;
   out_4373154875101647868[17] = 0.0;
   out_4373154875101647868[18] = 0.0;
   out_4373154875101647868[19] = 0.0;
   out_4373154875101647868[20] = 1.0;
   out_4373154875101647868[21] = 0.0;
   out_4373154875101647868[22] = 0.0;
   out_4373154875101647868[23] = 0.0;
   out_4373154875101647868[24] = 0.0;
   out_4373154875101647868[25] = 0.0;
   out_4373154875101647868[26] = 0.0;
   out_4373154875101647868[27] = 0.0;
   out_4373154875101647868[28] = 0.0;
   out_4373154875101647868[29] = 0.0;
   out_4373154875101647868[30] = 1.0;
   out_4373154875101647868[31] = 0.0;
   out_4373154875101647868[32] = 0.0;
   out_4373154875101647868[33] = 0.0;
   out_4373154875101647868[34] = 0.0;
   out_4373154875101647868[35] = 0.0;
   out_4373154875101647868[36] = 0.0;
   out_4373154875101647868[37] = 0.0;
   out_4373154875101647868[38] = 0.0;
   out_4373154875101647868[39] = 0.0;
   out_4373154875101647868[40] = 1.0;
   out_4373154875101647868[41] = 0.0;
   out_4373154875101647868[42] = 0.0;
   out_4373154875101647868[43] = 0.0;
   out_4373154875101647868[44] = 0.0;
   out_4373154875101647868[45] = 0.0;
   out_4373154875101647868[46] = 0.0;
   out_4373154875101647868[47] = 0.0;
   out_4373154875101647868[48] = 0.0;
   out_4373154875101647868[49] = 0.0;
   out_4373154875101647868[50] = 1.0;
   out_4373154875101647868[51] = 0.0;
   out_4373154875101647868[52] = 0.0;
   out_4373154875101647868[53] = 0.0;
   out_4373154875101647868[54] = 0.0;
   out_4373154875101647868[55] = 0.0;
   out_4373154875101647868[56] = 0.0;
   out_4373154875101647868[57] = 0.0;
   out_4373154875101647868[58] = 0.0;
   out_4373154875101647868[59] = 0.0;
   out_4373154875101647868[60] = 1.0;
   out_4373154875101647868[61] = 0.0;
   out_4373154875101647868[62] = 0.0;
   out_4373154875101647868[63] = 0.0;
   out_4373154875101647868[64] = 0.0;
   out_4373154875101647868[65] = 0.0;
   out_4373154875101647868[66] = 0.0;
   out_4373154875101647868[67] = 0.0;
   out_4373154875101647868[68] = 0.0;
   out_4373154875101647868[69] = 0.0;
   out_4373154875101647868[70] = 1.0;
   out_4373154875101647868[71] = 0.0;
   out_4373154875101647868[72] = 0.0;
   out_4373154875101647868[73] = 0.0;
   out_4373154875101647868[74] = 0.0;
   out_4373154875101647868[75] = 0.0;
   out_4373154875101647868[76] = 0.0;
   out_4373154875101647868[77] = 0.0;
   out_4373154875101647868[78] = 0.0;
   out_4373154875101647868[79] = 0.0;
   out_4373154875101647868[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8942417524981039810) {
   out_8942417524981039810[0] = state[0];
   out_8942417524981039810[1] = state[1];
   out_8942417524981039810[2] = state[2];
   out_8942417524981039810[3] = state[3];
   out_8942417524981039810[4] = state[4];
   out_8942417524981039810[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8942417524981039810[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8942417524981039810[7] = state[7];
   out_8942417524981039810[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7194826085630538459) {
   out_7194826085630538459[0] = 1;
   out_7194826085630538459[1] = 0;
   out_7194826085630538459[2] = 0;
   out_7194826085630538459[3] = 0;
   out_7194826085630538459[4] = 0;
   out_7194826085630538459[5] = 0;
   out_7194826085630538459[6] = 0;
   out_7194826085630538459[7] = 0;
   out_7194826085630538459[8] = 0;
   out_7194826085630538459[9] = 0;
   out_7194826085630538459[10] = 1;
   out_7194826085630538459[11] = 0;
   out_7194826085630538459[12] = 0;
   out_7194826085630538459[13] = 0;
   out_7194826085630538459[14] = 0;
   out_7194826085630538459[15] = 0;
   out_7194826085630538459[16] = 0;
   out_7194826085630538459[17] = 0;
   out_7194826085630538459[18] = 0;
   out_7194826085630538459[19] = 0;
   out_7194826085630538459[20] = 1;
   out_7194826085630538459[21] = 0;
   out_7194826085630538459[22] = 0;
   out_7194826085630538459[23] = 0;
   out_7194826085630538459[24] = 0;
   out_7194826085630538459[25] = 0;
   out_7194826085630538459[26] = 0;
   out_7194826085630538459[27] = 0;
   out_7194826085630538459[28] = 0;
   out_7194826085630538459[29] = 0;
   out_7194826085630538459[30] = 1;
   out_7194826085630538459[31] = 0;
   out_7194826085630538459[32] = 0;
   out_7194826085630538459[33] = 0;
   out_7194826085630538459[34] = 0;
   out_7194826085630538459[35] = 0;
   out_7194826085630538459[36] = 0;
   out_7194826085630538459[37] = 0;
   out_7194826085630538459[38] = 0;
   out_7194826085630538459[39] = 0;
   out_7194826085630538459[40] = 1;
   out_7194826085630538459[41] = 0;
   out_7194826085630538459[42] = 0;
   out_7194826085630538459[43] = 0;
   out_7194826085630538459[44] = 0;
   out_7194826085630538459[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7194826085630538459[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7194826085630538459[47] = -dt*stiffness_front*state[0]/state[1];
   out_7194826085630538459[48] = -dt*stiffness_front*state[0]/state[1];
   out_7194826085630538459[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7194826085630538459[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7194826085630538459[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7194826085630538459[52] = dt*stiffness_front*state[0]/state[1];
   out_7194826085630538459[53] = -9.8100000000000005*dt;
   out_7194826085630538459[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7194826085630538459[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7194826085630538459[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7194826085630538459[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7194826085630538459[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7194826085630538459[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7194826085630538459[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7194826085630538459[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7194826085630538459[62] = 0;
   out_7194826085630538459[63] = 0;
   out_7194826085630538459[64] = 0;
   out_7194826085630538459[65] = 0;
   out_7194826085630538459[66] = 0;
   out_7194826085630538459[67] = 0;
   out_7194826085630538459[68] = 0;
   out_7194826085630538459[69] = 0;
   out_7194826085630538459[70] = 1;
   out_7194826085630538459[71] = 0;
   out_7194826085630538459[72] = 0;
   out_7194826085630538459[73] = 0;
   out_7194826085630538459[74] = 0;
   out_7194826085630538459[75] = 0;
   out_7194826085630538459[76] = 0;
   out_7194826085630538459[77] = 0;
   out_7194826085630538459[78] = 0;
   out_7194826085630538459[79] = 0;
   out_7194826085630538459[80] = 1;
}
void h_25(double *state, double *unused, double *out_22141602809807857) {
   out_22141602809807857[0] = state[6];
}
void H_25(double *state, double *unused, double *out_9169897373423238908) {
   out_9169897373423238908[0] = 0;
   out_9169897373423238908[1] = 0;
   out_9169897373423238908[2] = 0;
   out_9169897373423238908[3] = 0;
   out_9169897373423238908[4] = 0;
   out_9169897373423238908[5] = 0;
   out_9169897373423238908[6] = 1;
   out_9169897373423238908[7] = 0;
   out_9169897373423238908[8] = 0;
}
void h_24(double *state, double *unused, double *out_627135338362489362) {
   out_627135338362489362[0] = state[4];
   out_627135338362489362[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8324900764639543509) {
   out_8324900764639543509[0] = 0;
   out_8324900764639543509[1] = 0;
   out_8324900764639543509[2] = 0;
   out_8324900764639543509[3] = 0;
   out_8324900764639543509[4] = 1;
   out_8324900764639543509[5] = 0;
   out_8324900764639543509[6] = 0;
   out_8324900764639543509[7] = 0;
   out_8324900764639543509[8] = 0;
   out_8324900764639543509[9] = 0;
   out_8324900764639543509[10] = 0;
   out_8324900764639543509[11] = 0;
   out_8324900764639543509[12] = 0;
   out_8324900764639543509[13] = 0;
   out_8324900764639543509[14] = 1;
   out_8324900764639543509[15] = 0;
   out_8324900764639543509[16] = 0;
   out_8324900764639543509[17] = 0;
}
void h_30(double *state, double *unused, double *out_5548199039360830970) {
   out_5548199039360830970[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6651564414915990281) {
   out_6651564414915990281[0] = 0;
   out_6651564414915990281[1] = 0;
   out_6651564414915990281[2] = 0;
   out_6651564414915990281[3] = 0;
   out_6651564414915990281[4] = 1;
   out_6651564414915990281[5] = 0;
   out_6651564414915990281[6] = 0;
   out_6651564414915990281[7] = 0;
   out_6651564414915990281[8] = 0;
}
void h_26(double *state, double *unused, double *out_4604689186459168535) {
   out_4604689186459168535[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5535343381412256484) {
   out_5535343381412256484[0] = 0;
   out_5535343381412256484[1] = 0;
   out_5535343381412256484[2] = 0;
   out_5535343381412256484[3] = 0;
   out_5535343381412256484[4] = 0;
   out_5535343381412256484[5] = 0;
   out_5535343381412256484[6] = 0;
   out_5535343381412256484[7] = 1;
   out_5535343381412256484[8] = 0;
}
void h_27(double *state, double *unused, double *out_692045595920640296) {
   out_692045595920640296[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4427970343732047064) {
   out_4427970343732047064[0] = 0;
   out_4427970343732047064[1] = 0;
   out_4427970343732047064[2] = 0;
   out_4427970343732047064[3] = 1;
   out_4427970343732047064[4] = 0;
   out_4427970343732047064[5] = 0;
   out_4427970343732047064[6] = 0;
   out_4427970343732047064[7] = 0;
   out_4427970343732047064[8] = 0;
}
void h_29(double *state, double *unused, double *out_8616981193105060138) {
   out_8616981193105060138[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6141333070601598097) {
   out_6141333070601598097[0] = 0;
   out_6141333070601598097[1] = 1;
   out_6141333070601598097[2] = 0;
   out_6141333070601598097[3] = 0;
   out_6141333070601598097[4] = 0;
   out_6141333070601598097[5] = 0;
   out_6141333070601598097[6] = 0;
   out_6141333070601598097[7] = 0;
   out_6141333070601598097[8] = 0;
}
void h_28(double *state, double *unused, double *out_7824482537777556993) {
   out_7824482537777556993[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7223011986038422945) {
   out_7223011986038422945[0] = 1;
   out_7223011986038422945[1] = 0;
   out_7223011986038422945[2] = 0;
   out_7223011986038422945[3] = 0;
   out_7223011986038422945[4] = 0;
   out_7223011986038422945[5] = 0;
   out_7223011986038422945[6] = 0;
   out_7223011986038422945[7] = 0;
   out_7223011986038422945[8] = 0;
}
void h_31(double *state, double *unused, double *out_2069546393239186500) {
   out_2069546393239186500[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4909135279178905008) {
   out_4909135279178905008[0] = 0;
   out_4909135279178905008[1] = 0;
   out_4909135279178905008[2] = 0;
   out_4909135279178905008[3] = 0;
   out_4909135279178905008[4] = 0;
   out_4909135279178905008[5] = 0;
   out_4909135279178905008[6] = 0;
   out_4909135279178905008[7] = 0;
   out_4909135279178905008[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3466678761338359201) {
  err_fun(nom_x, delta_x, out_3466678761338359201);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5553956639329172895) {
  inv_err_fun(nom_x, true_x, out_5553956639329172895);
}
void car_H_mod_fun(double *state, double *out_4373154875101647868) {
  H_mod_fun(state, out_4373154875101647868);
}
void car_f_fun(double *state, double dt, double *out_8942417524981039810) {
  f_fun(state,  dt, out_8942417524981039810);
}
void car_F_fun(double *state, double dt, double *out_7194826085630538459) {
  F_fun(state,  dt, out_7194826085630538459);
}
void car_h_25(double *state, double *unused, double *out_22141602809807857) {
  h_25(state, unused, out_22141602809807857);
}
void car_H_25(double *state, double *unused, double *out_9169897373423238908) {
  H_25(state, unused, out_9169897373423238908);
}
void car_h_24(double *state, double *unused, double *out_627135338362489362) {
  h_24(state, unused, out_627135338362489362);
}
void car_H_24(double *state, double *unused, double *out_8324900764639543509) {
  H_24(state, unused, out_8324900764639543509);
}
void car_h_30(double *state, double *unused, double *out_5548199039360830970) {
  h_30(state, unused, out_5548199039360830970);
}
void car_H_30(double *state, double *unused, double *out_6651564414915990281) {
  H_30(state, unused, out_6651564414915990281);
}
void car_h_26(double *state, double *unused, double *out_4604689186459168535) {
  h_26(state, unused, out_4604689186459168535);
}
void car_H_26(double *state, double *unused, double *out_5535343381412256484) {
  H_26(state, unused, out_5535343381412256484);
}
void car_h_27(double *state, double *unused, double *out_692045595920640296) {
  h_27(state, unused, out_692045595920640296);
}
void car_H_27(double *state, double *unused, double *out_4427970343732047064) {
  H_27(state, unused, out_4427970343732047064);
}
void car_h_29(double *state, double *unused, double *out_8616981193105060138) {
  h_29(state, unused, out_8616981193105060138);
}
void car_H_29(double *state, double *unused, double *out_6141333070601598097) {
  H_29(state, unused, out_6141333070601598097);
}
void car_h_28(double *state, double *unused, double *out_7824482537777556993) {
  h_28(state, unused, out_7824482537777556993);
}
void car_H_28(double *state, double *unused, double *out_7223011986038422945) {
  H_28(state, unused, out_7223011986038422945);
}
void car_h_31(double *state, double *unused, double *out_2069546393239186500) {
  h_31(state, unused, out_2069546393239186500);
}
void car_H_31(double *state, double *unused, double *out_4909135279178905008) {
  H_31(state, unused, out_4909135279178905008);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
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
