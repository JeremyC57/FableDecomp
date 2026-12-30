// Leaf: ??1?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@QAE@XZ
// public: __thiscall std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>::~pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>(void)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056C840.
//
// Retail disasm:
//   push esi; mov esi,ecx
//   lea ecx,[esi+0x18]; call 0x99b510   (CWideString::~CWideString, member@0x18)
//   lea ecx,[esi+0x14]; call 0x99b510   (CWideString::~CWideString, member@0x14)
//   lea ecx,[esi+0x10]; pop esi
//   jmp 0x99eae0                         (CCharString::~CCharString, member@0x10: tail)
//
// reloc_bindings binds this address as ??1?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@QAE@XZ (caller
// 0x0056AD40): pair<CMenuEntry* const, CQuestManager::CBoast>, CBoast at +4 with the Ego_r layout ScriptName CCharString +0x0C,
// Text CWideString +0x10, Title CWideString +0x14, i.e. +0x10 / +0x14 / +0x18 of the pair; only those three sub-objects have
// non-trivial destructors, the last one is tail-called.
// NF404 (T3 nf401 0x004AF220): the two 0x0099B510 calls are ??1CWideString@@QAE@XZ (reloc_bindings, landed 0x00406E30 /
// 0x009979E0; NoRefs at +0x0C as in Ego_r.pdb ~CWideString 0x00B02740), not ~CCharString; the tail 0x0099EAE0 is
// ??1CCharString@@QAE@XZ (landed self), not a separate "CInfoHead" destructor. Both from the shared fable_string.h.
// Name: as in the PDB name sets; the class is the one of the shared header.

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
    std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> Pairs[2];
    ~PairArray();
};
PairArray::~PairArray() { }
}
