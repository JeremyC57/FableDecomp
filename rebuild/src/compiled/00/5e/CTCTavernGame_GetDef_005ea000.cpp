// CTCTavernGame::GetDef(CDefPointer<const CTavernGameDef>* def) -- fetch the tavern game's CTavernGameDef sub-def of the owner's base def
// Leaf: ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EA000, 11 bytes: `mov ecx,[ecx+4] ; mov ecx,[ecx+70h] ; jmp 0x005ED4A0`
//   (ParentThing->PBaseDef->GetSubDef(def), the result discarded: a tail call).
// Identity (two sources): Ego_r.pdb ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z (0x00647980, the class's only def
//   getter; engine/CTCTavernGame.h already spells it), and the jump target 0x005ED4A0 is the landed
//   ??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z on ParentThing (+0x04) -> PBaseDef (+0x70);
//   its 55 callers are the derived tavern games (CTCTavernGameShoveHaPenny::EnterGame / GetBestScore ..., CTCTavernGameCoinGolf ...), which
//   pass a local CDefPointer<const CTavernGameDef>. Retail keeps this out-of-line copy for the other TUs; the CTCTavernGame TU's own
//   FrameUpdate expands it. The catalog's "_Cons_val<..CParticleMorphs..>" was a propagated label; landed callers bind it as the invented
//   ?GetTavernGameDef@CTCTavernGame@@QAEXPAUCDefPointer@@@Z (NAME_FIXES.tsv).
// Callees: ??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z 0x005ED4A0 (landed).
// Header: engine/CTCTavernGame.h (FABLE_RETAIL_CTCTAVERNGAME; the inline GetDef).
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, C32W form, 2026-12-11): the row defined CTCTavernGame::GetDef strongly out of line
//   (FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE, COMDAT selection 1), so the includers that emit the header's inline GetDef as a pick-any
//   COMDAT (landed 0x005EA650 / 0x005EB590 / 0x005EB9E0 / 0x005EC0F0 / 0x005EC270 / 0x005EA310 / 0x005EC990 / 0x005ECA50, every copy 11 bytes and
//   identical) gave LNK2005 in the full-definer link. The row now uses the header's inline body and makes this object emit it out of line
//   through an anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of
//   0x008C7A70). Was: a strong out-of-line definition under FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGame.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's inline CTCTavernGame::GetDef so this object emits it out of line as
// the pick-any COMDAT every includer emits (retail's 0x005EA000 copy).
void (CTCTavernGame::* ReferenceGetDef())(CDefPointer<const CTavernGameDef>*)
{
    return &CTCTavernGame::GetDef;
}
}
