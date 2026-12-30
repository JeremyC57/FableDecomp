// Behaviour test for 0x00550030: the deleting destructor of NUISystem::CText ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
extern "C" void __fastcall Destroy0(void* object) { Note("~NUISystem::CText", object); }
#pragma comment(linker, "/alternatename:??1CText@NUISystem@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ObserveAllEvents@CObserver@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IgnoreAllEvents@CObserver@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IgnoreEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ProcessEvent@CComponent@NUISystem@@UAEXW4EEvent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAlignment@CText@NUISystem@@UBE?AW4ETextAlignement@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ForceWidth@CText@NUISystem@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTextWindow@CText@NUISystem@@UAEAAVC2DBoxF@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetTextWindow@CText@NUISystem@@UAEXAAVC2DBoxF@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetFont@CText@NUISystem@@UAEAAV?$CCountedPointer@VCFontBank@@@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetValue@CText@NUISystem@@UAEXABVCCharString@@_N1@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetValue@CText@NUISystem@@UAEXABVCWideString@@_N1@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetValue@CText@NUISystem@@UAEXKABVCWideString@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetValue@CText@NUISystem@@UAEABVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDeactivate@CChangingStateComponent@NUISystem@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnActivate@CChangingStateComponent@NUISystem@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AllChildrenChangedState@CChangingStateComponent@NUISystem@@MAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ChangedStateLastUpdate@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateStateChange@CChangingStateComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetState@CChangingStateComponent@NUISystem@@UBEPBVCUIState@2@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveFromHoveredList@CComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsClickable@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ExecuteActions@CComponent@NUISystem@@UAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnDesctruction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetRenderLayer@CComponent@NUISystem@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?PositionParentDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PositionChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPositionParent@CComponent@NUISystem@@UAEPAV12@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetPositionParent@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@V3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRelativeRenderPosition@CComponent@NUISystem@@UAEXVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRelativeRenderPosition@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingRelativePosition@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingRelativeZoom@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetRelativeParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRelativeParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsPCStyle@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDynamicSize@CText@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CanMove@CComponent@NUISystem@@UAE?AVC2DVector@@ABV3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnObserverRemove@CComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?LoadAndReturnDef@CComponent@NUISystem@@UBE?AV?$CDefPointer@$$CBVCUIDef@NUISystem@@@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefIndex@CComponent@NUISystem@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPositionIsCenter@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDrawFromViewport@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsLayerIndependent@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsZoomIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPositionIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsIndependent@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBastardChild@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetParentViewport@CComponent@NUISystem@@UAEPAV12@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAllowedToScroll@CComponent@NUISystem@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?FindFirstChildOfTypeNonRecursive@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MakeAvailableDynamically@CText@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MakeAvailable@CText@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MakeUnavailableDynamically@CText@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MakeUnavailable@CText@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearHandle@CComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetParentViewport@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CanScroll@CText@NUISystem@@UAEM_NAAVC2DBoxF@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetStateIndex@CChangingStateComponent@NUISystem@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateIndex@CChangingStateComponent@NUISystem@@UAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?FindComponent@CComponent@NUISystem@@UAEPAV12@PAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CComponent@NUISystem@@UAE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetName@CComponent@NUISystem@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetStates@CComponent@NUISystem@@UAEAAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Die@CComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnLeftUnclicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnUnhovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnHovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedDown@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedUp@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnDroppedNowhere@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnDropped@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnRightClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnLeftHeld@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnLeftClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnInactive@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddPreAction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnBack@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddActionOnSelected@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddAction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CComponent@NUISystem@@UBE?AW4EType@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveChild@CComponent@NUISystem@@UAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDeletion@CComponent@NUISystem@@UAEAAVCDeletion@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDeletion@CComponent@NUISystem@@UAEXVCDeletion@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddChildFront@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddChildDynamically@CChangingStateComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddChild@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ProcessChangeState@CChangingStateComponent@NUISystem@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTargetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetUpdateTime@CChangingStateComponent@NUISystem@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChildren@CComponent@NUISystem@@UAEAAV?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetParent@CComponent@NUISystem@@UBEPAV12@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetParent@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ChangedState@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ChangeState@CChangingStateComponent@NUISystem@@UAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeState@CChangingStateComponent@NUISystem@@UAEXKM@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeState@CComponent@NUISystem@@UAEXAAVCUIState@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasStateInChildren@CComponent@NUISystem@@UAE_NK@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasState@CChangingStateComponent@NUISystem@@UAE_NK@Z=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CText@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ForceState@CChangingStateComponent@NUISystem@@UAEXK_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetState@CComponent@NUISystem@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateColour@CComponent@NUISystem@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeColourDelta@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeColour@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateZoom@CComponent@NUISystem@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeZoomDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeZoom@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdatePosition@CComponent@NUISystem@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangeTargetPositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangePositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRenderColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRenderZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRenderPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetRenderColour@CComponent@NUISystem@@UBEABVCRGBColour@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRenderZoom@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRenderPosition@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingBox@CComponent@NUISystem@@UBE?AVC2DBoxF@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSize@CText@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetParentColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetParentColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetParentZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetParentPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetColour@CComponent@NUISystem@@UAEXABVCRGBColour@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetZoom@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasChild@CComponent@NUISystem@@UBE_NPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindFirstChildOfType@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindChildNonRecursive@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPAcceptButton@CComponent@NUISystem@@UAEXPAV12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindAllChildrenOfType@CComponent@NUISystem@@UAEXW4EType@2@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindAllChildren@CComponent@NUISystem@@UAEXVCCharString@@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindChildForward@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Draw@CText@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Update@CText@NUISystem@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataFromDef@CText@NUISystem@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChangingStateComponent@NUISystem@@QAE@J@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCText@NUISystem@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "~NUISystem::CText", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
}

static bool Same(const Event* expected, int count, bool deleted)
{
    if (g_count != count + (deleted ? 1 : 0) || g_other != 0) return false;
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, expected[i].What) != 0 || (expected[i].Where != 0 && g_events[i].Where != expected[i].Where)) return false;
    return !deleted || (std::strcmp(g_events[count].What, "operator delete") == 0 && g_events[count].Where == g_object);
}

int main()
{
    const int count = sizeof kExpected / sizeof kExpected[0];
    Prepare();
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("00550030_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("00550030_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("00550030_TEST FAIL with the flag\n"); return 1; }
    std::printf("PASS_00550030\n");
    return 0;
}
