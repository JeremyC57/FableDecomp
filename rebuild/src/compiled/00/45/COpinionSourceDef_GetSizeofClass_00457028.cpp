// Leaf: ?GetSizeofClass@COpinionSourceDef@@UAEKXZ
// Size mode: 0x00457028 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class COpinionSourceDef { public: virtual unsigned long GetSizeofClass(); };
unsigned long COpinionSourceDef::GetSizeofClass()
{
    void* self = (void*)this;
    (void)self;
    return 0xC8;
}