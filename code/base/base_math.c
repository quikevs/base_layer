// vec2 operations

fn inline f32 SafeRatio(f32 num, f32 denom, f32 n)
{
    f32 result = n;

    if (denom != 0.0f)
    {
        result = num / denom;
    }
    return result;
}

fn inline f32 SafeRatio0(f32 num, f32 denom)
{
    f32 result = SafeRatio(num, denom, 0.0f);
    return result;
}

fn inline f32 SafeRatio1(f32 num, f32 denom)
{
    f32 result = SafeRatio(num, denom, 1.0f);
    return result;
}
fn inline vec2 VEC2(f32 x, f32 y)
{
    vec2 result = {x, y};
    return result;
}
fn inline vec2 VEC2i(i32 x, i32 y)
{
    vec2 result = {(f32)x, (f32)y};
    return result;
}
fn inline vec2 Vec2from_scalar(f32 scalar)
{
    vec2 result = VEC2(scalar, scalar);
    return result;
}
fn inline vec2 Vec2Zero()
{
    vec2 result = VEC2(0, 0);
    return result;
}
fn inline vec2 Vec2One()
{
    vec2 result = VEC2(1, 1);
    return result;
}
fn inline vec2 Vec2Up()
{
    vec2 result = VEC2(0, 1);
    return result;
}
fn inline vec2 Vec2Down()
{
    vec2 result = VEC2(0, -1);
    return result;
}
fn inline vec2 Vec2Left()
{
    vec2 result = VEC2(-1, 0);
    return result;
}
fn inline vec2 Vec2Right()
{
    vec2 result = VEC2(1, 0);
    return result;
}
fn inline vec2 Vec2Scale(f32 scalar, vec2 vector)
{
    vec2 result = {vector.x * scalar, vector.y * scalar};
    return result;
}
fn inline vec2 Vec2Sum(vec2 a, vec2 b)
{
    vec2 result = {a.x + b.x, a.y + b.y};
    return result;
}
fn inline vec2 Vec2Diff(vec2 a, vec2 b)
{
    vec2 result = {a.x - b.x, a.y - b.y};
    return result;
}
fn inline vec2 Vec2Perp(vec2 v)
{
    vec2 result = {-v.y, v.x};
    return result;
}
fn inline vec2 Vec2Clamp01(vec2 v)
{
    vec2 result = {Clamp01(v.x), Clamp01(v.y)};
    return result;
}
fn inline vec2 Vec2Hadamard(vec2 a, vec2 b)
{
    vec2 result = {a.x * b.x, a.y * b.y};
    return result;
}
fn inline f32 Vec2Inner(vec2 a, vec2 b)
{
    f32 result = a.x * b.x + a.y * b.y;
    return result;
}
fn inline f32 Vec2LenSq(vec2 v)
{
    f32 result = Vec2Inner(v, v);
    return result;
}
fn inline f32 Vec2Len(vec2 v)
{
    f32 result = Sqrt_f32(Vec2Inner(v, v));
    return result;
}
fn inline vec2 Vec2Normalize(vec2 v)
{
    vec2 result = Vec2Scale(1 / Vec2Len(v), v);
    return result;
}

// vec3 operations

fn inline vec3 VEC3(f32 x, f32 y, f32 z)
{
    vec3 result = {x, y, z};
    return result;
}
fn inline vec3 VEC3i(i32 x, i32 y, i32 z)
{
    vec3 result = {(f32)x, (f32)y, (f32)z};
    return result;
}
fn inline vec3 Vec3Scale(f32 scalar, vec3 vector)
{
    vec3 result = {vector.x * scalar, vector.y * scalar, vector.z * scalar};
    return result;
}
fn inline vec3 Vec3Sum(vec3 a, vec3 b)
{
    vec3 result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}
fn inline vec3 Vec3Diff(vec3 a, vec3 b)
{
    vec3 result = {a.x - b.x, a.y - b.y, a.z - b.z};
    return result;
}
fn inline vec3 Vec3Clamp01(vec3 v)
{
    vec3 result = {Clamp01(v.x), Clamp01(v.y), Clamp01(v.z)};
    return result;
}
fn inline vec3 Vec3Hadamard(vec3 a, vec3 b)
{
    vec3 result = {a.x * b.x, a.y * b.y, a.z * b.z};
    return result;
}
fn inline f32 Vec3Inner(vec3 a, vec3 b)
{
    f32 result = a.x * b.x + a.y * b.y + a.z * b.z;
    return result;
}
fn inline f32 Vec3LenSq(vec3 v)
{
    f32 result = Vec3Inner(v, v);
    return result;
}
fn inline f32 Vec3Len(vec3 v)
{
    f32 result = Sqrt_f32(Vec3Inner(v, v));
    return result;
}
fn inline vec3 Vec3Normalize(vec3 v)
{
    vec3 result = Vec3Scale(1 / Vec3Len(v), v);
    return result;
}

// vec4 operations

