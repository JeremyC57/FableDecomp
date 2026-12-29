// Leaf: ?GetSizeofClass@CSpecialAbilitiesAssassinRushDef@@UAEKXZ
// Size mode: 0x00457095 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
typedef unsigned long ulong;

class CSpecialAbilitiesAssassinRushDef { public: virtual unsigned long GetSizeofClass(); };
unsigned long CSpecialAbilitiesAssassinRushDef::GetSizeofClass()
{
    const void* self = (void*)this;
    (void)self;
    return 0x8c;
}