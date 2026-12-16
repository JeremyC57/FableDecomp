// CInputProcessMain::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- on a press of action 0x35 in normal play (world load status 0 or 9, nothing pending, no auto-save banner) take a quick photojournal screenshot (without the HUD while Shift is held) and mark the input handled; otherwise make the console on first use, let it see the event unless it is open, and on a non-type-1 event steer the player GUI's mouse cursor for action 0x47
// Leaf: ?ProcessInput@CInputProcessMain@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// NF64 (round 7, q10652): the local IsEventButtonPressed redeclaration on the derived class is gone; the calls bind the Ego_r.pdb +
//   FableWin.pdb protected const CInputProcessGameBase member the header declares (FABLE_RETAIL_INPUTPROCESS_ZTARGET).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00687FD0, length 430 bytes (`ret 8`), /GS cookie 0x0139C8A8 / check 0x00BFE9F9.
// Callees: CInputEvent ctor 0x00A04410 / dtor 0x00A03B30 / GetType 0x00A03B40 (an unused 0x34-byte frame local, as the landed
//   CTCAssassinRush::UpdateDirectionOverride 0x007A9960); CInputProcessGameBase::IsEventGameAction 0x00687CF0 /
//   IsEventButtonPressed 0x00687A90 / GetMouseMovement 0x00687D20 (C2DVector by hidden pointer; it forwards to
//   CGamePlayerInterface::GetMouseMovement 0x004458F0); CPlayerManager::GetMainPlayer 0x00449970; CPlayer::GetPControlledCreature
//   0x00487DC0; the component map LowerBound 0x0040F020; GetAsyncKeyState (import 0x014402CC);
//   CTCPhotojournalCapture::TakeQuickScreenshotNoHud 0x0055D490 / TakeQuickScreenshot 0x0055D180; operator new 0x00BFEA1A,
//   CConsole ctor 0x009ECD80, CCountedPointer<CConsole>::Reset 0x00413520, CConsole::Get 0x00414C90, CConsole::ProcessBindKeyInput
//   0x009EA540 (a `xor al,al` stub; N1_FWD1: was spelt ProcessInput, which is 0x009EA530: Ego_r.pdb / FableWin.pdb call ProcessBindKeyInput here); CPlayerGui::UpdateMouseCursor 0x004379C0 (N1_FWD1: was the made-up MoveCursor); CProcessedInput::SetAsPerformedEvent 0x00A0D390.
// Layout: the main game component singleton 0x013B86A0 (PPlayerManager +0x1c, PWorld +0x24 as Ego_r.pdb CMainGameComponent);
//   CWorld RegionLoadStatus +0x104 and SaveGameLoadStatus +0xf8 (engine/CWorld.h, retail STLport 4.6 offsets; the landed
//   CDrawMiniMap::Update 0x0064401C reads the same +0x104 region-load stage); g_bAutoSaveProgressShown
//   0x013B89C1 and the player GUI 0x013B8790 as the landed sources name them; the console counted pointer 0x013CAA40 and
//   CConsole +0x78 open flag (descriptive) as the landed CInputProcessConsole::ProcessInput 0x00687F80; CThing component bits
//   +0x20 / map +0x44 as the landed CInputProcessQuickAccessMenu::ProcessInput 0x00690FD0 (kind 0x10E = word 8 bit 14).
// Shape: the mouse movement is a NAMED C2DVector local (retail re-takes its address with `lea` for UpdateMouseCursor); passing the
//   call result straight through pushes the returned pointer instead.
#include "fable_compiler.h"
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);
class C2DVector { public: float X, Y; C2DVector() {} };
enum EInputEventType { };   // Ego_r.pdb enum (values unused here)
class CInputEvent {
public:
    unsigned char _body[0x34];
    CInputEvent();                                 // 0x00A04410
    ~CInputEvent();                                // 0x00A03B30
    EInputEventType GetType() const;                          // 0x00A03B40
};
class CProcessedInput {
public:
    void SetAsPerformedEvent();                             // 0x00A0D390 (Ego_r 0x00B74CA0 + FableWin 0x0318F830 ?SetAsPerformedEvent@CProcessedInput@@QAEXXZ; NF33, was SetAsPerformedEvent)
};
class CTCPhotojournalCapture { public:
    void TakeQuickScreenshotNoHud();               // 0x0055D490
    void TakeQuickScreenshot();                    // 0x0055D180
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    STCEntry* m_pFirst;
    STCEntry* m_pLast;
    STCEntry* m_pEnd;
    STCEntry* LowerBound(const ETCInterfaceType& kind);   // 0x0040F020
    FABLE_FORCEINLINE CTCPhotojournalCapture* Find(long kind)
    {
        STCEntry* it = LowerBound((ETCInterfaceType)kind);
        return ((CTCPhotojournalCapture*)((it == m_pLast || kind < it->first) ? m_pLast : it)->second);
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap;
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_tcMask[8];                     // +0x20
    unsigned char _pad40[4];
    CTCMap        m_tcs;                           // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
    FABLE_FORCEINLINE CTCPhotojournalCapture* GetTC(long kind) { return m_tcs.Find(kind); }
};
class CThingPlayerCreature : public CThing { };
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                     // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CWorld { public:
    unsigned char _pad00[0xf8];
    long          SaveGameLoadStatus;              // +0xf8 ESaveGameLoadStatus
    unsigned char _padfc[0x104 - 0xfc];
    long          RegionLoadStatus;                // +0x104 ERegionLoadStatus
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PPlayerManager;                // +0x1c
    unsigned char   _pad20[4];
    CWorld*         PWorld;                        // +0x24
};
extern bool g_bAutoSaveProgressShown;              // 0x013B89C1
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void UpdateMouseCursor(const C2DVector& movement);   // 0x004379C0 (Ego_r / FableWin ?UpdateMouseCursor@CPlayerGui@@QAEXABVC2DVector@@@Z)
};
class CConsole { public:                                  // vtable 0x0129C600, 0x9c bytes
    virtual void v00();
    unsigned char _pad04[0x78 - 0x04];
    bool          IsOpen;                          // +0x78 (descriptive)
    unsigned char _body[0x9c - 0x79];
    CConsole();                                    // 0x009ECD80
    bool ProcessBindKeyInput(const CInputEvent& event);   // 0x009EA540
};
template <class T> class CTBaseSingleton {
public:
    static T& __fastcall Get();                    // 0x00414C90 (CConsole) ?Get@?$CTBaseSingleton@VCConsole@@@@SIAAVCConsole@@XZ (FableWin)
};
struct CCountedPointer_CConsole {
    CConsole* m_pObject;
    void*     m_pCount;
    void Reset(CConsole* object);                  // 0x00413520
};
extern CCountedPointer_CConsole g_pConsole;        // 0x013CAA40
class CGamePlayerInterface;
// NF55 (round 7): the class onto the shared retail CInputProcessGameBase (engine/CInputProcessGameBase.h ZTARGET), whose
// IsEventGameAction(EGameAction, const CInputEvent&) const is the Ego_r spelling (PGamePlayerInterface +0x24 is the base's member);
// slot 0 is CAInputProcess's virtual destructor.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#include "engine/EGameAction.h"
#include "engine/CInputProcessGameBase.h"
class CInputProcessMain : public CInputProcessGameBase {
public:
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void ProcessInput(const CInputEvent& event, CProcessedInput& processed);   // slot 4
    C2DVector GetMouseMovement(const CInputEvent& event);             // 0x00687D20
};

