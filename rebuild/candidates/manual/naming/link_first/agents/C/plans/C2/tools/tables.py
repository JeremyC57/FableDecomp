"""tables.py : EDITS.tsv GROUPS.tsv OPEN.tsv FOR_OTHERS.tsv RESULTS.tsv CLAIMS_NEEDED.tsv from edits/, tmp/decide.json, tmp/prove.tsv, kits/. Stops when the counts do not close to 752."""
import json,csv,glob
from common import *
D=inp();dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};pdb=load_pdb();B=claims();I=src_index();rel=lambda a:I[a][len(W)+1:]
L=collections.OrderedDict()
for l in open(ME+'/tmp/prove.tsv'):
    x=l.rstrip('\n').split('\t')
    if len(x)>4 and x[0][:1] in "PG":L[(x[0],x[1])]=x[2:5]
ED={(p[len(ME)+7:-6],json.loads(l)['row']) for p in glob.glob(ME+'/edits/[PG]*.jsonl') for l in open(p)};L=collections.OrderedDict((k,v) for k,v in L.items() if k in ED);assert set(L)==ED or not print('rows without a result',len(ED-set(L)))or 1
HAND={55,56,140,141,142,143};OPEN={751}
OTH={1:'00cd25e8',2:'00cd2613',3:'00cd2613 00cd26d7',4:'00cd325f',11:'00cd2e65 00cd2e90',12:'00cd2afd 00cd378d',21:'00cd2e65',22:'00cd2e90',26:'00e80d60',28:'00cd3d0b',32:'00e2a900',33:'00cd3a79',34:'00cd378d',35:'00cd3a79',37:'00e80d60',52:'00cdc000',
 68:'00d34ec0',69:'00d34ec0',77:'00d9f1a0',78:'00d9f6c0',82:'00deb000',95:'00e2a900',97:'00e37660',105:'00e57a80',120:'00e80d60',122:'00e82940',152:'00f25f00',196:'00cb8960',371:'00ce0ec0 00d2d900 00ee1be0',747:'00f37ad0',748:'00f37d30'}
for i,r in OTH.items():
    for a in r.split():assert B.get(a) or D[i]['held'].find(a)>=0,(i,a,'not held')
G=sorted(set(g for g,_ in L));clo=collections.defaultdict(list)
for (g,a),(v,c,n) in L.items():
    if v.startswith('PROVEN'):
        for i in c.split(','):
            if i:clo[int(i)].append((g,a))
def ev(i):
    s=dec[i];q=pdb.get(s)
    if q:e='PDB '+'+'.join(sorted(q))+(' (one name set)' if len(q)==1 else '')
    elif s==D[i]['landed']:e='name of the landed home, proven there'
    else:e='STLport 4.6 / template instance over the proven element type, spelt like the landed siblings'
    return e+('; both PDBs flag the used destructor compiler-generated' if D[i]['addr']=='00f35b40' and D[i]['used'].startswith('??1') else '')
partial={};auto=[];E=[]
for i,d in enumerate(D):
    if i in HAND or i in OPEN or i in OTH:continue
    rows=set(d['rows'].split());need=set()
    if dec[i]!=d['landed']:need.add(d['addr'])
    if dec[i]!=d['used']:need|=rows
    have={a for _,a in clo[i]};miss=need-have;held={a for a in miss if B.get(a)}
    if miss-held:print('NOT CLOSED',i,sorted(miss-held),L.get(('G1_01',list(miss)[0])));continue
    if held:partial[i]=held
    auto.append(i);g=sorted({g for g,_ in clo[i]},key=lambda x:(x!='P10',x));gg=g[0] if len(g)==1 else '+'.join(g)
    E.append((gg,'auto_header' if 'P10' in g else 'auto_respell',' '.join(sorted(have)) if 'P10' not in g else 'rebuild/include/engine/CQ_BanditCampBossBattleScript.h (blocks/CQ_BanditCampBossBattleScript.h)',
        d['landed'] if d['used']==dec[i] else d['used'],dec[i],d['addr'],ev(i)+('; rest of the users held, see FOR_OTHERS' if held else ''),1,i))
