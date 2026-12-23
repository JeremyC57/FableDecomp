// NParticleEngine::CDecal::`scalar deleting destructor'(unsigned int) -- not virtual, no reference in retail
// Leaf: ??_GCDecal@NParticleEngine@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF7C80; the compiler emits it with the delete expression of CDecal::Delete 0x00AF7CA0.
// Name: PDB (one name set).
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
