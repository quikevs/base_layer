#if !defined(BASE_MATH_H)
#define BASE_MATH_H
// NOTE: Section 1. Functions
// TODO: Eventually replace this with custome made functions (to avoid calling
// any other header)

#include <math.h>

#include "base_defines.h"
#include "base_math.h"

#if INTRINSICS_MICROSOFT

#include <intrin.h>
#define intrinsic_rdtsc() __rdtsc()

#endif

// Vector Types
//
typedef union v2 v2;
union v2 {
    struct
    {
        f32 x, y;
    };
    struct
    {
        f32 u, v;
    };
    struct
    {
        f32 width, height;
    };
    struct
    {
        f32 lon, lat;
    };
    f32 e[2];
};

typedef union v3 v3;
union v3 {
    struct
    {
        f32 x, y, z;
    };
    struct
    {
        f32 r, g, b;
    };
    struct
    {
        f32 u, v, w;
    };
    struct
    {
        v2 xy;
        f32 _ignored0;
    };
    struct
    {
        f32 _ignored1;
        v2 yz;
    };
    f32 E[3];
};

typedef union v4 v4;
union v4 {
    struct
    {
        f32 x, y, z, w;
    };
    struct
    {
        f32 r, g, b, a;
    };
    struct
    {
        v3 rgb;
        f32 _ignored0;
    };
    struct
    {
        v3 xyz;
        f32 _ignored1;
    };
    f32 E[4];
};

// Rectangle types
typedef union rect2 rect2;
union rect2 {
    struct
    {
        f32 x0, y0, x1, y1;
    };
    struct
    {
        v2 min, max;
    };
    struct
    {
        v2 p0, p1;
    };
};

typedef union rect3 rect3;
union rect3 {
    struct
    {
        f32 x0, y0, z0, x1, y1, z1;
    };
    struct
    {
        v3 min, max;
    };
    struct
    {
        v3 p0, p1;
    };
};

// Matrix types

typedef union mat3 mat3;
union mat3 {
    f32 m[3][3];
    f32 v[9];
};

typedef union mat4 mat4;
union mat4 {
    f32 m[4][4];
    f32 v[16];
};

// Aliases

#define V2_EXPANDED(v) ((v).x), ((v).y)
#define V3_EXPANDED(v) ((v).x), ((v).y), ((v).z)
#define V4_EXPANDED(v) ((v).x), ((v).y), ((v).z), ((v).w)

// Vector 2D (float) operations

fn v2 V2(f32 x, f32 y);  /* Constructor */
fn v2 V2i(i32 x, i32 y); /* Constructor from integers */

fn v2 v2_from_scalar(f32 scalar);
fn v2 v2_zero();
fn v2 v2_one();
fn v2 v2_up();
fn v2 v2_down();
fn v2 v2_left();
fn v2 v2_right();
fn v2 v2_scale(f32 scalar, v2 vector); /* Scalar Multiplication */
fn v2 v2_sum(v2 a, v2 b);              /* Inner Product */
fn v2 v2_diff(v2 a, v2 b);             /* Substraction */
fn v2 v2_perp(v2 v);                   /* Calculate Perpendicular */
fn v2 v2_clamp01(v2 v);                /* Clamp Vector between 0 and 1 */
fn v2 v2_hadamard(v2 a, v2 b);         /* Hadamard Product */
fn f32 v2_inner(v2 a, v2 b);           /* Inner Product */
fn f32 v2_lensq(v2 v);                 /* Get the Length Squared */
fn f32 v2_len(v2 v);                   /* Get the Length */
fn v2 v2_normalize(v2 v);              /* Normalize Vector */

#if defined(__cplusplus)

fn v2 V2(i32 x, i32 y)
{
    return V2i(x, y);
}

inline v2 operator*(f32 scalar, v2 vector)
{
    return v2_scale(scalar, vector);
}

inline v2 operator*(v2 vector, f32 scalar)
{
    return v2_scale(scalar, vector);
}

inline v2 operator/(v2 vector, f32 scalar)
{
    assert_always(scalar != 0);
    return v2_scale(1 / scalar, vector);
}
inline v2 operator/(f32 scalar, v2 vector)
{
    assert_always(scalar != 0);
    return v2_scale(1 / scalar, vector);
}

