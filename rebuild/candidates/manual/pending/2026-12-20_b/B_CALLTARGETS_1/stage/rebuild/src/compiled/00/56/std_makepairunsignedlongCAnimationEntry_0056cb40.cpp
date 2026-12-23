// std::make_pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>(CMenuEntry* const& x, const CBoast& y) -- return a (menu entry, boast) pair by value: copy the key, copy-construct the boast into the hidden result
// Leaf: ??$make_pair@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@YA?AU?$pair@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@0@ABQAVCMenuEntry@NUISystem@@ABVCBoast@CQuestManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056CB40, length 30 bytes (`ret`: __cdecl, the hidden result pointer is the
//   first stack argument and comes back in eax).
// Caller: 0x0056BA3A in the landed CTCBoastUI::Activate 0x0056AD40 (`BoastGroups.insert(std::make_pair(menuEntry, boast))`), which
//   binds this name; the result goes straight into 0x0056CB60, the pair copy that builds the map's value_type.
// Callee: CQuestManager::CBoast::CBoast(const CBoast&) @ 0x004B73A0 (Ego_r.pdb).
// Name correction: was make_pair<unsigned long, CAnimationEntry>; 0x004B73A0 copies the 32-byte CBoast, not the 16-byte CAnimationEntry
//   (whose copy constructor is 0x00471954).
// Shape: STLport `make_pair(const T1& x, const T2& y) { return pair<T1, T2>(x, y); }` with the pair constructor inlined
//   straight into the hidden result; the key is loaded and the entry reference fetched before `push esi`.
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CQuestManager.h"
namespace NUISystem { class CMenuEntry; }

template std::pair<NUISystem::CMenuEntry*, CQuestManager::CBoast> __cdecl std::make_pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>(NUISystem::CMenuEntry* const&, const CQuestManager::CBoast&);
