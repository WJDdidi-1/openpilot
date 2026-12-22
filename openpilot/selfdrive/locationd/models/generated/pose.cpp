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
void err_fun(double *nom_x, double *delta_x, double *out_2872776147683781927) {
   out_2872776147683781927[0] = delta_x[0] + nom_x[0];
   out_2872776147683781927[1] = delta_x[1] + nom_x[1];
   out_2872776147683781927[2] = delta_x[2] + nom_x[2];
   out_2872776147683781927[3] = delta_x[3] + nom_x[3];
   out_2872776147683781927[4] = delta_x[4] + nom_x[4];
   out_2872776147683781927[5] = delta_x[5] + nom_x[5];
   out_2872776147683781927[6] = delta_x[6] + nom_x[6];
   out_2872776147683781927[7] = delta_x[7] + nom_x[7];
   out_2872776147683781927[8] = delta_x[8] + nom_x[8];
   out_2872776147683781927[9] = delta_x[9] + nom_x[9];
   out_2872776147683781927[10] = delta_x[10] + nom_x[10];
   out_2872776147683781927[11] = delta_x[11] + nom_x[11];
   out_2872776147683781927[12] = delta_x[12] + nom_x[12];
   out_2872776147683781927[13] = delta_x[13] + nom_x[13];
   out_2872776147683781927[14] = delta_x[14] + nom_x[14];
   out_2872776147683781927[15] = delta_x[15] + nom_x[15];
   out_2872776147683781927[16] = delta_x[16] + nom_x[16];
   out_2872776147683781927[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6701077628825914302) {
   out_6701077628825914302[0] = -nom_x[0] + true_x[0];
   out_6701077628825914302[1] = -nom_x[1] + true_x[1];
   out_6701077628825914302[2] = -nom_x[2] + true_x[2];
   out_6701077628825914302[3] = -nom_x[3] + true_x[3];
   out_6701077628825914302[4] = -nom_x[4] + true_x[4];
   out_6701077628825914302[5] = -nom_x[5] + true_x[5];
   out_6701077628825914302[6] = -nom_x[6] + true_x[6];
   out_6701077628825914302[7] = -nom_x[7] + true_x[7];
   out_6701077628825914302[8] = -nom_x[8] + true_x[8];
   out_6701077628825914302[9] = -nom_x[9] + true_x[9];
   out_6701077628825914302[10] = -nom_x[10] + true_x[10];
   out_6701077628825914302[11] = -nom_x[11] + true_x[11];
   out_6701077628825914302[12] = -nom_x[12] + true_x[12];
   out_6701077628825914302[13] = -nom_x[13] + true_x[13];
   out_6701077628825914302[14] = -nom_x[14] + true_x[14];
   out_6701077628825914302[15] = -nom_x[15] + true_x[15];
   out_6701077628825914302[16] = -nom_x[16] + true_x[16];
   out_6701077628825914302[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5816790834296144156) {
   out_5816790834296144156[0] = 1.0;
   out_5816790834296144156[1] = 0.0;
   out_5816790834296144156[2] = 0.0;
   out_5816790834296144156[3] = 0.0;
   out_5816790834296144156[4] = 0.0;
   out_5816790834296144156[5] = 0.0;
   out_5816790834296144156[6] = 0.0;
   out_5816790834296144156[7] = 0.0;
   out_5816790834296144156[8] = 0.0;
   out_5816790834296144156[9] = 0.0;
   out_5816790834296144156[10] = 0.0;
   out_5816790834296144156[11] = 0.0;
   out_5816790834296144156[12] = 0.0;
   out_5816790834296144156[13] = 0.0;
   out_5816790834296144156[14] = 0.0;
   out_5816790834296144156[15] = 0.0;
   out_5816790834296144156[16] = 0.0;
   out_5816790834296144156[17] = 0.0;
   out_5816790834296144156[18] = 0.0;
   out_5816790834296144156[19] = 1.0;
   out_5816790834296144156[20] = 0.0;
   out_5816790834296144156[21] = 0.0;
   out_5816790834296144156[22] = 0.0;
   out_5816790834296144156[23] = 0.0;
   out_5816790834296144156[24] = 0.0;
   out_5816790834296144156[25] = 0.0;
   out_5816790834296144156[26] = 0.0;
   out_5816790834296144156[27] = 0.0;
   out_5816790834296144156[28] = 0.0;
   out_5816790834296144156[29] = 0.0;
   out_5816790834296144156[30] = 0.0;
   out_5816790834296144156[31] = 0.0;
   out_5816790834296144156[32] = 0.0;
   out_5816790834296144156[33] = 0.0;
   out_5816790834296144156[34] = 0.0;
   out_5816790834296144156[35] = 0.0;
   out_5816790834296144156[36] = 0.0;
   out_5816790834296144156[37] = 0.0;
   out_5816790834296144156[38] = 1.0;
   out_5816790834296144156[39] = 0.0;
   out_5816790834296144156[40] = 0.0;
   out_5816790834296144156[41] = 0.0;
   out_5816790834296144156[42] = 0.0;
   out_5816790834296144156[43] = 0.0;
   out_5816790834296144156[44] = 0.0;
   out_5816790834296144156[45] = 0.0;
   out_5816790834296144156[46] = 0.0;
   out_5816790834296144156[47] = 0.0;
   out_5816790834296144156[48] = 0.0;
   out_5816790834296144156[49] = 0.0;
   out_5816790834296144156[50] = 0.0;
   out_5816790834296144156[51] = 0.0;
   out_5816790834296144156[52] = 0.0;
   out_5816790834296144156[53] = 0.0;
   out_5816790834296144156[54] = 0.0;
   out_5816790834296144156[55] = 0.0;
   out_5816790834296144156[56] = 0.0;
   out_5816790834296144156[57] = 1.0;
   out_5816790834296144156[58] = 0.0;
   out_5816790834296144156[59] = 0.0;
   out_5816790834296144156[60] = 0.0;
   out_5816790834296144156[61] = 0.0;
   out_5816790834296144156[62] = 0.0;
   out_5816790834296144156[63] = 0.0;
   out_5816790834296144156[64] = 0.0;
   out_5816790834296144156[65] = 0.0;
   out_5816790834296144156[66] = 0.0;
   out_5816790834296144156[67] = 0.0;
   out_5816790834296144156[68] = 0.0;
   out_5816790834296144156[69] = 0.0;
   out_5816790834296144156[70] = 0.0;
   out_5816790834296144156[71] = 0.0;
   out_5816790834296144156[72] = 0.0;
   out_5816790834296144156[73] = 0.0;
   out_5816790834296144156[74] = 0.0;
   out_5816790834296144156[75] = 0.0;
   out_5816790834296144156[76] = 1.0;
   out_5816790834296144156[77] = 0.0;
   out_5816790834296144156[78] = 0.0;
   out_5816790834296144156[79] = 0.0;
   out_5816790834296144156[80] = 0.0;
   out_5816790834296144156[81] = 0.0;
   out_5816790834296144156[82] = 0.0;
   out_5816790834296144156[83] = 0.0;
   out_5816790834296144156[84] = 0.0;
   out_5816790834296144156[85] = 0.0;
   out_5816790834296144156[86] = 0.0;
   out_5816790834296144156[87] = 0.0;
   out_5816790834296144156[88] = 0.0;
   out_5816790834296144156[89] = 0.0;
   out_5816790834296144156[90] = 0.0;
   out_5816790834296144156[91] = 0.0;
   out_5816790834296144156[92] = 0.0;
   out_5816790834296144156[93] = 0.0;
   out_5816790834296144156[94] = 0.0;
   out_5816790834296144156[95] = 1.0;
   out_5816790834296144156[96] = 0.0;
   out_5816790834296144156[97] = 0.0;
   out_5816790834296144156[98] = 0.0;
   out_5816790834296144156[99] = 0.0;
   out_5816790834296144156[100] = 0.0;
   out_5816790834296144156[101] = 0.0;
   out_5816790834296144156[102] = 0.0;
   out_5816790834296144156[103] = 0.0;
   out_5816790834296144156[104] = 0.0;
   out_5816790834296144156[105] = 0.0;
   out_5816790834296144156[106] = 0.0;
   out_5816790834296144156[107] = 0.0;
   out_5816790834296144156[108] = 0.0;
   out_5816790834296144156[109] = 0.0;
   out_5816790834296144156[110] = 0.0;
   out_5816790834296144156[111] = 0.0;
   out_5816790834296144156[112] = 0.0;
   out_5816790834296144156[113] = 0.0;
   out_5816790834296144156[114] = 1.0;
   out_5816790834296144156[115] = 0.0;
   out_5816790834296144156[116] = 0.0;
   out_5816790834296144156[117] = 0.0;
   out_5816790834296144156[118] = 0.0;
   out_5816790834296144156[119] = 0.0;
   out_5816790834296144156[120] = 0.0;
   out_5816790834296144156[121] = 0.0;
   out_5816790834296144156[122] = 0.0;
   out_5816790834296144156[123] = 0.0;
   out_5816790834296144156[124] = 0.0;
   out_5816790834296144156[125] = 0.0;
   out_5816790834296144156[126] = 0.0;
   out_5816790834296144156[127] = 0.0;
   out_5816790834296144156[128] = 0.0;
   out_5816790834296144156[129] = 0.0;
   out_5816790834296144156[130] = 0.0;
   out_5816790834296144156[131] = 0.0;
   out_5816790834296144156[132] = 0.0;
   out_5816790834296144156[133] = 1.0;
   out_5816790834296144156[134] = 0.0;
   out_5816790834296144156[135] = 0.0;
   out_5816790834296144156[136] = 0.0;
   out_5816790834296144156[137] = 0.0;
   out_5816790834296144156[138] = 0.0;
   out_5816790834296144156[139] = 0.0;
   out_5816790834296144156[140] = 0.0;
   out_5816790834296144156[141] = 0.0;
   out_5816790834296144156[142] = 0.0;
   out_5816790834296144156[143] = 0.0;
   out_5816790834296144156[144] = 0.0;
   out_5816790834296144156[145] = 0.0;
   out_5816790834296144156[146] = 0.0;
   out_5816790834296144156[147] = 0.0;
   out_5816790834296144156[148] = 0.0;
   out_5816790834296144156[149] = 0.0;
   out_5816790834296144156[150] = 0.0;
   out_5816790834296144156[151] = 0.0;
   out_5816790834296144156[152] = 1.0;
   out_5816790834296144156[153] = 0.0;
   out_5816790834296144156[154] = 0.0;
   out_5816790834296144156[155] = 0.0;
   out_5816790834296144156[156] = 0.0;
   out_5816790834296144156[157] = 0.0;
   out_5816790834296144156[158] = 0.0;
   out_5816790834296144156[159] = 0.0;
   out_5816790834296144156[160] = 0.0;
   out_5816790834296144156[161] = 0.0;
   out_5816790834296144156[162] = 0.0;
   out_5816790834296144156[163] = 0.0;
   out_5816790834296144156[164] = 0.0;
   out_5816790834296144156[165] = 0.0;
   out_5816790834296144156[166] = 0.0;
   out_5816790834296144156[167] = 0.0;
   out_5816790834296144156[168] = 0.0;
   out_5816790834296144156[169] = 0.0;
   out_5816790834296144156[170] = 0.0;
   out_5816790834296144156[171] = 1.0;
   out_5816790834296144156[172] = 0.0;
   out_5816790834296144156[173] = 0.0;
   out_5816790834296144156[174] = 0.0;
   out_5816790834296144156[175] = 0.0;
   out_5816790834296144156[176] = 0.0;
   out_5816790834296144156[177] = 0.0;
   out_5816790834296144156[178] = 0.0;
   out_5816790834296144156[179] = 0.0;
   out_5816790834296144156[180] = 0.0;
   out_5816790834296144156[181] = 0.0;
   out_5816790834296144156[182] = 0.0;
   out_5816790834296144156[183] = 0.0;
   out_5816790834296144156[184] = 0.0;
   out_5816790834296144156[185] = 0.0;
   out_5816790834296144156[186] = 0.0;
   out_5816790834296144156[187] = 0.0;
   out_5816790834296144156[188] = 0.0;
   out_5816790834296144156[189] = 0.0;
   out_5816790834296144156[190] = 1.0;
   out_5816790834296144156[191] = 0.0;
   out_5816790834296144156[192] = 0.0;
   out_5816790834296144156[193] = 0.0;
   out_5816790834296144156[194] = 0.0;
   out_5816790834296144156[195] = 0.0;
   out_5816790834296144156[196] = 0.0;
   out_5816790834296144156[197] = 0.0;
   out_5816790834296144156[198] = 0.0;
   out_5816790834296144156[199] = 0.0;
   out_5816790834296144156[200] = 0.0;
   out_5816790834296144156[201] = 0.0;
   out_5816790834296144156[202] = 0.0;
   out_5816790834296144156[203] = 0.0;
   out_5816790834296144156[204] = 0.0;
   out_5816790834296144156[205] = 0.0;
   out_5816790834296144156[206] = 0.0;
   out_5816790834296144156[207] = 0.0;
   out_5816790834296144156[208] = 0.0;
   out_5816790834296144156[209] = 1.0;
   out_5816790834296144156[210] = 0.0;
   out_5816790834296144156[211] = 0.0;
   out_5816790834296144156[212] = 0.0;
   out_5816790834296144156[213] = 0.0;
   out_5816790834296144156[214] = 0.0;
   out_5816790834296144156[215] = 0.0;
   out_5816790834296144156[216] = 0.0;
   out_5816790834296144156[217] = 0.0;
   out_5816790834296144156[218] = 0.0;
   out_5816790834296144156[219] = 0.0;
   out_5816790834296144156[220] = 0.0;
   out_5816790834296144156[221] = 0.0;
   out_5816790834296144156[222] = 0.0;
   out_5816790834296144156[223] = 0.0;
   out_5816790834296144156[224] = 0.0;
   out_5816790834296144156[225] = 0.0;
   out_5816790834296144156[226] = 0.0;
   out_5816790834296144156[227] = 0.0;
   out_5816790834296144156[228] = 1.0;
   out_5816790834296144156[229] = 0.0;
   out_5816790834296144156[230] = 0.0;
   out_5816790834296144156[231] = 0.0;
   out_5816790834296144156[232] = 0.0;
   out_5816790834296144156[233] = 0.0;
   out_5816790834296144156[234] = 0.0;
   out_5816790834296144156[235] = 0.0;
   out_5816790834296144156[236] = 0.0;
   out_5816790834296144156[237] = 0.0;
   out_5816790834296144156[238] = 0.0;
   out_5816790834296144156[239] = 0.0;
   out_5816790834296144156[240] = 0.0;
   out_5816790834296144156[241] = 0.0;
   out_5816790834296144156[242] = 0.0;
   out_5816790834296144156[243] = 0.0;
   out_5816790834296144156[244] = 0.0;
   out_5816790834296144156[245] = 0.0;
   out_5816790834296144156[246] = 0.0;
   out_5816790834296144156[247] = 1.0;
   out_5816790834296144156[248] = 0.0;
   out_5816790834296144156[249] = 0.0;
   out_5816790834296144156[250] = 0.0;
   out_5816790834296144156[251] = 0.0;
   out_5816790834296144156[252] = 0.0;
   out_5816790834296144156[253] = 0.0;
   out_5816790834296144156[254] = 0.0;
   out_5816790834296144156[255] = 0.0;
   out_5816790834296144156[256] = 0.0;
   out_5816790834296144156[257] = 0.0;
   out_5816790834296144156[258] = 0.0;
   out_5816790834296144156[259] = 0.0;
   out_5816790834296144156[260] = 0.0;
   out_5816790834296144156[261] = 0.0;
   out_5816790834296144156[262] = 0.0;
   out_5816790834296144156[263] = 0.0;
   out_5816790834296144156[264] = 0.0;
   out_5816790834296144156[265] = 0.0;
   out_5816790834296144156[266] = 1.0;
   out_5816790834296144156[267] = 0.0;
   out_5816790834296144156[268] = 0.0;
   out_5816790834296144156[269] = 0.0;
   out_5816790834296144156[270] = 0.0;
   out_5816790834296144156[271] = 0.0;
   out_5816790834296144156[272] = 0.0;
   out_5816790834296144156[273] = 0.0;
   out_5816790834296144156[274] = 0.0;
   out_5816790834296144156[275] = 0.0;
   out_5816790834296144156[276] = 0.0;
   out_5816790834296144156[277] = 0.0;
   out_5816790834296144156[278] = 0.0;
   out_5816790834296144156[279] = 0.0;
   out_5816790834296144156[280] = 0.0;
   out_5816790834296144156[281] = 0.0;
   out_5816790834296144156[282] = 0.0;
   out_5816790834296144156[283] = 0.0;
   out_5816790834296144156[284] = 0.0;
   out_5816790834296144156[285] = 1.0;
   out_5816790834296144156[286] = 0.0;
   out_5816790834296144156[287] = 0.0;
   out_5816790834296144156[288] = 0.0;
   out_5816790834296144156[289] = 0.0;
   out_5816790834296144156[290] = 0.0;
   out_5816790834296144156[291] = 0.0;
   out_5816790834296144156[292] = 0.0;
   out_5816790834296144156[293] = 0.0;
   out_5816790834296144156[294] = 0.0;
   out_5816790834296144156[295] = 0.0;
   out_5816790834296144156[296] = 0.0;
   out_5816790834296144156[297] = 0.0;
   out_5816790834296144156[298] = 0.0;
   out_5816790834296144156[299] = 0.0;
   out_5816790834296144156[300] = 0.0;
   out_5816790834296144156[301] = 0.0;
   out_5816790834296144156[302] = 0.0;
   out_5816790834296144156[303] = 0.0;
   out_5816790834296144156[304] = 1.0;
   out_5816790834296144156[305] = 0.0;
   out_5816790834296144156[306] = 0.0;
   out_5816790834296144156[307] = 0.0;
   out_5816790834296144156[308] = 0.0;
   out_5816790834296144156[309] = 0.0;
   out_5816790834296144156[310] = 0.0;
   out_5816790834296144156[311] = 0.0;
   out_5816790834296144156[312] = 0.0;
   out_5816790834296144156[313] = 0.0;
   out_5816790834296144156[314] = 0.0;
   out_5816790834296144156[315] = 0.0;
   out_5816790834296144156[316] = 0.0;
   out_5816790834296144156[317] = 0.0;
   out_5816790834296144156[318] = 0.0;
   out_5816790834296144156[319] = 0.0;
   out_5816790834296144156[320] = 0.0;
   out_5816790834296144156[321] = 0.0;
   out_5816790834296144156[322] = 0.0;
   out_5816790834296144156[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1404631583654156431) {
   out_1404631583654156431[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1404631583654156431[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1404631583654156431[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1404631583654156431[3] = dt*state[12] + state[3];
   out_1404631583654156431[4] = dt*state[13] + state[4];
   out_1404631583654156431[5] = dt*state[14] + state[5];
   out_1404631583654156431[6] = state[6];
   out_1404631583654156431[7] = state[7];
   out_1404631583654156431[8] = state[8];
   out_1404631583654156431[9] = state[9];
   out_1404631583654156431[10] = state[10];
   out_1404631583654156431[11] = state[11];
   out_1404631583654156431[12] = state[12];
   out_1404631583654156431[13] = state[13];
   out_1404631583654156431[14] = state[14];
   out_1404631583654156431[15] = state[15];
   out_1404631583654156431[16] = state[16];
   out_1404631583654156431[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7841561922742823369) {
   out_7841561922742823369[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7841561922742823369[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7841561922742823369[2] = 0;
   out_7841561922742823369[3] = 0;
   out_7841561922742823369[4] = 0;
   out_7841561922742823369[5] = 0;
   out_7841561922742823369[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7841561922742823369[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7841561922742823369[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7841561922742823369[9] = 0;
   out_7841561922742823369[10] = 0;
   out_7841561922742823369[11] = 0;
   out_7841561922742823369[12] = 0;
   out_7841561922742823369[13] = 0;
   out_7841561922742823369[14] = 0;
   out_7841561922742823369[15] = 0;
   out_7841561922742823369[16] = 0;
   out_7841561922742823369[17] = 0;
   out_7841561922742823369[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7841561922742823369[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7841561922742823369[20] = 0;
   out_7841561922742823369[21] = 0;
   out_7841561922742823369[22] = 0;
   out_7841561922742823369[23] = 0;
   out_7841561922742823369[24] = 0;
   out_7841561922742823369[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7841561922742823369[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7841561922742823369[27] = 0;
   out_7841561922742823369[28] = 0;
   out_7841561922742823369[29] = 0;
   out_7841561922742823369[30] = 0;
   out_7841561922742823369[31] = 0;
   out_7841561922742823369[32] = 0;
   out_7841561922742823369[33] = 0;
   out_7841561922742823369[34] = 0;
   out_7841561922742823369[35] = 0;
   out_7841561922742823369[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7841561922742823369[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7841561922742823369[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7841561922742823369[39] = 0;
   out_7841561922742823369[40] = 0;
   out_7841561922742823369[41] = 0;
   out_7841561922742823369[42] = 0;
   out_7841561922742823369[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7841561922742823369[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7841561922742823369[45] = 0;
   out_7841561922742823369[46] = 0;
   out_7841561922742823369[47] = 0;
   out_7841561922742823369[48] = 0;
   out_7841561922742823369[49] = 0;
   out_7841561922742823369[50] = 0;
   out_7841561922742823369[51] = 0;
   out_7841561922742823369[52] = 0;
   out_7841561922742823369[53] = 0;
   out_7841561922742823369[54] = 0;
   out_7841561922742823369[55] = 0;
   out_7841561922742823369[56] = 0;
   out_7841561922742823369[57] = 1;
   out_7841561922742823369[58] = 0;
   out_7841561922742823369[59] = 0;
   out_7841561922742823369[60] = 0;
   out_7841561922742823369[61] = 0;
   out_7841561922742823369[62] = 0;
   out_7841561922742823369[63] = 0;
   out_7841561922742823369[64] = 0;
   out_7841561922742823369[65] = 0;
   out_7841561922742823369[66] = dt;
   out_7841561922742823369[67] = 0;
   out_7841561922742823369[68] = 0;
   out_7841561922742823369[69] = 0;
   out_7841561922742823369[70] = 0;
   out_7841561922742823369[71] = 0;
   out_7841561922742823369[72] = 0;
   out_7841561922742823369[73] = 0;
   out_7841561922742823369[74] = 0;
   out_7841561922742823369[75] = 0;
   out_7841561922742823369[76] = 1;
   out_7841561922742823369[77] = 0;
   out_7841561922742823369[78] = 0;
   out_7841561922742823369[79] = 0;
   out_7841561922742823369[80] = 0;
   out_7841561922742823369[81] = 0;
   out_7841561922742823369[82] = 0;
   out_7841561922742823369[83] = 0;
   out_7841561922742823369[84] = 0;
   out_7841561922742823369[85] = dt;
   out_7841561922742823369[86] = 0;
   out_7841561922742823369[87] = 0;
   out_7841561922742823369[88] = 0;
   out_7841561922742823369[89] = 0;
   out_7841561922742823369[90] = 0;
   out_7841561922742823369[91] = 0;
   out_7841561922742823369[92] = 0;
   out_7841561922742823369[93] = 0;
   out_7841561922742823369[94] = 0;
   out_7841561922742823369[95] = 1;
   out_7841561922742823369[96] = 0;
   out_7841561922742823369[97] = 0;
   out_7841561922742823369[98] = 0;
   out_7841561922742823369[99] = 0;
   out_7841561922742823369[100] = 0;
   out_7841561922742823369[101] = 0;
   out_7841561922742823369[102] = 0;
   out_7841561922742823369[103] = 0;
   out_7841561922742823369[104] = dt;
   out_7841561922742823369[105] = 0;
   out_7841561922742823369[106] = 0;
   out_7841561922742823369[107] = 0;
   out_7841561922742823369[108] = 0;
   out_7841561922742823369[109] = 0;
   out_7841561922742823369[110] = 0;
   out_7841561922742823369[111] = 0;
   out_7841561922742823369[112] = 0;
   out_7841561922742823369[113] = 0;
   out_7841561922742823369[114] = 1;
   out_7841561922742823369[115] = 0;
   out_7841561922742823369[116] = 0;
   out_7841561922742823369[117] = 0;
   out_7841561922742823369[118] = 0;
   out_7841561922742823369[119] = 0;
   out_7841561922742823369[120] = 0;
   out_7841561922742823369[121] = 0;
   out_7841561922742823369[122] = 0;
   out_7841561922742823369[123] = 0;
   out_7841561922742823369[124] = 0;
   out_7841561922742823369[125] = 0;
   out_7841561922742823369[126] = 0;
   out_7841561922742823369[127] = 0;
   out_7841561922742823369[128] = 0;
   out_7841561922742823369[129] = 0;
   out_7841561922742823369[130] = 0;
   out_7841561922742823369[131] = 0;
   out_7841561922742823369[132] = 0;
   out_7841561922742823369[133] = 1;
   out_7841561922742823369[134] = 0;
   out_7841561922742823369[135] = 0;
   out_7841561922742823369[136] = 0;
   out_7841561922742823369[137] = 0;
   out_7841561922742823369[138] = 0;
   out_7841561922742823369[139] = 0;
   out_7841561922742823369[140] = 0;
   out_7841561922742823369[141] = 0;
   out_7841561922742823369[142] = 0;
   out_7841561922742823369[143] = 0;
   out_7841561922742823369[144] = 0;
   out_7841561922742823369[145] = 0;
   out_7841561922742823369[146] = 0;
   out_7841561922742823369[147] = 0;
   out_7841561922742823369[148] = 0;
   out_7841561922742823369[149] = 0;
   out_7841561922742823369[150] = 0;
   out_7841561922742823369[151] = 0;
   out_7841561922742823369[152] = 1;
   out_7841561922742823369[153] = 0;
   out_7841561922742823369[154] = 0;
   out_7841561922742823369[155] = 0;
   out_7841561922742823369[156] = 0;
   out_7841561922742823369[157] = 0;
   out_7841561922742823369[158] = 0;
   out_7841561922742823369[159] = 0;
   out_7841561922742823369[160] = 0;
   out_7841561922742823369[161] = 0;
   out_7841561922742823369[162] = 0;
   out_7841561922742823369[163] = 0;
   out_7841561922742823369[164] = 0;
   out_7841561922742823369[165] = 0;
   out_7841561922742823369[166] = 0;
   out_7841561922742823369[167] = 0;
   out_7841561922742823369[168] = 0;
   out_7841561922742823369[169] = 0;
   out_7841561922742823369[170] = 0;
   out_7841561922742823369[171] = 1;
   out_7841561922742823369[172] = 0;
   out_7841561922742823369[173] = 0;
   out_7841561922742823369[174] = 0;
   out_7841561922742823369[175] = 0;
   out_7841561922742823369[176] = 0;
   out_7841561922742823369[177] = 0;
   out_7841561922742823369[178] = 0;
   out_7841561922742823369[179] = 0;
   out_7841561922742823369[180] = 0;
   out_7841561922742823369[181] = 0;
   out_7841561922742823369[182] = 0;
   out_7841561922742823369[183] = 0;
   out_7841561922742823369[184] = 0;
   out_7841561922742823369[185] = 0;
   out_7841561922742823369[186] = 0;
   out_7841561922742823369[187] = 0;
   out_7841561922742823369[188] = 0;
   out_7841561922742823369[189] = 0;
   out_7841561922742823369[190] = 1;
   out_7841561922742823369[191] = 0;
   out_7841561922742823369[192] = 0;
   out_7841561922742823369[193] = 0;
   out_7841561922742823369[194] = 0;
   out_7841561922742823369[195] = 0;
   out_7841561922742823369[196] = 0;
   out_7841561922742823369[197] = 0;
   out_7841561922742823369[198] = 0;
   out_7841561922742823369[199] = 0;
   out_7841561922742823369[200] = 0;
   out_7841561922742823369[201] = 0;
   out_7841561922742823369[202] = 0;
   out_7841561922742823369[203] = 0;
   out_7841561922742823369[204] = 0;
   out_7841561922742823369[205] = 0;
   out_7841561922742823369[206] = 0;
   out_7841561922742823369[207] = 0;
   out_7841561922742823369[208] = 0;
   out_7841561922742823369[209] = 1;
   out_7841561922742823369[210] = 0;
   out_7841561922742823369[211] = 0;
   out_7841561922742823369[212] = 0;
   out_7841561922742823369[213] = 0;
   out_7841561922742823369[214] = 0;
   out_7841561922742823369[215] = 0;
   out_7841561922742823369[216] = 0;
   out_7841561922742823369[217] = 0;
   out_7841561922742823369[218] = 0;
   out_7841561922742823369[219] = 0;
   out_7841561922742823369[220] = 0;
   out_7841561922742823369[221] = 0;
   out_7841561922742823369[222] = 0;
   out_7841561922742823369[223] = 0;
   out_7841561922742823369[224] = 0;
   out_7841561922742823369[225] = 0;
   out_7841561922742823369[226] = 0;
   out_7841561922742823369[227] = 0;
   out_7841561922742823369[228] = 1;
   out_7841561922742823369[229] = 0;
   out_7841561922742823369[230] = 0;
   out_7841561922742823369[231] = 0;
   out_7841561922742823369[232] = 0;
   out_7841561922742823369[233] = 0;
   out_7841561922742823369[234] = 0;
   out_7841561922742823369[235] = 0;
   out_7841561922742823369[236] = 0;
   out_7841561922742823369[237] = 0;
   out_7841561922742823369[238] = 0;
   out_7841561922742823369[239] = 0;
   out_7841561922742823369[240] = 0;
   out_7841561922742823369[241] = 0;
   out_7841561922742823369[242] = 0;
   out_7841561922742823369[243] = 0;
   out_7841561922742823369[244] = 0;
   out_7841561922742823369[245] = 0;
   out_7841561922742823369[246] = 0;
   out_7841561922742823369[247] = 1;
   out_7841561922742823369[248] = 0;
   out_7841561922742823369[249] = 0;
   out_7841561922742823369[250] = 0;
   out_7841561922742823369[251] = 0;
   out_7841561922742823369[252] = 0;
   out_7841561922742823369[253] = 0;
   out_7841561922742823369[254] = 0;
   out_7841561922742823369[255] = 0;
   out_7841561922742823369[256] = 0;
   out_7841561922742823369[257] = 0;
   out_7841561922742823369[258] = 0;
   out_7841561922742823369[259] = 0;
   out_7841561922742823369[260] = 0;
   out_7841561922742823369[261] = 0;
   out_7841561922742823369[262] = 0;
   out_7841561922742823369[263] = 0;
   out_7841561922742823369[264] = 0;
   out_7841561922742823369[265] = 0;
   out_7841561922742823369[266] = 1;
   out_7841561922742823369[267] = 0;
   out_7841561922742823369[268] = 0;
   out_7841561922742823369[269] = 0;
   out_7841561922742823369[270] = 0;
   out_7841561922742823369[271] = 0;
   out_7841561922742823369[272] = 0;
   out_7841561922742823369[273] = 0;
   out_7841561922742823369[274] = 0;
   out_7841561922742823369[275] = 0;
   out_7841561922742823369[276] = 0;
   out_7841561922742823369[277] = 0;
   out_7841561922742823369[278] = 0;
   out_7841561922742823369[279] = 0;
   out_7841561922742823369[280] = 0;
   out_7841561922742823369[281] = 0;
   out_7841561922742823369[282] = 0;
   out_7841561922742823369[283] = 0;
   out_7841561922742823369[284] = 0;
   out_7841561922742823369[285] = 1;
   out_7841561922742823369[286] = 0;
   out_7841561922742823369[287] = 0;
   out_7841561922742823369[288] = 0;
   out_7841561922742823369[289] = 0;
   out_7841561922742823369[290] = 0;
   out_7841561922742823369[291] = 0;
   out_7841561922742823369[292] = 0;
   out_7841561922742823369[293] = 0;
   out_7841561922742823369[294] = 0;
   out_7841561922742823369[295] = 0;
   out_7841561922742823369[296] = 0;
   out_7841561922742823369[297] = 0;
   out_7841561922742823369[298] = 0;
   out_7841561922742823369[299] = 0;
   out_7841561922742823369[300] = 0;
   out_7841561922742823369[301] = 0;
   out_7841561922742823369[302] = 0;
   out_7841561922742823369[303] = 0;
   out_7841561922742823369[304] = 1;
   out_7841561922742823369[305] = 0;
   out_7841561922742823369[306] = 0;
   out_7841561922742823369[307] = 0;
   out_7841561922742823369[308] = 0;
   out_7841561922742823369[309] = 0;
   out_7841561922742823369[310] = 0;
   out_7841561922742823369[311] = 0;
   out_7841561922742823369[312] = 0;
   out_7841561922742823369[313] = 0;
   out_7841561922742823369[314] = 0;
   out_7841561922742823369[315] = 0;
   out_7841561922742823369[316] = 0;
   out_7841561922742823369[317] = 0;
   out_7841561922742823369[318] = 0;
   out_7841561922742823369[319] = 0;
   out_7841561922742823369[320] = 0;
   out_7841561922742823369[321] = 0;
   out_7841561922742823369[322] = 0;
   out_7841561922742823369[323] = 1;
}
void h_4(double *state, double *unused, double *out_4629828863318983549) {
   out_4629828863318983549[0] = state[6] + state[9];
   out_4629828863318983549[1] = state[7] + state[10];
   out_4629828863318983549[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8858146029569499888) {
   out_8858146029569499888[0] = 0;
   out_8858146029569499888[1] = 0;
   out_8858146029569499888[2] = 0;
   out_8858146029569499888[3] = 0;
   out_8858146029569499888[4] = 0;
   out_8858146029569499888[5] = 0;
   out_8858146029569499888[6] = 1;
   out_8858146029569499888[7] = 0;
   out_8858146029569499888[8] = 0;
   out_8858146029569499888[9] = 1;
   out_8858146029569499888[10] = 0;
   out_8858146029569499888[11] = 0;
   out_8858146029569499888[12] = 0;
   out_8858146029569499888[13] = 0;
   out_8858146029569499888[14] = 0;
   out_8858146029569499888[15] = 0;
   out_8858146029569499888[16] = 0;
   out_8858146029569499888[17] = 0;
   out_8858146029569499888[18] = 0;
   out_8858146029569499888[19] = 0;
   out_8858146029569499888[20] = 0;
   out_8858146029569499888[21] = 0;
   out_8858146029569499888[22] = 0;
   out_8858146029569499888[23] = 0;
   out_8858146029569499888[24] = 0;
   out_8858146029569499888[25] = 1;
   out_8858146029569499888[26] = 0;
   out_8858146029569499888[27] = 0;
   out_8858146029569499888[28] = 1;
   out_8858146029569499888[29] = 0;
   out_8858146029569499888[30] = 0;
   out_8858146029569499888[31] = 0;
   out_8858146029569499888[32] = 0;
   out_8858146029569499888[33] = 0;
   out_8858146029569499888[34] = 0;
   out_8858146029569499888[35] = 0;
   out_8858146029569499888[36] = 0;
   out_8858146029569499888[37] = 0;
   out_8858146029569499888[38] = 0;
   out_8858146029569499888[39] = 0;
   out_8858146029569499888[40] = 0;
   out_8858146029569499888[41] = 0;
   out_8858146029569499888[42] = 0;
   out_8858146029569499888[43] = 0;
   out_8858146029569499888[44] = 1;
   out_8858146029569499888[45] = 0;
   out_8858146029569499888[46] = 0;
   out_8858146029569499888[47] = 1;
   out_8858146029569499888[48] = 0;
   out_8858146029569499888[49] = 0;
   out_8858146029569499888[50] = 0;
   out_8858146029569499888[51] = 0;
   out_8858146029569499888[52] = 0;
   out_8858146029569499888[53] = 0;
}
void h_10(double *state, double *unused, double *out_3524518888087717974) {
   out_3524518888087717974[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3524518888087717974[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3524518888087717974[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3782573641920213919) {
   out_3782573641920213919[0] = 0;
   out_3782573641920213919[1] = 9.8100000000000005*cos(state[1]);
   out_3782573641920213919[2] = 0;
   out_3782573641920213919[3] = 0;
   out_3782573641920213919[4] = -state[8];
   out_3782573641920213919[5] = state[7];
   out_3782573641920213919[6] = 0;
   out_3782573641920213919[7] = state[5];
   out_3782573641920213919[8] = -state[4];
   out_3782573641920213919[9] = 0;
   out_3782573641920213919[10] = 0;
   out_3782573641920213919[11] = 0;
   out_3782573641920213919[12] = 1;
   out_3782573641920213919[13] = 0;
   out_3782573641920213919[14] = 0;
   out_3782573641920213919[15] = 1;
   out_3782573641920213919[16] = 0;
   out_3782573641920213919[17] = 0;
   out_3782573641920213919[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3782573641920213919[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3782573641920213919[20] = 0;
   out_3782573641920213919[21] = state[8];
   out_3782573641920213919[22] = 0;
   out_3782573641920213919[23] = -state[6];
   out_3782573641920213919[24] = -state[5];
   out_3782573641920213919[25] = 0;
   out_3782573641920213919[26] = state[3];
   out_3782573641920213919[27] = 0;
   out_3782573641920213919[28] = 0;
   out_3782573641920213919[29] = 0;
   out_3782573641920213919[30] = 0;
   out_3782573641920213919[31] = 1;
   out_3782573641920213919[32] = 0;
   out_3782573641920213919[33] = 0;
   out_3782573641920213919[34] = 1;
   out_3782573641920213919[35] = 0;
   out_3782573641920213919[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3782573641920213919[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3782573641920213919[38] = 0;
   out_3782573641920213919[39] = -state[7];
   out_3782573641920213919[40] = state[6];
   out_3782573641920213919[41] = 0;
   out_3782573641920213919[42] = state[4];
   out_3782573641920213919[43] = -state[3];
   out_3782573641920213919[44] = 0;
   out_3782573641920213919[45] = 0;
   out_3782573641920213919[46] = 0;
   out_3782573641920213919[47] = 0;
   out_3782573641920213919[48] = 0;
   out_3782573641920213919[49] = 0;
   out_3782573641920213919[50] = 1;
   out_3782573641920213919[51] = 0;
   out_3782573641920213919[52] = 0;
   out_3782573641920213919[53] = 1;
}
void h_13(double *state, double *unused, double *out_8380018420821055655) {
   out_8380018420821055655[0] = state[3];
   out_8380018420821055655[1] = state[4];
   out_8380018420821055655[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5645872204237167087) {
   out_5645872204237167087[0] = 0;
   out_5645872204237167087[1] = 0;
   out_5645872204237167087[2] = 0;
   out_5645872204237167087[3] = 1;
   out_5645872204237167087[4] = 0;
   out_5645872204237167087[5] = 0;
   out_5645872204237167087[6] = 0;
   out_5645872204237167087[7] = 0;
   out_5645872204237167087[8] = 0;
   out_5645872204237167087[9] = 0;
   out_5645872204237167087[10] = 0;
   out_5645872204237167087[11] = 0;
   out_5645872204237167087[12] = 0;
   out_5645872204237167087[13] = 0;
   out_5645872204237167087[14] = 0;
   out_5645872204237167087[15] = 0;
   out_5645872204237167087[16] = 0;
   out_5645872204237167087[17] = 0;
   out_5645872204237167087[18] = 0;
   out_5645872204237167087[19] = 0;
   out_5645872204237167087[20] = 0;
   out_5645872204237167087[21] = 0;
   out_5645872204237167087[22] = 1;
   out_5645872204237167087[23] = 0;
   out_5645872204237167087[24] = 0;
   out_5645872204237167087[25] = 0;
   out_5645872204237167087[26] = 0;
   out_5645872204237167087[27] = 0;
   out_5645872204237167087[28] = 0;
   out_5645872204237167087[29] = 0;
   out_5645872204237167087[30] = 0;
   out_5645872204237167087[31] = 0;
   out_5645872204237167087[32] = 0;
   out_5645872204237167087[33] = 0;
   out_5645872204237167087[34] = 0;
   out_5645872204237167087[35] = 0;
   out_5645872204237167087[36] = 0;
   out_5645872204237167087[37] = 0;
   out_5645872204237167087[38] = 0;
   out_5645872204237167087[39] = 0;
   out_5645872204237167087[40] = 0;
   out_5645872204237167087[41] = 1;
   out_5645872204237167087[42] = 0;
   out_5645872204237167087[43] = 0;
   out_5645872204237167087[44] = 0;
   out_5645872204237167087[45] = 0;
   out_5645872204237167087[46] = 0;
   out_5645872204237167087[47] = 0;
   out_5645872204237167087[48] = 0;
   out_5645872204237167087[49] = 0;
   out_5645872204237167087[50] = 0;
   out_5645872204237167087[51] = 0;
   out_5645872204237167087[52] = 0;
   out_5645872204237167087[53] = 0;
}
void h_14(double *state, double *unused, double *out_1136984856184679620) {
   out_1136984856184679620[0] = state[6];
   out_1136984856184679620[1] = state[7];
   out_1136984856184679620[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4894905173230015359) {
   out_4894905173230015359[0] = 0;
   out_4894905173230015359[1] = 0;
   out_4894905173230015359[2] = 0;
   out_4894905173230015359[3] = 0;
   out_4894905173230015359[4] = 0;
   out_4894905173230015359[5] = 0;
   out_4894905173230015359[6] = 1;
   out_4894905173230015359[7] = 0;
   out_4894905173230015359[8] = 0;
   out_4894905173230015359[9] = 0;
   out_4894905173230015359[10] = 0;
   out_4894905173230015359[11] = 0;
   out_4894905173230015359[12] = 0;
   out_4894905173230015359[13] = 0;
   out_4894905173230015359[14] = 0;
   out_4894905173230015359[15] = 0;
   out_4894905173230015359[16] = 0;
   out_4894905173230015359[17] = 0;
   out_4894905173230015359[18] = 0;
   out_4894905173230015359[19] = 0;
   out_4894905173230015359[20] = 0;
   out_4894905173230015359[21] = 0;
   out_4894905173230015359[22] = 0;
   out_4894905173230015359[23] = 0;
   out_4894905173230015359[24] = 0;
   out_4894905173230015359[25] = 1;
   out_4894905173230015359[26] = 0;
   out_4894905173230015359[27] = 0;
   out_4894905173230015359[28] = 0;
   out_4894905173230015359[29] = 0;
   out_4894905173230015359[30] = 0;
   out_4894905173230015359[31] = 0;
   out_4894905173230015359[32] = 0;
   out_4894905173230015359[33] = 0;
   out_4894905173230015359[34] = 0;
   out_4894905173230015359[35] = 0;
   out_4894905173230015359[36] = 0;
   out_4894905173230015359[37] = 0;
   out_4894905173230015359[38] = 0;
   out_4894905173230015359[39] = 0;
   out_4894905173230015359[40] = 0;
   out_4894905173230015359[41] = 0;
   out_4894905173230015359[42] = 0;
   out_4894905173230015359[43] = 0;
   out_4894905173230015359[44] = 1;
   out_4894905173230015359[45] = 0;
   out_4894905173230015359[46] = 0;
   out_4894905173230015359[47] = 0;
   out_4894905173230015359[48] = 0;
   out_4894905173230015359[49] = 0;
   out_4894905173230015359[50] = 0;
   out_4894905173230015359[51] = 0;
   out_4894905173230015359[52] = 0;
   out_4894905173230015359[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2872776147683781927) {
  err_fun(nom_x, delta_x, out_2872776147683781927);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6701077628825914302) {
  inv_err_fun(nom_x, true_x, out_6701077628825914302);
}
void pose_H_mod_fun(double *state, double *out_5816790834296144156) {
  H_mod_fun(state, out_5816790834296144156);
}
void pose_f_fun(double *state, double dt, double *out_1404631583654156431) {
  f_fun(state,  dt, out_1404631583654156431);
}
void pose_F_fun(double *state, double dt, double *out_7841561922742823369) {
  F_fun(state,  dt, out_7841561922742823369);
}
void pose_h_4(double *state, double *unused, double *out_4629828863318983549) {
  h_4(state, unused, out_4629828863318983549);
}
void pose_H_4(double *state, double *unused, double *out_8858146029569499888) {
  H_4(state, unused, out_8858146029569499888);
}
void pose_h_10(double *state, double *unused, double *out_3524518888087717974) {
  h_10(state, unused, out_3524518888087717974);
}
void pose_H_10(double *state, double *unused, double *out_3782573641920213919) {
  H_10(state, unused, out_3782573641920213919);
}
void pose_h_13(double *state, double *unused, double *out_8380018420821055655) {
  h_13(state, unused, out_8380018420821055655);
}
void pose_H_13(double *state, double *unused, double *out_5645872204237167087) {
  H_13(state, unused, out_5645872204237167087);
}
void pose_h_14(double *state, double *unused, double *out_1136984856184679620) {
  h_14(state, unused, out_1136984856184679620);
}
void pose_H_14(double *state, double *unused, double *out_4894905173230015359) {
  H_14(state, unused, out_4894905173230015359);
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
