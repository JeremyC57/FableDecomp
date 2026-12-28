// CTCInventoryStats::CreateTitlePC(const CWideString& text, NUISystem::CComponent* parent, bool statTitle) -- PC layout: creates a personality-stats title text component (the stat title, or the viewport text) and adds it under the parent
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CCFFC, length 120 bytes (`ret 0Ch`; `this` unused). Frame-pointer size TU:
// optimize("s", on).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCharString::operator=(const char*) @ 0x0099EFE0,
// NUISystem::CManager::GetInstance() @ 0x0041E5F2 (__fastcall, no arguments), NUISystem::CManager::CreateComponent(
// const CCharString&, bool) @ 0x0041DB1D, CCountedPointer<NUISystem::CComponent>(CComponent*) @ 0x00429C15 / its dtor @ 0x004291DE,
// component virtual slot 144 (+0x240, SetText(const CWideString&, bool, bool)), parent virtual slot 59 (+0xEC,
// AddChild(const CCountedPointer<CComponent>&)), ~CCharString @ 0x0099EAE0.
// Strings: "PC_STATS_PERSONALITY_STAT_TITLE" @ 0x01254A7C, "PC_STATS_PERSONALITY_VIEWPORT_TEXT2" @ 0x01254A58.
// Ego_r.pdb: ?CreateTitlePC@CTCInventoryStats@@QAEXABVCWideString@@PAVCComponent@NUISystem@@_N@Z (the catalog repeats
// "CreateTitle" for this twin of 0x005CCF0E).
// Shape: the definition name is a CCharString local reassigned when `statTitle` is false; the created component goes straight
// into a counted-pointer local whose inline operator-> reads the object word ([ebp-0Ch]).
// Leaf: ?CreateTitlePC@CTCInventoryStats@@QAEXABVCWideString@@PAVCComponent@NUISystem@@_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (engine/CCountedPointer.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCINVENTORYSTATS_PERSONALITY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("s", on)
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryStats.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CText.h"

void CTCInventoryStats::CreateTitlePC(const CWideString& text, NUISystem::CComponent* parent, bool statTitle)
{
    CCharString definition("PC_STATS_PERSONALITY_STAT_TITLE");
    if (!statTitle)
        definition = "PC_STATS_PERSONALITY_VIEWPORT_TEXT2";
    CCountedPointer<NUISystem::CComponent> title(NUISystem::CManager::GetInstance()->CreateComponent(definition, false));
    static_cast<NUISystem::CText*>(title.Get())->SetValue(text, true, true);
    parent->AddChild(title);
}
