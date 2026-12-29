// CPlayerGui::GetButtonAlpha(long button, bool applyButtonAlpha, bool special, bool contextSensitive) -- alpha of a HUD button: the normal/special swap fade (|scale| or 1 - |scale|), else the player character's context-sensitive inventory fade, optionally times the button's own ability / quick-access alpha
// Leaf: ?GetButtonAlpha@CPlayerGui@@QBEMJ_N00@Z
// Naming wave 35c (queue land0411j 0x00487B70): calls 0x00487B70 as CPlayer::GetPPlayerCharacterThing() const (Ego_r.pdb ?GetPPlayerCharacterThing@CPlayer@@QBEPAVCThing@@XZ; was GetPlayerCharacter).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00439AB0, length 242 bytes, `ret 0x10`.
// Callees: CPlayerManager::GetMainPlayer 0x00449970 (PlayerManager +0x08), CPlayer::GetPPlayerCharacterThing() const 0x00487B70
// (`PlayerCharacter.GetPItem()`; propagated label "_Cons_val<...>"), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// const 0x004365B0 (TC 0x11 = word 0 bit 17, the inventory), CTCInventory::GetContextSensitiveFadeAlpha(long)
// 0x00581D2A. Float 1.0f @ 0x0122DED8.
// Layout (engine/CPlayerGui.h, retail offsets): AbilityButtonsAlpha
// (vector<float>) +0x260, QuickAccessButtonsAlpha +0x26c, AbilityButtonScale +0x278, NormalToSpecial +0x27c,
// SpecialToNormal +0x27d.
// Shape: the creature path's fall-back leaves through `goto done` to the shared final `return alpha` -- alpha is
// then a merged value live across the calls, so VC spills it once at entry (`fst [esp]`, the `push ecx` word) and
// reloads it there; a direct `return alpha` there is constant-folded to a fresh `fld 1.0`, and assigning the fade
// result to alpha moves the reload block. The tail multiply is shared by the fade and plain paths.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CPLAYERGUI_ABILITYBUTTONS_DRAW
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_UPDATEMONEY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/NPlayerGui_CScriptScreenText.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/CFadeInFadeOutBase.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/CTCInventory.h"extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

float CPlayerGui::GetButtonAlpha(long button, bool applyButtonAlpha, bool special, bool contextSensitive) const
{
    float alpha = 1.0f;
    if (NormalToSpecial || SpecialToNormal) {
        alpha = (float)fabs(AbilityButtonScale);
        if (!special)
            alpha = 1.0f - alpha;
    } else if (contextSensitive && !applyButtonAlpha) {
        const CThing* character = PlayerManager->GetMainPlayer().GetPPlayerCharacterThing();
        if (character && !character->IsDead()) {
            const CTCInventory* inventory;
            if (character->PeekTC(TCI_INVENTORY, &inventory))
                return inventory->GetContextSensitiveFadeAlpha(button);
        }
        goto done;
    }
    if (applyButtonAlpha) {
        if (special)
            return alpha * AbilityButtonsAlpha[button];
        return alpha * QuickAccessButtonsAlpha[button];
    }
done:
    return alpha;
}
