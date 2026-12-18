#ifndef _3D_VEC_H
#define _3D_VEC_H

typedef struct vec_type vec_type;

vec_type* vec_init(const double x, const double y, const double z);
void vec_dest(vec_type** const vecp);
void vec_assign(vec_type* const tar, const vec_type* const obj);
double vec_get_x(const vec_type* const vec);
double vec_get_y(const vec_type* const vec);
double vec_get_z(const vec_type* const vec);
void vec_sum(vec_type* const ret, const vec_type* const vec1, const vec_type* const vec2);
void vec_mult_by_scal(vec_type* const ret, const vec_type* const vec, const double alpha);
double vec_scal_mult(const vec_type* const vec1, const vec_type* const vec2);
void vec_vect_mult(vec_type* const ret, const vec_type* const vec1, const vec_type* const vec2);
void vec_norm(vec_type* const ret, const vec_type* const vec);

#endif
