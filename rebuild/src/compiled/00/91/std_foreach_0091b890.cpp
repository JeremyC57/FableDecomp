// Member-notification list in CAIStateGroup_SeekPerceivedThing::Update.
// Leaf: ??$for_each@U?$_List_iterator@PAVCTCPerceiveThing@@U?$_Nonconst_traits@PAVCTCPerceiveThing@@@std@@@std@@V?$mem_fun_t@XVCTCPerceiveThing@@@2@@std@@YI?AV?$mem_fun_t@XVCTCPerceiveThing@@@0@U?$_List_iterator@PAVCTCPerceiveThing@@U?$_Nonconst_traits@PAVCTCPerceiveThing@@@std@@@0@0V10@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#include "fable_string.h"
#include "engine/CTCPerceiveThing.h"
template std::mem_fun_t<void, CTCPerceiveThing> __fastcall std::for_each(std::list<CTCPerceiveThing*>::iterator, std::list<CTCPerceiveThing*>::iterator, std::mem_fun_t<void, CTCPerceiveThing>);
