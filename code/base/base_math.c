#include "base_defines.h"
#include "base_math.h"

// v2 operations

fn inline v2 V2(f32 x, f32 y)
{
    v2 result = {x, y};
    return result;
}
fn inline v2 V2i(i32 x, i32 y)
{
    v2 result = {(f32)x, (f32)y};
    return result;
}
fn inline v2 v2_from_scalar(f32 scalar)
{
    v2 result = V2(scalar, scalar);
    return result;
}
fn inline v2 v2_zero()
{
    v2 result = V2(0, 0);
    return result;
}
fn inline v2 v2_one()
{
    v2 result = V2(1, 1);
    return result;
}
fn inline v2 v2_up()
{
    v2 result = V2(0, 1);
    return result;
}
fn inline v2 v2_down()
{
    v2 result = V2(0, -1);
    return result;
}
fn inline v2 v2_left()
{
    v2 result = V2(-1, 0);
    return result;
}
fn inline v2 v2_right()
{
    v2 result = V2(1, 0);
    return result;
}
fn inline v2 v2_scale(f32 scalar, v2 vector)
{
    v2 result = {vector.x * scalar, vector.y * scalar};
    return result;
}
fn inline v2 v2_sum(v2 a, v2 b)
{
    v2 result = {a.x + b.x, a.y + b.y};
    return result;
}
fn inline v2 v2_diff(v2 a, v2 b)
{
    v2 result = {a.x - b.x, a.y - b.y};
    return result;
}
fn inline v2 v2_perp(v2 v)
{
    v2 result = {-v.y, v.x};
    return result;
}
fn inline v2 v2_clamp01(v2 v)
{
    v2 result = {clamp01(v.x), clamp01(v.y)};
    return result;
}
fn inline v2 v2_hadamard(v2 a, v2 b)
{
    v2 result = {a.x * b.x, a.y * b.y};
    return result;
}
fn inline f32 v2_inner(v2 a, v2 b)
{
    f32 result = a.x * b.x + a.y * b.y;
    return result;
}
fn inline f32 v2_lensq(v2 v)
{
    f32 result = v2_inner(v, v);
    return result;
}
fn inline f32 v2_len(v2 v)
{
    f32 result = sqrt_f32(v2_inner(v, v));
    return result;
}
fn inline v2 v2_normalize(v2 v)
{
    v2 result = v2_scale(1 / v2_len(v), v);
    return result;
}

// v3 operations

fn inline v3 V3(f32 x, f32 y, f32 z)
{
    v3 result = {x, y, z};
    return result;
}
fn inline v3 V3i(i32 x, i32 y, i32 z)
{
    v3 result = {(f32)x, (f32)y, (f32)z};
    return result;
}
fn inline v3 v3_scale(f32 scalar, v3 vector)
{
    v3 result = {vector.x * scalar, vector.y * scalar, vector.z * scalar};
    return result;
}
fn inline v3 v3_sum(v3 a, v3 b)
{
    v3 result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}
fn inline v3 v3_diff(v3 a, v3 b)
{
    v3 result = {a.x - b.x, a.y - b.y, a.z - b.z};
    return result;
}
fn inline v3 v3_clamp01(v3 v)
{
    v3 result = {clamp01(v.x), clamp01(v.y), clamp01(v.z)};
    return result;
}
fn inline v3 v3_hadamard(v3 a, v3 b)
{
    v3 result = {a.x * b.x, a.y * b.y, a.z * b.z};
    return result;
}
fn inline f32 v3_inner(v3 a, v3 b)
{
    f32 result = a.x * b.x + a.y * b.y + a.z * b.z;
    return result;
}
fn inline f32 v3_lensq(v3 v)
{
    f32 result = v3_inner(v, v);
    return result;
}
fn inline f32 v3_len(v3 v)
{
    f32 result = sqrt_f32(v3_inner(v, v));
    return result;
}
fn inline v3 v3_normalize(v3 v)
{
    v3 result = v3_scale(1 / v3_len(v), v);
    return result;
}

// v4 operations

