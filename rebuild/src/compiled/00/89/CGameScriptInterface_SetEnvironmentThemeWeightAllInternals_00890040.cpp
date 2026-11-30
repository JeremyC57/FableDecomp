// CGameScriptInterface::SetEnvironmentThemeWeightAllInternals(const CCharString& theme_name, float weight) const -- look the
//   environment theme up by definition name and, when it exists, set its weight at priority 1 on each internal channel 1..4 of the
//   world's environment
// Leaf: ?SetEnvironmentThemeWeightAllInternals@CGameScriptInterface@@UBEXABVCCharString@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00890040, 67 bytes, vtable slot 663, `ret 8`.
// Callees: CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410,
//   CEnvironment::SetThemeWeight 0x006B3600 (Ego_r.pdb / FableWin.pdb ?SetThemeWeight@CEnvironment@@QAEXJJJM@Z), as Ego_r's
//   SetEnvironmentThemeWeightAllInternals 0x008CCE10 calls them (Get, GetDefGlobalIndexFromName, SetThemeWeight in the 1..4 loop).
// NF557 (2026-11-30, NAME_FIX NF554-1): was TransitionToThemeAllInternals (0x0088FF30's self, slot 658, which calls TransitionToTheme
//   0x006B3800) with a row-local CEnvironment::TransitionToTheme(int, int, long, float) bound to 0x006B3600; ported onto the headers in
//   the form of its landed sibling SetEnvironmentThemeWeightExternals 0x00890090.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENT_SETTHEMEWEIGHT
#include <string.h>
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEnvironment.h"
#include "engine/CWorld.h"

void CGameScriptInterface::SetEnvironmentThemeWeightAllInternals(const CCharString& theme_name, float weight) const
{
    long theme = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(theme_name);
    if (theme > 0)
    {
        for (long channel = 1; channel <= 4; ++channel)
            World->PEnvironment_ptr->SetThemeWeight(channel, 1, theme, weight);
    }
}
