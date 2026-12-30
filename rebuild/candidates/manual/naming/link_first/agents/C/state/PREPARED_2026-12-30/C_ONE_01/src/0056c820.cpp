// Leaf: ??1?$pair@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@QAE@XZ
// public: __thiscall std::pair<NUISystem::CMenuEntry *, CQuestManager::CBoast>::~pair<NUISystem::CMenuEntry *, CQuestManager::CBoast>(void)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056C820.
// Faithful reconstruction of the compiler-generated destroy helper at 0x0056c820.
// Naming (naming wave 22, ws): the string type is the PDB CWideString (was StrB); name-only.
// Retail body inlines ~pair<CCharString, CSymbolMap::CSymbolInfo>():
//   destroys members in reverse declaration order, tail-calling the last.
// Layout (from disasm [esi+0x10/+0x14/+0x18]):
//   +0x18 : CWideString leaf (dtor 0x99b510)  destroyed first
//   +0x14 : CWideString leaf (dtor 0x99b510)  destroyed second
//   +0x10 : CCharString leaf (dtor 0x99eae0)  destroyed last (tail jmp)
// Name: as in the PDB name sets; the class is the one of the shared header.
// Leaves: dtors are DECLARED ONLY (defined in another TU) so the compiler must
// emit real out-of-line calls, matching the two distinct dtor targets.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CQuestManager.h"
namespace NUISystem { class CMenuEntry; }

namespace {
// Fidelity: scaffolding, not retail: the end of an array of this pair of the shared header takes the address of the destructor that the compiler makes for it,
//   so that this object emits it as a pick-any copy, as its other users do. Internal to this TU, never called.
struct PairArray {
    std::pair<NUISystem::CMenuEntry*, CQuestManager::CBoast> Pairs[2];
    ~PairArray();
};
PairArray::~PairArray() { }
}
