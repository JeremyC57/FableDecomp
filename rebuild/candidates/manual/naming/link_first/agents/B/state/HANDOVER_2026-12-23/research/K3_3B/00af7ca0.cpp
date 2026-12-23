// NParticleEngine::CDecal::Delete() -- destroy the decal and give it back to its pool
// Leaf: ?Delete@CDecal@NParticleEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF7CA0, 22 bytes; slot 0 of CDecal's class table 0x0129F4FC, no direct call.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: ~CDecal 0x00AF7C10 (not virtual), CDecal::operator delete 0x00AF8AD0 (static __fastcall).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CDECAL
#include "engine/CDecal.h"
void NParticleEngine::CDecal::Delete()
{
    delete this;
}
