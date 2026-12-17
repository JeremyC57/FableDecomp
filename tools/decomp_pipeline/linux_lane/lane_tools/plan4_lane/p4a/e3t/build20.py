# build.py ROWS KIT : E3 self-respell kit from new sources ($S/p4a/e3t/new); run from worktree root
import sys,os,hashlib,collections,subprocess,re
S=os.environ['S']; LT='tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0,LT+'/naming_batch')
import census_pairs as CP
ROWS,KIT=sys.argv[1:3]; HDRS=['rebuild/include/engine/CInitBaseClass.h']; TO={'0099a350':'agree_pdb'}; K='rebuild/candidates/manual/pending/2026-12-15_plan3/'+KIT
ent=CP.catalog('.'); P,miss=CP.pairs('.',S+'/census/cache',ent=ent); B=CP.binders(P)
sha=lambda b: hashlib.sha1(b).hexdigest()
E3={}
import glob
for fn in glob.glob('rebuild/candidates/manual/naming/plan5/assign/*/*.tsv'):
    for l in open(fn):
        q=l.rstrip('\n').split('\t')
        if len(q)>8 and re.match('^[0-9a-f]{8}$',q[0]): E3.setdefault(q[0],q)
EVID={'008b85d0':"Ego_r.pdb names the class's ctor with the creature by reference (??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@J@Z), the spelling its binder 0x006EBDD0 already references; the base ctor 0x00858030 takes it by reference (Ego_r.pdb); PAV -> AAV, leaf byte- and relocation-equal (cmpc BYTES EQ)",
 '0099a350':"Ego_r.pdb + FableWin.pdb ?Initialise@CInitBaseClass@@IAE_NXZ (self unchanged); the row moves from a local CInitBaseClass model onto engine/CInitBaseClass.h (opt-in FABLE_RETAIL_CINITBASECLASS_INITIALISE), and its stand-in binder 0x00B232D0 (?InitGraphics_0099a350@CFrontendGameComponent_00495610@@QAE_NXZ) now references this spelling; leaf byte-equal (cmpc BYTES EQ)"}
pdb=collections.defaultdict(set)
for lab,f,c in (('Ego_r','egor_pdb_names.tsv',1),('FableWin','fablewin_pdb_names.tsv',1),('Ego_d','egod_carved_names.tsv',0)):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c: pdb[q[c]].add(lab)
files,own,ss,ren,leq,dec,em,tch=[],[],[],[],[],[],[],[]
tab=collections.defaultdict(dict)
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>2: tab[(q[0],q[1])]=q[2]
for l in open(ROWS):
    a,old,new=l.split()
    assert a in P, ('cache miss',a)
    sp='rebuild/src/compiled/'+ent[a]['Source']; nb=open(S+'/p4a/e3t/new/'+os.path.basename(sp),'rb').read()
    dst=K+'/stage/'+sp; os.makedirs(os.path.dirname(dst),exist_ok=True); open(dst,'wb').write(nb)
    files.append((sp,sha(nb),nb.count(b'\n')+(0 if nb.endswith(b'\n') else 1),dst,'replace',sha(open(sp,'rb').read())))
    oth=sorted(B.get((old,a),set())-{a}); assert old==new or not oth,(a,oth)
    own.append((a,new)); leq.append((a,old,new))
    if old!=new: ss.append((a,new,'RELOCATION_MATCH',new)); ren.append((old,a))
    if old!=new or a in TO: em.append((a,E3[a][1],TO.get(a,'agree_pdb')))
    sets=sorted(pdb.get(new,()))
    if old==new and a not in EVID: continue
    if a in EVID: dec.append((a,new,'',EVID[a],'A'))
    else: dec.append((a,new,'','%s names it (%s); retail RTTI places 0x%s in the class vftable (E3 member); the row now defines the member on the engine header class and its leaf COMDAT is byte- and relocation-equal to HEAD\'s stand-in (cmpc BYTES EQ)'%(' + '.join(s+('.pdb' if s!='Ego_d' else ' (egod_carved_names.tsv)') for s in sets),E3[a][7],a.upper()),'A'))
    # table lines witnessed only by the old self text: none expected (the stand-in bodies call nothing)
    for x,t in sorted(set(P.get(a,[]))):
        if tab.get((x,t))==a and x==old: tch.append(('delete',x,t,a,'%s: old self'%KIT))
tch+=[('delete','?InitGraphics_0099a350@CFrontendGameComponent_00495610@@QAE_NXZ','0099a350','00b232d0',KIT+': the binder now calls ?Initialise@CInitBaseClass@@IAE_NXZ (Ego_r.pdb + FableWin.pdb), a pair the table has'),
 ('add','?Initialise@CInitBaseClass@@IAE_NXZ','0099a350','00b232d0',KIT+': CIEngine::Initialise calls the base Initialise'),
 ('replace','??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@J@Z -> ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z','008b85d0','006ebdd0',KIT+': the PDB spelling (Ego_r + FableWin); 0x006EBDD0 is the only binder')]
for hp in HDRS:
    hb=open(hp,'rb').read(); dst=K+'/stage/'+hp; os.makedirs(os.path.dirname(dst),exist_ok=True); open(dst,'wb').write(hb)
    hh=subprocess.run(['git','show','HEAD:'+hp],capture_output=True).stdout
    files.append((hp,sha(hb),hb.count(b'\n')+(0 if hb.endswith(b'\n') else 1),dst,'replace',sha(hh)))
def W(fn,h,rs): open(K+'/'+fn,'w').write(h+''.join('\t'.join(str(x) for x in r)+'\n' for r in rs))
W('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n',files)
W('OWNERS.tsv','address\tleaf\n',own); W('SELF_SYMBOLS.tsv','',ss); W('RENAMED.tsv','old_symbol\ttarget\n',ren)
W('LEAFEQ.tsv','address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n',leq); W('EXPECTED_MOVES.tsv','address\tfrom\tto\n',em)
W('DECISIONS.tsv','address\tnew_symbol\tbasis\tevidence\tlane\n',dec)
W('TABLE_CHANGES.tsv','action\tsymbol\ttarget\twitness\tnote\n',tch)
for fn,h in (('BOUNDS.tsv','start\tlength\tname\tevidence\n'),('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote\n'),('GAPS.tsv','host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'),('LABELS.tsv','address\tname\tevidence\n'),('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'),('PK_DEBT.tsv','address\tsymbol\temitter\n'),('CATALOG_EDITS.tsv','address\tfield\told\tnew\n'),('ORACLE_EDITS.tsv','address\tfield\told\tnew\n'),('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'),('OPTION_S.tsv','thin\tparent\n'),('VT_ACCEPT.tsv','address\tverdict\n'),('RESIDUAL_OK.tsv','symbol\treason\n'),('T3_ADD.tsv','source\taddress\tunit\treason\n')):
    open(K+'/'+fn,'w').write(h)
for fn in ('DEFINERS.txt','ROWS.txt','BOOK_EXTRA.txt','HDR_AS_HEAD.txt','OWNER_DEFINERS.txt','RENAME.tsv','NOHOME_BOOK.tsv'): open(K+'/'+fn,'w').write('')
open(K+'/rows.txt','w').write(''.join(r[0]+'\n' for r in own))
os.makedirs(K+'/logs',exist_ok=True)
open(K+'/land_check.sh','w').write(open('rebuild/candidates/manual/pending/2026-12-15_plan3/K02/land_check.sh').read())
print(len(own),'rows; table deletes',len(tch))
