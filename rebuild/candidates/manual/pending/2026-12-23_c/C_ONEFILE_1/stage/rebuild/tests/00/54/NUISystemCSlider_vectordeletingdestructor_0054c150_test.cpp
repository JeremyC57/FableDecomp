// Behaviour test for 0x0054C150, the entry of the class table at +0x18 of a CSlider: it moves the pointer back by 0x18 and goes on into the deleting destructor. It links the row's object, so everything that
//   this file defines runs: the comparison of the two values, the release of the actions and of the two lists.
// A slider that stands within 0.0001 of its first value leaves its actions alone; else every action gets the first value back and runs again. Then the two
//   lists, the actions and the sprite go, each block once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@FromActionParam@12=??_ECSlider@NUISystem@@WBI@AEPAXI@Z")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_epsilon")
#pragma comment(linker, "/alternatename:??1CSprite@NUISystem@@UAE@XZ=@SpriteDestructor@4")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@0")
#pragma comment(linker, "/alternatename:?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ObserveAllEvents@CObserver@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IgnoreAllEvents@CObserver@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IgnoreEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ProcessEvent@CSlider@NUISystem@@UAEXW4EEvent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetValueFromProfile@CSlider@NUISystem@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RevertValue@CSlider@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetGraphicIndex@CSprite@NUISystem@@UAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnDeactivate@CChangingStateComponent@NUISystem@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnActivate@CChangingStateComponent@NUISystem@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?AllChildrenChangedState@CChangingStateComponent@NUISystem@@MAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangedStateLastUpdate@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateStateChange@CChangingStateComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetState@CChangingStateComponent@NUISystem@@UBEPBVCUIState@2@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RemoveFromHoveredList@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsClickable@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ExecuteActions@CComponent@NUISystem@@UAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnDesctruction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRenderLayer@CComponent@NUISystem@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PositionParentDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PositionChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPositionParent@CComponent@NUISystem@@UAEPAV12@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPositionParent@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@V3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRelativeRenderPosition@CComponent@NUISystem@@UAEXVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRelativeRenderPosition@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsingRelativePosition@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsingRelativeZoom@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRelativeParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRelativeParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPCStyle@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDynamicSize@CSprite@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CanMove@CComponent@NUISystem@@UAE?AVC2DVector@@ABV3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnObserverRemove@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?LoadAndReturnDef@CComponent@NUISystem@@UBE?AV?$CDefPointer@$$CBVCUIDef@NUISystem@@@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefIndex@CComponent@NUISystem@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPositionIsCenter@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDrawFromViewport@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsLayerIndependent@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsZoomIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPositionIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsIndependent@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBastardChild@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentViewport@CComponent@NUISystem@@UAEPAV12@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAllowedToScroll@CComponent@NUISystem@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FindFirstChildOfTypeNonRecursive@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MakeAvailableDynamically@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MakeAvailable@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MakeUnavailableDynamically@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MakeUnavailable@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearHandle@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetParentViewport@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?CanScroll@CComponent@NUISystem@@UAEM_NAAVC2DBoxF@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetStateIndex@CChangingStateComponent@NUISystem@@UBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateIndex@CChangingStateComponent@NUISystem@@UAEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FindComponent@CComponent@NUISystem@@UAEPAV12@PAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CComponent@NUISystem@@UAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetName@CComponent@NUISystem@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetStates@CComponent@NUISystem@@UAEAAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Die@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnLeftUnclicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnUnhovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnHovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedDown@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedUp@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnDroppedNowhere@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnDropped@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnRightClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnLeftHeld@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnLeftClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnInactive@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddPreAction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnBack@CSlider@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddActionOnSelected@CSlider@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddAction@CSlider@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetType@CComponent@NUISystem@@UBE?AW4EType@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RemoveChild@CComponent@NUISystem@@UAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDeletion@CComponent@NUISystem@@UAEAAVCDeletion@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDeletion@CComponent@NUISystem@@UAEXVCDeletion@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddChildFront@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddChildDynamically@CChangingStateComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddChild@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ProcessChangeState@CChangingStateComponent@NUISystem@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTargetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetUpdateTime@CChangingStateComponent@NUISystem@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChildren@CComponent@NUISystem@@UAEAAV?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParent@CComponent@NUISystem@@UBEPAV12@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetParent@CComponent@NUISystem@@UAEXPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangedState@CChangingStateComponent@NUISystem@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeState@CSlider@NUISystem@@UAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeState@CChangingStateComponent@NUISystem@@UAEXKM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeState@CComponent@NUISystem@@UAEXAAVCUIState@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HasStateInChildren@CComponent@NUISystem@@UAE_NK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HasState@CChangingStateComponent@NUISystem@@UAE_NK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Initialise@CSlider@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceState@CChangingStateComponent@NUISystem@@UAEXK_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetState@CComponent@NUISystem@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateColour@CComponent@NUISystem@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeColourDelta@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeColour@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateZoom@CComponent@NUISystem@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeZoomDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeZoom@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdatePosition@CComponent@NUISystem@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangeTargetPositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangePositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRenderColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRenderZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetRenderPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRenderColour@CComponent@NUISystem@@UBEABVCRGBColour@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRenderZoom@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRenderPosition@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoundingBox@CComponent@NUISystem@@UBE?AVC2DBoxF@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSize@CSprite@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetParentColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPosition@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetColour@CComponent@NUISystem@@UAEXABVCRGBColour@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetZoom@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HasChild@CComponent@NUISystem@@UBE_NPAV12@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindFirstChildOfType@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindChildNonRecursive@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPAcceptButton@CSlider@NUISystem@@UAEXPAVCComponent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindAllChildrenOfType@CComponent@NUISystem@@UAEXW4EType@2@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindAllChildren@CComponent@NUISystem@@UAEXVCCharString@@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindChildForward@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Draw@CSprite@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CSlider@NUISystem@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSlider@NUISystem@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall FromActionParam(void* param, int, unsigned int flags);

