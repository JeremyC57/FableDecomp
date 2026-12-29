// Leaf: ?GetSizeofClass@CRegionDef@@UAEKXZ
// Size mode: 0x004564E5 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CRegionDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CRegionDef::GetSizeofClass()
{
    return 0xc4;
}
// Flatten route (flatten_pilot v4, NF324): CRegionDef_GetSizeofClass -> CRegionDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
