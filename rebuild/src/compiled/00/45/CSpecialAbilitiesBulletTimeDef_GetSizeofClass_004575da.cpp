// Leaf: ?GetSizeofClass@CSpecialAbilitiesBulletTimeDef@@UAEKXZ
// Size mode: 0x004575DA is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesBulletTimeDef { public: char pad[0x188];
    public: virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesBulletTimeDef::GetSizeofClass()
{
    const CSpecialAbilitiesBulletTimeDef* self = this;
    (void)self;
    return 0x18c;
}