// std::vector::_M_clear() -- (vector<NScript::CQ_AmbushTradersScript::TeleportData >) STLport protected _M_clear(): destroy every element (out of line), then free the block (what _M_insert_overflow calls before adopting the new block)
// Leaf: ?_M_clear@?$vector@UTeleportData@CQ_AmbushTradersScript@NScript@@V?$allocator@UTeleportData@CQ_AmbushTradersScript@NScript@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F0D600, 37 bytes (+ int3 padding to 48), thiscall, plain `ret`.
// Identity (proven): vector<NScript::CQ_AmbushTradersScript::TeleportData >::_M_clear; evidence: its only caller is 0x00F0D4E0, vector<TeleportData>::_M_insert_overflow (malloc of n * 0x1C, the copy constructor 0x00F0CA60, then this call); its __destroy_aux 0x00CDC000 destroys 28-byte elements as an inner vector<CCharString> at +0x10 (each ~CCharString, then free), ~CCharString on +0x0C and +0 -- Ego_r.pdb's NScript::CQ_AmbushTradersScript::TeleportData {defName, appearanceSeed, health, scriptName, vector<CCharString> itemsCarried} (32 bytes behind its 16-byte debug vector)
// Label: the manifest's "OnReadFinished" is propagated (family H077: six destroy-and-free bodies with an out-of-line __destroy_aux --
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
template void std::vector<NScript::CQ_AmbushTradersScript::TeleportData>::_M_clear();
