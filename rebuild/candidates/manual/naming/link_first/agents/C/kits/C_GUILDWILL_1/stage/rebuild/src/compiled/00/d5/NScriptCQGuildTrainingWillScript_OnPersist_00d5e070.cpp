// NScript::CQ_GuildTrainingWillScript::OnPersist(CPersistContext& context) -- saves/loads TestFinished and BanditsDefeated by name (default false)
// Leaf: ?OnPersist@CQ_GuildTrainingWillScript@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D5E070, 67 bytes, thiscall, `ret 4`; calls CPersistContext::Transfer<bool> 0x004045C0 (??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z, already bound).
// Identity (naming wave 35, family op): outer script vtable 012d1038 slot 4 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00d5dd40 (slot 2) registers 1 entity scripts whose PDB Alloc outer is CQ_GuildTrainingWillScript; PDB ?OnPersist@CQ_GuildTrainingWillScript@NScript@@; refs=1; was _unattributed::PersistTransfer2_00d5e070.
//   ?OnPersist@CQ_GuildTrainingWillScript@NScript@@UAEXAAVCPersistContext@@@Z in Ego_r.pdb / FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv). The persisted keys are the PDB member names.
// Was: CPersistable_00d5e070::PersistTransfer2_00d5e070(CPersistContext* context) -- persists the "TestFinished" and "BanditsDefeated" byte flags at +0x5c/+0x5d Retail: Fable.exe (TLC, VC7.1) function @ 0x00D5E070, oracle le... (catalog stand-in _unattributed).
// Class: engine/CQ_GuildTrainingWillScript.h, as the constructor row 0x00D5DC50; members TestFinished +0x5c, BanditsDefeated +0x5d. CPersistContext: engine/CPersistContext.h.
#define FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CPersistContext.h"
#include "engine/CQ_GuildTrainingWillScript.h"
void NScript::CQ_GuildTrainingWillScript::OnPersist(CPersistContext& context)
{
    context.Transfer("TestFinished", TestFinished, false);
    context.Transfer("BanditsDefeated", BanditsDefeated, false);
}
