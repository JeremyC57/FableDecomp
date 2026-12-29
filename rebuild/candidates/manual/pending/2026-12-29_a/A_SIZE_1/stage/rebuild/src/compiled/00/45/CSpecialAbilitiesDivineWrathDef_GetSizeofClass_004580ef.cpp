// Leaf: ?GetSizeofClass@CSpecialAbilitiesDivineWrathDef@@UAEKXZ
// Size mode: 0x004580EF is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesDivineWrathDef { public:
    public: virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesDivineWrathDef::GetSizeofClass()
{
    const CSpecialAbilitiesDivineWrathDef* self = this;
    (void)self;
    return 0xfc;
}