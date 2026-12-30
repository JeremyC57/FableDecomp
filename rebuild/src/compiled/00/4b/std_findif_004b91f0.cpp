// std::__find_if over list<CQuestManager::CQuestCard> with the predicate that compares the card name (STLport 4.6 _algo.c; predicate name descriptive). Called by CQuestManager::AddAvailableQuestCardType 0x004B1670.
// Leaf: ??$__find_if@U?$_List_iterator@VCQuestCard@CQuestManager@@U?$_Nonconst_traits@VCQuestCard@CQuestManager@@@std@@@std@@VCIsQuestCardWithDefName@@@std@@YI?AU?$_List_iterator@VCQuestCard@CQuestManager@@U?$_Nonconst_traits@VCQuestCard@CQuestManager@@@std@@@0@U10@0VCIsQuestCardWithDefName@@ABUinput_iterator_tag@0@@Z
// Naming (R1, 2026-12-24): the self was ??$__find_if@U?$_List_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@UCStringIs@@@std@@YI?AU?$_List_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@0@U10@0UCStringIs@@ABUinput_iterator_tag@0@@Z.
// Retail: Fable.exe @ 0x004B91F0, 96 bytes, `ret 0Ch`: __fastcall with the hidden iterator result in ecx, the empty
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#include "engine/CIsQuestCardWithDefName.h"
namespace std {
template <class InputIter, class Predicate>
InputIter __fastcall __find_if(InputIter first, InputIter last, Predicate pred, const input_iterator_tag&)
{
    while (first != last && !pred(*first))
        ++first;
    return first;
}
}
typedef std::list<CQuestManager::CQuestCard>::iterator TQuestCardIterator;
template TQuestCardIterator __fastcall std::__find_if<TQuestCardIterator, CIsQuestCardWithDefName>(TQuestCardIterator, TQuestCardIterator, CIsQuestCardWithDefName, const std::input_iterator_tag&);
