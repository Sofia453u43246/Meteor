#include "3d-vec.h"
#include <stdlib.h>
#include <math.h>

struct vec_type {
	double x;
	double y;
	double z;
};

vec_type* vec_init(const double x, const double y, const double z) {
	vec_type* ret = malloc(sizeof(vec_type));
	ret->x = x;
	ret->y = y;
	ret->z = z;
	return ret;
}

void vec_dest(vec_type** const vecp) {
	free(*vecp);
	*vecp = nullptr;
}

double vec_get_x(const vec_type* const vec) {
	return vec->x;
}

double vec_get_y(const vec_type* const vec) {
	return vec->y;
}

double vec_get_z(const vec_type* const vec) {
	return vec->z;
}

void vec_assign(vec_type* const tar, const vec_type* const obj) {
	tar->x = obj->x;
	tar->y = obj->y;
	tar->z = obj->z;
}

void vec_sum(vec_type* const ret, const vec_type* const vec1, const vec_type* const vec2) {
	ret->x = vec1->x + vec2->x;
	ret->y = vec1->y + vec2->y;
	ret->z = vec1->z + vec2->z;
}

void vec_mult_by_scal(vec_type* const ret, const vec_type* const vec, const double alpha) {
	ret->x = vec->x * alpha;
	ret->y = vec->y * alpha;
	ret->z = vec->z * alpha;
}

double vec_scal_mult(const vec_type* const vec1, const vec_type* const vec2) {
	return vec1->x * vec2->x + vec1->y * vec2->y + vec1->z * vec2->z;
}

void vec_vect_mult(vec_type* const ret, const vec_type* const vec1, const vec_type* const vec2) {
	double ret_x = vec1->y * vec2->z - vec1->z * vec2->y;
	double ret_y = vec1->z * vec2->x - vec1->x * vec2->z;
	ret->z = vec1->x * vec2->y - vec1->y * vec2->x;
	ret->y = ret_y;
	ret->x = ret_x;
}

void vec_norm(vec_type* const ret, const vec_type* const vec) {
	double len = sqrt(vec_scal_mult(vec, vec));
	if (len != 0.0) {
		ret->x = vec->x / len;
		ret->y = vec->y / len;
		ret->z = vec->z / len;
	}
}
