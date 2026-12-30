"""tables.py: CATALOG_EDITS (flags of ce.tsv + Module), MANIFEST_RELABEL, LABELS, DESCRIPTIVE, EXPECTED_ADD of in/C_NENGINE_1; run after fill.py and after hn/hand.py"""
import re,os,glob
S='SCRATCH'; L=S+'/lanes/CB3/'; X=L+'ne1/'; I=L+'in/C_NENGINE_1/'; H=S+'/wt_cb3_t/'; T=H+'rebuild/oracles/'; rows=open(I+'rows.txt').read().split(); w=lambda f,t: open(I+f,'w').write(t)
man={l.split('\t')[0]:l.split('\t')[1:3] for l in open(H+'rebuild/manifest/functions.tsv',errors='replace')}
ps=open(H+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent=lambda r:re.search(r"Address = '%s'.*?\n    \}"%r,ps,re.S)[0]; mod=lambda r:re.search(r"Module = '([^']*)'",ent(r))[1]
RP={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:5] for l in open(X+'rawpdb.tsv')}
LF={r:re.search(r'^// Leaf: *(\S+)',open(I+'src/%s.cpp'%r).read(),re.M)[1] for r in rows}
AM='CTCHeroAttachableAppearanceModifiers'; HA='std::vector<CDefPointer<const CHeroAbilityDef> >'; ME='std::vector<%s::CModifierEntry>'%AM; VV='std::vector<std::vector<%s::CModifierEntry> >'%AM; KC='CTCCameraPointScriptedSpline::CKeyCamera'; CP=lambda t:'CCountedPointer<CVillageTask%s>'%t; ED='std::vector<CEngineTextureDecal>'; G="`scalar deleting destructor'"
NM={'0047b330':('CHeroLogBook::CHeroLogBookEntry',G),'005ee0e7':('CTCInventoryAbilities','SetAllAbilitiesAsAvailable'),'005f4c45':('CTCInventoryAbilities','GetAvailableAbilityDefs'),
'005f83d7':(HA,'_M_allocate_and_copy'),'005f847f':('std','__copy'),'005f8c0a':('std','__copy_ptrs'),'005f9f37':(HA,'_M_clear'),
'0065d507':(CP('Patrol'),'ReleaseData'),'0065d533':(CP('PickCrops'),'ReleaseData'),'0065d5a0':(CP('Horn'),'ReleaseData'),'0065da6b':(CP('Base'),'ReleaseData'),'0065e935':(CP('Horn'),G),
'0065ea75':('std','__find_if'),'0065f116':('CIsHornTaskWithThisHorn','operator()'),'0065f943':('std','find_if'),'0065fe69':('std::_List_base<%s >'%CP('Horn'),'clear'),'0065fe9a':('std::_List_base<%s >'%CP('Patrol'),'clear'),'0065fecb':('std::_List_base<%s >'%CP('PickCrops'),'clear'),
'006e54d0':('CLipSyncFrameData','~CLipSyncFrameData'),'00708600':(ME,'erase'),'00709030':('std','__uninitialized_copy'),'00709090':('std','__copy'),'007092b0':(VV,'_M_allocate_and_copy'),'007093c0':(VV,'vector'),'007094d0':('std','_Destroy'),'00709510':(VV,'_M_clear'),'00709580':(VV,'~vector'),'00709660':(VV,'operator='),'00709970':(AM,G),
'0070a860':('std::_Rb_tree','find'),'0070b240':(ED,'_M_insert_overflow'),'0070b350':(ED,'push_back'),'0075e460':('CTCCameraPointScriptedSpline','EditUpdateInsert'),
'0075ef00':(KC,'operator='),'0075f0e0':('std','__copy_backward'),'0075f130':('std','__copy'),'0075f180':(KC,'CKeyCamera'),'0075f1f0':(KC,'CKeyCamera'),'0075f3e0':('std','__uninitialized_copy'),'0075f860':('std::vector<%s>'%KC,'_M_insert_overflow'),'0075faa0':('std::vector<%s>'%KC,'push_back'),'0075fae0':('std::vector<%s>'%KC,'insert'),
'00b2e830':('std::_Rb_tree','_M_lower_bound'),'00b2ef70':('std::_Rb_tree','_M_create_node'),'00b2f5e0':('std::map','operator[]'),'00bef9c0':('std::vector<std::pair<std::pair<long, long>, CEngineTextureDecal> >','push_back'),'00befbc0':('CVectorMap<std::pair<long, long>, CEngineTextureDecal>','Insert')}
st={l.split('\t')[0]:l.split('\t')[3] for l in open(H+'rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace')}
hd={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(T+'descriptive_names.tsv',errors='replace') if '\t' in l}
def EV(r):
    q=[n+'.pdb' for n,c in zip(('Ego_r','Ego_d','FableWin'),RP[r]) if c!='0']; return 'STLport 4.6 / compiler member on the proven types; in no PDB' if not q else q[0] if len(q)==1 else ', '.join(q[:-1])+' and '+q[-1]
