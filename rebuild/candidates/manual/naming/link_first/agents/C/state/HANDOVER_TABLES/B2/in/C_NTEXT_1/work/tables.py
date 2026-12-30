"""tables.py: the tables of in/C_NTEXT_1 (BASE, MODEL, KIT, EDITS, NEW, VT_GONE, HOME_CHANGE, CATALOG_EDITS, DESCRIPTIVE, LABELS, MANIFEST_RELABEL); HAND.tsv comes from hn/hand.py"""
import re,os,glob,hashlib
S='SCRATCH'; L=S+'/lanes/CB3/'; I=L+'in/C_NTEXT_1/'; H=S+'/wt_cb3_t/'
rows=open(I+'rows.txt').read().split(); w=lambda f,t: open(I+f,'w').write(t)
w('MODEL.tsv','row\n'+'\n'.join(rows)+'\n'); w('KIT.tsv','address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); w('EDITS.tsv','row\tedit\tfile\n'); NEWH=[b for b in sorted(os.listdir(I+'hdr')) if not os.path.exists(H+'rebuild/include/engine/'+b)]; w('NEW',''.join('rebuild/include/engine/%s\n'%b for b in NEWH))
for f,hd in (('HOME_CHANGE.tsv','address\tfrom\tto\trule\n'),('VT_GONE.tsv','address\thead_table\temitter\temitter_table\n')):
    if not os.path.exists(I+f): w(f,hd)
h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest()
w('BASE.tsv',''.join('/rebuild/include/engine/%s\t%s\n'%(b,h(H+'rebuild/include/engine/'+b)) for b in sorted(os.listdir(I+'hdr')) if b not in NEWH)+''.join('%s\t%s\n'%(r,h(glob.glob(H+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0])) for r in rows))
leaf={r:re.search(r'^// Leaf: *(\S+)',open(I+'src/'+r+'.cpp',encoding='latin1').read(),re.M)[1] for r in rows}
man={l.split('\t')[0]:l.split('\t')[1:3] for l in open(H+'rebuild/manifest/functions.tsv')}
ps=open(H+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); mod=lambda r:re.search(r"Module = '([^']*)'",re.search(r"Address = '%s'.*?\n    \}"%r,ps,re.S)[0])[1]
def T(k,v=None): # tree type; v None: a set
    e=k+' ' if k[-1]=='*' else k; p='std::pair<%sconst %s, %s>'%(('',k,v) if k[-1]!='*' else ('',k,v)) if v else k
    if v and k[-1]=='*': p='std::pair<%s const, %s>'%(k,v)
    return 'std::_Rb_tree<%s, %s, std::%s<%s >, std::less<%s >, std::allocator<%s > >'%(k,p,'_Select1st' if v else '_Identity',p,k,p)
U='uninitialized_fill_n<%s *, unsigned int, %s>'; Q='__copy_ptrs<%s *, %s *>'
NM={'004048e0':('CRGBColour','CRGBColour'),'0040e1e0':('CPersistContext','GetDefaultVal<CCharString>'),'0041e61b':('_global','ShowErrorMessage'),'00434dc0':('CDisplayEngine','ChangeTextureColourDepth'),
'00445ba0':('CGamePlayerInterface','IsToggleSneak'),'00445bb0':('CGamePlayerInterface','IsToggleExpressionShift'),'00445bc0':('CGamePlayerInterface','IsRequireAttackButtonHeldForFlourish'),
'00450774':(T('ECombatCreatureType','long'),'_M_erase'),'0045087c':(T('EOpinionAttitudeType','bool'),'_M_erase'),'00450930':(T('EWeaponClass'),'_M_erase'),
'0046b30c':('std::vector<CAtmosBankEntry>','_M_insert_overflow'),'0046c5f8':('std::vector<CObjectFamilyEntry>','_M_insert_overflow'),
'0046bd11':('std',U%(('CMusicSetEntry',)*2)),'00479c94':('std',U%(('CEngineLocalDetailLayerDef',)*2)),'004e8bff':('std',U%(('CDefIndex',)*2)),
'0047d6f2':('CTCInGameMenu','IsSaveMenuReceivingInput'),'00493503':('std::allocator<CSubtitleRenderer::CEmbeddedHighlight>','allocate'),'0057eff0':('std::allocator<CHeroMarriageInfo>','allocate'),
'0049dbd0':('CWorld','PopDontPopulateNextLoadedRegion'),'0051df60':('CThingManager','AddToPhysicalList'),'0051df70':('CThingManager','AddToGameObjectList'),'0051dff0':('CThingManager','RemoveFromGameObjectList'),
'00557840':('NUISystem::CKeyRedefiner','ResetButtonCounts'),'0056d5c0':(T('NUISystem::CMenuEntry *','NUISystem::CComponent *'),'_M_insert'),
'0056dab0':('std::pair<const long, std::vector<NUISystem::CMenuEntry *> >','pair<long, std::vector<NUISystem::CMenuEntry *> >'),
'0057a5a5':('CTCHeroStats','ResetDeathRecoverMarkerNameToDefault'),'0057a5b6':('CTCHeroStats','ResetWhetherToFailQuestOnDeathToDefault'),
'0057f929':('std',Q%(('CHeroMarriageInfo',)*2)),'00592d0a':('std',Q%(('CTCInventory::CContextSensitiveItem',)*2)),'00592d68':('std',Q%(('CFadeInFadeOutBase',)*2)),'005ba81b':('std',Q%(('std::pair<EClothingSuitPart, NUISystem::CComponent *>',)*2)),
'0057feb1':(T('void *','float'),'_M_lower_bound'),'005bac98':(T('long','CEnginePrimitiveHandle'),'_M_lower_bound'),'005bad11':(T('EClothingSuitPart'),'_M_lower_bound'),'005bad36':(T('EClothingSuitPart'),'_M_upper_bound'),
'004ac0f0':('std::vector<CIntelligentPointer<CThing> >','erase'),'0082c920':('std::list<CMiniMapDisplay::CMarkerInfo>','insert'),'00b288c0':('CEngineComponentParams','CEngineComponentParams')}
nm={l.split('\t')[0]:l.split('\t')[1] for l in open(L+'nx1/nm.tsv')}; ev={'Ego_r FableWin Ego_d':'Ego_r.pdb, FableWin.pdb and Ego_d.pdb','FableWin Ego_d':'FableWin.pdb and Ego_d.pdb','NONE':'STLport 4.6 member on the proven element types'}
C=[];M=[];LB=[];D=[]
for r,(m,n) in sorted(NM.items()):
    if mod(r)!=m: C.append('%s\tModule\t%s\t%s\n'%(r,mod(r),m))
    if man[r]!=[n,m]: M.append('%s\t%s\t%s\t%s\t%s\n'%(r,m,n,man[r][0],man[r][1]))
    LB.append('%s\t%s\t%s\n'%(r,n if m=='_global' else m+'::'+n,ev[nm[r]]))
C+=['%s\tCompilerFlags\t-\t/O2 /Oy /W3 /Gr\n'%r for r in ('0046bd11','00479c94','004e8bff')]
SRC={'__destroy_aux':'_construct.h','_M_erase':'_tree.c','_M_insert':'_tree.c','_M_lower_bound':'_tree.h','_M_upper_bound':'_tree.h','_M_insert_overflow':'_vector.c','uninitialized_fill_n':'_uninitialized.h','allocate':'_alloc.h','__copy':'_algobase.h','__copy_ptrs':'_algobase.h','erase':'_vector.h','pair':'_pair.h','_M_allocate_and_copy':'_vector.h','insert':'_list.h'}
TY={'004ac0f0':'CIntelligentPointer<CThing>','00440b40':'CSubtitleRenderer::CSetTextInfo','0047616e':'CQuickAccessItemButtonGuiDef','004aa610':'CIntelligentPointer<CThing>','0056d4f0':'NUISystem::CMenuEntry* and CQuestManager::CBoast','0057f8a7':'CHeroMarriageInfo','0058044a':'CHeroMarriageInfo','0059266b':'CTCInventory::CContextSensitiveItem','0082c920':'CMiniMapDisplay::CMarkerInfo'}
for r in rows:
    if nm[r]!='NONE': continue
    n=(NM.get(r) or (0,man[r][0]))[1].split('<')[0]; m=(NM.get(r) or (0,0))
    f={'00440b40':'__destroy_aux','0056d4f0':'_M_insert','0057f8a7':'_M_allocate_and_copy'}.get(r,n)
    ty=TY.get(r) or re.sub(r'^\w+<','',NM[r][1])[:-1].split(' *,')[0] if '<' in NM.get(r,(0,''))[1] and r!='0056dab0' else TY.get(r) or NM[r][0]
    D.append('add\t%s\t%s\tone-source:stlport-member\tSTLport 4.6 stl/%s %s for %s; in no PDB name set (the PDBs hold other STL versions)\n'%(r,leaf[r],SRC[f],f,ty))
W='?g_ShowWeaponTrails@@3_NA'; N='?GDrawWeaponTrails@@3_NA'; why='bool GDrawWeaponTrails in all three PDBs; its neighbours there and in Fable.exe agree (GStaticMapQuality 0x01375490)'
D.append('delete\t0137548e\t%s\tthe variable has its real name now\twas:%s\n'%(W,W))
b=[l for l in open(H+'rebuild/oracles/reloc_bindings.tsv').read().split('\n') if l.startswith(W+'\t')]; q=[l for l in open(H+'rebuild/oracles/descriptive_names.tsv').read().split('\n') if l.split('\t')[1:2]==[W]]; v=[l for l in open(H+'rebuild/oracles/data_vas.tsv').read().split('\n') if W in l]; assert len(b)==1 and len(q)==1 and len(v)==1,(b,q,v)
w('BINDINGS_FOR_A.tsv','file\told_line\tnew_line\twhy\nrebuild/oracles/reloc_bindings.tsv\t%s\t%s\t%s\nrebuild/oracles/descriptive_names.tsv\t%s\t(line goes)\t%s\nrebuild/oracles/data_vas.tsv\t%s\t%s\t%s\n'%(b[0].replace('\t',' '),b[0].replace(W,N).replace('\t',' '),why,q[0].replace('\t',' '),why,v[0].replace('\t',' '),v[0].replace(W,N).replace('\t',' '),why))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew\n'+''.join(sorted(C))); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join(M)); w('LABELS.tsv','address\tname\tevidence\n'+''.join(LB)); w('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote\n'+''.join(D))
print(len(rows),'rows; module/flag edits',len(C),'manifest',len(M),'labels',len(LB),'descriptive',len(D)-1)
