// CQuestManager::IsActiveQuestInRegion(const CRegion& region) const -- true when any active quest's region list holds the region
// Leaf: ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AFDD0, length 70 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb release\quest_manager.obj proc 23 / FableWin.pdb debug\quest_manager.obj proc 125
//   ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z (two PDBs; the binder 0x0049EA40 already spells it).
// Callees: std::__find<const CRegion* const*, const CRegion*> 0x004B74E0 (the inline CActiveQuest::ContainsRegion; the STLport 4.6
//   _algobase.c body compiled here, kept out of line by VC7.1 itself, as in row 0x004B01B0). Shape: the list sentinel in ebx, the node in
//   esi, the quest's region end in edi; `&region` is the find value's temporary, homed in the argument slot (retail's self-copy store).
// S1_QM2 (PLAN4 agent B, the CQuestManager header round): ported onto engine/CQuestManager.h (the typed ActiveQuests list of the
//   SAVEGAMESTATE layout, the ACTIVEQUEST_REGIONLOCK inline ContainsRegion, the add-only opt-in FABLE_RETAIL_CQUESTMANAGER_ISACTIVEQUESTINREGION).
//   Was the stand-in ?ContainsMember@CGroupList_004afdd0@@QAE_NUSMemberEntry_004afdd0@@@Z with local list, group and entry models and the
//   stand-in finder Find_004b74e0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ISACTIVEQUESTINREGION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CQuestManager.h"

namespace std {
template <class _RandomAccessIter, class _Tp>
_RandomAccessIter __fastcall __find(_RandomAccessIter __first, _RandomAccessIter __last, const _Tp& __val,
                                                         const random_access_iterator_tag&)   // 0x004B74E0
{
    int __trip_count = (__last - __first) >> 2;
    for ( ; __trip_count > 0 ; --__trip_count) {
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
    }
    switch (__last - __first) {
    case 3:
        if (*__first == __val) return __first;
        ++__first;
    case 2:
        if (*__first == __val) return __first;
        ++__first;
    case 1:
        if (*__first == __val) return __first;
    case 0:
    default:
        return __last;
    }
}
}

bool CQuestManager::IsActiveQuestInRegion(const CRegion& region) const
{
    for (std::list<CCountedPointer<CActiveQuest> >::const_iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        if (it->Data->ContainsRegion(region))
            return true;
    }
    return false;
}
