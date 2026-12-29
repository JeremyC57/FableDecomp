// NScript::CQ_HeroSoulsBriarScript::OnPersist(CPersistContext& context) -- saves/loads PlayedBriarCS by name (default false)
// Leaf: ?OnPersist@CQ_HeroSoulsBriarScript@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D80E10, 33 bytes, thiscall, `ret 4`; calls CPersistContext::Transfer<bool> 0x004045C0 (??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z, already bound).
// Identity (naming wave 35, family op): outer script vtable 012d41bc slot 4 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00d80e40 (slot 2) registers 3 entity scripts whose PDB Alloc outer is CQ_HeroSoulsBriarScript; PDB ?OnPersist@CQ_HeroSoulsBriarScript@NScript@@; refs=1; was _unattributed::PersistTransfer_PlayedBriarCS_00d80e10.
//   ?OnPersist@CQ_HeroSoulsBriarScript@NScript@@UAEXAAVCPersistContext@@@Z in Ego_r.pdb / FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv). The persisted keys are the PDB member names.
// Was: CPersistable_00d80e10::PersistTransfer_PlayedBriarCS_00d80e10(CPersistContext* context) -- persists the "PlayedBriarCS" flag at +0x48 Retail: Fable.exe (TLC, VC7.1) function @ 0x00D80E10, oracle length 33 bytes. (catalog stand-in _unattributed).
// Classes: all from the shared headers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CPersistContext.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HeroSoulsBriarScript.h"

void NScript::CQ_HeroSoulsBriarScript::OnPersist(CPersistContext& context)
{
    context.Transfer("PlayedBriarCS", PlayedBriarCS, false);
}
