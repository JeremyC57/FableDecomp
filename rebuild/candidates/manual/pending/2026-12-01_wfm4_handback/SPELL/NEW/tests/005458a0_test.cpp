// Behaviour test for NUISystem::CSpellContainer::AssignSpell (0x005458A0), R-WFM4-1 form: the row's text below is pasted verbatim
// (its defines, among them the header opt-ins FABLE_RETAIL_CDELETION_SIZE_BODIES and
// FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY, the engine headers NUISystem_CSpellContainer / CSprite / CDeletion /
// CManager, and the body), and it runs on the real classes: SpellContainer derives from the engine CSpellContainer and
// SpellSprite from the engine CSprite, recording only the slots the row calls (AddChildDynamically 142, GetGraphicIndex 146,
// SetDeletion 62); CManager::GetInstance / CreateComponent(long) are instrumented stubs. 22 cases check the return value, the pending
// spell and slot, the base spells replaced by CreateComponent(EmptySlot), the deletion method and its empty parent list, the
// AddChildDynamically arguments (the BaseSpells element and the caller's counted pointer, by reference) and the exact call order.
// Leaf: ?AssignSpell@CSpellContainer@NUISystem@@UAEJAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CDELETION_SIZE_BODIES
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
long CSpellContainer::AssignSpell(CCountedPointer<CComponent>& pchild, unsigned long spell_index)
{
    unsigned long where_to_insert = spell_index;
    long result = -1;
    if (NewSpell.first == 0) {
        for (unsigned long count = 0; count < BaseSpells.size(); ++count) {
            CSprite* pchild_real = static_cast<CSprite*>(pchild.Get());
            CSprite* pbase_real = static_cast<CSprite*>(BaseSpells[count].Get());
            if (pchild_real->GetGraphicIndex() == pbase_real->GetGraphicIndex()) {
                NewSpell.first = pbase_real;
                NewSpell.second = count;
                CCountedPointer<CComponent> pempty(CManager::GetInstance()->CreateComponent(EmptySlot));
                BaseSpells[count] = pempty;
                result = count;
            }
        }
    }
    if (NewSpell.first != 0) {
        if (NewSpell.second == spell_index)
            return result;
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
// Inline-budget: the branch calls the CDeletion copy constructor at 00545a0b.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        NewSpell.first->SetDeletion(deletion);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        AddChildDynamically(BaseSpells[NewSpell.second], NewSpell.second);
        if (spell_index >= NewSpell.second)
            where_to_insert = spell_index + 1;
        result = NewSpell.second;
    }
    CDeletion deletion;
    deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
    Children[where_to_insert]->SetDeletion(deletion);
    AddChildDynamically(pchild, where_to_insert);
    NewSpell.first = pchild.Get();
    NewSpell.second = spell_index;
    return result;
}

}
// End-of-TU template instances take the size-optimised bodies of their owners (Fidelity line above).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

// ---- test fixture (everything above is the row text, verbatim) ----
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/C2DBoxF.h"
#include "engine/CDefPointer.h"

static int failures, cases;
static void check(bool ok, const char* what)
{
    if (!ok) {
        if (failures < 10)
            printf("case %d: %s\n", cases, what);
        ++failures;
    }
}
#ifdef _MSC_VER
__declspec(noreturn)
#endif
static void unexpected(const char* what)
{
    printf("unexpected call: %s\n", what);
    exit(3);
}

// Event log: what the row calls, in order.
enum EventKind { EV_GRAPHIC = 1, EV_INSTANCE, EV_CREATE, EV_DELETION, EV_ADD };
struct Event {
    int kind;
    const void* who;          // component / container the call is made on
    const void* arg;          // child pointer (EV_ADD: address of the counted-pointer argument)
    const void* arg_data;     // EV_ADD: the counted pointer's data
    long value;               // index / definition / deletion method
    bool parents_empty;       // EV_DELETION: the passed AssociatedParents list is empty
};
static Event events[64];
static int event_count;
static void log_event(int kind, const void* who, const void* arg, const void* arg_data, long value, bool parents_empty)
{
    if (event_count >= 64)
        unexpected("event overflow");
    Event e = { kind, who, arg, arg_data, value, parents_empty };
    events[event_count++] = e;
}

static int manager_token;                     // CManager::GetInstance's result (never dereferenced: CreateComponent is non-virtual)
static NUISystem::CComponent* created[8];
static int created_count;
static unsigned long next_graphic_for_created;
static int live_sprites;

CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CCharString::CCharString() { }   // CComponent's name member; never read by this row
CCharString::~CCharString() { }

