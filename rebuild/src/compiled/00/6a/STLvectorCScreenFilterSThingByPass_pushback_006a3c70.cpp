// std::vector<CScreenFilterSThingByPass>::push_back(const CScreenFilterSThingByPass& x) -- STLport push_back of a 9-byte screen-filter bypass entry (thing pointer + flag): copy-construct it at the end when there is room, else grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3C70, length 92 bytes (+ int3 padding), `ret 4` (thiscall, &x).
// Callers: CTCBulletTime 0x0079D6B0 / 0x0079D9D4 and CGameScriptInterface::SetThingAndCarriedItemsNotAffectedByScreenFilter
//   0x008A99F0 (landed; 0x008A9A44), each pushing a {CIntelligentPointer<CThing>(thing), true} entry.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90
//   (the inline CIntelligentPointer<CThing> copy constructor, vtable 0x01238C6C, as the out-of-line copy 0x004A9730),
//   _M_insert_overflow(pos, x, const __false_type&, 1, true) @ 0x006A3950.
// Label: catalog "std::vector_push_back_CBaseIntelligentPointer" is descriptive.
// Element: 9 bytes (`add dword ptr [edi+4],9`; the callers build it at [ebp-19h], the flag at [ebp-11h]): a packed
//   {CIntelligentPointer<CThing> thing; bool bypassSet;}. The PDBs (Ego_r / FableWin) name the screen filter's bypass
//   vector element CScreenFilterSThingByPass {CScriptThing thing; bool bypassSet;} (16 bytes) -- the TLC element holds
//   the thing's intelligent pointer instead, under pack(1); the type name is the PDB's, the layout the retail stride's.
// Shape: STLport `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- the placement copy is null tested, the __false_type
//   temporary sits in the dead `&x` argument slot (`lea ecx,[esp+14h]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a3c70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$vector@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@QAEXABUCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

typedef NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser Entry;
template void std::vector<Entry>::push_back(const Entry&);
