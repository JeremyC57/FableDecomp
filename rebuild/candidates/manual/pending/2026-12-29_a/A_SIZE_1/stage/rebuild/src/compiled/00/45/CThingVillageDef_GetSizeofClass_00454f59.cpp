// Leaf: ?GetSizeofClass@CThingVillageDef@@UAEKXZ
// Size mode: 0x00454F59 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CThingVillageDef { public:
    virtual unsigned long GetSizeofClass();
};
unsigned long CThingVillageDef::GetSizeofClass()
{
    return 0x80;
}
// Flatten route (flatten_pilot v4, NF324): CThingVillageDef_GetSizeofClass -> CThingVillageDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