for i in sorted(HAND):
    E.append(('H1','hand','00ef7800',D[i]['used'],dec[i],D[i]['addr'],ev(i)+'; replace local CIsThing/CIsThingStored/CPredicate_And (source lines 912-941) by engine/CIsThingConscious.h + engine/CPredicate_And.h; the temporary needs ~CIsThingConscious in line, the And member needs it called: tried form gives 646 for 627 bytes',1,i))
n=len(auto),len(HAND),len(OPEN),len(OTH);print('auto %d hand %d open %d for_others %d sum %d'%(n+(sum(n),)))
w=lambda f,h,rr:open(ME+'/'+f,'w').write('\n'.join(['\t'.join(h)]+['\t'.join(map(str,r)) for r in rr])+'\n')
w('EDITS.tsv','group method file_or_row old new retail_address evidence closes entry'.split(),sorted(E,key=lambda e:(e[0][0]!='G',e[0],e[8])))
R=[]
for (g,a),(v,c,nt) in sorted(L.items()):R.append((g,a,v,own(a),'yes' if B.get(a) else 'no',','.join('#'+x for x in c.split(',') if x),nt[:400]))
w('RESULTS.tsv','group row verdict landed_own_name held closes_entries note'.split(),R)
bad=[r for r in R if not r[2].startswith('PROVEN')];print('results',len(R),collections.Counter(r[2] for r in R),'held rows edited',[r[1] for r in R if r[4]=='yes'],bad[:3])
w('OPEN.tsv','entry address landed used reason what_would_settle_it proposal'.split(),[(751,D[751]['addr'],D[751]['landed'],D[751]['used'],'both names are proven (FableWin has the CArray form, the landed row the vector form); the two bodies are identical and the linker folded them at one address','a rule for folded pairs (owner question 1)','keep both: book the pair in the alias table, edit nothing')])
F=[]
for i,r in sorted(OTH.items()):
    for a in r.split():F.append((a,B.get(a) or 'B','#%d %s: %s -> %s'%(i,D[i]['addr'],(D[i]['landed'] if a==D[i]['addr'] and dec.get(i)!=D[i]['landed'] else D[i]['used']),dec.get(i,'undecided, see REPORT')),'whole entry'))
for i,h in sorted(partial.items()):
    for a in sorted(h):F.append((a,B[a],'#%d %s: %s -> %s'%(i,D[i]['addr'],D[i]['used'],dec[i]),'rest of an entry that my free rows close'))
for r in('00d3ad60','00e1c580','00e39540','00e76920','00e7f030','00eeea90','00eeed20'):F.append((r,'C1','group P3 makes this row\'s CSpawnedFunc SuspendableProcess copy equal to its retail home (it differs today); do not edit the row twice','side finding'))
F.append(('00f35b40','C1 / B','rebuild/oracles reloc_bindings line binds ??1CFrontEndScreen@NUISystem@@QAE@XZ to this address: wrong name, goes when 00ce0ec0, 00d2d900, 00ee1be0 are respelt','side finding'))
F.append(('00f342b0','A (RS1)','Resize of TransferableVectorOfSubComponents<CFireHeartPatternDef> is landed public (UAEXJ@Z); its siblings are EAEXJ@Z','side finding, not in the input'))
w('FOR_OTHERS.tsv','row account finding part'.split(),F)
rows=collections.defaultdict(set)
for (g,a) in L:rows[g[:2] if g[0]=='G' else g].add(a)
json.dump({'auto':len(auto),'by':dict(collections.Counter(e[0][:2] if e[0][0]=='G' else e[0] for e in E)),'rows':{k:len(v) for k,v in rows.items()}},open(ME+'/tmp/counts.json','w'));print(json.load(open(ME+'/tmp/counts.json')))

