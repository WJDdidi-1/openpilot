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
void car_err_fun(double *nom_x, double *delta_x, double *out_3466678761338359201);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5553956639329172895);
void car_H_mod_fun(double *state, double *out_4373154875101647868);
void car_f_fun(double *state, double dt, double *out_8942417524981039810);
void car_F_fun(double *state, double dt, double *out_7194826085630538459);
void car_h_25(double *state, double *unused, double *out_22141602809807857);
void car_H_25(double *state, double *unused, double *out_9169897373423238908);
void car_h_24(double *state, double *unused, double *out_627135338362489362);
void car_H_24(double *state, double *unused, double *out_8324900764639543509);
void car_h_30(double *state, double *unused, double *out_5548199039360830970);
void car_H_30(double *state, double *unused, double *out_6651564414915990281);
void car_h_26(double *state, double *unused, double *out_4604689186459168535);
void car_H_26(double *state, double *unused, double *out_5535343381412256484);
void car_h_27(double *state, double *unused, double *out_692045595920640296);
void car_H_27(double *state, double *unused, double *out_4427970343732047064);
void car_h_29(double *state, double *unused, double *out_8616981193105060138);
void car_H_29(double *state, double *unused, double *out_6141333070601598097);
void car_h_28(double *state, double *unused, double *out_7824482537777556993);
void car_H_28(double *state, double *unused, double *out_7223011986038422945);
void car_h_31(double *state, double *unused, double *out_2069546393239186500);
void car_H_31(double *state, double *unused, double *out_4909135279178905008);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}