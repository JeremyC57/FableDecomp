// COpinionReactionManagerDef::Transfer(CPersistContext&) -- persist the opinion-reaction def: attitude blur vector, the reaction->attitude / targeting / delay maps, the tolerance map, the four per-reaction bool maps, the match list and the frequency traits array
// Leaf: ?Transfer@COpinionReactionManagerDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00679740, length 447 bytes, virtual, `ret 4`.
// Callees (TLC's release persist macros drop the name argument: every CheckCRC takes the pooled empty key "" @ 0x0122D70E):
//   CPersistContext::TransferVectorOfSubComponents<CBlurredAttitudesDef> 0x0067D6B0 (out of line); CPersistContext::CheckCRC 0x00404500 (x8, the
//   inlined TransferMap bodies); the `__fastcall` (stream, map) serialisers GFSerialiseMapBinaryOut / GFSerialiseMapBinaryIn<V,K,less<K> >
//   (Ego_r.pdb / FableWin.pdb ??$GFSerialiseMapBinaryOut@... / ??$GFSerialiseMapBinaryIn@...): <EOpinionAttitudeType,EOpinionReactionType>
//   0x0067B8B0 / 0x0067C020, <EOpinionTargetingConditionType,EOpinionReactionType> 0x0067B930 / 0x0067C110, <float,EOpinionReactionType>
//   0x0067B9B0 / 0x0067C200, <float,EOpinionAttitudeType> 0x004ECD6B / 0x004ECDAC, <bool,EOpinionReactionType> 0x0045DF1E / 0x0045DF5E (x4);
//   the one-argument CPersistContext::Transfer<std::list<CReactionMatch*> > 0x0067BFB0 and Transfer<CReactionFrequencyTraitsArray> 0x0067B820
//   (out of line).
// Layout: engine/COpinionReactionManagerDef.h (both PDBs' type records): AttitudeBlur +0x3C, AttitudeCondition +0x48, TargetingCondition +0x54,
//   PreReactionDelay +0x60, ToleranceToBeingHit +0x6C, the four bool maps +0x78 / +0x84 / +0x90 / +0x9C, Matches +0xA8, FrequencyTraitsArray +0xAC.
// Shape: each map goes through the inline one-argument CPersistContext::TransferMap body (engine/CPersistContext.h
//   FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY, as the landed CHeroExperienceDef::Transfer 0x006D8F10): CheckCRC(""), then
//   `sub eax,2 ; je ; dec eax ; jne` on Mode (+0x18) with the load stream (+0x24) to the In serialiser and the save stream (+0x28) to Out.
// T3 nf311 binder port (agent DEF15, 2026-12-06): off the row-local CPersistContext / map / vector stand-ins (made-up struct scopes in every
//   callee spelling) onto the shared headers, so each callee binds its PDB template spelling (0x0067D6B0: the one-argument
//   ??$TransferVectorOfSubComponents@VCBlurredAttitudesDef@@@CPersistContext@@QAEXAAV?$vector@...@Z, the address's own row leaf).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CPersistContext.h"
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CBlurredAttitudesDef.h"
#include "engine/COpinionReactionManagerDef.h"

void COpinionReactionManagerDef::Transfer(CPersistContext& context)
{
    context.TransferVectorOfSubComponents(AttitudeBlur);
    context.TransferMap(AttitudeCondition);
    context.TransferMap(TargetingCondition);
    context.TransferMap(PreReactionDelay);
    context.TransferMap(ToleranceToBeingHit);
    context.TransferMap(BlockFurtherReactions);
    context.TransferMap(AllowSpeechOnNonPureAISpeaker);
    context.TransferMap(AllowWhileCarrying);
    context.TransferMap(AllowWhileFollowingPlayer);
    context.Transfer(Matches);
    context.Transfer(FrequencyTraitsArray);
}
// VC7.1 compiles a template instance in the optimize mode in force at the END of the TU (GOTCHAS 2026-11-24, nf349). The five TransferMap
// instances above are inlined into Transfer at /O2 (`sub eax,2`) and also emitted as pick-any COMDATs; the size mode here makes those copies
// the retail /Os bodies (`dec eax ; dec eax`), symeq-identical to the owners 0x0045DEE9 / 0x004ECD36, so the build gains no new variant.
#pragma optimize("s", on)
