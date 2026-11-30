// Leaf: ?PeekName@CEngineVSConstantLayoutParticles@@UBE?AVCCharString@@XZ
// CEngineVSConstantLayoutParticles::PeekName  @ 0x00bdb040
// Retail:
//   push esi
//   mov  esi,[esp+8]        ; hidden return-buffer ptr (this shifted by push)
//   push -1
//   push 0x12a7cd0          ; const char* literal
//   mov  ecx,esi
//   call CCharString::CCharString(const char*,long)   @ 0x99ebf0
//   mov  eax,esi            ; return the buffer
//   pop  esi
//   ret  4
//
// i.e.  CCharString PeekName() { return CCharString("...", -1); }
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CEngineVSConstantLayoutParticles.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTPARTICLES); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?PeekName@CEngineVSConstantLayoutParticles@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTPARTICLES
#include "fable_string.h"
#include "engine/CEngineVSConstantLayoutParticles.h"

CCharString CEngineVSConstantLayoutParticles::PeekName() const
{
    return CCharString("LayoutParticles", -1);
}
