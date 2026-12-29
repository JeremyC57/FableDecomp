// Leaf: ?GetSizeofClass@CThingBuildingDef@@UAEKXZ
// Size mode: 0x00454B88 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CThingBuildingDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CThingBuildingDef::GetSizeofClass()
{
    return 0xa4;
}
// Flatten route (flatten_pilot v4, NF324): CThingBuildingDef_GetSizeofClass -> CThingBuildingDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
