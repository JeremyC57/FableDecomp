// Leaf: ?GetSizeofClass@CHeroAbilityDef@@UAEKXZ
// Size mode: 0x00456087 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CHeroAbilityDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CHeroAbilityDef::GetSizeofClass()
{
    return 0x9c;
}
// Flatten route (flatten_pilot v4, NF324): CHeroAbilityDef_GetSizeofClass -> CHeroAbilityDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
