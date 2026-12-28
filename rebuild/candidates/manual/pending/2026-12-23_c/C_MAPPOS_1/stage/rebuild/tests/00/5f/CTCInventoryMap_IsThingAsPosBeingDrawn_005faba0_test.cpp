// Behaviour test for 0x005FABA0, CTCInventoryMap::IsThingAsPosBeingDrawn, linked with the row's object: each of the four flags of the object leaves out the
// positions on one side of a limit; the prison courtyard is split at Z 51, the Headsman's Hill at Y 4740.
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" bool __fastcall Drawn(const void* self, int, const float* position);
#pragma comment(linker, "/alternatename:@Drawn@12=?IsThingAsPosBeingDrawn@CTCInventoryMap@@IBE_NABVC3DVector@@@Z")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:??M?$CBasicString@D@@QBE_NABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_NotReached")
#pragma comment(linker, "/alternatename:?GetStringAsCharArray@CDefStringTable@@QBEPBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_NotReached")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_InMap@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasInformation@@QBE_NABVCThingAICreature@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_EnemyCreature@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_NotReached")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_NotReached")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberMapIsIn@CWorldMap@@QBEJJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetNameOfRegionConnectingTo@CTCDRegionExit@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsRouteToAppearOnMinimap@CTCQuestCard@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsCore@CTCQuestCard@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionName@CTCQuestCard@@QBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetNonAutoMarkers@CMiniMapDisplay@@QBEXAAV?$list@PBVCMarkerInfo@CMiniMapDisplay@@V?$allocator@PBVCMarkerInfo@CMiniMapDisplay@@@std@@@std@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsShopKeeperAvailable@CTCShop@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsAttractedToHero@CTCWife@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsForSale@CTCBuyableHouse@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetFollowers@CTCFollowed@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=_NotReached")

int main()
{
    // The flags stand at +0x184 to +0x187: the upper courtyard only, the lower one only, the north of the hill only, the south of it only (a limit belongs to the
    // lower part and to the south). Bit n of leftOut: flag n alone leaves this position out.
    static const unsigned long nan = 0x7fc00000;
    static struct { const char* where; float x, y, z; int leftOut; } positions[] = {
        { "low and south", 0.0f, 100.0f, 10.0f, 2 | 4 }, { "high and south", 0.0f, 100.0f, 60.0f, 1 | 4 }, { "low and north", 0.0f, 5000.0f, 10.0f, 2 | 8 },
        { "high and north", 0.0f, 5000.0f, 60.0f, 1 | 8 }, { "on both limits", 9000.0f, 4740.0f, 51.0f, 2 | 4 },
        { "just over both limits", -9000.0f, 4740.0f * (1 + FLT_EPSILON), 51.0f * (1 + FLT_EPSILON), 1 | 8 },
        { "just under both limits", 9000.0f, 4740.0f * (1 - FLT_EPSILON), 51.0f * (1 - FLT_EPSILON), 2 | 4 }, { "negative", 60.0f, -5000.0f, -60.0f, 2 | 4 },
        { "no numbers", 0.0f, 0.0f, 0.0f, 0 } };
    static unsigned char map[0x200], before[0x200]; int i, flags, k;
    memcpy(&positions[8].y, &nan, 4); memcpy(&positions[8].z, &nan, 4);
    for (i = 0; i < 9; ++i) for (flags = 0; flags < 16; ++flags) {
        memset(map, 0xff, sizeof map);                                           // every other flag of the object is set
        for (k = 0; k < 4; ++k) map[0x184 + k] = (unsigned char)(flags >> k & 1);
        memcpy(before, map, sizeof map); float position[3] = { positions[i].x, positions[i].y, positions[i].z }, kept[3]; memcpy(kept, position, 12);
        bool got = Drawn(map, 0, position), want = (flags & positions[i].leftOut) == 0;
        if (got != want) { printf("FAIL %s, flags %d: drawn %d, wanted %d\n", positions[i].where, flags, got, want); return 1; }
        if (memcmp(before, map, sizeof map) || memcmp(kept, position, 12)) { printf("FAIL %s, flags %d: something was changed\n", positions[i].where, flags); return 1; }
    }
    printf("005faba0_TEST PASS\n");
    return 0;
}
