// CWideString::Sizeof @ 0099b2a0
// Leaf: ?Sizeof@CWideString@@QBEKXZ
struct WVec { long begin; long end; };
class CWideString { public: WVec* vec; unsigned long Sizeof() const; };

unsigned long CWideString::Sizeof() const
{
    WVec* v = vec;
    unsigned long r = 4;
    if (v != 0)
        r = (unsigned long)((((v->end - v->begin) >> 1)) * 2 + 4);
    return r;
}