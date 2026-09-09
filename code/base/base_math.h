#if !defined(BASE_MATH_H)
#define BASE_MATH_H
//
// NOTE: Section 1. Functions
// TODO: Eventually replace this with custome made functions (to avoid calling
// any other header)

#include <math.h>

#if INTRINSICS_MICROSOFT

#include <intrin.h>
#define intrinsic_rdtsc() __rdtsc()

#endif

fn f32 SafeRatio(f32 num, f32 denom, f32 n);
fn f32 SafeRatio_0(f32 num, f32 denom);
fn f32 SafeRatio_1(f32 num, f32 denom);

// Vector Types
//
typedef union vec2 vec2;
union vec2 {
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

typedef union vec3 vec3;
union vec3 {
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
        vec2 xy;
        f32 _ignored0;
    };
    struct
    {
        f32 _ignored1;
        vec2 yz;
    };
    f32 E[3];
};

typedef union vec4 vec4;
union vec4 {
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
        vec3 rgb;
        f32 _ignored0;
    };
    struct
    {
        vec3 xyz;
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
        vec2 min, max;
    };
    struct
    {
        vec2 p0, p1;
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
        vec3 min, max;
    };
    struct
    {
        vec3 p0, p1;
    };
};

// Matrix types

typedef union mat2 mat2;
union mat2 {
    f32 m[2][2];
    f32 v[4];
};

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

#define VEC2EXPANDED(v) ((v).x), ((v).y)
#define VEC3EXPANDED(v) ((v).x), ((v).y), ((v).z)
#define VEC4EXPANDED(v) ((v).x), ((v).y), ((v).z), ((v).w)

// Vector 2D (float) operations

fn vec2 VEC2(f32 x, f32 y);  /* Constructor */
fn vec2 VEC2i(i32 x, i32 y); /* Constructor from integers */

fn vec2 Vec2FromScalar(f32 scalar);
fn vec2 Vec2Zero();
fn vec2 Vec2One();
fn vec2 Vec2Up();
fn vec2 Vec2Down();
fn vec2 Vec2Left();
fn vec2 Vec2Right();
fn vec2 Vec2Scale(f32 scalar, vec2 vector); /* Scalar Multiplication */
fn vec2 Vec2Sum(vec2 a, vec2 b);            /* Inner Product */
fn vec2 Vec2Diff(vec2 a, vec2 b);           /* Substraction */
fn vec2 Vec2Perp(vec2 v);                   /* Calculate Perpendicular */
fn vec2 Vec2Clamp01(vec2 v);                /* Clamp Vector between 0 and 1 */
fn vec2 Vec2Hadamard(vec2 a, vec2 b);       /* Hadamard Product */
fn f32 Vec2Inner(vec2 a, vec2 b);           /* Inner Product */
fn f32 Vec2LenSq(vec2 v);                   /* Get the Length Squared */
fn f32 Vec2Len(vec2 v);                     /* Get the Length */
fn vec2 Vec2Normalize(vec2 v);              /* Normalize Vector */

#if defined(__cplusplus)

fn vec2 VEC2(i32 x, i32 y)
{
    return VEC2i(x, y);
}

inline vec2 operator*(f32 scalar, vec2 vector)
{
    return Vec2Scale(scalar, vector);
}

inline vec2 operator*(vec2 vector, f32 scalar)
{
    return Vec2Scale(scalar, vector);
}

inline vec2 operator/(vec2 vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    return Vec2Scale(1 / scalar, vector);
}
inline vec2 operator/(f32 scalar, vec2 vector)
{
    AssertAlways(scalar != 0);
    return Vec2Scale(1 / scalar, vector);
}

