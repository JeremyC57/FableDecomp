#ifndef FABLE_ENGINE_CPLAYERMANAGER_H
#define FABLE_ENGINE_CPLAYERMANAGER_H
#ifdef FABLE_RETAIL_CPLAYERMANAGER
// Retail opt-in (Codex pass 11 consolidation 2): the polymorphic retail CPlayerManager.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CBaseClassNonCopyable.h"
#ifdef FABLE_RETAIL_CPLAYERMANAGER_TYPED_PLAYERS_PASS33
#include "stlport/fable_containers.h"
#endif
class CGameDefinitionManager;
class CMainGameComponent;
class CPlayer;
class CThing;
// RTTI .?AVCPlayerManager@@ : CBaseClassNonCopyable (Ego_r TPI 0x3585d); the members of the default branch below at the same
// offsets (the vptr is the base's). Methods: the default branch's five (addresses there) plus IsThingMainPlayer (Ego_r
// 0x00445080 ?IsThingMainPlayer@CPlayerManager@@QBE_NABVCThing@@@Z) and the constructor (Ego_r 0x004460F0
// ??0CPlayerManager@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@@Z).
class CPlayerManager : public CBaseClassNonCopyable {
public:
    CPlayerManager(CMainGameComponent&,const CGameDefinitionManager&);
    bool           IsThingMainPlayer(const CThing&) const;
    CPlayer&       GetPlayer(long number);                   // 0x004498C0
    const CPlayer& GetPlayer(long number) const;             // 0x00449910
    CPlayer&       GetMainPlayer();                          // 0x00449970
    const CPlayer& GetMainPlayer() const;                    // 0x00449960
#ifdef FABLE_RETAIL_CPLAYERMANAGER_SAVEGAMESTATE
    // Opt-in (chunk 2052, row 0x0049F4C0): Ego_r.pdb ?SaveGameState@CPlayerManager@@QAEXAAVCPersistContext@@@Z, out of line at 0x00449F90.
    void SaveGameState(CPersistContext& context);                       // 0x00449F90
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_LOADGAMESTATE
    // Opt-in (chunk 2052, row 0x004A21F0): Ego_r.pdb ?LoadGameState@CPlayerManager@@QAEXAAVCPersistContext@@@Z, out of line at 0x00449E60.
    void LoadGameState(CPersistContext& context);                       // 0x00449E60
#endif
    long           GetMainPlayerNumber() const;              // 0x00449700
#ifdef FABLE_RETAIL_CPLAYERMANAGER_JOYSTICKDEVICE
    // Retail opt-in (bwf2 row 0x004830A1 CTCInGameMenu::OpenInGameMenu): Ego_r.pdb ?GetMainPlayerJoystickDeviceNumber@CPlayerManager@@QBEJXZ
    // (0x00445140, right after GetMainPlayer) = retail 0x00449980 (right after GetMainPlayer 0x00449970). Declaration only.
    long           GetMainPlayerJoystickDeviceNumber() const;  // 0x00449980
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_MULTIPLAYERCOLOUR
    // Retail opt-in (wf5, row 0x0064C869): see the default branch below. Declaration only.
    class ::CRGBColour GetMultiplayerColour(long number) const;      // 0x00449B60
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_ISMULTIPLAYERGAMEACTIVE
    // Retail opt-in (wfA2, row 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine): Ego_r.pdb / FableWin.pdb
    // ?IsMultiplayerGameActive@CPlayerManager@@QBE_NXZ, out of line in retail at 0x00449D20 (landed; the caller: `mov ecx,[esi+8] ;
    // call 0x00449D20 ; test al,al`). Declaration only: no layout change.
    bool           IsMultiplayerGameActive() const;          // 0x00449D20
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_FREEZEPLAYERCONTROLS
    // Retail opt-in (agentNF27, 2026-11-12, rows 0x00449A30 / 0x00449A50): Ego_r.pdb (0x00445230 / 0x00445280, right after
    // IsPlayerAssociatedWithJoystickDeviceNumber 0x004451E0 = retail 0x004499E0) + FableWin.pdb ?FreezePlayerControls@CPlayerManager@@QAEXJ@Z
    // and ?UnfreezePlayerControls@CPlayerManager@@QAEXJ@Z: GetPlayer(number).FreezeControls() / UnfreezeControls(). Declarations only.
    void FreezePlayerControls(long number);                          // 0x00449A30
    void UnfreezePlayerControls(long number);                        // 0x00449A50
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_DESTROYPLAYERS
private:
    // Per-TU opt-in (row 0x0044A070): Ego_r.pdb / FableWin.pdb ?DestroyPlayers@CPlayerManager@@AAEXXZ. Declaration only.
    void DestroyPlayers();                                           // 0x0044A070
#endif
private:
    CMainGameComponent*     Component;                       // +0x04
    CGameDefinitionManager* DefinitionManager;               // +0x08
#ifdef FABLE_RETAIL_CPLAYERMANAGER_TYPED_PLAYERS_PASS33
    std::vector<CPlayer*> Players;
#else
    unsigned char           Players[0xc];                    // +0x0c vector<CPlayer*>
#endif
    long                    PlayerNeutral;                   // +0x18
    long                    MainPlayer;                      // +0x1c
    unsigned char           HeroSwapPlayerScriptNames[0xc];  // +0x20 vector<CCharString>
#ifdef FABLE_RETAIL_CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL
    // Retail opt-in (row 0x00644424): declaration of 0x0044A2A0 only, under its decided name and types; off by default, no layout change.
public:
    bool GetSpiritScoreText(long, class CWideString&) const;   // 0x0044A2A0
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_GETMULTIPLAYERCOLOUR_DECL
    // Retail opt-in (row 0x00449B60): declaration of 0x00449B60 only, under its decided name and types; off by default, no layout change.
public:
    class CRGBColour GetMultiplayerColour(long player) const;   // 0x00449B60
#endif
};
FABLE_STATIC_ASSERT_AT(57, sizeof(CPlayerManager) == 0x2c);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CPlayerManager = 0x34.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CPlayerManager = 0x2c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
// Retail override (hand-added, retail class-model migration wave 6): the PDB accessor methods below, so landed rows call
// the real members instead of row-local accessor classes. Layout untouched (declarations only).
#include <stddef.h>
#include "rebuild_abi.h"

