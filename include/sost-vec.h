#ifndef SOST_VEC_H
#define SOST_VEC_H

#include "3d-vec.h"

typedef struct sost_type sost_type;

sost_type* sost_init(const vec_type* const v,const vec_type* const r, const double m);
void sost_dest(sost_type** const psost);
void sost_assign(sost_type* const tar, const sost_type* const obj);
void sost_lost_m (sost_type* const sost, const double m);
double sost_get_m(const sost_type* const sost);
void sost_get_r(vec_type* const ret, const sost_type* const sost);
void sost_sum(sost_type* const ret, const sost_type* const sost1, const sost_type* const sost2);
void sost_get_v(vec_type* const ret, const sost_type* const sost);
void f_v(vec_type* const ret, const double t, const sost_type* const sost);
double rho(const double h);
double p(const double h);
void u_t(vec_type* const ret, const double t);

#endif
