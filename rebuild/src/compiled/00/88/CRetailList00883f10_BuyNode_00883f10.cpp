// std::list<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>::_M_create_node(const CDisplacementMonochromeEffectColourEntry&) -- allocate one 0x28-byte list node and copy-construct the screen-effect stack entry into it (links left to the caller)
// Leaf: ?_M_create_node@?$list@UCDisplacementMonochromeEffectColourEntry@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCDisplacementMonochromeEffectColourEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@IAEPAU?$_List_node@UCDisplacementMonochromeEffectColourEntry@CScreenEffectPriorityStack@NScreenEffect@@@2@ABUCDisplacementMonochromeEffectColourEntry@CScreenEffectPriorityStack@NScreenEffect@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883F10, length 88 bytes, thiscall (`this` unused, `ret 4`).
// Callees: malloc @ 0x00BFEA0E (two links + the 0x20-byte entry); the placement new's null test, then the entry's implicit copy: the
//   CStackEntry vptr 0x01277FF0, the three CStackEntry fields, the CDisplacementMonochromeEffectColourEntry vptr 0x01277FF8 and the colour.
// Name: STLport 4.6 _list.h protected `_List_node<_Tp>* _M_create_node(const _Tp& __x)` (agree_std; Ego_r / FableWin are Dinkumware builds,
//   whose list<CDisplacementMonochromeEffectColourEntry> calls _List_val::_Buynode); the caller 0x00881780 InsertDisplacementEntry binds this
//   spelling (the same out-of-line COMDAT, FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE), as 0x006E4CB0 for list<CActiveDialogueInfo>.
// Port (wfm4 SFX, 2026-12-01): was the local model CRetailList_00883f10::BuyNode over row-local CStackEntry / entry classes; now the shared
//   stlport/fable_containers.h list body over engine/NScreenEffect_CScreenEffectPriorityStack.h's entry, emitted by explicit instantiation
//   (the 0x006E4CB0 form).
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
template std::_List_node<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>*
std::list<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>::_M_create_node(
    const NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry&);
