// std::list<CCountedPointer<CModeBase> >::push_front(const CCountedPointer<CTCCreatureModeManager::CModeBase>& x) -- malloc a 0x10-byte node, copy the counted pointer into it (bumping the shared count) and link it in front of the first mode
// Leaf: ?push_front@?$list@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@V?$allocator@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007421C0, 61 bytes, thiscall `ret 4`.
// Callees: malloc @ 0x00BFEA0E (the STLport node allocator; MSVCR71 import thunk).
// List: CTCCreatureModeManager::PModes (Ego_r.pdb `list<CCountedPointer<CTCCreatureModeManager::CModeBase> >`; the
//   retail STLport list is the one sentinel pointer; its clear() is the landed 0x00742290).
// Label: the manifest's "ModeList_PushBack" is wrong about the end: the insert position is the sentinel's NEXT node
//   (`mov eax,[ecx] ; mov esi,[eax]`), i.e. begin() -- STLport `push_front(x) { insert(begin(), x); }`.
// Shape: the shared list's inline insert at begin(): begin() is read before the node is malloc'd, placement new tests
//   &node->_M_data, the CCountedPointer copy constructor copies both words and bumps Info->RefCount when Info is set,
//   then the four link stores.
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"

class CTCCreatureModeManager {
public:
    class CModeBase;
};

template void std::list<CCountedPointer<CTCCreatureModeManager::CModeBase> >::push_front(const CCountedPointer<CTCCreatureModeManager::CModeBase>&);
