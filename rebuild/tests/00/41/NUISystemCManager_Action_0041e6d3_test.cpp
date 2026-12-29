// Behaviour test for NUISystem::CManager::Action(CCountedPointer<CAction>&) (Fable.exe 0x0041E6D3, 35,651 bytes): the head and
// the cases whose source shape changed in the session that matched the row, over a portable model of the UI manager, the game
// component, the hero's components and the action parameters. Each case body is a copy of the row's logic (std::list walks
// written as index walks over a parameter array, CWideString as a char text). Checks:
//  - an invalid action does nothing; with no game component the action goes to the front end first, then to the switch;
//  - CLOSE_TELEPORT_MENU (falls into default:), CLOSE_MENU: AddCloseInventoryEvent on the player's map / inventory component
//    only when the player, the component and its pointer exist; an unknown action type does nothing;
//  - CHEAT_MORALITY / CHEAT_RENOWN: SetMorality((long)(GetMoralityMax() * f)) / ForceRenownLevelTo((long)(RenownMaxLevel * f))
//    (truncating), then the hero's inventory closes when the hero has one (MORALITY ends with `return;`, RENOWN with `break;`);
//  - POP_MAP_STATE: the removed quest's state (position + 8) is dropped, the later states move down one, and the map changes to
//    that state when something moved, else to the one before it; nothing happens when the state is not in the map;
//  - PLAY_MOVIE, SCROLL_ACTIVE_LIST_UP / DOWN (delta 0,-25 / 0,+25), MOVE_COMPONENT (last three parameters, needs three),
//    CHANGE_ALPHA (each SLONG sets the alpha used by the components after it, default 0xFF), the ITEM_ASSIGN_* slots 2/3/1/0,
//    TELEPORT (needs a thing and a valid teleport; counts the teleport in the hero's stats), OPEN_PC_SKILLS_MENU (event 0x46 for the main player),
//    CONSTRUCT_STYLE_CARDS_LIST (only when the screen has no STYLE_CARDS_LIST child), ASSIGN_SPELL_TO_ITEM_SLOT_PC (plain v
//    swapping assignment of the spell's ABXY priority, then the spell to assign is cleared).
// Plain C++98 (VC7.1 and g++). This part holds a copy of the logic. The second part runs the row's own function from its object: AUGMENT and LOAD_WEAPON_DESC,
// the two cases that call GetSubDef<CObjectAugmentationsDef> 0x0042AF9E and GetSubDef<CWeaponDef> 0x0042B1A6, and ASSIGN_SPELL_PC, which
// calls AssignAbilityPC 0x005F0DC5 or AssignAbilitySwappingPC 0x005F4519.
#include <cstdio>
#include <cstring>
namespace Logic {            // the model has classes with the names of the row's: apart from them in the link

// ---- call log ---------------------------------------------------------------------------------------------------------------
static char Calls[64][96];
static int NumCalls = 0;
static void Note(const char* text) { if (NumCalls < 64) std::strcpy(Calls[NumCalls++], text); }
static void Note1(const char* name, long a) { char b[96]; std::sprintf(b, "%s %ld", name, a); Note(b); }
static void Note2(const char* name, long a, long b2) { char b[96]; std::sprintf(b, "%s %ld %ld", name, a, b2); Note(b); }
static void NoteF(const char* name, float x, float y, float t) { char b[96]; std::sprintf(b, "%s %.2f %.2f %.2f", name, x, y, t); Note(b); }
static void Reset() { NumCalls = 0; }
static int Failures = 0;
static void Expect(const char* what, const char* const* want, int n)
{
    bool ok = NumCalls == n;
    for (int i = 0; ok && i < n; ++i)
        ok = std::strcmp(Calls[i], want[i]) == 0;
    if (!ok) {
        ++Failures;
        std::printf("mismatch in %s:\n", what);
        for (int j = 0; j < NumCalls; ++j) std::printf("  got  %s\n", Calls[j]);
        for (int k = 0; k < n; ++k) std::printf("  want %s\n", want[k]);
    }
}
#define EXPECT(what, list) Expect(what, list, (int)(sizeof(list) / sizeof(list[0])))
static const char* const NOTHING[1] = { "" };
static void ExpectNothing(const char* what) { Expect(what, NOTHING, 0); }

// ---- enums (rebuild/include/engine values) ----------------------------------------------------------------------------------
enum EActionType {
    UI_ACTION_TYPE_TELEPORT = 5, UI_ACTION_TYPE_ITEM_ASSIGN_LEFT = 26, UI_ACTION_TYPE_ITEM_ASSIGN_RIGHT = 27,
    UI_ACTION_TYPE_ITEM_ASSIGN_DOWN = 28, UI_ACTION_TYPE_ITEM_ASSIGN_UP = 29, UI_ACTION_TYPE_CLOSE_MENU = 60,
    UI_ACTION_TYPE_PLAY_MOVIE = 65, UI_ACTION_TYPE_CLOSE_TELEPORT_MENU = 80, UI_ACTION_TYPE_CHANGE_ALPHA = 212,
    UI_ACTION_TYPE_POP_MAP_STATE = 216, UI_ACTION_TYPE_MOVE_COMPONENT = 232, UI_ACTION_TYPE_OPEN_PC_SKILLS_MENU = 234,
    UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_UP = 236, UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_DOWN = 237,
    UI_ACTION_TYPE_ASSIGN_SPELL_TO_ITEM_SLOT_PC = 285, UI_ACTION_TYPE_CONSTRUCT_STYLE_CARDS_LIST = 286,
    UI_ACTION_TYPE_CHEAT_MORALITY = 3000, UI_ACTION_TYPE_CHEAT_RENOWN = 3001
};
enum EActionParamType { UI_ACTION_PARAM_TYPE_COMPONENT = 1, UI_ACTION_PARAM_TYPE_SLONG = 3, UI_ACTION_PARAM_TYPE_STRING = 4,
                        UI_ACTION_PARAM_TYPE_ULONG = 5, UI_ACTION_PARAM_TYPE_FLOAT = 6, UI_ACTION_PARAM_TYPE_2DVECTOR = 10 };
enum ETCInterface { TCI_HERO_STATS = 4, TCI_INVENTORY = 17, TCI_INVENTORY_QUESTS = 25, TCI_INVENTORY_MAP = 27, TCI_HERO_ABILITIES = 111 };
enum EUIEvent { UI_EVENT_LEFT = 2 };

// ---- action parameters ------------------------------------------------------------------------------------------------------
struct C2DVector { C2DVector(float x, float y) : X(x), Y(y) { } float X, Y; };
struct CRGBColour { unsigned char R, G, B, A; };
class CActionParam {
public:
    CActionParam(EActionParamType type) : ActionParamType(type) { }
    virtual ~CActionParam() { }
    EActionParamType ActionParamType;
};
class CActionParamSLONG : public CActionParam { public: CActionParamSLONG(long v) : CActionParam(UI_ACTION_PARAM_TYPE_SLONG), Value(v) { } long Value; };
class CActionParamULONG : public CActionParam { public: CActionParamULONG(unsigned long v) : CActionParam(UI_ACTION_PARAM_TYPE_ULONG), Value(v) { } unsigned long Value; };
class CActionParamFloat : public CActionParam { public: CActionParamFloat(float v) : CActionParam(UI_ACTION_PARAM_TYPE_FLOAT), Value(v) { } float Value; };
class CActionParam2DVector : public CActionParam { public: CActionParam2DVector(float x, float y) : CActionParam(UI_ACTION_PARAM_TYPE_2DVECTOR), Value(x, y) { } C2DVector Value; };
class CActionParamString : public CActionParam {
public:
    // CWideString model: ToCharString() gives the narrow text.
    struct CText { const char* Text; const char* ToCharString() const { return Text; } };
    CActionParamString(const char* text) : CActionParam(UI_ACTION_PARAM_TYPE_STRING) { Value.Text = text; }
    CText Value;
};

// CComponent: a UI component (itself an action parameter); its state map is a small sorted array.
struct CUIState { long Tag; };
class CComponent : public CActionParam {
public:
    CComponent(const char* name) : CActionParam(UI_ACTION_PARAM_TYPE_COMPONENT), Name(name), NumStates(0), HasStyleCardsList(false)
        { Colour.R = Colour.G = Colour.B = 10; Colour.A = 0; States[0].second.Tag = 0; }
    CRGBColour GetColour() { return Colour; }
    void ChangeColour(const CRGBColour& c, float time, bool) { Colour = c; char b[96]; std::sprintf(b, "%s.ChangeColour A=%d %.1f", Name, c.A, time); Note(b); }
    void ChangePositionDelta(const C2DVector& d, float time, bool) { char b[96]; std::sprintf(b, "%s.ChangePositionDelta", Name); NoteF(b, d.X, d.Y, time); }
    void ChangeTargetPositionDelta(const C2DVector& d, float time, bool) { char b[96]; std::sprintf(b, "%s.ChangeTargetPositionDelta", Name); NoteF(b, d.X, d.Y, time); }
    void ChangeState(unsigned long state) { char b[96]; std::sprintf(b, "%s.ChangeState", Name); Note1(b, (long)state); }
    bool FindChild(const char* name) { return HasStyleCardsList && std::strcmp(name, "STYLE_CARDS_LIST") == 0; }
    struct Entry { unsigned long first; CUIState second; };
    int FindState(unsigned long key) { for (int i = 0; i < NumStates; ++i) if (States[i].first == key) return i; return -1; }
    void AddState(unsigned long key, long tag) { States[NumStates].first = key; States[NumStates].second.Tag = tag; ++NumStates; }
    const char* Name;
    CRGBColour Colour;
    Entry States[16];
    int NumStates;
    bool HasStyleCardsList;
};

class CAction {
public:
    CAction(long type) : Valid(true), ActionType(type), NumUIActionParams(0), NumThingActionParams(0) { }
    bool IsValid() { return Valid; }
    void Add(CActionParam* p) { UIActionParams[NumUIActionParams++] = p; }
    void AddThing(long t) { ThingActionParams[NumThingActionParams++] = t; }
    bool Valid;
    long ActionType;
    CActionParam* UIActionParams[8];
    int NumUIActionParams;
    long ThingActionParams[4];
    int NumThingActionParams;
};

// ---- components of the hero / player ----------------------------------------------------------------------------------------
class CTCBase { public: virtual ~CTCBase() { } };
class CTCInventoryBase : public CTCBase {
public:
    CTCInventoryBase(const char* name) : Name(name) { }
    virtual void AddCloseInventoryEvent() { char b[96]; std::sprintf(b, "%s.AddCloseInventoryEvent", Name); Note(b); }
    const char* Name;
};
class CTCInventory : public CTCInventoryBase {
public:
    CTCInventory() : CTCInventoryBase("inventory"), ThingToAssign(0), ThingSlotToSwap(7), PComponentSlotToSwap(0) { }
    void SetThingAsQuickAccessItem(long thing, long slot, bool) { Note2("SetThingAsQuickAccessItem", thing, slot); }
    void ConstructStyleCardsScreen(long category, long first, long last, CComponent* screen)
        { char b[96]; std::sprintf(b, "ConstructStyleCardsScreen %ld %ld %ld %s", category, first, last, screen->Name); Note(b); }
    void AssignThingPC(long thing, unsigned long slot, CComponent*) { Note2("AssignThingPC", thing, (long)slot); }
    void AssignThingSwappingPC(long thing, unsigned long slot, long swapSlot, CComponent*, CComponent*)
        { char b[96]; std::sprintf(b, "AssignThingSwappingPC %ld %lu %ld", thing, slot, swapSlot); Note(b); }
    long GetThingSlotToSwap() { return ThingSlotToSwap; }
    CComponent* GetComponentSlotToSwap() { return PComponentSlotToSwap; }
    long ThingToAssign;
    long ThingSlotToSwap;
    CComponent* PComponentSlotToSwap;
};
class CTCHeroStats : public CTCBase {
public:
    CTCHeroStats() : MoralityMax(1000), RenownMaxLevel(9), NumTeleports(0) { }
    long GetMoralityMax() { return MoralityMax; }
    void SetMorality(long v) { Note1("SetMorality", v); }
    void ForceRenownLevelTo(long v) { Note1("ForceRenownLevelTo", v); }
    long MoralityMax;
    long RenownMaxLevel;
    long NumTeleports;
};
class CTCInventoryQuests : public CTCBase {
public:
    CTCInventoryQuests() : Position(0) { }
    long GetQuestPositionAndRemoveIt(long thing) { Note1("GetQuestPositionAndRemoveIt", thing); return Position; }
    long Position;
};
struct CAbilityDef { long ABXYPriority; };
class CTCInventoryAbilities : public CTCBase {
public:
    CTCInventoryAbilities() : SpellToAssign(0) { Def.ABXYPriority = 40; }
    const CAbilityDef* GetAbilityPDef(long ability) { Note1("GetAbilityPDef", ability); return &Def; }
    long SpellToAssign;
    CAbilityDef Def;
};

// CThing::GetTC model: false when the thing has no component of that interface, else the stored pointer (which may be null).
class CThing {
public:
    CThing() : NumTCs(0) { }
    void Set(long type, CTCBase* tc) { Types[NumTCs] = type; TCs[NumTCs] = tc; ++NumTCs; }
    template <class T> bool GetTC(long type, T** out)
    {
        for (int i = 0; i < NumTCs; ++i)
            if (Types[i] == type) { *out = static_cast<T*>(TCs[i]); return true; }
        return false;
    }
    long Types[8];
    CTCBase* TCs[8];
    int NumTCs;
};

// ---- game component, front end, events --------------------------------------------------------------------------------------
class CGameEvent { public: CGameEvent(long type) : Type(type), Player(-1) { } long Type; signed char Player; };
class CPlayer { public: CThing* GetPControlledCreature() { return Hero; } CThing* Hero; };
class CPlayerManager {
public:
    CPlayer& GetMainPlayer() { return MainPlayer; }
    long GetMainPlayerNumber() { return MainPlayerNumber; }
    CPlayer MainPlayer;
    long MainPlayerNumber;
};
class CMainGameComponent {
public:
    static CMainGameComponent* Get() { return PMainGameComponent; }
    CPlayerManager& GetPlayerManager() { return PlayerManager; }
    CPlayerManager& PeekPlayerManager() { return PlayerManager; }
    void AddGameEvent(const CGameEvent& e) { Note2("AddGameEvent", e.Type, e.Player); }
    CPlayerManager PlayerManager;
    static CMainGameComponent* PMainGameComponent;
};
CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
static CMainGameComponent* GameAfterFrontEnd = 0;   // what the front end's Action leaves as the game component
class CFrontEndManager {
public:
    static CFrontEndManager* GetInstance() { static CFrontEndManager instance; return &instance; }
    void Action(CAction* action) { Note1("FrontEnd.Action", action->ActionType); CMainGameComponent::PMainGameComponent = GameAfterFrontEnd; }
};
static void GFPlayFullScreenXBoxMovie(const char* name, unsigned long flags) { char b[96]; std::sprintf(b, "PlayMovie %s %lu", name, flags); Note(b); }

class CMapInventory : public CTCInventoryBase {
public:
    CMapInventory() : CTCInventoryBase("mapInventory"), TeleportValid(true) { }
    bool IsTeleportValid() { return TeleportValid; }
    void TeleportHeroToRegionTeleporter(long t) { Note1("TeleportHeroToRegionTeleporter", t); }
    bool TeleportValid;
};
static bool GTeleportOpenedFromMap = true;
static CComponent* GPreviousSelectedFront = 0;   // CList::GPreviousSelected.front()

// ---- CManager model: the row's head and the modelled cases ------------------------------------------------------------------
#define CLOSE_INVENTORY_EVENT(type) { \
        CTCInventoryBase* inventory; \
        if (PPlayer->GetTC(type, &inventory) && inventory) \
            inventory->AddCloseInventoryEvent(); \
    }

