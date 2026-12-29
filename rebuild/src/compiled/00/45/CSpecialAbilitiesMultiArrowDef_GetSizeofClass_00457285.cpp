// Leaf: ?GetSizeofClass@CSpecialAbilitiesMultiArrowDef@@UAEKXZ
// Size mode: 0x00457285 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesMultiArrowDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesMultiArrowDef::GetSizeofClass()
{
    return 0x80;
}
// Flatten route (flatten_pilot v4, NF324): CSpecialAbilitiesMultiArrowDef_GetSizeofClass -> CSpecialAbilitiesMultiArrowDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
