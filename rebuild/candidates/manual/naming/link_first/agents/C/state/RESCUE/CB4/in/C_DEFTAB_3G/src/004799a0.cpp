// CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CEngineLocalDetailLayerDef vtable, then the two empty vectors
// Leaf: ??0CEngineLocalDetailLayerDef@@QAE@XZ
// Retail: Fable.exe @ 0x004799A0. Identity: the vtable it stores, 0x012362E4, is RTTI .?AVCEngineLocalDetailLayerDef@@ : CParentDefClassBase;
//   Ego_r.pdb / FableWin.pdb ??0CEngineLocalDetailLayerDef@@QAE@XZ; engine/CEngineLocalDetailLayerDef.h places the constructor here.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ).
// Model: the shared engine/CEngineLocalDetailLayerDef.h and engine/CParentDefClassBase.h (retail def chain).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEngineLocalDetailObjectDef.h"
#include "engine/CEngineLocalDetailLayerDef.h"

// Shape: the definition modules are compiled for size. The constructor stands on a 16-byte boundary in Fable.exe, so this row compiles it for speed (same bytes, alignment 16).
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: the class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x00477460. Never called, no code.
inline void* CopyOne(const CEngineLocalDetailLayerDef& def) { return new CEngineLocalDetailLayerDef(def); }
}
#pragma optimize("", on)
CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef()
{
}

#pragma optimize("s", on)   // the setting at the end of the unit counts for the template members and the destructor