fn inline v4 V4(f32 r, f32 g, f32 b, f32 a)
{
    v4 result = {r, g, b, a};
    return result;
}
fn inline v4 V4i(i32 r, i32 g, i32 b, i32 a)
{
    v4 result = {(f32)r, (f32)g, (f32)b, (f32)a};
    return result;
}
fn inline v4 V4u(u32 r, u32 g, u32 b, u32 a)
{
    v4 result = {(f32)r, (f32)g, (f32)b, (f32)a};
    return result;
}
fn inline v4 v4_scale(f32 scalar, v4 vector)
{
    v4 result = {vector.r * scalar, vector.g * scalar, vector.b * scalar,
                 vector.a * scalar};
    return result;
}
fn inline v4 v4_sum(v4 a, v4 b)
{
    v4 result = {a.r + b.r, a.g + b.g, a.b + b.b, a.a + b.a};
    return result;
}
fn inline v4 v4_diff(v4 a, v4 b)
{
    v4 result = {a.r - b.r, a.g - b.g, a.b - b.b};
    return result;
}
fn inline v4 v4_clamp01(v4 v)
{
    v4 result = {clamp01(v.r), clamp01(v.g), clamp01(v.b), clamp01(v.a)};
    return result;
}
fn inline v4 v4_hadamard(v4 a, v4 b)
{
    v4 result = {a.r * b.r, a.g * b.g, a.b * b.b, a.a * b.a};
    return result;
}
fn inline f32 v4_inner(v4 a, v4 b)
{
    f32 result = a.r * b.r + a.g * b.g + a.b * b.b + a.a * b.a;
    return result;
}
fn inline f32 v4_lensq(v4 v)
{
    f32 result = v4_inner(v, v);
    return result;
}
fn inline f32 v4_len(v4 v)
{
    f32 result = sqrt_f32(v4_inner(v, v));
    return result;
}
fn inline v4 v4_normalize(v4 v)
{
    v4 result = v4_scale(1 / v4_len(v), v);
    return result;
}

// rect2 operations

fn inline rect2 RECT2C(f32 x0, f32 y0, f32 x1, f32 y1)
{
    rect2 result = {{x0, y0, x1, y1}};
    if (x1 < x0)
    {
        result.x0 = x1;
        result.x1 = x0;
    }
    if (y1 < y0)
    {
        result.y0 = y1;
        result.y1 = y0;
    }
    return result;
}

fn inline rect2 RECT2(v2 min, v2 max)
{
    return RECT2C(min.x, min.y, max.x, max.y);
}
fn inline rect2 rect2_from_center_hdim(v2 center, v2 hdim)
{
    return RECT2(v2_diff(center, hdim), v2_sum(center, hdim));
}
fn inline rect2 rect2_from_center_dim(v2 center, v2 dim)
{
    return rect2_from_center_hdim(center, v2_scale(0.5, dim));
}
fn inline rect2 rect2_from_min_dim(v2 min, v2 dim)
{
    return RECT2(min, v2_sum(min, dim));
}

fn inline v2 rect2_get_center(rect2 r)
{
    return v2_scale(0.5, v2_sum(r.min, r.max));
}

fn inline rect2 rect2_add_radius(rect2 r, v2 radius)
{
    rect2 result;
    result.min = v2_diff(r.min, radius);
    result.max = v2_sum(r.max, radius);
    return result;
}

fn inline b32 rect2_is_in_rect(rect2 r, v2 test)
{
    b32 result = ((test.x >= r.min.x) && (test.y >= r.min.y) &&
                  (test.x < r.max.x) && (test.y < r.max.y));
    return result;
}

fn inline v2 rect2_get_barycentric(rect2 r, v2 p)
{
    v2 result;
    result.x = safe_ratio0(p.x - r.min.x, r.max.x - r.min.x);
    result.y = safe_ratio0(p.y - r.min.y, r.max.y - r.min.y);

    return result;
}

fn b32 rect2_intersects(rect2 a, rect2 b)
{
    b32 result = !((b.max.x <= a.min.x) || (b.min.x >= a.max.x) ||
                   (b.max.y <= a.min.y) || (b.min.y >= a.max.y));
    return (result);
}

// rect3 operations

