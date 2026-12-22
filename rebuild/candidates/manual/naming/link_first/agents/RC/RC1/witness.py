"""writes WITNESS.tsv and the witness state of BUILD_ORDER.tsv (run after order2.py)"""
import csv,re,collections
from lib1 import *
import refs
Q=lambda f:list(csv.DictReader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE))
B=Q('BUILD_ORDER.tsv'); P={r['address'][-8:].lower():r for r in Q('PROPOSALS.tsv')}; C={r['class']:r for r in Q('CLASS_PROPOSALS.tsv')}
MEM={'0047c6a0':'CHeroLogBook+0x14 LogEntries','004ae490':'CScriptConversationManager+0x0 Conversations','005286d0':'CThingManager+0xF4 NPCNameMap',
'00567980':'CTCHeroOnlineScoreboard+0x10 PictureCache','00569a80':'CTCHeroOnlineScoreboard+0x60 DownloadedClanScoreboard','0056d440':'CTCBoastUI+0xC BoastGroups',
'005e1f30':'static CAnimationEntry::RegisteredComponentsByToken 0x013B8C1C','006196d0':'CTCInventoryMap+0x270 MapRegions','00696970':'static CCreatureActionBase::RegisteredActions 0x013BA8C8',
'006efc30':'CombatDialogueManager+0x0 SpeechGroupInfoMap','00738eb0':'CTCCombat+0x7C CombatAbilities','00792300':'CTCDivineWrath+0x7C LastFrameCreaturesHit','00797840':'CTCUnholyPower+0x7C LastFrameCreaturesHit',
'00824830':'CScriptedMapBrush+0x18 ThingsToDelete and +0x38 ThingsToAdd','00824870':'CScriptedMapBrush+0x28 ThingsToMove','00869bb0':'no member (local multimap of CHitParameters::SetAsModifiedByArmour)',
'0098d120':'CShaderStats+0x8 PixelShaderChanges and +0x1C VertexShaderChanges','009aa7c0':'CBankFileManager+0x4 Banks','009aa880':'CBankFileManager+0x38 CreatedRetailBanks','009b40f0':'CDefinitionManager+0xE0 RecompiledDefs',
'009d3e80':'no member (locals of CBankFile::WriteSymbolHeaderFile)','009d8460':'static map 0x013CA86C (NProfileTimer)','00b97580':'CEngineScene+0x4 MapList, mapped value (destroyed by the outer tree)','00bd8a10':'CEngineInternalPrimitiveAnimatedMesh::CCache+0x0 BoneScalings'}
OBJ={'0047c6a0':'tpair<CHeroLogBook::CHeroLogBookEntry::ECategoryconst,vector<CHeroLogB','004ae490':'tpair<longconst,CScriptConversation>','005286d0':'tpair<unsignedint64const,pair<CCharString,CWideString>>','0056d440':'tpair<NUISystem::CMenuEntry*const,CQuestManager::CBoast>','006196d0':'tpair<longconst,CRegion>','00792300':'tpair<CThingCreatureBase*const,CTCDivineWrath::PerCreatureInfo>','00797840':'tpair<CThingCreatureBase*const,CTCUnholyPower::PerCreatureInfo>','009d3e80':'tpair<CCharStringconst,CArray<ulong>>'}
types={}
for l in open('types.txt'):
    if l.startswith('t') and l.count(' ')>=1:
        a,b=l.rstrip('\n').split(' ',1); types.setdefault(a,b)
