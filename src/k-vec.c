#include "3d-vec.h"
#include "k-vec.h"
#include "sost-vec.h"
#include "blocks.h"
#include <stdlib.h>

struct k_type {
	vec_type* dv_dt;
	vec_type* dr_dt;
	double dm_dt;
};

k_type* k_init(const vec_type* const dv_dt,const vec_type* const dr_dt, const double dm_dt) {
	k_type* ret = malloc(sizeof(k_type));
	ret->dv_dt = vec_init(0.0, 0.0, 0.0);
	vec_assign(ret->dv_dt, dv_dt);
	ret->dr_dt = vec_init(0.0, 0.0, 0.0);
	vec_assign(ret->dr_dt, dr_dt);
	ret->dm_dt = dm_dt;
	return ret;
}

void k_dest(k_type** const pk) {
	vec_dest(&((*pk)->dr_dt));
	vec_dest(&((*pk)->dv_dt));
	free(*pk);
	*pk = nullptr;
}

void k_assign(k_type* const tar, const k_type* const obj) {
	vec_assign(tar->dv_dt, obj->dv_dt);
	vec_assign(tar->dr_dt, obj->dr_dt);
	tar->dm_dt = obj->dm_dt;
}

void k_sum(k_type* const ret, const k_type* const k1, const k_type* const k2) {
        vec_sum(ret->dv_dt, k1->dv_dt, k2->dv_dt);
        vec_sum(ret->dr_dt, k1->dr_dt, k2->dr_dt);
        ret->dm_dt = k1->dm_dt + k2->dm_dt;
}

void k_mult_a(k_type* const ret, const k_type* const k, const double alpha) {
        vec_mult_by_scal(ret->dv_dt, k->dv_dt, alpha);
        vec_mult_by_scal(ret->dr_dt, k->dr_dt, alpha);
        ret->dm_dt = k->dm_dt * alpha;
}

void k_mult_h(sost_type* const ret, const k_type* const k, const double alpha) {
	vec_type* ret_v = vec_init(0.0, 0.0, 0.0);
	vec_mult_by_scal(ret_v, k->dv_dt, alpha);
	vec_type* ret_r = vec_init(0.0, 0.0, 0.0);
        vec_mult_by_scal(ret_r, k->dr_dt, alpha);
	sost_type* result = sost_init(ret_v, ret_r, k->dm_dt * alpha);
        sost_assign(ret, result);
	vec_dest(&ret_v);
	vec_dest(&ret_r);
	sost_dest(&result);
}

void f(k_type* const ret, const double t, const sost_type* const sost) {
	f_v(ret->dv_dt, t, sost);
	sost_get_v(ret->dr_dt, sost);
	ret->dm_dt = -rash();
}
