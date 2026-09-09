// Range Constructors

fn inline Srange32 SRANGE32(i32 start, i32 end)
{
    Srange32 result = {start, end};
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}
fn inline Range32 RANGE32(u32 start, u32 end)
{
    Range32 result = {start, end};
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}
fn inline Srange64 SRANGE64(i64 start, i64 end)
{
    Srange64 result;
    result.start = start;
    result.end = end;
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}
fn inline Range64 RANGE64(u64 start, u64 end)
{
    Range64 result;
    result.start = start;
    result.end = end;
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}
fn inline Frange32 FRANGE32(f32 start, f32 end)
{
    Frange32 result;
    result.start = start;
    result.end = end;
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}
fn inline Frange64 FRANGE64(f64 start, f64 end)
{
    Frange64 result;
    result.start = start;
    result.end = end;
    if (end < start)
    {
        result.start = end;
        result.end = start;
    }
    return result;
}

fn Densetime ToDensetime(Datetime *datetime)
{
    Densetime result = 0;
    u32 year_econded = (u32)((i32)datetime->year + 0x8000);
    result += year_econded;
    result *= 12;
    result += (datetime->month - 1);
    result *= 31;
    result += (datetime->day - 1);
    result *= 24;
    result += datetime->hour;
    result *= 60;
    result += datetime->min;
    result *= 61;
    result += datetime->sec;
    result *= 1000;
    result += datetime->msec;
    return result;
}

fn Datetime ToDatetime(Densetime densetime)
{
    Datetime result = {};
    result.msec = densetime % 1000;
    densetime /= 1000;
    result.sec = densetime % 61;
    densetime /= 61;
    result.min = densetime % 60;
    densetime /= 60;
    result.hour = densetime % 24;
    densetime /= 24;
    result.day = (densetime % 31) + 1;
    densetime /= 31;
    result.month = (densetime % 12) + 1;
    densetime /= 12;
    i32 year_encoded = (i32)densetime;
    result.year = (i16)(year_encoded - 0x8000);
    return result;
}

fn u16 Safecast_u16(u32 x)
{
    AssertAlways(x <= U16_MAX);
    u16 result = (u16)x;
    return result;
}

fn u32 Safecast_u32(u64 x)
{
    AssertAlways(x <= U32_MAX);
    u32 result = (u32)x;
    return result;
}