static unsigned char g_slider[0x1ec]; static bool g_bad; static void Check(bool good) { if (!good) g_bad = true; }
static char g_log[200]; static int g_n; static void Log(char a, char b) { if (g_n < 190) { g_log[g_n++] = a; g_log[g_n++] = b; } g_log[g_n] = 0; }

// Every block that the function may give back has a letter; free writes f and the letter, operator delete d and the letter
struct Block { void* Memory; char Name; }; static Block g_blocks[24]; static int g_count;
static void Known(void* memory, char name) { g_blocks[g_count].Memory = memory; g_blocks[g_count].Name = name; ++g_count; }
static char NameOf(void* memory) { for (int i = 0; i < g_count; ++i) if (g_blocks[i].Memory == memory) return g_blocks[i].Name; return '?'; }
extern "C" void __cdecl free(void* block) { char name = NameOf(block); if (name != '?') Log('f', name); }   // the C library frees blocks of its own at the end
void operator delete(void* block) { Log('d', NameOf(block)); }

// A counted pointer: object and count block (count, deleter, object)
struct Info { unsigned long Count; void (__fastcall* Deleter)(void*); void* Data; }; struct Counted { void* Data; Info* Info; };
static void __fastcall Deleter(void* data) { Log('D', NameOf(data)); }
static void Count(Info* info, unsigned long count, void* data, char name) { info->Count = count; info->Deleter = Deleter; info->Data = data; Known(info, name); }

// An action: its list of parameters (+0x04) begins with a float target, whose value stands at +0x08
struct Node { Node* Next; Node* Prev; Counted Item; }; struct Param { void* Table; long Type; float Value; }; struct Action { void* Table; Node* Params; };
static Action g_actions[3]; static Node g_paramHeads[3], g_params[3]; static Param g_targets[3]; static Counted g_storage[3]; static Info g_actionInfos[3];
struct List { Node* Head; }; static List g_back, g_select; static Node g_backHead, g_selectHead, g_backNodes[2]; static Info g_backInfos[2]; static int g_objects[2];

// The manager: slot 14 of its class table runs an action
static float g_start; static void* g_table[40]; static void* g_manager = g_table;
extern "C" void* __fastcall GetInstance() { return &g_manager; }
static bool __fastcall RunAction(void* manager, int, Counted* action)
{
    int at = action - g_storage; Check(manager == &g_manager && at >= 0 && at < 3);
    if (at >= 0 && at < 3) { Log('a', (char)('0' + at)); Check(g_targets[at].Value == g_start); }   // the value is there before the action runs
    return true;
}
extern "C" void __fastcall SpriteDestructor(void* sprite) { Check(sprite == g_slider); Log('S', g_slider[0x1ac] == 1 ? '1' : '0'); }   // behind S: the flag Move
extern "C" const float g_epsilon = 0.0001f;

