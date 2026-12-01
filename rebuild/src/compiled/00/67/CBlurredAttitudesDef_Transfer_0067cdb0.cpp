// CBlurredAttitudesDef::Transfer(CPersistContext& context) -- persist the blurred attitude list: the unnamed binary vector transfer of Attitudes (+0x3C)
// Leaf: ?Transfer@CBlurredAttitudesDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067CDB0, 16 bytes: `add ecx,3Ch ; push ecx ; mov ecx,[esp+8] ; call 0x004720C3 ; ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?Transfer@CBlurredAttitudesDef@@UAEXAAVCPersistContext@@@Z (public virtual); Ego_r's twin 0x006ADCF0
//   makes the one call, to the named ??$TransferVector@W4EOpinionAttitudeType@@@CPersistContext@@QAEXPBDAAV?$vector@...@Z (the name pushed
//   by the caller); retail's callee 0x004720C3 pushes its own "" key (the unnamed one-argument overload, NF562-8).
// Layout: engine/CBlurredAttitudesDef.h (FABLE_RETAIL_BLURRED_ATTITUDES_PASS29): Attitudes std::vector<EOpinionAttitudeType> at +0x3C
//   (sizeof 0x48). Was the row-local ?Transfer@CBlurredAttitudesDef@@QAEXPAUTarget@@@Z calling the stand-in ?Xfer@Target@@QAEXPAX@Z.
// Callee: ??$TransferVector@W4EOpinionAttitudeType@@@CPersistContext@@QAEXAAV?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@@Z
//   0x004720C3 (respelled in the same unit; DESCRIPTIVE line).
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"
#include "engine/CBlurredAttitudesDef.h"

void CBlurredAttitudesDef::Transfer(CPersistContext& context)
{
    context.TransferVector(Attitudes);
}
