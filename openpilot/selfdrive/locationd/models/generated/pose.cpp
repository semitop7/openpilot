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
void err_fun(double *nom_x, double *delta_x, double *out_2445015302538404583) {
   out_2445015302538404583[0] = delta_x[0] + nom_x[0];
   out_2445015302538404583[1] = delta_x[1] + nom_x[1];
   out_2445015302538404583[2] = delta_x[2] + nom_x[2];
   out_2445015302538404583[3] = delta_x[3] + nom_x[3];
   out_2445015302538404583[4] = delta_x[4] + nom_x[4];
   out_2445015302538404583[5] = delta_x[5] + nom_x[5];
   out_2445015302538404583[6] = delta_x[6] + nom_x[6];
   out_2445015302538404583[7] = delta_x[7] + nom_x[7];
   out_2445015302538404583[8] = delta_x[8] + nom_x[8];
   out_2445015302538404583[9] = delta_x[9] + nom_x[9];
   out_2445015302538404583[10] = delta_x[10] + nom_x[10];
   out_2445015302538404583[11] = delta_x[11] + nom_x[11];
   out_2445015302538404583[12] = delta_x[12] + nom_x[12];
   out_2445015302538404583[13] = delta_x[13] + nom_x[13];
   out_2445015302538404583[14] = delta_x[14] + nom_x[14];
   out_2445015302538404583[15] = delta_x[15] + nom_x[15];
   out_2445015302538404583[16] = delta_x[16] + nom_x[16];
   out_2445015302538404583[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5205037265155441451) {
   out_5205037265155441451[0] = -nom_x[0] + true_x[0];
   out_5205037265155441451[1] = -nom_x[1] + true_x[1];
   out_5205037265155441451[2] = -nom_x[2] + true_x[2];
   out_5205037265155441451[3] = -nom_x[3] + true_x[3];
   out_5205037265155441451[4] = -nom_x[4] + true_x[4];
   out_5205037265155441451[5] = -nom_x[5] + true_x[5];
   out_5205037265155441451[6] = -nom_x[6] + true_x[6];
   out_5205037265155441451[7] = -nom_x[7] + true_x[7];
   out_5205037265155441451[8] = -nom_x[8] + true_x[8];
   out_5205037265155441451[9] = -nom_x[9] + true_x[9];
   out_5205037265155441451[10] = -nom_x[10] + true_x[10];
   out_5205037265155441451[11] = -nom_x[11] + true_x[11];
   out_5205037265155441451[12] = -nom_x[12] + true_x[12];
   out_5205037265155441451[13] = -nom_x[13] + true_x[13];
   out_5205037265155441451[14] = -nom_x[14] + true_x[14];
   out_5205037265155441451[15] = -nom_x[15] + true_x[15];
   out_5205037265155441451[16] = -nom_x[16] + true_x[16];
   out_5205037265155441451[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8350303718465340662) {
   out_8350303718465340662[0] = 1.0;
   out_8350303718465340662[1] = 0.0;
   out_8350303718465340662[2] = 0.0;
   out_8350303718465340662[3] = 0.0;
   out_8350303718465340662[4] = 0.0;
   out_8350303718465340662[5] = 0.0;
   out_8350303718465340662[6] = 0.0;
   out_8350303718465340662[7] = 0.0;
   out_8350303718465340662[8] = 0.0;
   out_8350303718465340662[9] = 0.0;
   out_8350303718465340662[10] = 0.0;
   out_8350303718465340662[11] = 0.0;
   out_8350303718465340662[12] = 0.0;
   out_8350303718465340662[13] = 0.0;
   out_8350303718465340662[14] = 0.0;
   out_8350303718465340662[15] = 0.0;
   out_8350303718465340662[16] = 0.0;
   out_8350303718465340662[17] = 0.0;
   out_8350303718465340662[18] = 0.0;
   out_8350303718465340662[19] = 1.0;
   out_8350303718465340662[20] = 0.0;
   out_8350303718465340662[21] = 0.0;
   out_8350303718465340662[22] = 0.0;
   out_8350303718465340662[23] = 0.0;
   out_8350303718465340662[24] = 0.0;
   out_8350303718465340662[25] = 0.0;
   out_8350303718465340662[26] = 0.0;
   out_8350303718465340662[27] = 0.0;
   out_8350303718465340662[28] = 0.0;
   out_8350303718465340662[29] = 0.0;
   out_8350303718465340662[30] = 0.0;
   out_8350303718465340662[31] = 0.0;
   out_8350303718465340662[32] = 0.0;
   out_8350303718465340662[33] = 0.0;
   out_8350303718465340662[34] = 0.0;
   out_8350303718465340662[35] = 0.0;
   out_8350303718465340662[36] = 0.0;
   out_8350303718465340662[37] = 0.0;
   out_8350303718465340662[38] = 1.0;
   out_8350303718465340662[39] = 0.0;
   out_8350303718465340662[40] = 0.0;
   out_8350303718465340662[41] = 0.0;
   out_8350303718465340662[42] = 0.0;
   out_8350303718465340662[43] = 0.0;
   out_8350303718465340662[44] = 0.0;
   out_8350303718465340662[45] = 0.0;
   out_8350303718465340662[46] = 0.0;
   out_8350303718465340662[47] = 0.0;
   out_8350303718465340662[48] = 0.0;
   out_8350303718465340662[49] = 0.0;
   out_8350303718465340662[50] = 0.0;
   out_8350303718465340662[51] = 0.0;
   out_8350303718465340662[52] = 0.0;
   out_8350303718465340662[53] = 0.0;
   out_8350303718465340662[54] = 0.0;
   out_8350303718465340662[55] = 0.0;
   out_8350303718465340662[56] = 0.0;
   out_8350303718465340662[57] = 1.0;
   out_8350303718465340662[58] = 0.0;
   out_8350303718465340662[59] = 0.0;
   out_8350303718465340662[60] = 0.0;
   out_8350303718465340662[61] = 0.0;
   out_8350303718465340662[62] = 0.0;
   out_8350303718465340662[63] = 0.0;
   out_8350303718465340662[64] = 0.0;
   out_8350303718465340662[65] = 0.0;
   out_8350303718465340662[66] = 0.0;
   out_8350303718465340662[67] = 0.0;
   out_8350303718465340662[68] = 0.0;
   out_8350303718465340662[69] = 0.0;
   out_8350303718465340662[70] = 0.0;
   out_8350303718465340662[71] = 0.0;
   out_8350303718465340662[72] = 0.0;
   out_8350303718465340662[73] = 0.0;
   out_8350303718465340662[74] = 0.0;
   out_8350303718465340662[75] = 0.0;
   out_8350303718465340662[76] = 1.0;
   out_8350303718465340662[77] = 0.0;
   out_8350303718465340662[78] = 0.0;
   out_8350303718465340662[79] = 0.0;
   out_8350303718465340662[80] = 0.0;
   out_8350303718465340662[81] = 0.0;
   out_8350303718465340662[82] = 0.0;
   out_8350303718465340662[83] = 0.0;
   out_8350303718465340662[84] = 0.0;
   out_8350303718465340662[85] = 0.0;
   out_8350303718465340662[86] = 0.0;
   out_8350303718465340662[87] = 0.0;
   out_8350303718465340662[88] = 0.0;
   out_8350303718465340662[89] = 0.0;
   out_8350303718465340662[90] = 0.0;
   out_8350303718465340662[91] = 0.0;
   out_8350303718465340662[92] = 0.0;
   out_8350303718465340662[93] = 0.0;
   out_8350303718465340662[94] = 0.0;
   out_8350303718465340662[95] = 1.0;
   out_8350303718465340662[96] = 0.0;
   out_8350303718465340662[97] = 0.0;
   out_8350303718465340662[98] = 0.0;
   out_8350303718465340662[99] = 0.0;
   out_8350303718465340662[100] = 0.0;
   out_8350303718465340662[101] = 0.0;
   out_8350303718465340662[102] = 0.0;
   out_8350303718465340662[103] = 0.0;
   out_8350303718465340662[104] = 0.0;
   out_8350303718465340662[105] = 0.0;
   out_8350303718465340662[106] = 0.0;
   out_8350303718465340662[107] = 0.0;
   out_8350303718465340662[108] = 0.0;
   out_8350303718465340662[109] = 0.0;
   out_8350303718465340662[110] = 0.0;
   out_8350303718465340662[111] = 0.0;
   out_8350303718465340662[112] = 0.0;
   out_8350303718465340662[113] = 0.0;
   out_8350303718465340662[114] = 1.0;
   out_8350303718465340662[115] = 0.0;
   out_8350303718465340662[116] = 0.0;
   out_8350303718465340662[117] = 0.0;
   out_8350303718465340662[118] = 0.0;
   out_8350303718465340662[119] = 0.0;
   out_8350303718465340662[120] = 0.0;
   out_8350303718465340662[121] = 0.0;
   out_8350303718465340662[122] = 0.0;
   out_8350303718465340662[123] = 0.0;
   out_8350303718465340662[124] = 0.0;
   out_8350303718465340662[125] = 0.0;
   out_8350303718465340662[126] = 0.0;
   out_8350303718465340662[127] = 0.0;
   out_8350303718465340662[128] = 0.0;
   out_8350303718465340662[129] = 0.0;
   out_8350303718465340662[130] = 0.0;
   out_8350303718465340662[131] = 0.0;
   out_8350303718465340662[132] = 0.0;
   out_8350303718465340662[133] = 1.0;
   out_8350303718465340662[134] = 0.0;
   out_8350303718465340662[135] = 0.0;
   out_8350303718465340662[136] = 0.0;
   out_8350303718465340662[137] = 0.0;
   out_8350303718465340662[138] = 0.0;
   out_8350303718465340662[139] = 0.0;
   out_8350303718465340662[140] = 0.0;
   out_8350303718465340662[141] = 0.0;
   out_8350303718465340662[142] = 0.0;
   out_8350303718465340662[143] = 0.0;
   out_8350303718465340662[144] = 0.0;
   out_8350303718465340662[145] = 0.0;
   out_8350303718465340662[146] = 0.0;
   out_8350303718465340662[147] = 0.0;
   out_8350303718465340662[148] = 0.0;
   out_8350303718465340662[149] = 0.0;
   out_8350303718465340662[150] = 0.0;
   out_8350303718465340662[151] = 0.0;
   out_8350303718465340662[152] = 1.0;
   out_8350303718465340662[153] = 0.0;
   out_8350303718465340662[154] = 0.0;
   out_8350303718465340662[155] = 0.0;
   out_8350303718465340662[156] = 0.0;
   out_8350303718465340662[157] = 0.0;
   out_8350303718465340662[158] = 0.0;
   out_8350303718465340662[159] = 0.0;
   out_8350303718465340662[160] = 0.0;
   out_8350303718465340662[161] = 0.0;
   out_8350303718465340662[162] = 0.0;
   out_8350303718465340662[163] = 0.0;
   out_8350303718465340662[164] = 0.0;
   out_8350303718465340662[165] = 0.0;
   out_8350303718465340662[166] = 0.0;
   out_8350303718465340662[167] = 0.0;
   out_8350303718465340662[168] = 0.0;
   out_8350303718465340662[169] = 0.0;
   out_8350303718465340662[170] = 0.0;
   out_8350303718465340662[171] = 1.0;
   out_8350303718465340662[172] = 0.0;
   out_8350303718465340662[173] = 0.0;
   out_8350303718465340662[174] = 0.0;
   out_8350303718465340662[175] = 0.0;
   out_8350303718465340662[176] = 0.0;
   out_8350303718465340662[177] = 0.0;
   out_8350303718465340662[178] = 0.0;
   out_8350303718465340662[179] = 0.0;
   out_8350303718465340662[180] = 0.0;
   out_8350303718465340662[181] = 0.0;
   out_8350303718465340662[182] = 0.0;
   out_8350303718465340662[183] = 0.0;
   out_8350303718465340662[184] = 0.0;
   out_8350303718465340662[185] = 0.0;
   out_8350303718465340662[186] = 0.0;
   out_8350303718465340662[187] = 0.0;
   out_8350303718465340662[188] = 0.0;
   out_8350303718465340662[189] = 0.0;
   out_8350303718465340662[190] = 1.0;
   out_8350303718465340662[191] = 0.0;
   out_8350303718465340662[192] = 0.0;
   out_8350303718465340662[193] = 0.0;
   out_8350303718465340662[194] = 0.0;
   out_8350303718465340662[195] = 0.0;
   out_8350303718465340662[196] = 0.0;
   out_8350303718465340662[197] = 0.0;
   out_8350303718465340662[198] = 0.0;
   out_8350303718465340662[199] = 0.0;
   out_8350303718465340662[200] = 0.0;
   out_8350303718465340662[201] = 0.0;
   out_8350303718465340662[202] = 0.0;
   out_8350303718465340662[203] = 0.0;
   out_8350303718465340662[204] = 0.0;
   out_8350303718465340662[205] = 0.0;
   out_8350303718465340662[206] = 0.0;
   out_8350303718465340662[207] = 0.0;
   out_8350303718465340662[208] = 0.0;
   out_8350303718465340662[209] = 1.0;
   out_8350303718465340662[210] = 0.0;
   out_8350303718465340662[211] = 0.0;
   out_8350303718465340662[212] = 0.0;
   out_8350303718465340662[213] = 0.0;
   out_8350303718465340662[214] = 0.0;
   out_8350303718465340662[215] = 0.0;
   out_8350303718465340662[216] = 0.0;
   out_8350303718465340662[217] = 0.0;
   out_8350303718465340662[218] = 0.0;
   out_8350303718465340662[219] = 0.0;
   out_8350303718465340662[220] = 0.0;
   out_8350303718465340662[221] = 0.0;
   out_8350303718465340662[222] = 0.0;
   out_8350303718465340662[223] = 0.0;
   out_8350303718465340662[224] = 0.0;
   out_8350303718465340662[225] = 0.0;
   out_8350303718465340662[226] = 0.0;
   out_8350303718465340662[227] = 0.0;
   out_8350303718465340662[228] = 1.0;
   out_8350303718465340662[229] = 0.0;
   out_8350303718465340662[230] = 0.0;
   out_8350303718465340662[231] = 0.0;
   out_8350303718465340662[232] = 0.0;
   out_8350303718465340662[233] = 0.0;
   out_8350303718465340662[234] = 0.0;
   out_8350303718465340662[235] = 0.0;
   out_8350303718465340662[236] = 0.0;
   out_8350303718465340662[237] = 0.0;
   out_8350303718465340662[238] = 0.0;
   out_8350303718465340662[239] = 0.0;
   out_8350303718465340662[240] = 0.0;
   out_8350303718465340662[241] = 0.0;
   out_8350303718465340662[242] = 0.0;
   out_8350303718465340662[243] = 0.0;
   out_8350303718465340662[244] = 0.0;
   out_8350303718465340662[245] = 0.0;
   out_8350303718465340662[246] = 0.0;
   out_8350303718465340662[247] = 1.0;
   out_8350303718465340662[248] = 0.0;
   out_8350303718465340662[249] = 0.0;
   out_8350303718465340662[250] = 0.0;
   out_8350303718465340662[251] = 0.0;
   out_8350303718465340662[252] = 0.0;
   out_8350303718465340662[253] = 0.0;
   out_8350303718465340662[254] = 0.0;
   out_8350303718465340662[255] = 0.0;
   out_8350303718465340662[256] = 0.0;
   out_8350303718465340662[257] = 0.0;
   out_8350303718465340662[258] = 0.0;
   out_8350303718465340662[259] = 0.0;
   out_8350303718465340662[260] = 0.0;
   out_8350303718465340662[261] = 0.0;
   out_8350303718465340662[262] = 0.0;
   out_8350303718465340662[263] = 0.0;
   out_8350303718465340662[264] = 0.0;
   out_8350303718465340662[265] = 0.0;
   out_8350303718465340662[266] = 1.0;
   out_8350303718465340662[267] = 0.0;
   out_8350303718465340662[268] = 0.0;
   out_8350303718465340662[269] = 0.0;
   out_8350303718465340662[270] = 0.0;
   out_8350303718465340662[271] = 0.0;
   out_8350303718465340662[272] = 0.0;
   out_8350303718465340662[273] = 0.0;
   out_8350303718465340662[274] = 0.0;
   out_8350303718465340662[275] = 0.0;
   out_8350303718465340662[276] = 0.0;
   out_8350303718465340662[277] = 0.0;
   out_8350303718465340662[278] = 0.0;
   out_8350303718465340662[279] = 0.0;
   out_8350303718465340662[280] = 0.0;
   out_8350303718465340662[281] = 0.0;
   out_8350303718465340662[282] = 0.0;
   out_8350303718465340662[283] = 0.0;
   out_8350303718465340662[284] = 0.0;
   out_8350303718465340662[285] = 1.0;
   out_8350303718465340662[286] = 0.0;
   out_8350303718465340662[287] = 0.0;
   out_8350303718465340662[288] = 0.0;
   out_8350303718465340662[289] = 0.0;
   out_8350303718465340662[290] = 0.0;
   out_8350303718465340662[291] = 0.0;
   out_8350303718465340662[292] = 0.0;
   out_8350303718465340662[293] = 0.0;
   out_8350303718465340662[294] = 0.0;
   out_8350303718465340662[295] = 0.0;
   out_8350303718465340662[296] = 0.0;
   out_8350303718465340662[297] = 0.0;
   out_8350303718465340662[298] = 0.0;
   out_8350303718465340662[299] = 0.0;
   out_8350303718465340662[300] = 0.0;
   out_8350303718465340662[301] = 0.0;
   out_8350303718465340662[302] = 0.0;
   out_8350303718465340662[303] = 0.0;
   out_8350303718465340662[304] = 1.0;
   out_8350303718465340662[305] = 0.0;
   out_8350303718465340662[306] = 0.0;
   out_8350303718465340662[307] = 0.0;
   out_8350303718465340662[308] = 0.0;
   out_8350303718465340662[309] = 0.0;
   out_8350303718465340662[310] = 0.0;
   out_8350303718465340662[311] = 0.0;
   out_8350303718465340662[312] = 0.0;
   out_8350303718465340662[313] = 0.0;
   out_8350303718465340662[314] = 0.0;
   out_8350303718465340662[315] = 0.0;
   out_8350303718465340662[316] = 0.0;
   out_8350303718465340662[317] = 0.0;
   out_8350303718465340662[318] = 0.0;
   out_8350303718465340662[319] = 0.0;
   out_8350303718465340662[320] = 0.0;
   out_8350303718465340662[321] = 0.0;
   out_8350303718465340662[322] = 0.0;
   out_8350303718465340662[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4093312174295982683) {
   out_4093312174295982683[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4093312174295982683[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4093312174295982683[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4093312174295982683[3] = dt*state[12] + state[3];
   out_4093312174295982683[4] = dt*state[13] + state[4];
   out_4093312174295982683[5] = dt*state[14] + state[5];
   out_4093312174295982683[6] = state[6];
   out_4093312174295982683[7] = state[7];
   out_4093312174295982683[8] = state[8];
   out_4093312174295982683[9] = state[9];
   out_4093312174295982683[10] = state[10];
   out_4093312174295982683[11] = state[11];
   out_4093312174295982683[12] = state[12];
   out_4093312174295982683[13] = state[13];
   out_4093312174295982683[14] = state[14];
   out_4093312174295982683[15] = state[15];
   out_4093312174295982683[16] = state[16];
   out_4093312174295982683[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6328896915899030950) {
   out_6328896915899030950[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6328896915899030950[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6328896915899030950[2] = 0;
   out_6328896915899030950[3] = 0;
   out_6328896915899030950[4] = 0;
   out_6328896915899030950[5] = 0;
   out_6328896915899030950[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6328896915899030950[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6328896915899030950[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6328896915899030950[9] = 0;
   out_6328896915899030950[10] = 0;
   out_6328896915899030950[11] = 0;
   out_6328896915899030950[12] = 0;
   out_6328896915899030950[13] = 0;
   out_6328896915899030950[14] = 0;
   out_6328896915899030950[15] = 0;
   out_6328896915899030950[16] = 0;
   out_6328896915899030950[17] = 0;
   out_6328896915899030950[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6328896915899030950[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6328896915899030950[20] = 0;
   out_6328896915899030950[21] = 0;
   out_6328896915899030950[22] = 0;
   out_6328896915899030950[23] = 0;
   out_6328896915899030950[24] = 0;
   out_6328896915899030950[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6328896915899030950[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6328896915899030950[27] = 0;
   out_6328896915899030950[28] = 0;
   out_6328896915899030950[29] = 0;
   out_6328896915899030950[30] = 0;
   out_6328896915899030950[31] = 0;
   out_6328896915899030950[32] = 0;
   out_6328896915899030950[33] = 0;
   out_6328896915899030950[34] = 0;
   out_6328896915899030950[35] = 0;
   out_6328896915899030950[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6328896915899030950[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6328896915899030950[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6328896915899030950[39] = 0;
   out_6328896915899030950[40] = 0;
   out_6328896915899030950[41] = 0;
   out_6328896915899030950[42] = 0;
   out_6328896915899030950[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6328896915899030950[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6328896915899030950[45] = 0;
   out_6328896915899030950[46] = 0;
   out_6328896915899030950[47] = 0;
   out_6328896915899030950[48] = 0;
   out_6328896915899030950[49] = 0;
   out_6328896915899030950[50] = 0;
   out_6328896915899030950[51] = 0;
   out_6328896915899030950[52] = 0;
   out_6328896915899030950[53] = 0;
   out_6328896915899030950[54] = 0;
   out_6328896915899030950[55] = 0;
   out_6328896915899030950[56] = 0;
   out_6328896915899030950[57] = 1;
   out_6328896915899030950[58] = 0;
   out_6328896915899030950[59] = 0;
   out_6328896915899030950[60] = 0;
   out_6328896915899030950[61] = 0;
   out_6328896915899030950[62] = 0;
   out_6328896915899030950[63] = 0;
   out_6328896915899030950[64] = 0;
   out_6328896915899030950[65] = 0;
   out_6328896915899030950[66] = dt;
   out_6328896915899030950[67] = 0;
   out_6328896915899030950[68] = 0;
   out_6328896915899030950[69] = 0;
   out_6328896915899030950[70] = 0;
   out_6328896915899030950[71] = 0;
   out_6328896915899030950[72] = 0;
   out_6328896915899030950[73] = 0;
   out_6328896915899030950[74] = 0;
   out_6328896915899030950[75] = 0;
   out_6328896915899030950[76] = 1;
   out_6328896915899030950[77] = 0;
   out_6328896915899030950[78] = 0;
   out_6328896915899030950[79] = 0;
   out_6328896915899030950[80] = 0;
   out_6328896915899030950[81] = 0;
   out_6328896915899030950[82] = 0;
   out_6328896915899030950[83] = 0;
   out_6328896915899030950[84] = 0;
   out_6328896915899030950[85] = dt;
   out_6328896915899030950[86] = 0;
   out_6328896915899030950[87] = 0;
   out_6328896915899030950[88] = 0;
   out_6328896915899030950[89] = 0;
   out_6328896915899030950[90] = 0;
   out_6328896915899030950[91] = 0;
   out_6328896915899030950[92] = 0;
   out_6328896915899030950[93] = 0;
   out_6328896915899030950[94] = 0;
   out_6328896915899030950[95] = 1;
   out_6328896915899030950[96] = 0;
   out_6328896915899030950[97] = 0;
   out_6328896915899030950[98] = 0;
   out_6328896915899030950[99] = 0;
   out_6328896915899030950[100] = 0;
   out_6328896915899030950[101] = 0;
   out_6328896915899030950[102] = 0;
   out_6328896915899030950[103] = 0;
   out_6328896915899030950[104] = dt;
   out_6328896915899030950[105] = 0;
   out_6328896915899030950[106] = 0;
   out_6328896915899030950[107] = 0;
   out_6328896915899030950[108] = 0;
   out_6328896915899030950[109] = 0;
   out_6328896915899030950[110] = 0;
   out_6328896915899030950[111] = 0;
   out_6328896915899030950[112] = 0;
   out_6328896915899030950[113] = 0;
   out_6328896915899030950[114] = 1;
   out_6328896915899030950[115] = 0;
   out_6328896915899030950[116] = 0;
   out_6328896915899030950[117] = 0;
   out_6328896915899030950[118] = 0;
   out_6328896915899030950[119] = 0;
   out_6328896915899030950[120] = 0;
   out_6328896915899030950[121] = 0;
   out_6328896915899030950[122] = 0;
   out_6328896915899030950[123] = 0;
   out_6328896915899030950[124] = 0;
   out_6328896915899030950[125] = 0;
   out_6328896915899030950[126] = 0;
   out_6328896915899030950[127] = 0;
   out_6328896915899030950[128] = 0;
   out_6328896915899030950[129] = 0;
   out_6328896915899030950[130] = 0;
   out_6328896915899030950[131] = 0;
   out_6328896915899030950[132] = 0;
   out_6328896915899030950[133] = 1;
   out_6328896915899030950[134] = 0;
   out_6328896915899030950[135] = 0;
   out_6328896915899030950[136] = 0;
   out_6328896915899030950[137] = 0;
   out_6328896915899030950[138] = 0;
   out_6328896915899030950[139] = 0;
   out_6328896915899030950[140] = 0;
   out_6328896915899030950[141] = 0;
   out_6328896915899030950[142] = 0;
   out_6328896915899030950[143] = 0;
   out_6328896915899030950[144] = 0;
   out_6328896915899030950[145] = 0;
   out_6328896915899030950[146] = 0;
   out_6328896915899030950[147] = 0;
   out_6328896915899030950[148] = 0;
   out_6328896915899030950[149] = 0;
   out_6328896915899030950[150] = 0;
   out_6328896915899030950[151] = 0;
   out_6328896915899030950[152] = 1;
   out_6328896915899030950[153] = 0;
   out_6328896915899030950[154] = 0;
   out_6328896915899030950[155] = 0;
   out_6328896915899030950[156] = 0;
   out_6328896915899030950[157] = 0;
   out_6328896915899030950[158] = 0;
   out_6328896915899030950[159] = 0;
   out_6328896915899030950[160] = 0;
   out_6328896915899030950[161] = 0;
   out_6328896915899030950[162] = 0;
   out_6328896915899030950[163] = 0;
   out_6328896915899030950[164] = 0;
   out_6328896915899030950[165] = 0;
   out_6328896915899030950[166] = 0;
   out_6328896915899030950[167] = 0;
   out_6328896915899030950[168] = 0;
   out_6328896915899030950[169] = 0;
   out_6328896915899030950[170] = 0;
   out_6328896915899030950[171] = 1;
   out_6328896915899030950[172] = 0;
   out_6328896915899030950[173] = 0;
   out_6328896915899030950[174] = 0;
   out_6328896915899030950[175] = 0;
   out_6328896915899030950[176] = 0;
   out_6328896915899030950[177] = 0;
   out_6328896915899030950[178] = 0;
   out_6328896915899030950[179] = 0;
   out_6328896915899030950[180] = 0;
   out_6328896915899030950[181] = 0;
   out_6328896915899030950[182] = 0;
   out_6328896915899030950[183] = 0;
   out_6328896915899030950[184] = 0;
   out_6328896915899030950[185] = 0;
   out_6328896915899030950[186] = 0;
   out_6328896915899030950[187] = 0;
   out_6328896915899030950[188] = 0;
   out_6328896915899030950[189] = 0;
   out_6328896915899030950[190] = 1;
   out_6328896915899030950[191] = 0;
   out_6328896915899030950[192] = 0;
   out_6328896915899030950[193] = 0;
   out_6328896915899030950[194] = 0;
   out_6328896915899030950[195] = 0;
   out_6328896915899030950[196] = 0;
   out_6328896915899030950[197] = 0;
   out_6328896915899030950[198] = 0;
   out_6328896915899030950[199] = 0;
   out_6328896915899030950[200] = 0;
   out_6328896915899030950[201] = 0;
   out_6328896915899030950[202] = 0;
   out_6328896915899030950[203] = 0;
   out_6328896915899030950[204] = 0;
   out_6328896915899030950[205] = 0;
   out_6328896915899030950[206] = 0;
   out_6328896915899030950[207] = 0;
   out_6328896915899030950[208] = 0;
   out_6328896915899030950[209] = 1;
   out_6328896915899030950[210] = 0;
   out_6328896915899030950[211] = 0;
   out_6328896915899030950[212] = 0;
   out_6328896915899030950[213] = 0;
   out_6328896915899030950[214] = 0;
   out_6328896915899030950[215] = 0;
   out_6328896915899030950[216] = 0;
   out_6328896915899030950[217] = 0;
   out_6328896915899030950[218] = 0;
   out_6328896915899030950[219] = 0;
   out_6328896915899030950[220] = 0;
   out_6328896915899030950[221] = 0;
   out_6328896915899030950[222] = 0;
   out_6328896915899030950[223] = 0;
   out_6328896915899030950[224] = 0;
   out_6328896915899030950[225] = 0;
   out_6328896915899030950[226] = 0;
   out_6328896915899030950[227] = 0;
   out_6328896915899030950[228] = 1;
   out_6328896915899030950[229] = 0;
   out_6328896915899030950[230] = 0;
   out_6328896915899030950[231] = 0;
   out_6328896915899030950[232] = 0;
   out_6328896915899030950[233] = 0;
   out_6328896915899030950[234] = 0;
   out_6328896915899030950[235] = 0;
   out_6328896915899030950[236] = 0;
   out_6328896915899030950[237] = 0;
   out_6328896915899030950[238] = 0;
   out_6328896915899030950[239] = 0;
   out_6328896915899030950[240] = 0;
   out_6328896915899030950[241] = 0;
   out_6328896915899030950[242] = 0;
   out_6328896915899030950[243] = 0;
   out_6328896915899030950[244] = 0;
   out_6328896915899030950[245] = 0;
   out_6328896915899030950[246] = 0;
   out_6328896915899030950[247] = 1;
   out_6328896915899030950[248] = 0;
   out_6328896915899030950[249] = 0;
   out_6328896915899030950[250] = 0;
   out_6328896915899030950[251] = 0;
   out_6328896915899030950[252] = 0;
   out_6328896915899030950[253] = 0;
   out_6328896915899030950[254] = 0;
   out_6328896915899030950[255] = 0;
   out_6328896915899030950[256] = 0;
   out_6328896915899030950[257] = 0;
   out_6328896915899030950[258] = 0;
   out_6328896915899030950[259] = 0;
   out_6328896915899030950[260] = 0;
   out_6328896915899030950[261] = 0;
   out_6328896915899030950[262] = 0;
   out_6328896915899030950[263] = 0;
   out_6328896915899030950[264] = 0;
   out_6328896915899030950[265] = 0;
   out_6328896915899030950[266] = 1;
   out_6328896915899030950[267] = 0;
   out_6328896915899030950[268] = 0;
   out_6328896915899030950[269] = 0;
   out_6328896915899030950[270] = 0;
   out_6328896915899030950[271] = 0;
   out_6328896915899030950[272] = 0;
   out_6328896915899030950[273] = 0;
   out_6328896915899030950[274] = 0;
   out_6328896915899030950[275] = 0;
   out_6328896915899030950[276] = 0;
   out_6328896915899030950[277] = 0;
   out_6328896915899030950[278] = 0;
   out_6328896915899030950[279] = 0;
   out_6328896915899030950[280] = 0;
   out_6328896915899030950[281] = 0;
   out_6328896915899030950[282] = 0;
   out_6328896915899030950[283] = 0;
   out_6328896915899030950[284] = 0;
   out_6328896915899030950[285] = 1;
   out_6328896915899030950[286] = 0;
   out_6328896915899030950[287] = 0;
   out_6328896915899030950[288] = 0;
   out_6328896915899030950[289] = 0;
   out_6328896915899030950[290] = 0;
   out_6328896915899030950[291] = 0;
   out_6328896915899030950[292] = 0;
   out_6328896915899030950[293] = 0;
   out_6328896915899030950[294] = 0;
   out_6328896915899030950[295] = 0;
   out_6328896915899030950[296] = 0;
   out_6328896915899030950[297] = 0;
   out_6328896915899030950[298] = 0;
   out_6328896915899030950[299] = 0;
   out_6328896915899030950[300] = 0;
   out_6328896915899030950[301] = 0;
   out_6328896915899030950[302] = 0;
   out_6328896915899030950[303] = 0;
   out_6328896915899030950[304] = 1;
   out_6328896915899030950[305] = 0;
   out_6328896915899030950[306] = 0;
   out_6328896915899030950[307] = 0;
   out_6328896915899030950[308] = 0;
   out_6328896915899030950[309] = 0;
   out_6328896915899030950[310] = 0;
   out_6328896915899030950[311] = 0;
   out_6328896915899030950[312] = 0;
   out_6328896915899030950[313] = 0;
   out_6328896915899030950[314] = 0;
   out_6328896915899030950[315] = 0;
   out_6328896915899030950[316] = 0;
   out_6328896915899030950[317] = 0;
   out_6328896915899030950[318] = 0;
   out_6328896915899030950[319] = 0;
   out_6328896915899030950[320] = 0;
   out_6328896915899030950[321] = 0;
   out_6328896915899030950[322] = 0;
   out_6328896915899030950[323] = 1;
}
void h_4(double *state, double *unused, double *out_3885480977496882735) {
   out_3885480977496882735[0] = state[6] + state[9];
   out_3885480977496882735[1] = state[7] + state[10];
   out_3885480977496882735[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7596142716410628055) {
   out_7596142716410628055[0] = 0;
   out_7596142716410628055[1] = 0;
   out_7596142716410628055[2] = 0;
   out_7596142716410628055[3] = 0;
   out_7596142716410628055[4] = 0;
   out_7596142716410628055[5] = 0;
   out_7596142716410628055[6] = 1;
   out_7596142716410628055[7] = 0;
   out_7596142716410628055[8] = 0;
   out_7596142716410628055[9] = 1;
   out_7596142716410628055[10] = 0;
   out_7596142716410628055[11] = 0;
   out_7596142716410628055[12] = 0;
   out_7596142716410628055[13] = 0;
   out_7596142716410628055[14] = 0;
   out_7596142716410628055[15] = 0;
   out_7596142716410628055[16] = 0;
   out_7596142716410628055[17] = 0;
   out_7596142716410628055[18] = 0;
   out_7596142716410628055[19] = 0;
   out_7596142716410628055[20] = 0;
   out_7596142716410628055[21] = 0;
   out_7596142716410628055[22] = 0;
   out_7596142716410628055[23] = 0;
   out_7596142716410628055[24] = 0;
   out_7596142716410628055[25] = 1;
   out_7596142716410628055[26] = 0;
   out_7596142716410628055[27] = 0;
   out_7596142716410628055[28] = 1;
   out_7596142716410628055[29] = 0;
   out_7596142716410628055[30] = 0;
   out_7596142716410628055[31] = 0;
   out_7596142716410628055[32] = 0;
   out_7596142716410628055[33] = 0;
   out_7596142716410628055[34] = 0;
   out_7596142716410628055[35] = 0;
   out_7596142716410628055[36] = 0;
   out_7596142716410628055[37] = 0;
   out_7596142716410628055[38] = 0;
   out_7596142716410628055[39] = 0;
   out_7596142716410628055[40] = 0;
   out_7596142716410628055[41] = 0;
   out_7596142716410628055[42] = 0;
   out_7596142716410628055[43] = 0;
   out_7596142716410628055[44] = 1;
   out_7596142716410628055[45] = 0;
   out_7596142716410628055[46] = 0;
   out_7596142716410628055[47] = 1;
   out_7596142716410628055[48] = 0;
   out_7596142716410628055[49] = 0;
   out_7596142716410628055[50] = 0;
   out_7596142716410628055[51] = 0;
   out_7596142716410628055[52] = 0;
   out_7596142716410628055[53] = 0;
}
void h_10(double *state, double *unused, double *out_5033108048223406375) {
   out_5033108048223406375[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5033108048223406375[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5033108048223406375[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3099917749930646517) {
   out_3099917749930646517[0] = 0;
   out_3099917749930646517[1] = 9.8100000000000005*cos(state[1]);
   out_3099917749930646517[2] = 0;
   out_3099917749930646517[3] = 0;
   out_3099917749930646517[4] = -state[8];
   out_3099917749930646517[5] = state[7];
   out_3099917749930646517[6] = 0;
   out_3099917749930646517[7] = state[5];
   out_3099917749930646517[8] = -state[4];
   out_3099917749930646517[9] = 0;
   out_3099917749930646517[10] = 0;
   out_3099917749930646517[11] = 0;
   out_3099917749930646517[12] = 1;
   out_3099917749930646517[13] = 0;
   out_3099917749930646517[14] = 0;
   out_3099917749930646517[15] = 1;
   out_3099917749930646517[16] = 0;
   out_3099917749930646517[17] = 0;
   out_3099917749930646517[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3099917749930646517[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3099917749930646517[20] = 0;
   out_3099917749930646517[21] = state[8];
   out_3099917749930646517[22] = 0;
   out_3099917749930646517[23] = -state[6];
   out_3099917749930646517[24] = -state[5];
   out_3099917749930646517[25] = 0;
   out_3099917749930646517[26] = state[3];
   out_3099917749930646517[27] = 0;
   out_3099917749930646517[28] = 0;
   out_3099917749930646517[29] = 0;
   out_3099917749930646517[30] = 0;
   out_3099917749930646517[31] = 1;
   out_3099917749930646517[32] = 0;
   out_3099917749930646517[33] = 0;
   out_3099917749930646517[34] = 1;
   out_3099917749930646517[35] = 0;
   out_3099917749930646517[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3099917749930646517[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3099917749930646517[38] = 0;
   out_3099917749930646517[39] = -state[7];
   out_3099917749930646517[40] = state[6];
   out_3099917749930646517[41] = 0;
   out_3099917749930646517[42] = state[4];
   out_3099917749930646517[43] = -state[3];
   out_3099917749930646517[44] = 0;
   out_3099917749930646517[45] = 0;
   out_3099917749930646517[46] = 0;
   out_3099917749930646517[47] = 0;
   out_3099917749930646517[48] = 0;
   out_3099917749930646517[49] = 0;
   out_3099917749930646517[50] = 1;
   out_3099917749930646517[51] = 0;
   out_3099917749930646517[52] = 0;
   out_3099917749930646517[53] = 1;
}
void h_13(double *state, double *unused, double *out_2935052420330556100) {
   out_2935052420330556100[0] = state[3];
   out_2935052420330556100[1] = state[4];
   out_2935052420330556100[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4383868891078295254) {
   out_4383868891078295254[0] = 0;
   out_4383868891078295254[1] = 0;
   out_4383868891078295254[2] = 0;
   out_4383868891078295254[3] = 1;
   out_4383868891078295254[4] = 0;
   out_4383868891078295254[5] = 0;
   out_4383868891078295254[6] = 0;
   out_4383868891078295254[7] = 0;
   out_4383868891078295254[8] = 0;
   out_4383868891078295254[9] = 0;
   out_4383868891078295254[10] = 0;
   out_4383868891078295254[11] = 0;
   out_4383868891078295254[12] = 0;
   out_4383868891078295254[13] = 0;
   out_4383868891078295254[14] = 0;
   out_4383868891078295254[15] = 0;
   out_4383868891078295254[16] = 0;
   out_4383868891078295254[17] = 0;
   out_4383868891078295254[18] = 0;
   out_4383868891078295254[19] = 0;
   out_4383868891078295254[20] = 0;
   out_4383868891078295254[21] = 0;
   out_4383868891078295254[22] = 1;
   out_4383868891078295254[23] = 0;
   out_4383868891078295254[24] = 0;
   out_4383868891078295254[25] = 0;
   out_4383868891078295254[26] = 0;
   out_4383868891078295254[27] = 0;
   out_4383868891078295254[28] = 0;
   out_4383868891078295254[29] = 0;
   out_4383868891078295254[30] = 0;
   out_4383868891078295254[31] = 0;
   out_4383868891078295254[32] = 0;
   out_4383868891078295254[33] = 0;
   out_4383868891078295254[34] = 0;
   out_4383868891078295254[35] = 0;
   out_4383868891078295254[36] = 0;
   out_4383868891078295254[37] = 0;
   out_4383868891078295254[38] = 0;
   out_4383868891078295254[39] = 0;
   out_4383868891078295254[40] = 0;
   out_4383868891078295254[41] = 1;
   out_4383868891078295254[42] = 0;
   out_4383868891078295254[43] = 0;
   out_4383868891078295254[44] = 0;
   out_4383868891078295254[45] = 0;
   out_4383868891078295254[46] = 0;
   out_4383868891078295254[47] = 0;
   out_4383868891078295254[48] = 0;
   out_4383868891078295254[49] = 0;
   out_4383868891078295254[50] = 0;
   out_4383868891078295254[51] = 0;
   out_4383868891078295254[52] = 0;
   out_4383868891078295254[53] = 0;
}
void h_14(double *state, double *unused, double *out_7460538762260239532) {
   out_7460538762260239532[0] = state[6];
   out_7460538762260239532[1] = state[7];
   out_7460538762260239532[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7767812925003551265) {
   out_7767812925003551265[0] = 0;
   out_7767812925003551265[1] = 0;
   out_7767812925003551265[2] = 0;
   out_7767812925003551265[3] = 0;
   out_7767812925003551265[4] = 0;
   out_7767812925003551265[5] = 0;
   out_7767812925003551265[6] = 1;
   out_7767812925003551265[7] = 0;
   out_7767812925003551265[8] = 0;
   out_7767812925003551265[9] = 0;
   out_7767812925003551265[10] = 0;
   out_7767812925003551265[11] = 0;
   out_7767812925003551265[12] = 0;
   out_7767812925003551265[13] = 0;
   out_7767812925003551265[14] = 0;
   out_7767812925003551265[15] = 0;
   out_7767812925003551265[16] = 0;
   out_7767812925003551265[17] = 0;
   out_7767812925003551265[18] = 0;
   out_7767812925003551265[19] = 0;
   out_7767812925003551265[20] = 0;
   out_7767812925003551265[21] = 0;
   out_7767812925003551265[22] = 0;
   out_7767812925003551265[23] = 0;
   out_7767812925003551265[24] = 0;
   out_7767812925003551265[25] = 1;
   out_7767812925003551265[26] = 0;
   out_7767812925003551265[27] = 0;
   out_7767812925003551265[28] = 0;
   out_7767812925003551265[29] = 0;
   out_7767812925003551265[30] = 0;
   out_7767812925003551265[31] = 0;
   out_7767812925003551265[32] = 0;
   out_7767812925003551265[33] = 0;
   out_7767812925003551265[34] = 0;
   out_7767812925003551265[35] = 0;
   out_7767812925003551265[36] = 0;
   out_7767812925003551265[37] = 0;
   out_7767812925003551265[38] = 0;
   out_7767812925003551265[39] = 0;
   out_7767812925003551265[40] = 0;
   out_7767812925003551265[41] = 0;
   out_7767812925003551265[42] = 0;
   out_7767812925003551265[43] = 0;
   out_7767812925003551265[44] = 1;
   out_7767812925003551265[45] = 0;
   out_7767812925003551265[46] = 0;
   out_7767812925003551265[47] = 0;
   out_7767812925003551265[48] = 0;
   out_7767812925003551265[49] = 0;
   out_7767812925003551265[50] = 0;
   out_7767812925003551265[51] = 0;
   out_7767812925003551265[52] = 0;
   out_7767812925003551265[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2445015302538404583) {
  err_fun(nom_x, delta_x, out_2445015302538404583);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5205037265155441451) {
  inv_err_fun(nom_x, true_x, out_5205037265155441451);
}
void pose_H_mod_fun(double *state, double *out_8350303718465340662) {
  H_mod_fun(state, out_8350303718465340662);
}
void pose_f_fun(double *state, double dt, double *out_4093312174295982683) {
  f_fun(state,  dt, out_4093312174295982683);
}
void pose_F_fun(double *state, double dt, double *out_6328896915899030950) {
  F_fun(state,  dt, out_6328896915899030950);
}
void pose_h_4(double *state, double *unused, double *out_3885480977496882735) {
  h_4(state, unused, out_3885480977496882735);
}
void pose_H_4(double *state, double *unused, double *out_7596142716410628055) {
  H_4(state, unused, out_7596142716410628055);
}
void pose_h_10(double *state, double *unused, double *out_5033108048223406375) {
  h_10(state, unused, out_5033108048223406375);
}
void pose_H_10(double *state, double *unused, double *out_3099917749930646517) {
  H_10(state, unused, out_3099917749930646517);
}
void pose_h_13(double *state, double *unused, double *out_2935052420330556100) {
  h_13(state, unused, out_2935052420330556100);
}
void pose_H_13(double *state, double *unused, double *out_4383868891078295254) {
  H_13(state, unused, out_4383868891078295254);
}
void pose_h_14(double *state, double *unused, double *out_7460538762260239532) {
  h_14(state, unused, out_7460538762260239532);
}
void pose_H_14(double *state, double *unused, double *out_7767812925003551265) {
  H_14(state, unused, out_7767812925003551265);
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