class CManager {
public:
    CManager() : PPlayer(0), PMapInventory(0), PInventory(0), NumThingActionParams(0), AssignmentItemsExpressionsSwapping(false), AssignmentSpellsSwapping(false) { }
    void SetEvent(long e) { Note1("SetEvent", e); }
    CComponent* GetCorrectComponentInterface(CComponent* c) { char b[96]; std::sprintf(b, "GetCorrectComponentInterface %s", c->Name); Note(b); return c; }
    void Action(CAction*& action);
    CThing* PPlayer;
    CMapInventory* PMapInventory;
    CTCInventory* PInventory;
    long ThingActionParams[4];
    int NumThingActionParams;
    bool AssignmentItemsExpressionsSwapping;
    bool AssignmentSpellsSwapping;
};

void CManager::Action(CAction*& action)
{
    if (!action->IsValid())
        return;
    CMainGameComponent* game = CMainGameComponent::Get();
    if (!game) {
        CFrontEndManager::GetInstance()->Action(action);
        game = CMainGameComponent::Get();
    }

    switch (action->ActionType) {
    case UI_ACTION_TYPE_TELEPORT:
        if (action->NumThingActionParams > 0 && PMapInventory->IsTeleportValid()) {
            long teleporter = action->ThingActionParams[action->NumThingActionParams - 1];
            CTCHeroStats* stats;
            CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(TCI_HERO_STATS, &stats);
            ++stats->NumTeleports;
            PMapInventory->TeleportHeroToRegionTeleporter(teleporter);
            GTeleportOpenedFromMap = false;
            PMapInventory->AddCloseInventoryEvent();
        }
        break;
    case UI_ACTION_TYPE_ITEM_ASSIGN_LEFT:
        if (NumThingActionParams > 0) {
            PInventory->SetThingAsQuickAccessItem(ThingActionParams[NumThingActionParams - 1], 2, true);
            SetEvent(UI_EVENT_LEFT);
        }
        break;
    case UI_ACTION_TYPE_ITEM_ASSIGN_RIGHT:
        if (NumThingActionParams > 0) {
            PInventory->SetThingAsQuickAccessItem(ThingActionParams[NumThingActionParams - 1], 3, true);
            SetEvent(UI_EVENT_LEFT);
        }
        break;
    case UI_ACTION_TYPE_ITEM_ASSIGN_DOWN:
        if (NumThingActionParams > 0) {
            PInventory->SetThingAsQuickAccessItem(ThingActionParams[NumThingActionParams - 1], 1, true);
            SetEvent(UI_EVENT_LEFT);
        }
        break;
    case UI_ACTION_TYPE_ITEM_ASSIGN_UP:
        if (NumThingActionParams > 0) {
            PInventory->SetThingAsQuickAccessItem(ThingActionParams[NumThingActionParams - 1], 0, true);
            SetEvent(UI_EVENT_LEFT);
        }
        break;
    case UI_ACTION_TYPE_CLOSE_MENU:
        CLOSE_INVENTORY_EVENT(TCI_INVENTORY);
        break;
    case UI_ACTION_TYPE_CLOSE_TELEPORT_MENU:
        if (PPlayer)
            CLOSE_INVENTORY_EVENT(TCI_INVENTORY_MAP);
    default:
        break;
    case UI_ACTION_TYPE_PLAY_MOVIE: {
        CActionParamString* movie = static_cast<CActionParamString*>(action->UIActionParams[action->NumUIActionParams - 1]);
        GFPlayFullScreenXBoxMovie(movie->Value.ToCharString(), 0x20);
        return;
    }
    case UI_ACTION_TYPE_CHANGE_ALPHA: {
        long alpha = 0xff;
        for (int it = 0; it != action->NumUIActionParams; ++it) {
            if (action->UIActionParams[it]->ActionParamType == UI_ACTION_PARAM_TYPE_SLONG)
                alpha = static_cast<CActionParamSLONG*>(action->UIActionParams[it])->Value;
            if (action->UIActionParams[it]->ActionParamType == UI_ACTION_PARAM_TYPE_COMPONENT) {
                CComponent* component = static_cast<CComponent*>(action->UIActionParams[it]);
                CRGBColour colour = component->GetColour();
                colour.A = (unsigned char)alpha;
                component->ChangeColour(colour, 0.2f, false);
                component->States[0].second.Tag = (unsigned char)alpha;   // GetStates()[0].Colour.A
            }
        }
        break;
    }
    case UI_ACTION_TYPE_POP_MAP_STATE: {
        CComponent* map = static_cast<CComponent*>(action->UIActionParams[0]);
        CTCInventoryQuests* quests;
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(TCI_INVENTORY_QUESTS, &quests);
        unsigned long state = quests->GetQuestPositionAndRemoveIt(action->ThingActionParams[0]) + 8;
        if (map->FindState(state) >= 0) {
            CComponent::Entry states[16];
            int numStates = 0;
            bool moved = false;
            for (int it = 0; it != map->NumStates; ++it) {
                if (map->States[it].first > state) {
                    states[numStates].first = map->States[it].first - 1;
                    states[numStates].second = map->States[it].second;
                    ++numStates;
                    moved = true;
                }
                if (map->States[it].first < state)
                    states[numStates++] = map->States[it];
            }
            map->NumStates = 0;
            for (int k = 0; k < numStates; ++k)
                map->States[map->NumStates++] = states[k];
            if (moved)
                map->ChangeState(state);
            else
                map->ChangeState(state - 1);
        }
        break;
    }
    case UI_ACTION_TYPE_MOVE_COMPONENT:
        if (action->NumUIActionParams > 2) {
            int it = action->NumUIActionParams;
            CActionParamFloat* time = static_cast<CActionParamFloat*>(action->UIActionParams[--it]);
            CActionParam2DVector* delta = static_cast<CActionParam2DVector*>(action->UIActionParams[--it]);
            static_cast<CComponent*>(action->UIActionParams[--it])->ChangePositionDelta(delta->Value, time->Value, false);
        }
        break;
    case UI_ACTION_TYPE_OPEN_PC_SKILLS_MENU: {
        CGameEvent event(0x46);
        event.Player = (signed char)game->GetPlayerManager().GetMainPlayerNumber();
        CMainGameComponent::Get()->AddGameEvent(event);
        break;
    }
    case UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_UP: {
        C2DVector delta(0.0f, -25.0f);
        GPreviousSelectedFront->ChangeTargetPositionDelta(delta, 0.0f, false);
        break;
    }
    case UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_DOWN: {
        C2DVector delta(0.0f, 25.0f);
        GPreviousSelectedFront->ChangeTargetPositionDelta(delta, 0.0f, false);
        return;
    }
    case UI_ACTION_TYPE_ASSIGN_SPELL_TO_ITEM_SLOT_PC: {
        int it = action->NumUIActionParams - 1;
        CActionParamULONG* slot = static_cast<CActionParamULONG*>(action->UIActionParams[it]);
        CComponent* entry = static_cast<CComponent*>(action->UIActionParams[--it]);
        CTCInventory* inventory = 0;
        CTCInventoryAbilities* abilities = 0;
        CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(TCI_INVENTORY, &inventory);
        CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(TCI_HERO_ABILITIES, &abilities);
        if (inventory && abilities) {
            if (abilities->SpellToAssign) {
                if (!AssignmentItemsExpressionsSwapping)
                    inventory->AssignThingPC(abilities->GetAbilityPDef(abilities->SpellToAssign)->ABXYPriority, slot->Value, entry);
                else
                    inventory->AssignThingSwappingPC(abilities->GetAbilityPDef(abilities->SpellToAssign)->ABXYPriority, slot->Value,
                                                     inventory->GetThingSlotToSwap(), entry, inventory->GetComponentSlotToSwap());
                abilities->SpellToAssign = 0;
            } else if (inventory->ThingToAssign) {
                if (!AssignmentItemsExpressionsSwapping)
                    inventory->AssignThingPC(inventory->ThingToAssign, slot->Value, entry);
                else
                    inventory->AssignThingSwappingPC(inventory->ThingToAssign, slot->Value, inventory->ThingSlotToSwap, entry, inventory->PComponentSlotToSwap);
                inventory->ThingToAssign = 0;
            }
            AssignmentItemsExpressionsSwapping = false;
            AssignmentSpellsSwapping = false;
        }
        break;
    }
    case UI_ACTION_TYPE_CONSTRUCT_STYLE_CARDS_LIST: {
        CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        CTCInventory* inventory;
        if (hero->GetTC(TCI_INVENTORY, &inventory) && inventory) {
            int it = 0;
            CComponent* screen = static_cast<CComponent*>(action->UIActionParams[it]);
            if (!screen->FindChild("STYLE_CARDS_LIST")) {
                GetCorrectComponentInterface(static_cast<CComponent*>(action->UIActionParams[++it]));
                CActionParamSLONG* category = static_cast<CActionParamSLONG*>(action->UIActionParams[++it]);
                CActionParamSLONG* first = static_cast<CActionParamSLONG*>(action->UIActionParams[++it]);
                CActionParamSLONG* last = static_cast<CActionParamSLONG*>(action->UIActionParams[++it]);
                inventory->ConstructStyleCardsScreen(category->Value, first->Value, last->Value, screen);
            }
        }
        break;
    }
    case UI_ACTION_TYPE_CHEAT_MORALITY: {
        CActionParamFloat* fraction = static_cast<CActionParamFloat*>(action->UIActionParams[action->NumUIActionParams - 1]);
        CThing* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
        CTCHeroStats* stats;
        hero->GetTC(TCI_HERO_STATS, &stats);
        stats->SetMorality((long)(stats->GetMoralityMax() * fraction->Value));
        CTCInventory* inventory;
        if (hero->GetTC(TCI_INVENTORY, &inventory))
            inventory->AddCloseInventoryEvent();
        return;
    }
    case UI_ACTION_TYPE_CHEAT_RENOWN: {
        CActionParamFloat* fraction = static_cast<CActionParamFloat*>(action->UIActionParams[action->NumUIActionParams - 1]);
        CThing* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
        CTCHeroStats* stats;
        hero->GetTC(TCI_HERO_STATS, &stats);
        stats->ForceRenownLevelTo((long)(stats->RenownMaxLevel * fraction->Value));
        CTCInventory* inventory;
        if (hero->GetTC(TCI_INVENTORY, &inventory))
            inventory->AddCloseInventoryEvent();
        break;
    }
    }
}

