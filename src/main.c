#include "blocks.h"
#include "const.h"
#include "sost-vec.h"
#include "3d-vec.h"
#include "dp54.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	vec_type* v0 = vec_init(0.0, 0.0, 0.0);
	vec_type* r0 = vec_init(0.0, 0.0, 0.0);
	u_t(r0, 0.0);
	vec_mult_by_scal(r0, r0, R_earth);
	sost_type* rocket = sost_init(v0, r0, M);
	files* plot = malloc(sizeof(files));
	plot->hum = fopen("tablet.txt", "w");
	plot->xyz = fopen("track.dat", "w");
	plot->h_t = fopen("h(t).dat", "w");
	plot->v_t = fopen("v(t).dat", "w");
	plot->m_t = fopen("m(t).dat", "w");
	fprintf(plot->hum, "┌───────────────────────────┬───────────────────────────┬───────────────────────────┬───────────────────────────┐\n");
	fprintf(plot->hum, "│             t             │             h             │             v             │             m             │\n");
	fprintf(plot->hum, "├───────────────────────────┼───────────────────────────┼───────────────────────────┼───────────────────────────┤\n");
	stup = 1;
	double time = 0.0;
	time = dp54(time, rocket, sost_get_m(rocket) - fuel_1, plot, rocket);
	sost_lost_m(rocket, m_1);
	stup = 2;
	time = dp54(time, rocket, sost_get_m(rocket) - fuel_2, plot, rocket);
	sost_lost_m(rocket, m_2);
	stup = 3;
	time = dp54(time, rocket, sost_get_m(rocket) - fuel_3, plot, rocket);
	sost_lost_m(rocket, m_3);
	fprintf(plot->hum, "└───────────────────────────┴───────────────────────────┴───────────────────────────┴───────────────────────────┘\n");
	fclose(plot->hum);
	fclose(plot->xyz);
	fclose(plot->h_t);
	fclose(plot->v_t);
	fclose(plot->m_t);
	free(plot);
	vec_dest(&v0);
	vec_dest(&r0);
	sost_dest(&rocket);
	return 0;
}