fam=[b for b in B if b['kit'] in('K6','K7','K8','K9')]
er={b['class']:int(re.search(r'erase([0-9a-f]{8})',b['class'])[1],16) for b in fam}
dts={b['class']:[int(x,16) for x in b['my rows'].split() if '~' in P[x]['proposed'] or P[x]['proposed'].startswith('??1') or 'Destroy' in P[x]['proposed'] or x in('004ae760','00bd9200')] for b in fam}
allt=[a for v in dts.values() for a in v]+[0x75f560,0x75f580,0x75f6c0,0x75f780,0x75f7a0,0x719280,0x7193a0,0x719690,0x7196b0]
R=refs.refs(set(allt)|set(er.values()))
real=lambda a:[x for x in R.get(a,()) if x[0]!='abs']
H=['subject','kit','rows','lower twin','higher twin','third body','holder member (Ego_r.pdb)','who destroys it and what it calls','calls and jumps to the lower / higher twin in the whole image','method 1 (~container)','method 2 (~_Rb_tree / ~_List_base)','verdict','order shown','compiler objects that hold both twins of this very type','other indications (do not meet the rule)']
out=[]; tot=collections.Counter()
for b in fam:
    e=er[b['class']]; k='%08x'%e; d=dts[b['class']]; assert k in MEM and len(d) in(2,3),(k,d)
    assert not any(real(a) for a in d)
    # callers of the erase, minus the erase itself and the twins
    cs=[]
    for kk,s in real(e):
        o=own(s)
        if o==e or o in d: continue
        t='0x%08X %s'%(o,re.sub(r' \{.*','',nm(o,70)).split(' ',1)[-1])
        if t not in cs: cs.append(t)
    dir_=re.search(r'constructor 0x\w+ directly before',b['witness for the twin order (EXTRA_RULES 1510-1521)'])
    ob='yes: base destructor first (%s)'%types[OBJ[k]].replace('../../','') if k in OBJ and OBJ[k] in types else 'no object of this type'
    if k in OBJ and OBJ[k] not in types: print('no obj',k)
    tot[ob[:3]]+=1
    out.append([b['class'],b['kit'],b['my rows'],'0x%08X'%d[0],'0x%08X'%d[1],'0x%08X'%d[2] if len(d)>2 else '',MEM[k],'destructor inlined everywhere; callers of _M_erase 0x%08X other than itself and the twins: %s'%(e,'; '.join(cs[:12])),'0 / 0'+(' / 0' if len(d)>2 else ''),'none','none','none','none',ob,('container '+dir_[0]+' (higher twin)') if dir_ else 'pair order only'])
def L(a): return '; '.join('0x%08X in %s'%(s,re.sub(r' \{.*','',nm(own(s),70))) for _,s in real(a)) or 'none'
out.append(['list<CCharString>','(landed)','0075f6c0','0x0075F6C0','0x0075F7A0','','no member (local list of CPersonalScriptMainScript::Main 0x00CDDCB0)','Main calls the lower twin once (0x00CDE1BF) and inlines the other two exits (clear 0x0075F580, free)','%d / %d'%(len(real(0x75f6c0)),len(real(0x75f7a0))),'one side, weak: 0x0075F6C0 = ~list. All three spellings of this function that give the retail bytes call ~list there (also with the body in ~_List_base)','none','contradiction (weak): the call says lower = ~list; those spellings need __forceinline on ~list, and plain STLport does not give the retail bytes (1552 or 1574 against 1475)','lower = ~list by the call; higher = ~list by the layout','yes: base destructor first (probe_plain/00cddcb0.obj)','the constructor twins 0x0075F560 (called by Main) and 0x0075F780 are split the same way: 0x0075F780 stands directly before 0x0075F7A0, as in every witnessed container pair; Main uses only the lower pair, which fits _List_base'])
out.append(['list<CCountedPointer<CTCScriptedControl::CActionBase>>','(landed)','007196b0','0x007193A0','0x007196B0','','CTCScriptedControl+0x14 PActionList','inlined; no holder calls a twin','%d / %d'%(len(real(0x7193a0)),len(real(0x7196b0))),'none','none','none: nothing calls either twin; the landed ~_List_base name rests on the body only and contradicts the pair order, no caller supports it','none','no object of this type','constructor 0x00719690 stands directly before 0x007196B0 (the container pattern); nothing supports ~_List_base for the higher twin'])
print('erase ctor refs:',L(0x75f560),'|',L(0x75f780),'|',L(0x719690))
with open('WITNESS.tsv','w') as f:
    f.write('\t'.join(H)+'\n'); [f.write('\t'.join(r)+'\n') for r in out]
K=list(B[0]); 
for b in B:
    if b['kit'] in('K1','K2','K3','K4'): b['state']='ready (free to build, coordinator)' if b['kit']!='K5' else b['state']
    if b['kit'] in('K6','K7','K8','K9'):
        b['state']='needs a ruling: WITNESS.tsv found no caller of either twin'
        if 'WITNESS.tsv' not in b[K[-1]]: b[K[-1]]+='; WITNESS.tsv: no call or jump to either twin in the image'
with open('BUILD_ORDER.tsv','w') as f:
    f.write('\t'.join(K)+'\n'); [f.write('\t'.join(b[k] for k in K)+'\n') for b in B]
print(len(fam),'families',sum(len(b['my rows'].split()) for b in fam),'rows',sum(map(len,dts.values())),'dtor rows',tot)
