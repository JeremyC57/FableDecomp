"""mapgen.py: sources of the C_MAPCTOR kits (map constructor, tree constructor, tree base constructor) in in/KIT/src"""
import re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/include/engine/'
CS=['#include "rebuild_abi.h"','#include "fable_string.h"']; DS=['#define FABLE_RETAIL_CCHARSTRING','#define FABLE_RETAIL_CDEFSTRINGTABLE','#include "engine/CDefString.h"']
UI=['namespace NUISystem { class CComponent; class CList; }']; C='NUISystem::CComponent*'
# home: key, value, prelude lines, evidence
T={
'00430345':('CCharString','long',CS,'Callers: CClockDef 0x004E380E and CTrapDef 0x004E3E2A (Sound), CPlayerGuiDef 0x00459BB6 (ScriptSprites, MiniMapGraphics), RunCutsceneMacro 0x00CBFB7D'),
'0045324f':('EHeroTrainableStatType','long',[],'Member: CHeroAbilityStatPackage::StatThresholds; callers CHeroCombatDef 0x00458AA7 (HeavyWeapons +0x13C) and CMeleeCombatAbilityDef 0x00458C19 (StatsNeeded +0x68)'),
'0045326d':('EHeroTrainableStatType','float',[],'Member: CHeroAbilityStatWeight::StatWeights; caller CHeroCombatDef 0x00458AA7, seven weightings from +0x54 to +0xF8'),
'00453309':('EWorldMapNameGraphic','unsigned long',[],'Member: NUISystem::CUILocaleGraphicsDef::WorldMapRegionName +0x3C; caller 0x0045A0EE'),
'0045336d':('long','CBlendedParticleEffectSet',['class CBlendedParticleEffectSet { public: long Particle1Index; float Particle1Value; long Particle2Index; float Particle2Value; };   // Ego_r.pdb: 16 bytes'],'Member: CMaterialDef::BlendedSwordHitEffects +0x8C; caller 0x00455CD1'),
'0045338b':('ECombatCreatureType','long',[],'Member: CCombatTypeDef::AttackPatterns +0x84; caller 0x00455DA3'),
'00453429':('ETargetingType','float',[],'Member: CTargetingDef::TargetingRanges +0x74; caller 0x004538CB'),
'004534a6':('EOpinionAttitudeType','bool',[],'Member: COpinionPersonalityDef::AttitudeEnabled +0x44; caller 0x00456F71'),
'004534c4':('EOpinion','float',[],'Member: COpinionSourceDef::ProducedOpinion +0x3C; caller 0x00456FFE'),
'00453536':('EObjectAugmentationType','float',[],'Member: CArmourDef::AugmentationResponse +0x3C; caller 0x00458573'),
'00453572':('EWeaponClass',None,[],'Member: CCombatAbilityBlockingData::ValidBlockWeaponTypes +0x20; caller 0x00453DE0'),
'00454ad1':('long','CCharString',CS,'Member: CGlobalDef::ConversationCameras +0xF4; caller 0x00458994'),
'00454aef':('CCharString','EGameAction',CS,'Member: CPlayerGuiDef::GameActionValues +0x940; caller 0x00459BB6'),
'00486055':('CWideString','bool',CS,'Members: CTCInGameMenu::Signatures +0xE0 and NUISystem::CFrontEndManager::Signatures +0xC4; callers 0x0047DF8A and 0x005953E2'),
'004df7d3':('EQuestCardPrerequisite','long',[],'Member: CQuestCardDef::Prerequisites +0x5C; caller 0x004E00BC'),
'004df7ff':('EClothingSuitPart','long',[],'Members: CHeroSuitDef::SuitParts +0x28 and CTCInventoryClothing::CurrentClothingSelected +0x140; callers 0x004E0900 and 0x004E7CC3'),
'004df8ad':('EObjectAugmentationType','CDefString',DS,'Members: CObjectAugmentationsDef::InitSounds +0x58 and LoopingSounds +0x64; caller 0x004EBBA3'),
'004df92a':('EOpinionAttitudeType','float',[],'Members: CShopDef::AttitudeBuyPriceMultiplier +0x64 and AttitudeSellPriceMultiplier +0x74; caller 0x004E06C3'),
'004df9a0':('void*','float',[],'Member: CTCHaste::Multipliers +0x18; caller 0x004E0C61'),
'004dfac5':('EQuakeStrength','float',[],'Member: CRumbleDef::QuakeIntensities +0x28; caller 0x004E1722'),
'004dfae3':('EQuakeLength','float',[],'Member: CRumbleDef::QuakeDurations +0x34; caller 0x004E1722'),
'004eb953':('long','CComboMultiplierData',['#include "engine/CComboMultiplierData.h"'],'Member: CHeroExperienceDef::ComboMultiplierMap +0x58; caller 0x004EB9E8'),
'004eb971':('EDamageAttribute','CHeroStatIncreaseData',['#include "engine/CHeroStatIncreaseData.h"'],'Member: CHeroExperienceDef::StatIncreasePerHitType +0x9C; caller 0x004EB9E8'),
'004ebab0':('EObjectAugmentationType','CObjectAugmentationParticleSet',DS+['#include "engine/CObjectAugmentationParticleSet.h"'],'Member: CObjectAugmentationsDef, the map at +0x30 (Ego_r.pdb +0x30); caller 0x004EBBA3'),
'0059b32a':('FRONTEND_SCREEN',C,UI,'Member: NUISystem::CFrontEndManager::m_mapScreens +0x54; caller 0x005953E2'),
'005b2706':(C,'std::pair<long, long>',UI,'Members: CTCInventoryTrade::ItemsToBuy +0x144 and ItemsToSell +0x150; caller 0x0059EB0C'),
'005b2724':(C,'NUISystem::CList*',UI,'Members: CTCInventoryTrade::SellListsByCategory +0x180, BuyListsByCategory +0x18C and WantedListsByCategory +0x198; caller 0x0059EB0C'),
'005b2747':(C,C,UI,'Members: CTCInventoryTrade::ItemBuyLists +0x200 and ItemSellLists +0x20C; caller 0x0059EB0C'),
'005b2e6c':(C,'std::pair<CWideString, long>',CS+UI,'Members: CTCInventoryTrade::NumBuyableThings +0x1B0, NumSellableThings +0x1BC and NumWantedThings +0x1C8; caller 0x0059EB0C'),
'00cd3640':('CCharString','EScriptActiveStatus',CS,'Object: the global ScriptActiveStatuses; its initialiser 0x01224C6D calls this'),
'00cd365e':('int','CCharString',CS,'Caller: RunCutsceneMacro 0x00CBFB7D, a local map'),
}
CH={}
for l in open(L+'r/mapt.txt'):
    c=l.split(); i=c.index('|'); CH[c[0]]=(c[2],c[i+1],re.search(r"\['(0x\w+)'\]",l)[1])
