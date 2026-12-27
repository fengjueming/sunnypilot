#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5856463367291893394);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7637645871253137066);
void pose_H_mod_fun(double *state, double *out_5609101688286551543);
void pose_f_fun(double *state, double dt, double *out_7569072100492540158);
void pose_F_fun(double *state, double dt, double *out_8167962041802784598);
void pose_h_4(double *state, double *unused, double *out_3316709105905953159);
void pose_H_4(double *state, double *unused, double *out_7996832053447561842);
void pose_h_10(double *state, double *unused, double *out_193844933843895775);
void pose_H_10(double *state, double *unused, double *out_4408406822116210481);
void pose_h_13(double *state, double *unused, double *out_1204531512082950503);
void pose_H_13(double *state, double *unused, double *out_4784558228115229041);
void pose_h_14(double *state, double *unused, double *out_216567707369214250);
void pose_H_14(double *state, double *unused, double *out_2968766204982249350);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}