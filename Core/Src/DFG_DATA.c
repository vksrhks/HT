/*
 * sineWave.c
 *
 *  Created on: Sep 4, 2020
 *      Author: 017JSH
 */

#include "main.h"

extern uint8_t runWaveBuffer[4][5];
extern uint16_t DFGRegister[REGISTER_NUM];

uint8_t waveform[WAVEFORMBUFFERSIZE] = {
		127,
		130,
		133,
		136,
		139,
		142,
		145,
		148,
		151,
		154,
		157,
		161,
		164,
		166,
		169,
		172,
		175,
		178,
		181,
		184,
		187,
		189,
		192,
		195,
		197,
		200,
		202,
		205,
		207,
		210,
		212,
		214,
		217,
		219,
		221,
		223,
		225,
		227,
		229,
		231,
		232,
		234,
		236,
		237,
		239,
		240,
		242,
		243,
		244,
		245,
		246,
		247,
		248,
		249,
		250,
		251,
		251,
		252,
		252,
		253,
		253,
		253,
		253,
		253,
		253,
		253,
		253,
		253,
		253,
		252,
		252,
		251,
		251,
		250,
		249,
		249,
		248,
		247,
		246,
		245,
		243,
		242,
		241,
		239,
		238,
		236,
		235,
		233,
		231,
		230,
		228,
		226,
		224,
		222,
		220,
		218,
		215,
		213,
		211,
		209,
		206,
		204,
		201,
		199,
		196,
		193,
		191,
		188,
		185,
		182,
		180,
		177,
		174,
		171,
		168,
		165,
		162,
		159,
		156,
		153,
		150,
		147,
		144,
		141,
		137,
		134,
		131,
		128,
		125,
		122,
		119,
		116,
		112,
		109,
		106,
		103,
		100,
		97,
		94,
		91,
		88,
		85,
		82,
		79,
		76,
		73,
		71,
		68,
		65,
		62,
		60,
		57,
		54,
		52,
		49,
		47,
		44,
		42,
		40,
		38,
		35,
		33,
		31,
		29,
		27,
		25,
		23,
		22,
		20,
		18,
		17,
		15,
		14,
		12,
		11,
		10,
		8,
		7,
		6,
		5,
		4,
		4,
		3,
		2,
		2,
		1,
		1,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		1,
		1,
		2,
		2,
		3,
		4,
		5,
		6,
		7,
		8,
		9,
		10,
		11,
		13,
		14,
		16,
		17,
		19,
		21,
		22,
		24,
		26,
		28,
		30,
		32,
		34,
		36,
		39,
		41,
		43,
		46,
		48,
		51,
		53,
		56,
		58,
		61,
		64,
		66,
		69,
		72,
		75,
		78,
		81,
		84,
		87,
		89,
		92,
		96,
		99,
		102,
		105,
		108,
		111,
		114,
		117,
		120,
		123,
		127,


};



void DFG_DATA_INIT(void)
{
	DFGRegister[INIT_ADDR] = INIT_VALUE;

	DFGRegister[90] = 2;
	DFGRegister[10] = 100;
	DFGRegister[11] = 250;
	DFGRegister[12] = 300;
	DFGRegister[13] = 0;
	DFGRegister[14] = 100;
	DFGRegister[15] = 250;
	DFGRegister[16] = 300;
	DFGRegister[17] = 90;
	DFGRegister[18] = 100;
	DFGRegister[19] = 30;
	DFGRegister[20] = 300;
	DFGRegister[21] = 0;
	DFGRegister[22] = 100;
	DFGRegister[23] = 30;
	DFGRegister[24] = 300;
	DFGRegister[25] = 180;
	DFGRegister[26] = 100;
	DFGRegister[27] = 30;
	DFGRegister[28] = 300;
	DFGRegister[29] = 0;
	DFGRegister[30] = 100;
	DFGRegister[31] = 30;
	DFGRegister[32] = 300;
	DFGRegister[33] = 0;
	DFGRegister[34] = 100;
	DFGRegister[35] = 30;
	DFGRegister[36] = 300;
	DFGRegister[37] = 0;
	DFGRegister[38] = 100;
	DFGRegister[39] = 30;
	DFGRegister[40] = 300;
	DFGRegister[41] = 0;
	DFGRegister[42] = 100;
	DFGRegister[43] = 30;
	DFGRegister[44] = 300;
	DFGRegister[45] = 0;
	DFGRegister[46] = 100;
	DFGRegister[47] = 30;
	DFGRegister[48] = 300;
	DFGRegister[49] = 0;
	DFGRegister[50] = 100;
	DFGRegister[51] = 30;
	DFGRegister[52] = 300;
	DFGRegister[53] = 0;
	DFGRegister[54] = 100;
	DFGRegister[55] = 30;
	DFGRegister[56] = 300;
	DFGRegister[57] = 0;
	DFGRegister[58] = 100;
	DFGRegister[59] = 30;
	DFGRegister[60] = 300;
	DFGRegister[61] = 0;
	DFGRegister[62] = 100;
	DFGRegister[63] = 30;
	DFGRegister[64] = 300;
	DFGRegister[65] = 0;
	DFGRegister[66] = 100;
	DFGRegister[67] = 30;
	DFGRegister[68] = 300;
	DFGRegister[69] = 0;
	DFGRegister[70] = 100;
	DFGRegister[71] = 30;
	DFGRegister[72] = 300;
	DFGRegister[73] = 0;
	DFGRegister[74] = 100;
	DFGRegister[75] = 30;
	DFGRegister[76] = 300;
	DFGRegister[77] = 0;
	DFGRegister[78] = 100;
	DFGRegister[79] = 30;
	DFGRegister[80] = 300;
	DFGRegister[81] = 0;
	DFGRegister[82] = 100;
	DFGRegister[83] = 30;
	DFGRegister[84] = 300;
	DFGRegister[85] = 0;
	DFGRegister[86] = 100;
	DFGRegister[87] = 30;
	DFGRegister[88] = 300;
	DFGRegister[89] = 0;
	DFGRegister[95] = 5;
	DFGRegister[96] = 5;
	DFGRegister[97] = 5;
	DFGRegister[98] = 5;

	for(uint8_t i = 0 ; i < 4 ; i ++)
	{
		for(uint8_t j = 0; j < 5 ; j ++)
		{
			runWaveBuffer[i][j] = i + 1;
		}
	}
}
