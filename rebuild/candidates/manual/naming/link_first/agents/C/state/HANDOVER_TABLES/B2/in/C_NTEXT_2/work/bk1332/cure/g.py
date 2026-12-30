import sys
def w(r,t): open(r+'.cpp','w').write(t.lstrip('\n'))
INV='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_DPADICONS
'''
w('00581cfd','''
// CTCInventory::GetContextSensitiveItemGraphicIndex(long index) const -- the graphic of the context-sensitive item in a slot, 0 for a slot that does not exist
// Leaf: ?GetContextSensitiveItemGraphicIndex@CTCInventory@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581CFD; size-optimised TU without a frame pointer.
@@KEEP''')
P='''#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PRIVATE
#define FABLE_RETAIL_CTCINVENTORYSTATS_PERSONALITY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
'''
def st(r,head):
    t=open('../src/%s.cpp'%r).read(); b=t[t.index('CWideString CTCInventoryStats::'):]
    b=b.replace('    CDataBank* bank = CMainGameComponent::Get()->TextBank;\n','    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();\n').replace('bank->','bank.')
    w(r,head+'#pragma optimize("s", on)\n'+P+b)
st('005cc862','''// CTCInventoryStats::GetFatnessAsString(float fatness) -- the text of the hero's fatness, one of five bands of a fifth each; a NaN has no band and gives L"Unbelievably Fat"
// Leaf: ?GetFatnessAsString@CTCInventoryStats@@QAE?AVCWideString@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC862, 331 bytes, `ret 8` (hidden CWideString result); size-optimised TU with a frame pointer.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, operator+(const CCharString&, const CCharString&) 0x0099F570,
//   NGameText::CDataBank::GetTextBySymbol 0x009C95E0, CWideString(const wchar_t*) 0x0099B6B0.
// Shape: one return a band; the first keeps its own body, the others share theirs behind the push of the literal.
''')
st('005cc9ad','''// CTCInventoryStats::GetCreatureGroupAsString(unsigned long groups) -- the text of the first creature group in a mask, "other" when none is set
// Leaf: ?GetCreatureGroupAsString@CTCInventoryStats@@QAE?AVCWideString@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC9AD, 528 bytes, `ret 8` (hidden CWideString result); size-optimised TU with a frame pointer. Caller: 0x005CD6DD.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, operator+(const CCharString&, const CCharString&) 0x0099F570,
//   NGameText::CDataBank::GetTextBySymbol 0x009C95E0.
// Shape: one return a test, in the order of Fable.exe: the summoner (0x4000000) stands before the ice troll (0x2000000).
''')
w('005d8e20','''
// CTCInventoryItem::RemoveFromInventory() -- takes the item's thing out of the inventory it lies in
// Leaf: ?RemoveFromInventory@CTCInventoryItem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8E20.
// Callee: NInventory::CTCInventoryBase::RemoveItemFromInventory(CThing&) 0x005BC499.
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"
void CTCInventoryItem::RemoveFromInventory()
{
    if (PInventory) {
        PInventory->RemoveItemFromInventory(*ParentThing);
        PInventory = 0;
    }
}
''')
AB='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
'''
w('005ee365','''
// CTCInventoryAbilities::GetSpecialAbilityPDefSetToButton(long button) const -- the def of the special ability on a quick-access button, a null pointer for a free button
// Leaf: ?GetSpecialAbilityPDefSetToButton@CTCInventoryAbilities@@QBE?AV?$CDefPointer@$$CBVCHeroAbilityDef@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EE365, 78 bytes, `ret 8` (hidden CDefPointer result); size-optimised TU with a frame pointer. Caller: 0x00652AEB.
// Callees: CVectorMap<long, EHeroAbility, ..>::LowerBound(const long&) const 0x005F7F89, GetAbilityPDef 0x005EDFD9.
// Shape: CVectorMap::Find is expanded; the result of GetAbilityPDef goes straight into the hidden result.
#pragma optimize("s", on)
'''+AB+'''#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SPECIALBUTTONS
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#include "fable_string.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CTCInventoryAbilities.h"
CDefPointer<const CHeroAbilityDef> CTCInventoryAbilities::GetSpecialAbilityPDefSetToButton(long button) const
{
    const std::pair<long, EHeroAbility>* it = AbilityButtons.Find(button);
    if (it != AbilityButtons.end())
        return GetAbilityPDef(it->second);
    return CDefPointer<const CHeroAbilityDef>();
}
''')
w('005eedcf','''
// CTCInventoryAbilities::AddLearnedExpression(long expressionIndex) -- appends the expression to the learned ones
// Leaf: ?AddLearnedExpression@CTCInventoryAbilities@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EEDCF; std::vector<long>::push_back 0x00485FF3 on the member at +0x1BC.
#pragma optimize("s", on)
'''+AB+'''#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEARNEDEXPRESSION
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"
void CTCInventoryAbilities::AddLearnedExpression(long expressionIndex)
{
    LearnedExpressions.push_back(expressionIndex);
}
''')
for r,k,v,h,i in(('005fa0c3','long','EHeroAbility','U?$pair@JW4EHeroAbility@@@std@@|V?$CKeyPairCompareLess@JW4EHeroAbility@@@@|U?$pair@JW4EHeroAbility@@@0@','#include "engine/EHeroAbility.h"\n'),('005fa0d5','long','long','U?$pair@JJ@std@@|V?$CKeyPairCompareLess@JJ@@|U?$pair@JJ@0@','')):
    a,b,c=h.split('|'); callee='0x005F9D4E' if r=='005fa0c3' else '0x005F9DA3'
    w(r,f'''
// std::partial_sort(pair<{k}, {v}>* first, middle, last, CKeyPairCompareLess<{k}, {v}> comp) -- STLport 4.6: calls __partial_sort {callee}
// Leaf: ??$partial_sort@PA{a}{b}@std@@YIXPA{c}00{b}@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, `__fastcall`; size-optimised TU. A step of std::sort over the pairs of a CVectorMap.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
{i}#include "engine/CVectorMap.h"
typedef std::pair<{k}, {v}> SElement;
template void std::partial_sort(SElement*, SElement*, SElement*, CKeyPairCompareLess<{k}, {v}>);
''')
w('005f7d85','''
// std::__push_heap(pair<long, EHeroAbility>* first, int hole, int top, pair<long, EHeroAbility> value, CKeyPairCompareLess<long, EHeroAbility> comp) -- STLport 4.6
// Leaf: ??$__push_heap@PAU?$pair@JW4EHeroAbility@@@std@@HU12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@HHU10@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F7D85, 62 bytes, `__fastcall`; size-optimised TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, EHeroAbility> SElement;
typedef CKeyPairCompareLess<long, EHeroAbility> SCompare;
template void FABLE_FASTCALL std::__push_heap(SElement*, int, int, SElement, SCompare);
''')
w('005fa900','''
// CTCInventoryMap::DropQuest(long quest) -- notes the quest that is to be dropped
// Leaf: ?DropQuest@CTCInventoryMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA900: a store at +0x1A4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYMAP_DROPQUEST
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
void CTCInventoryMap::DropQuest(long quest)
{
    QuestToBeDropped = quest;
}
''')
M='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORT
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOGUILD
'''
MI='''#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
'''
w('005fbd20','''
// CTCInventoryMap::TeleportHeroToTeleporter(CThing& teleporter) const -- a living hero goes through the teleporter
// Leaf: ?TeleportHeroToTeleporter@CTCInventoryMap@@QBEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FBD20, 98 bytes, `ret 4`.
// Callees: CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
//   the LowerBound of the interface map 0x0040F020 (GetTC<CTCTeleporter> is expanded), CTCTeleporter::TeleportHero 0x007DFCF0.
'''+M+'#define FABLE_RETAIL_CTCTELEPORTER_TELEPORTHERO\n'+MI+'''#include "engine/CTCTeleporter.h"
void CTCInventoryMap::TeleportHeroToTeleporter(CThing& teleporter) const
{
    const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCTeleporter* tc_teleporter;
        if (teleporter.GetTC(&tc_teleporter))
            tc_teleporter->TeleportHero();
    }
}
''')
w('005fc840','''
// CTCInventoryMap::TeleportHeroToRegionTeleporter(long region_index) const -- a living hero goes to the teleporter of the region, when there is one
// Leaf: ?TeleportHeroToRegionTeleporter@CTCInventoryMap@@QBEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FC840, 87 bytes, `ret 4`.
// Callees: CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
//   CTCBase::PeekWorldMap 0x00686D20, CWorldMap::GetRegion 0x004FC180, GetRegionTeleporter 0x005FBEA0, TeleportHeroToTeleporter 0x005FBD20.
'''+M+'#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOREGIONTELEPORTER\n'+MI+'''void CTCInventoryMap::TeleportHeroToRegionTeleporter(long region_index) const
{
    const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead()) {
        CThing* teleporter = GetRegionTeleporter(PeekWorldMap().GetRegion(region_index));
        if (teleporter && !teleporter->IsDead())
            TeleportHeroToTeleporter(*teleporter);
    }
}
''')
