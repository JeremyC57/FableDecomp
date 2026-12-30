// Test for 0x00733750 CTCCombat::GetCombatAbilityData(const_iterator&, ECombatAbilityInterfaceType) const: links the object of the row (thin row of 0x00734C60); the non-const
// overload (stubbed here) must receive a null-started iterator and the forwarded argument; on success the caller's
// iterator gets the found node and the result is true, on failure the caller's iterator is untouched.
#include <stdio.h>
#include <stdlib.h>
extern "C" void __cdecl Never() { puts("a function that this row does not call"); exit(1); }     // what the object of 0x00734C60 names beside
extern "C" long NoData = 0;
#pragma comment(linker, "/alternatename:??0CCreatureAction_BlockBroken@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCreatureAction_BlockCounter@@QAE@AAVCThingCreatureBase@@0@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCreatureAction_BlockRespond@@QAE@AAVCThingCreatureBase@@0J@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?AddSuccessfulBlockParry@CTCHeroExperience@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ClearAllDamage@CHitParameters@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_NoData")
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAllowReactionsOnHit@CTCPhysicalShieldSpell@@QAE_NPAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetBlockAbilityIterator@CTCCombat@@ABE_NAAU?$_Rb_tree_iterator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Const_traits@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@2@@std@@W4EWeaponClass@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetDamageToThing@CHitParameters@@QBEMABVCThingGameObject@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetWeaponClass@CTCWeapon@@QBE?AW4EWeaponClass@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAbleToBeUsedToBlock@CTCWeapon@@QBE_NABVCThing@@PBV2@1@Z=_Never")
#pragma comment(linker, "/alternatename:?IsBlockBrokenOnBlock@CTCWeapon@@QBE_NABVCThing@@PBV2@1@Z=_Never")
#pragma comment(linker, "/alternatename:?IsDefendableAgainstMelee@CHitLocation@NHitLocations@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDefendableAgainstShots@CHitLocation@NHitLocations@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDrainHealStrike@CHitParameters@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDrainStrike@CHitParameters@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsMeleeStrike@CHitParameters@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsShieldActive@CTCPhysicalShieldSpell@@QAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsShotStrike@CHitParameters@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsToBlock@CTCCombat@@ABE_NABVCHitParameters@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsToDeflectAllHits@NCreatureMode@@YI_NABVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsValid@CCombatAbility@@QBE_NABVCCombatAbilityData@@PAK@Z=_Never")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PerformBlockedReaction@CThingCreatureBase@@QAEXPAV1@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?SetBlocked@CTCCombat@@QAEXAAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetBlocking@CTCCombat@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetMeleeFlourishValid@CTCCombat@@QAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?SetPHitMaterialDef@CHitParameters@@QAEXV?$CDefPointer@$$CBVCMaterialDef@@@@@Z=_Never")
#pragma comment(linker, "/alternatename:?TakeDamage@CTCPhysicalShieldSpell@@QAEXM@Z=_Never")
namespace std { template <class T0, class T1> struct pair; }
enum ECombatAbilityDataType { };
template <class T0> class CCountedPointer;
class CCombatAbilityData;
class CCombatAbility;
namespace std { template <class T0> struct _Nonconst_traits; }
namespace std { template <class T0, class T1> struct _Rb_tree_iterator; }
struct _Rb_tree_node_base { long key; };

namespace std {
template <class T0> struct _Const_traits;
template <> struct _Rb_tree_iterator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >, std::_Nonconst_traits<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > > {                 // multimap<ECombatAbilityDataType, pair<...> >::iterator
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator() {}
    _Rb_tree_iterator(_Rb_tree_node_base* __x) { _M_node = __x; }
};
template <> struct _Rb_tree_iterator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >, std::_Const_traits<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > > {                    // ...::const_iterator (constructible from an iterator)
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator() {}
    _Rb_tree_iterator(const _Rb_tree_iterator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >, std::_Nonconst_traits<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > >& __it) { _M_node = __it._M_node; }
};
}
typedef std::_Rb_tree_iterator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >, std::_Const_traits<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > > CCombatAbilityConstIterator;
typedef std::_Rb_tree_iterator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >, std::_Nonconst_traits<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > > CCombatAbilityIterator;
enum ECombatAbilityInterfaceType { ECombatAbilityInterfaceType_0 };
static _Rb_tree_node_base g_nodes[2] = { { 3 }, { 5 } };
static int g_calls, g_nonnull;
static const void* g_this;
class CTCCombat {
    friend int main();
    int dummy;
    bool GetCombatAbilityData(CCombatAbilityIterator& it, ECombatAbilityInterfaceType type);
    bool GetCombatAbilityData(CCombatAbilityConstIterator& it, ECombatAbilityInterfaceType type) const;
};
bool CTCCombat::GetCombatAbilityData(CCombatAbilityIterator& it, ECombatAbilityInterfaceType type)
{
    ++g_calls; g_this = this;
    if (it._M_node != 0) ++g_nonnull;
    for (int i = 0; i < 2; ++i)
        if (g_nodes[i].key == (long)type) { it._M_node = &g_nodes[i]; return true; }
    return false;
}
int main()
{
    CTCCombat t;
    const CTCCombat& ct = t;
    CCombatAbilityConstIterator out; out._M_node = 0;
    bool ok = ct.GetCombatAbilityData(out, (ECombatAbilityInterfaceType)5) && out._M_node == &g_nodes[1] && g_this == &t;
    CCombatAbilityConstIterator keep; keep._M_node = &g_nodes[0]; out = keep;
    ok = ok && !ct.GetCombatAbilityData(out, (ECombatAbilityInterfaceType)9) && out._M_node == &g_nodes[0];
    ok = ok && g_calls == 2 && g_nonnull == 0;
    if (!ok) { puts("00733750_TEST FAIL"); return 1; }
    puts("00733750_TEST PASS");
    return 0;
}
