// Leaf: ?GetSizeofClass@CSpecialAbilitiesEnflameDef@@UAEKXZ
// Size mode: 0x00457738 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesEnflameDef { public: char pad[0xa4];
    public: virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesEnflameDef::GetSizeofClass()
{
    const CSpecialAbilitiesEnflameDef* self = this;
    (void)self;
    return 0xa8;
}