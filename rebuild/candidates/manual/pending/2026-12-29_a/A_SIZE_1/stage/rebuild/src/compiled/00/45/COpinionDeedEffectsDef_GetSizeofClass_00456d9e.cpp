// Leaf: ?GetSizeofClass@COpinionDeedEffectsDef@@UAEKXZ
// Size mode: 0x00456D9E is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class COpinionDeedEffectsDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long COpinionDeedEffectsDef::GetSizeofClass()
{
    return 0x80;
}
// Flatten route (flatten_pilot v4, NF324): COpinionDeedEffectsDef_GetSizeofClass -> COpinionDeedEffectsDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
