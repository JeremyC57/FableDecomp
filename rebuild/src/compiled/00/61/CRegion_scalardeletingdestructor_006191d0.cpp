// Byte-exact reconstruction of CRegion::`vector deleting destructor'
// retail 0x0047b300, __fastcall(self, uint flags) -> void*
//
// Pattern:
//   push esi; mov esi,ecx
//   lea ecx,[esi+4]; call innerDtor   ; scalar dtor of member/base at +4
//   test byte[esp+8],1; je S
//   push esi; call operator delete; add esp,4
// S: mov eax,esi; pop esi; ret 4
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   scalar destructor operating on the subobject located at self+4.
//   __fastcall => arg1 in ecx. Single pointer param = ecx.
//   operator delete (cdecl)
//   __fastcall: this in ecx, flags on the stack. Model via __fastcall with an
//   unused edx dummy so the real `flags` param lands on the stack (=> ret 4).
//   scalar dtor on the subobject at self+4
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006191d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_G?$pair@$$CBJVCRegion@@@std@@QAEPAXI@Z
// Flags: /O2 /Oy /W3
// Inferred: MapRegions has value_type pair<const long,CRegion>. The scalar
// cleanup calls ~CRegion on the second member, then conditionally frees the pair.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "engine/CRegion.h"


typedef std::pair<const long,CRegion> MapEntry;
namespace {
// Fidelity: scaffolding, not retail. Request the compiler deletion helper.
void DeleteRegionEntry(MapEntry* p)
{
    delete p;
}
}
