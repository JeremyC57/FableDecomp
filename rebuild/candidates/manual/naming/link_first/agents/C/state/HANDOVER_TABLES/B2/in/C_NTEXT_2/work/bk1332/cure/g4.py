import re
def w(r,t): open(r+'.cpp','w').write(t.lstrip('\n'))
D='SCRATCH/lanes/CD2/tree/rebuild/src/compiled/00/'
def pre(f):
    t=open(D+f).read().replace('\r\n','\n'); return ''.join(l+'\n' for l in t.split('\n') if l.startswith('#'))
HM='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CThing.h"
#include "engine/EHeroMorphType.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> CLayerPair;
'''
w('0071fdf0','''
// std::swap(pair<long, CTCHeroMorph::CTextureLayer>& a, pair<long, CTCHeroMorph::CTextureLayer>& b) -- STLport 4.6
// Leaf: ??$swap@U?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@@std@@YIXAAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071FDF0, `__fastcall`. Caller: std::__unguarded_partition 0x00720C00. Callee: CCompositeBlendDesc(const CCompositeBlendDesc&) 0x005BA48A.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
'''+HM+'''template void std::swap(CLayerPair&, CLayerPair&);
''')
w('00720c00','''
// std::__unguarded_partition(pair<long, CTCHeroMorph::CTextureLayer>* first, last, pivot, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> comp) -- STLport 4.6
// Leaf: ??$__unguarded_partition@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00720C00, `__fastcall`; a step of the sort of CTCHeroMorph's texture layers. Callee: std::swap 0x0071FDF0.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
'''+HM+'''template CLayerPair* std::__unguarded_partition(CLayerPair*, CLayerPair*, CLayerPair, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
''')
w('0070d030','''
// CAnimSet::Update(const CAnimateThingUpdate& update) -- moves the animation on by time, by distance or to the given percentage, then updates the blend alphas
// Leaf: ?Update@CAnimSet@@AAEXABVCAnimateThingUpdate@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070D030, `ret 4`. Callees: UpdateTimePassed 0x0070C330, UpdateDistanceMoved 0x0070CE10, UpdateInternalAlphas 0x0070C2C0.
#define FABLE_RETAIL_CANIMSET_ANIMATETHING_UPDATE
#define FABLE_RETAIL_CANIMSET_UPDATE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#include "stlport/fable_containers.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/CAnimateThingUpdate.h"
#include "engine/CAnimSet.h"
void CAnimSet::Update(const CAnimateThingUpdate& update)
{
    switch (UpdateMode) {
    case ANIM_UPDATE_FROM_SPEED:
        UpdateTimePassed(update.TimePassed);
        break;
    case ANIM_UPDATE_FROM_DIST:
        UpdateDistanceMoved(update.DistanceMoved);
        break;
    case ANIM_UPDATE_PERCENTAGE_COMPLETE:
    case ANIM_UPDATE_LOCKED_TO_MAIN:
        UpdatePercentageCompleteTo(update.PercentageComplete);
        break;
    }
    UpdateInternalAlphas();
}
''')
CM=pre('6e/CCombatManager_RegisterAttackedCombatant_006ed270.cpp')
CM2=''.join(l+'\n' for l in CM.split('\n') if l and not re.search('REGISTERATTACKED|GETDEF|SETDYNAMIC|MFIND|DEFENDERATTACKPATTERN|AttackPatternDef|CGAMEDEF|CGameDef',l))
w('006eb9f0','''
// CCombatManager::HasSequenceAgainstAttacked(const CThingCreatureBase& creature) -- whether the creature has a combat sequence against the one it attacks
// Leaf: ?HasSequenceAgainstAttacked@CCombatManager@@QAE_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EB9F0, `ret 4`.
// Callees: the find of the Combatants map (_M_find, twice), GetBestSequenceIndexAttackerOnDefender 0x006EAE20.
// The name is descriptive: no PDB has one for it.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL
#define FABLE_RETAIL_CCOMBATMANAGER_HASSEQUENCEAGAINSTATTACKED
'''+CM2+'''
bool CCombatManager::HasSequenceAgainstAttacked(const CThingCreatureBase& creature)
{
    CCombatantInfo& attacker = GetCombatantInfo(creature);
    CCombatantInfo& defender = GetCombatantInfo(*attacker.AttackerInfo.Attacked);
    return GetBestSequenceIndexAttackerOnDefender(attacker, defender) >= 0 ? true : false;
}
''')
CM3=''.join(l+'\n' for l in CM.split('\n') if l and not re.search('REGISTERATTACKED|GETDEF|SETDYNAMIC|DEFENDERATTACKPATTERN|AttackPatternDef|CGAMEDEF|CGameDef|CThingCreatureBase.h',l))
w('006eda80','''
// CCombatManager::RegisterAttackingCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool using_combat_wheel) -- enters the attacker with its target and its sequences
// Leaf: ?RegisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EDA80, `ret 0Ch`.
// Callees: CThingCreatureBase::IsInMeleeAsAttacker 0x00662410, DeregisterAttackingCombatant 0x006ED510, RegisterAttackedCombatant 0x006ED270,
//   the find and insert of the Combatants map, CCombatantInfo() 0x006F4A00, its copy 0x006F4990 and the destructors of its parts,
//   FillCombatSequenceList 0x006EC4F0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCStealth::SetAsInDanger.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKEDCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKINGCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_FILLCOMBATSEQUENCELIST
#define FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL
'''+CM3.replace('#include "engine/CWorld.h"','#include "engine/CThing.h"\n#include "engine/CThingCreatureBase.h"\n#include "engine/CWorld.h"')+'''#include "engine/CTCStealth.h"

void CCombatManager::RegisterAttackingCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool using_combat_wheel)
{
    if (attacker.IsInMeleeAsAttacker()) {
        DeregisterAttackingCombatant(attacker);
        if (Combatants.find(attacked.GetUniqueID()) == Combatants.end())
            RegisterAttackedCombatant(attacker, attacked);
    }
    std::map<unsigned __int64, CCombatantInfo>::iterator it = Combatants.find(attacker.GetUniqueID());
    if (it == Combatants.end()) {
        CCombatantInfo info;
        info.Parent = &attacker;
        std::pair<std::map<unsigned __int64, CCombatantInfo>::iterator, bool> result =
            Combatants.insert(std::pair<const unsigned __int64, CCombatantInfo>(attacker.GetUniqueID(), info));
        it = result.first;
    }
    CCombatantInfo& info = it->second;
    FillCombatSequenceList(attacker, attacked, info.AttackerInfo.CombatSequences);
    info.AttackerInfo.Attacked = &attacked;
    info.AttackerInfo.AttackerNumber = GetCombatantInfo(attacked).DefenderInfo.Attackers.size();
    info.AttackerInfo.CurrentSequence = -1;
    info.AttackerInfo.CombatWheelRingIndex = -1;
    info.AttackerInfo.PreferredAttackDollySet = false;
    info.AttackerInfo.PreferredAttackDollyTimer = -1;
    info.AttackerInfo.UsingCombatWheel = using_combat_wheel;
    attacker.MeleeAttacker = true;
    CTCStealth* tc_stealth;
    if (attacked.GetTC(TCI_STEALTH, &tc_stealth))
        tc_stealth->SetAsInDanger(attacker, NStealth::DANGER_STATUS_COMBAT);
}
''')
w('006e5690','''
// CScriptConversation::OnCleanup(bool stop_speech) -- lets every living speaker look where he wants again and, when asked, ends his speech
// Leaf: ?OnCleanup@CScriptConversation@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E5690, `ret 4`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the LowerBound of the interface map 0x0040F020 (GetTC is expanded),
//   CTCTargetingBase::SetPScriptOverrideInterestingThing 0x007F5890, CTCTalk::StopCurrentSpeech 0x006E2E60.
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CSCRIPTCONVERSATION_ONCLEANUP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptConversation.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTalk.h"
void CScriptConversation::OnCleanup(bool stop_speech)
{
    for (unsigned long i = 0; i < PeopleInConversation.size(); ++i) {
        if (IS_THING_ALIVE(PeopleInConversation[i])) {
            CTCTargetingBase* tc_targeting;
            if (PeopleInConversation[i]->GetTC(TCI_TARGETING, &tc_targeting))
                tc_targeting->SetPScriptOverrideInterestingThing(0);
            if (stop_speech) {
                CTCTalk* tc_talk;
                if (PeopleInConversation[i]->GetTC(TCI_TALK, &tc_talk))
                    tc_talk->StopCurrentSpeech();
            }
        }
    }
}
''')
TR='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrophy.h"
'''
w('006dd740','''
// CTCTrophy::OnShowTrophyFinishAction(CThing&) -- empty in this build
// Leaf: ?OnShowTrophyFinishAction@CTCTrophy@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DD740, 3 bytes (`ret 4`). Caller: CCreatureAction_ShowTrophy::FinishAction 0x00845850.
'''+TR+'''void CTCTrophy::OnShowTrophyFinishAction(CThing&)
{
}
''')
w('006c91e0','''
// std::list<CWitnessesSearchingDeed>::push_back(const CWitnessesSearchingDeed& value) -- STLport 4.6
// Leaf: ?push_back@?$list@VCWitnessesSearchingDeed@@V?$allocator@VCWitnessesSearchingDeed@@@std@@@std@@QAEXABVCWitnessesSearchingDeed@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C91E0, `ret 4`. Callees: malloc 0x00BFEA0E (0x24 bytes), the copy constructor of the deed 0x006C5460.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CWITNESSESSEARCHINGDEED_COPY_DECL
#include "stlport/fable_containers.h"
#include "engine/CWitnessesSearchingDeed.h"
template void std::list<CWitnessesSearchingDeed>::push_back(const CWitnessesSearchingDeed&);
''')
w('006d3a30','''
// GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<pair<CCharString, long> >& value) -- writes the count and every element, the name and then the number
// Leaf: ??$GFSerialiseVectorBinaryOut@U?$pair@VCCharString@@J@std@@@@YIXAAVCDataOutputStream@@AAV?$vector@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D3A30, `__fastcall`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG_BINARYOUT
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<std::pair<CCharString, long> >&);
''')
w('006d5af0','''
// IsFacingCorrectDirectionForMovementToPos(const CThingAICreature& creature, const CBrainOutput& output, const CTCLook& look, const C3DVector& pos) -- true unless the main animation is of type 7
// Leaf: ?IsFacingCorrectDirectionForMovementToPos@
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D5AF0, 91 bytes, `__fastcall`, `ret 8`. Callers: 0x006D5F08 and 0x006D6014.
// Name: Ego_r.pdb and FableWin.pdb, a function of the file (unnamed namespace).
// Shape: the result of PeekTC is not tested, so without the component the unset pointer is read. The pointer behind the function only keeps
//   the unused function in the object.
// Callees: the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCAnimationComplex::PeekAnimation 0x0070B470.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_PEEKANIMATION_DECL
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
class CBrainOutput;
class CTCLook;
class C3DVector;
namespace {
bool FABLE_FASTCALL IsFacingCorrectDirectionForMovementToPos(const CThingAICreature& creature, const CBrainOutput& output,
                                                             const CTCLook& look, const C3DVector& pos)
{
    const CTCAnimationComplex* tc_animation;
    creature.PeekTC(TCI_ANIMATION, &tc_animation);
    return tc_animation->PeekAnimation().GetMainAnimType() != 7 ? true : false;
}
}
bool (FABLE_FASTCALL* g_pIsFacingCorrectDirectionForMovementToPos)(const CThingAICreature&, const CBrainOutput&, const CTCLook&, const C3DVector&)
    = &IsFacingCorrectDirectionForMovementToPos;
''')
w('005bc58b','''
// NInventory::CTCInventoryBase::UpdateLayout() -- empty in this build
// Leaf: ?UpdateLayout@CTCInventoryBase@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC58B, 1 byte (`ret`). Caller: CTCInventoryExperience::SetInventorySelectionState 0x0056E59B.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
void NInventory::CTCInventoryBase::UpdateLayout()
{
}
''')
w('0072a840','''
// CTCSpecialAbilities::AddHarvestedSoul() -- empty in this build
// Leaf: ?AddHarvestedSoul@CTCSpecialAbilities@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072A840, 1 byte (`ret`). Caller: CCreatureAction_CastWillHarvestSoulSpell::PerformAction 0x008BA970.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_ADDHARVESTEDSOUL
#include "fable_string.h"
#include "engine/CTCSpecialAbilities.h"
void CTCSpecialAbilities::AddHarvestedSoul()
{
}
''')
w('00708540','''
// std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::_M_allocate_and_copy(size_type n, const_iterator first, const_iterator last) -- STLport 4.6: new storage with a copy of the range
// Leaf: ??$_M_allocate_and_copy@PBVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@IAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@IPBV23@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00708540.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
typedef CTCHeroAttachableAppearanceModifiers::CModifierEntry Entry;
template Entry* std::vector<Entry>::_M_allocate_and_copy(unsigned int, const Entry*, const Entry*);
''')
w('0073d250','''
// CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>::UpperBound(const unsigned long& key) const -- the first pair with a greater key
// Leaf: ?UpperBound@?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@QBEPBU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073D250, `ret 4`. Caller: CTCCreatureModeManager::AllocateMode 0x0073A8E0 (Count of CTCCreatureModeManager::RegisteredModes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCCreatureModeManager.h"
typedef CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> CModeMap;
template CModeMap::const_iterator CModeMap::UpperBound(const unsigned long&) const;
''')

