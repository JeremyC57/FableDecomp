// CTCInGameMenu::CloseInGameMenu() -- restores the sound volumes, books the paused time, tears down the menu UI, plays the close sound and, when the inventory was asked for, queues the open-inventory game event
// Leaf: ?CloseInGameMenu@CTCInGameMenu@@QAEXXZ
// Leaf: CloseInGameMenu
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047D78B, 600 bytes; frame-pointer size TU
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CGameState model is gone and its slots carry the header names (SetCategoryVolume -> SetGainFader slot 46).
// (`#pragma optimize("y", off)` + `optimize("s", on)`, as the landed CloseInGameMenuPC 0x0047DBB8) with /GS (the game
// event's data array gets the cookie 0x0139C8A8, __security_check_cookie @ 0x00BFE9F9).
// Callees: CTBaseSingleton<CUserProfileManager>::Get() @ 0x0040D2A0 with the same-TU inline GetSoundVolume 0x0047CFC2 /
//          GetDialogueVolume 0x0047CFD3, the game state (0x013B8394) slot 46 (+0xB8, category volume), the 3D engine's
//          slot 76 (+0x130) through CMainGameComponent::Get() (0x013B86A0) ->PDisplayEngine (+0x28) ->Engine3D (+0x2C) and slot
//          56 (+0xE0), CTCBase::GetWorld() @ 0x00686A70, CWorld::GetFrame() @ 0x0049D870, GFGetTime() @ 0x009E1BC0,
//          the components' deleting destructors (slot 0), vector<CComponent*>::erase @ 0x00485AA7,
//          NUISystem::CManager::GetInstance() @ 0x0041E5F2 (slots 6, 29, 37, 40 and 42), the UI list clear @ 0x004855A3 on
//          0x013B8A98, CPlayerGui::Open() @ 0x004374B0 ((&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790), CTCBase::GetPlayerManager() @ 0x00686D40,
//          CPlayerManager::GetMainPlayer() @ 0x00449970, CPlayer::GetPControlledCreature() @ 0x00487DC0,
//          IS_THING_ALIVE<CThing*> @ 0x0043DBD0, CMemoryBuffer::Copy @ 0x009F1760, CMainGameComponent::AddGameEvent
//          @ 0x0041649C, NUISystem::CManager::OnCloseMenus @ 0x0041D165 (both PDBs; was the descriptive ResetMenus, NF218 q12384).
// Shape: the volume getters are the same-TU inline profile accessors (called after Get(), before the game state load);
// the world pointer is a named local taken before GFGetCurrentFrame(); the hero is a const reference to the call result
// (keeps the dead `Player = -1` store, as in the landed CloseInGameMenuViaGameEvent); the event payload is AddLong(4).
// Layout: retail CTCInGameMenu (12-byte containers; engine/CTCInGameMenu.h carries PDB offsets): InGameMenuOpen +0x0C,
// Components +0x58, CurStartPauseTime +0x68, AccumulativePausedTime +0x70, OpenInventory +0xA8 (PDB +0xC8),
// PVideoOptionsNotAcceptedDialog +0xB0, PVideoOptionsChangedDialog +0xB4; CWorld::FrameStarted3DRendering +0x8C.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"                // std::list: _List_base::clear 0x004855A3 stays out of line
#pragma optimize("y", off)
#pragma optimize("s", on)

double __fastcall GFGetTime();                       // 0x009E1BC0

class CUserProfileManager { public:
    unsigned char _pad00[0xC];
    bool  UseNewProfileValues;                       // +0x0C
    unsigned char _pad0d[0x24 - 0xD];
    float SoundVolume;                               // +0x24
    unsigned char _pad28[0x4];
    float DialogueVolume;                            // +0x2C
    unsigned char _pad30[0xE4 - 0x30];
    float SoundVolumeNewProfile;                     // +0xE4
    unsigned char _pade8[0x4];
    float DialogueVolumeNewProfile;                  // +0xEC
    static CUserProfileManager& __fastcall Get();    // 0x0040D2A0 CTBaseSingleton<CUserProfileManager>::Get
    float GetSoundVolume() const { return UseNewProfileValues ? SoundVolumeNewProfile : SoundVolume; }        // 0x0047CFC2
    float GetDialogueVolume() const { return UseNewProfileValues ? DialogueVolumeNewProfile : DialogueVolume; }  // 0x0047CFD3
};

