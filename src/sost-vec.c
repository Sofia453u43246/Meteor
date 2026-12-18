#include "sost-vec.h"
#include "3d-vec.h"
#include "const.h"
#include "blocks.h"
#include <stdlib.h>
#include <math.h>

struct sost_type {
	vec_type* v;
	vec_type* r;
	double m;
};

sost_type* sost_init(const vec_type* const v,const vec_type* const r, const double m) {
	sost_type* ret = malloc(sizeof(sost_type));
	ret->v = vec_init(0.0, 0.0, 0.0);
	vec_assign(ret->v, v);
	ret->r = vec_init(0.0, 0.0, 0.0);
	vec_assign(ret->r, r);
	ret->m = m;
	return ret;
}

void sost_dest(sost_type** const psost) {
	vec_dest(&((*psost)->v));
	vec_dest(&((*psost)->r));
	free(*psost);
	*psost = nullptr;
}

void sost_assign(sost_type* const tar, const sost_type* const obj) {
	vec_assign(tar->v, obj->v);
	vec_assign(tar->r, obj->r);
	tar->m = obj->m;
}

double sost_get_m(const sost_type* const sost) {
	return sost->m;
}

void sost_lost_m (sost_type* const sost, const double m) {
	sost->m -= m;
}

void sost_get_v(vec_type* const ret, const sost_type* const sost) {
	vec_assign(ret, sost->v);
}

void sost_get_r(vec_type* const ret, const sost_type* const sost) {
	vec_assign(ret, sost->r);
}

void sost_sum(sost_type* const ret, const sost_type* const sost1, const sost_type* const sost2) {
	vec_sum(ret->v, sost1->v, sost2->v);
	vec_sum(ret->r, sost1->r, sost2->r);
	ret->m = sost1->m + sost2->m;
}

void f_v(vec_type* const ret, const double t, const sost_type* const sost) {
	// инициализация
	vec_type* omega = vec_init(0.0, 0.0, omega_earth);
	double h = sqrt(vec_scal_mult(sost->r, sost->r)) - R_earth;
	vec_type* a_part = vec_init(0.0, 0.0, 0.0);
	vec_type* hat_v = vec_init(0.0, 0.0, 0.0);
	vec_norm(hat_v, sost->v);
	double main_part = 0.5 / sost->m * rho(h) * S * vec_scal_mult(sost->v, sost->v);
	vec_type* L = vec_init(0.0, 0.0, 0.0);
	vec_type* dir = vec_init(0.0, 0.0, 0.0);
	vec_norm(dir, sost->r);
	vec_type* u = vec_init(0.0, 0.0, 0.0);
	u_t(u, t);
	// тяга
	double a_thrust = rash() / sost->m * (v_vac() - (v_vac() - v_sl()) * (p(h) / p(0.0)));
	vec_mult_by_scal(a_part, u, a_thrust);
	vec_assign(ret, a_part);
	// g_eff
	double a_grav = -G * M_earth / vec_scal_mult(sost->r, sost->r);
	vec_mult_by_scal(a_part, dir, a_grav);
	vec_sum(ret, ret, a_part);
	vec_mult_by_scal(a_part, omega, -vec_scal_mult(omega, sost->r));
	vec_sum(ret, ret, a_part);
	vec_mult_by_scal(a_part, sost->r, vec_scal_mult(omega, omega));
	vec_sum(ret, ret, a_part);
	// кариолис
	vec_vect_mult(a_part, omega, sost->v);
	vec_mult_by_scal(a_part, a_part, -2.0);
	vec_sum(ret, ret, a_part);
	// подъёмная
	double C_l = acos(vec_scal_mult(u, hat_v)) * C_l0;
	vec_mult_by_scal(L, hat_v, -vec_scal_mult(u, hat_v));
	vec_sum(L, L, u);
	vec_norm(L, L);
	vec_mult_by_scal(a_part, L, main_part * C_l);
	vec_sum(ret, ret, a_part);
	// сопротивление
	vec_mult_by_scal(a_part, hat_v, -main_part * (C_d0 + K * C_l * C_l));
	vec_sum(ret, ret, a_part);
	// очистка
	vec_dest(&a_part);
	vec_dest(&hat_v);
	vec_dest(&L);
	vec_dest(&dir);
	vec_dest(&u);
	vec_dest(&omega);
}

double rho(const double h) {
	for (int i = 1; i < 7; i++) {
		if (h_d[i] > h) {
			return den_b[i - 1] * exp((h_d[i-1] - h) / H_d[i - 1]);
		}
	}
	return den_b[6] * exp((h_d[6] - h) / H_d[6]);	
}

double p(const double h) {
	for (int i = 1; i < 7; i++) {
		if (h_p[i] > h) {
			return pres_b[i - 1] * exp((h_p[i-1] - h) / H_p[i - 1]);
		}
	}
	return pres_b[6] * exp((h_p[6] - h) / H_p[6]);	
}

void u_t(vec_type* const ret, const double t) {
	double theta;
	if (t < t_theta) {
		theta = theta_0;
	} else {
		theta = theta_1  + (theta_0 - theta_1) * exp((t_theta - t) / tau_theta);
	}
	double phi;
	if (t < t_phi) {
		phi = phi_0;
	} else {
		phi = phi_1  + (phi_0 - phi_1) * exp((t_phi - t) / tau_phi);
	}
	double cos_theta = cos(theta);
	double sin_theta = sin(theta);
	double cos_phi = cos(phi);
	double sin_phi = sin(phi);
	vec_type* result = vec_init(cos_theta * cos_phi, cos_theta * sin_phi, sin_theta);
	vec_assign(ret, result);
	vec_dest(&result);
}