void CInputProcessMain::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    CInputEvent unused;
    if (IsEventGameAction(GAME_ACTION_TAKE_PHOTO_FOR_PHOTOJOURNAL, event) && IsEventButtonPressed(event) && CMainGameComponent::Get()) {
        CWorld* world = CMainGameComponent::Get()->PWorld;
        if ((world->RegionLoadStatus == 0 || world->RegionLoadStatus == 9) && world->SaveGameLoadStatus == 0
            && !g_bAutoSaveProgressShown) {
            CThing* hero = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().GetPControlledCreature();
            if (hero->HasTC(0x10e)) {
                CTCPhotojournalCapture* capture = hero->GetTC(0x10e);
                if (GetAsyncKeyState(0x10) < 0) {
                    capture->TakeQuickScreenshotNoHud();
                    processed.SetAsPerformedEvent();
                } else {
                    capture->TakeQuickScreenshot();
                    processed.SetAsPerformedEvent();
                }
                return;
            }
        }
    }
    if (!g_pConsole.m_pObject)
        g_pConsole.Reset(new CConsole());
    if (g_pConsole.m_pObject->IsOpen)
        return;
    if (CTBaseSingleton<CConsole>::Get().ProcessBindKeyInput(event))
        processed.SetAsPerformedEvent();
    if (event.GetType() == 1)
        return;
    if (IsEventButtonPressed(event))
        IsEventGameAction(GAME_ACTION_INTERACT, event);
    else if (IsEventGameAction(GAME_ACTION_MOVE_MOUSE_ON_GUI, event)) {
        C2DVector movement = GetMouseMovement(event);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMouseCursor(movement);
    }
}