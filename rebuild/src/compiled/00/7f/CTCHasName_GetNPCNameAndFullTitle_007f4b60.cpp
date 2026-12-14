// CTCHasName::GetNPCNameAndFullTitle() -- the NPC's short name followed by " - " and its occupation text when the text bank has that entry; else the short name, or "Missing text tag" when the name is empty
// Retry 10b (accessor sweep, FIXES B-4/B-5): the def is read through an inline accessor; the plain member read gives the parked register difference.
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
//
// Retail 0x007F4B60, 288 bytes incl. padding (`ret 4`: hidden CWideString result). Ego_r.pdb
// `?GetNPCNameAndFullTitle@CTCHasName@@QAE?AVCWideString@@XZ`.
// Callees: CTCHasName::GetNPCShortName() @ 0x007F4990, the text bank's EntryExists(unsigned long) @ 0x009CC190 (label
// "CBankFile::EntryExists"), NGameText::CDataBank::GetPGroupEntry(unsigned long, bool) const @ 0x009C9070
// (CIVCountedPointer<const CGroupEntry> by value), CGroupEntry's text getter @ 0x009C7A40 (label "CBankFile::GetBankHandle"
// is propagated; landed as GetText in CItem::GetItemDescription 0x005BD8A0), the entry's virtual slot 1 (release to zero),
// operator+(const CWideString&, const wchar_t*) @ 0x0099BF30 and operator+(const CWideString&, const CWideString&) @ 0x0099BE70
// (both __fastcall, hidden result in ecx), CWideString::CWideString(const CWideString&) @ 0x0099B720, CWideString::GetLength
// @ 0x0099B220 (label says CCharString), CWideString::CWideString(const wchar_t*) @ 0x0099B6B0, ~CWideString @ 0x0099B510.
// Globals: CMainGameComponent::Get() @ 0x013B86A0 (text bank +0x14), L" - " @ 0x0122E070, L"Missing text tag" @ 0x01271DA8.
// Layout: Ego_r.pdb CTCHasName: PDef +0x0c; CHasNameDef Occupation +0x30 (PDB offset, no shift for this def).
// Shape: the bank is a local read before the def field; the counted group entry is released inline through the pointee's
// ReleaseTemporary (DecRef/GetRefCount on a refcount base: the long `mov esi,[eax+4] ; ... ; dec esi ; mov edx,esi ; test`
// release); the concatenation is one `return name + L" - " + title;` (VC7.1 has no NRVO, so it copies into the result).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Literal (NF420, 2026-11-25): made-up data symbol(s) replaced by retail's pooled literal (/GF-merged ??_C@) at each use site:
//   g_textSpacedDash (table ?g_textSpacedDash@@3QBGB -> 0x0122E070) -> L" - "
//   g_textMissingTextTag (table ?g_textMissingTextTag@@3QBGB -> 0x01271DA8) -> L"Missing text tag"
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f4b60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetNPCNameAndFullTitle@CTCHasName@@QAE?AVCWideString@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASNAME_NPCSHORTNAME
#define FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27
#define FABLE_RETAIL_CHASNAMEDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#include "fable_string.h"
#include "engine/CHasNameDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHasName.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"

CWideString CTCHasName::GetNPCNameAndFullTitle()
{
    CWideString name = GetNPCShortName();
    const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
    if (text_bank.EntryExists(PDef->Occupation)) {
        CWideString title = text_bank.GetPTextEntry(PDef->Occupation, true)->GetText();
        CWideString full_title = name + L" - " + title;
        return full_title;
    }
    if (name.GetLength() > 0)
        return name;
    return CWideString(L"Missing text tag");
}
