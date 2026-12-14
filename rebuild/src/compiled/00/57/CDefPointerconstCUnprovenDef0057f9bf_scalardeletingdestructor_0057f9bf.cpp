// CDefPointer<const CUnprovenDef_0057f9bf>::`scalar deleting destructor'(unsigned int flags) -- release the counted def (Destroy when its count reaches zero), clear the slot, then free the wrapper when bit 0 of the flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057f9bf, 42 bytes, thiscall, `ret 4`, returns this (size-optimised TU: unaligned address).
// Identity (descriptive): called from 0x00580538 (a one-element _Destroy stub) and the /Os destroy range 0x00580A0B, which the CTCHeroMorph TU's vector helpers (0x00721740 / 0x00721800 / 0x00721A50 / 0x00721B10, a 4-byte counted-def element next to CCompositeBlendDesc) and others call; the pointee type is not proven (the manifest's CHeroAbilityDef is propagated).
// Callees: the def's Destroy() (vtable slot 1), operator delete 0x00BFE9BC.
// Shape (family L012): `#pragma optimize("s", on)`; ~CDefPointer must be __forceinline (an /Os TU otherwise calls it out of
//   line from the ??_G), the pointee's inline Release() gives `dec [ecx+4] ; jne`, `Object = 0` is `and [esi],0`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The delete expression that makes VC7.1 emit the scalar deleting destructor COMDAT.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0057f9bf (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_G?$CDefPointer@$$CBVCTattooDef@@@@QAEPAXI@Z
// Flags: /O2 /Oy /W3 /Gr
#pragma optimize("s",on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

namespace std {
template void __destroy_aux<CDefPointer<const CTattooDef>*>(CDefPointer<const CTattooDef>*,CDefPointer<const CTattooDef>*,const __false_type&);
}
