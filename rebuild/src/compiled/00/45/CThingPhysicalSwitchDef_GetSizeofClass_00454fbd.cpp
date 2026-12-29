// Leaf: ?GetSizeofClass@CThingPhysicalSwitchDef@@UAEKXZ
// Size mode: 0x00454FBD is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CThingPhysicalSwitchDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CThingPhysicalSwitchDef::GetSizeofClass()
{
    return 0x94;
}
// Flatten route (flatten_pilot v4, NF324): CThingPhysicalSwitchDef_GetSizeofClass -> CThingPhysicalSwitchDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