fn inline rect3 RECT3C(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1)
{
    rect3 result = {{x0, y0, z0, x1, y1, z1}};

    if (x1 < x0)
    {
        result.x0 = x1;
        result.x1 = x0;
    }
    if (y1 < y0)
    {
        result.y0 = y1;
        result.y1 = y0;
    }
    if (z1 < z0)
    {
        result.z0 = z1;
        result.z1 = z0;
    }
    return result;
}

fn inline rect3 RECT3(v3 min, v3 max)
{
    rect3 result = RECT3C(min.x, min.y, min.z, max.x, max.y, max.z);
    return result;
}

fn inline rect3 rect3_from_center_hdim(v3 center, v3 hdim)
{
    return RECT3(v3_diff(center, hdim), v3_sum(center, hdim));
}
fn inline rect3 rect3_from_center_dim(v3 center, v3 dim)
{
    return rect3_from_center_hdim(center, v3_scale(0.5, dim));
}
fn inline rect3 rect3_from_min_dim(v3 min, v3 dim)
{
    return RECT3(min, v3_sum(min, dim));
}

fn inline v3 rect3_get_center(rect3 r)
{
    return v3_scale(0.5, v3_sum(r.min, r.max));
}

fn inline rect3 rect3_add_radius(rect3 r, v3 radius)
{
    rect3 result;
    result.min = v3_diff(r.min, radius);
    result.max = v3_sum(r.max, radius);
    return result;
}

fn inline b32 rect3_is_in_rect(rect3 r, v3 test)
{
    b32 result =
        ((test.x >= r.min.x) && (test.y >= r.min.y) && (test.z >= r.min.z) &&
         (test.x < r.max.x) && (test.y < r.max.y) && (test.z < r.max.z));
    return result;
}

fn inline v3 rect3_get_barycentric(rect3 r, v3 p)
{
    v3 result;
    result.x = safe_ratio0(p.x - r.min.x, r.max.x - r.min.x);
    result.y = safe_ratio0(p.y - r.min.y, r.max.y - r.min.y);
    result.z = safe_ratio0(p.z - r.min.z, r.max.z - r.min.z);

    return result;
}

fn inline b32 rect3_intersects(rect3 a, rect3 b)
{
    b32 result = !((b.max.x <= a.min.x) || (b.min.x >= a.max.x) ||
                   (b.max.y <= a.min.y) || (b.min.y >= a.max.y) ||
                   (b.max.z <= a.min.z) || (b.min.z >= a.max.z));
    return (result);
}

fn inline rect2 rect3_to_rect2_xy(rect3 r)
{
    rect2 result;
    result.min = r.min.xy;
    result.max = r.max.xy;
    return result;
}

// Matrix Operations
// mat3

fn inline mat3 MAT3(f32 diagonal)
{
    mat3 result = {0};
    result.m[0][0] = diagonal;
    result.m[1][1] = diagonal;
    result.m[2][2] = diagonal;
    return result;
}

fn inline mat3 mat3_mul(mat3 a, mat3 b)
{
    // TODO(maybe): Optimize
    mat3 result = {0};
    for (int j = 0; j < 3; j++)
    {
        for (int i = 0; i < 3; i++)
        {
            result.m[i][j] = (a.m[0][j] * b.m[i][0] + a.m[1][j] * b.m[i][1] +
                              a.m[2][j] * b.m[i][2]);
        }
    }
    return result;
}

// Bitwise functions
fn inline u32 rotate_left(u32 value, i32 amount)
{
#if INTRINSICS_MICROSOFT
    u32 result = _rotl(value, amount);
#else
    amount &= 31;
    u32 result = ((value << amount) | (value >> (32 - amount)));
#endif

    return result;
}

fn inline u32 rotate_right(u32 value, i32 amount)
{
#if INTRINSICS_MICROSOFT
    u32 result = _rotr(value, amount);
#else
    amount &= 31;
    u32 result = ((value >> amount) | (value << (32 - amount)));
#endif

    return result;
}

// Math functions

fn f32 abs_f32(f32 value)
{
    union {
        f32 f;
        u32 u;
    } r;
    r.f = value;
    r.u &= 0x7fffffff;
    return r.f;
}

fn f64 abs_f64(f64 x)
{
    union {
        f64 f;
        u64 u;
    } r;
    r.f = x;
    r.u &= 0x7fffffffffffffff;
    return r.f;
}
fn f32 sign_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } r;
    r.f = x;
    f32 result = (r.u & 0x80000000) ? -1.f : 1.f;
    return result;
}

