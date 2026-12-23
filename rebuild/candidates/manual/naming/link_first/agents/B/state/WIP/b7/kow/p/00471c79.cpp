// std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&) -- malloc a 0x20-byte node and copy-construct the 0x18-byte
// element at +8 in place (links left unset)
// Leaf: ?_M_create_node@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@IAEPAU?$_List_node@VCOpinionTransientOffset@@@2@ABVCOpinionTransientOffset@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471C79, 33 bytes; `this` (the list) is never read.
// Identity: callers push_back 0x00479449 and _M_insert_dispatch 0x00471C40 of the same list (Ego_r.pdb COpinionDeedEffectsDef::Effects); the copy
//   constructor is 0x00471C9A. STLport 4.6 _list.h member; the form of the landed 0x00655C86 and 0x004B8AC0. Was a stand-in ?Alloc.
// Callees: malloc 0x00BFEA0E, ??0COpinionTransientOffset@@QAE@ABV0@@Z 0x00471C9A.
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDS
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#pragma optimize("s",on)
template std::_List_node<COpinionTransientOffset>* std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&);
