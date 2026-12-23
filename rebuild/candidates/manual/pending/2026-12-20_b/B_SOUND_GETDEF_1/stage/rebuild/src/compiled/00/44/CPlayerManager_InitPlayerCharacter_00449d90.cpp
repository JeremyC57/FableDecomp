// Leaf: ?InitPlayerCharacter@CPlayerManager@@QAEX_N@Z
// CPlayerManager::InitPlayerCharacter(bool) -- give the main player its character: the creature named by the PLAYER_HERO player def's CharacterDef, or CREATURE_HERO when that def is missing
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00449D90, length 208 bytes (+ int3 padding), `ret 4`.
// Identity: Ego_r.pdb `?InitPlayerCharacter@CPlayerManager@@QAEX_N@Z` (the bool is not read here).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
// CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&) 0x009AD410,
// CDefinitionManager::GetDef<CPlayerDef>(long, CDefPointer<const CPlayerDef>*) 0x0044BA90 (catalogued under a
// propagated CThingPhysicalSwitchDef instantiation name), CDefinitionManager::GetDefNameFromGlobalIndex(long)
// 0x009ACCC0 (CDefString by hidden pointer), CDefStringTable::GetString(CDefString) 0x009D49B0 on GDefStringTable
// 0x013CA828 (CCharString by hidden pointer), CPlayerManager::GetPlayer(long) 0x004498C0,
// CPlayer::InitCharacterAs(const CCharString&) 0x0048A070.
// Layout: DefinitionManager +0x08, MainPlayer +0x1C (engine/CPlayerManager.h has the PDB's 16-byte Players vector, so
// MainPlayer sits at +0x20 there; retail vectors are 12 bytes); CPlayerDef::CharacterDef +0x3C (PDB +0x40).
// Shape: "PLAYER_HERO" reaches GetDefGlobalIndexFromName as an implicit conversion temporary (re-addressed with lea).
// GetDef fills a plain zeroed out slot; its object is taken once into a holder (edi) whose destructor releases it
// (null test + `dec [edi+4] ; jne ; call [vtable+4]`) after either arm, and the dead out slot is reused for the
// character name. Each arm builds its own name in the same slot, so the GetPlayer/InitCharacterAs tail and the
// name's destructor are shared.
// Retry 10b: the same-TU GetDef<CPlayerDef> body (operator=-shaped out assignment) plus the definition manager read through
//   an inline GetDefinitionManager() accessor give retail's register use and frame packing.
// Name fix (agentNF5 2026-11-10): CDefStringTable::GetString 0x009D49B0 is ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (Ego_r.pdb / FableWin.pdb): const, takes the long table index (the CDefString's one word).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CPlayerDef.h"

class CPlayer { public:
    void InitCharacterAs(const CCharString& name);      // 0x0048A070
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004498C0 ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z (was ?GetPlayer@CPlayerManager@@QAEPAVCPlayer@@J@Z)
class CPlayerManager { public:
    void*                   __vftable;
    class CMainGameComponent* Component;               // +0x04
    CGameDefinitionManager* DefinitionManager;          // +0x08
    CGameDefinitionManager* GetDefinitionManager() const { return DefinitionManager; }
    unsigned char           Players[0x0c];              // +0x0c vector<CPlayer*>
    long                    PlayerNeutral;              // +0x18
    long                    MainPlayer;                 // +0x1c
    CPlayer& GetPlayer(long);                    // 0x004498C0
    void InitPlayerCharacter(bool fromSave);
};

void CPlayerManager::InitPlayerCharacter(bool fromSave)
{
    (void)fromSave;
    CDefPointer<const CPlayerDef> playerDef;
    long index = GetDefinitionManager()->GetDefGlobalIndexFromName("PLAYER_HERO");
    bool found = GetDefinitionManager()->GetDef(index, &playerDef);
    if (found) {
        CCharString characterName = GetDefinitionManager()->GetDefNameFromGlobalIndex(playerDef->CharacterDef).GetString();
        GetPlayer(MainPlayer).InitCharacterAs(characterName);
    } else {
        CCharString characterName("CREATURE_HERO", -1);
        GetPlayer(MainPlayer).InitCharacterAs(characterName);
    }
}