#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
#include "engine/CASoundManager.h"

class CIEngine { public:
    V10(0) V10(1) V10(2) V10(3) V10(4)
    virtual void v500(); virtual void v501(); virtual void v502(); virtual void v503(); virtual void v504(); virtual void v505();
    virtual void SetCameraMoved(bool fastMode, bool moved);   // slot 56 (+0xE0)
    virtual void v570(); virtual void v571(); virtual void v572(); virtual void v573(); virtual void v574(); virtual void v575();
    virtual void v576(); virtual void v577(); virtual void v578(); virtual void v579();
    virtual void v670(); virtual void v671(); virtual void v672(); virtual void v673(); virtual void v674(); virtual void v675();
    virtual void v676(); virtual void v677(); virtual void v678();
    virtual void SetEngineFlag76(bool on);           // slot 76 (+0x130)
};
#undef V10

struct CMemoryBuffer {
};
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x009F1760 ?AddData@CGameEvent@@QAEXJPBX@Z (was ?Copy@CMemoryBuffer@@QAEXKPBX@Z)
class CGameEvent : public CMemoryBuffer { public:
    long          Type;                              // +0x00
    signed char   Player;                            // +0x04
    unsigned char Data[32];                          // +0x05
    unsigned char EndPos;                            // +0x25
    bool          Valid;                             // +0x26
    bool          Replacement;                       // +0x27
    CGameEvent(long type) : Type(type), Player(-1), EndPos(0), Valid(true), Replacement(false) { }
    void AddLong(long value) { reinterpret_cast<CGameEvent*>(this)->AddData(sizeof(value), &value); }
 public: void AddData(long, void const*); };
class CDisplayEngine { public:
    unsigned char _pad00[0x2C];
    CIEngine*     Engine3D;                          // +0x2C
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x28];
    CDisplayEngine* PDisplayEngine;                  // +0x28 scoped_ptr
    void AddGameEvent(const CGameEvent& event);      // 0x0041649C
};

#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public:
};
class CThingPlayerCreature : public CThingCreatureBase { };
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;         // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CWorld { public:
    unsigned char _pad00[0x8C];
    long          FrameStarted3DRendering;           // +0x8C
public:
    static long __fastcall GetFrame();   // 0x0049D870
};

struct CRefCounted {
    long m_count;
    FABLE_FORCEINLINE void DecRef() { --m_count; }
    FABLE_FORCEINLINE long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                          // slot 1
};
struct CDefBase : CDefVirtual, CRefCounted {
    FABLE_FORCEINLINE void ReleaseTemporary() { DecRef(); if (GetRefCount() == 0) Destroy(); }
};
struct CUISound;
struct CUIIconsDef : CDefBase {
    unsigned char _pad_0x08[0x1A0];
    CUISound*     CloseMenuSound_1a8;                // +0x1A8 (not identified)
};
struct CIconsDefPointer {                            // CDefPointer<const NUISystem::CUIIconsDef>
    CUIIconsDef* Object;
    CIconsDefPointer() {}
    FABLE_FORCEINLINE ~CIconsDefPointer() { if (Object) Object->ReleaseTemporary(); }
    CUIIconsDef* operator->() const { return Object; }
};
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT     // NUISystem::CList::GPreviousSelected and its public getter
#include "engine/NUISystem_CList.h"
namespace NUISystem {
class CManager { public:
    virtual void m00(); virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04(); virtual void m05();
    virtual void ResetA();                           // slot 6 (+0x18)
    virtual void m07(); virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11(); virtual void m12();
    virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18();
    virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24();
    virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28();
    virtual void ResetB();                           // slot 29 (+0x74)
    virtual void m30(); virtual void m31(); virtual void m32(); virtual void m33(); virtual void m34(); virtual void m35();
    virtual void m36();
    virtual void ResetC();                           // slot 37 (+0x94)
    virtual void m38(); virtual void m39();
    virtual void PlayUISound_0041d0a8(CUISound* const& sound, bool flag);   // slot 40 (+0xA0)
    virtual void m41();
    virtual CIconsDefPointer GetIconsDef();          // slot 42 (+0xA8)
    static CManager* __fastcall GetInstance();       // 0x0041E5F2
    static void __fastcall OnCloseMenus();           // 0x0041D165 (Ego_r 0x0042D999 / FableWin 0x01B101F9 ?OnCloseMenus@CManager@NUISystem@@SIXXZ)
};
}
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public: void Open(); };                  // 0x004374B0 (Ego_r.pdb CPlayerGui::Open)