inline vec2 &operator*=(vec2 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline vec2 &operator/=(vec2 &vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline vec2 operator+(vec2 a, vec2 b)
{
    return Vec2Sum(a, b);
}

inline vec2 &operator+=(vec2 &a, vec2 b)
{
    a = a + b;
    return a;
}

inline vec2 operator-(vec2 a, vec2 b)
{
    return Vec2Diff(a, b);
}

inline vec2 &operator-=(vec2 &a, vec2 b)
{
    a = a - b;
    return a;
}

#endif

// vec3 (float) Operations

fn vec3 VEC3(f32 x, f32 y, f32 z);           /* Constructor */
fn vec3 VEC3i(i32 x, i32 y, i32 z);          /* Constructor from integers */
fn vec3 Vec3Scale(f32 scalar, vec3 vector); /* Scalar Multiplication */
fn vec3 Vec3Sum(vec3 a, vec3 b);            /* Inner Product */
fn vec3 Vec3Diff(vec3 a, vec3 b);           /* Substraction */
fn vec3 Vec3Clamp01(vec3 v);                /* Clamp Vector between 0 and 1 */
fn vec3 Vec3Hadamard(vec3 a, vec3 b);       /* Hadamard Product */
fn f32 Vec3Inner(vec3 a, vec3 b);           /* Inner Product */
fn f32 Vec3LenSq(vec3 v);                   /* Get the Length Squared */
fn f32 Vec3Len(vec3 v);                     /* Get the Length */
fn vec3 Vec3Normalize(vec3 v);              /* Normalize Vector */

#if defined(__cplusplus)
fn vec3 VEC3(i32 x, i32 y, i32 z)
{
    return VEC3i(x, y, z);
}

inline vec3 operator*(f32 scalar, vec3 vector)
{
    return Vec3Scale(scalar, vector);
}

inline vec3 operator*(vec3 vector, f32 scalar)
{
    return Vec3Scale(scalar, vector);
}

inline vec3 operator/(vec3 vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    return Vec3Scale(1 / scalar, vector);
}
inline vec3 operator/(f32 scalar, vec3 vector)
{
    AssertAlways(scalar != 0);
    return Vec3Scale(1 / scalar, vector);
}

inline vec3 &operator*=(vec3 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline vec3 &operator/=(vec3 &vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline vec3 operator+(vec3 a, vec3 b)
{
    return Vec3Sum(a, b);
}

inline vec3 &operator+=(vec3 &a, vec3 b)
{
    a = a + b;
    return a;
}

inline vec3 operator-(vec3 a, vec3 b)
{
    return Vec3Diff(a, b);
}

inline vec3 &operator-=(vec3 &a, vec3 b)
{
    a = a - b;
    return a;
}

#endif

// Vector 4D (float) operations

fn vec4 VEC4(f32 r, f32 g, f32 b, f32 a);    /* Constructor */
fn vec4 VEC4i(i32 r, i32 g, i32 b, i32 a);   /* Constructor from integers */
fn vec4 VEC4u(u32 r, u32 g, u32 b, u32 a);   /* Constructor from integers */
fn vec4 Vec4Scale(f32 scalar, vec4 vector); /* Scalar Multiplication */
fn vec4 Vec4Sum(vec4 a, vec4 b);            /* Inner Product */
fn vec4 Vec4Diff(vec4 a, vec4 b);           /* Substraction */
fn vec4 Vec4Clamp01(vec4 v);                /* Clamp Vector between 0 and 1 */
fn vec4 Vec4Hadamard(vec4 a, vec4 b);       /* Hadamard Product */
fn f32 Vec4Inner(vec4 a, vec4 b);           /* Inner Product */
fn f32 Vec4LenSq(vec4 v);                   /* Get the Length Squared */
fn f32 Vec4Len(vec4 v);                     /* Get the Length */
fn vec4 Vec4Normalize(vec4 v);              /* Normalize Vector */

#if defined(__cplusplus)
fn vec4 VEC4(i32 r, i32 g, i32 b, i32 a)
{
    return VEC4i(r, g, b, a);
}

fn vec4 VEC4(u32 r, u32 g, u32 b, u32 a)
{
    return VEC4u(r, g, b, a);
}

inline vec4 operator*(f32 scalar, vec4 vector)
{
    return Vec4Scale(scalar, vector);
}

inline vec4 operator*(vec4 vector, f32 scalar)
{
    return Vec4Scale(scalar, vector);
}

inline vec4 operator/(vec4 vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    return Vec4Scale(1 / scalar, vector);
}
inline vec4 operator/(f32 scalar, vec4 vector)
{
    AssertAlways(scalar != 0);
    return Vec4Scale(1 / scalar, vector);
}

inline vec4 &operator*=(vec4 &vector, f32 scalar)
{
    vector = vector * scalar;
    return vector;
}

inline vec4 &operator/=(vec4 &vector, f32 scalar)
{
    AssertAlways(scalar != 0);
    vector = vector / scalar;
    return vector;
}

inline vec4 operator+(vec4 a, vec4 b)
{
    return Vec4Sum(a, b);
}

inline vec4 &operator+=(vec4 &a, vec4 b)
{
    a = a + b;
    return a;
}

inline vec4 operator-(vec4 a, vec4 b)
{
    return Vec4Diff(a, b);
}

inline vec4 &operator-=(vec4 &a, vec4 b)
{
    a = a - b;
    return a;
}

#endif

// Rectangle Operations

fn rect2 RECT2(vec2 min, vec2 max); /* Constructor from a pair of vec2 */
fn rect2 RECT2C(f32 min_x, f32 min_y, f32 max_x, f32 max_y); /* Constructor */
fn rect2 Rect2FromCenterHDim(
    vec2 center, vec2 hdim); /* Constructor from a center and half the dim */
fn rect2 Rect2FromCenterDim(
    vec2 center, vec2 dim); /* Constructor from a center and a dim */
fn rect2 Rect2FromMinDim(vec2 min,
                          vec2 dim); /* Constructor from a min and a dim */
fn vec2 Rect2GetCenter(rect2 r);
fn rect2 Rect2AddRadius(rect2 r,
                         vec2 radius); /* Add a raius to the rectangle */
fn b32 Rect2IsInRect(rect2 r,
                      vec2 test); /* Test if a point is in the rectangle */
fn vec2 Rect2GetBarycentric(rect2 r, vec2 p); /*TODO*/
fn b32 Rect2Intersects(rect2 a, rect2 b);

// Recntangle 3D Operations
fn rect3 RECT3(vec3 min, vec3 max);
fn rect3 RECT3C(f32 min_x, f32 min_y, f32 min_z, f32 max_x, f32 max_y,
                f32 max_z); /* Constructor */
fn rect3 Rect3FromCenterHDim(vec3 center, vec3 hdim);
fn rect3 Rect3FromCenterDim(vec3 center, vec3 dim);
fn rect3 Rect3FromMinDim(vec3 min, vec3 dim);
fn vec3 Rect3GetCenter(rect3 r);
fn rect3 Rect3AddRadius(rect3 r, vec3 radius);
fn b32 Rect3IsInRect(rect3 r,
                      vec3 test); /* Test if a point is in the rectangle */
fn vec3 Rect3GetBarycentric(rect3 r, vec3 p); /*TODO*/
fn b32 Rect3Intersects(rect3 a, rect3 b);
fn rect2 Rect3ToRect2XY(rect3 r);

// TODO: Matrix Operations
fn mat3 MAT3(f32 diagonal);
fn mat3 Mat3Mul(mat3 a, mat3 b);

// fn mat3 make_translate_3x3f32(Vec2F32 delta);
// fn mat3 make_Scale_3x3f32(Vec2F32 scale);

// fn mat4 MAT4(f32 diagonal);
// fn mat4 Mat4mul(mat4 a, mat4 b);
// fn mat4 make_translate_4x4f32(Vec3F32 delta);
// fn mat4 make_Scale_4x4f32(Vec3F32 scale);
// fn mat4 make_perspective_4x4f32(F32 fov, F32 aspect_ratio, F32 near_z, F32
// far_z); fn mat4 make_orthographic_4x4f32(F32 left, F32 right, F32 bottom, F32
// top, F32 near_z, F32 far_z); fn mat4 make_look_at_4x4f32(Vec3F32 eye, Vec3F32
// center, Vec3F32 up); fn mat4 make_rotate_4x4f32(Vec3F32 axis, F32 turns); fn
// mat4 scale_4x4f32(Mat4x4F32 m, F32 scale); fn mat4 inverse_4x4f32(Mat4x4F32
// m); fn mat4 derotate_4x4f32(Mat4x4F32 mat); fn mat4
// transpose_4x4f32(Mat4x4F32 mat);

// Bitwise functions
fn u32 RotateLeft(u32 value, i32 amount);
fn u32 RotateRight(u32 value, i32 amount);

// Math functions
//
fn f32 Abs_f32(f32 value);
fn f64 Abs_f64(f64 x);
#define Abs(V) Abs_f32((V)

fn f32 Sign_f32(f32 x);
fn f64 Sign_f64(f64 x);
#define Sign(V) Sign_f32(V)

fn f32 Sqrt_f32(f32 x);
fn f64 Sqrt_f64(f64 x);
#define Sqrt(V) Sqrt_f32((V))

fn f32 Sin_f32(f32 x);
fn f64 Sin_f64(f64 x);
#define Sin(V) Sin_f32((V))

fn f32 Cos_f32(f32 x);
fn f64 Cos_f64(f64 x);
#define Cos(V) Cos_f32((V)

fn f32 Tan_f32(f32 x);
fn f64 Tan_f64(f64 x);
#define Tan(V) Tan_f32((V))

fn f32 Atan_f32(f32 x);
fn f32 Atan2_f32(f32 x, f32 y);
fn f64 Atan_f64(f64 x);
#define Atan(V) Atan_f32((V))
#define Atan2(V) Atan2_f32((V))

fn f32 Ln_f32(f32 x);
fn f64 Ln_f64(f64 x);
#define Ln(V) Ln_f32((V))

fn f32 Pow_f32(f32 base, f32 x);
fn f64 Pow_f64(f64 base, f64 x);
#define Pow(V) Pow_f32((V))

fn f32 Lerp_f32(f32 a, f32 b, f32 t);
fn f64 Lerp_f64(f64 a, f64 b, f64 t);
fn f32 Lerp_frange(frange r, f32 t);
#define Lerp(A, B, T) Lerp_f32((A), (B), (T))

fn f32 Unlerp_f32(f32 a, f32 b, f32 x);
fn f64 Unlerp_f64(f64 a, f64 b, f64 x);
fn f32 Unlerp_frange(frange r, f32 x);
#define Unlerp(A, B, X) Unlerp_f32((A), (B), (X))

// TODO: Create f64 versions if needed

fn f32 Trun_f32(f32 x);
#define Trun(X) Trun_f32((X))

fn f32 Floor_f32(f32 x);
#define Floor(X) Floor_f32((X))

fn f32 Ceil_f32(f32 x);
#define Ceil(X) Ceil_f32((X))

fn f32 Mod_f32(f32 x, f32 m);
#define Mod(X, M) Mod_f32((X), (M))

#endif // BASE_MATH_H
