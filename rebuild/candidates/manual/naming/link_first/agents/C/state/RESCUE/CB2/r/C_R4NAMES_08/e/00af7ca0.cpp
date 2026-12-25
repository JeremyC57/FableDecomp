// NParticleEngine::CDecal::Delete() -- the virtual that gives the decal back: `delete this`, that is the destructor 0x00AF7C10 and then the class's operator delete 0x00AF8AD0
// Leaf: ?Delete@CDecal@NParticleEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF7CA0.
#define FABLE_RETAIL_CDECAL_NO_CONTAINERS
#include "engine/CDecal.h"

namespace NParticleEngine {
void CDecal::Delete()
{
    delete this;
}
}
