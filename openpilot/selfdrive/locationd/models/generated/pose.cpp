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
void err_fun(double *nom_x, double *delta_x, double *out_6708435745462895230) {
   out_6708435745462895230[0] = delta_x[0] + nom_x[0];
   out_6708435745462895230[1] = delta_x[1] + nom_x[1];
   out_6708435745462895230[2] = delta_x[2] + nom_x[2];
   out_6708435745462895230[3] = delta_x[3] + nom_x[3];
   out_6708435745462895230[4] = delta_x[4] + nom_x[4];
   out_6708435745462895230[5] = delta_x[5] + nom_x[5];
   out_6708435745462895230[6] = delta_x[6] + nom_x[6];
   out_6708435745462895230[7] = delta_x[7] + nom_x[7];
   out_6708435745462895230[8] = delta_x[8] + nom_x[8];
   out_6708435745462895230[9] = delta_x[9] + nom_x[9];
   out_6708435745462895230[10] = delta_x[10] + nom_x[10];
   out_6708435745462895230[11] = delta_x[11] + nom_x[11];
   out_6708435745462895230[12] = delta_x[12] + nom_x[12];
   out_6708435745462895230[13] = delta_x[13] + nom_x[13];
   out_6708435745462895230[14] = delta_x[14] + nom_x[14];
   out_6708435745462895230[15] = delta_x[15] + nom_x[15];
   out_6708435745462895230[16] = delta_x[16] + nom_x[16];
   out_6708435745462895230[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4569324945597319800) {
   out_4569324945597319800[0] = -nom_x[0] + true_x[0];
   out_4569324945597319800[1] = -nom_x[1] + true_x[1];
   out_4569324945597319800[2] = -nom_x[2] + true_x[2];
   out_4569324945597319800[3] = -nom_x[3] + true_x[3];
   out_4569324945597319800[4] = -nom_x[4] + true_x[4];
   out_4569324945597319800[5] = -nom_x[5] + true_x[5];
   out_4569324945597319800[6] = -nom_x[6] + true_x[6];
   out_4569324945597319800[7] = -nom_x[7] + true_x[7];
   out_4569324945597319800[8] = -nom_x[8] + true_x[8];
   out_4569324945597319800[9] = -nom_x[9] + true_x[9];
   out_4569324945597319800[10] = -nom_x[10] + true_x[10];
   out_4569324945597319800[11] = -nom_x[11] + true_x[11];
   out_4569324945597319800[12] = -nom_x[12] + true_x[12];
   out_4569324945597319800[13] = -nom_x[13] + true_x[13];
   out_4569324945597319800[14] = -nom_x[14] + true_x[14];
   out_4569324945597319800[15] = -nom_x[15] + true_x[15];
   out_4569324945597319800[16] = -nom_x[16] + true_x[16];
   out_4569324945597319800[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4477476962061409293) {
   out_4477476962061409293[0] = 1.0;
   out_4477476962061409293[1] = 0.0;
   out_4477476962061409293[2] = 0.0;
   out_4477476962061409293[3] = 0.0;
   out_4477476962061409293[4] = 0.0;
   out_4477476962061409293[5] = 0.0;
   out_4477476962061409293[6] = 0.0;
   out_4477476962061409293[7] = 0.0;
   out_4477476962061409293[8] = 0.0;
   out_4477476962061409293[9] = 0.0;
   out_4477476962061409293[10] = 0.0;
   out_4477476962061409293[11] = 0.0;
   out_4477476962061409293[12] = 0.0;
   out_4477476962061409293[13] = 0.0;
   out_4477476962061409293[14] = 0.0;
   out_4477476962061409293[15] = 0.0;
   out_4477476962061409293[16] = 0.0;
   out_4477476962061409293[17] = 0.0;
   out_4477476962061409293[18] = 0.0;
   out_4477476962061409293[19] = 1.0;
   out_4477476962061409293[20] = 0.0;
   out_4477476962061409293[21] = 0.0;
   out_4477476962061409293[22] = 0.0;
   out_4477476962061409293[23] = 0.0;
   out_4477476962061409293[24] = 0.0;
   out_4477476962061409293[25] = 0.0;
   out_4477476962061409293[26] = 0.0;
   out_4477476962061409293[27] = 0.0;
   out_4477476962061409293[28] = 0.0;
   out_4477476962061409293[29] = 0.0;
   out_4477476962061409293[30] = 0.0;
   out_4477476962061409293[31] = 0.0;
   out_4477476962061409293[32] = 0.0;
   out_4477476962061409293[33] = 0.0;
   out_4477476962061409293[34] = 0.0;
   out_4477476962061409293[35] = 0.0;
   out_4477476962061409293[36] = 0.0;
   out_4477476962061409293[37] = 0.0;
   out_4477476962061409293[38] = 1.0;
   out_4477476962061409293[39] = 0.0;
   out_4477476962061409293[40] = 0.0;
   out_4477476962061409293[41] = 0.0;
   out_4477476962061409293[42] = 0.0;
   out_4477476962061409293[43] = 0.0;
   out_4477476962061409293[44] = 0.0;
   out_4477476962061409293[45] = 0.0;
   out_4477476962061409293[46] = 0.0;
   out_4477476962061409293[47] = 0.0;
   out_4477476962061409293[48] = 0.0;
   out_4477476962061409293[49] = 0.0;
   out_4477476962061409293[50] = 0.0;
   out_4477476962061409293[51] = 0.0;
   out_4477476962061409293[52] = 0.0;
   out_4477476962061409293[53] = 0.0;
   out_4477476962061409293[54] = 0.0;
   out_4477476962061409293[55] = 0.0;
   out_4477476962061409293[56] = 0.0;
   out_4477476962061409293[57] = 1.0;
   out_4477476962061409293[58] = 0.0;
   out_4477476962061409293[59] = 0.0;
   out_4477476962061409293[60] = 0.0;
   out_4477476962061409293[61] = 0.0;
   out_4477476962061409293[62] = 0.0;
   out_4477476962061409293[63] = 0.0;
   out_4477476962061409293[64] = 0.0;
   out_4477476962061409293[65] = 0.0;
   out_4477476962061409293[66] = 0.0;
   out_4477476962061409293[67] = 0.0;
   out_4477476962061409293[68] = 0.0;
   out_4477476962061409293[69] = 0.0;
   out_4477476962061409293[70] = 0.0;
   out_4477476962061409293[71] = 0.0;
   out_4477476962061409293[72] = 0.0;
   out_4477476962061409293[73] = 0.0;
   out_4477476962061409293[74] = 0.0;
   out_4477476962061409293[75] = 0.0;
   out_4477476962061409293[76] = 1.0;
   out_4477476962061409293[77] = 0.0;
   out_4477476962061409293[78] = 0.0;
   out_4477476962061409293[79] = 0.0;
   out_4477476962061409293[80] = 0.0;
   out_4477476962061409293[81] = 0.0;
   out_4477476962061409293[82] = 0.0;
   out_4477476962061409293[83] = 0.0;
   out_4477476962061409293[84] = 0.0;
   out_4477476962061409293[85] = 0.0;
   out_4477476962061409293[86] = 0.0;
   out_4477476962061409293[87] = 0.0;
   out_4477476962061409293[88] = 0.0;
   out_4477476962061409293[89] = 0.0;
   out_4477476962061409293[90] = 0.0;
   out_4477476962061409293[91] = 0.0;
   out_4477476962061409293[92] = 0.0;
   out_4477476962061409293[93] = 0.0;
   out_4477476962061409293[94] = 0.0;
   out_4477476962061409293[95] = 1.0;
   out_4477476962061409293[96] = 0.0;
   out_4477476962061409293[97] = 0.0;
   out_4477476962061409293[98] = 0.0;
   out_4477476962061409293[99] = 0.0;
   out_4477476962061409293[100] = 0.0;
   out_4477476962061409293[101] = 0.0;
   out_4477476962061409293[102] = 0.0;
   out_4477476962061409293[103] = 0.0;
   out_4477476962061409293[104] = 0.0;
   out_4477476962061409293[105] = 0.0;
   out_4477476962061409293[106] = 0.0;
   out_4477476962061409293[107] = 0.0;
   out_4477476962061409293[108] = 0.0;
   out_4477476962061409293[109] = 0.0;
   out_4477476962061409293[110] = 0.0;
   out_4477476962061409293[111] = 0.0;
   out_4477476962061409293[112] = 0.0;
   out_4477476962061409293[113] = 0.0;
   out_4477476962061409293[114] = 1.0;
   out_4477476962061409293[115] = 0.0;
   out_4477476962061409293[116] = 0.0;
   out_4477476962061409293[117] = 0.0;
   out_4477476962061409293[118] = 0.0;
   out_4477476962061409293[119] = 0.0;
   out_4477476962061409293[120] = 0.0;
   out_4477476962061409293[121] = 0.0;
   out_4477476962061409293[122] = 0.0;
   out_4477476962061409293[123] = 0.0;
   out_4477476962061409293[124] = 0.0;
   out_4477476962061409293[125] = 0.0;
   out_4477476962061409293[126] = 0.0;
   out_4477476962061409293[127] = 0.0;
   out_4477476962061409293[128] = 0.0;
   out_4477476962061409293[129] = 0.0;
   out_4477476962061409293[130] = 0.0;
   out_4477476962061409293[131] = 0.0;
   out_4477476962061409293[132] = 0.0;
   out_4477476962061409293[133] = 1.0;
   out_4477476962061409293[134] = 0.0;
   out_4477476962061409293[135] = 0.0;
   out_4477476962061409293[136] = 0.0;
   out_4477476962061409293[137] = 0.0;
   out_4477476962061409293[138] = 0.0;
   out_4477476962061409293[139] = 0.0;
   out_4477476962061409293[140] = 0.0;
   out_4477476962061409293[141] = 0.0;
   out_4477476962061409293[142] = 0.0;
   out_4477476962061409293[143] = 0.0;
   out_4477476962061409293[144] = 0.0;
   out_4477476962061409293[145] = 0.0;
   out_4477476962061409293[146] = 0.0;
   out_4477476962061409293[147] = 0.0;
   out_4477476962061409293[148] = 0.0;
   out_4477476962061409293[149] = 0.0;
   out_4477476962061409293[150] = 0.0;
   out_4477476962061409293[151] = 0.0;
   out_4477476962061409293[152] = 1.0;
   out_4477476962061409293[153] = 0.0;
   out_4477476962061409293[154] = 0.0;
   out_4477476962061409293[155] = 0.0;
   out_4477476962061409293[156] = 0.0;
   out_4477476962061409293[157] = 0.0;
   out_4477476962061409293[158] = 0.0;
   out_4477476962061409293[159] = 0.0;
   out_4477476962061409293[160] = 0.0;
   out_4477476962061409293[161] = 0.0;
   out_4477476962061409293[162] = 0.0;
   out_4477476962061409293[163] = 0.0;
   out_4477476962061409293[164] = 0.0;
   out_4477476962061409293[165] = 0.0;
   out_4477476962061409293[166] = 0.0;
   out_4477476962061409293[167] = 0.0;
   out_4477476962061409293[168] = 0.0;
   out_4477476962061409293[169] = 0.0;
   out_4477476962061409293[170] = 0.0;
   out_4477476962061409293[171] = 1.0;
   out_4477476962061409293[172] = 0.0;
   out_4477476962061409293[173] = 0.0;
   out_4477476962061409293[174] = 0.0;
   out_4477476962061409293[175] = 0.0;
   out_4477476962061409293[176] = 0.0;
   out_4477476962061409293[177] = 0.0;
   out_4477476962061409293[178] = 0.0;
   out_4477476962061409293[179] = 0.0;
   out_4477476962061409293[180] = 0.0;
   out_4477476962061409293[181] = 0.0;
   out_4477476962061409293[182] = 0.0;
   out_4477476962061409293[183] = 0.0;
   out_4477476962061409293[184] = 0.0;
   out_4477476962061409293[185] = 0.0;
   out_4477476962061409293[186] = 0.0;
   out_4477476962061409293[187] = 0.0;
   out_4477476962061409293[188] = 0.0;
   out_4477476962061409293[189] = 0.0;
   out_4477476962061409293[190] = 1.0;
   out_4477476962061409293[191] = 0.0;
   out_4477476962061409293[192] = 0.0;
   out_4477476962061409293[193] = 0.0;
   out_4477476962061409293[194] = 0.0;
   out_4477476962061409293[195] = 0.0;
   out_4477476962061409293[196] = 0.0;
   out_4477476962061409293[197] = 0.0;
   out_4477476962061409293[198] = 0.0;
   out_4477476962061409293[199] = 0.0;
   out_4477476962061409293[200] = 0.0;
   out_4477476962061409293[201] = 0.0;
   out_4477476962061409293[202] = 0.0;
   out_4477476962061409293[203] = 0.0;
   out_4477476962061409293[204] = 0.0;
   out_4477476962061409293[205] = 0.0;
   out_4477476962061409293[206] = 0.0;
   out_4477476962061409293[207] = 0.0;
   out_4477476962061409293[208] = 0.0;
   out_4477476962061409293[209] = 1.0;
   out_4477476962061409293[210] = 0.0;
   out_4477476962061409293[211] = 0.0;
   out_4477476962061409293[212] = 0.0;
   out_4477476962061409293[213] = 0.0;
   out_4477476962061409293[214] = 0.0;
   out_4477476962061409293[215] = 0.0;
   out_4477476962061409293[216] = 0.0;
   out_4477476962061409293[217] = 0.0;
   out_4477476962061409293[218] = 0.0;
   out_4477476962061409293[219] = 0.0;
   out_4477476962061409293[220] = 0.0;
   out_4477476962061409293[221] = 0.0;
   out_4477476962061409293[222] = 0.0;
   out_4477476962061409293[223] = 0.0;
   out_4477476962061409293[224] = 0.0;
   out_4477476962061409293[225] = 0.0;
   out_4477476962061409293[226] = 0.0;
   out_4477476962061409293[227] = 0.0;
   out_4477476962061409293[228] = 1.0;
   out_4477476962061409293[229] = 0.0;
   out_4477476962061409293[230] = 0.0;
   out_4477476962061409293[231] = 0.0;
   out_4477476962061409293[232] = 0.0;
   out_4477476962061409293[233] = 0.0;
   out_4477476962061409293[234] = 0.0;
   out_4477476962061409293[235] = 0.0;
   out_4477476962061409293[236] = 0.0;
   out_4477476962061409293[237] = 0.0;
   out_4477476962061409293[238] = 0.0;
   out_4477476962061409293[239] = 0.0;
   out_4477476962061409293[240] = 0.0;
   out_4477476962061409293[241] = 0.0;
   out_4477476962061409293[242] = 0.0;
   out_4477476962061409293[243] = 0.0;
   out_4477476962061409293[244] = 0.0;
   out_4477476962061409293[245] = 0.0;
   out_4477476962061409293[246] = 0.0;
   out_4477476962061409293[247] = 1.0;
   out_4477476962061409293[248] = 0.0;
   out_4477476962061409293[249] = 0.0;
   out_4477476962061409293[250] = 0.0;
   out_4477476962061409293[251] = 0.0;
   out_4477476962061409293[252] = 0.0;
   out_4477476962061409293[253] = 0.0;
   out_4477476962061409293[254] = 0.0;
   out_4477476962061409293[255] = 0.0;
   out_4477476962061409293[256] = 0.0;
   out_4477476962061409293[257] = 0.0;
   out_4477476962061409293[258] = 0.0;
   out_4477476962061409293[259] = 0.0;
   out_4477476962061409293[260] = 0.0;
   out_4477476962061409293[261] = 0.0;
   out_4477476962061409293[262] = 0.0;
   out_4477476962061409293[263] = 0.0;
   out_4477476962061409293[264] = 0.0;
   out_4477476962061409293[265] = 0.0;
   out_4477476962061409293[266] = 1.0;
   out_4477476962061409293[267] = 0.0;
   out_4477476962061409293[268] = 0.0;
   out_4477476962061409293[269] = 0.0;
   out_4477476962061409293[270] = 0.0;
   out_4477476962061409293[271] = 0.0;
   out_4477476962061409293[272] = 0.0;
   out_4477476962061409293[273] = 0.0;
   out_4477476962061409293[274] = 0.0;
   out_4477476962061409293[275] = 0.0;
   out_4477476962061409293[276] = 0.0;
   out_4477476962061409293[277] = 0.0;
   out_4477476962061409293[278] = 0.0;
   out_4477476962061409293[279] = 0.0;
   out_4477476962061409293[280] = 0.0;
   out_4477476962061409293[281] = 0.0;
   out_4477476962061409293[282] = 0.0;
   out_4477476962061409293[283] = 0.0;
   out_4477476962061409293[284] = 0.0;
   out_4477476962061409293[285] = 1.0;
   out_4477476962061409293[286] = 0.0;
   out_4477476962061409293[287] = 0.0;
   out_4477476962061409293[288] = 0.0;
   out_4477476962061409293[289] = 0.0;
   out_4477476962061409293[290] = 0.0;
   out_4477476962061409293[291] = 0.0;
   out_4477476962061409293[292] = 0.0;
   out_4477476962061409293[293] = 0.0;
   out_4477476962061409293[294] = 0.0;
   out_4477476962061409293[295] = 0.0;
   out_4477476962061409293[296] = 0.0;
   out_4477476962061409293[297] = 0.0;
   out_4477476962061409293[298] = 0.0;
   out_4477476962061409293[299] = 0.0;
   out_4477476962061409293[300] = 0.0;
   out_4477476962061409293[301] = 0.0;
   out_4477476962061409293[302] = 0.0;
   out_4477476962061409293[303] = 0.0;
   out_4477476962061409293[304] = 1.0;
   out_4477476962061409293[305] = 0.0;
   out_4477476962061409293[306] = 0.0;
   out_4477476962061409293[307] = 0.0;
   out_4477476962061409293[308] = 0.0;
   out_4477476962061409293[309] = 0.0;
   out_4477476962061409293[310] = 0.0;
   out_4477476962061409293[311] = 0.0;
   out_4477476962061409293[312] = 0.0;
   out_4477476962061409293[313] = 0.0;
   out_4477476962061409293[314] = 0.0;
   out_4477476962061409293[315] = 0.0;
   out_4477476962061409293[316] = 0.0;
   out_4477476962061409293[317] = 0.0;
   out_4477476962061409293[318] = 0.0;
   out_4477476962061409293[319] = 0.0;
   out_4477476962061409293[320] = 0.0;
   out_4477476962061409293[321] = 0.0;
   out_4477476962061409293[322] = 0.0;
   out_4477476962061409293[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3562404136152421253) {
   out_3562404136152421253[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3562404136152421253[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3562404136152421253[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3562404136152421253[3] = dt*state[12] + state[3];
   out_3562404136152421253[4] = dt*state[13] + state[4];
   out_3562404136152421253[5] = dt*state[14] + state[5];
   out_3562404136152421253[6] = state[6];
   out_3562404136152421253[7] = state[7];
   out_3562404136152421253[8] = state[8];
   out_3562404136152421253[9] = state[9];
   out_3562404136152421253[10] = state[10];
   out_3562404136152421253[11] = state[11];
   out_3562404136152421253[12] = state[12];
   out_3562404136152421253[13] = state[13];
   out_3562404136152421253[14] = state[14];
   out_3562404136152421253[15] = state[15];
   out_3562404136152421253[16] = state[16];
   out_3562404136152421253[17] = state[17];
}
void F_fun(double *state, double dt, double *out_943040782349454985) {
   out_943040782349454985[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_943040782349454985[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_943040782349454985[2] = 0;
   out_943040782349454985[3] = 0;
   out_943040782349454985[4] = 0;
   out_943040782349454985[5] = 0;
   out_943040782349454985[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_943040782349454985[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_943040782349454985[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_943040782349454985[9] = 0;
   out_943040782349454985[10] = 0;
   out_943040782349454985[11] = 0;
   out_943040782349454985[12] = 0;
   out_943040782349454985[13] = 0;
   out_943040782349454985[14] = 0;
   out_943040782349454985[15] = 0;
   out_943040782349454985[16] = 0;
   out_943040782349454985[17] = 0;
   out_943040782349454985[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_943040782349454985[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_943040782349454985[20] = 0;
   out_943040782349454985[21] = 0;
   out_943040782349454985[22] = 0;
   out_943040782349454985[23] = 0;
   out_943040782349454985[24] = 0;
   out_943040782349454985[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_943040782349454985[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_943040782349454985[27] = 0;
   out_943040782349454985[28] = 0;
   out_943040782349454985[29] = 0;
   out_943040782349454985[30] = 0;
   out_943040782349454985[31] = 0;
   out_943040782349454985[32] = 0;
   out_943040782349454985[33] = 0;
   out_943040782349454985[34] = 0;
   out_943040782349454985[35] = 0;
   out_943040782349454985[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_943040782349454985[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_943040782349454985[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_943040782349454985[39] = 0;
   out_943040782349454985[40] = 0;
   out_943040782349454985[41] = 0;
   out_943040782349454985[42] = 0;
   out_943040782349454985[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_943040782349454985[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_943040782349454985[45] = 0;
   out_943040782349454985[46] = 0;
   out_943040782349454985[47] = 0;
   out_943040782349454985[48] = 0;
   out_943040782349454985[49] = 0;
   out_943040782349454985[50] = 0;
   out_943040782349454985[51] = 0;
   out_943040782349454985[52] = 0;
   out_943040782349454985[53] = 0;
   out_943040782349454985[54] = 0;
   out_943040782349454985[55] = 0;
   out_943040782349454985[56] = 0;
   out_943040782349454985[57] = 1;
   out_943040782349454985[58] = 0;
   out_943040782349454985[59] = 0;
   out_943040782349454985[60] = 0;
   out_943040782349454985[61] = 0;
   out_943040782349454985[62] = 0;
   out_943040782349454985[63] = 0;
   out_943040782349454985[64] = 0;
   out_943040782349454985[65] = 0;
   out_943040782349454985[66] = dt;
   out_943040782349454985[67] = 0;
   out_943040782349454985[68] = 0;
   out_943040782349454985[69] = 0;
   out_943040782349454985[70] = 0;
   out_943040782349454985[71] = 0;
   out_943040782349454985[72] = 0;
   out_943040782349454985[73] = 0;
   out_943040782349454985[74] = 0;
   out_943040782349454985[75] = 0;
   out_943040782349454985[76] = 1;
   out_943040782349454985[77] = 0;
   out_943040782349454985[78] = 0;
   out_943040782349454985[79] = 0;
   out_943040782349454985[80] = 0;
   out_943040782349454985[81] = 0;
   out_943040782349454985[82] = 0;
   out_943040782349454985[83] = 0;
   out_943040782349454985[84] = 0;
   out_943040782349454985[85] = dt;
   out_943040782349454985[86] = 0;
   out_943040782349454985[87] = 0;
   out_943040782349454985[88] = 0;
   out_943040782349454985[89] = 0;
   out_943040782349454985[90] = 0;
   out_943040782349454985[91] = 0;
   out_943040782349454985[92] = 0;
   out_943040782349454985[93] = 0;
   out_943040782349454985[94] = 0;
   out_943040782349454985[95] = 1;
   out_943040782349454985[96] = 0;
   out_943040782349454985[97] = 0;
   out_943040782349454985[98] = 0;
   out_943040782349454985[99] = 0;
   out_943040782349454985[100] = 0;
   out_943040782349454985[101] = 0;
   out_943040782349454985[102] = 0;
   out_943040782349454985[103] = 0;
   out_943040782349454985[104] = dt;
   out_943040782349454985[105] = 0;
   out_943040782349454985[106] = 0;
   out_943040782349454985[107] = 0;
   out_943040782349454985[108] = 0;
   out_943040782349454985[109] = 0;
   out_943040782349454985[110] = 0;
   out_943040782349454985[111] = 0;
   out_943040782349454985[112] = 0;
   out_943040782349454985[113] = 0;
   out_943040782349454985[114] = 1;
   out_943040782349454985[115] = 0;
   out_943040782349454985[116] = 0;
   out_943040782349454985[117] = 0;
   out_943040782349454985[118] = 0;
   out_943040782349454985[119] = 0;
   out_943040782349454985[120] = 0;
   out_943040782349454985[121] = 0;
   out_943040782349454985[122] = 0;
   out_943040782349454985[123] = 0;
   out_943040782349454985[124] = 0;
   out_943040782349454985[125] = 0;
   out_943040782349454985[126] = 0;
   out_943040782349454985[127] = 0;
   out_943040782349454985[128] = 0;
   out_943040782349454985[129] = 0;
   out_943040782349454985[130] = 0;
   out_943040782349454985[131] = 0;
   out_943040782349454985[132] = 0;
   out_943040782349454985[133] = 1;
   out_943040782349454985[134] = 0;
   out_943040782349454985[135] = 0;
   out_943040782349454985[136] = 0;
   out_943040782349454985[137] = 0;
   out_943040782349454985[138] = 0;
   out_943040782349454985[139] = 0;
   out_943040782349454985[140] = 0;
   out_943040782349454985[141] = 0;
   out_943040782349454985[142] = 0;
   out_943040782349454985[143] = 0;
   out_943040782349454985[144] = 0;
   out_943040782349454985[145] = 0;
   out_943040782349454985[146] = 0;
   out_943040782349454985[147] = 0;
   out_943040782349454985[148] = 0;
   out_943040782349454985[149] = 0;
   out_943040782349454985[150] = 0;
   out_943040782349454985[151] = 0;
   out_943040782349454985[152] = 1;
   out_943040782349454985[153] = 0;
   out_943040782349454985[154] = 0;
   out_943040782349454985[155] = 0;
   out_943040782349454985[156] = 0;
   out_943040782349454985[157] = 0;
   out_943040782349454985[158] = 0;
   out_943040782349454985[159] = 0;
   out_943040782349454985[160] = 0;
   out_943040782349454985[161] = 0;
   out_943040782349454985[162] = 0;
   out_943040782349454985[163] = 0;
   out_943040782349454985[164] = 0;
   out_943040782349454985[165] = 0;
   out_943040782349454985[166] = 0;
   out_943040782349454985[167] = 0;
   out_943040782349454985[168] = 0;
   out_943040782349454985[169] = 0;
   out_943040782349454985[170] = 0;
   out_943040782349454985[171] = 1;
   out_943040782349454985[172] = 0;
   out_943040782349454985[173] = 0;
   out_943040782349454985[174] = 0;
   out_943040782349454985[175] = 0;
   out_943040782349454985[176] = 0;
   out_943040782349454985[177] = 0;
   out_943040782349454985[178] = 0;
   out_943040782349454985[179] = 0;
   out_943040782349454985[180] = 0;
   out_943040782349454985[181] = 0;
   out_943040782349454985[182] = 0;
   out_943040782349454985[183] = 0;
   out_943040782349454985[184] = 0;
   out_943040782349454985[185] = 0;
   out_943040782349454985[186] = 0;
   out_943040782349454985[187] = 0;
   out_943040782349454985[188] = 0;
   out_943040782349454985[189] = 0;
   out_943040782349454985[190] = 1;
   out_943040782349454985[191] = 0;
   out_943040782349454985[192] = 0;
   out_943040782349454985[193] = 0;
   out_943040782349454985[194] = 0;
   out_943040782349454985[195] = 0;
   out_943040782349454985[196] = 0;
   out_943040782349454985[197] = 0;
   out_943040782349454985[198] = 0;
   out_943040782349454985[199] = 0;
   out_943040782349454985[200] = 0;
   out_943040782349454985[201] = 0;
   out_943040782349454985[202] = 0;
   out_943040782349454985[203] = 0;
   out_943040782349454985[204] = 0;
   out_943040782349454985[205] = 0;
   out_943040782349454985[206] = 0;
   out_943040782349454985[207] = 0;
   out_943040782349454985[208] = 0;
   out_943040782349454985[209] = 1;
   out_943040782349454985[210] = 0;
   out_943040782349454985[211] = 0;
   out_943040782349454985[212] = 0;
   out_943040782349454985[213] = 0;
   out_943040782349454985[214] = 0;
   out_943040782349454985[215] = 0;
   out_943040782349454985[216] = 0;
   out_943040782349454985[217] = 0;
   out_943040782349454985[218] = 0;
   out_943040782349454985[219] = 0;
   out_943040782349454985[220] = 0;
   out_943040782349454985[221] = 0;
   out_943040782349454985[222] = 0;
   out_943040782349454985[223] = 0;
   out_943040782349454985[224] = 0;
   out_943040782349454985[225] = 0;
   out_943040782349454985[226] = 0;
   out_943040782349454985[227] = 0;
   out_943040782349454985[228] = 1;
   out_943040782349454985[229] = 0;
   out_943040782349454985[230] = 0;
   out_943040782349454985[231] = 0;
   out_943040782349454985[232] = 0;
   out_943040782349454985[233] = 0;
   out_943040782349454985[234] = 0;
   out_943040782349454985[235] = 0;
   out_943040782349454985[236] = 0;
   out_943040782349454985[237] = 0;
   out_943040782349454985[238] = 0;
   out_943040782349454985[239] = 0;
   out_943040782349454985[240] = 0;
   out_943040782349454985[241] = 0;
   out_943040782349454985[242] = 0;
   out_943040782349454985[243] = 0;
   out_943040782349454985[244] = 0;
   out_943040782349454985[245] = 0;
   out_943040782349454985[246] = 0;
   out_943040782349454985[247] = 1;
   out_943040782349454985[248] = 0;
   out_943040782349454985[249] = 0;
   out_943040782349454985[250] = 0;
   out_943040782349454985[251] = 0;
   out_943040782349454985[252] = 0;
   out_943040782349454985[253] = 0;
   out_943040782349454985[254] = 0;
   out_943040782349454985[255] = 0;
   out_943040782349454985[256] = 0;
   out_943040782349454985[257] = 0;
   out_943040782349454985[258] = 0;
   out_943040782349454985[259] = 0;
   out_943040782349454985[260] = 0;
   out_943040782349454985[261] = 0;
   out_943040782349454985[262] = 0;
   out_943040782349454985[263] = 0;
   out_943040782349454985[264] = 0;
   out_943040782349454985[265] = 0;
   out_943040782349454985[266] = 1;
   out_943040782349454985[267] = 0;
   out_943040782349454985[268] = 0;
   out_943040782349454985[269] = 0;
   out_943040782349454985[270] = 0;
   out_943040782349454985[271] = 0;
   out_943040782349454985[272] = 0;
   out_943040782349454985[273] = 0;
   out_943040782349454985[274] = 0;
   out_943040782349454985[275] = 0;
   out_943040782349454985[276] = 0;
   out_943040782349454985[277] = 0;
   out_943040782349454985[278] = 0;
   out_943040782349454985[279] = 0;
   out_943040782349454985[280] = 0;
   out_943040782349454985[281] = 0;
   out_943040782349454985[282] = 0;
   out_943040782349454985[283] = 0;
   out_943040782349454985[284] = 0;
   out_943040782349454985[285] = 1;
   out_943040782349454985[286] = 0;
   out_943040782349454985[287] = 0;
   out_943040782349454985[288] = 0;
   out_943040782349454985[289] = 0;
   out_943040782349454985[290] = 0;
   out_943040782349454985[291] = 0;
   out_943040782349454985[292] = 0;
   out_943040782349454985[293] = 0;
   out_943040782349454985[294] = 0;
   out_943040782349454985[295] = 0;
   out_943040782349454985[296] = 0;
   out_943040782349454985[297] = 0;
   out_943040782349454985[298] = 0;
   out_943040782349454985[299] = 0;
   out_943040782349454985[300] = 0;
   out_943040782349454985[301] = 0;
   out_943040782349454985[302] = 0;
   out_943040782349454985[303] = 0;
   out_943040782349454985[304] = 1;
   out_943040782349454985[305] = 0;
   out_943040782349454985[306] = 0;
   out_943040782349454985[307] = 0;
   out_943040782349454985[308] = 0;
   out_943040782349454985[309] = 0;
   out_943040782349454985[310] = 0;
   out_943040782349454985[311] = 0;
   out_943040782349454985[312] = 0;
   out_943040782349454985[313] = 0;
   out_943040782349454985[314] = 0;
   out_943040782349454985[315] = 0;
   out_943040782349454985[316] = 0;
   out_943040782349454985[317] = 0;
   out_943040782349454985[318] = 0;
   out_943040782349454985[319] = 0;
   out_943040782349454985[320] = 0;
   out_943040782349454985[321] = 0;
   out_943040782349454985[322] = 0;
   out_943040782349454985[323] = 1;
}
void h_4(double *state, double *unused, double *out_7389796664163867018) {
   out_7389796664163867018[0] = state[6] + state[9];
   out_7389796664163867018[1] = state[7] + state[10];
   out_7389796664163867018[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4260719270021579845) {
   out_4260719270021579845[0] = 0;
   out_4260719270021579845[1] = 0;
   out_4260719270021579845[2] = 0;
   out_4260719270021579845[3] = 0;
   out_4260719270021579845[4] = 0;
   out_4260719270021579845[5] = 0;
   out_4260719270021579845[6] = 1;
   out_4260719270021579845[7] = 0;
   out_4260719270021579845[8] = 0;
   out_4260719270021579845[9] = 1;
   out_4260719270021579845[10] = 0;
   out_4260719270021579845[11] = 0;
   out_4260719270021579845[12] = 0;
   out_4260719270021579845[13] = 0;
   out_4260719270021579845[14] = 0;
   out_4260719270021579845[15] = 0;
   out_4260719270021579845[16] = 0;
   out_4260719270021579845[17] = 0;
   out_4260719270021579845[18] = 0;
   out_4260719270021579845[19] = 0;
   out_4260719270021579845[20] = 0;
   out_4260719270021579845[21] = 0;
   out_4260719270021579845[22] = 0;
   out_4260719270021579845[23] = 0;
   out_4260719270021579845[24] = 0;
   out_4260719270021579845[25] = 1;
   out_4260719270021579845[26] = 0;
   out_4260719270021579845[27] = 0;
   out_4260719270021579845[28] = 1;
   out_4260719270021579845[29] = 0;
   out_4260719270021579845[30] = 0;
   out_4260719270021579845[31] = 0;
   out_4260719270021579845[32] = 0;
   out_4260719270021579845[33] = 0;
   out_4260719270021579845[34] = 0;
   out_4260719270021579845[35] = 0;
   out_4260719270021579845[36] = 0;
   out_4260719270021579845[37] = 0;
   out_4260719270021579845[38] = 0;
   out_4260719270021579845[39] = 0;
   out_4260719270021579845[40] = 0;
   out_4260719270021579845[41] = 0;
   out_4260719270021579845[42] = 0;
   out_4260719270021579845[43] = 0;
   out_4260719270021579845[44] = 1;
   out_4260719270021579845[45] = 0;
   out_4260719270021579845[46] = 0;
   out_4260719270021579845[47] = 1;
   out_4260719270021579845[48] = 0;
   out_4260719270021579845[49] = 0;
   out_4260719270021579845[50] = 0;
   out_4260719270021579845[51] = 0;
   out_4260719270021579845[52] = 0;
   out_4260719270021579845[53] = 0;
}
void h_10(double *state, double *unused, double *out_7069663932313445019) {
   out_7069663932313445019[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7069663932313445019[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7069663932313445019[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5112678094950512916) {
   out_5112678094950512916[0] = 0;
   out_5112678094950512916[1] = 9.8100000000000005*cos(state[1]);
   out_5112678094950512916[2] = 0;
   out_5112678094950512916[3] = 0;
   out_5112678094950512916[4] = -state[8];
   out_5112678094950512916[5] = state[7];
   out_5112678094950512916[6] = 0;
   out_5112678094950512916[7] = state[5];
   out_5112678094950512916[8] = -state[4];
   out_5112678094950512916[9] = 0;
   out_5112678094950512916[10] = 0;
   out_5112678094950512916[11] = 0;
   out_5112678094950512916[12] = 1;
   out_5112678094950512916[13] = 0;
   out_5112678094950512916[14] = 0;
   out_5112678094950512916[15] = 1;
   out_5112678094950512916[16] = 0;
   out_5112678094950512916[17] = 0;
   out_5112678094950512916[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5112678094950512916[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5112678094950512916[20] = 0;
   out_5112678094950512916[21] = state[8];
   out_5112678094950512916[22] = 0;
   out_5112678094950512916[23] = -state[6];
   out_5112678094950512916[24] = -state[5];
   out_5112678094950512916[25] = 0;
   out_5112678094950512916[26] = state[3];
   out_5112678094950512916[27] = 0;
   out_5112678094950512916[28] = 0;
   out_5112678094950512916[29] = 0;
   out_5112678094950512916[30] = 0;
   out_5112678094950512916[31] = 1;
   out_5112678094950512916[32] = 0;
   out_5112678094950512916[33] = 0;
   out_5112678094950512916[34] = 1;
   out_5112678094950512916[35] = 0;
   out_5112678094950512916[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5112678094950512916[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5112678094950512916[38] = 0;
   out_5112678094950512916[39] = -state[7];
   out_5112678094950512916[40] = state[6];
   out_5112678094950512916[41] = 0;
   out_5112678094950512916[42] = state[4];
   out_5112678094950512916[43] = -state[3];
   out_5112678094950512916[44] = 0;
   out_5112678094950512916[45] = 0;
   out_5112678094950512916[46] = 0;
   out_5112678094950512916[47] = 0;
   out_5112678094950512916[48] = 0;
   out_5112678094950512916[49] = 0;
   out_5112678094950512916[50] = 1;
   out_5112678094950512916[51] = 0;
   out_5112678094950512916[52] = 0;
   out_5112678094950512916[53] = 1;
}
void h_13(double *state, double *unused, double *out_3115106530276370463) {
   out_3115106530276370463[0] = state[3];
   out_3115106530276370463[1] = state[4];
   out_3115106530276370463[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7472993095353912646) {
   out_7472993095353912646[0] = 0;
   out_7472993095353912646[1] = 0;
   out_7472993095353912646[2] = 0;
   out_7472993095353912646[3] = 1;
   out_7472993095353912646[4] = 0;
   out_7472993095353912646[5] = 0;
   out_7472993095353912646[6] = 0;
   out_7472993095353912646[7] = 0;
   out_7472993095353912646[8] = 0;
   out_7472993095353912646[9] = 0;
   out_7472993095353912646[10] = 0;
   out_7472993095353912646[11] = 0;
   out_7472993095353912646[12] = 0;
   out_7472993095353912646[13] = 0;
   out_7472993095353912646[14] = 0;
   out_7472993095353912646[15] = 0;
   out_7472993095353912646[16] = 0;
   out_7472993095353912646[17] = 0;
   out_7472993095353912646[18] = 0;
   out_7472993095353912646[19] = 0;
   out_7472993095353912646[20] = 0;
   out_7472993095353912646[21] = 0;
   out_7472993095353912646[22] = 1;
   out_7472993095353912646[23] = 0;
   out_7472993095353912646[24] = 0;
   out_7472993095353912646[25] = 0;
   out_7472993095353912646[26] = 0;
   out_7472993095353912646[27] = 0;
   out_7472993095353912646[28] = 0;
   out_7472993095353912646[29] = 0;
   out_7472993095353912646[30] = 0;
   out_7472993095353912646[31] = 0;
   out_7472993095353912646[32] = 0;
   out_7472993095353912646[33] = 0;
   out_7472993095353912646[34] = 0;
   out_7472993095353912646[35] = 0;
   out_7472993095353912646[36] = 0;
   out_7472993095353912646[37] = 0;
   out_7472993095353912646[38] = 0;
   out_7472993095353912646[39] = 0;
   out_7472993095353912646[40] = 0;
   out_7472993095353912646[41] = 1;
   out_7472993095353912646[42] = 0;
   out_7472993095353912646[43] = 0;
   out_7472993095353912646[44] = 0;
   out_7472993095353912646[45] = 0;
   out_7472993095353912646[46] = 0;
   out_7472993095353912646[47] = 0;
   out_7472993095353912646[48] = 0;
   out_7472993095353912646[49] = 0;
   out_7472993095353912646[50] = 0;
   out_7472993095353912646[51] = 0;
   out_7472993095353912646[52] = 0;
   out_7472993095353912646[53] = 0;
}
void h_14(double *state, double *unused, double *out_5077183109322591316) {
   out_5077183109322591316[0] = state[6];
   out_5077183109322591316[1] = state[7];
   out_5077183109322591316[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1177930837726207549) {
   out_1177930837726207549[0] = 0;
   out_1177930837726207549[1] = 0;
   out_1177930837726207549[2] = 0;
   out_1177930837726207549[3] = 0;
   out_1177930837726207549[4] = 0;
   out_1177930837726207549[5] = 0;
   out_1177930837726207549[6] = 1;
   out_1177930837726207549[7] = 0;
   out_1177930837726207549[8] = 0;
   out_1177930837726207549[9] = 0;
   out_1177930837726207549[10] = 0;
   out_1177930837726207549[11] = 0;
   out_1177930837726207549[12] = 0;
   out_1177930837726207549[13] = 0;
   out_1177930837726207549[14] = 0;
   out_1177930837726207549[15] = 0;
   out_1177930837726207549[16] = 0;
   out_1177930837726207549[17] = 0;
   out_1177930837726207549[18] = 0;
   out_1177930837726207549[19] = 0;
   out_1177930837726207549[20] = 0;
   out_1177930837726207549[21] = 0;
   out_1177930837726207549[22] = 0;
   out_1177930837726207549[23] = 0;
   out_1177930837726207549[24] = 0;
   out_1177930837726207549[25] = 1;
   out_1177930837726207549[26] = 0;
   out_1177930837726207549[27] = 0;
   out_1177930837726207549[28] = 0;
   out_1177930837726207549[29] = 0;
   out_1177930837726207549[30] = 0;
   out_1177930837726207549[31] = 0;
   out_1177930837726207549[32] = 0;
   out_1177930837726207549[33] = 0;
   out_1177930837726207549[34] = 0;
   out_1177930837726207549[35] = 0;
   out_1177930837726207549[36] = 0;
   out_1177930837726207549[37] = 0;
   out_1177930837726207549[38] = 0;
   out_1177930837726207549[39] = 0;
   out_1177930837726207549[40] = 0;
   out_1177930837726207549[41] = 0;
   out_1177930837726207549[42] = 0;
   out_1177930837726207549[43] = 0;
   out_1177930837726207549[44] = 1;
   out_1177930837726207549[45] = 0;
   out_1177930837726207549[46] = 0;
   out_1177930837726207549[47] = 0;
   out_1177930837726207549[48] = 0;
   out_1177930837726207549[49] = 0;
   out_1177930837726207549[50] = 0;
   out_1177930837726207549[51] = 0;
   out_1177930837726207549[52] = 0;
   out_1177930837726207549[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6708435745462895230) {
  err_fun(nom_x, delta_x, out_6708435745462895230);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4569324945597319800) {
  inv_err_fun(nom_x, true_x, out_4569324945597319800);
}
void pose_H_mod_fun(double *state, double *out_4477476962061409293) {
  H_mod_fun(state, out_4477476962061409293);
}
void pose_f_fun(double *state, double dt, double *out_3562404136152421253) {
  f_fun(state,  dt, out_3562404136152421253);
}
void pose_F_fun(double *state, double dt, double *out_943040782349454985) {
  F_fun(state,  dt, out_943040782349454985);
}
void pose_h_4(double *state, double *unused, double *out_7389796664163867018) {
  h_4(state, unused, out_7389796664163867018);
}
void pose_H_4(double *state, double *unused, double *out_4260719270021579845) {
  H_4(state, unused, out_4260719270021579845);
}
void pose_h_10(double *state, double *unused, double *out_7069663932313445019) {
  h_10(state, unused, out_7069663932313445019);
}
void pose_H_10(double *state, double *unused, double *out_5112678094950512916) {
  H_10(state, unused, out_5112678094950512916);
}
void pose_h_13(double *state, double *unused, double *out_3115106530276370463) {
  h_13(state, unused, out_3115106530276370463);
}
void pose_H_13(double *state, double *unused, double *out_7472993095353912646) {
  H_13(state, unused, out_7472993095353912646);
}
void pose_h_14(double *state, double *unused, double *out_5077183109322591316) {
  h_14(state, unused, out_5077183109322591316);
}
void pose_H_14(double *state, double *unused, double *out_1177930837726207549) {
  H_14(state, unused, out_1177930837726207549);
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
