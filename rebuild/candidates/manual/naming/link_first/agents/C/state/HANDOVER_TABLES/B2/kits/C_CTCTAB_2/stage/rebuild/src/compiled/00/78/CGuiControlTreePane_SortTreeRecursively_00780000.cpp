// std::_List_base<CTCHeroGuide::CQuestReward>::~_List_base() -- STLport 4.6: clear the list in place, then free the head node
// Leaf: ??1?$_List_base@VCQuestReward@CTCHeroGuide@@V?$allocator@VCQuestReward@CTCHeroGuide@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00780000, 62 bytes, thiscall.
// Identity: the deleting destructor of CTCHeroGuide 0x00780310 calls it for the member QuestRewards, list<CTCHeroGuide::CQuestReward> (Ego_r.pdb). The other caller,
//   0x00780060 (no row yet), is `jmp 0x00780000`: list's own destructor. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CTCHeroGuide { public:
    class CQuestReward {                           // Ego_r.pdb: 12 bytes
    public:
        long DefIndex;                             // +0x00
        long Gold;                                 // +0x04
        long Renown;                               // +0x08
    };
};
template std::_List_base<CTCHeroGuide::CQuestReward, std::allocator<CTCHeroGuide::CQuestReward> >::~_List_base();
