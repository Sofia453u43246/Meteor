#include "const.h"

int stup = 0;

double rash(void) {
	switch (stup) {
		case 1:
			return rash_1;
		case 2:
			return rash_2;
		case 3:
			return rash_3;
		default:
			return 0.0;
	}
}

double v_vac(void) {
	switch (stup) {
		case 1:
			return v_vac_1;
		case 2:
			return v_vac_2;
		case 3:
			return v_vac_3;
		default:
			return 0.0;
	}
}

double v_sl(void) {
	switch (stup) {
		case 1:
			return v_sl_1;
		case 2:
			return v_sl_2;
		case 3:
			return v_sl_3;
		default:
			return 0.0;
	}
}