fn inline vec4 VEC4(f32 r, f32 g, f32 b, f32 a)
{
    vec4 result = {r, g, b, a};
    return result;
}
fn inline vec4 VEC4i(i32 r, i32 g, i32 b, i32 a)
{
    vec4 result = {(f32)r, (f32)g, (f32)b, (f32)a};
    return result;
}
fn inline vec4 VEC4u(u32 r, u32 g, u32 b, u32 a)
{
    vec4 result = {(f32)r, (f32)g, (f32)b, (f32)a};
    return result;
}
fn inline vec4 Vec4Scale(f32 scalar, vec4 vector)
{
    vec4 result = {vector.r * scalar, vector.g * scalar, vector.b * scalar,
                   vector.a * scalar};
    return result;
}
fn inline vec4 Vec4Sum(vec4 a, vec4 b)
{
    vec4 result = {a.r + b.r, a.g + b.g, a.b + b.b, a.a + b.a};
    return result;
}
fn inline vec4 Vec4Diff(vec4 a, vec4 b)
{
    vec4 result = {a.r - b.r, a.g - b.g, a.b - b.b, a.a - b.a};
    return result;
}
fn inline vec4 Vec4Clamp01(vec4 v)
{
    vec4 result = {Clamp01(v.r), Clamp01(v.g), Clamp01(v.b), Clamp01(v.a)};
    return result;
}
fn inline vec4 Vec4Hadamard(vec4 a, vec4 b)
{
    vec4 result = {a.r * b.r, a.g * b.g, a.b * b.b, a.a * b.a};
    return result;
}
fn inline f32 Vec4Inner(vec4 a, vec4 b)
{
    f32 result = a.r * b.r + a.g * b.g + a.b * b.b + a.a * b.a;
    return result;
}
fn inline f32 Vec4LenSq(vec4 v)
{
    f32 result = Vec4Inner(v, v);
    return result;
}
fn inline f32 Vec4Len(vec4 v)
{
    f32 result = Sqrt_f32(Vec4Inner(v, v));
    return result;
}
fn inline vec4 Vec4Normalize(vec4 v)
{
    vec4 result = Vec4Scale(1 / Vec4Len(v), v);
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

fn inline rect2 RECT2(vec2 min, vec2 max)
{
    return RECT2C(min.x, min.y, max.x, max.y);
}
fn inline rect2 Rect2FromCenterHDim(vec2 center, vec2 hdim)
{
    return RECT2(Vec2Diff(center, hdim), Vec2Sum(center, hdim));
}
fn inline rect2 Rect2FromCenterDim(vec2 center, vec2 dim)
{
    return Rect2FromCenterHDim(center, Vec2Scale(0.5, dim));
}
fn inline rect2 Rect2FromMinDim(vec2 min, vec2 dim)
{
    return RECT2(min, Vec2Sum(min, dim));
}

fn inline vec2 Rect2GetCenter(rect2 r)
{
    return Vec2Scale(0.5, Vec2Sum(r.min, r.max));
}

fn inline rect2 Rect2AddRadius(rect2 r, vec2 radius)
{
    rect2 result;
    result.min = Vec2Diff(r.min, radius);
    result.max = Vec2Sum(r.max, radius);
    return result;
}

fn inline b32 Rect2IsInRect(rect2 r, vec2 test)
{
    b32 result = ((test.x >= r.min.x) && (test.y >= r.min.y) &&
                  (test.x < r.max.x) && (test.y < r.max.y));
    return result;
}

fn inline vec2 Rect2GetBarycentric(rect2 r, vec2 p)
{
    vec2 result;
    result.x = SafeRatio0(p.x - r.min.x, r.max.x - r.min.x);
    result.y = SafeRatio0(p.y - r.min.y, r.max.y - r.min.y);

    return result;
}

fn b32 Rect2Intersects(rect2 a, rect2 b)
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

fn inline rect3 RECT3(vec3 min, vec3 max)
{
    rect3 result = RECT3C(min.x, min.y, min.z, max.x, max.y, max.z);
    return result;
}

fn inline rect3 Rect3FromCenterHDim(vec3 center, vec3 hdim)
{
    return RECT3(Vec3Diff(center, hdim), Vec3Sum(center, hdim));
}
fn inline rect3 Rect3FromCenterDim(vec3 center, vec3 dim)
{
    return Rect3FromCenterHDim(center, Vec3Scale(0.5, dim));
}
fn inline rect3 Rect3FromMinDim(vec3 min, vec3 dim)
{
    return RECT3(min, Vec3Sum(min, dim));
}

fn inline vec3 Rect3GetCenter(rect3 r)
{
    return Vec3Scale(0.5, Vec3Sum(r.min, r.max));
}

fn inline rect3 Rect3AddRadius(rect3 r, vec3 radius)
{
    rect3 result;
    result.min = Vec3Diff(r.min, radius);
    result.max = Vec3Sum(r.max, radius);
    return result;
}

fn inline b32 Rect3IsInRect(rect3 r, vec3 test)
{
    b32 result =
        ((test.x >= r.min.x) && (test.y >= r.min.y) && (test.z >= r.min.z) &&
         (test.x < r.max.x) && (test.y < r.max.y) && (test.z < r.max.z));
    return result;
}

fn inline vec3 Rect3GetBarycentric(rect3 r, vec3 p)
{
    vec3 result;
    result.x = SafeRatio0(p.x - r.min.x, r.max.x - r.min.x);
    result.y = SafeRatio0(p.y - r.min.y, r.max.y - r.min.y);
    result.z = SafeRatio0(p.z - r.min.z, r.max.z - r.min.z);

    return result;
}

fn inline b32 Rect3Intersects(rect3 a, rect3 b)
{
    b32 result = !((b.max.x <= a.min.x) || (b.min.x >= a.max.x) ||
                   (b.max.y <= a.min.y) || (b.min.y >= a.max.y) ||
                   (b.max.z <= a.min.z) || (b.min.z >= a.max.z));
    return (result);
}

fn inline rect2 Rect3ToRect2XY(rect3 r)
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

fn inline mat3 mat3_Mul(mat3 a, mat3 b)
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
fn inline u32 RotateLeft(u32 value, i32 amount)
{
#if INTRINSICS_MICROSOFT
    u32 result = _rotl(value, amount);
#else
    amount &= 31;
    u32 result = ((value << amount) | (value >> (32 - amount)));
#endif

    return result;
}

fn inline u32 RotateRight(u32 value, i32 amount)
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

fn f32 Abs_f32(f32 value)
{
    union {
        f32 f;
        u32 u;
    } r;
    r.f = value;
    r.u &= 0x7fffffff;
    return r.f;
}

fn f64 Abs_f64(f64 x)
{
    union {
        f64 f;
        u64 u;
    } r;
    r.f = x;
    r.u &= 0x7fffffffffffffff;
    return r.f;
}
fn f32 Sign_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } r;
    r.f = x;
    f32 result = (r.u & 0x80000000) ? -1.f : 1.f;
    return result;
}

