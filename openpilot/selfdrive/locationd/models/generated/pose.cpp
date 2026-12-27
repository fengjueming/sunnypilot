#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5856463367291893394) {
   out_5856463367291893394[0] = delta_x[0] + nom_x[0];
   out_5856463367291893394[1] = delta_x[1] + nom_x[1];
   out_5856463367291893394[2] = delta_x[2] + nom_x[2];
   out_5856463367291893394[3] = delta_x[3] + nom_x[3];
   out_5856463367291893394[4] = delta_x[4] + nom_x[4];
   out_5856463367291893394[5] = delta_x[5] + nom_x[5];
   out_5856463367291893394[6] = delta_x[6] + nom_x[6];
   out_5856463367291893394[7] = delta_x[7] + nom_x[7];
   out_5856463367291893394[8] = delta_x[8] + nom_x[8];
   out_5856463367291893394[9] = delta_x[9] + nom_x[9];
   out_5856463367291893394[10] = delta_x[10] + nom_x[10];
   out_5856463367291893394[11] = delta_x[11] + nom_x[11];
   out_5856463367291893394[12] = delta_x[12] + nom_x[12];
   out_5856463367291893394[13] = delta_x[13] + nom_x[13];
   out_5856463367291893394[14] = delta_x[14] + nom_x[14];
   out_5856463367291893394[15] = delta_x[15] + nom_x[15];
   out_5856463367291893394[16] = delta_x[16] + nom_x[16];
   out_5856463367291893394[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7637645871253137066) {
   out_7637645871253137066[0] = -nom_x[0] + true_x[0];
   out_7637645871253137066[1] = -nom_x[1] + true_x[1];
   out_7637645871253137066[2] = -nom_x[2] + true_x[2];
   out_7637645871253137066[3] = -nom_x[3] + true_x[3];
   out_7637645871253137066[4] = -nom_x[4] + true_x[4];
   out_7637645871253137066[5] = -nom_x[5] + true_x[5];
   out_7637645871253137066[6] = -nom_x[6] + true_x[6];
   out_7637645871253137066[7] = -nom_x[7] + true_x[7];
   out_7637645871253137066[8] = -nom_x[8] + true_x[8];
   out_7637645871253137066[9] = -nom_x[9] + true_x[9];
   out_7637645871253137066[10] = -nom_x[10] + true_x[10];
   out_7637645871253137066[11] = -nom_x[11] + true_x[11];
   out_7637645871253137066[12] = -nom_x[12] + true_x[12];
   out_7637645871253137066[13] = -nom_x[13] + true_x[13];
   out_7637645871253137066[14] = -nom_x[14] + true_x[14];
   out_7637645871253137066[15] = -nom_x[15] + true_x[15];
   out_7637645871253137066[16] = -nom_x[16] + true_x[16];
   out_7637645871253137066[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5609101688286551543) {
   out_5609101688286551543[0] = 1.0;
   out_5609101688286551543[1] = 0.0;
   out_5609101688286551543[2] = 0.0;
   out_5609101688286551543[3] = 0.0;
   out_5609101688286551543[4] = 0.0;
   out_5609101688286551543[5] = 0.0;
   out_5609101688286551543[6] = 0.0;
   out_5609101688286551543[7] = 0.0;
   out_5609101688286551543[8] = 0.0;
   out_5609101688286551543[9] = 0.0;
   out_5609101688286551543[10] = 0.0;
   out_5609101688286551543[11] = 0.0;
   out_5609101688286551543[12] = 0.0;
   out_5609101688286551543[13] = 0.0;
   out_5609101688286551543[14] = 0.0;
   out_5609101688286551543[15] = 0.0;
   out_5609101688286551543[16] = 0.0;
   out_5609101688286551543[17] = 0.0;
   out_5609101688286551543[18] = 0.0;
   out_5609101688286551543[19] = 1.0;
   out_5609101688286551543[20] = 0.0;
   out_5609101688286551543[21] = 0.0;
   out_5609101688286551543[22] = 0.0;
   out_5609101688286551543[23] = 0.0;
   out_5609101688286551543[24] = 0.0;
   out_5609101688286551543[25] = 0.0;
   out_5609101688286551543[26] = 0.0;
   out_5609101688286551543[27] = 0.0;
   out_5609101688286551543[28] = 0.0;
   out_5609101688286551543[29] = 0.0;
   out_5609101688286551543[30] = 0.0;
   out_5609101688286551543[31] = 0.0;
   out_5609101688286551543[32] = 0.0;
   out_5609101688286551543[33] = 0.0;
   out_5609101688286551543[34] = 0.0;
   out_5609101688286551543[35] = 0.0;
   out_5609101688286551543[36] = 0.0;
   out_5609101688286551543[37] = 0.0;
   out_5609101688286551543[38] = 1.0;
   out_5609101688286551543[39] = 0.0;
   out_5609101688286551543[40] = 0.0;
   out_5609101688286551543[41] = 0.0;
   out_5609101688286551543[42] = 0.0;
   out_5609101688286551543[43] = 0.0;
   out_5609101688286551543[44] = 0.0;
   out_5609101688286551543[45] = 0.0;
   out_5609101688286551543[46] = 0.0;
   out_5609101688286551543[47] = 0.0;
   out_5609101688286551543[48] = 0.0;
   out_5609101688286551543[49] = 0.0;
   out_5609101688286551543[50] = 0.0;
   out_5609101688286551543[51] = 0.0;
   out_5609101688286551543[52] = 0.0;
   out_5609101688286551543[53] = 0.0;
   out_5609101688286551543[54] = 0.0;
   out_5609101688286551543[55] = 0.0;
   out_5609101688286551543[56] = 0.0;
   out_5609101688286551543[57] = 1.0;
   out_5609101688286551543[58] = 0.0;
   out_5609101688286551543[59] = 0.0;
   out_5609101688286551543[60] = 0.0;
   out_5609101688286551543[61] = 0.0;
   out_5609101688286551543[62] = 0.0;
   out_5609101688286551543[63] = 0.0;
   out_5609101688286551543[64] = 0.0;
   out_5609101688286551543[65] = 0.0;
   out_5609101688286551543[66] = 0.0;
   out_5609101688286551543[67] = 0.0;
   out_5609101688286551543[68] = 0.0;
   out_5609101688286551543[69] = 0.0;
   out_5609101688286551543[70] = 0.0;
   out_5609101688286551543[71] = 0.0;
   out_5609101688286551543[72] = 0.0;
   out_5609101688286551543[73] = 0.0;
   out_5609101688286551543[74] = 0.0;
   out_5609101688286551543[75] = 0.0;
   out_5609101688286551543[76] = 1.0;
   out_5609101688286551543[77] = 0.0;
   out_5609101688286551543[78] = 0.0;
   out_5609101688286551543[79] = 0.0;
   out_5609101688286551543[80] = 0.0;
   out_5609101688286551543[81] = 0.0;
   out_5609101688286551543[82] = 0.0;
   out_5609101688286551543[83] = 0.0;
   out_5609101688286551543[84] = 0.0;
   out_5609101688286551543[85] = 0.0;
   out_5609101688286551543[86] = 0.0;
   out_5609101688286551543[87] = 0.0;
   out_5609101688286551543[88] = 0.0;
   out_5609101688286551543[89] = 0.0;
   out_5609101688286551543[90] = 0.0;
   out_5609101688286551543[91] = 0.0;
   out_5609101688286551543[92] = 0.0;
   out_5609101688286551543[93] = 0.0;
   out_5609101688286551543[94] = 0.0;
   out_5609101688286551543[95] = 1.0;
   out_5609101688286551543[96] = 0.0;
   out_5609101688286551543[97] = 0.0;
   out_5609101688286551543[98] = 0.0;
   out_5609101688286551543[99] = 0.0;
   out_5609101688286551543[100] = 0.0;
   out_5609101688286551543[101] = 0.0;
   out_5609101688286551543[102] = 0.0;
   out_5609101688286551543[103] = 0.0;
   out_5609101688286551543[104] = 0.0;
   out_5609101688286551543[105] = 0.0;
   out_5609101688286551543[106] = 0.0;
   out_5609101688286551543[107] = 0.0;
   out_5609101688286551543[108] = 0.0;
   out_5609101688286551543[109] = 0.0;
   out_5609101688286551543[110] = 0.0;
   out_5609101688286551543[111] = 0.0;
   out_5609101688286551543[112] = 0.0;
   out_5609101688286551543[113] = 0.0;
   out_5609101688286551543[114] = 1.0;
   out_5609101688286551543[115] = 0.0;
   out_5609101688286551543[116] = 0.0;
   out_5609101688286551543[117] = 0.0;
   out_5609101688286551543[118] = 0.0;
   out_5609101688286551543[119] = 0.0;
   out_5609101688286551543[120] = 0.0;
   out_5609101688286551543[121] = 0.0;
   out_5609101688286551543[122] = 0.0;
   out_5609101688286551543[123] = 0.0;
   out_5609101688286551543[124] = 0.0;
   out_5609101688286551543[125] = 0.0;
   out_5609101688286551543[126] = 0.0;
   out_5609101688286551543[127] = 0.0;
   out_5609101688286551543[128] = 0.0;
   out_5609101688286551543[129] = 0.0;
   out_5609101688286551543[130] = 0.0;
   out_5609101688286551543[131] = 0.0;
   out_5609101688286551543[132] = 0.0;
   out_5609101688286551543[133] = 1.0;
   out_5609101688286551543[134] = 0.0;
   out_5609101688286551543[135] = 0.0;
   out_5609101688286551543[136] = 0.0;
   out_5609101688286551543[137] = 0.0;
   out_5609101688286551543[138] = 0.0;
   out_5609101688286551543[139] = 0.0;
   out_5609101688286551543[140] = 0.0;
   out_5609101688286551543[141] = 0.0;
   out_5609101688286551543[142] = 0.0;
   out_5609101688286551543[143] = 0.0;
   out_5609101688286551543[144] = 0.0;
   out_5609101688286551543[145] = 0.0;
   out_5609101688286551543[146] = 0.0;
   out_5609101688286551543[147] = 0.0;
   out_5609101688286551543[148] = 0.0;
   out_5609101688286551543[149] = 0.0;
   out_5609101688286551543[150] = 0.0;
   out_5609101688286551543[151] = 0.0;
   out_5609101688286551543[152] = 1.0;
   out_5609101688286551543[153] = 0.0;
   out_5609101688286551543[154] = 0.0;
   out_5609101688286551543[155] = 0.0;
   out_5609101688286551543[156] = 0.0;
   out_5609101688286551543[157] = 0.0;
   out_5609101688286551543[158] = 0.0;
   out_5609101688286551543[159] = 0.0;
   out_5609101688286551543[160] = 0.0;
   out_5609101688286551543[161] = 0.0;
   out_5609101688286551543[162] = 0.0;
   out_5609101688286551543[163] = 0.0;
   out_5609101688286551543[164] = 0.0;
   out_5609101688286551543[165] = 0.0;
   out_5609101688286551543[166] = 0.0;
   out_5609101688286551543[167] = 0.0;
   out_5609101688286551543[168] = 0.0;
   out_5609101688286551543[169] = 0.0;
   out_5609101688286551543[170] = 0.0;
   out_5609101688286551543[171] = 1.0;
   out_5609101688286551543[172] = 0.0;
   out_5609101688286551543[173] = 0.0;
   out_5609101688286551543[174] = 0.0;
   out_5609101688286551543[175] = 0.0;
   out_5609101688286551543[176] = 0.0;
   out_5609101688286551543[177] = 0.0;
   out_5609101688286551543[178] = 0.0;
   out_5609101688286551543[179] = 0.0;
   out_5609101688286551543[180] = 0.0;
   out_5609101688286551543[181] = 0.0;
   out_5609101688286551543[182] = 0.0;
   out_5609101688286551543[183] = 0.0;
   out_5609101688286551543[184] = 0.0;
   out_5609101688286551543[185] = 0.0;
   out_5609101688286551543[186] = 0.0;
   out_5609101688286551543[187] = 0.0;
   out_5609101688286551543[188] = 0.0;
   out_5609101688286551543[189] = 0.0;
   out_5609101688286551543[190] = 1.0;
   out_5609101688286551543[191] = 0.0;
   out_5609101688286551543[192] = 0.0;
   out_5609101688286551543[193] = 0.0;
   out_5609101688286551543[194] = 0.0;
   out_5609101688286551543[195] = 0.0;
   out_5609101688286551543[196] = 0.0;
   out_5609101688286551543[197] = 0.0;
   out_5609101688286551543[198] = 0.0;
   out_5609101688286551543[199] = 0.0;
   out_5609101688286551543[200] = 0.0;
   out_5609101688286551543[201] = 0.0;
   out_5609101688286551543[202] = 0.0;
   out_5609101688286551543[203] = 0.0;
   out_5609101688286551543[204] = 0.0;
   out_5609101688286551543[205] = 0.0;
   out_5609101688286551543[206] = 0.0;
   out_5609101688286551543[207] = 0.0;
   out_5609101688286551543[208] = 0.0;
   out_5609101688286551543[209] = 1.0;
   out_5609101688286551543[210] = 0.0;
   out_5609101688286551543[211] = 0.0;
   out_5609101688286551543[212] = 0.0;
   out_5609101688286551543[213] = 0.0;
   out_5609101688286551543[214] = 0.0;
   out_5609101688286551543[215] = 0.0;
   out_5609101688286551543[216] = 0.0;
   out_5609101688286551543[217] = 0.0;
   out_5609101688286551543[218] = 0.0;
   out_5609101688286551543[219] = 0.0;
   out_5609101688286551543[220] = 0.0;
   out_5609101688286551543[221] = 0.0;
   out_5609101688286551543[222] = 0.0;
   out_5609101688286551543[223] = 0.0;
   out_5609101688286551543[224] = 0.0;
   out_5609101688286551543[225] = 0.0;
   out_5609101688286551543[226] = 0.0;
   out_5609101688286551543[227] = 0.0;
   out_5609101688286551543[228] = 1.0;
   out_5609101688286551543[229] = 0.0;
   out_5609101688286551543[230] = 0.0;
   out_5609101688286551543[231] = 0.0;
   out_5609101688286551543[232] = 0.0;
   out_5609101688286551543[233] = 0.0;
   out_5609101688286551543[234] = 0.0;
   out_5609101688286551543[235] = 0.0;
   out_5609101688286551543[236] = 0.0;
   out_5609101688286551543[237] = 0.0;
   out_5609101688286551543[238] = 0.0;
   out_5609101688286551543[239] = 0.0;
   out_5609101688286551543[240] = 0.0;
   out_5609101688286551543[241] = 0.0;
   out_5609101688286551543[242] = 0.0;
   out_5609101688286551543[243] = 0.0;
   out_5609101688286551543[244] = 0.0;
   out_5609101688286551543[245] = 0.0;
   out_5609101688286551543[246] = 0.0;
   out_5609101688286551543[247] = 1.0;
   out_5609101688286551543[248] = 0.0;
   out_5609101688286551543[249] = 0.0;
   out_5609101688286551543[250] = 0.0;
   out_5609101688286551543[251] = 0.0;
   out_5609101688286551543[252] = 0.0;
   out_5609101688286551543[253] = 0.0;
   out_5609101688286551543[254] = 0.0;
   out_5609101688286551543[255] = 0.0;
   out_5609101688286551543[256] = 0.0;
   out_5609101688286551543[257] = 0.0;
   out_5609101688286551543[258] = 0.0;
   out_5609101688286551543[259] = 0.0;
   out_5609101688286551543[260] = 0.0;
   out_5609101688286551543[261] = 0.0;
   out_5609101688286551543[262] = 0.0;
   out_5609101688286551543[263] = 0.0;
   out_5609101688286551543[264] = 0.0;
   out_5609101688286551543[265] = 0.0;
   out_5609101688286551543[266] = 1.0;
   out_5609101688286551543[267] = 0.0;
   out_5609101688286551543[268] = 0.0;
   out_5609101688286551543[269] = 0.0;
   out_5609101688286551543[270] = 0.0;
   out_5609101688286551543[271] = 0.0;
   out_5609101688286551543[272] = 0.0;
   out_5609101688286551543[273] = 0.0;
   out_5609101688286551543[274] = 0.0;
   out_5609101688286551543[275] = 0.0;
   out_5609101688286551543[276] = 0.0;
   out_5609101688286551543[277] = 0.0;
   out_5609101688286551543[278] = 0.0;
   out_5609101688286551543[279] = 0.0;
   out_5609101688286551543[280] = 0.0;
   out_5609101688286551543[281] = 0.0;
   out_5609101688286551543[282] = 0.0;
   out_5609101688286551543[283] = 0.0;
   out_5609101688286551543[284] = 0.0;
   out_5609101688286551543[285] = 1.0;
   out_5609101688286551543[286] = 0.0;
   out_5609101688286551543[287] = 0.0;
   out_5609101688286551543[288] = 0.0;
   out_5609101688286551543[289] = 0.0;
   out_5609101688286551543[290] = 0.0;
   out_5609101688286551543[291] = 0.0;
   out_5609101688286551543[292] = 0.0;
   out_5609101688286551543[293] = 0.0;
   out_5609101688286551543[294] = 0.0;
   out_5609101688286551543[295] = 0.0;
   out_5609101688286551543[296] = 0.0;
   out_5609101688286551543[297] = 0.0;
   out_5609101688286551543[298] = 0.0;
   out_5609101688286551543[299] = 0.0;
   out_5609101688286551543[300] = 0.0;
   out_5609101688286551543[301] = 0.0;
   out_5609101688286551543[302] = 0.0;
   out_5609101688286551543[303] = 0.0;
   out_5609101688286551543[304] = 1.0;
   out_5609101688286551543[305] = 0.0;
   out_5609101688286551543[306] = 0.0;
   out_5609101688286551543[307] = 0.0;
   out_5609101688286551543[308] = 0.0;
   out_5609101688286551543[309] = 0.0;
   out_5609101688286551543[310] = 0.0;
   out_5609101688286551543[311] = 0.0;
   out_5609101688286551543[312] = 0.0;
   out_5609101688286551543[313] = 0.0;
   out_5609101688286551543[314] = 0.0;
   out_5609101688286551543[315] = 0.0;
   out_5609101688286551543[316] = 0.0;
   out_5609101688286551543[317] = 0.0;
   out_5609101688286551543[318] = 0.0;
   out_5609101688286551543[319] = 0.0;
   out_5609101688286551543[320] = 0.0;
   out_5609101688286551543[321] = 0.0;
   out_5609101688286551543[322] = 0.0;
   out_5609101688286551543[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7569072100492540158) {
   out_7569072100492540158[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7569072100492540158[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7569072100492540158[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7569072100492540158[3] = dt*state[12] + state[3];
   out_7569072100492540158[4] = dt*state[13] + state[4];
   out_7569072100492540158[5] = dt*state[14] + state[5];
   out_7569072100492540158[6] = state[6];
   out_7569072100492540158[7] = state[7];
   out_7569072100492540158[8] = state[8];
   out_7569072100492540158[9] = state[9];
   out_7569072100492540158[10] = state[10];
   out_7569072100492540158[11] = state[11];
   out_7569072100492540158[12] = state[12];
   out_7569072100492540158[13] = state[13];
   out_7569072100492540158[14] = state[14];
   out_7569072100492540158[15] = state[15];
   out_7569072100492540158[16] = state[16];
   out_7569072100492540158[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8167962041802784598) {
   out_8167962041802784598[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8167962041802784598[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8167962041802784598[2] = 0;
   out_8167962041802784598[3] = 0;
   out_8167962041802784598[4] = 0;
   out_8167962041802784598[5] = 0;
   out_8167962041802784598[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8167962041802784598[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8167962041802784598[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8167962041802784598[9] = 0;
   out_8167962041802784598[10] = 0;
   out_8167962041802784598[11] = 0;
   out_8167962041802784598[12] = 0;
   out_8167962041802784598[13] = 0;
   out_8167962041802784598[14] = 0;
   out_8167962041802784598[15] = 0;
   out_8167962041802784598[16] = 0;
   out_8167962041802784598[17] = 0;
   out_8167962041802784598[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8167962041802784598[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8167962041802784598[20] = 0;
   out_8167962041802784598[21] = 0;
   out_8167962041802784598[22] = 0;
   out_8167962041802784598[23] = 0;
   out_8167962041802784598[24] = 0;
   out_8167962041802784598[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8167962041802784598[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8167962041802784598[27] = 0;
   out_8167962041802784598[28] = 0;
   out_8167962041802784598[29] = 0;
   out_8167962041802784598[30] = 0;
   out_8167962041802784598[31] = 0;
   out_8167962041802784598[32] = 0;
   out_8167962041802784598[33] = 0;
   out_8167962041802784598[34] = 0;
   out_8167962041802784598[35] = 0;
   out_8167962041802784598[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8167962041802784598[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8167962041802784598[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8167962041802784598[39] = 0;
   out_8167962041802784598[40] = 0;
   out_8167962041802784598[41] = 0;
   out_8167962041802784598[42] = 0;
   out_8167962041802784598[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8167962041802784598[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8167962041802784598[45] = 0;
   out_8167962041802784598[46] = 0;
   out_8167962041802784598[47] = 0;
   out_8167962041802784598[48] = 0;
   out_8167962041802784598[49] = 0;
   out_8167962041802784598[50] = 0;
   out_8167962041802784598[51] = 0;
   out_8167962041802784598[52] = 0;
   out_8167962041802784598[53] = 0;
   out_8167962041802784598[54] = 0;
   out_8167962041802784598[55] = 0;
   out_8167962041802784598[56] = 0;
   out_8167962041802784598[57] = 1;
   out_8167962041802784598[58] = 0;
   out_8167962041802784598[59] = 0;
   out_8167962041802784598[60] = 0;
   out_8167962041802784598[61] = 0;
   out_8167962041802784598[62] = 0;
   out_8167962041802784598[63] = 0;
   out_8167962041802784598[64] = 0;
   out_8167962041802784598[65] = 0;
   out_8167962041802784598[66] = dt;
   out_8167962041802784598[67] = 0;
   out_8167962041802784598[68] = 0;
   out_8167962041802784598[69] = 0;
   out_8167962041802784598[70] = 0;
   out_8167962041802784598[71] = 0;
   out_8167962041802784598[72] = 0;
   out_8167962041802784598[73] = 0;
   out_8167962041802784598[74] = 0;
   out_8167962041802784598[75] = 0;
   out_8167962041802784598[76] = 1;
   out_8167962041802784598[77] = 0;
   out_8167962041802784598[78] = 0;
   out_8167962041802784598[79] = 0;
   out_8167962041802784598[80] = 0;
   out_8167962041802784598[81] = 0;
   out_8167962041802784598[82] = 0;
   out_8167962041802784598[83] = 0;
   out_8167962041802784598[84] = 0;
   out_8167962041802784598[85] = dt;
   out_8167962041802784598[86] = 0;
   out_8167962041802784598[87] = 0;
   out_8167962041802784598[88] = 0;
   out_8167962041802784598[89] = 0;
   out_8167962041802784598[90] = 0;
   out_8167962041802784598[91] = 0;
   out_8167962041802784598[92] = 0;
   out_8167962041802784598[93] = 0;
   out_8167962041802784598[94] = 0;
   out_8167962041802784598[95] = 1;
   out_8167962041802784598[96] = 0;
   out_8167962041802784598[97] = 0;
   out_8167962041802784598[98] = 0;
   out_8167962041802784598[99] = 0;
   out_8167962041802784598[100] = 0;
   out_8167962041802784598[101] = 0;
   out_8167962041802784598[102] = 0;
   out_8167962041802784598[103] = 0;
   out_8167962041802784598[104] = dt;
   out_8167962041802784598[105] = 0;
   out_8167962041802784598[106] = 0;
   out_8167962041802784598[107] = 0;
   out_8167962041802784598[108] = 0;
   out_8167962041802784598[109] = 0;
   out_8167962041802784598[110] = 0;
   out_8167962041802784598[111] = 0;
   out_8167962041802784598[112] = 0;
   out_8167962041802784598[113] = 0;
   out_8167962041802784598[114] = 1;
   out_8167962041802784598[115] = 0;
   out_8167962041802784598[116] = 0;
   out_8167962041802784598[117] = 0;
   out_8167962041802784598[118] = 0;
   out_8167962041802784598[119] = 0;
   out_8167962041802784598[120] = 0;
   out_8167962041802784598[121] = 0;
   out_8167962041802784598[122] = 0;
   out_8167962041802784598[123] = 0;
   out_8167962041802784598[124] = 0;
   out_8167962041802784598[125] = 0;
   out_8167962041802784598[126] = 0;
   out_8167962041802784598[127] = 0;
   out_8167962041802784598[128] = 0;
   out_8167962041802784598[129] = 0;
   out_8167962041802784598[130] = 0;
   out_8167962041802784598[131] = 0;
   out_8167962041802784598[132] = 0;
   out_8167962041802784598[133] = 1;
   out_8167962041802784598[134] = 0;
   out_8167962041802784598[135] = 0;
   out_8167962041802784598[136] = 0;
   out_8167962041802784598[137] = 0;
   out_8167962041802784598[138] = 0;
   out_8167962041802784598[139] = 0;
   out_8167962041802784598[140] = 0;
   out_8167962041802784598[141] = 0;
   out_8167962041802784598[142] = 0;
   out_8167962041802784598[143] = 0;
   out_8167962041802784598[144] = 0;
   out_8167962041802784598[145] = 0;
   out_8167962041802784598[146] = 0;
   out_8167962041802784598[147] = 0;
   out_8167962041802784598[148] = 0;
   out_8167962041802784598[149] = 0;
   out_8167962041802784598[150] = 0;
   out_8167962041802784598[151] = 0;
   out_8167962041802784598[152] = 1;
   out_8167962041802784598[153] = 0;
   out_8167962041802784598[154] = 0;
   out_8167962041802784598[155] = 0;
   out_8167962041802784598[156] = 0;
   out_8167962041802784598[157] = 0;
   out_8167962041802784598[158] = 0;
   out_8167962041802784598[159] = 0;
   out_8167962041802784598[160] = 0;
   out_8167962041802784598[161] = 0;
   out_8167962041802784598[162] = 0;
   out_8167962041802784598[163] = 0;
   out_8167962041802784598[164] = 0;
   out_8167962041802784598[165] = 0;
   out_8167962041802784598[166] = 0;
   out_8167962041802784598[167] = 0;
   out_8167962041802784598[168] = 0;
   out_8167962041802784598[169] = 0;
   out_8167962041802784598[170] = 0;
   out_8167962041802784598[171] = 1;
   out_8167962041802784598[172] = 0;
   out_8167962041802784598[173] = 0;
   out_8167962041802784598[174] = 0;
   out_8167962041802784598[175] = 0;
   out_8167962041802784598[176] = 0;
   out_8167962041802784598[177] = 0;
   out_8167962041802784598[178] = 0;
   out_8167962041802784598[179] = 0;
   out_8167962041802784598[180] = 0;
   out_8167962041802784598[181] = 0;
   out_8167962041802784598[182] = 0;
   out_8167962041802784598[183] = 0;
   out_8167962041802784598[184] = 0;
   out_8167962041802784598[185] = 0;
   out_8167962041802784598[186] = 0;
   out_8167962041802784598[187] = 0;
   out_8167962041802784598[188] = 0;
   out_8167962041802784598[189] = 0;
   out_8167962041802784598[190] = 1;
   out_8167962041802784598[191] = 0;
   out_8167962041802784598[192] = 0;
   out_8167962041802784598[193] = 0;
   out_8167962041802784598[194] = 0;
   out_8167962041802784598[195] = 0;
   out_8167962041802784598[196] = 0;
   out_8167962041802784598[197] = 0;
   out_8167962041802784598[198] = 0;
   out_8167962041802784598[199] = 0;
   out_8167962041802784598[200] = 0;
   out_8167962041802784598[201] = 0;
   out_8167962041802784598[202] = 0;
   out_8167962041802784598[203] = 0;
   out_8167962041802784598[204] = 0;
   out_8167962041802784598[205] = 0;
   out_8167962041802784598[206] = 0;
   out_8167962041802784598[207] = 0;
   out_8167962041802784598[208] = 0;
   out_8167962041802784598[209] = 1;
   out_8167962041802784598[210] = 0;
   out_8167962041802784598[211] = 0;
   out_8167962041802784598[212] = 0;
   out_8167962041802784598[213] = 0;
   out_8167962041802784598[214] = 0;
   out_8167962041802784598[215] = 0;
   out_8167962041802784598[216] = 0;
   out_8167962041802784598[217] = 0;
   out_8167962041802784598[218] = 0;
   out_8167962041802784598[219] = 0;
   out_8167962041802784598[220] = 0;
   out_8167962041802784598[221] = 0;
   out_8167962041802784598[222] = 0;
   out_8167962041802784598[223] = 0;
   out_8167962041802784598[224] = 0;
   out_8167962041802784598[225] = 0;
   out_8167962041802784598[226] = 0;
   out_8167962041802784598[227] = 0;
   out_8167962041802784598[228] = 1;
   out_8167962041802784598[229] = 0;
   out_8167962041802784598[230] = 0;
   out_8167962041802784598[231] = 0;
   out_8167962041802784598[232] = 0;
   out_8167962041802784598[233] = 0;
   out_8167962041802784598[234] = 0;
   out_8167962041802784598[235] = 0;
   out_8167962041802784598[236] = 0;
   out_8167962041802784598[237] = 0;
   out_8167962041802784598[238] = 0;
   out_8167962041802784598[239] = 0;
   out_8167962041802784598[240] = 0;
   out_8167962041802784598[241] = 0;
   out_8167962041802784598[242] = 0;
   out_8167962041802784598[243] = 0;
   out_8167962041802784598[244] = 0;
   out_8167962041802784598[245] = 0;
   out_8167962041802784598[246] = 0;
   out_8167962041802784598[247] = 1;
   out_8167962041802784598[248] = 0;
   out_8167962041802784598[249] = 0;
   out_8167962041802784598[250] = 0;
   out_8167962041802784598[251] = 0;
   out_8167962041802784598[252] = 0;
   out_8167962041802784598[253] = 0;
   out_8167962041802784598[254] = 0;
   out_8167962041802784598[255] = 0;
   out_8167962041802784598[256] = 0;
   out_8167962041802784598[257] = 0;
   out_8167962041802784598[258] = 0;
   out_8167962041802784598[259] = 0;
   out_8167962041802784598[260] = 0;
   out_8167962041802784598[261] = 0;
   out_8167962041802784598[262] = 0;
   out_8167962041802784598[263] = 0;
   out_8167962041802784598[264] = 0;
   out_8167962041802784598[265] = 0;
   out_8167962041802784598[266] = 1;
   out_8167962041802784598[267] = 0;
   out_8167962041802784598[268] = 0;
   out_8167962041802784598[269] = 0;
   out_8167962041802784598[270] = 0;
   out_8167962041802784598[271] = 0;
   out_8167962041802784598[272] = 0;
   out_8167962041802784598[273] = 0;
   out_8167962041802784598[274] = 0;
   out_8167962041802784598[275] = 0;
   out_8167962041802784598[276] = 0;
   out_8167962041802784598[277] = 0;
   out_8167962041802784598[278] = 0;
   out_8167962041802784598[279] = 0;
   out_8167962041802784598[280] = 0;
   out_8167962041802784598[281] = 0;
   out_8167962041802784598[282] = 0;
   out_8167962041802784598[283] = 0;
   out_8167962041802784598[284] = 0;
   out_8167962041802784598[285] = 1;
   out_8167962041802784598[286] = 0;
   out_8167962041802784598[287] = 0;
   out_8167962041802784598[288] = 0;
   out_8167962041802784598[289] = 0;
   out_8167962041802784598[290] = 0;
   out_8167962041802784598[291] = 0;
   out_8167962041802784598[292] = 0;
   out_8167962041802784598[293] = 0;
   out_8167962041802784598[294] = 0;
   out_8167962041802784598[295] = 0;
   out_8167962041802784598[296] = 0;
   out_8167962041802784598[297] = 0;
   out_8167962041802784598[298] = 0;
   out_8167962041802784598[299] = 0;
   out_8167962041802784598[300] = 0;
   out_8167962041802784598[301] = 0;
   out_8167962041802784598[302] = 0;
   out_8167962041802784598[303] = 0;
   out_8167962041802784598[304] = 1;
   out_8167962041802784598[305] = 0;
   out_8167962041802784598[306] = 0;
   out_8167962041802784598[307] = 0;
   out_8167962041802784598[308] = 0;
   out_8167962041802784598[309] = 0;
   out_8167962041802784598[310] = 0;
   out_8167962041802784598[311] = 0;
   out_8167962041802784598[312] = 0;
   out_8167962041802784598[313] = 0;
   out_8167962041802784598[314] = 0;
   out_8167962041802784598[315] = 0;
   out_8167962041802784598[316] = 0;
   out_8167962041802784598[317] = 0;
   out_8167962041802784598[318] = 0;
   out_8167962041802784598[319] = 0;
   out_8167962041802784598[320] = 0;
   out_8167962041802784598[321] = 0;
   out_8167962041802784598[322] = 0;
   out_8167962041802784598[323] = 1;
}
void h_4(double *state, double *unused, double *out_3316709105905953159) {
   out_3316709105905953159[0] = state[6] + state[9];
   out_3316709105905953159[1] = state[7] + state[10];
   out_3316709105905953159[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7996832053447561842) {
   out_7996832053447561842[0] = 0;
   out_7996832053447561842[1] = 0;
   out_7996832053447561842[2] = 0;
   out_7996832053447561842[3] = 0;
   out_7996832053447561842[4] = 0;
   out_7996832053447561842[5] = 0;
   out_7996832053447561842[6] = 1;
   out_7996832053447561842[7] = 0;
   out_7996832053447561842[8] = 0;
   out_7996832053447561842[9] = 1;
   out_7996832053447561842[10] = 0;
   out_7996832053447561842[11] = 0;
   out_7996832053447561842[12] = 0;
   out_7996832053447561842[13] = 0;
   out_7996832053447561842[14] = 0;
   out_7996832053447561842[15] = 0;
   out_7996832053447561842[16] = 0;
   out_7996832053447561842[17] = 0;
   out_7996832053447561842[18] = 0;
   out_7996832053447561842[19] = 0;
   out_7996832053447561842[20] = 0;
   out_7996832053447561842[21] = 0;
   out_7996832053447561842[22] = 0;
   out_7996832053447561842[23] = 0;
   out_7996832053447561842[24] = 0;
   out_7996832053447561842[25] = 1;
   out_7996832053447561842[26] = 0;
   out_7996832053447561842[27] = 0;
   out_7996832053447561842[28] = 1;
   out_7996832053447561842[29] = 0;
   out_7996832053447561842[30] = 0;
   out_7996832053447561842[31] = 0;
   out_7996832053447561842[32] = 0;
   out_7996832053447561842[33] = 0;
   out_7996832053447561842[34] = 0;
   out_7996832053447561842[35] = 0;
   out_7996832053447561842[36] = 0;
   out_7996832053447561842[37] = 0;
   out_7996832053447561842[38] = 0;
   out_7996832053447561842[39] = 0;
   out_7996832053447561842[40] = 0;
   out_7996832053447561842[41] = 0;
   out_7996832053447561842[42] = 0;
   out_7996832053447561842[43] = 0;
   out_7996832053447561842[44] = 1;
   out_7996832053447561842[45] = 0;
   out_7996832053447561842[46] = 0;
   out_7996832053447561842[47] = 1;
   out_7996832053447561842[48] = 0;
   out_7996832053447561842[49] = 0;
   out_7996832053447561842[50] = 0;
   out_7996832053447561842[51] = 0;
   out_7996832053447561842[52] = 0;
   out_7996832053447561842[53] = 0;
}
void h_10(double *state, double *unused, double *out_193844933843895775) {
   out_193844933843895775[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_193844933843895775[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_193844933843895775[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4408406822116210481) {
   out_4408406822116210481[0] = 0;
   out_4408406822116210481[1] = 9.8100000000000005*cos(state[1]);
   out_4408406822116210481[2] = 0;
   out_4408406822116210481[3] = 0;
   out_4408406822116210481[4] = -state[8];
   out_4408406822116210481[5] = state[7];
   out_4408406822116210481[6] = 0;
   out_4408406822116210481[7] = state[5];
   out_4408406822116210481[8] = -state[4];
   out_4408406822116210481[9] = 0;
   out_4408406822116210481[10] = 0;
   out_4408406822116210481[11] = 0;
   out_4408406822116210481[12] = 1;
   out_4408406822116210481[13] = 0;
   out_4408406822116210481[14] = 0;
   out_4408406822116210481[15] = 1;
   out_4408406822116210481[16] = 0;
   out_4408406822116210481[17] = 0;
   out_4408406822116210481[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4408406822116210481[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4408406822116210481[20] = 0;
   out_4408406822116210481[21] = state[8];
   out_4408406822116210481[22] = 0;
   out_4408406822116210481[23] = -state[6];
   out_4408406822116210481[24] = -state[5];
   out_4408406822116210481[25] = 0;
   out_4408406822116210481[26] = state[3];
   out_4408406822116210481[27] = 0;
   out_4408406822116210481[28] = 0;
   out_4408406822116210481[29] = 0;
   out_4408406822116210481[30] = 0;
   out_4408406822116210481[31] = 1;
   out_4408406822116210481[32] = 0;
   out_4408406822116210481[33] = 0;
   out_4408406822116210481[34] = 1;
   out_4408406822116210481[35] = 0;
   out_4408406822116210481[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4408406822116210481[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4408406822116210481[38] = 0;
   out_4408406822116210481[39] = -state[7];
   out_4408406822116210481[40] = state[6];
   out_4408406822116210481[41] = 0;
   out_4408406822116210481[42] = state[4];
   out_4408406822116210481[43] = -state[3];
   out_4408406822116210481[44] = 0;
   out_4408406822116210481[45] = 0;
   out_4408406822116210481[46] = 0;
   out_4408406822116210481[47] = 0;
   out_4408406822116210481[48] = 0;
   out_4408406822116210481[49] = 0;
   out_4408406822116210481[50] = 1;
   out_4408406822116210481[51] = 0;
   out_4408406822116210481[52] = 0;
   out_4408406822116210481[53] = 1;
}
void h_13(double *state, double *unused, double *out_1204531512082950503) {
   out_1204531512082950503[0] = state[3];
   out_1204531512082950503[1] = state[4];
   out_1204531512082950503[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4784558228115229041) {
   out_4784558228115229041[0] = 0;
   out_4784558228115229041[1] = 0;
   out_4784558228115229041[2] = 0;
   out_4784558228115229041[3] = 1;
   out_4784558228115229041[4] = 0;
   out_4784558228115229041[5] = 0;
   out_4784558228115229041[6] = 0;
   out_4784558228115229041[7] = 0;
   out_4784558228115229041[8] = 0;
   out_4784558228115229041[9] = 0;
   out_4784558228115229041[10] = 0;
   out_4784558228115229041[11] = 0;
   out_4784558228115229041[12] = 0;
   out_4784558228115229041[13] = 0;
   out_4784558228115229041[14] = 0;
   out_4784558228115229041[15] = 0;
   out_4784558228115229041[16] = 0;
   out_4784558228115229041[17] = 0;
   out_4784558228115229041[18] = 0;
   out_4784558228115229041[19] = 0;
   out_4784558228115229041[20] = 0;
   out_4784558228115229041[21] = 0;
   out_4784558228115229041[22] = 1;
   out_4784558228115229041[23] = 0;
   out_4784558228115229041[24] = 0;
   out_4784558228115229041[25] = 0;
   out_4784558228115229041[26] = 0;
   out_4784558228115229041[27] = 0;
   out_4784558228115229041[28] = 0;
   out_4784558228115229041[29] = 0;
   out_4784558228115229041[30] = 0;
   out_4784558228115229041[31] = 0;
   out_4784558228115229041[32] = 0;
   out_4784558228115229041[33] = 0;
   out_4784558228115229041[34] = 0;
   out_4784558228115229041[35] = 0;
   out_4784558228115229041[36] = 0;
   out_4784558228115229041[37] = 0;
   out_4784558228115229041[38] = 0;
   out_4784558228115229041[39] = 0;
   out_4784558228115229041[40] = 0;
   out_4784558228115229041[41] = 1;
   out_4784558228115229041[42] = 0;
   out_4784558228115229041[43] = 0;
   out_4784558228115229041[44] = 0;
   out_4784558228115229041[45] = 0;
   out_4784558228115229041[46] = 0;
   out_4784558228115229041[47] = 0;
   out_4784558228115229041[48] = 0;
   out_4784558228115229041[49] = 0;
   out_4784558228115229041[50] = 0;
   out_4784558228115229041[51] = 0;
   out_4784558228115229041[52] = 0;
   out_4784558228115229041[53] = 0;
}
void h_14(double *state, double *unused, double *out_216567707369214250) {
   out_216567707369214250[0] = state[6];
   out_216567707369214250[1] = state[7];
   out_216567707369214250[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2968766204982249350) {
   out_2968766204982249350[0] = 0;
   out_2968766204982249350[1] = 0;
   out_2968766204982249350[2] = 0;
   out_2968766204982249350[3] = 0;
   out_2968766204982249350[4] = 0;
   out_2968766204982249350[5] = 0;
   out_2968766204982249350[6] = 1;
   out_2968766204982249350[7] = 0;
   out_2968766204982249350[8] = 0;
   out_2968766204982249350[9] = 0;
   out_2968766204982249350[10] = 0;
   out_2968766204982249350[11] = 0;
   out_2968766204982249350[12] = 0;
   out_2968766204982249350[13] = 0;
   out_2968766204982249350[14] = 0;
   out_2968766204982249350[15] = 0;
   out_2968766204982249350[16] = 0;
   out_2968766204982249350[17] = 0;
   out_2968766204982249350[18] = 0;
   out_2968766204982249350[19] = 0;
   out_2968766204982249350[20] = 0;
   out_2968766204982249350[21] = 0;
   out_2968766204982249350[22] = 0;
   out_2968766204982249350[23] = 0;
   out_2968766204982249350[24] = 0;
   out_2968766204982249350[25] = 1;
   out_2968766204982249350[26] = 0;
   out_2968766204982249350[27] = 0;
   out_2968766204982249350[28] = 0;
   out_2968766204982249350[29] = 0;
   out_2968766204982249350[30] = 0;
   out_2968766204982249350[31] = 0;
   out_2968766204982249350[32] = 0;
   out_2968766204982249350[33] = 0;
   out_2968766204982249350[34] = 0;
   out_2968766204982249350[35] = 0;
   out_2968766204982249350[36] = 0;
   out_2968766204982249350[37] = 0;
   out_2968766204982249350[38] = 0;
   out_2968766204982249350[39] = 0;
   out_2968766204982249350[40] = 0;
   out_2968766204982249350[41] = 0;
   out_2968766204982249350[42] = 0;
   out_2968766204982249350[43] = 0;
   out_2968766204982249350[44] = 1;
   out_2968766204982249350[45] = 0;
   out_2968766204982249350[46] = 0;
   out_2968766204982249350[47] = 0;
   out_2968766204982249350[48] = 0;
   out_2968766204982249350[49] = 0;
   out_2968766204982249350[50] = 0;
   out_2968766204982249350[51] = 0;
   out_2968766204982249350[52] = 0;
   out_2968766204982249350[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5856463367291893394) {
  err_fun(nom_x, delta_x, out_5856463367291893394);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7637645871253137066) {
  inv_err_fun(nom_x, true_x, out_7637645871253137066);
}
void pose_H_mod_fun(double *state, double *out_5609101688286551543) {
  H_mod_fun(state, out_5609101688286551543);
}
void pose_f_fun(double *state, double dt, double *out_7569072100492540158) {
  f_fun(state,  dt, out_7569072100492540158);
}
void pose_F_fun(double *state, double dt, double *out_8167962041802784598) {
  F_fun(state,  dt, out_8167962041802784598);
}
void pose_h_4(double *state, double *unused, double *out_3316709105905953159) {
  h_4(state, unused, out_3316709105905953159);
}
void pose_H_4(double *state, double *unused, double *out_7996832053447561842) {
  H_4(state, unused, out_7996832053447561842);
}
void pose_h_10(double *state, double *unused, double *out_193844933843895775) {
  h_10(state, unused, out_193844933843895775);
}
void pose_H_10(double *state, double *unused, double *out_4408406822116210481) {
  H_10(state, unused, out_4408406822116210481);
}
void pose_h_13(double *state, double *unused, double *out_1204531512082950503) {
  h_13(state, unused, out_1204531512082950503);
}
void pose_H_13(double *state, double *unused, double *out_4784558228115229041) {
  H_13(state, unused, out_4784558228115229041);
}
void pose_h_14(double *state, double *unused, double *out_216567707369214250) {
  h_14(state, unused, out_216567707369214250);
}
void pose_H_14(double *state, double *unused, double *out_2968766204982249350) {
  H_14(state, unused, out_2968766204982249350);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
