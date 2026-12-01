// Leaf: ?OverrideMusic@CGameScriptInterface@@UBEXW4EMusicSetType@@_N1@Z
#define FABLE_RETAIL_CCHARSTRING   // these three as the landed 0x00891320 (engine/CMusicManager.h below)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NSCRIPT   // alias route: engine/CGameScriptInterface.h declares OverrideMusic under this class-model switch
#include "engine/CGameScriptInterface.h"

// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CGSIOverrideMusicEmitter model is gone and its slots carry the header names (Stop -> SetGainFader slot 46).
enum EMusicSetType { MUSIC_SET_NONE = 0 };
struct CGSIOverrideMusicCodeSection {
    unsigned char pad00[0x0c]; unsigned char useAlternate; unsigned char pad0d[0x17];
    float primaryValue; unsigned char pad28[0xbc]; float alternateValue;
};
class CUserProfileManager : public CGSIOverrideMusicCodeSection { public: static CUserProfileManager& __fastcall Get(); };   // 0x0040D2A0 ?Get@CUserProfileManager@@SIAAV1@XZ
// Naming (NF570, 2026-12-01): the World +0x6C object is the world's CMusicManager (engine/CMusicManager.h; the landed
//   EnableDangerMusic 0x00891320 reads the same word): the made-up CGSIOverrideMusicEvent stand-ins are respelled to the PDB members
//   ?SetOverridingMusicSet@CMusicManager@@QAEXJ_N@Z 0x006BDEA0 (was ?SetOverrideMusic@CGSIOverrideMusicEvent@@QAEXW4EMusicSetType@@_N@Z)
//   and ?SetCinematicOverridingMusicSet@CMusicManager@@QAEXJ@Z 0x006BDF40 (was ?AddUBYTE@CGSIOverrideMusicEvent@@QAEXE@Z).
#include "engine/CMusicManager.h"
struct CGSIOverrideMusicInner { unsigned char pad00[0x6c]; CMusicManager* event; };
#include "engine/CASoundManager.h"

void CGameScriptInterface::OverrideMusic(
    EMusicSetType musicSetType, bool enabled, bool forcePlay) const {
    const CGameScriptInterface* scriptInterface =
        reinterpret_cast<const CGameScriptInterface*>(this);
    if (enabled) {
        if (PSoundManager != 0) {
            CGSIOverrideMusicCodeSection* section = &CUserProfileManager::Get();
            float value;
            if (section->useAlternate != 0)
                value = section->alternateValue;
            else
                value = section->primaryValue;
            PSoundManager->SetGainFader(0x100, value, 500.0f);
        }
        reinterpret_cast<CGSIOverrideMusicInner*>(scriptInterface->World)
            ->event->SetCinematicOverridingMusicSet(musicSetType);
        return;
    }
    reinterpret_cast<CGSIOverrideMusicInner*>(scriptInterface->World)
        ->event->SetOverridingMusicSet(musicSetType, forcePlay);
}
