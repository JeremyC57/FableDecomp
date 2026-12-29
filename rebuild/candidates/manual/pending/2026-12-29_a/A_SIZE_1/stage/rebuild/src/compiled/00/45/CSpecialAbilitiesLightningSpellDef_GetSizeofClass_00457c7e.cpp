// Leaf: ?GetSizeofClass@CSpecialAbilitiesLightningSpellDef@@UAEKXZ
// Size mode: 0x00457C7E is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSpecialAbilitiesLightningSpellDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CSpecialAbilitiesLightningSpellDef::GetSizeofClass()
{
    return 0x128;
}
// Flatten route (flatten_pilot v4, NF324): CSpecialAbilitiesLightningSpellDef_GetSizeofClass -> CSpecialAbilitiesLightningSpellDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
