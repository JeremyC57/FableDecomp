// CGameScriptInterface::IsHeroOnQuest() const -- whether a quest that is no vignette is between its start and finish screens
// Leaf: ?IsHeroOnQuest@CGameScriptInterface@@UBE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00891870, 11 bytes.
// Callee: 0x004B1110, on the one quest manager 0x013B89FC.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES
#include "fable_string.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CQuestManager.h"
#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::IsHeroOnQuest() const
{
    return CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().IsBetweenQuestStartAndFinishScreensIgnoringVignettes();
}
