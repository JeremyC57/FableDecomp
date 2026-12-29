// Leaf: ?GetSizeofClass@CSpecialAbilitiesBerserkDef@@UAEKXZ
// Size mode: 0x004573DB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesBerserkDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesBerserkDef::GetSizeofClass()
{
    return 0x188;
}
// Flatten route (flatten_pilot v4, NF324): CSpecialAbilitiesBerserkDef_GetSizeofClass -> CSpecialAbilitiesBerserkDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