// ---- scenarios ----------------------------------------------------------------------------------------------------------------
static int LogicTest()
{
    CMainGameComponent game;
    CThing hero, player;
    CTCHeroStats stats;
    CTCInventory inventory;
    CTCInventoryBase heroMap("heroMap"), playerInventory("playerInventory"), playerMap("playerMap");
    CTCInventoryQuests quests;
    CTCInventoryAbilities abilities;
    hero.Set(TCI_HERO_STATS, &stats);
    hero.Set(TCI_INVENTORY, &inventory);
    hero.Set(TCI_INVENTORY_QUESTS, &quests);
    hero.Set(TCI_HERO_ABILITIES, &abilities);
    player.Set(TCI_INVENTORY, &playerInventory);
    player.Set(TCI_INVENTORY_MAP, &playerMap);
    game.PlayerManager.MainPlayer.Hero = &hero;
    game.PlayerManager.MainPlayerNumber = 3;
    CMainGameComponent::PMainGameComponent = &game;
    CMapInventory mapInventory;
    CManager manager;
    manager.PPlayer = &player;
    manager.PMapInventory = &mapInventory;
    manager.PInventory = &inventory;

    // Head: an invalid action does nothing; with no game the front end sees the action first.
    { CAction a(UI_ACTION_TYPE_CLOSE_MENU); a.Valid = false; CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("invalid action"); }
    {
        CMainGameComponent::PMainGameComponent = 0; GameAfterFrontEnd = &game;
        CAction a(UI_ACTION_TYPE_OPEN_PC_SKILLS_MENU); CAction* p = &a; Reset(); manager.Action(p);
        static const char* const want[] = { "FrontEnd.Action 234", "AddGameEvent 70 3" };
        EXPECT("front end first", want);
        CMainGameComponent::PMainGameComponent = &game;
    }
    // CLOSE_TELEPORT_MENU / CLOSE_MENU / default.
    { CAction a(UI_ACTION_TYPE_CLOSE_TELEPORT_MENU); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "playerMap.AddCloseInventoryEvent" }; EXPECT("close teleport menu", want); }
    { CAction a(UI_ACTION_TYPE_CLOSE_MENU); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "playerInventory.AddCloseInventoryEvent" }; EXPECT("close menu", want); }
    { manager.PPlayer = 0; CAction a(UI_ACTION_TYPE_CLOSE_TELEPORT_MENU); CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("no player"); manager.PPlayer = &player; }
    { player.TCs[1] = 0; CAction a(UI_ACTION_TYPE_CLOSE_TELEPORT_MENU); CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("null map component"); player.TCs[1] = &playerMap; }
    { player.NumTCs = 1; CAction a(UI_ACTION_TYPE_CLOSE_TELEPORT_MENU); CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("no map component"); player.NumTCs = 2; }
    { CAction a(9999); CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("unknown action"); }
    // Cheats.
    { CActionParamFloat f(0.5f); CAction a(UI_ACTION_TYPE_CHEAT_MORALITY); a.Add(&f); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "SetMorality 500", "inventory.AddCloseInventoryEvent" }; EXPECT("cheat morality", want); }
    { CActionParamFloat f(0.25f); CAction a(UI_ACTION_TYPE_CHEAT_RENOWN); a.Add(&f); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "ForceRenownLevelTo 2", "inventory.AddCloseInventoryEvent" }; EXPECT("cheat renown", want); }
    { hero.Types[1] = 999; CActionParamFloat f(-0.5f); CAction a(UI_ACTION_TYPE_CHEAT_MORALITY); a.Add(&f); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "SetMorality -500" }; EXPECT("cheat morality, no inventory", want); hero.Types[1] = TCI_INVENTORY; }
    // POP_MAP_STATE: quest at position 2 -> state 10 removed, 11 and 12 move down to 10 and 11.
    {
        CComponent map("map"); map.AddState(8, 1); map.AddState(9, 2); map.AddState(10, 3); map.AddState(11, 4); map.AddState(12, 5);
        quests.Position = 2;
        CAction a(UI_ACTION_TYPE_POP_MAP_STATE); a.Add(&map); a.AddThing(77); CAction* p = &a; Reset(); manager.Action(p);
        static const char* const want[] = { "GetQuestPositionAndRemoveIt 77", "map.ChangeState 10" }; EXPECT("pop map state", want);
        bool ok = map.NumStates == 4 && map.States[0].first == 8 && map.States[1].first == 9 && map.States[2].first == 10 &&
                  map.States[2].second.Tag == 4 && map.States[3].first == 11 && map.States[3].second.Tag == 5;
        if (!ok) { ++Failures; std::printf("pop map state: wrong states\n"); }
        // The last state removed: nothing moved, the map goes back one state.
        quests.Position = 3; Reset(); manager.Action(p);
        static const char* const want2[] = { "GetQuestPositionAndRemoveIt 77", "map.ChangeState 10" }; EXPECT("pop last map state", want2);
        if (map.NumStates != 3 || map.States[2].first != 10) { ++Failures; std::printf("pop last map state: wrong states\n"); }
        // A state the map does not have: nothing else happens.
        quests.Position = 40; Reset(); manager.Action(p);
        static const char* const want3[] = { "GetQuestPositionAndRemoveIt 77" }; EXPECT("pop missing map state", want3);
    }
    // PLAY_MOVIE, SCROLL_ACTIVE_LIST_UP / DOWN, MOVE_COMPONENT.
    { CActionParamString s("attract"); CAction a(UI_ACTION_TYPE_PLAY_MOVIE); a.Add(&s); CAction* p = &a; Reset(); manager.Action(p);
      static const char* const want[] = { "PlayMovie attract 32" }; EXPECT("play movie", want); }
    {
        CComponent list("list"); GPreviousSelectedFront = &list;
        CAction up(UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_UP), down(UI_ACTION_TYPE_SCROLL_ACTIVE_LIST_DOWN); CAction* p = &up; Reset(); manager.Action(p);
        p = &down; manager.Action(p);
        static const char* const want[] = { "list.ChangeTargetPositionDelta 0.00 -25.00 0.00", "list.ChangeTargetPositionDelta 0.00 25.00 0.00" };
        EXPECT("scroll active list", want);
    }
    {
        CComponent c("panel"); CActionParam2DVector d(3.0f, -4.0f); CActionParamFloat t(0.5f);
        CAction a(UI_ACTION_TYPE_MOVE_COMPONENT); a.Add(&c); a.Add(&d); a.Add(&t); CAction* p = &a; Reset(); manager.Action(p);
        static const char* const want[] = { "panel.ChangePositionDelta 3.00 -4.00 0.50" }; EXPECT("move component", want);
        CAction b(UI_ACTION_TYPE_MOVE_COMPONENT); b.Add(&d); b.Add(&t); p = &b; Reset(); manager.Action(p); ExpectNothing("move component, two params");
    }
    // CHANGE_ALPHA: the first component gets the default 0xFF, the one after the SLONG gets 0x40.
    {
        CComponent c1("c1"), c2("c2"); CActionParamSLONG alpha(0x40);
        CAction a(UI_ACTION_TYPE_CHANGE_ALPHA); a.Add(&c1); a.Add(&alpha); a.Add(&c2); CAction* p = &a; Reset(); manager.Action(p);
        static const char* const want[] = { "c1.ChangeColour A=255 0.2", "c2.ChangeColour A=64 0.2" }; EXPECT("change alpha", want);
        if (c2.States[0].second.Tag != 0x40 || c2.Colour.R != 10) { ++Failures; std::printf("change alpha: state colour\n"); }
    }
    // ITEM_ASSIGN_* (the manager's own thing parameters) and TELEPORT.
    {
        long types[4] = { UI_ACTION_TYPE_ITEM_ASSIGN_LEFT, UI_ACTION_TYPE_ITEM_ASSIGN_RIGHT, UI_ACTION_TYPE_ITEM_ASSIGN_DOWN, UI_ACTION_TYPE_ITEM_ASSIGN_UP };
        manager.ThingActionParams[0] = 55; manager.NumThingActionParams = 1; Reset();
        for (int i = 0; i < 4; ++i) { CAction a(types[i]); CAction* p = &a; manager.Action(p); }
        static const char* const want[] = { "SetThingAsQuickAccessItem 55 2", "SetEvent 2", "SetThingAsQuickAccessItem 55 3", "SetEvent 2",
                                            "SetThingAsQuickAccessItem 55 1", "SetEvent 2", "SetThingAsQuickAccessItem 55 0", "SetEvent 2" };
        EXPECT("item assign", want);
        manager.NumThingActionParams = 0; CAction a(UI_ACTION_TYPE_ITEM_ASSIGN_LEFT); CAction* p = &a; Reset(); manager.Action(p); ExpectNothing("item assign, no thing");
    }
    {
        CAction a(UI_ACTION_TYPE_TELEPORT); a.AddThing(12); CAction* p = &a; Reset(); GTeleportOpenedFromMap = true; manager.Action(p);
        static const char* const want[] = { "TeleportHeroToRegionTeleporter 12", "mapInventory.AddCloseInventoryEvent" }; EXPECT("teleport", want);
        if (GTeleportOpenedFromMap || stats.NumTeleports != 1) { ++Failures; std::printf("teleport: flag / count\n"); }
        mapInventory.TeleportValid = false; Reset(); manager.Action(p); ExpectNothing("teleport, invalid"); mapInventory.TeleportValid = true;
    }
    // CONSTRUCT_STYLE_CARDS_LIST.
    {
        CComponent screen("screen"), owner("owner"); CActionParamSLONG cat(2), first(5), last(9);
        CAction a(UI_ACTION_TYPE_CONSTRUCT_STYLE_CARDS_LIST); a.Add(&screen); a.Add(&owner); a.Add(&cat); a.Add(&first); a.Add(&last);
        CAction* p = &a; Reset(); manager.Action(p);
        static const char* const want[] = { "GetCorrectComponentInterface owner", "ConstructStyleCardsScreen 2 5 9 screen" }; EXPECT("style cards", want);
        screen.HasStyleCardsList = true; Reset(); manager.Action(p); ExpectNothing("style cards, list present");
    }
    // ASSIGN_SPELL_TO_ITEM_SLOT_PC: plain, then swapping (slot to swap 7), then nothing to assign.
    {
        CComponent entry("entry"); CActionParamULONG slot(1);
        CAction a(UI_ACTION_TYPE_ASSIGN_SPELL_TO_ITEM_SLOT_PC); a.Add(&entry); a.Add(&slot); CAction* p = &a;
        abilities.SpellToAssign = 21; Reset(); manager.Action(p);
        static const char* const want[] = { "GetAbilityPDef 21", "AssignThingPC 40 1" }; EXPECT("assign spell", want);
        abilities.SpellToAssign = 22; manager.AssignmentItemsExpressionsSwapping = true; Reset(); manager.Action(p);
        static const char* const want2[] = { "GetAbilityPDef 22", "AssignThingSwappingPC 40 1 7" }; EXPECT("assign spell swapping", want2);
        if (abilities.SpellToAssign != 0 || manager.AssignmentItemsExpressionsSwapping) { ++Failures; std::printf("assign spell: reset\n"); }
        Reset(); manager.Action(p); ExpectNothing("assign spell, nothing to assign");
    }

    if (Failures) { std::printf("0041e6d3_TEST FAIL\n"); return 1; }
    return 0;
}
}

