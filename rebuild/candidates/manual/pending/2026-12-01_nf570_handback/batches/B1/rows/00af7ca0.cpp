// Leaf: ?CDecal_Delete@@YIXPAUCDecal@@@Z
// Naming (NF570, 2026-12-01): callee-only respell to the PDB names (T1 tracker; the target self rows' Leaf) through engine/CDecal.h's
//   add-only FABLE_RETAIL_CDECAL_NO_CONTAINERS view, as the landed 0x00AF7C80 (NF451): ~CDecal 0x00AF7C10 ??1CDecal@NParticleEngine@@QAE@XZ
//   (was the made-up ?CDecal_Dtor@@YIXPAUCDecal@@@Z), a qualified destructor call; the class operator delete 0x00AF8AD0
//   ??3CDecal@NParticleEngine@@SIXPAX@Z (static __fastcall; was ?CDecal_OpDelete@@YIXPAUCDecal@@@Z). Same registers (ecx = decal).
//   The row's own spelling is unchanged: the decal stays the generated global CDecal, forward-declared (no layout is read).
#define FABLE_RETAIL_CDECAL_NO_CONTAINERS
#include "engine/CDecal.h"
struct CDecal;

void __fastcall CDecal_Delete(CDecal* decal)
{
    if (decal)
    {
        reinterpret_cast<NParticleEngine::CDecal*>(decal)->NParticleEngine::CDecal::~CDecal();
        NParticleEngine::CDecal::operator delete(decal);
    }
}