fn f64 sign_f64(f64 x)
{
    union {
        f64 f;
        u64 u;
    } r;
    r.f = x;
    f64 result = (r.u & 0x8000000000000000) ? -1. : 1.;
    return result;
}

fn inline f32 sqrt_f32(f32 x)
{
    return (sqrtf(x));
}

fn inline f64 sqrt_f64(f64 x)
{
    return (sqrt(x));
}
fn inline f32 sin_f32(f32 x)
{
    return (sinf(x));
}

fn inline f64 sin_f64(f64 x)
{
    return (sin(x));
}
fn inline f32 cos_f32(f32 x)
{
    return (cosf(x));
}

fn inline f64 cos_f64(f64 x)
{
    return (cos(x));
}
fn inline f32 tan_f32(f32 x)
{
    return (tanf(x));
}

fn inline f64 tan_f64(f64 x)
{
    return (tan(x));
}
fn inline f32 atan_f32(f32 x)
{
    return (atanf(x));
}

fn inline f32 atan2_f32(f32 x, f32 y)
{
    return (atan2f(y, x));
}

fn inline f64 atan_f64(f64 x)
{
    return (atan(x));
}

fn inline f32 ln_f32(f32 x)
{
    return (logf(x));
}

fn inline f64 ln_f64(f64 x)
{
    return (log(x));
}

fn inline f32 pow_f32(f32 base, f32 x)
{
    return (powf(base, x));
}

fn inline f64 pow_f64(f64 base, f64 x)
{
    return (pow(base, x));
}

fn inline f32 lerp(f32 a, f32 b, f32 t)
{
    f32 x = a + (b - a) * t;
    return x;
}

fn inline f32 lerp_frange(frange r, f32 t)
{
    f32 x = r.start + (r.end - r.start) * t;
    return x;
}

fn inline f64 lerp_f64(f64 a, f64 b, f64 t)
{
    f64 x = a + (b - a) * t;
    return x;
}

fn inline f32 unlerp(f32 a, f32 b, f32 x)
{
    f32 t = 0.0f;
    if (a != b)
    {
        t = (x - a) / (b - a);
    }
    return t;
}

fn inline f32 unlerp_frange(frange r, f32 x)
{
    f32 t = 0.0f;
    if (r.start != r.end)
    {
        t = (x - r.start) / (r.end - r.start);
    }
    return t;
}

fn inline f64 unlerp_f64(f64 a, f64 b, f64 x)
{
    f64 t = 0.0;
    if (a != b)
    {
        t = (x - a) / (b - a);
    }
    return t;
}

fn inline f32 trun_f32(f32 x)
{
    return ((f32)(i32)x);
}

fn inline f32 floor_f32(f32 x)
{
    f32 r = trun_f32(x);
    if (r > x)
    {
        r -= 1.f;
    }
    return (r);
}

fn inline f32 ceil_f32(f32 x)
{
    f32 r = trun_f32(x);
    if (r < x)
    {
        r += 1.f;
    }
    return (r);
}

fn inline f32 mod_f32(f32 x, f32 m)
{
    assert(m > 0.f);
    //                               +   |         -
    f32 q = (x / m);        //        (x/m) |       (x/m)
    i32 q_i32 = (i32)q;     //   floor(x/m) |   ceil(x/m)
    f32 r = m * (f32)q_i32; // m*floor(x/m) | m*ceil(x/m)
    //                        <= x       |   >= x
    f32 d = x - r;
    if (d < 0)
    {
        d += m;
    }
    return (d);
}

fn inline f32 safe_ratio_n(f32 num, f32 denom, f32 n)
{
    f32 result = n;

    if (denom != 0.0f)
    {
        result = num / denom;
    }
    return result;
}

fn inline f32 safe_ratio0(f32 num, f32 denom)
{
    f32 result = safe_ratio_n(num, denom, 0.0f);
    return result;
}

fn inline f32 safe_ratio1(f32 num, f32 denom)
{
    f32 result = safe_ratio_n(num, denom, 1.0f);
    return result;
}
