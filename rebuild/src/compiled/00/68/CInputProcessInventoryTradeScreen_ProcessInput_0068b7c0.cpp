// CInputProcessInventoryTradeScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- refresh the process (own virtual slot 9), then route input to the front end and the hero's inventory map (component 0x1B): pressed / held / released menu actions become front-end events, held action 0x48 queues a close-inventory game event, released d-pad actions zoom (front-end slot 38) or pan the map, mouse moves update the cursor and the wheel scrolls the menu
// Leaf: ?ProcessInput@CInputProcessInventoryTradeScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068B7C0, length 1111 bytes, `ret 8`.
// Callees: CPlayer::GetPControlledCreature @ 0x00487DC0, CVectorMap LowerBound @ 0x0040F020, CInputProcessGameBase::
//   IsEventButtonPressed @ 0x00687A90 / IsEventButtonReleased @ 0x00687BD0 / IsEventButtonHeld @ 0x00687B30 /
//   IsEventGameAction @ 0x00687CF0, NUISystem::CManager::GetInstance @ 0x0041E5F2 (+ slot 0 SendEvent, slot 38
//   +0x98, ScrollMenu @ 0x0041DA2D), CPlayerManager::GetMainPlayerNumber @ 0x00449700, CMainGameComponent::AddGameEvent
//   @ 0x0041649C (on 0x013B86A0), CTCInventoryMap::PanMap @ 0x005FB140, CInputEvent::GetWheelDelta @ 0x00A03BB0,
//   floor @ 0x00689370, CProcessedInput::SetAsPerformedEvent @ 0x00A0D390, __security_check_cookie @ 0x00BFE9F9.
// GS note: /GS -- the CGameEvent's 32-byte data array gives the cookie frame.
// Layout: engine/CInputProcessGameBase.h layout (MyPlayer +0x18), modelled locally because the process's own slot-9 virtual is
//   called (the header's vptr is a plain word), as the landed CInputProcessInventoryStatsScreen::ProcessInput 0x00689C40;
//   byte-twin of CInputProcessInventoryMapScreen::ProcessInput 0x0068AE30 apart from the Refresh call; the game event, mouse position and component-map
//   lookups as the landed siblings CInputProcessQuestCompletionUI::ProcessInput 0x00691130 and
//   CTCInventoryBase::AddCloseInventoryEvent 0x005BC527.
#include "fable_compiler.h"
#include "engine/EGameAction.h"
class CInputEvent;
class CPlayer;
class CInputProcessGameBase {                      // engine/CInputProcessGameBase.h layout
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Refresh();                        // slot 9 (+0x24)
    unsigned char _pad04[0x14];                    // +0x04 CAInputProcess .. World
    CPlayer*      MyPlayer;                        // +0x18
    unsigned char _pad1c[0x0c];                    // +0x1C DefinitionManager .. PGamePlayerInterface
    // NF55 (round 7): the base-class query, Ego_r.pdb / FableWin.pdb
    // ?IsEventGameAction@CInputProcessGameBase@@QBE_NW4EGameAction@@ABVCInputEvent@@@Z (0x00687CF0; engine/CInputProcessGameBase.h
    // ZTARGET declares the same), moved here from the derived class's local `long` redeclaration; actions from engine/EGameAction.h.
    bool IsEventGameAction(EGameAction action, const CInputEvent& event) const;   // 0x00687CF0
protected:
    // NF64 (round 7, q10652): the button queries, moved here from the derived class's local public non-const redeclarations, as
    // Ego_r.pdb / FableWin.pdb spell them (?IsEventButton{Pressed,Held,Released}@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z,
    // protected const; engine/CInputProcessGameBase.h ZTARGET / MOVEMENT declare the same).
    bool IsEventButtonPressed(const CInputEvent& event) const;        // 0x00687A90
    bool IsEventButtonHeld(const CInputEvent& event) const;       // 0x00687B30
    bool IsEventButtonReleased(const CInputEvent& event) const;           // 0x00687BD0
};
struct CMousePosition {
    float X, Y;
    CMousePosition() {}
    CMousePosition(float x, float y) : X(x), Y(y) {}
    CMousePosition(const CMousePosition& other) : X(other.X), Y(other.Y) {}
};
class CInputEvent {
public:
    unsigned char  _pad00[0x0c];
    CMousePosition Position;                       // +0x0C
    float GetWheelDelta() const;                   // 0x00A03BB0
};
class CProcessedInput {
public:
    void SetAsPerformedEvent();                             // 0x00A0D390 (Ego_r 0x00B74CA0 + FableWin 0x0318F830 ?SetAsPerformedEvent@CProcessedInput@@QAEXXZ; NF33, was SetAsPerformedEvent)
};
float __cdecl floor(float value);                  // 0x00689370 (float overload of MSVCR71 floor; first landed as ceil)
namespace NUISystem {
class CManager {
public:
    virtual void SendEvent(long event);            // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual void SetZoomDirection(const CMousePosition& direction);   // slot 38 (+0x98)
    unsigned char  _pad04[0xac];
    CMousePosition MousePosition;                  // +0xB0
    void SetMousePosition(CMousePosition& position) { MousePosition = position; }
    void ScrollMenu(long amount);                  // 0x0041DA2D
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
};
}
struct CMemoryBuffer {
    void Copy(unsigned long length, const void* data);   // 0x009F1760
};
class CGameEvent : public CMemoryBuffer { public:
    long          Type;                           // +0x00
    signed char   Player;                         // +0x04
    unsigned char Data[32];                       // +0x05
    unsigned char EndPos;                         // +0x25
    bool          Valid;                          // +0x26
    bool          Replacement;                    // +0x27
    CGameEvent(long type) : Type(type), Player(-1), EndPos(0), Valid(true), Replacement(false) { }
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PlayerManager;                // +0x1C
    void AddGameEvent(const CGameEvent& event);   // 0x0041649C
};
class CTCInventoryMap { public:
    void PanMap(CMousePosition direction);        // 0x005FB140
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:                                    // the thing's component map at +0x44
    STCEntry* m_pFirst;
    STCEntry* m_pLast;
    STCEntry* m_pEnd;
    STCEntry* LowerBound(const ETCInterfaceType& kind);   // 0x0040F020
    FABLE_FORCEINLINE CTCInventoryMap* Find(long kind)
    {
        STCEntry* it = LowerBound((ETCInterfaceType)kind);
        return ((CTCInventoryMap*)((it == m_pLast || kind < it->first) ? m_pLast : it)->second);
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap;
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_tcMask[9];                     // +0x20
    CTCMap        m_tcs;                           // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
    FABLE_FORCEINLINE CTCInventoryMap* GetTC(long kind) { return m_tcs.Find(kind); }
};
class CThingPlayerCreature : public CThing { };
class CPlayer {
public:
    CThingPlayerCreature* GetPControlledCreature() const;                     // 0x00487DC0
};
class CInputProcessInventoryTradeScreen : public CInputProcessGameBase {
public:
    CMousePosition GetMousePosition(const CInputEvent& event) const { return event.Position; }
    virtual void ProcessInput(const CInputEvent& event, CProcessedInput& processed);
};

void CInputProcessInventoryTradeScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    Refresh();
    CTCInventoryMap* map = 0;
    CThing* hero = MyPlayer->GetPControlledCreature();
    if (hero->HasTC(0x1b))
        map = hero->GetTC(0x1b);
    if (IsEventButtonPressed(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(0x1a);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(5);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event))
            NUISystem::CManager::GetInstance()->SendEvent(6);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event))
            NUISystem::CManager::GetInstance()->SendEvent(7);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UP, event))
            NUISystem::CManager::GetInstance()->SendEvent(0);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_DOWN, event))
            NUISystem::CManager::GetInstance()->SendEvent(1);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event))
            NUISystem::CManager::GetInstance()->SendEvent(5);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event))
            NUISystem::CManager::GetInstance()->SendEvent(4);
        else
            return;
    } else if (IsEventButtonReleased(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(0x1c);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(0x1d);
        else if (IsEventGameAction(GAME_ACTION_TOGGLE_LIVE_GUI, event)) {
            CGameEvent closeEvent(0x1b);
            closeEvent.Player = (signed char)CMainGameComponent::Get()->PlayerManager->GetMainPlayerNumber();
            CMainGameComponent::Get()->AddGameEvent(closeEvent);
        } else
            return;
    } else if (IsEventButtonHeld(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(0x1f);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SendEvent(0x20);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event))
            NUISystem::CManager::GetInstance()->SendEvent(6);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event))
            NUISystem::CManager::GetInstance()->SendEvent(7);
        else if (IsEventGameAction(GAME_ACTION_ZOOM_MAP_IN, event)) {
            CMousePosition zoom(1.0f, 1.0f);
            NUISystem::CManager::GetInstance()->SetZoomDirection(zoom);
            NUISystem::CManager::GetInstance()->SendEvent(0xc);
        } else if (IsEventGameAction(GAME_ACTION_ZOOM_MAP_OUT, event)) {
            CMousePosition zoom(-1.0f, -1.0f);
            NUISystem::CManager::GetInstance()->SetZoomDirection(zoom);
            NUISystem::CManager::GetInstance()->SendEvent(0xd);
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_UP, event)) {
            if (map)
                map->PanMap(CMousePosition(0.0f, -1.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_DOWN, event)) {
            if (map)
                map->PanMap(CMousePosition(0.0f, 1.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_LEFT, event)) {
            if (map)
                map->PanMap(CMousePosition(-1.0f, 0.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_RIGHT, event)) {
            if (map)
                map->PanMap(CMousePosition(1.0f, 0.0f));
        } else
            return;
    } else if (IsEventGameAction(GAME_ACTION_MOVE_MOUSE_ON_GUI, event)) {
        CMousePosition position = GetMousePosition(event);
        NUISystem::CManager::GetInstance()->SetMousePosition(position);
        NUISystem::CManager::GetInstance()->SendEvent(0x19);
    } else if (IsEventGameAction(GAME_ACTION_SCROLL_MENU, event))
        NUISystem::CManager::GetInstance()->ScrollMenu((long)floor(event.GetWheelDelta() * 0.008333334f));
    else
        return;
    processed.SetAsPerformedEvent();
}