w('006f25a0','''
// std::vector<CDefendingCombatantInfo::CProng*>::_M_insert_overflow(position, value, const __true_type&, fill_len, at_end) -- STLport 4.6: new storage for a vector of pointers
// Leaf: ?_M_insert_overflow@?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@IAEXPAPAVCProng@CDefendingCombatantInfo@@ABQAV34@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F25A0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
namespace std {
template void vector<CDefendingCombatantInfo::CProng*>::_M_insert_overflow(CDefendingCombatantInfo::CProng**, CDefendingCombatantInfo::CProng* const&, const __true_type&, unsigned int, bool);
}
''')
w('00738f90','''
// CAnimationSet::IsAppropriateEntryExisting(const CIsCombatAnimAppropriateFollowingCombo& predicate) const -- whether an animation of the set can follow the combo
// Leaf: ??$IsAppropriateEntryExisting@VCIsCombatAnimAppropriateFollowingCombo@@@CAnimationSet@@QBE_NABVCIsCombatAnimAppropriateFollowingCombo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738F90, 99 bytes, `ret 4`. Callee: CAnimationEntry::GetComponent<CAnimComponentCombatComboChain> 0x00738980.
// Shape: the predicate is expanded; the end of the vector is taken before the loop.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_ISAPPROPRIATEENTRYEXISTING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentCombatComboChain.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
enum {
    COMBO_ID_NONE = -999,           // the name is descriptive
    COMBO_STAGE_FINISHER = -888     // the name is descriptive
};
class CIsCombatAnimAppropriateFollowingCombo {
public:
    bool operator()(const CAnimationEntry& entry) const
    {
        const CAnimComponentCombatComboChain* combo;
        entry.GetComponent(&combo);
        if (combo->ComboID == COMBO_ID_NONE || combo->ComboID != CombatAnimCombo->ComboID)
            return false;
        if (combo->ComboStage == CombatAnimCombo->ComboStage + 1)
            return true;
        if (CurrentChainPos <= MaxComboStage && combo->ComboStage == COMBO_STAGE_FINISHER)
            return true;
        return false;
    }
private:
    const CAnimComponentCombatComboChain* CombatAnimCombo;   // +0x00
    long CurrentChainPos;                                    // +0x04
    long MaxComboStage;                                      // +0x08
};
template bool CAnimationSet::IsAppropriateEntryExisting(const CIsCombatAnimAppropriateFollowingCombo&) const;
''')