fn f64 Sign_f64(f64 x)
{
    union {
        f64 f;
        u64 u;
    } r;
    r.f = x;
    f64 result = (r.u & 0x8000000000000000) ? -1. : 1.;
    return result;
}

fn inline f32 Sqrt_f32(f32 x)
{
    return (sqrtf(x));
}

fn inline f64 Sqrt_f64(f64 x)
{
    return (sqrt(x));
}
fn inline f32 Sin_f32(f32 x)
{
    return (sinf(x));
}

fn inline f64 Sin_f64(f64 x)
{
    return (sin(x));
}
fn inline f32 Cos_f32(f32 x)
{
    return (cosf(x));
}

fn inline f64 Cos_f64(f64 x)
{
    return (cos(x));
}
fn inline f32 Tan_f32(f32 x)
{
    return (tanf(x));
}

fn inline f64 Tan_f64(f64 x)
{
    return (tan(x));
}
fn inline f32 Atan_f32(f32 x)
{
    return (atanf(x));
}

fn inline f32 Atan2_f32(f32 x, f32 y)
{
    return (atan2f(y, x));
}

fn inline f64 Atan_f64(f64 x)
{
    return (atan(x));
}

fn inline f32 Ln_f32(f32 x)
{
    return (logf(x));
}

fn inline f64 Ln_f64(f64 x)
{
    return (log(x));
}

fn inline f32 Pow_f32(f32 base, f32 x)
{
    return (powf(base, x));
}

fn inline f64 Pow_f64(f64 base, f64 x)
{
    return (pow(base, x));
}

fn inline f32 Lerp_f32(f32 a, f32 b, f32 t)
{
    f32 x = a + (b - a) * t;
    return x;
}

fn inline f32 Lerp_frange(frange r, f32 t)
{
    f32 x = r.start + (r.end - r.start) * t;
    return x;
}

fn inline f64 Lerp_f64(f64 a, f64 b, f64 t)
{
    f64 x = a + (b - a) * t;
    return x;
}

fn inline f32 Unlerp_f32(f32 a, f32 b, f32 x)
{
    f32 t = 0.0f;
    if (a != b)
    {
        t = (x - a) / (b - a);
    }
    return t;
}

fn inline f32 Unlerp_frange(frange r, f32 x)
{
    f32 t = 0.0f;
    if (r.start != r.end)
    {
        t = (x - r.start) / (r.end - r.start);
    }
    return t;
}

fn inline f64 Unlerp_f64(f64 a, f64 b, f64 x)
{
    f64 t = 0.0;
    if (a != b)
    {
        t = (x - a) / (b - a);
    }
    return t;
}

fn inline f32 Trun_f32(f32 x)
{
    return ((f32)(i32)x);
}

fn inline f32 Floor_f32(f32 x)
{
    f32 r = Trun_f32(x);
    if (r > x)
    {
        r -= 1.f;
    }
    return (r);
}

fn inline f32 Ceil_f32(f32 x)
{
    f32 r = Trun_f32(x);
    if (r < x)
    {
        r += 1.f;
    }
    return (r);
}

fn inline f32 Mod_f32(f32 x, f32 m)
{
    Assert(m > 0.f);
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