// ---- the row's own function ------------------------------------------------------------------------------------------------
#undef EXPECT
#include <stdarg.h>
#include <stdlib.h>
// another function of the row's file calls this one: /alternatename does not bind so long a name
namespace std { template<class C> class char_traits; template<class T> class allocator; template<class C, class T, class A> class basic_string; template<class C, class T, class A> bool __cdecl operator==(const basic_string<C, T, A>&, const C*);
typedef basic_string<unsigned short, char_traits<unsigned short>, allocator<unsigned short> > WideText; template<> bool __cdecl operator==(const WideText&, const unsigned short*) { printf("unexpected call\n"); exit(1); return false; } }
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??M?$CBasicString@D@@QBE_NABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CGameEvent@@QAE@J@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEAAKABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=_Unused")
#pragma comment(linker, "/alternatename:??RCAnimFilterNoGroup@@UBE_NABVCAnimationEntry@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCAnimFilterNoGroup@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddClothing@CTCInventoryClothing@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddClothingToMannequin@CTCInventoryClothing@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddComponentToAvailableWeaponsEntries@CTCInventoryWeapons@@QAEXPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddGameEvent@CMainGameComponent@@QAEXABVCGameEvent@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddUBYTE@CGameEvent@@QAEXE@Z=_Unused")
#pragma comment(linker, "/alternatename:?AdjustAudioOptionsSliders@CTCInventory@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AdjustGameplayOptionsSliders@CTCInventory@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AdjustVideoOptionsSliders@CTCInventory@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Apply@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AssignAbility@CTCInventoryAbilities@@QAEXJK@Z=_Unused")
#pragma comment(linker, "/alternatename:?AssignThingPC@CTCInventory@@QAEXJKPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AssignThingSwappingPC@CTCInventory@@QAEXJKJPAVCComponent@NUISystem@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?BoastTaken@CTCBoastUI@@QAEXPBVCBoast@CQuestManager@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BuyAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?BuyItem@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?BuyItemPC@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?BuyStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CaptureBackBufferForUIBackground@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ChangeBet@CTCTavernGame@@QAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterNoGroup@@UBEPAVCAnimFilterBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CloseInGameMenuViaGameEvent@CTCInGameMenu@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClosePhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructBuyActionsList@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructBuyActionsListPC@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructItemDescription@CTCInventory@@QAEXAAVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructLogbookList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructLogbookListPC@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructPCExpressionsList@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructPCMagicList@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructQuestsScreen@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructQuestsScreenPC@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructSaveGameFileDescription@CTCInGameMenu@@QAEXAAVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructScreenPC@CTCInventoryClothing@@QAEPAVCComponent@NUISystem@@PAV23@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructSellActionsList@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructSellActionsListPC@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructStyleCardsScreen@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructStyleCardsScreenPC@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructTradeDescription@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@JK_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?Deactivate@CTCBoastUI@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Deactivate@CTCQuestCompletionUI@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Deactivate@CTCQuickAccessMenu@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DeactivateAllEditBoxes@CFrontEndManager@NUISystem@@QAEXPAVCComponent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DeactivateAllEditBoxes@CTCInventory@@QAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?DropQuest@CTCInventoryMap@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?FlashQuickAccessDPadIcon@CPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ForceRenownLevelTo@CTCHeroStats@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFPlayFullScreenXBoxMovie@@YI_NABVCCharString@@KKKKPBVCDataBank@NGameText@@PAVCIEngine@@_NMP6I_NXZPAVCXMVPlayerBuffers@@PAVCWideString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GForceProcessing@CMenuEntry@NUISystem@@1_NA=_Unused")
#pragma comment(linker, "/alternatename:?GPreviousSelected@CList@NUISystem@@1V?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@A=_Unused")
#pragma comment(linker, "/alternatename:?GTeleportOpenedFromMap@@3_NA=_Unused")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAbilityPDef@CTCInventoryAbilities@@QBE?AV?$CDefPointer@$$CBVCHeroAbilityDef@@@@W4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoast@CQuestManager@@QAEPAVCBoast@1@JVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBuyItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBuyItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClothingDescriptionString@CTCInventoryClothing@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClothingIconString@CTCInventoryClothing@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClothingTitleString@CTCInventoryClothing@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefaultGraphicIndex@CSprite@NUISystem@@QAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetEngineGraphic@CTCInventoryItem@@SI?AVCEngineGraphic@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetFreeAugmentationSlotForWeapon@CTCInventoryWeapons@@QAEJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetGame@CTCGamePlayer@@QBEPAVCTCTavernGame@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInstance@CFrontEndManager@NUISystem@@SIPAV12@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetItemDescriptionString@CTCInventory@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetItemIconString@CTCInventory@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetItemNameTableString@CTCInventory@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMainPlayerNumber@CPlayerManager@@QBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMoralityMax@CTCHeroStats@@QBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetNumberOfBuyItems@CTCInventoryTrade@@QBEJPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetNumberOfSellItems@CTCInventoryTrade@@QBEJPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPerItemDataForItem@CTCInventoryBase@NInventory@@QBEPBVCPerItemData@2@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetQuestPositionAndRemoveIt@CTCInventoryQuests@@QAEJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetScoreboardOptionsToProfile@CFrontEndManager@NUISystem@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSellItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSellItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetStartingRightHandedSet@CTCInventoryItem@@SI?AVCRightHandedSet@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetWantedItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWantedItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWeaponTitleString@CTCInventoryWeapons@@SIABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GotoPreviousScreen@CFrontEndManager@NUISystem@@QAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXJJJJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsActive@CTCQuickAccessMenu@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsQuitting@CTCQuickAccessMenu@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSpecialCase@CTCInventoryTrade@@QAE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsTeleportValid@CTCInventoryMap@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsTutorialPlayed@CTCInventoryExperience@@QAE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?LoadFromBitmapFileToPreallocatedSurface@CSurface@@QAE_NABVCWideString@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?LoadGame@CTCInGameMenu@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCaptionEntered@CTCPhotojournalCapture@@QAEXABVCWideString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnOkClicked@CTCHeroOnlineScoreboard@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnPlayerSelectedClan@CTCHeroOnlineScoreboard@@QAEXVCWideString@@PAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PCSetQuitToFrontEnd@CTCInGameMenu@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_Unused")
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?RefreshDescriptions@CTCInventoryClothing@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveFromItemBuyList@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveFromItemSellList@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetAssignedAbilities@CTCInventoryAbilities@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetAssignedAbilitiesPC@CTCInventoryAbilities@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetKeysToDefaults@CRedefinerList@NUISystem@@SIX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetMannequin@CTCInventoryClothing@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetSlidersToProfileValues@CFrontEndManager@NUISystem@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetToFrontEnd@CWorld@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Save@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SellItem@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?SellItemPC@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAntialiasing@CUserProfileManager@@QAEXK_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetBoastAsMade@CQuestManager@@QAEXJVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCameraBowYZInverted@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCameraResetting@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCameraSensitivity@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCameraXYInverted@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCameraYZInverted@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetClothingMappingToMenuEntry@CTCInventoryClothing@@QAEXPAVCComponent@NUISystem@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetDefaultValuesAudio@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDefaultValuesGameplay@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDefaultValuesVideo@CUserProfileManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDescriptionScrollingOffset@CManager@NUISystem@@QAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetDescriptionScrollingToMax@CManager@NUISystem@@QAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetDialogueVolume@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetEditBoxValues@CTCInventory@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetEffectsDetail@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGamma@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGuildMasterEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHUDAlpha@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHUDTooltipEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetMeshDetail@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetMorality@CTCHeroStats@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetMusicVolume@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRefreshRate@CUserProfileManager@@QAEXK_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetResolution@CUserProfileManager@@QAEXK_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetScreenAspectRatio@CUserProfileManager@@QAEXK_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetShadowDetail@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetShowTargetingStatus@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetShowingBuddyNames@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetSoundVolume@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetSubtitlingEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetTextureDetail@CUserProfileManager@@QAEXM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetThingAsActiveWeapon@CTCInventoryWeapons@@QAEXJPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetThingAsQuickAccessItem@CTCInventory@@QAEXJJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetToSave@CTCInGameMenu@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetTutorialSystemEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetUsingHeadPhones@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetVerticalSyncEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetVibrationEnabled@CUserProfileManager@@QAEX_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?TakeQuest@CTCInventoryQuests@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?TeleportHeroToGuildSealRecallLocation@CTCInventoryMap@@QBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?TeleportHeroToRegionTeleporter@CTCInventoryMap@@QBEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?TeleportToBoastingPodium@CTCInventoryQuests@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ToggleLiveGui@CPlayerGui@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UnAssignAbility@CTCInventoryAbilities@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?UnAssignAbilityPC@CTCInventoryAbilities@@QAEXKPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?UnAssignThingPC@CTCInventory@@QAEXKPAVCComponent@NUISystem@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?UndoBuyAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?UndoBuyStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKVCUIState@NUISystem@@@2@0@Z=_Unused")
// The copy of a deletion's parent list goes through list<CComponent*>::_M_insert_dispatch 0x0042B4C3; the list is always empty here, so nothing is inserted.
// The name is too long for /alternatename.
namespace NUISystem { class CComponent; }
namespace std {
struct __false_type { }; template<class T> class allocator; template<class T> struct _Const_traits; template<class T> struct _Nonconst_traits; template<class T, class Traits> struct _List_iterator { void* Node; };
template<class T, class A> class list { public: template<class I> void _M_insert_dispatch(_List_iterator<T, _Nonconst_traits<T> > position, I first, I last, const __false_type&); };
typedef _List_iterator<NUISystem::CComponent*, _Const_traits<NUISystem::CComponent*> > TConstIterator;
template<> template<> void list<NUISystem::CComponent*, allocator<NUISystem::CComponent*> >::_M_insert_dispatch<TConstIterator>(_List_iterator<NUISystem::CComponent*, _Nonconst_traits<NUISystem::CComponent*> >, TConstIterator first, TConstIterator last, const __false_type&) { CHECK(first.Node == last.Node); }
}
extern "C" void __fastcall Function(void* self, void* edx, void** action);
#pragma comment(linker, "/alternatename:@Function@12=?Action@CManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z")
struct Node { Node* Next; Node* Prev; void* Data; };            // std::list: one pointer to the end node
struct List { Node End; Node Nodes[4]; };
static void* Fill(List& list, void** data, int n) { Node* last = &list.End; for (int i = 0; i < n; ++i) { Node* q = &list.Nodes[i]; q->Data = data[i]; q->Prev = last; last->Next = q; last = q; } last->Next = &list.End; list.End.Prev = last; return &list.End; }
extern "C" { void* g_gamePointer; char* g_guiPointer; }
static const char* g_wanted; 
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, g_wanted)); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }
static char g_self[0x100], g_weapons[0x200], g_hero[0xC0], g_heroStats[0x20], g_gui[0x2C0]; static void* g_selfTable[1]; static void* g_viewTable[160];
static char g_view[4][0x40]; static const char* const g_viewName[4] = { "container", "viewport", "parent", "position" }; static bool g_augmentation, g_known, g_works, g_present, g_melee;
static const char* NameOf(void* view) { for (int i = 0; i < 4; ++i) if (view == g_view[i]) return g_viewName[i]; return "unknown"; }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }
extern "C" bool __fastcall IsAugmentation(long thing) { CHECK(thing == 77); return g_augmentation; }
extern "C" void* __fastcall GetGame() { return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 55); *result = g_known ? g_base[0] : 0; if (g_known) ++At<long>(g_base[0], 4); return result; }
extern "C" void __fastcall AugmentWeapon(void* weapons, void*, long weapon, long augmentation, bool* done) { CHECK(weapons == g_weapons && weapon == 55 && augmentation == 77 && !*done); *done = g_works; Log("augment"); }
extern "C" void* __fastcall GetCorrect(void* self, void*, void* view) { CHECK(self == g_self && view == g_view[2]); return g_view[1]; }
extern "C" void __fastcall RefreshWeapons(void* weapons) { CHECK(weapons == g_weapons); Log("weapons"); }
extern "C" void __fastcall RefreshLeft(void* weapons) { CHECK(weapons == g_weapons); Log("left"); }
extern "C" bool __fastcall TestBit(const unsigned long* bits, void*, unsigned int bit) { CHECK(bits == (void*)(g_hero + 0x20)); return (bits[bit >> 5] >> (bit & 31)) & 1; }
extern "C" void* __fastcall CopyString(Text** self, void*, Text** other) { Text* t = new Text; *t = **other; *self = t; ++g_strings; return self; }
static Text g_descriptionText = { "WEAPON_DESCRIPTION", 18 }; static Text* g_description = &g_descriptionText;
extern "C" Text** __fastcall GetDescription() { return &g_description; }
extern "C" void* __fastcall MakeComponent(void* self, void*, Text** name, unsigned char flag) { CHECK(self == g_self && flag == 0); LogF("make:%s", (*name)->Chars); return g_view[0]; }
extern "C" bool __fastcall IsMelee(long weaponClass) { CHECK(weaponClass == 9); return g_melee; }
extern "C" float __fastcall MeleeDamage(void* weapons) { CHECK(weapons == g_weapons); return 12.5f; }
extern "C" float __fastcall ShotDamage(void* weapons) { CHECK(weapons == g_weapons); return 90.0f; }
extern "C" void __fastcall Construct(void* weapons, void*, void* view, long weapon, float damage) { CHECK(weapons == g_weapons && weapon == 55); LogF("construct:%s:%g", NameOf(view), damage); }
extern "C" void __fastcall SetMapping(void* weapons, void*, void* view, long weapon) { CHECK(weapons == g_weapons && weapon == 55); LogF("map:%s", NameOf(view)); }
static void __fastcall SetEvent(void* self, void*, long event) { CHECK(self == g_self); LogF("event%d", event); }
static void __fastcall DeleteView(void* view, void*, unsigned int how) { CHECK(how == 1); LogF("%s-gone", NameOf(view)); }
static void* __fastcall FindChild(void* view, void*, Text* name) { CHECK(!strcmp(name->Chars, "WEAPON_DESCRIPTION")); FreeString(&name); LogF("find:%s", NameOf(view)); return g_present ? g_view[3] : 0; }
static void __fastcall AddChild(void* view, void*, void** child) { LogF("child:%s:%s", NameOf(view), NameOf(*child)); }
static void __fastcall SetDeletion(void* view, void*, long method, Node* parents) { CHECK(parents->Next == parents); LogF("delete:%s:%d", NameOf(view), method); }
static void __fastcall SetViewName(void* view, void*, Text** name) { CHECK(name == &g_description); LogF("name:%s", NameOf(view)); }
static void __fastcall AddPosition(void* view, void*, void* child) { LogF("position:%s:%s", NameOf(view), NameOf(child)); }
static void __fastcall AddFake(void* view, void*, void* child) { LogF("fake:%s:%s", NameOf(view), NameOf(child)); }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_guiPointer")
#pragma comment(linker, "/alternatename:?IsAugmentation@CTCInventoryItem@@SI_NJ@Z=@IsAugmentation@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetGame@0")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
#pragma comment(linker, "/alternatename:?AugmentWeapon@CTCInventoryWeapons@@QAEXJJAA_N@Z=@AugmentWeapon@20")
#pragma comment(linker, "/alternatename:?GetCorrectComponentInterface@CManager@NUISystem@@QAEPAVCComponent@2@PAV32@@Z=@GetCorrect@12")
#pragma comment(linker, "/alternatename:?RefreshWeaponDescriptions@CTCInventoryWeapons@@QAEXXZ=@RefreshWeapons@4")
#pragma comment(linker, "/alternatename:?RefreshAugmentationsLeftDescriptions@CTCInventoryWeapons@@QAEXXZ=@RefreshLeft@4")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:?GetWeaponDescriptionString@CTCInventoryWeapons@@SIABVCCharString@@XZ=@GetDescription@0")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@MakeComponent@16")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@IsMelee@4")
#pragma comment(linker, "/alternatename:?GetActiveMeleeWeaponDamage@CTCInventoryWeapons@@QBEMXZ=@MeleeDamage@4")
#pragma comment(linker, "/alternatename:?GetActiveProjectileWeaponDamage@CTCInventoryWeapons@@QBEMXZ=@ShotDamage@4")
#pragma comment(linker, "/alternatename:?ConstructWeaponDescriptionContainer@CTCInventoryWeapons@@QBEXPAVCComponent@NUISystem@@JM@Z=@Construct@20")
#pragma comment(linker, "/alternatename:?SetWeaponMappingToMenuEntry@CTCInventoryWeapons@@QAEXPAVCComponent@NUISystem@@J@Z=@SetMapping@16")
static char g_abilities[0x200], g_round[0x20], g_player[4];                                          // ASSIGN_SPELL_PC
extern "C" void* __fastcall MainPlayer(void* players) { CHECK(players == g_round); return g_player; }
extern "C" void* __fastcall Controlled(const void* player) { CHECK(player == g_player); return g_hero; }
extern "C" void __fastcall AssignSpell(void* self, void*, long ability, unsigned long slot, void* entry) { CHECK(self == g_abilities); LogF("assign:%d:%u:%s", ability, slot, NameOf(entry)); }
extern "C" void __fastcall SwapSpell(void* self, void*, long ability, unsigned long slot, long from, void* entry, void* fromEntry) { CHECK(self == g_abilities); LogF("swap:%d:%u:%d:%s:%s", ability, slot, from, NameOf(entry), NameOf(fromEntry)); }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?AssignAbilityPC@CTCInventoryAbilities@@QAEXJKPAVCComponent@NUISystem@@@Z=@AssignSpell@20")
#pragma comment(linker, "/alternatename:?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z=@SwapSpell@28")
int main()
{
    if (Logic::LogicTest()) return 1;
    int i, k; for (i = 0; i < 160; ++i) g_viewTable[i] = (void*)Wrong; g_viewTable[0] = (void*)DeleteView; g_viewTable[3] = (void*)FindChild; g_viewTable[60] = (void*)AddChild; g_viewTable[62] = (void*)SetDeletion; g_viewTable[83] = (void*)SetViewName; g_viewTable[124] = (void*)AddPosition; g_viewTable[142] = (void*)AddFake;
    for (i = 0; i < 4; ++i) At<void*>(g_view[i], 0) = g_viewTable; g_selfTable[0] = (void*)SetEvent; g_gamePointer = g_heroStats; g_guiPointer = g_gui; static long g_weaponValue[4] = { 0, 0, 55, 0 }; long weapon = 55, augmentation = 77;
    Part parts[3] = { { 0x20, g_gui }, { 0x29, g_heroStats }, { 0x90, g_gui } }; SetParts(g_hero, parts, 3); g_heroStats[0xC] = 1;            // the hero may use his weapons
    List things, views, ownThings, ownViews; long action[4]; void* pointer = action; void* view[4] = { g_weaponValue, g_view[1] + 0x18, g_view[2] + 0x18, g_view[3] + 0x18 }; void* thing[2] = { (void*)999, (void*)augmentation }; void* ownThing[2] = { (void*)998, (void*)weapon };
    memset(g_self, 0, sizeof g_self); At<void*>(g_self, 0) = g_selfTable; At<void*>(g_self, 0x3C) = g_weapons; At<void*>(g_self, 0x58) = g_hero;
    for (k = 0; k < 768; ++k) {            // AUGMENT, 2
        g_augmentation = (k & 1) != 0; g_known = (k & 2) != 0; bool has = (k & 4) != 0; g_works = (k & 8) != 0; int count = k >> 4 & 1, left = 1 + (k >> 5 & 1), empty = (k >> 6) % 6; bool valid = k < 384, last = k % 5 == 0;            // last: nobody else holds the definition of the weapon
        g_wanted = "CObjectAugmentationsDef"; SetLookup(has, count); if (last) At<long>(g_base[0], 4) = 0; action[0] = 2; action[1] = (long)Fill(views, view + 1, empty == 1 ? 0 : 2); action[2] = (long)Fill(things, thing, empty == 2 ? 0 : 2); action[3] = valid; At<void*>(g_self, 0x5C) = Fill(ownThings, ownThing, empty == 3 ? 0 : 2); At<void*>(g_self, 0x60) = Fill(ownViews, view + 2, empty != 4); At<long>(g_self, 0x68) = left;
        bool runs = valid && (empty == 0 || empty == 5), looks = runs && g_augmentation && g_known, augments = looks && has, done = augments && g_works; int now = left - augments; char want[300] = "";
        if (runs) sprintf(want, "%s%s%s%s%sweapons left event2 ", augments ? "augment " : "", augments && !count ? "def-gone " : "", looks && last ? "base-gone " : "", done ? "" : "delete:viewport:1 ", now == 0 ? "delete:viewport:2 " : "");
        Function(g_self, 0, &pointer); EXPECT(want); CHECK(At<long>(g_self, 0x68) == now); if (last) { CHECK(At<long>(g_base[0], 4) == 0); At<long>(g_base[0], 4) = 3; } LOOKED(looks, count);
    }
    for (k = 0; k < 128; ++k) {            // LOAD_WEAPON_DESC, 2001
        g_melee = (k & 1) != 0; bool live = (k & 2) != 0, few = (k & 4) != 0; g_present = (k & 8) != 0; int count = k >> 4 & 1; bool valid = (k & 32) == 0, last = k >= 64, runs = valid && !few && !g_present; g_known = true; g_wanted = "CWeaponDef"; SetLookup(true, count); if (last) At<long>(g_base[0], 4) = 0; At<long>(g_def[0], 0x2C) = 9; g_gui[0x2BE] = live;
        action[0] = 2001; action[1] = (long)Fill(views, view, few ? 2 : 4); action[2] = (long)Fill(things, thing, 0); action[3] = valid; char want[500] = ""; if (valid && !few) strcpy(want, "find:parent ");
        if (runs) sprintf(want + strlen(want), "make:%s %sconstruct:container:%s map:container name:container fake:viewport:container child:parent:container %s%scontainer-gone ", live ? "PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE" : "UI_TEXT_CONTAINER_DESCRIPTION_TEMPLATE_ONE_OFF", live ? "position:position:container " : "", g_melee ? "12.5" : "90", count ? "" : "def-gone ", last ? "base-gone " : "");
        Function(g_self, 0, &pointer); EXPECT(want); if (last) { CHECK(At<long>(g_base[0], 4) == 0); At<long>(g_base[0], 4) = 3; } LOOKED(runs, count);
    }
    static long slotValue[3] = { 0, 0, 0 }; void* spellViews[3] = { g_view[2] + 0x18, g_view[1] + 0x18, slotValue }; At<void*>(g_round, 0x1C) = g_round; g_gamePointer = g_round;
    for (k = 0; k < 256; ++k) {            // ASSIGN_SPELL_PC, 244
        bool valid = (k & 1) != 0, swapping = (k & 2) != 0, chosen = (k & 4) != 0, there = (k & 8) != 0, noEntry = (k & 16) != 0; int part = k >> 5 & 3; long ability = chosen ? 5 + k : 0, slot = 1 + k * 3, from = k * 7; slotValue[2] = slot;
        // part 0: the hero's abilities after a component of a lower number, 1: alone, 2: no such component, 3: before one of a higher number
        Part spells[2] = { { part == 0 ? 0x10 : 0x6F, part == 0 ? (void*)g_gui : there ? g_abilities : 0 }, { part == 0 ? 0x6F : 0x90, part == 0 && there ? (void*)g_abilities : part == 0 ? 0 : (void*)g_gui } }; if (part == 2) spells[0].Type = 0x6E; SetParts(g_hero, spells, part == 1 ? 1 : 2);
        memset(g_abilities, 0x5A, sizeof g_abilities); At<long>(g_abilities, 0x134) = ability; At<long>(g_abilities, 0x138) = from; At<void*>(g_abilities, 0x13C) = g_view[3]; g_self[0xCA] = g_self[0xCC] = 0x33; g_self[0xCB] = swapping;
        void* noViews[3] = { g_view[2] + 0x18, 0, slotValue }; action[0] = 244; action[1] = (long)Fill(views, noEntry ? noViews : spellViews, 3); action[2] = (long)Fill(things, thing, 0); action[3] = valid; bool runs = valid && part != 2 && there && chosen; char want[200] = "";
        const char* entry = noEntry ? "unknown" : "viewport"; if (runs && swapping) sprintf(want, "swap:%ld:%ld:%ld:%s:position ", ability, slot, from, entry); else if (runs) sprintf(want, "assign:%ld:%ld:%s ", ability, slot, entry);
        Function(g_self, 0, &pointer); EXPECT(want); CHECK(g_self[0xCB] == (runs ? 0 : (int)swapping) && g_self[0xCA] == 0x33 && g_self[0xCC] == 0x33);
        CHECK(At<long>(g_abilities, 0x134) == (runs ? 0 : ability) && At<long>(g_abilities, 0x138) == from && At<void*>(g_abilities, 0x13C) == g_view[3] && At<long>(g_abilities, 0x130) == 0x5A5A5A5A && At<long>(g_abilities, 0x140) == 0x5A5A5A5A);
    }
    printf(g_fails ? "0041e6d3_TEST FAIL\n" : "0041e6d3_TEST PASS\n");
    return g_fails ? 1 : 0;
}
