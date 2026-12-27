// Behaviour test for 0x0043CB60, the deleting destructor of CTBaseSingletonNoDefaultAlloc<CPlayerGui>. It links the row's object.
// The first word becomes the class table, whose slot 0 is this function, the rest stays; the object is returned, and with bit 0 of the flag it is freed once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Destroy@12=??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:_malloc=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_List_base@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEnginePrimitiveHandle@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScriptScreenText@NPlayerGui@@V?$allocator@VCScriptScreenText@NPlayerGui@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@MV?$allocator@M@std@@@std@@QAEXPAMIABM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@JV?$allocator@J@std@@@std@@QAEXPAJIABJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CStatBase@NPlayerGui@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CMiniMapDisplay@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPlayerGui@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawQuickAccessIconsPC@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawAbilityButtonsPC@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawMouseCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDraw2DText@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawSpiritTargetingCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawSpiritScores@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawProjectileTargetingCentre@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawBettingHUD@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawLetterBoxBlackBars@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawWorldTime@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawTargetInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawScriptScreenText@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawGuildSeal@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawPerceivers@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawAutoPickups@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawStatUpdates@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawFishingGame@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawReceivedItems@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawCrime@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawExperience@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawMorality@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawRenown@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawMoney@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawScreenFade@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawSpiritsHealth@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawCombatMultiplier@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawStamina@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CDrawHealth@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CAutoPickupBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CMultiStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCrimeStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CManager@NHeroInformationScreens@@QAE@AAVCWorld@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PFontManager@@3PAVCFontManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GUI_FONT_NAME@?A0x62a774e7@@3VCCharString@@A=_Unexpected")
#pragma comment(linker, "/alternatename:??0CSubtitleRenderer@@QAE@ABVCGraphicDataBank@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CPlayerGui@@UAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall Destroy(void* object, int, unsigned int flags);

// CDefinitionManager::GetDef<CPlayerGuiDef>, defined here because the linker does not take an alternate name for it
class CCharString; class CPlayerGuiDef; template <class T> class CDefPointer;
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
template <class T> bool CDefinitionManager::GetDef(const CCharString& name, CDefPointer<const T>* out) const
{
    Unexpected();
    return false;
}
template bool CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, CDefPointer<const CPlayerGuiDef>*) const;

static void* g_freed;
static int g_frees;
void operator delete(void* block) { ++g_frees; g_freed = block; }

int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        void* object[2] = { 0, &object[0] };
        g_frees = 0; g_freed = 0;
        if (Destroy(object, 0, flags) != object || g_frees != (int)(flags & 1) || g_freed != (flags & 1 ? (void*)object : 0)) { std::printf("0043cb60_TEST FAIL flags %u\n", flags); return 1; }
        if (!object[0] || *(void**)object[0] != (void*)&Destroy || object[1] != &object[0]) { std::printf("0043cb60_TEST FAIL class table\n"); return 1; }
    }
    std::printf("0043cb60_TEST PASS\n");
    return 0;
}