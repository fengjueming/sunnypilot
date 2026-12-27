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
void err_fun(double *nom_x, double *delta_x, double *out_6546336006930759823) {
   out_6546336006930759823[0] = delta_x[0] + nom_x[0];
   out_6546336006930759823[1] = delta_x[1] + nom_x[1];
   out_6546336006930759823[2] = delta_x[2] + nom_x[2];
   out_6546336006930759823[3] = delta_x[3] + nom_x[3];
   out_6546336006930759823[4] = delta_x[4] + nom_x[4];
   out_6546336006930759823[5] = delta_x[5] + nom_x[5];
   out_6546336006930759823[6] = delta_x[6] + nom_x[6];
   out_6546336006930759823[7] = delta_x[7] + nom_x[7];
   out_6546336006930759823[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_826023142612851881) {
   out_826023142612851881[0] = -nom_x[0] + true_x[0];
   out_826023142612851881[1] = -nom_x[1] + true_x[1];
   out_826023142612851881[2] = -nom_x[2] + true_x[2];
   out_826023142612851881[3] = -nom_x[3] + true_x[3];
   out_826023142612851881[4] = -nom_x[4] + true_x[4];
   out_826023142612851881[5] = -nom_x[5] + true_x[5];
   out_826023142612851881[6] = -nom_x[6] + true_x[6];
   out_826023142612851881[7] = -nom_x[7] + true_x[7];
   out_826023142612851881[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3677912155752253701) {
   out_3677912155752253701[0] = 1.0;
   out_3677912155752253701[1] = 0.0;
   out_3677912155752253701[2] = 0.0;
   out_3677912155752253701[3] = 0.0;
   out_3677912155752253701[4] = 0.0;
   out_3677912155752253701[5] = 0.0;
   out_3677912155752253701[6] = 0.0;
   out_3677912155752253701[7] = 0.0;
   out_3677912155752253701[8] = 0.0;
   out_3677912155752253701[9] = 0.0;
   out_3677912155752253701[10] = 1.0;
   out_3677912155752253701[11] = 0.0;
   out_3677912155752253701[12] = 0.0;
   out_3677912155752253701[13] = 0.0;
   out_3677912155752253701[14] = 0.0;
   out_3677912155752253701[15] = 0.0;
   out_3677912155752253701[16] = 0.0;
   out_3677912155752253701[17] = 0.0;
   out_3677912155752253701[18] = 0.0;
   out_3677912155752253701[19] = 0.0;
   out_3677912155752253701[20] = 1.0;
   out_3677912155752253701[21] = 0.0;
   out_3677912155752253701[22] = 0.0;
   out_3677912155752253701[23] = 0.0;
   out_3677912155752253701[24] = 0.0;
   out_3677912155752253701[25] = 0.0;
   out_3677912155752253701[26] = 0.0;
   out_3677912155752253701[27] = 0.0;
   out_3677912155752253701[28] = 0.0;
   out_3677912155752253701[29] = 0.0;
   out_3677912155752253701[30] = 1.0;
   out_3677912155752253701[31] = 0.0;
   out_3677912155752253701[32] = 0.0;
   out_3677912155752253701[33] = 0.0;
   out_3677912155752253701[34] = 0.0;
   out_3677912155752253701[35] = 0.0;
   out_3677912155752253701[36] = 0.0;
   out_3677912155752253701[37] = 0.0;
   out_3677912155752253701[38] = 0.0;
   out_3677912155752253701[39] = 0.0;
   out_3677912155752253701[40] = 1.0;
   out_3677912155752253701[41] = 0.0;
   out_3677912155752253701[42] = 0.0;
   out_3677912155752253701[43] = 0.0;
   out_3677912155752253701[44] = 0.0;
   out_3677912155752253701[45] = 0.0;
   out_3677912155752253701[46] = 0.0;
   out_3677912155752253701[47] = 0.0;
   out_3677912155752253701[48] = 0.0;
   out_3677912155752253701[49] = 0.0;
   out_3677912155752253701[50] = 1.0;
   out_3677912155752253701[51] = 0.0;
   out_3677912155752253701[52] = 0.0;
   out_3677912155752253701[53] = 0.0;
   out_3677912155752253701[54] = 0.0;
   out_3677912155752253701[55] = 0.0;
   out_3677912155752253701[56] = 0.0;
   out_3677912155752253701[57] = 0.0;
   out_3677912155752253701[58] = 0.0;
   out_3677912155752253701[59] = 0.0;
   out_3677912155752253701[60] = 1.0;
   out_3677912155752253701[61] = 0.0;
   out_3677912155752253701[62] = 0.0;
   out_3677912155752253701[63] = 0.0;
   out_3677912155752253701[64] = 0.0;
   out_3677912155752253701[65] = 0.0;
   out_3677912155752253701[66] = 0.0;
   out_3677912155752253701[67] = 0.0;
   out_3677912155752253701[68] = 0.0;
   out_3677912155752253701[69] = 0.0;
   out_3677912155752253701[70] = 1.0;
   out_3677912155752253701[71] = 0.0;
   out_3677912155752253701[72] = 0.0;
   out_3677912155752253701[73] = 0.0;
   out_3677912155752253701[74] = 0.0;
   out_3677912155752253701[75] = 0.0;
   out_3677912155752253701[76] = 0.0;
   out_3677912155752253701[77] = 0.0;
   out_3677912155752253701[78] = 0.0;
   out_3677912155752253701[79] = 0.0;
   out_3677912155752253701[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8454968730185817098) {
   out_8454968730185817098[0] = state[0];
   out_8454968730185817098[1] = state[1];
   out_8454968730185817098[2] = state[2];
   out_8454968730185817098[3] = state[3];
   out_8454968730185817098[4] = state[4];
   out_8454968730185817098[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8454968730185817098[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8454968730185817098[7] = state[7];
   out_8454968730185817098[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6960851853668652617) {
   out_6960851853668652617[0] = 1;
   out_6960851853668652617[1] = 0;
   out_6960851853668652617[2] = 0;
   out_6960851853668652617[3] = 0;
   out_6960851853668652617[4] = 0;
   out_6960851853668652617[5] = 0;
   out_6960851853668652617[6] = 0;
   out_6960851853668652617[7] = 0;
   out_6960851853668652617[8] = 0;
   out_6960851853668652617[9] = 0;
   out_6960851853668652617[10] = 1;
   out_6960851853668652617[11] = 0;
   out_6960851853668652617[12] = 0;
   out_6960851853668652617[13] = 0;
   out_6960851853668652617[14] = 0;
   out_6960851853668652617[15] = 0;
   out_6960851853668652617[16] = 0;
   out_6960851853668652617[17] = 0;
   out_6960851853668652617[18] = 0;
   out_6960851853668652617[19] = 0;
   out_6960851853668652617[20] = 1;
   out_6960851853668652617[21] = 0;
   out_6960851853668652617[22] = 0;
   out_6960851853668652617[23] = 0;
   out_6960851853668652617[24] = 0;
   out_6960851853668652617[25] = 0;
   out_6960851853668652617[26] = 0;
   out_6960851853668652617[27] = 0;
   out_6960851853668652617[28] = 0;
   out_6960851853668652617[29] = 0;
   out_6960851853668652617[30] = 1;
   out_6960851853668652617[31] = 0;
   out_6960851853668652617[32] = 0;
   out_6960851853668652617[33] = 0;
   out_6960851853668652617[34] = 0;
   out_6960851853668652617[35] = 0;
   out_6960851853668652617[36] = 0;
   out_6960851853668652617[37] = 0;
   out_6960851853668652617[38] = 0;
   out_6960851853668652617[39] = 0;
   out_6960851853668652617[40] = 1;
   out_6960851853668652617[41] = 0;
   out_6960851853668652617[42] = 0;
   out_6960851853668652617[43] = 0;
   out_6960851853668652617[44] = 0;
   out_6960851853668652617[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6960851853668652617[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6960851853668652617[47] = -dt*stiffness_front*state[0]/state[1];
   out_6960851853668652617[48] = -dt*stiffness_front*state[0]/state[1];
   out_6960851853668652617[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6960851853668652617[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6960851853668652617[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6960851853668652617[52] = dt*stiffness_front*state[0]/state[1];
   out_6960851853668652617[53] = -9.8100000000000005*dt;
   out_6960851853668652617[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6960851853668652617[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6960851853668652617[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6960851853668652617[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6960851853668652617[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6960851853668652617[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6960851853668652617[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6960851853668652617[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6960851853668652617[62] = 0;
   out_6960851853668652617[63] = 0;
   out_6960851853668652617[64] = 0;
   out_6960851853668652617[65] = 0;
   out_6960851853668652617[66] = 0;
   out_6960851853668652617[67] = 0;
   out_6960851853668652617[68] = 0;
   out_6960851853668652617[69] = 0;
   out_6960851853668652617[70] = 1;
   out_6960851853668652617[71] = 0;
   out_6960851853668652617[72] = 0;
   out_6960851853668652617[73] = 0;
   out_6960851853668652617[74] = 0;
   out_6960851853668652617[75] = 0;
   out_6960851853668652617[76] = 0;
   out_6960851853668652617[77] = 0;
   out_6960851853668652617[78] = 0;
   out_6960851853668652617[79] = 0;
   out_6960851853668652617[80] = 1;
}
void h_25(double *state, double *unused, double *out_5524656431760167957) {
   out_5524656431760167957[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6004674057898029318) {
   out_6004674057898029318[0] = 0;
   out_6004674057898029318[1] = 0;
   out_6004674057898029318[2] = 0;
   out_6004674057898029318[3] = 0;
   out_6004674057898029318[4] = 0;
   out_6004674057898029318[5] = 0;
   out_6004674057898029318[6] = 1;
   out_6004674057898029318[7] = 0;
   out_6004674057898029318[8] = 0;
}
void h_24(double *state, double *unused, double *out_2193193960720113003) {
   out_2193193960720113003[0] = state[4];
   out_2193193960720113003[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2446748459095706182) {
   out_2446748459095706182[0] = 0;
   out_2446748459095706182[1] = 0;
   out_2446748459095706182[2] = 0;
   out_2446748459095706182[3] = 0;
   out_2446748459095706182[4] = 1;
   out_2446748459095706182[5] = 0;
   out_2446748459095706182[6] = 0;
   out_2446748459095706182[7] = 0;
   out_2446748459095706182[8] = 0;
   out_2446748459095706182[9] = 0;
   out_2446748459095706182[10] = 0;
   out_2446748459095706182[11] = 0;
   out_2446748459095706182[12] = 0;
   out_2446748459095706182[13] = 0;
   out_2446748459095706182[14] = 1;
   out_2446748459095706182[15] = 0;
   out_2446748459095706182[16] = 0;
   out_2446748459095706182[17] = 0;
}
void h_30(double *state, double *unused, double *out_4074025039131284790) {
   out_4074025039131284790[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3486341099390780691) {
   out_3486341099390780691[0] = 0;
   out_3486341099390780691[1] = 0;
   out_3486341099390780691[2] = 0;
   out_3486341099390780691[3] = 0;
   out_3486341099390780691[4] = 1;
   out_3486341099390780691[5] = 0;
   out_3486341099390780691[6] = 0;
   out_3486341099390780691[7] = 0;
   out_3486341099390780691[8] = 0;
}
void h_26(double *state, double *unused, double *out_6886577142401138173) {
   out_6886577142401138173[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8700566696937466074) {
   out_8700566696937466074[0] = 0;
   out_8700566696937466074[1] = 0;
   out_8700566696937466074[2] = 0;
   out_8700566696937466074[3] = 0;
   out_8700566696937466074[4] = 0;
   out_8700566696937466074[5] = 0;
   out_8700566696937466074[6] = 0;
   out_8700566696937466074[7] = 1;
   out_8700566696937466074[8] = 0;
}
void h_27(double *state, double *unused, double *out_2487870380315835272) {
   out_2487870380315835272[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1262747028206837474) {
   out_1262747028206837474[0] = 0;
   out_1262747028206837474[1] = 0;
   out_1262747028206837474[2] = 0;
   out_1262747028206837474[3] = 1;
   out_1262747028206837474[4] = 0;
   out_1262747028206837474[5] = 0;
   out_1262747028206837474[6] = 0;
   out_1262747028206837474[7] = 0;
   out_1262747028206837474[8] = 0;
}
void h_29(double *state, double *unused, double *out_9075698306792130435) {
   out_9075698306792130435[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2976109755076388507) {
   out_2976109755076388507[0] = 0;
   out_2976109755076388507[1] = 1;
   out_2976109755076388507[2] = 0;
   out_2976109755076388507[3] = 0;
   out_2976109755076388507[4] = 0;
   out_2976109755076388507[5] = 0;
   out_2976109755076388507[6] = 0;
   out_2976109755076388507[7] = 0;
   out_2976109755076388507[8] = 0;
}
void h_28(double *state, double *unused, double *out_2853996855570195291) {
   out_2853996855570195291[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8058508772145919081) {
   out_8058508772145919081[0] = 1;
   out_8058508772145919081[1] = 0;
   out_8058508772145919081[2] = 0;
   out_8058508772145919081[3] = 0;
   out_8058508772145919081[4] = 0;
   out_8058508772145919081[5] = 0;
   out_8058508772145919081[6] = 0;
   out_8058508772145919081[7] = 0;
   out_8058508772145919081[8] = 0;
}
void h_31(double *state, double *unused, double *out_2356616218993881228) {
   out_2356616218993881228[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5974028096021068890) {
   out_5974028096021068890[0] = 0;
   out_5974028096021068890[1] = 0;
   out_5974028096021068890[2] = 0;
   out_5974028096021068890[3] = 0;
   out_5974028096021068890[4] = 0;
   out_5974028096021068890[5] = 0;
   out_5974028096021068890[6] = 0;
   out_5974028096021068890[7] = 0;
   out_5974028096021068890[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6546336006930759823) {
  err_fun(nom_x, delta_x, out_6546336006930759823);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_826023142612851881) {
  inv_err_fun(nom_x, true_x, out_826023142612851881);
}
void car_H_mod_fun(double *state, double *out_3677912155752253701) {
  H_mod_fun(state, out_3677912155752253701);
}
void car_f_fun(double *state, double dt, double *out_8454968730185817098) {
  f_fun(state,  dt, out_8454968730185817098);
}
void car_F_fun(double *state, double dt, double *out_6960851853668652617) {
  F_fun(state,  dt, out_6960851853668652617);
}
void car_h_25(double *state, double *unused, double *out_5524656431760167957) {
  h_25(state, unused, out_5524656431760167957);
}
void car_H_25(double *state, double *unused, double *out_6004674057898029318) {
  H_25(state, unused, out_6004674057898029318);
}
void car_h_24(double *state, double *unused, double *out_2193193960720113003) {
  h_24(state, unused, out_2193193960720113003);
}
void car_H_24(double *state, double *unused, double *out_2446748459095706182) {
  H_24(state, unused, out_2446748459095706182);
}
void car_h_30(double *state, double *unused, double *out_4074025039131284790) {
  h_30(state, unused, out_4074025039131284790);
}
void car_H_30(double *state, double *unused, double *out_3486341099390780691) {
  H_30(state, unused, out_3486341099390780691);
}
void car_h_26(double *state, double *unused, double *out_6886577142401138173) {
  h_26(state, unused, out_6886577142401138173);
}
void car_H_26(double *state, double *unused, double *out_8700566696937466074) {
  H_26(state, unused, out_8700566696937466074);
}
void car_h_27(double *state, double *unused, double *out_2487870380315835272) {
  h_27(state, unused, out_2487870380315835272);
}
void car_H_27(double *state, double *unused, double *out_1262747028206837474) {
  H_27(state, unused, out_1262747028206837474);
}
void car_h_29(double *state, double *unused, double *out_9075698306792130435) {
  h_29(state, unused, out_9075698306792130435);
}
void car_H_29(double *state, double *unused, double *out_2976109755076388507) {
  H_29(state, unused, out_2976109755076388507);
}
void car_h_28(double *state, double *unused, double *out_2853996855570195291) {
  h_28(state, unused, out_2853996855570195291);
}
void car_H_28(double *state, double *unused, double *out_8058508772145919081) {
  H_28(state, unused, out_8058508772145919081);
}
void car_h_31(double *state, double *unused, double *out_2356616218993881228) {
  h_31(state, unused, out_2356616218993881228);
}
void car_H_31(double *state, double *unused, double *out_5974028096021068890) {
  H_31(state, unused, out_5974028096021068890);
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