self_={}
for l in open(T+'self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); self_.setdefault(q[0],[]).append(q[1])
def same(r):       # HEAD has this very name already
    t=open(glob.glob(H+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0]).read(); return LF[r] in self_.get(r,[]) or re.search(r'^// Leaf: *'+re.escape(LF[r])+r'\s*$',t,re.M) is not None
C=[l for l in open(X+'ce.tsv').read().split('\n')[1:] if l]; M=[]; LB=[]
for r,(m,n) in sorted(NM.items()):
    if mod(r)!=m: C.append('%s\tModule\t%s\t%s'%(r,mod(r),m))
    if man[r]!=[n,m]: M.append('%s\t%s\t%s\t%s\t%s\n'%(r,m,n,man[r][0],man[r][1]))
    LB.append('%s\t%s::%s\t%s\n'%(r,m,n,EV(r)))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew\n'+''.join(l+'\n' for l in C)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join(M)); w('LABELS.tsv','address\tname\tevidence\n'+''.join(LB))
CL=eval('{'+','.join('%r:%s'%(l[:8],l[9:]) for l in open(X+'calls.txt').read().split('\n') if l)+'}')
CN={'005f9f5a':'operator=','005fa3a5':'push_back','005fa10a':'_M_insert_overflow','005f8c0a':'__copy_ptrs','0070b240':'_M_insert_overflow','0070b350':'push_back','0075f860':'_M_insert_overflow','0075faa0':'push_back','0075fae0':'insert','0075e460':'EditUpdateInsert','00709660':'operator=','00706370':'RemoveAppearanceModifier','0070a570':'PeekEngineDecals','00b2f5e0':'operator[]','00b2f060':'_M_insert','00befbc0':'Insert','0065f943':'find_if','0065ff5e':'IsThingInTaskList','0065ff8e':'IsTaskTaken','00660611':'the list base destructor','00660628':'the list base destructor'}
FT={'005f83d7':'_vector.h of vector<CDefPointer<const CHeroAbilityDef> >','005f847f':'_algobase.h on CDefPointer<const CHeroAbilityDef>','005f8c0a':'_algobase.h on CDefPointer<const CHeroAbilityDef>','005f9f37':'_vector.h of vector<CDefPointer<const CHeroAbilityDef> >','005fa10a':'_vector.c of vector<CDefPointer<const CHeroAbilityDef> >',
'0065ea75':'_algobase.c on list<CCountedPointer<CVillageTaskTorch> >::iterator and CIsThingInvolvedWithTask','0065f943':'_algo.h on list<CCountedPointer<CVillageTaskTorch> >::iterator and CIsThingInvolvedWithTask','0065fe69':'_list.c of list<CCountedPointer<CVillageTaskHorn> >','0065fe9a':'_list.c of list<CCountedPointer<CVillageTaskPatrol> >',
'00708600':'_vector.h of vector<CModifierEntry> (AppearanceModifiers)','00709030':'_uninitialized.h on vector<CModifierEntry>','00709090':'_algobase.h on vector<CModifierEntry>','007092b0':'_vector.h of vector<vector<CModifierEntry> >','007094d0':'_construct.h on vector<CModifierEntry>','00709510':'_vector.h of vector<vector<CModifierEntry> >','0070a860':'_tree.h member template find of the tree of map<long, CEngineTextureDecal>','0070aaf0':'_uninitialized.h on CEngineTextureDecal','0070b240':'_vector.c of vector<CEngineTextureDecal>',
'0075f0e0':'_algobase.h on CTCCameraPointScriptedSpline::CKeyCamera','0075f130':'_algobase.h on CTCCameraPointScriptedSpline::CKeyCamera','0075f3e0':'_uninitialized.h on CTCCameraPointScriptedSpline::CKeyCamera','0075f860':'_vector.c of vector<CTCCameraPointScriptedSpline::CKeyCamera>','0075fae0':'_vector.h of vector<CTCCameraPointScriptedSpline::CKeyCamera>','00b2e830':'_tree.h _M_lower_bound of map<pair<long, long>, CEngineTextureMorph>','00b2ef70':'_tree.h _M_create_node of map<pair<long, long>, CEngineTextureMorph>','00bef9c0':'_vector.h of vector<pair<pair<long, long>, CEngineTextureDecal> >'}
out=['action\taddress\tsymbol\tbasis\tnote']; D={}; keep=[]
for r in rows:
    pdb=RP[r][:3]!=['0','0','0']
    if pdb:
        if r in hd: out.append('\t'.join(('delete',r,hd[r],'the row has its real name now (%s)'%EV(r),'was:'+hd[r]))) if hd[r]!=LF[r] else None
        continue
    if same(r) and (st.get(r)=='agree_std' or hd.get(r)==LF[r]): keep.append(r); continue
    if r=='0065e935': b,note='compiler-generated','the deleting destructor that VC7.1 writes for a delete of CCountedPointer<CVillageTaskHorn>; T comes from the callee 0x0065D5A0; nothing in Fable.exe calls it'
    else:
        c=[q for q in CL[r] if q[0]!=r and q[0] in CN]
        if c: b='one-source:caller-binding'; note='STLport 4.6 '+FT[r]+'; '+', '.join('%s 0x%s'%(CN[q[0]],q[0].upper()) for q in c)+(' call it' if len(c)>1 else ' calls it')
        else: b='one-source:callee-list'; note='STLport 4.6 '+FT[r]+'; nothing in Fable.exe calls it; it calls __copy 0x005F847F of the same elements' if r=='005f8c0a' else 'STLport 4.6 '+FT[r]+'; called at 0x0075E3C0, 0x0075F3BC and 0x0075F48A, in functions that are no rows; it calls CKeyCamera::operator= 0x0075EF00'
    out.append('\t'.join(('replace' if r in hd else 'add',r,LF[r],b,note+'; in no PDB'))); D[r]=1
w('DESCRIPTIVE.tsv','\n'.join(out)+'\n'); print(len(C),'catalog',len(M),'relabel',len(LB),'labels',len(out)-1,'descriptive; names as at HEAD, in no PDB:',keep)
# forecast of the name tracker: rows, then callees outside the kit whose last stand-in spelling goes
n=lambda s: re.sub('A0x[0-9a-f]{8}','A0x',s); P=set()
for f in('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for l in open(H+'ghidra_out/'+f+'.tsv',errors='replace'): P.update(n(x) for x in l.rstrip('\n').split('\t') if x.startswith('?'))
E={r:'agree_descriptive' if r in D else 'agree_pdb' if RP[r][:3]!=['0','0','0'] else 'agree_descriptive' if hd.get(r)==LF[r] else 'agree_std' for r in rows}
print('in a PDB file, not in its name list:',[r for r in rows if E[r]=='agree_pdb' and LF[r] not in P])
B={}
for l in open(T+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: B.setdefault(q[1],[]).append((q[0],q[2]))
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[3] in rows or q[3] in E or not re.fullmatch('[0-9a-f]{8}',q[3]) or not q[3]<'01200000': continue
    left={a for a,x in B.get(q[3],[]) if x not in rows and n(a)!=n(q[2])}
    print(q[3],st.get(q[3]),'PDB' if n(q[2]) in P else 'noPDB','desc' if n(hd.get(q[3],''))==n(q[2]) else '','names left outside:',[x[:70] for x in left],q[2][:90])
    if any(n(a)!=n(q[2]) for a in self_.get(q[3],[])): print('   its home has another name of its own:',self_[q[3]][0][:100]); continue
    if not left and st.get(q[3]): E[q[3]]='agree_pdb' if n(q[2]) in P else 'agree_descriptive' if n(hd.get(q[3],''))==n(q[2]) else 'agree_std' if '@std@@' in q[2] else None
F=[(a,st.get(a,'-'),v) for a,v in sorted(E.items()) if v and st.get(a)!=v]; w('EXPECTED_ADD.tsv',''.join('\t'.join(x)+'\n' for x in F)); print(len(F),'moves forecast')