class CGameDefinitionManager;
class CMainGameComponent;
class CPlayer;

#pragma pack(push, 1)
class CPlayerManager {
public:
    void*                   __vftable;                       // +0x00 vptr, or first dword of a flattened base subobject
    CMainGameComponent*     Component;                       // +0x04
    CGameDefinitionManager* DefinitionManager;               // +0x08
    unsigned char           Players[0xc];                    // +0x0c vector<CPlayer_*,std::allocator<CPlayer_*>_>
    long                    PlayerNeutral;                   // +0x18
    long                    MainPlayer;                      // +0x1c
    unsigned char           HeroSwapPlayerScriptNames[0xc];  // +0x20 vector<CCharString,std::allocator<CCharString>_>
    // Methods (both PDBs spell all five; retail bodies read the members above):
    //   GetPlayer(n) 0x004498C0 / const 0x00449910: scan Players (+0x0c..+0x10) for the CPlayer whose +0x28 number is n,
    //     else Players[PlayerNeutral (+0x18)]; ret 4. The two bodies are byte-identical.
    //   GetMainPlayer() 0x00449970 / const 0x00449960: `mov eax,[ecx+0x1c]; push eax; call GetPlayer` (MainPlayer +0x1c);
    //     0x00449970 calls 0x004498C0 and 0x00449960 calls 0x00449910. Const/non-const pairing: Ego_r.pdb lists the five in
    //     retail address order (GetMainPlayerNumber 0x00444EE0, GetPlayer QAE 0x00444FE0, QBE 0x00445030, GetMainPlayer
    //     QBE 0x004450A0, QAE 0x004450F0), and the landed bindings agree (QAEAAV -> 0x00449970, QBEABV -> 0x00449960).
    //   GetMainPlayerNumber() const 0x00449700: `mov eax,[ecx+0x1c]; ret`.
    CPlayer&       GetPlayer(long number);                   // 0x004498C0 ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z
    const CPlayer& GetPlayer(long number) const;             // 0x00449910 ?GetPlayer@CPlayerManager@@QBEABVCPlayer@@J@Z
    CPlayer&       GetMainPlayer();                          // 0x00449970 ?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ
    const CPlayer& GetMainPlayer() const;                    // 0x00449960 ?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ
    long           GetMainPlayerNumber() const;              // 0x00449700 ?GetMainPlayerNumber@CPlayerManager@@QBEJXZ
#ifdef FABLE_RETAIL_CPLAYERMANAGER_REMOVEPLAYERCHARACTER_DECL
    // Opt-in (row 0x00449B40): Ego_r.pdb / FableWin.pdb ?RemovePlayerCharacter@CPlayerManager@@QAEXJ@Z. Declaration only.
    void RemovePlayerCharacter(long number);                         // 0x00449B40
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_MULTIPLAYERCOLOUR
    // Retail opt-in (wf5, row 0x0064C869 NPlayerGui::CDrawSpiritTargetingCursor::Draw): Ego_r.pdb (0x004456F0) / FableWin.pdb
    // ?GetMultiplayerColour@CPlayerManager@@QBE?AVCRGBColour@@J@Z, out of line at 0x00449B60 (landed; hidden result pointer, `ret 8`).
    // Declaration only (include engine/CRGBColour.h before calling it).
    class ::CRGBColour GetMultiplayerColour(long number) const;      // 0x00449B60
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_FREEZEPLAYERCONTROLS
    // Retail opt-in (agentNF27, 2026-11-12, rows 0x00449A30 / 0x00449A50): Ego_r.pdb (0x00445230 / 0x00445280, right after
    // IsPlayerAssociatedWithJoystickDeviceNumber 0x004451E0 = retail 0x004499E0) + FableWin.pdb ?FreezePlayerControls@CPlayerManager@@QAEXJ@Z
    // and ?UnfreezePlayerControls@CPlayerManager@@QAEXJ@Z: GetPlayer(number).FreezeControls() / UnfreezeControls(). Declarations only.
    void FreezePlayerControls(long number);                          // 0x00449A30
    void UnfreezePlayerControls(long number);                        // 0x00449A50
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_FLAT_CREATEPLAYERS
    // Add-only opt-in (naming agent NF289, 2026-11-23, binder 0x004166A8 CMainGameComponent::CreatePlayers): Ego_r.pdb / FableWin.pdb
    // ?CreatePlayers@CPlayerManager@@QAEXXZ (out of line at 0x0044A530, the landed self row). Declaration only: no layout change.
    void CreatePlayers();                                            // 0x0044A530
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL
    // Retail opt-in (row 0x00644424): declaration of 0x0044A2A0 only, under its decided name and types; off by default, no layout change.
public:
    bool GetSpiritScoreText(long, class CWideString&) const;   // 0x0044A2A0
#endif
#ifdef FABLE_RETAIL_CPLAYERMANAGER_GETMULTIPLAYERCOLOUR_DECL
    // Retail opt-in (row 0x00449B60): declaration of 0x00449B60 only, under its decided name and types; off by default, no layout change.
public:
    class CRGBColour GetMultiplayerColour(long player) const;   // 0x00449B60
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(113, sizeof(CPlayerManager) == 0x2c);
FABLE_STATIC_ASSERT_AT(114, offsetof(CPlayerManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(115, offsetof(CPlayerManager, Component) == 0x4);
FABLE_STATIC_ASSERT_AT(116, offsetof(CPlayerManager, DefinitionManager) == 0x8);
FABLE_STATIC_ASSERT_AT(117, offsetof(CPlayerManager, Players) == 0xc);
FABLE_STATIC_ASSERT_AT(118, offsetof(CPlayerManager, PlayerNeutral) == 0x18);
FABLE_STATIC_ASSERT_AT(119, offsetof(CPlayerManager, MainPlayer) == 0x1c);
FABLE_STATIC_ASSERT_AT(120, offsetof(CPlayerManager, HeroSwapPlayerScriptNames) == 0x20);

#endif // FABLE_RETAIL_CPLAYERMANAGER
#endif // FABLE_ENGINE_CPLAYERMANAGER_H