namespace NUISystem {

// The engine bases: only what this row reaches is real; every other virtual aborts.
CUIInterface::~CUIInterface() { }
void CUIInterface::Update(float) { unexpected("CUIInterface::Update"); }
void CUIInterface::Draw(CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*) { unexpected("CUIInterface::Draw"); }
CObserver::CObserver() { }
CObserver::~CObserver() { }
bool CObserver::IsObservingEvent(EEvent) { unexpected("CObserver::IsObservingEvent"); return false; }
void CObserver::ObserveEvent(EEvent) { unexpected("CObserver::ObserveEvent"); }
void CObserver::IgnoreEvent(EEvent) { unexpected("CObserver::IgnoreEvent"); }
void CObserver::IgnoreAllEvents() { unexpected("CObserver::IgnoreAllEvents"); }
void CObserver::ObserveAllEvents() { unexpected("CObserver::ObserveAllEvents"); }
void CObserver::SetPreventObserving(bool) { unexpected("CObserver::SetPreventObserving"); }
CComponent::CComponent(long) { }
CComponent::~CComponent() { }
CChangingStateComponent::CChangingStateComponent(long definition) : CComponent(definition) { }
CChangingStateComponent::~CChangingStateComponent() { }
CSprite::CSprite(long definition) : CChangingStateComponent(definition) { }
CSprite::~CSprite() { }
CSpellContainer::CSpellContainer(long definition) : CChangingStateComponent(definition) { }
CSpellContainer::~CSpellContainer() { }

// Every other virtual of the four engine classes (their vtables are emitted here): never reached by this row.
void CSpellContainer::AcceptAssignments() { unexpected("CSpellContainer::AcceptAssignments"); }
void CComponent::AddAction(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddAction"); }
void CComponent::AddActionIAmParamOf(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionIAmParamOf"); }
void CComponent::AddActionOnBack(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnBack"); }
void CComponent::AddActionOnDesctruction(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnDesctruction"); }
void CComponent::AddActionOnDraggedDown(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnDraggedDown"); }
void CComponent::AddActionOnDraggedUp(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnDraggedUp"); }
void CComponent::AddActionOnDropped(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnDropped"); }
void CComponent::AddActionOnDroppedNowhere(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnDroppedNowhere"); }
void CComponent::AddActionOnHovered(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnHovered"); }
void CComponent::AddActionOnInactive(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnInactive"); }
void CComponent::AddActionOnLeftClicked(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnLeftClicked"); }
void CComponent::AddActionOnLeftHeld(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnLeftHeld"); }
void CComponent::AddActionOnLeftUnclicked(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnLeftUnclicked"); }
void CComponent::AddActionOnRightClicked(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnRightClicked"); }
void CComponent::AddActionOnSelected(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnSelected"); }
void CComponent::AddActionOnUnhovered(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddActionOnUnhovered"); }
void CComponent::AddChild(class CCountedPointer<class CComponent> &) { unexpected("CComponent::AddChild"); }
void CSpellContainer::AddChildAndSetOffsets(class CCountedPointer<class CComponent> &) { unexpected("CSpellContainer::AddChildAndSetOffsets"); }
void CChangingStateComponent::AddChildDynamically(class CCountedPointer<class CComponent> &) { unexpected("CChangingStateComponent::AddChildDynamically"); }
void CComponent::AddChildDynamically(class CCountedPointer<class CComponent> &) { unexpected("CComponent::AddChildDynamically"); }
void CSpellContainer::AddChildDynamically(class CCountedPointer<class CComponent> &, unsigned long) { unexpected("CSpellContainer::AddChildDynamically"); }
void CComponent::AddChildFront(class CCountedPointer<class CComponent> &) { unexpected("CComponent::AddChildFront"); }
void CComponent::AddPositionChild(class CComponent *) { unexpected("CComponent::AddPositionChild"); }
void CComponent::AddPreAction(class CCountedPointer<class CAction> &) { unexpected("CComponent::AddPreAction"); }
bool CChangingStateComponent::AllChildrenChangedState() { unexpected("CChangingStateComponent::AllChildrenChangedState"); }
class C2DVector CComponent::CanMove(class C2DVector const &) { unexpected("CComponent::CanMove"); }
float CComponent::CanScroll(bool, class C2DBoxF &) { unexpected("CComponent::CanScroll"); }
void CComponent::ChangeColour(class CRGBColour const &, float, bool) { unexpected("CComponent::ChangeColour"); }
void CComponent::ChangeColourDelta(class CRGBColour const &, float, bool) { unexpected("CComponent::ChangeColourDelta"); }
void CComponent::ChangePosition(class C2DVector const &, float, bool) { unexpected("CComponent::ChangePosition"); }
void CComponent::ChangePositionDelta(class C2DVector const &, float, bool) { unexpected("CComponent::ChangePositionDelta"); }
void CChangingStateComponent::ChangeState(unsigned long) { unexpected("CChangingStateComponent::ChangeState"); }
void CChangingStateComponent::ChangeState(unsigned long, float) { unexpected("CChangingStateComponent::ChangeState"); }
void CComponent::ChangeState(class CUIState &) { unexpected("CComponent::ChangeState"); }
void CComponent::ChangeState(unsigned long) { unexpected("CComponent::ChangeState"); }
void CComponent::ChangeState(unsigned long, float) { unexpected("CComponent::ChangeState"); }
void CComponent::ChangeTargetPositionDelta(class C2DVector const &, float, bool) { unexpected("CComponent::ChangeTargetPositionDelta"); }
void CComponent::ChangeZoom(class C2DVector const &, float, bool) { unexpected("CComponent::ChangeZoom"); }
void CComponent::ChangeZoomDelta(class C2DVector const &, float, bool) { unexpected("CComponent::ChangeZoomDelta"); }
bool CChangingStateComponent::ChangedState() { unexpected("CChangingStateComponent::ChangedState"); }
bool CComponent::ChangedState() { unexpected("CComponent::ChangedState"); }
bool CChangingStateComponent::ChangedStateLastUpdate() { unexpected("CChangingStateComponent::ChangedStateLastUpdate"); }
void CComponent::ClearHandle() { unexpected("CComponent::ClearHandle"); }
void CComponent::Die() { unexpected("CComponent::Die"); }
void CComponent::Draw(class CIEngine &, class CEnginePrimitiveHandle *, long, long *, class CComponent *) { unexpected("CComponent::Draw"); }
void CSprite::Draw(class CIEngine &, class CEnginePrimitiveHandle *, long, long *, class CComponent *) { unexpected("CSprite::Draw"); }
void CComponent::ExecuteActions(class std::list<class CCountedPointer<class CAction>, class std::allocator<class CCountedPointer<class CAction> > > *) { unexpected("CComponent::ExecuteActions"); }
void CComponent::FakeChildDying(class CComponent *) { unexpected("CComponent::FakeChildDying"); }
void CComponent::FindAllChildren(class CCharString, class std::list<class CComponent *, class std::allocator<class CComponent *> > &) { unexpected("CComponent::FindAllChildren"); }
void CComponent::FindAllChildrenOfType(enum EType, class std::list<class CComponent *, class std::allocator<class CComponent *> > &) { unexpected("CComponent::FindAllChildrenOfType"); }
class CComponent * CComponent::FindChild(class CCharString) { unexpected("CComponent::FindChild"); }
class CComponent * CComponent::FindChildForward(class CCharString) { unexpected("CComponent::FindChildForward"); }
class CComponent * CComponent::FindChildNonRecursive(class CCharString) { unexpected("CComponent::FindChildNonRecursive"); }
class CComponent * CComponent::FindComponent(class CComponent *) { unexpected("CComponent::FindComponent"); }
class CComponent * CComponent::FindFirstChildOfType(enum EType) { unexpected("CComponent::FindFirstChildOfType"); }
class CComponent * CComponent::FindFirstChildOfTypeNonRecursive(enum EType) { unexpected("CComponent::FindFirstChildOfTypeNonRecursive"); }
void CChangingStateComponent::ForceState(unsigned long, bool) { unexpected("CChangingStateComponent::ForceState"); }
void CComponent::ForceState(unsigned long, bool) { unexpected("CComponent::ForceState"); }
class std::vector<class CCountedPointer<class CComponent>, class std::allocator<class CCountedPointer<class CComponent> > > & CSpellContainer::GetBaseSpells() { unexpected("CSpellContainer::GetBaseSpells"); }
class C2DBoxF CComponent::GetBoundingBox() const { unexpected("CComponent::GetBoundingBox"); }
class std::vector<class CCountedPointer<class CComponent>, class std::allocator<class CCountedPointer<class CComponent> > > & CComponent::GetChildren() { unexpected("CComponent::GetChildren"); }
class CRGBColour CComponent::GetColour() const { unexpected("CComponent::GetColour"); }
class CUIState * CChangingStateComponent::GetCurrentState() { unexpected("CChangingStateComponent::GetCurrentState"); }
class CUIState * CComponent::GetCurrentState() { unexpected("CComponent::GetCurrentState"); }
unsigned long CChangingStateComponent::GetCurrentStateIndex() { unexpected("CChangingStateComponent::GetCurrentStateIndex"); }
unsigned long CComponent::GetCurrentStateIndex() { unexpected("CComponent::GetCurrentStateIndex"); }
long CComponent::GetDefIndex() const { unexpected("CComponent::GetDefIndex"); }
class CDeletion & CComponent::GetDeletion() { unexpected("CComponent::GetDeletion"); }
class C2DVector CComponent::GetDynamicSize() const { unexpected("CComponent::GetDynamicSize"); }
class C2DVector CSprite::GetDynamicSize() const { unexpected("CSprite::GetDynamicSize"); }
class CCharString CComponent::GetName() { unexpected("CComponent::GetName"); }
class CComponent * CComponent::GetParent() const { unexpected("CComponent::GetParent"); }
class CRGBColour CComponent::GetParentColour() const { unexpected("CComponent::GetParentColour"); }
class C2DVector CComponent::GetParentPosition() const { unexpected("CComponent::GetParentPosition"); }
class CComponent * CComponent::GetParentViewport() { unexpected("CComponent::GetParentViewport"); }
class C2DVector CComponent::GetParentZoom() const { unexpected("CComponent::GetParentZoom"); }
class C2DVector CComponent::GetPosition() const { unexpected("CComponent::GetPosition"); }
class CComponent * CComponent::GetPositionParent() { unexpected("CComponent::GetPositionParent"); }
class C2DVector CComponent::GetRelativeRenderPosition() { unexpected("CComponent::GetRelativeRenderPosition"); }
class C2DVector CComponent::GetRelativeRenderZoom() { unexpected("CComponent::GetRelativeRenderZoom"); }
class CRGBColour const & CComponent::GetRenderColour() const { unexpected("CComponent::GetRenderColour"); }
long CComponent::GetRenderLayer() const { unexpected("CComponent::GetRenderLayer"); }
class C2DVector const & CComponent::GetRenderPosition() const { unexpected("CComponent::GetRenderPosition"); }
class C2DVector const & CComponent::GetRenderZoom() const { unexpected("CComponent::GetRenderZoom"); }
class C2DVector CComponent::GetSize() const { unexpected("CComponent::GetSize"); }
class C2DVector CSprite::GetSize() const { unexpected("CSprite::GetSize"); }
class CUIState * CChangingStateComponent::GetState(unsigned long) { unexpected("CChangingStateComponent::GetState"); }
class CUIState const * CChangingStateComponent::GetState(unsigned long) const { unexpected("CChangingStateComponent::GetState"); }
class std::map<unsigned long, class CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CUIState> > > & CComponent::GetStates() { unexpected("CComponent::GetStates"); }
class CRGBColour CComponent::GetTargetColour() const { unexpected("CComponent::GetTargetColour"); }
class C2DVector CComponent::GetTargetPosition() const { unexpected("CComponent::GetTargetPosition"); }
class C2DVector CComponent::GetTargetRelativeRenderPosition() const { unexpected("CComponent::GetTargetRelativeRenderPosition"); }
class C2DVector CComponent::GetTargetRelativeRenderZoom() const { unexpected("CComponent::GetTargetRelativeRenderZoom"); }
class C2DVector CComponent::GetTargetRenderPosition() const { unexpected("CComponent::GetTargetRenderPosition"); }
unsigned long CChangingStateComponent::GetTargetStateIndex() const { unexpected("CChangingStateComponent::GetTargetStateIndex"); }
unsigned long CComponent::GetTargetStateIndex() const { unexpected("CComponent::GetTargetStateIndex"); }
class C2DVector CComponent::GetTargetZoom() const { unexpected("CComponent::GetTargetZoom"); }
enum EType CComponent::GetType() const { unexpected("CComponent::GetType"); }
float CChangingStateComponent::GetUpdateTime() const { unexpected("CChangingStateComponent::GetUpdateTime"); }
float CComponent::GetUpdateTime() const { unexpected("CComponent::GetUpdateTime"); }
class C2DVector CComponent::GetZoom() const { unexpected("CComponent::GetZoom"); }
bool CComponent::HasChild(class CComponent *) const { unexpected("CComponent::HasChild"); }
bool CChangingStateComponent::HasState(unsigned long) { unexpected("CChangingStateComponent::HasState"); }
bool CComponent::HasState(unsigned long) { unexpected("CComponent::HasState"); }
bool CComponent::HasStateInChildren(unsigned long) { unexpected("CComponent::HasStateInChildren"); }
void CChangingStateComponent::Initialise() { unexpected("CChangingStateComponent::Initialise"); }
void CComponent::Initialise() { unexpected("CComponent::Initialise"); }
void CSprite::Initialise() { unexpected("CSprite::Initialise"); }
bool CChangingStateComponent::InternalChanged() { unexpected("CChangingStateComponent::InternalChanged"); }
bool CComponent::IsAllowedToScroll() const { unexpected("CComponent::IsAllowedToScroll"); }
bool CComponent::IsBastardChild() const { unexpected("CComponent::IsBastardChild"); }
bool CComponent::IsClickable() const { unexpected("CComponent::IsClickable"); }
bool CComponent::IsDrawFromViewport() const { unexpected("CComponent::IsDrawFromViewport"); }
bool CComponent::IsIndependent() const { unexpected("CComponent::IsIndependent"); }
bool CComponent::IsLayerIndependent() const { unexpected("CComponent::IsLayerIndependent"); }
bool CComponent::IsPCStyle() const { unexpected("CComponent::IsPCStyle"); }
bool CChangingStateComponent::IsPositionIndependent() const { unexpected("CChangingStateComponent::IsPositionIndependent"); }
bool CComponent::IsPositionIndependent() const { unexpected("CComponent::IsPositionIndependent"); }
bool CComponent::IsPositionIsCenter() const { unexpected("CComponent::IsPositionIsCenter"); }
bool CComponent::IsUsingRelativePosition() const { unexpected("CComponent::IsUsingRelativePosition"); }
bool CComponent::IsUsingRelativeZoom() const { unexpected("CComponent::IsUsingRelativeZoom"); }
bool CChangingStateComponent::IsZoomIndependent() const { unexpected("CChangingStateComponent::IsZoomIndependent"); }
bool CComponent::IsZoomIndependent() const { unexpected("CComponent::IsZoomIndependent"); }
class CDefPointer<class CUIDef const> CComponent::LoadAndReturnDef() const { unexpected("CComponent::LoadAndReturnDef"); }
void CComponent::MakeAvailable() { unexpected("CComponent::MakeAvailable"); }
void CComponent::MakeAvailableDynamically() { unexpected("CComponent::MakeAvailableDynamically"); }
void CComponent::MakeUnavailable() { unexpected("CComponent::MakeUnavailable"); }
void CComponent::MakeUnavailableDynamically() { unexpected("CComponent::MakeUnavailableDynamically"); }
void CChangingStateComponent::OnActivate() { unexpected("CChangingStateComponent::OnActivate"); }
void CChangingStateComponent::OnDeactivate() { unexpected("CChangingStateComponent::OnDeactivate"); }
void CComponent::OnObserverRemove() { unexpected("CComponent::OnObserverRemove"); }
void CComponent::PositionChildDying(class CComponent *) { unexpected("CComponent::PositionChildDying"); }
void CComponent::PositionParentDying(class CComponent *) { unexpected("CComponent::PositionParentDying"); }
void CChangingStateComponent::ProcessChangeState() { unexpected("CChangingStateComponent::ProcessChangeState"); }
void CComponent::ProcessChangeState() { unexpected("CComponent::ProcessChangeState"); }
void CComponent::ProcessEvent(enum EEvent) { unexpected("CComponent::ProcessEvent"); }
void CComponent::RemoveChild(unsigned long) { unexpected("CComponent::RemoveChild"); }
void CComponent::RemoveFromHoveredList() { unexpected("CComponent::RemoveFromHoveredList"); }
void CComponent::ResetState() { unexpected("CComponent::ResetState"); }
void CComponent::SetColour(class CRGBColour const &) { unexpected("CComponent::SetColour"); }
void CComponent::SetDeletion(class CDeletion) { unexpected("CComponent::SetDeletion"); }
void CSpellContainer::SetEmptySlotDef(unsigned long) { unexpected("CSpellContainer::SetEmptySlotDef"); }
void CSprite::SetGraphicIndex(unsigned long) { unexpected("CSprite::SetGraphicIndex"); }
void CComponent::SetName(class CCharString const &) { unexpected("CComponent::SetName"); }
void CComponent::SetPAcceptButton(class CComponent *) { unexpected("CComponent::SetPAcceptButton"); }
void CComponent::SetParent(class CComponent *) { unexpected("CComponent::SetParent"); }
void CComponent::SetParentColour(class CRGBColour &) { unexpected("CComponent::SetParentColour"); }
void CComponent::SetParentPosition(class C2DVector &) { unexpected("CComponent::SetParentPosition"); }
void CComponent::SetParentViewport(class CComponent *) { unexpected("CComponent::SetParentViewport"); }
void CComponent::SetParentZoom(class C2DVector &) { unexpected("CComponent::SetParentZoom"); }
void CComponent::SetPosition(class C2DVector const &) { unexpected("CComponent::SetPosition"); }
void CComponent::SetPositionParent(class CComponent *) { unexpected("CComponent::SetPositionParent"); }
void CComponent::SetRelativeParentPosition(class C2DVector &) { unexpected("CComponent::SetRelativeParentPosition"); }
void CComponent::SetRelativeParentZoom(class C2DVector &) { unexpected("CComponent::SetRelativeParentZoom"); }
void CComponent::SetRelativeRenderPosition(class C2DVector) { unexpected("CComponent::SetRelativeRenderPosition"); }
class C2DVector CComponent::SetRelativeRenderZoom(class C2DVector) { unexpected("CComponent::SetRelativeRenderZoom"); }
void CComponent::SetRenderColour(class CRGBColour &) { unexpected("CComponent::SetRenderColour"); }
void CComponent::SetRenderPosition(class C2DVector &) { unexpected("CComponent::SetRenderPosition"); }
void CComponent::SetRenderZoom(class C2DVector &) { unexpected("CComponent::SetRenderZoom"); }
void CComponent::SetZoom(class C2DVector const &) { unexpected("CComponent::SetZoom"); }
void CSpellContainer::UnAssignSpell(unsigned long) { unexpected("CSpellContainer::UnAssignSpell"); }
void CChangingStateComponent::Update(float) { unexpected("CChangingStateComponent::Update"); }
void CComponent::Update(float) { unexpected("CComponent::Update"); }
void CComponent::UpdateColour(float) { unexpected("CComponent::UpdateColour"); }
void CComponent::UpdatePosition(float) { unexpected("CComponent::UpdatePosition"); }
void CChangingStateComponent::UpdateStateChange() { unexpected("CChangingStateComponent::UpdateStateChange"); }
void CComponent::UpdateZoom(float) { unexpected("CComponent::UpdateZoom"); }

CManager* __fastcall CManager::GetInstance()
{
    log_event(EV_INSTANCE, 0, 0, 0, 0, false);
    return reinterpret_cast<CManager*>(&manager_token);
}
}

// A spell icon: the real CSprite, with the two slots the row calls recorded.
class SpellSprite : public NUISystem::CSprite {
public:
    explicit SpellSprite(unsigned long graphic) : NUISystem::CSprite(0) { GraphicIndex = graphic; ++live_sprites; }
    virtual ~SpellSprite() { --live_sprites; }
    virtual unsigned long GetGraphicIndex()
    {
        log_event(EV_GRAPHIC, this, 0, 0, (long)GraphicIndex, false);
        return NUISystem::CSprite::GetGraphicIndex();
    }
    virtual void SetDeletion(NUISystem::CDeletion deletion)
    {
        log_event(EV_DELETION, this, 0, 0, (long)deletion.Method, deletion.AssociatedParents.empty());
    }
};

NUISystem::CComponent* NUISystem::CManager::CreateComponent(long definition)
{
    check(this == reinterpret_cast<CManager*>(&manager_token), "CreateComponent called on GetInstance's result");
    SpellSprite* slot = new SpellSprite(next_graphic_for_created);
    log_event(EV_CREATE, this, slot, 0, definition, false);
    if (created_count < 8)
        created[created_count++] = slot;
    return slot;
}

// The real CSpellContainer, with AddChildDynamically (slot 142) recorded. It also puts the child in place, as the
// retail override does for the slot it is given, so the container's children stay consistent between calls.
class SpellContainer : public NUISystem::CSpellContainer {
public:
    SpellContainer() : NUISystem::CSpellContainer(0) { NewSpell.first = 0; NewSpell.second = 0; EmptySlot = 0; }
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent>& child, unsigned long index)
    {
        log_event(EV_ADD, this, &child, child.Get(), (long)index, false);
    }
    void Fill(SpellSprite** sprites, int count)
    {
        for (int i = 0; i < count; ++i) {
            CCountedPointer<NUISystem::CComponent> p(sprites[i]);
            Children.push_back(p);                   // the slot child and its base spell share one count
            if (i < count - 1)
                BaseSpells.push_back(p);             // the last child is the one past the slots (re-added base spells shift it)
        }
    }
    void SetPending(NUISystem::CComponent* spell, unsigned long slot) { NewSpell.first = spell; NewSpell.second = slot; }
    void SetEmptySlotDefinition(long def) { EmptySlot = def; }
    NUISystem::CComponent* Pending() const { return NewSpell.first; }
    unsigned long PendingSlot() const { return NewSpell.second; }
    NUISystem::CComponent* Base(unsigned long i) { return BaseSpells[i].Get(); }
    CCountedPointer<NUISystem::CComponent>* BaseAddress(unsigned long i) { return &BaseSpells[i]; }
    NUISystem::CComponent* Child(unsigned long i) { return Children[i].Get(); }
    unsigned long BaseCount() const { return BaseSpells.size(); }
};

static void begin_case()
{
    ++cases;
    event_count = 0;
    created_count = 0;
}
static bool is(int i, int kind, const void* who, long value)
{
    return i < event_count && events[i].kind == kind && events[i].who == who && events[i].value == value;
}

// Three spell slots (base spells with these graphics) and one more child after them.
struct Scene {
    SpellContainer c;
    SpellSprite* s[4];
    Scene(unsigned long g0, unsigned long g1, unsigned long g2)
    {
        s[0] = new SpellSprite(g0); s[1] = new SpellSprite(g1); s[2] = new SpellSprite(g2); s[3] = new SpellSprite(1000);
        c.Fill(s, 4);
        c.SetEmptySlotDefinition(0x5A);
    }
};

// No pending spell; the new spell's graphic matches base slot `match`; it is put in `slot`.
static void case_first_assignment(unsigned long match, unsigned long slot)
{
    begin_case();
    unsigned long g[3] = { 10, 20, 30 };
    Scene sc(g[0], g[1], g[2]);
    next_graphic_for_created = 77;
    CCountedPointer<NUISystem::CComponent> spell(new SpellSprite(g[match]));
    NUISystem::CComponent* spell_raw = spell.Get();
    SpellSprite* matched = sc.s[match];
    long r = sc.c.AssignSpell(spell, slot);
    int e = 0;
    // the scan: the new spell's graphic, then the base's, for every slot (no early exit)
    for (unsigned long k = 0; k < 3; ++k) {
        check(is(e, EV_GRAPHIC, spell_raw, (long)g[match]), "scan reads the new spell's graphic first");
        ++e;
        check(events[e].kind == EV_GRAPHIC && events[e].who == (k == match ? (void*)matched : (void*)sc.s[k]), "scan reads the base graphic second");
        ++e;
        if (k == match) {
            check(is(e, EV_INSTANCE, 0, 0), "the empty slot comes from CManager::GetInstance");
            ++e;
            check(events[e].kind == EV_CREATE && events[e].value == 0x5A, "CreateComponent(EmptySlot)");
            ++e;
        }
    }
    check(created_count == 1 && sc.c.Base(match) == created[0], "the matched base slot holds the empty-slot component");
    if (slot == match) {
        check(r == (long)match, "same slot: returns the matched slot");
        check(e == event_count, "same slot: nothing else happens");
        check(sc.c.Pending() == matched && sc.c.PendingSlot() == match, "same slot: the base spell stays pending");
        return;
    }
    check(is(e, EV_DELETION, matched, 1) && events[e].parents_empty, "the matched base spell is deleted (this instance)");
    ++e;
    check(is(e, EV_ADD, &sc.c, (long)match) && events[e].arg == sc.c.BaseAddress(match) && events[e].arg_data == created[0],
          "the empty slot is added back at the matched index");
    ++e;
    unsigned long where = slot >= match ? slot + 1 : slot;
    check(is(e, EV_DELETION, sc.s[where], 1) && events[e].parents_empty, "the child at the insert point is deleted");
    ++e;
    check(is(e, EV_ADD, &sc.c, (long)where) && events[e].arg == &spell && events[e].arg_data == spell_raw,
          "the new spell is added at the insert point (by reference)");
    ++e;
    check(e == event_count, "no further calls");
    check(r == (long)match, "returns the slot the spell came from");
    check(sc.c.Pending() == spell_raw && sc.c.PendingSlot() == slot, "the new spell is pending in its slot");
}

// No pending spell and no base graphic matches.
static void case_no_match(unsigned long slot)
{
    begin_case();
    Scene sc(10, 20, 30);
    CCountedPointer<NUISystem::CComponent> spell(new SpellSprite(99));
    NUISystem::CComponent* spell_raw = spell.Get();
    long r = sc.c.AssignSpell(spell, slot);
    check(event_count == 8, "three graphic pairs, one deletion, one add");
    check(created_count == 0, "no empty slot is made");
    check(is(6, EV_DELETION, sc.s[slot], 1) && events[6].parents_empty, "the slot's child is deleted");
    check(is(7, EV_ADD, &sc.c, (long)slot) && events[7].arg == &spell, "the new spell is added in the slot");
    check(r == -1, "returns -1");
    check(sc.c.Pending() == spell_raw && sc.c.PendingSlot() == slot, "the new spell is pending");
    check(sc.c.Base(0) == sc.s[0] && sc.c.Base(1) == sc.s[1] && sc.c.Base(2) == sc.s[2], "base spells unchanged");
}

// A spell is already pending in `pending_slot`; the next one goes to `slot`.
static void case_pending(unsigned long pending_slot, unsigned long slot)
{
    begin_case();
    Scene sc(10, 20, 30);
    SpellSprite* pending = new SpellSprite(55);
    sc.c.SetPending(pending, pending_slot);
    CCountedPointer<NUISystem::CComponent> spell(new SpellSprite(20));   // matches a base, but nothing is scanned
    NUISystem::CComponent* spell_raw = spell.Get();
    long r = sc.c.AssignSpell(spell, slot);
    if (slot == pending_slot) {
        check(event_count == 0 && r == -1, "same slot as the pending spell: returns -1 and does nothing");
        check(sc.c.Pending() == pending && sc.c.PendingSlot() == pending_slot, "pending spell unchanged");
        delete pending;
        return;
    }
    unsigned long where = slot >= pending_slot ? slot + 1 : slot;
    int e = 0;
    check(is(e, EV_DELETION, pending, 1) && events[e].parents_empty, "the pending spell is deleted first");
    ++e;
    check(is(e, EV_ADD, &sc.c, (long)pending_slot) && events[e].arg == sc.c.BaseAddress(pending_slot) &&
          events[e].arg_data == sc.s[pending_slot], "its slot's base spell is added back");
    ++e;
    check(is(e, EV_DELETION, sc.s[where], 1) && events[e].parents_empty, "the child at the insert point is deleted");
    ++e;
    check(is(e, EV_ADD, &sc.c, (long)where) && events[e].arg == &spell, "the new spell is added at the insert point");
    ++e;
    check(e == event_count, "no further calls");
    check(r == (long)pending_slot, "returns the pending spell's slot");
    check(sc.c.Pending() == spell_raw && sc.c.PendingSlot() == slot, "the new spell is pending in the requested slot");
    check(created_count == 0, "no empty slot is made");
    delete pending;
}

// Two base slots share the new spell's graphic: both are replaced, the later one is the one remembered.
static void case_two_matches()
{
    begin_case();
    Scene sc(20, 10, 20);
    next_graphic_for_created = 77;
    CCountedPointer<NUISystem::CComponent> spell(new SpellSprite(20));
    long r = sc.c.AssignSpell(spell, 1);
    check(created_count == 2, "both matching base slots get an empty slot");
    check(sc.c.Base(0) == created[0] && sc.c.Base(2) == created[1], "in scan order");
    check(r == 2, "the result is the last match");
    // pending was base 2 (slot 2): it is deleted, slot 2 gets its base (the empty slot) back, the spell goes in slot 1
    int d = -1, a = -1;
    for (int i = 0; i < event_count; ++i) {
        if (d < 0 && events[i].kind == EV_DELETION) d = i;
        if (a < 0 && events[i].kind == EV_ADD) a = i;
    }
    check(d >= 0 && events[d].who == sc.s[2], "the last matched base spell is the one deleted");
    check(a >= 0 && events[a].value == 2 && events[a].arg_data == created[1], "its slot gets the second empty slot");
    check(events[event_count - 1].kind == EV_ADD && events[event_count - 1].value == 1, "the spell goes in slot 1 (below the pending slot)");
    check(sc.c.PendingSlot() == 1, "pending slot 1");
}

int main()
{
    for (unsigned long match = 0; match < 3; ++match)
        for (unsigned long slot = 0; slot < 3; ++slot)
            case_first_assignment(match, slot);
    for (unsigned long slot = 0; slot < 3; ++slot)
        case_no_match(slot);
    for (unsigned long p = 0; p < 3; ++p)
        for (unsigned long slot = 0; slot < 3; ++slot)
            case_pending(p, slot);
    case_two_matches();
    if (failures) {
        printf("005458a0_TEST FAIL (%d of %d cases)\n", failures, cases);
        return 1;
    }
    printf("005458a0_TEST PASS (%d cases)\n", cases);
    return 0;
}
