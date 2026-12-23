// CDefClassInit::CDefClassInit(const CCharString& name, CDefClassBase* (__fastcall* allocFunc)()) -- a definition class's registration record (name and allocator)
// Leaf: ??0CDefClassInit@@QAE@ABVCCharString@@P6IPAVCDefClassBase@@XZ@Z
// Retail: Fable.exe @ 0x0042DAE0, 26 bytes, `ret 8`, returns this. Catalog label CEnginePrimitiveOcclusionManager::GetOccludedFrames
// is wrong: Init_RegisterGameComponents (0x004EE23F) builds CCharString("CVillageDef") etc., calls this on a local with the
// def's Alloc function (e.g. 0x004E213B), and hands the result to CDefinitionManager::AddDefClass 0x009B0AC0
// (?AddDefClass@CDefinitionManager@@QAEXABVCDefClassInit@@@Z). Callee: CCharString copy constructor 0x0099EC30.
// Form: the inline constructor of engine/CDefClassInit.h (Ego_r.pdb: Name +0, AllocFunc +4); 0x004EE23F expands it at its first uses.
#define FABLE_RETAIL_CCHARSTRING
#include <new>
#include "engine/CDefClassInit.h"

namespace {
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
__declspec(noinline) void EmitDefClassInit(void* p, const CCharString& name, CDefClassInit::TAllocFunc allocFunc) { ::new (p) CDefClassInit(name, allocFunc); }
}