struct CComponentVector;
struct CComponentVector {                            // retail 12-byte STLport vector<NUISystem::CComponent*>
    NUISystem::CComponent** _M_start;
    NUISystem::CComponent** _M_finish;
    NUISystem::CComponent** _M_end_of_storage;
    NUISystem::CComponent** begin() { return _M_start; }
    NUISystem::CComponent** end() { return _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
    NUISystem::CComponent*& operator[](unsigned long n) { return *(begin() + n); }
    void clear() { ((std::vector<NUISystem::CComponent*>*)this)->erase(begin(), end()); }   // 0x00485AA7
};
struct CYesNo;
enum { GAME_EVENT_OPEN_INVENTORY = 0x1A };
class CTCBase
{
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCInGameMenu : public CTCBase { public:
    void*            __vftable;                      // +0x00
    void*            ParentThing;                    // +0x04 CTCBase
    unsigned char    _pad_0x08[0x04];
    bool             InGameMenuOpen;                 // +0x0C
    unsigned char    _pad_0x0d[0x4B];
    CComponentVector Components;                     // +0x58 (PDB +0x68)
    long             LoadGameIndex;                  // +0x64
    double           CurStartPauseTime;              // +0x68
    double           AccumulativePausedTime;         // +0x70
    unsigned char    _pad_0x78[0x30];
    bool             OpenInventory;                  // +0xA8 (PDB +0xC8)
    unsigned char    _pad_0xa9[0x07];
    CYesNo*          PVideoOptionsNotAcceptedDialog; // +0xB0
    CYesNo*          PVideoOptionsChangedDialog;     // +0xB4
    void CloseInGameMenu();
};

void CTCInGameMenu::CloseInGameMenu()
{
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
        PSoundManager->SetGainFader(0x40, CUserProfileManager::Get().GetDialogueVolume(), 0.0f);
        PSoundManager->SetGainFader(0x80, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
    }
    CMainGameComponent::Get()->PDisplayEngine->Engine3D->SetEngineFlag76(true);
    CWorld* world = (&GetWorld());
    world->FrameStarted3DRendering = CWorld::GetFrame();
    AccumulativePausedTime += GFGetTime() - CurStartPauseTime;
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    PVideoOptionsNotAcceptedDialog = 0;
    PVideoOptionsChangedDialog = 0;
    NUISystem::CManager::GetInstance()->ResetA();
    NUISystem::CManager::GetInstance()->ResetB();
    NUISystem::CList::GetPreviousSelected().clear();                                           // CList::ClearPreviousSelected 0x0048573D expanded
    NUISystem::CManager::GetInstance()->ResetC();
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Open();
    InGameMenuOpen = false;
    NUISystem::CManager* owner = NUISystem::CManager::GetInstance();
    NUISystem::CManager::GetInstance()->PlayUISound_0041d0a8(owner->GetIconsDef()->CloseMenuSound_1a8, true);
    CMainGameComponent::Get()->PDisplayEngine->Engine3D->SetCameraMoved(false, false);
    if (OpenInventory) {
        CThingPlayerCreature* const& hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE(hero)) {
            CGameEvent event(GAME_EVENT_OPEN_INVENTORY);
            event.Player = hero->GetPlayerNumber();
            event.AddLong(4);
            CMainGameComponent::Get()->AddGameEvent(event);
        }
        OpenInventory = false;
    }
    NUISystem::CManager::OnCloseMenus();
}
