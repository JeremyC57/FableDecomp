// CTCInventoryExperience::OnSerialise(CPersistContext& context, bool) -- persist OpenedExperienceSpending and TutorialsPlayed
// Leaf: ?OnSerialise@CTCInventoryExperience@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00578797, length 49 bytes.
// Callees: CPersistContext::Transfer<bool> @ 0x004107C0 (the manifest label "CEngineSceneGrid::GetCellBoundingBox" is propagated: the callee builds a one-byte
// temporary), CPersistContext::Transfer<signed char> @ 0x0049B8D0. Strings @ 0x0124F298 / 0x0124F288. Shape: the context is re-read from the stack for each
// call (ecx is clobbered by the first), the first member address is a `lea`, the second an `add esi,248h` (esi is dead afterwards); the second argument is unused.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)

void CTCInventoryExperience::OnSerialise(CPersistContext& context, bool)
{
    context.Transfer("OpenedExperienceSpending", OpenedExperienceSpending);
    context.TransferVector("TutorialsPlayed", TutorialsPlayed);
}