K1=[h for h in T if h<'00470000']; K2=[h for h in T if h>='00470000']
def enum(t):
    if not re.match(r'E[A-Z]|FRONTEND',t): return []
    return [f'#include "engine/{t}.h"'] if os.path.exists(W+t+'.h') else [f'enum {t};']
sh=lambda t:t.replace('NUISystem::','')
for K,hs in (('C_MAPCTOR_1',K1),('C_MAPCTOR_2',K2)):
    I=L+'r/mt/'+'in/'+K+'/'; os.makedirs(I+'src',exist_ok=True); rows=[]
    for h in hs:
        k,v,pre,ev=T[h]; tr,ba,sz=CH[h]; X=lambda a:'0x'+a.upper(); D=lambda k: k if k.endswith('*') is False else k
        ent=f'std::pair<{k} const, {v}>' if v else k; sel=f'std::_Select1st<{ent} >' if v else f'std::_Identity<{ent}>'; cont='map' if v else 'set'
        al=f'std::allocator<{ent} >'; q=f'{sh(k)}, {sh(v)}' if v else k
        head=['#pragma optimize("s", on)','#define FABLE_RETAIL_STLP_MAP']; pr=[]
        for x in pre+enum(k)+(enum(v) if v else []):
            if x not in pr: pr.append(x)
        d=[x for x in pr if x.startswith('#define')]; r=[x for x in pr if not x.startswith('#define')]
        sw=['#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE','#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY']
        inc=[x for x in r if x.startswith('#include')]; oth=[x for x in r if not x.startswith('#include')]
        ab=[x for x in inc if 'rebuild_abi' in x]; inc=[x for x in inc if 'rebuild_abi' not in x]
        body=lambda s,t:'\n'.join(head+s+d+ab+['#include "stlport/fable_map.h"']+inc+oth+[t])+'\n'
        cls=f'std::{cont}<{k}, {v}, std::less<{k}>, {al} >' if v else f'std::set<{k}, std::less<{k}>, {al} >'
        tc=f'std::_Rb_tree<{k}, {ent}, {sel}, std::less<{k}>, {al} >'
        name=cont+'<'+q+'>'
        ty=f'// Type: {ev}. The member has this type in Ego_r.pdb.\n' if ev.startswith('Member') else f'// Type: {ev}.\n'
        src={h:(f'''// std::{name}::{cont}() -- STLport 4.6 {cont} default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: LEAF
// Retail: Fable.exe (TLC, VC7.1) @ {X(h)}, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
{ty}// Name: STLport 4.6 _{cont}.h `{cont}() : _M_t(_Compare(), allocator_type()) {{}}`; FableWin.pdb has the name too.
// Callee: the tree constructor {X(tr)}.
// Model: the landed 0x00453554 form ({cont if v else 'map'}<EDamageAttribute, float>).
''',body(sw,f'template {cls}::{cont}();')),
tr:(f'''// std::_Rb_tree of {name}: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: LEAF
// Retail: Fable.exe (TLC, VC7.1) @ {X(tr)}, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by {name}::{cont}() {X(h)}; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor {X(ba)}.
// Model: the landed 0x00451A9C form.
''',body(sw,f'template {tc}::_Rb_tree(\n    const std::less<{k}>&, const {al}&);')),
ba:(f'''// std::_Rb_tree_base of {name}: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the {sz}-byte header node
// Leaf: LEAF
// Retail: Fable.exe (TLC, VC7.1) @ {X(ba)}, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push {sz[2:].upper()}h ; call malloc`).
// Type: called by the tree constructor {X(tr)} of {name}; see {X(h)}. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
''',body(['#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY'],f'template std::_Rb_tree_base<{ent}, {al} >::_Rb_tree_base(\n    const {al}&);'))}
        for r_ in (h,tr,ba):
            pass
            b_=src[r_][1]
            while '>>' in b_: b_=b_.replace('>>','> >')
            t=src[r_][0]+b_; rows.append(r_); open(I+f'src/{r_}.cpp','w').write(t)
    open(I+'rows.txt','w').write('\n'.join(rows)+'\n'); print(K,len(rows))
