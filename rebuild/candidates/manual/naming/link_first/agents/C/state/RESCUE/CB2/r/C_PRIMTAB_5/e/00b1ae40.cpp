// NParticleEngine::CPSCLight::GetGUIName() const @ 0x00B1AE40 -- returns the component's editor name "Light" as a CCharString by value
// Leaf: ?GetGUIName@CPSCLight@NParticleEngine@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1AE40, 25 bytes.
// Identity: slot 6 of the class table 0x012A0624, which RTTI gives to NParticleEngine::CPSCLight; Ego_r.pdb and FableWin.pdb name the slot.
//   Was a method of a local class global_Methods, GetName_Light.
// Body: the literal "Light" and the length -1 (strlen) go to CCharString::CCharString(const char*, long) 0x0099EBF0 on the hidden return slot; `this` is unused.
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPSCLIGHT_CTOR
#include "engine/CPSCLight.h"

CCharString NParticleEngine::CPSCLight::GetGUIName() const
{
    return CCharString("Light", -1);
}
