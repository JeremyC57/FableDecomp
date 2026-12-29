// Leaf: ?GetSizeofClass@CSpecialAbilitiesMultiStrikeDef@@UAEKXZ
// Size mode: 0x004571E8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesMultiStrikeDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesMultiStrikeDef::GetSizeofClass()
{
    return 0x9c;
}
// Flatten route (flatten_pilot v4, NF324): CSpecialAbilitiesMultiStrikeDef_GetSizeofClass -> CSpecialAbilitiesMultiStrikeDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
