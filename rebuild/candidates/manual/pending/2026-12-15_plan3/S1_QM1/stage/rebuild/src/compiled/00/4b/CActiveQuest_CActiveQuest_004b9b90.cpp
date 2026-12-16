// CActiveQuest::~CActiveQuest() -- destructor: release the quest name, the script-data pointer, the region list and the script pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B9B90, length 113 bytes (+ int3 padding).
// Callees: CCharString::~CCharString() @ 0x0099EAE0, operator delete @ 0x00BFE9BC (count blocks), free @ 0x00BFEA14 (the vector buffer).
// Label correction: the manifest's "CEditFractal::~CEditFractal" is a propagated name. The 0x34-byte object (allocated with `push 34h` in
// CQuestManager::ActivateQuests 0x004B3CE0 and built by CActiveQuest::CActiveQuest 0x004B0310; its __fastcall deleter 0x004BAEF0 is
// stored in the count blocks) is the PDB CActiveQuest with a 12-byte retail vector: ID +0x00, PScriptInfo +0x04, PScript (CCountedPointer)
// +0x08, Regions (vector<const CRegion*>) +0x10, MarkerPosition +0x1c, Persistent/LoadedResources +0x24/+0x25, PScriptData +0x28,
// QuestName +0x30. The PDB CEditFractal (PNoise +0, PFractal +8, EditWorld +0x10, ...) does not fit the destructor.
// Shape: no vtable store (non-polymorphic; its `??_G` at 0x004BA740 comes from a `delete`); the members are destroyed in reverse order with
// one zero register (edi): each counted pointer is `if (block) { --count; if (count == 0) { deleter(object); delete block; } }` re-reading
// the block after the decrement, then object = 0, block = 0; the STLport vector frees its buffer when non-null.
// Leaf: ??1CActiveQuest@CQuestManager@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Naming (N3 S1_QM1): Ego_r + FableWin ??1CActiveQuest@CQuestManager@@QAE@XZ -- the class is CQuestManager's nested CActiveQuest; the
// row moves onto engine/CQuestManager.h (FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST: the Ego_r member list; the add-only opt-in
// FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR declares the out-of-line destructor). The members are destroyed implicitly in reverse
// order: QuestName (~CCharString 0x0099EAE0), PScriptData / PScript (the shared CCountedPointer), Regions (the STLport vector frees
// its buffer).
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CQuestManager.h"

CQuestManager::CActiveQuest::~CActiveQuest()
{
}
