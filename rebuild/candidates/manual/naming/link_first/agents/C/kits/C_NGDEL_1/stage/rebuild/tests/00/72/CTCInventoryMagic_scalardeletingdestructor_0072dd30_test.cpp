// Behaviour test for 0x0072DD30: the deleting destructor of CTCInventoryMagic ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
extern "C" void __fastcall Destroy0(void* object) { Note("~CTCInventoryMagic", object); }
#pragma comment(linker, "/alternatename:??1CTCInventoryMagic@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?IsInventoryScreen@CBase@NHeroInformationScreens@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScreenType@CTCInventoryMagic@@UBE?AW4EScreenType@NHeroInformationScreens@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlayerMode@CTCInventoryMagic@@UBE?AW4EPlayerMode@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScreenName@CTCInventoryMagic@@UBE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ConfiscateItems@CTCInventoryBase@NInventory@@MAEXABV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnItemAdded@CTCInventoryBase@NInventory@@MAEXJ_N0@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnItemReturnedToInventory@CTCInventoryBase@NInventory@@MAEXAAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetComponents@CTCInventoryBase@NInventory@@UAEAAV?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddItemToInventory@CTCInventoryBase@NInventory@@UAE_NJJ_N0J0@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddItemToInventory@CTCInventoryBase@NInventory@@MAE_NAAVCThing@@_N1J1@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveItemFromInventory@CTCInventoryBase@NInventory@@UAEXJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetItemDescription@CTCInventoryBase@NInventory@@UBEXAAVCWideString@@J_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructScreen@CTCInventoryBase@NInventory@@UAEPAVCComponent@NUISystem@@PAV34@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetCategoryNameFromAssociation@CTCInventoryBase@NInventory@@UBE?AVCWideString@@PAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetIsEnabled@CTCInventoryBase@NInventory@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveAllConfiscatedItems@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReturnAllConfiscatedItems@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DecrementQuestCardItemSelection@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementQuestCardItemSelection@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessQuestActivateAction@CTCInventoryBase@NInventory@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessAugmentAction@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessTradeAction@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonWhiteReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonWhitePressed@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessDPadRightReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessDPadLeftReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessDPadDownReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessDPadUpReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonYReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonXReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonAReleased@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonYHeld@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonXHeld@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonBHeld@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonAHeld@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonYPressed@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonXPressed@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonBPressed@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessButtonAPressed@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInventoryGuildValidity@CTCInventoryBase@NInventory@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetItemOfTypeInInventory@CTCInventoryBase@NInventory@@UAEPAVCThing@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetInventorySelectionState@CTCInventoryBase@NInventory@@UAEXW4EInventorySelectionState@12@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetContinuedItemRepeatDelay@CTCInventoryBase@NInventory@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInitialItemRepeatDelay@CTCInventoryBase@NInventory@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetContinuedCategoryRepeatDelay@CTCInventoryBase@NInventory@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInitialCategoryRepeatDelay@CTCInventoryBase@NInventory@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInventoryInputRight@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInventoryInputLeft@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInventoryInputDown@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInventoryInputUp@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnChangeCategory@CTCInventoryMagic@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnItemHighlighted@CTCInventoryBase@NInventory@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnItemDeselected@CTCInventoryBase@NInventory@@UAEXJAA_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnItemSelectedInHand@CTCInventoryBase@NInventory@@UAEXAAVCThing@@AA_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnItemSelected@CTCInventoryMagic@@UAEXJAA_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddCloseInventoryEvent@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CloseInventory@CTCInventoryMagic@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OpenInventory@CTCInventoryMagic@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateMenuScrollButtonsItem@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateMenuScrollButtonsCategory@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCInventoryBase@NInventory@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCInventoryBase@NInventory@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCInventoryMagic@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCInventoryMagic@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCInventoryBase@NInventory@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCInventoryMagic@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCInventoryBase@NInventory@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CBase@NHeroInformationScreens@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CTCInventoryBase@NInventory@@QAE@AAVCThing@@@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCTCInventoryMagic@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "~CTCInventoryMagic", g_object },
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
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("0072dd30_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("0072dd30_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("0072dd30_TEST FAIL with the flag\n"); return 1; }
    std::printf("PASS_0072dd30\n");
    return 0;
}
