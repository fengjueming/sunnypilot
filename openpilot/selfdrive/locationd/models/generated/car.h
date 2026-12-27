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
void car_err_fun(double *nom_x, double *delta_x, double *out_6546336006930759823);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_826023142612851881);
void car_H_mod_fun(double *state, double *out_3677912155752253701);
void car_f_fun(double *state, double dt, double *out_8454968730185817098);
void car_F_fun(double *state, double dt, double *out_6960851853668652617);
void car_h_25(double *state, double *unused, double *out_5524656431760167957);
void car_H_25(double *state, double *unused, double *out_6004674057898029318);
void car_h_24(double *state, double *unused, double *out_2193193960720113003);
void car_H_24(double *state, double *unused, double *out_2446748459095706182);
void car_h_30(double *state, double *unused, double *out_4074025039131284790);
void car_H_30(double *state, double *unused, double *out_3486341099390780691);
void car_h_26(double *state, double *unused, double *out_6886577142401138173);
void car_H_26(double *state, double *unused, double *out_8700566696937466074);
void car_h_27(double *state, double *unused, double *out_2487870380315835272);
void car_H_27(double *state, double *unused, double *out_1262747028206837474);
void car_h_29(double *state, double *unused, double *out_9075698306792130435);
void car_H_29(double *state, double *unused, double *out_2976109755076388507);
void car_h_28(double *state, double *unused, double *out_2853996855570195291);
void car_H_28(double *state, double *unused, double *out_8058508772145919081);
void car_h_31(double *state, double *unused, double *out_2356616218993881228);
void car_H_31(double *state, double *unused, double *out_5974028096021068890);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}