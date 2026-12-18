#ifndef DP54_H
#define DP54_H

#include "sost-vec.h"
#include "stdio.h"

typedef struct {
	FILE* hum;
	FILE* xyz;
	FILE* h_t;
	FILE* v_t;
	FILE* m_t;
} files;

double dp54(const double t0, const sost_type* const y0, const double m_lim, files* const ret, sost_type* const end);
double get_a(int i, int j);

#endif
