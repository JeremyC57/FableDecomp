#include <assert.h>
#include <stdio.h>
#include <string.h>

namespace MountFixture {

struct FixtureThing;
struct FixtureTCWallMount;
struct FixtureTCTargetingBase { FixtureThing* Target; FixtureThing* GetPTargetedThing() const { return Target; } };
struct FixtureTCCarrying {};
struct FixtureTCTrophy { bool Mountable; bool IsMountable() const { return Mountable; } };
struct FixtureFontBank {};
struct FixtureMainGameComponent { FixtureFontBank Font; const FixtureFontBank& PeekCutSceneMainFont() const { return Font; } };
struct FixtureCharString { const char* Text; FixtureCharString(const char* text) : Text(text) {} };

enum { CONTEXT_SENSITIVE_TROPHY = 9 };
enum Event { CheckRoom = 1, ShowText, Unattach, AddItem, RemoveItem, Attach, ClearLimbo };
static Event Events[12];
static int EventCount;
static void Record(Event event)
{
    assert(EventCount < 12);
    Events[EventCount++] = event;
}

template<class T> class FixtureDefPointer {
public:
    FixtureDefPointer(T* object = 0) : Object(0) { Reset(object); }
    FixtureDefPointer(const FixtureDefPointer& other) : Object(0) { Reset(other.Object); }
    ~FixtureDefPointer() { Reset(0); }
    void Reset(T* object)
    {
        if (object) ++object->References;
        if (Object) { assert(Object->References > 0); --Object->References; }
        Object = object;
    }
    T* Get() const { return Object; }
    T* operator->() const { assert(Object); return Object; }
private:
    T* Object;
};

struct FixtureContextSensitiveItemDef { int Type; mutable int References; };
struct FixtureThingBaseDef {
    const FixtureContextSensitiveItemDef* Context;
    mutable int References;
    bool GetSubDef(FixtureDefPointer<const FixtureContextSensitiveItemDef>* out) const
    {
        if (!Context) return false;
        assert(References == 3);
        out->Reset(Context);
        return true;
    }
};

namespace NInventory {
struct FixtureTCInventoryBase {
    bool HasRoom;
    bool IsSpaceInInventoryForItem(long index) const
    {
        assert(index == 0x1234);
        Record(CheckRoom);
        return HasRoom;
    }
};
}

struct FixtureTCInventoryItem {
    NInventory::FixtureTCInventoryBase* Inventory;
    long BoughtPrice;
    int GetInventoryType() const { return 11; }
    NInventory::FixtureTCInventoryBase* GetPInventory() const { return Inventory; }
    long GetBoughtPrice() const { return BoughtPrice; }
    void RemoveFromInventory() { Record(RemoveItem); assert(Inventory); Inventory = 0; }
    bool AddToInventory(NInventory::FixtureTCInventoryBase& inventory, bool a, bool b, long price, bool c, bool d)
    {
        Record(AddItem);
        assert(!a && b && !c && !d);
        Inventory = &inventory;
        BoughtPrice = price;
        return true;
    }
};

struct FixtureThing {
    FixtureTCTargetingBase* Targeting;
    FixtureTCWallMount* WallMount;
    FixtureTCCarrying* Carrying;
    FixtureTCTrophy* Trophy;
    FixtureTCInventoryItem* Item;
    NInventory::FixtureTCInventoryBase* Inventory;
    const FixtureThingBaseDef* Definition;
    bool Dead, Limbo;
    FixtureMainGameComponent Main;
    FixtureThing()
        : Targeting(0), WallMount(0), Carrying(0), Trophy(0), Item(0), Inventory(0),
          Definition(0), Dead(false), Limbo(false) {}
    bool PeekTC(const FixtureTCTargetingBase** out) const { if (Targeting) *out = Targeting; return Targeting != 0; }
    bool PeekTC(const FixtureTCTrophy** out) const { if (Trophy) *out = Trophy; return Trophy != 0; }
    bool GetTC(FixtureTCWallMount** out) { if (WallMount) *out = WallMount; return WallMount != 0; }
    bool GetTC(FixtureTCCarrying** out) { if (Carrying) *out = Carrying; return Carrying != 0; }
    bool GetTC(FixtureTCInventoryItem** out) { if (Item) *out = Item; return Item != 0; }
    bool GetTC(int id, NInventory::FixtureTCInventoryBase** out)
    {
        assert(id == 11 && Inventory);
        *out = Inventory;
        return true;
    }
    FixtureDefPointer<const FixtureThingBaseDef> GetPBaseDef() const { return FixtureDefPointer<const FixtureThingBaseDef>(Definition); }
    long GetDefGlobalIndex() const { return 0x1234; }
    const FixtureMainGameComponent& PeekComponent() const { return Main; }
    void SetInLimbo(bool limbo) { Record(ClearLimbo); assert(!limbo); Limbo = limbo; }
};

struct FixtureTCWallMount {
    FixtureThing* Object;
    long BoughtPrice;
    bool HasObjectAttached() const { return Object && !Object->Dead; }
    FixtureThing* GetObjectAttached() { return Object; }
    FixtureThing* UnattachObject(long* price)
    {
        Record(Unattach);
        FixtureThing* object = Object;
        assert(object);
        if (price) *price = BoughtPrice;
        Object = 0;
        return object;
    }
    bool AttachObject(FixtureThing& object, long price)
    {
        Record(Attach);
        assert(!Object);
        Object = &object;
        BoughtPrice = price;
        return true;
    }
};

static bool IS_THING_ALIVE(const FixtureThing* thing) { return thing && !thing->Dead; }

struct FixtureSubtitleRenderer {
    const FixtureFontBank* Font;
    const char* Text;
    unsigned long Flags;
    float Seconds;
    void SetText(const FixtureFontBank& font, const FixtureCharString& text, unsigned long flags,
                 float seconds, bool allow_skip, bool pause)
    {
        Record(ShowText);
        assert(!allow_skip && pause);
        Font = &font;
        Text = text.Text;
        Flags = flags;
        Seconds = seconds;
    }
};

struct FixturePlayerGui {
    FixtureSubtitleRenderer Subtitle;
    static FixturePlayerGui& Get() { static FixturePlayerGui gui; return gui; }
    FixtureSubtitleRenderer& GetSubtitleRenderer() { return Subtitle; }
};

struct FixtureCreatureAction_UseWallMount {
    FixtureThing* PCreature;
    FixtureThing* PObjectToUse;
    void PerformAction();
};

void FixtureCreatureAction_UseWallMount::PerformAction()
{
    if (IS_THING_ALIVE(PObjectToUse)) {
        const FixtureTCTargetingBase* ptc_targeting;
        if (PCreature->PeekTC(&ptc_targeting)) {
            FixtureThing* ptargeted_thing = ptc_targeting->GetPTargetedThing();
            FixtureTCWallMount* ptc_wall_mount;
            if (ptargeted_thing && ptargeted_thing->GetTC(&ptc_wall_mount)) {
                FixtureTCCarrying* ptc_carrying = 0;
                PCreature->GetTC(&ptc_carrying);
                if (ptc_carrying) {
                    if (IS_THING_ALIVE(PObjectToUse)) {
                        const FixtureTCTrophy* ptc_trophy = 0;
                        if (PObjectToUse->PeekTC(&ptc_trophy) && !ptc_trophy->IsMountable())
                            return;
                    }
                    bool used_wall_mount = false;
                    bool object_already_there = ptc_wall_mount->HasObjectAttached();
                    if (object_already_there) {
                        used_wall_mount = true;
                        FixtureThing* thing_on_mount = ptc_wall_mount->GetObjectAttached();
                        FixtureTCInventoryItem* ptc_inventory_item = 0;
                        if (thing_on_mount->GetTC(&ptc_inventory_item)) {
                            NInventory::FixtureTCInventoryBase* ptc_inventory;
                            PCreature->GetTC(ptc_inventory_item->GetInventoryType(), &ptc_inventory);
                            if (!ptc_inventory->IsSpaceInInventoryForItem(thing_on_mount->GetDefGlobalIndex())) {
                                FixturePlayerGui::Get().GetSubtitleRenderer().SetText(PCreature->PeekComponent().PeekCutSceneMainFont(),
                                    "You don't have room in your inventory for this item!", 0, 3.0f, false, true);
                            } else {
                                long bought_for_price = 0;
                                FixtureThing* sanity_check = ptc_wall_mount->UnattachObject(&bought_for_price);
                                (void)sanity_check;
                                ptc_inventory_item->AddToInventory(*ptc_inventory, false, true, bought_for_price, false, false);
                            }
                        } else {
                            ptc_wall_mount->UnattachObject(0);
                        }
                    }
                    object_already_there = ptc_wall_mount->HasObjectAttached();
                    if (!object_already_there && ptargeted_thing != PObjectToUse) {
                        used_wall_mount = true;
                        FixtureDefPointer<const FixtureContextSensitiveItemDef> context_sensitive_def;
                        if (PObjectToUse->GetPBaseDef().Get() &&
                            PObjectToUse->GetPBaseDef()->GetSubDef(&context_sensitive_def) &&
                            context_sensitive_def->Type == CONTEXT_SENSITIVE_TROPHY) {
                            FixtureTCInventoryItem* ptc_inventory_item;
                            long bought_for_amount = 0;
                            if (PObjectToUse->GetTC(&ptc_inventory_item) && ptc_inventory_item->GetPInventory()) {
                                bought_for_amount = ptc_inventory_item->GetBoughtPrice();
                                ptc_inventory_item->RemoveFromInventory();
                            }
                            ptc_wall_mount->AttachObject(*PObjectToUse, bought_for_amount);
                            PObjectToUse->SetInLimbo(false);
                        }
                    }
                    if (!used_wall_mount) {
                        FixturePlayerGui::Get().GetSubtitleRenderer().SetText(PCreature->PeekComponent().PeekCutSceneMainFont(),
                            "TEXT_GUI_TROPHY_MOUNTING_HELP", 10, 0.0f, false, true);
                    }
                }
            }
        }
    }
}

enum Case {
    NoObject, DeadObject, NoTargeting, NoTarget, NoMount, NoCarrying, Unmountable,
    FullInventory, SwapInventoryItems, ReplacePlainObject, SameTarget, NoBaseDef,
    NoContextDef, WrongContextType, NewObject, EmptyInventoryItem, MountOwnedItem,
    CaseCount
};

static void Check(Case scenario)
{
    EventCount = 0;
    FixturePlayerGui::Get().Subtitle.Text = 0;
    FixtureThing creature, candidate, target, old;
    FixtureTCCarrying carrying;
    FixtureTCTrophy trophy = { true };
    FixtureTCWallMount mount = { 0, 0 };
    FixtureTCTargetingBase targeting = { &target };
    NInventory::FixtureTCInventoryBase inventory = { true };
    FixtureTCInventoryItem old_item = { 0, 0 }, new_item = { 0, 34 };
    FixtureContextSensitiveItemDef context = { CONTEXT_SENSITIVE_TROPHY, 1 };
    FixtureThingBaseDef base = { &context, 1 };
    creature.Targeting = &targeting;
    creature.Carrying = &carrying;
    creature.Inventory = &inventory;
    target.WallMount = &mount;
    candidate.Trophy = &trophy;
    candidate.Definition = &base;
    candidate.Limbo = true;
    FixtureCreatureAction_UseWallMount action = { &creature, &candidate };
    Event expected[8];
    int count = 0;
    FixtureThing* expected_object = 0;
    long expected_price = 0;
    const char* expected_text = 0;
    unsigned long expected_flags = 0;
    float expected_seconds = 0.0f;

    switch (scenario) {
    case NoObject: action.PObjectToUse = 0; break;
    case DeadObject: candidate.Dead = true; break;
    case NoTargeting: creature.Targeting = 0; break;
    case NoTarget: targeting.Target = 0; break;
    case NoMount: target.WallMount = 0; break;
    case NoCarrying: creature.Carrying = 0; break;
    case Unmountable: trophy.Mountable = false; break;
    case FullInventory:
        mount.Object = &old;
        old.Item = &old_item;
        inventory.HasRoom = false;
        expected[count++] = CheckRoom;
        expected[count++] = ShowText;
        expected_text = "You don't have room in your inventory for this item!";
        expected_seconds = 3.0f;
        expected_object = &old;
        break;
    case SwapInventoryItems:
        mount.Object = &old;
        mount.BoughtPrice = 71;
        old.Item = &old_item;
        candidate.Item = &new_item;
        new_item.Inventory = &inventory;
        expected[count++] = CheckRoom;
        expected[count++] = Unattach;
        expected[count++] = AddItem;
        expected[count++] = RemoveItem;
        expected[count++] = Attach;
        expected[count++] = ClearLimbo;
        expected_object = &candidate;
        expected_price = 34;
        break;
    case ReplacePlainObject:
        mount.Object = &old;
        expected[count++] = Unattach;
        expected[count++] = Attach;
        expected[count++] = ClearLimbo;
        expected_object = &candidate;
        break;
    case SameTarget:
        action.PObjectToUse = &target;
        expected[count++] = ShowText;
        expected_text = "TEXT_GUI_TROPHY_MOUNTING_HELP";
        expected_flags = 10;
        break;
    case NoBaseDef: candidate.Definition = 0; break;
    case NoContextDef: base.Context = 0; break;
    case WrongContextType: context.Type = 3; break;
    case EmptyInventoryItem: candidate.Item = &new_item;
        expected[count++] = Attach;
        expected[count++] = ClearLimbo;
        expected_object = &candidate;
        break;
    case NewObject:
        expected[count++] = Attach;
        expected[count++] = ClearLimbo;
        expected_object = &candidate;
        break;
    case MountOwnedItem:
        candidate.Item = &new_item;
        new_item.Inventory = &inventory;
        expected[count++] = RemoveItem;
        expected[count++] = Attach;
        expected[count++] = ClearLimbo;
        expected_object = &candidate;
        expected_price = 34;
        break;
    default: assert(false);
    }

    action.PerformAction();

    if (EventCount != count)
        fprintf(stderr, "Case %d recorded %d events, expected %d\n", scenario, EventCount, count);
    assert(EventCount == count);
    for (int i = 0; i < count; ++i) assert(Events[i] == expected[i]);
    assert(mount.Object == expected_object && mount.BoughtPrice == expected_price);
    assert(candidate.Limbo == (expected_object != &candidate));
    assert(base.References == 1 && context.References == 1);
    if (scenario == SwapInventoryItems) {
        assert(old_item.Inventory == &inventory && old_item.BoughtPrice == 71);
        assert(!new_item.Inventory);
    }
    if (scenario == MountOwnedItem) assert(!new_item.Inventory);
    const FixtureSubtitleRenderer& subtitle = FixturePlayerGui::Get().Subtitle;
    if (expected_text) {
        assert(subtitle.Text && strcmp(subtitle.Text, expected_text) == 0);
        assert(subtitle.Font == &creature.Main.Font);
        assert(subtitle.Flags == expected_flags && subtitle.Seconds == expected_seconds);
    } else {
        assert(!subtitle.Text);
    }
}

}

int main()
{
    for (int i = 0; i < MountFixture::CaseCount; ++i)
        MountFixture::Check(static_cast<MountFixture::Case>(i));
    puts("00848020_TEST PASS");
    return 0;
}