inline v2 &operator*=(v2 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline v2 &operator/=(v2 &vector, f32 scalar)
{
    assert_always(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline v2 operator+(v2 a, v2 b)
{
    return v2_sum(a, b);
}

inline v2 &operator+=(v2 &a, v2 b)
{
    a = a + b;
    return a;
}

inline v2 operator-(v2 a, v2 b)
{
    return v2_diff(a, b);
}

inline v2 &operator-=(v2 &a, v2 b)
{
    a = a - b;
    return a;
}

#endif

// v3 (float) Operations

fn v3 V3(f32 x, f32 y, f32 z);         /* Constructor */
fn v3 V3i(i32 x, i32 y, i32 z);        /* Constructor from integers */
fn v3 v3_scale(f32 scalar, v3 vector); /* Scalar Multiplication */
fn v3 v3_sum(v3 a, v3 b);              /* Inner Product */
fn v3 v3_diff(v3 a, v3 b);             /* Substraction */
fn v3 v3_clamp01(v3 v);                /* Clamp Vector between 0 and 1 */
fn v3 v3_hadamard(v3 a, v3 b);         /* Hadamard Product */
fn f32 v3_inner(v3 a, v3 b);           /* Inner Product */
fn f32 v3_lensq(v3 v);                 /* Get the Length Squared */
fn f32 v3_len(v3 v);                   /* Get the Length */
fn v3 v3_normalize(v3 v);              /* Normalize Vector */

#if defined(__cplusplus)
fn v3 V3(i32 x, i32 y, i32 z)
{
    return V3i(x, y, z);
}

inline v3 operator*(f32 scalar, v3 vector)
{
    return v3_scale(scalar, vector);
}

inline v3 operator*(v3 vector, f32 scalar)
{
    return v3_scale(scalar, vector);
}

inline v3 operator/(v3 vector, f32 scalar)
{
    assert_always(scalar != 0);
    return v3_scale(1 / scalar, vector);
}
inline v3 operator/(f32 scalar, v3 vector)
{
    assert_always(scalar != 0);
    return v3_scale(1 / scalar, vector);
}

inline v3 &operator*=(v3 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline v3 &operator/=(v3 &vector, f32 scalar)
{
    assert_always(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline v3 operator+(v3 a, v3 b)
{
    return v3_sum(a, b);
}

inline v3 &operator+=(v3 &a, v3 b)
{
    a = a + b;
    return a;
}

inline v3 operator-(v3 a, v3 b)
{
    return v3_diff(a, b);
}

inline v3 &operator-=(v3 &a, v3 b)
{
    a = a - b;
    return a;
}

#endif

// Vector 4D (float) operations

fn v4 V4(f32 r, f32 g, f32 b, f32 a);  /* Constructor */
fn v4 V4i(i32 r, i32 g, i32 b, i32 a); /* Constructor from integers */
fn v4 V4u(u32 r, u32 g, u32 b, u32 a); /* Constructor from integers */
fn v4 v4_scale(f32 scalar, v4 vector); /* Scalar Multiplication */
fn v4 v4_sum(v4 a, v4 b);              /* Inner Product */
fn v4 v4_diff(v4 a, v4 b);             /* Substraction */
fn v4 v4_clamp01(v4 v);                /* Clamp Vector between 0 and 1 */
fn v4 v4_hadamard(v4 a, v4 b);         /* Hadamard Product */
fn f32 v4_inner(v4 a, v4 b);           /* Inner Product */
fn f32 v4_lensq(v4 v);                 /* Get the Length Squared */
fn f32 v4_len(v4 v);                   /* Get the Length */
fn v4 v4_normalize(v4 v);              /* Normalize Vector */

#if defined(__cplusplus)
fn v4 V4(i32 r, i32 g, i32 b, i32 a)
{
    return V4i(r, g, b, a);
}

fn v4 V4(u32 r, u32 g, u32 b, u32 a)
{
    return V4u(r, g, b, a);
}

inline v4 operator*(f32 scalar, v4 vector)
{
    return v4_scale(scalar, vector);
}

inline v4 operator*(v4 vector, f32 scalar)
{
    return v4_scale(scalar, vector);
}

inline v4 operator/(v4 vector, f32 scalar)
{
    assert_always(scalar != 0);
    return v4_scale(1 / scalar, vector);
}
inline v4 operator/(f32 scalar, v4 vector)
{
    assert_always(scalar != 0);
    return v4_scale(1 / scalar, vector);
}

inline v4 &operator*=(v4 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline v4 &operator/=(v4 &vector, f32 scalar)
{
    assert_always(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline v4 operator+(v4 a, v4 b)
{
    return v4_sum(a, b);
}

inline v4 &operator+=(v4 &a, v4 b)
{
    a = a + b;
    return a;
}

inline v4 operator-(v4 a, v4 b)
{
    return v4_diff(a, b);
}

inline v4 &operator-=(v4 &a, v4 b)
{
    a = a - b;
    return a;
}

#endif

// Rectangle Operations

fn rect2 RECT2(v2 min, v2 max); /* Constructor from a pair of v2 */
fn rect2 RECT2C(f32 min_x, f32 min_y, f32 max_x, f32 max_y); /* Constructor */
fn rect2 rect2_from_center_hdim(
    v2 center, v2 hdim); /* Constructor from a center and half the dim */
fn rect2 rect2_from_center_dim(
    v2 center, v2 dim); /* Constructor from a center and a dim */
fn rect2 rect2_from_min_dim(v2 min,
                            v2 dim); /* Constructor from a min and a dim */
fn v2 rect2_get_center(rect2 r);
fn rect2 rect2_add_radius(rect2 r,
                          v2 radius); /* Add a raius to the rectangle */
fn b32 rect2_is_in_rect(rect2 r,
                        v2 test); /* Test if a point is in the rectangle */
fn v2 rect2_get_barycentric(rect2 r, v2 p); /*TODO*/
fn b32 rect2_intersects(rect2 a, rect2 b);

// Recntangle 3D Operations
fn rect3 RECT3(v3 min, v3 max);
fn rect3 RECT3C(f32 min_x, f32 min_y, f32 min_z, f32 max_x, f32 max_y,
                f32 max_z); /* Constructor */
fn rect3 rect3_from_center_hdim(v3 center, v3 hdim);
fn rect3 rect3_from_center_dim(v3 center, v3 dim);
fn rect3 rect3_from_min_dim(v3 min, v3 dim);
fn v3 rect3_get_center(rect3 r);
fn rect3 rect3_add_radius(rect3 r, v3 radius);
fn b32 rect3_is_in_rect(rect3 r,
                        v3 test); /* Test if a point is in the rectangle */
fn v3 rect3_get_barycentric(rect3 r, v3 p); /*TODO*/
fn b32 rect3_intersects(rect3 a, rect3 b);
fn rect2 rect3_to_rect2_xy(rect3 r);

// TODO: Matrix Operations
fn mat3 MAT3(f32 diagonal);
fn mat3 mat3_mul(mat3 a, mat3 b);

// fn mat3 make_translate_3x3f32(Vec2F32 delta);
// fn mat3 make_scale_3x3f32(Vec2F32 scale);

// fn mat4 MAT4(f32 diagonal);
// fn mat4 mat4_mul(mat4 a, mat4 b);
// fn mat4 make_translate_4x4f32(Vec3F32 delta);
// fn mat4 make_scale_4x4f32(Vec3F32 scale);
// fn mat4 make_perspective_4x4f32(F32 fov, F32 aspect_ratio, F32 near_z, F32
// far_z); fn mat4 make_orthographic_4x4f32(F32 left, F32 right, F32 bottom, F32
// top, F32 near_z, F32 far_z); fn mat4 make_look_at_4x4f32(Vec3F32 eye, Vec3F32
// center, Vec3F32 up); fn mat4 make_rotate_4x4f32(Vec3F32 axis, F32 turns); fn
// mat4 scale_4x4f32(Mat4x4F32 m, F32 scale); fn mat4 inverse_4x4f32(Mat4x4F32
// m); fn mat4 derotate_4x4f32(Mat4x4F32 mat); fn mat4
// transpose_4x4f32(Mat4x4F32 mat);

// Bitwise functions
fn u32 rotate_left(u32 value, i32 amount);
fn u32 rotate_right(u32 value, i32 amount);

// Math functions
//
fn f32 abs_f32(f32 value);
fn f64 abs_f64(f64 x);
fn f32 sign_f32(f32 x);
fn f64 sign_f64(f64 x);
fn f32 sqrt_f32(f32 x);
fn f64 sqrt_f64(f64 x);
fn f32 sin_f32(f32 x);
fn f64 sin_f64(f64 x);
fn f32 cos_f32(f32 x);
fn f64 cos_f64(f64 x);
fn f32 tan_f32(f32 x);
fn f64 tan_f64(f64 x);
fn f32 atan_f32(f32 x);
fn f32 atan2_f32(f32 x, f32 y);
fn f64 atan_f64(f64 x);
fn f32 ln_f32(f32 x);
fn f64 ln_f64(f64 x);
fn f32 pow_f32(f32 base, f32 x);
fn f64 pow_f64(f64 base, f64 x);
fn f32 lerp(f32 a, f32 b, f32 t);
fn f32 lerp_frange(frange r, f32 t);
fn f64 lerp_f64(f64 a, f64 b, f64 t);
fn f32 unlerp(f32 a, f32 b, f32 x);
fn f32 unlerp_frange(frange r, f32 x);
fn f64 unlerp_f64(f64 a, f64 b, f64 x);
fn f32 trun_f32(f32 x);
fn f32 floor_f32(f32 x);
fn f32 ceil_f32(f32 x);
fn f32 mod_f32(f32 x, f32 m);

fn f32 safe_ratio_n(f32 num, f32 denom, f32 n);
fn f32 safe_ratio0(f32 num, f32 denom);
fn f32 safe_ratio1(f32 num, f32 denom);

#endif // BASE_MATH_H