static void Set(int at, float x, float y) { std::memcpy(g_slider + at, &x, 4); std::memcpy(g_slider + at + 4, &y, 4); }
static void Set(int at, void* p) { std::memcpy(g_slider + at, &p, 4); }
static void Run(const char* name, float x, float y, float startX, float startY, int actions, bool back, bool select, unsigned int flags, const char* expected)
{
    int i; g_n = 0; g_log[0] = 0; g_count = 0; g_start = startX; std::memset(g_slider, 0xcd, sizeof g_slider); g_slider[0x1ac] = 0; Known(g_slider, 'X');
    for (i = 0; i < 40; ++i) g_table[i] = (void*)&Unexpected; g_table[14] = (void*)&RunAction;
    Set(0x1a4, x, y); Set(0x1b5, startX, startY);
    for (i = 0; i < 3; ++i) {
        g_targets[i].Value = 99.0f; g_params[i].Item.Data = &g_targets[i]; g_params[i].Next = g_params[i].Prev = &g_paramHeads[i]; g_paramHeads[i].Next = g_paramHeads[i].Prev = &g_params[i]; g_actions[i].Params = &g_paramHeads[i];
        g_storage[i].Data = &g_actions[i]; g_storage[i].Info = &g_actionInfos[i]; Known(&g_actions[i], (char)('0' + i)); Count(&g_actionInfos[i], i == 1 ? 2 : 1, &g_actions[i], (char)('0' + i));   // the second one has another owner
    }
    Known(g_storage, 'V'); Set(0x1c0, actions ? g_storage : 0); Set(0x1c4, actions ? g_storage + actions : 0); Set(0x1c8, actions ? g_storage + 3 : 0);
    g_back.Head = &g_backHead; Known(&g_back, 'B'); Known(&g_backHead, 'H'); g_select.Head = &g_selectHead; g_selectHead.Next = g_selectHead.Prev = &g_selectHead; Known(&g_select, 'L'); Known(&g_selectHead, 'K');
    g_backHead.Next = &g_backNodes[0]; g_backNodes[0].Next = &g_backNodes[1]; g_backNodes[1].Next = &g_backHead; g_backHead.Prev = &g_backNodes[1]; g_backNodes[1].Prev = &g_backNodes[0]; g_backNodes[0].Prev = &g_backHead;
    for (i = 0; i < 2; ++i) { char letter = (char)('p' + i); g_backNodes[i].Item.Data = &g_objects[i]; g_backNodes[i].Item.Info = &g_backInfos[i]; Known(&g_objects[i], letter); Count(&g_backInfos[i], 1, &g_objects[i], letter); Known(&g_backNodes[i], letter); }
    Set(0x1cc, back ? &g_back : 0); Set(0x1d0, select ? &g_select : 0);
    Check(FromActionParam(g_slider + 0x18, 0, flags) == g_slider);
    if (actions > 1) Check(g_actionInfos[1].Count == 1);
    g_count = 0; if (std::strcmp(g_log, expected)) { std::printf("%s: %s\n   expected %s\n", name, g_log, expected); g_bad = true; }
}

int main()
{
    Run("moved, both lists", 3.0f, 4.0f, 1.0f, 4.0f, 3, true, true, 0, "a0a1a2DpdpfpDqdqfqfHdBfKdLD0d0D2d2fVS1");
    Run("moved, both lists, released", 3.0f, 4.0f, 1.0f, 4.0f, 3, true, true, 1, "a0a1a2DpdpfpDqdqfqfHdBfKdLD0d0D2d2fVS1dX");
    Run("not moved", 3.0f, 4.0f, 3.00005f, 4.0f, 3, true, false, 0, "DpdpfpDqdqfqfHdBD0d0D2d2fVS0");
    Run("not moved, released", 3.0f, 4.0f, 3.00005f, 4.0f, 3, true, false, 1, "DpdpfpDqdqfqfHdBD0d0D2d2fVS0dX");
    Run("only the second part moved", 3.0f, 4.0f, 3.0f, 4.5f, 2, false, true, 0, "a0a1fKdLD0d0fVS1");
    Run("only the second part moved, released", 3.0f, 4.0f, 3.0f, 4.5f, 2, false, true, 1, "a0a1fKdLD0d0fVS1dX");
    Run("no actions", 3.0f, 4.0f, 7.0f, 4.0f, 0, false, false, 0, "S1");
    Run("no actions, released", 3.0f, 4.0f, 7.0f, 4.0f, 0, false, false, 1, "S1dX");
    if (g_bad) { std::printf("0054c150_TEST FAIL\n"); return 1; }
    std::printf("0054c150_TEST PASS\n"); return 0;
}
