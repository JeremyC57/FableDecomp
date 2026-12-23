// CCountedPointer::Reset(T* data) -- (CCountedPointer<NParticleEngine::CPSCBase>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCPSCBase@NParticleEngine@@@@QAEXPAVCPSCBase@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF6010, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00AF5CD0.
// Names (agentNF27, 2026-11-12, FAM10 NAME_FIXES; was CCountedPointer_00af5cd0::Reset, a stand-in with a local count-block model): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCPSCBase@NParticleEngine@@@@QAEXPAVCPSCBase@NParticleEngine@@@Z; the body stores CCountedPointer<NParticleEngine::CPSCBase>::DeleteData 0x00AF5CD0 (FAM10, row MATCH) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset: ReleaseData expanded (its trailing Data store is dead), Data = data, then the count block
//   for a non-null data re-reads Data through `this`; a failed new leaves Info 0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (NParticleEngine::CPSCBase 0x00AF5CD0): only declared here
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (NParticleEngine::CPSCBase 0x00AF5E10)
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CPSCBase; }
template void CCountedPointer<NParticleEngine::CPSCBase>::Reset(NParticleEngine::CPSCBase*);
