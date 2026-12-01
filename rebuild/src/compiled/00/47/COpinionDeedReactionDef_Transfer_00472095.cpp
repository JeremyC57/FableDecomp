// COpinionDeedReactionDef::Transfer(CPersistContext& context) -- persist the COpinionDeedReactionDef's fields (3 typed binary transfers) in the def's own TRANSFER order
// Leaf: ?Transfer@COpinionDeedReactionDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00472095, 46 bytes, virtual thiscall `ret 4`; size-optimised def TU (unaligned entry, every member address through eax).
// Identity (proven): COpinionDeedReactionDef::Transfer(CPersistContext&); evidence: slot 18 (the def Transfer slot, as the landed CHeroCombatDef 0x004665B6) of
//   vtable 0x012361DC, whose RTTI type descriptor is .?AVCOpinionDeedReactionDef@@; the Ego_r/FableWin.pdb name sets hold ?Transfer@COpinionDeedReactionDef@@UAEXAAVCPersistContext@@@Z.
// Callees (CPersistContext's typed transfers): TransferVector(std::vector<EOpinionAttitudeType>&) 0x004720C3, Transfer(CDefString&) 0x0045228F,
//   Transfer(unsigned long&) 0x00431020.
// NF566 (2026-12-01; F564-5, NF562-8): onto engine/COpinionDeedReactionDef.h (Attitudes +0x3C, Animation +0x48, DialogueTag +0x4C, asserted
//   sizeof 0x50) and engine/CPersistContext.h, as the landed 0x0067CDB0 (CBlurredAttitudesDef::Transfer). The vector call now binds the header's
//   one-argument ??$TransferVector@W4EOpinionAttitudeType@@@CPersistContext@@QAEXAAV?$vector@...@Z, 0x004720C3's landed self (registered best
//   guess, rebuild/oracles/descriptive_names.tsv); it was the row-local ?Transfer@CPersistContext@@QAEXAAV?$vector@W4EOpinionAttitudeType@@...@Z.
//   The enum comes from engine/EOpinionAttitudeType.h.
// Shape: context in edi, this in esi, one `lea eax,[esi+N] ; push eax ; mov ecx,edi ; call` per member, the last address formed in place (`add esi,N`).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)

void COpinionDeedReactionDef::Transfer(CPersistContext& context)
{
    context.TransferVector(Attitudes);
    context.Transfer(Animation);
    context.Transfer(DialogueTag);
}
