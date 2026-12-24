// std::vector::~vector() -- (vector<NScript::CQ_AmbushTradersScript::TeleportData >) STLport destructor: destroy every element (out of line), then free the block
// Leaf: ??1?$vector@UTeleportData@CQ_AmbushTradersScript@NScript@@V?$allocator@UTeleportData@CQ_AmbushTradersScript@NScript@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDD0D0, 37 bytes (+ int3 padding to 48), thiscall, plain `ret`.
// Identity (proven): vector<NScript::CQ_AmbushTradersScript::TeleportData >::~vector; evidence: its only caller is NScript::CQ_AmbushTradersScript::PhaseTwo 0x00F0C140 (at 0x00F0C82C, a local's teardown); its __destroy_aux 0x00CDC000 is the one H077's _M_clear twin 0x00F0D600 (called only by vector<TeleportData>::_M_insert_overflow 0x00F0D4E0) uses -- 28-byte elements destroyed as an inner vector<CCharString> at +0x10, ~CCharString on +0x0C and +0; Ego_r.pdb NScript::CQ_AmbushTradersScript::TeleportData
// Label: the manifest's "OnReadFinished" is propagated (family H086: six destroy-and-free bodies with an out-of-line __destroy_aux --
//   STLport ~vector (with the inline ~_Vector_base) and the protected _M_clear() that _M_insert_overflow calls have the same
//   code; retail has no identical-code folding, so each address is one (function, element) pair).
// Callees: __destroy_aux<NScript::CQ_AmbushTradersScript::TeleportData*> 0x00CDC000 (`__fastcall`, `ret 4`: first ecx, last edx, the __false_type tag by address),
//   free 0x00BFEA14 (allocator::deallocate behind its null test).
// Body: STLport 4.6 -- `_Destroy(_M_start, _M_finish)` then the block freed when non-null. __destroy_aux is a same-TU noinline
//   stand-in under auto_inline(off) (retail calls it out of line); the empty tag temporary lives in the `push ecx` slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_TELEPORTDATA_IMPLICIT_DTOR
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CQ_AmbushTradersScript.h"
template std::vector<NScript::CQ_AmbushTradersScript::TeleportData>::~vector();
