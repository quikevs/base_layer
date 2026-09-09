OSHandle OSHandleZero()
{
    OSHandle handle = {};
    return handle;
}

b32 OSHandleMatch(OSHandle a, OSHandle b)
{
    return a.U64[0] == b.U64[0];
}
