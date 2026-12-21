from chk import *
from mg import *
CThing=V('CThing')
IP=lambda t:V(T('CIntelligentPointer',t))
DP=lambda n:V(T('CDefPointer',C(V(n))))
W4=lambda *n:E(*n)
CTI=pair(CS,V('CRegisteredTCInfo','CTCBase'))
M={}
def u(a,s): M[a]=s
for a,t in {'0046420b':E('EWeaponClass'),'00465a57':V('CDefString'),'00466f54':V('CBrainUpdateZone'),'00467445':V('CBrainBehaviour'),'004699c9':E('ECreatureGeneratorGenerateType'),'0046b81d':V('CMusicEntry'),'0046ccfc':E('EActionRegisteredType'),'00479875':V('COpinionDeedReactionDef'),'0047a6e7':V('CAbilityTrackDef'),'004e887d':E('EVillageTaskType'),'004ea0e3':V('CParticleAttachmentInfo','NParticleAttachment'),'004eb5bb':V('CExplosionRing')}.items(): u(a,fill_n_u(t))
u('00513a00',fill_n_uu(V('CPlayerPositionInfo','CWorldMap')))
u('0043e060',tfn('fill_n',[P('M'),'I','M'],P('M'),[P('M'),'I',CR('M')]))
FE=U('COccluderFlareEntry','CEngineOcclusionManager')
u('00b8e880',tfn('fill',[P(FE),FE],'X',[P(FE),P(FE),CR(FE)]))
for a,t in {'0046728d':V('CBrainBehaviour'),'0046b144':V('CAtmosBankEntry'),'0046bf98':V('CReverbEnvironmentEntry'),'0046c430':V('CObjectFamilyEntry'),'005811f1':V('CHeroMarriageInfo'),'00656d20':IP(CThing),'00f26490':V('CArenaCreatureDef'),'00f28870':V('CHeroSoulsWaveDef'),'00f34c50':V('CArenaRoundDef'),'00f35450':V('CHeroSoulsRoundDef')}.items(): u(a,resize(t))
for a,t in {'0045bbb7':V('CRGBColour'),'00460d67':V('CAtmosBankEntry'),'0046131b':V('CObjectFamilyEntry'),'0046ee0a':V('CQuickAccessItemButtonGuiDef'),'0046f68c':V('CLensFlareElementDef'),'00473023':V('CEnvironmentThemeDef'),'00478469':V('CAppearanceModifierScalingDef'),'004786ac':V('CAbilityTrackDef'),'00478a02':V('CAbilityTrackLevelDef'),'004940e3':V('CEmbeddedHighlight','CSubtitleRenderer'),'004e1bfb':CTI,'004f962f':pair(E('EAttackHistoryType'),E('EDamageAttribute')),'0053cda0':smap('K',V('CUIState','NUISystem')),'00594c10':pair('J',DP('CContextSensitiveItemDef')),'005bc0a3':vec(pair('J','J')),'005f9f37':DP('CHeroAbilityDef'),'006568cf':pair(V('C3DVector'),CS),'007890c7':pair(IP(CThing),'J'),'00cd325f':V('CScriptGameResourceObjectScriptedThingBase'),'00cd3d0b':U('CScreenFilterSThingByPass'),
'00569a40':V(T('basic_string','D',V(T('char_traits','D'),S_),alloc('D')),S_),
'0045d175':pair('K',V('CSoundPair')),'00460c33':V('CSoundBankEntry'),'004e726b':pair(E('EHeroMorphType'),V('CEntry','CParticleMorphs'))}.items(): u(a,mclear(t))
u('00453630',tclear(CS,E('EGameAction'))); u('004dbb91',tclear(P('X'),'M'))
u('0042ae0e',tlb(E('EUsedKeys','CManager','NUISystem'),'J')); u('00593375',tlb('J',P(V('CComponent','NUISystem'))))
CARR=V(T('CArray',V('CLipSyncEntry','CMeshDataBank')))
u('00a2ac30',tlb(CS,CARR))
OT=V('COpinionTransientOffset')
u('00471c79',mem('_M_create_node',lst(OT)[1:],P(U(T('_List_node',OT),S_)),[CR(OT)],cc='IAE'))
def less_(k,v): return V(T('CKeyPairCompareLess',k,v))
A=pair('M',E('EConversationAttitude')); L_=less_('M',E('EConversationAttitude'))
u('004d04f0',tfn('__adjust_heap',[P(A),'H',A,L_],'X',[P(A),'H','H',A,L_]))
def psort(t,l): return tfn('partial_sort',[P(t),l],'X',[P(t),P(t),P(t),l])
def fis(t,l): return tfn('__final_insertion_sort',[P(t),l],'X',[P(t),P(t),l])
u('004e77b6',psort(CTI,less_(CS,V('CRegisteredTCInfo','CTCBase'))))
D=pair('J',DP('CContextSensitiveItemDef')); u('00594de2',psort(D,V('CContextSensitivePriorityCompare')))
u('00594c33',fis(D,V('CContextSensitivePriorityCompare')))
u('005fa03b',fis(pair('J',E('EHeroAbility')),less_('J',E('EHeroAbility')))); u('005fa07f',fis(pair('J','J'),less_('J','J')))
u('00578bde',allocate(U('ExperienceSpendInfo','CTCInventoryExperience'))); u('00592260',allocate(V('CContextSensitiveItem','CTCInventory')))
PR=pair(CP(V('CRegion')),V('C3DVector')); u('0057f092',mem('',PR[1:],None,[CR(PR)],special='?0'))
HM=V('CHeroMarriageInfo')
def bii(c): return V(T('back_insert_iterator',c),S_)
def copy(h,o): 
    x=X(); c=X('copy'); s='??$copy@'+c.ty(P(h))+c.ty(o)+'@'+x.name('std')+'@YI?A'+x.ty(o); return s+x.pars([P(h),P(h),o])
u('005813a0',copy(HM,bii(lst(HM))))
def itr(p): return U(T('_Rb_tree_iterator',p,U(T('_Nonconst_traits',p),S_)),S_)
def terase(k,v):
    t,p=tree(k,v); return mem('erase',(t,S_),'X',[itr(p)])
u('005cc0cb',terase(P(V('CComponent','NUISystem')),'J')); u('005d8417',terase('K','J'))
u('00639050',verase(V('CThingMapInfo','CThingMapManager','NThingMap'))); u('0066e210',verase(U('RegionMinimapCellData','CRegionMinimap')))
def dec(k,v):
    t,p=tree(k,v); i=itr(p); x=X(); s='??F'+''.join(x.name(n) for n in i[1:])+'@QAEAA'+x.ty(i); return s+'XZ'
u('006c3090',dec(CS,V(T('CCountedPointer',V('C3DSkeletalMorphTarget')))))
SM=V('CSkeletalMorph','CTCSkeletalMorph'); u('00787120',tfn('_Destroy',[P(SM)],'X',[P(SM),P(SM)]))
u('00a49f20',verase(V('CComplexNumber')))
fp=[s for c,s in BIND['006f00f0']]; u('006f00f0',fp[0])
if __name__=='__main__':
    cf=set(open('cf.txt').read().split()); print('missing',cf-set(M),'extra',set(M)-cf)
    for a,s in M.items():
        b=[x for _,x in BIND.get(a,[])]
        print(a,'SAME' if s in b else ('bind '+str(len(set(b)))), st(s,a) if s not in b else st(s,a).replace('BOUND '+a,''))
        if s not in b or '5813a0' in a:
            print('    P',s[:330]); 
            for x in set(b): print('    b',x[:330])