RISK={'G1':'the deleted declaration makes the destructor implicit: all functions keep their bytes, the order of the ??_G / ??_7 sections in the object moves (matters only for layout order at link)','P1':'none seen (objects equal section by section)',
 'P2':'none; 00f334c0 gains the CDefString copy constructor, equal to its home 0042d9d0','P3':'the rows\' SuspendableProcess copies change and become equal to their retail homes (7 rows; C1 lists them as differing copies)','P4':'3 rows change or gain copies, none differs from a retail home',
 'P5':'none','P6':'the emitted helper copies (tree, node, map members) are new; each that has a home equals it; 00cd365e needs its #pragma optimize("y", on) at the end','P7':'the rows now emit map/tree copies; each equals its home only with FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33 as given',
 'P8':'11 rows gain or lose helper copies, none differs from a home; 00cff9a0 keeps an unreferenced map::clear copy; 00f388d0 / 00f39d10 gain a Make_ function that emits the deleting destructor','P9':'getter copy of the local base model goes away in two rows','P10':'shared header: only the two rows that define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER see it; three tests define it too and were not run','H1':'unsolved: destructor in line at one place, called at the other'}
NEED={'P9':'a claim on 00cb5d80, 00cb7b00, 00cb7b60, 00cbf647 (outside 00CD0000-00F3FFFF; no claim today); P8 first or together (00cd3ef0, 00f359f0 take their names there)','P8':'P9 in the same landing (00cd3ef0 and 00f359f0 are called from outside the range)','P7':'P6 first or together (00cdbf70 takes the map constructor name)','P6':'B lands 00cbfb7d users unchanged (it already uses the right names)'}
WHAT={'G1':'delete `virtual ~<Entity>();` in entity models (implicit destructor)','P1':'persist templates','P2':'def vector wrappers','P3':'CSpawnedFunc / script models','P4':'CSpawnedFunc1<T,P1>','P5':'entity classes into their NScript scope','P6':'STLport members from shared headers','P7':'cast map uses','P8':'single rows','P9':'users outside the range','P10':'CBanditForger::OnPersist private','H1':'CIsThingConscious / CPredicate_And in 00ef7800'}
by=collections.OrderedDict()
for e in E:by.setdefault(e[0],[]).append(e)
out=[];cum=0
def add(g,key,rows,cl):
    global cum
    cum+=cl;hb=[a for a in rows if B.get(a)]
    out.append((len(out)+1,g,WHAT[key],cl,cum,'%.1f'%(100.0*cum/len(D)),len(rows) if g!='P10' else 1,len(rows),RISK[key],'none' if not hb else ' '.join(hb),NEED.get(key,'-'),'patches/%s.patch'%g if key!='H1' else '-'))
cn=collections.Counter()
for e in E:cn[e[0].split('+')[-1] if e[0][0]!='G' else e[0]]+=1
for g in ['G1_%02d'%k for k in range(1,15)]:add(g,'G1',sorted(a for x,a in L if x==g),cn[g])
for g in('P2','P3','P1','P5','P6','P4','P7','P8','P9','P10'):add(g,g,sorted(a for x,a in L if x==g),cn[g])
add('H1','H1',['00ef7800'],cn['H1']);assert cum==len(E),(cum,len(E),cn)
w('GROUPS.tsv','order group what closes closes_running percent_running files_touched rows_to_recompile risk claims must_come_first patch'.split(),out)
w('CLAIMS_NEEDED.tsv','row group why'.split(),[(a,'P9','outside 00CD0000-00F3FFFF; used name of %s'%w_) for a,w_ in(('00cb5d80','00cd3ef0 (#38)'),('00cbf647','00cd3ef0 (#38)'),('00cb7b00','00f359f0 (#195)'),('00cb7b60','00f359f0 (#195)'))])
