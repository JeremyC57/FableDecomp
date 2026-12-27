// std::for_each over a range of CIntelligentPointer<CThing> with CKillParticle -- kills each thing that is still there (STLport 4.6 _algo.h)
// Leaf: ??$for_each@PAV?$CIntelligentPointer@VCThing@@@@VCKillParticle@@@std@@YI?AVCKillParticle@@PAV?$CIntelligentPointer@VCThing@@@@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8760, 58 bytes, `ret 8`: the result pointer in ecx, the range in edx and on the stack.
// Calls at 0x007F8877 (DetachParticles 0x007F8860), 0x007F8B2A (AttachParticles 0x007F8890) and 0x007F8B84 (HandleMessage 0x007F8B60).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80.
// Name: no PDB lists this STLport 4.6 instance, because the PDB builds use another STL; FableWin.pdb and Ego_d.pdb list for_each with the same function object over the iterator of that STL.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "engine/CKillParticle.h"
#include "stlport/fable_algorithm.h"

template CKillParticle FABLE_FASTCALL std::for_each(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CKillParticle);
