// CTCBetting::GetBetText() -- while betting is active, the betting def's "Bet" text followed by the current bet amount; otherwise an empty string
// Leaf: ?GetBet@CTCBetting@@QAE?AVCWideString@@XZ
// Grade: RELOCATION_MATCH (retry helper C) -- the REAL GetSubDef<CBettingDef> body 0x007E5820 in the TU (noinline: name
// lookup, manager fetch, assign into `out`) lets VC7.1 keep the out pointer as retail (zeroed through it, reloaded only on
// the miss, separate miss paths); then the thing def as a named local fixes the eax/ecx colouring (was DIFFER(207v177)).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E50C0, 175 bytes (`ret 4`: the CWideString result's hidden pointer).
// Label: the catalog says CTCSinglePersonOccupiable::IsOfType (propagated); the body sits between CTCBetting members
// (0x007E4E30 FrameUpdate, 0x007E51D0), is called from CTCBetting::DrawPreparePrimitivesForRendering (0x007E5704), reads the
// betting globals and the 'CBettingDef' sub def -- named GetBetText here (the PDB name is not known).
// Callees: CDefClassBase::GetSubDef_007e5820(CDefPointer&) @ 0x007E5820 (the 'CBettingDef' instantiation), GFIntToWideString(long)
// @ 0x00405F00 (__fastcall, hidden result in ecx), CTCBetting::GetText(unsigned long) @ 0x007E4D70, operator+(const CWideString&,
// const CWideString&) @ 0x0099BE70 (__fastcall), ~CWideString @ 0x0099B510, CWideString(const wchar_t*) @ 0x0099B6B0 (L"" @
// 0x0122D70C); globals CTCAIScratchpad::BettingActive @ 0x013BAE1D, CTCAIScratchpad::BettingAmount @ 0x013BAE20 (the PDB static members).
// Layout: CThing PDef +0x70; CBettingDef (def at Ego_r.pdb offsets) Bet text id +0x44.
// Shape: nested tests (the two misses reach the empty-string path separately), then `return GetText(id) + GFIntToWideString(amount);` built straight into the hidden result (the right
// operand first); the def out pointer starts in the zero register, is released without a null test on the found path
// (already dereferenced) and with one on the empty-string path.
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1D binds ?BettingActive@CTCAIScratchpad@@2_NA (was the descriptive g_bettingActive): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING.
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE20 binds ?BettingAmount@CTCAIScratchpad@@2JA (was the descriptive g_bettingAmount): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING.
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; GetBetText is GetBet, as in both PDBs; 0x007E5820 GetSubDef<CBettingDef> is called by its own name.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCBETTING_GETBET
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBettingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCBetting.h"
#include "engine/GFIntToWideString.h"

CWideString CTCBetting::GetBet()
{
    CDefPointer<const CBettingDef> def;
    if (CTCAIScratchpad::BettingActive && GetParentThing().PeekBaseDef().GetSubDef(&def))
        return GetText(def->Bet) + GFIntToWideString(CTCAIScratchpad::BettingAmount);
    return CWideString(L"");
}
