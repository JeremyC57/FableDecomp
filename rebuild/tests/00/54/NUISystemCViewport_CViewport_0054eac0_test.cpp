// Test the row on the engine viewport, child components and persistent primitive.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_LIST
// NUISystem::CViewport::~CViewport() -- release the drawing primitive and detach the viewport's fake children.
// Leaf: ??1CViewport@NUISystem@@UAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/NUISystem_CViewport.h"

#include <stdlib.h>
#include <stdio.h>
#include "engine/C2DBoxF.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CDeletion.h"

#ifdef _MSC_VER
__declspec(noreturn)
#endif
static void unexpected(const char* what) {
    puts(what);
    exit(3);
}
static int events[10], count;
static const CEnginePrimitiveHandle* expectedHandle;
static const CEnginePrimitiveHandle* notifiedHandle;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
namespace NUISystem {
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
void CChangingStateComponent::AddChildDynamically(class CCountedPointer<class CComponent> &) { unexpected("CChangingStateComponent::AddChildDynamically"); }
void CComponent::AddChildDynamically(class CCountedPointer<class CComponent> &) { unexpected("CComponent::AddChildDynamically"); }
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
void CChangingStateComponent::Update(float) { unexpected("CChangingStateComponent::Update"); }
void CComponent::Update(float) { unexpected("CComponent::Update"); }
void CComponent::UpdateColour(float) { unexpected("CComponent::UpdateColour"); }
void CComponent::UpdatePosition(float) { unexpected("CComponent::UpdatePosition"); }
void CChangingStateComponent::UpdateStateChange() { unexpected("CChangingStateComponent::UpdateStateChange"); }
void CComponent::UpdateZoom(float) { unexpected("CComponent::UpdateZoom"); }
CViewport::CViewport(long definition) : CChangingStateComponent(definition), GraphicIndex(0) {}
void CViewport::Initialise() { unexpected("Initialise"); }
void CViewport::Draw(CIEngine&,CEnginePrimitiveHandle*,long,long*,CComponent*) { unexpected("Draw"); }
C2DVector CViewport::GetSize() const { unexpected("GetSize"); return C2DVector(); }
void CViewport::FakeChildDying(CComponent*) { unexpected("FakeChildDying"); }
void CViewport::ClearHandle() { unexpected("ClearHandle"); }
C2DVector CViewport::GetDynamicSize() const { unexpected("GetDynamicSize"); return C2DVector(); }
void CViewport::AddFakeChild(CComponent*) { unexpected("AddFakeChild"); }
}

void CIVCountedPointeeBase::Delete() const { unexpected("unexpected Release"); }
CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long type) : Type(type) { IVRefCount = 0; }
CEnginePersistentPrimitiveBase::~CEnginePersistentPrimitiveBase() {}
void CEnginePersistentPrimitiveBase::NotifyReleased(const CEnginePrimitiveHandle&) { unexpected("missing last-release override"); }
bool CEnginePersistentPrimitiveBase::WasRendered() const { unexpected("WasRendered"); return false; }

class RecordingPrimitive : public CEnginePersistentPrimitiveBase {
public:
    RecordingPrimitive() : CEnginePersistentPrimitiveBase(0) {}
    virtual void Delete() const { events[count++] = 2; }
    virtual void NotifyReleased(const CEnginePrimitiveHandle& handle) { events[count++] = 1; notifiedHandle = &handle; }
    virtual void CollectStats(std::map<unsigned long,unsigned long,std::less<unsigned long>,
        std::allocator<std::pair<const unsigned long,unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const {}
};

class RecordingChild : public NUISystem::CComponent {
public:
    explicit RecordingChild(int id) : CComponent(0), number(id) {}
    virtual void SetParentViewport(NUISystem::CComponent* parent) {
        if (parent) unexpected("child retained a viewport");
        events[count++] = number;
    }
private:
    int number;
};

class ViewportFixture : public NUISystem::CViewport {
public:
    ViewportFixture(RecordingPrimitive* primitive, RecordingChild* first, RecordingChild* second)
        : CViewport(0) {
        expectedHandle = &Handle;
        Handle.SetData(primitive);
        if (first) {
            std::vector<NUISystem::CComponent*> children(2, first);
            children[1] = second;
            FakeChildren.swap(children);
        }
    }
};

int main() {
    RecordingChild first(3), second(4);
    RecordingPrimitive exclusive, shared;
    count = 0;
    { ViewportFixture empty(0, 0, 0); }
    if (count != 0) return 1;
    { ViewportFixture viewport(&exclusive, &first, &second); }
    if (count != 4 || events[0] != 1 || events[1] != 2 || events[2] != 3 || events[3] != 4 ||
        notifiedHandle != expectedHandle || exclusive.GetRefCount() != 0) return 2;
    count = 0;
    shared.AddRef();
    { ViewportFixture viewport(&shared, &second, &first); }
    if (count != 2 || events[0] != 4 || events[1] != 3 || shared.GetRefCount() != 1) return 3;
    puts("0054eac0_TEST PASS");
    return 0;
}