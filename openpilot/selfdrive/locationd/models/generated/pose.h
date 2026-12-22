#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2872776147683781927);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6701077628825914302);
void pose_H_mod_fun(double *state, double *out_5816790834296144156);
void pose_f_fun(double *state, double dt, double *out_1404631583654156431);
void pose_F_fun(double *state, double dt, double *out_7841561922742823369);
void pose_h_4(double *state, double *unused, double *out_4629828863318983549);
void pose_H_4(double *state, double *unused, double *out_8858146029569499888);
void pose_h_10(double *state, double *unused, double *out_3524518888087717974);
void pose_H_10(double *state, double *unused, double *out_3782573641920213919);
void pose_h_13(double *state, double *unused, double *out_8380018420821055655);
void pose_H_13(double *state, double *unused, double *out_5645872204237167087);
void pose_h_14(double *state, double *unused, double *out_1136984856184679620);
void pose_H_14(double *state, double *unused, double *out_4894905173230015359);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}