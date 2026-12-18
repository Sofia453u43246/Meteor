#include "dp54.h"
#include "sost-vec.h"
#include "k-vec.h"
#include "3d-vec.h"
#include "const.h"
#include <math.h>
#include <stdio.h>

double dp54(const double t0, const sost_type* const y0, const double m_lim, files* const ret, sost_type* const end) {
	vec_type* zero_vec = vec_init(0.0, 0.0, 0.0);
	sost_type* y_n = sost_init(zero_vec, zero_vec, 0.0);
	sost_type* y_n1 = sost_init(zero_vec, zero_vec, 0.0);
	k_type* k_mult = k_init(zero_vec, zero_vec, 0.0);
	sost_type* part = sost_init(zero_vec, zero_vec, 0.0);
	k_type* sum =  k_init(zero_vec, zero_vec, 0.0);
	sost_type* eps = sost_init(zero_vec, zero_vec, 0.0);
	sost_type* zero_sost = sost_init(zero_vec, zero_vec, 0.0);
	k_type* zero_k = k_init(zero_vec, zero_vec, 0.0);
	vec_type* v_n = vec_init(0.0, 0.0, 0.0);
	vec_type* v_n1 = vec_init(0.0, 0.0, 0.0);
	vec_type* r_n = vec_init(0.0, 0.0, 0.0);
	vec_type* r_n1 = vec_init(0.0, 0.0, 0.0);
	vec_type* err_v = vec_init(0.0, 0.0, 0.0);
	vec_type* err_r = vec_init(0.0, 0.0, 0.0);
	sost_assign(y_n, y0);
	k_type* k[7];
	double delta_t = abs_t;
	double t = t0;
	for (int i = 0; i < 7; i++) {
		k[i] = k_init(zero_vec, zero_vec, 0.0);
	}
	f(k[0], t0, y0);
	while (sost_get_m(y_n) > m_lim) {
	double err_p = 1.0;
		double err = 1.0;
		do {
			for (int i = 1; i < 7; i++) {
				for (int j = 0; j < i; j++) {
					k_mult_a(k_mult, k[j], get_a(i, j));
					k_sum(k[i], k[i], k_mult);
				}
				k_mult_h(part, k[i], delta_t);
				sost_sum(part, part, y_n);
				f(k[i], t + delta_t * c[i-1], part);
			}
			sost_assign(y_n1, part);
			for (int i = 0; i < 7; i++) {
				k_mult_a(k_mult, k[i], get_a(6, i) - b[i]);
				k_sum(sum, sum, k_mult);
			}
			k_mult_h(eps, sum, delta_t);
			sost_get_v(v_n, y_n);
			sost_get_v(v_n1, y_n1);
			double scale_v = abs_v + rel_v * sqrt(fmax(vec_scal_mult(v_n, v_n), vec_scal_mult(v_n1, v_n1)));
			sost_get_r(r_n, y_n);
			sost_get_r(r_n1, y_n1);
			double scale_r = abs_r + rel_r * (sqrt(fmax(vec_scal_mult(r_n, r_n), vec_scal_mult(r_n1, r_n1))) - R_earth);
			double scale_m = abs_m + rel_m * fmax(sost_get_m(y_n), sost_get_m(y_n1));
			sost_get_v(err_v, eps);
			sost_get_r(err_r, eps);
			double err_m = sost_get_m(eps);
			err = vec_scal_mult(err_v, err_v) / (scale_v * scale_v);
			err += vec_scal_mult(err_r, err_r) / (scale_r * scale_r);
			err +=  (err_m * err_m) / (scale_m * scale_m);
			err = sqrt(err / 3.0);
			double factor = 0.9 * (1.0 / pow(err, 0.16)) * (1.0 / pow(err_p, 0.062));
			if (err <= 1.0) {
				double h = sqrt(vec_scal_mult(r_n1, r_n1)) - R_earth;
				double v = sqrt(vec_scal_mult(v_n1, v_n1));
				double m = sost_get_m(y_n1);
				double x = vec_get_x(r_n1) / R_earth;
				double y = vec_get_y(r_n1) / R_earth;
				double z = vec_get_z(r_n1) / R_earth;
				fprintf(ret->hum, "│ %-26.17g│ %-26.17g│ %-26.17g│ %-26.17g│\n", t, h, v, m);
				fprintf(ret->xyz, "%26.17g %26.17g %26.17g\n", x, y, z);
				fprintf(ret->h_t, "%26.17g %26.17g\n", t, h);
				fprintf(ret->v_t, "%26.17g %26.17g\n", t, v);
				fprintf(ret->m_t, "%26.17g %26.17g\n", t, m);
				sost_assign(y_n, y_n1);
				k_assign(k[0], k[6]);
				t += delta_t;
			}
			err_p = err;
			delta_t *= factor;
			for (int i = 1; i < 7; i++) {
				k_assign(k[i], zero_k);
			}
			k_assign(sum, zero_k);
		} while (err > 1.0);
	}
	vec_dest(&zero_vec); 
	sost_dest(&y_n1);
	k_dest(&k_mult);
	sost_dest(&part);
	k_dest(&sum);
	sost_dest(&eps);
	sost_dest(&zero_sost);
	k_dest(&zero_k);
	vec_dest(&v_n);
	vec_dest(&v_n1); 
	vec_dest(&r_n);
	vec_dest(&r_n1); 
	vec_dest(&err_v);
	vec_dest(&err_r);
	for (int i = 0; i < 7; i++) {
		k_dest(&k[i]);
	}
	sost_assign(end, y_n);
	sost_dest(&y_n);
	return t;
}

double get_a(int i, int j) {
	return a[i * (i - 1) / 2 + j];
}
