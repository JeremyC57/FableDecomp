// CVolume::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129C840), the volume released (0x00A67460 with 1), then CBaseClass::~CBaseClass (0x0099A2E0) and free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FCD10, length 48 bytes.
// Leaf: ??_GCVolume@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x0129C840) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
// Header port (HP5, 2026-11-29; RHP4-4): the local CVolume model is replaced by engine/CVolume.h (FABLE_RETAIL_CVOLUME); the destructor's
//   forceinline body (Uninitialise(1)) is the header's FABLE_RETAIL_CVOLUME_DTOR_BODY. The class is now its PDB 8 bytes (PD3DVolume
//   +4), so the scaffolding's `new CVolume` asks for 8 bytes (was 4); the graded `??_G` is unchanged.
#include "fable_compiler.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#include "engine/CVolume.h"

void* MakeOne_009fcd10()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CVolume;
}
