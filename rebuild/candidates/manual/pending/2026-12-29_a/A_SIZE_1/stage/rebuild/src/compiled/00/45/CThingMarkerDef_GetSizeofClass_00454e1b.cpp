// Leaf: ?GetSizeofClass@CThingMarkerDef@@UAEKXZ
// Size mode: 0x00454E1B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CThingMarkerDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CThingMarkerDef::GetSizeofClass()
{
    return 0x88;
}
// Flatten route (flatten_pilot v4, NF324): CThingMarkerDef_GetSizeofClass -> CThingMarkerDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
