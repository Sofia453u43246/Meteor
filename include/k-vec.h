#ifndef K_VEC_H
#define K_VEC_H

#include "3d-vec.h"
#include "sost-vec.h"

typedef struct k_type k_type;

k_type* k_init(const vec_type* const dv_dt,const vec_type* const dr_dt, const double dm_dt);
void k_dest(k_type** const pk);
void k_assign(k_type* const tar, const k_type* const obj);
void k_sum(k_type* const ret, const k_type* const k1, const k_type* const k2);
void k_mult_a(k_type* const ret, const k_type* const k, const double alpha);
void k_mult_h(sost_type* const ret, const k_type* const k, const double alpha);
void f(k_type* const ret, const double t, const sost_type* const sost);

#endif
