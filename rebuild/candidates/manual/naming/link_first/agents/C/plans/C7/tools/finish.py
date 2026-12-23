"""finish.py: hand-back files from entries / results / facts: EDITS.tsv GROUPS.tsv OPEN.tsv FOR_OTHERS.tsv ROWS.tsv blocks/rows/<addr>.patch blocks/headers.patch"""
import sys,glob,shutil,difflib,pickle; sys.path[:0]=['.','pylib']
from base import *; import entries as EN, run, bplan as BP
R=EN.R; FX=EN.FX; D=EN.D
O=EN.state(); BASE={r['addr']:r['basis'] for r in D.values()}
EXTRA=[a for a in D if a not in {o['home'] for o in O}]
os.makedirs(ME+'/blocks/rows',exist_ok=True); os.makedirs(ME+'/blocks/rows_header_stop',exist_ok=True); [os.remove(f) for f in glob.glob(ME+'/blocks/rows/*')+glob.glob(ME+'/blocks/rows_header_stop/*')]
SDD={r['home']:r for r in tsv(ME+'/data/sdd.tsv')} if os.path.exists(ME+'/data/sdd.tsv') else {}
inC=lambda a: 0x980000<=int(a,16)<0xC00000 or 0xCD0000<=int(a,16)<0xF40000
def rel(a): return 'rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/')
def grp(h,P):
    if h in run.fam.F or 'swap@' in P or h in EXTRA: return 'SORT_FAMILIES'
    if h in('00a01b10','00a01b50','00a01b90','00a01c10'): return 'INTELLIGENT_POINTER'
    if h=='009fc550': return 'CRESOURCE_DTOR'
    if h in('009e7f00','009e7f90','009e8110'): return 'PERSIST_TRANSFEROUT'
    if P.startswith('??_G'): return 'DELETING_DTORS'
    if '@std@@' in P and re.search(r'\?\$(vector|list|_List_base|_Rb_tree|map)@|^\?\?\$_',P): return 'STL_CONTAINERS'
    return 'SELF_NAMES' if D[h]['side'] in('SELF','THIRD') else 'USE_NAMES'
# proven rows
PR={}
for a,r in R.items():
    if r['verdict'].startswith('PROVEN') and os.path.exists(ME+'/proven/%s.cpp'%a): PR[a]=r['verdict']
for a,r in SDD.items():
    if r['verdict']=='PROVEN': PR[a]='PROVEN'
wrote={}
for a in PR:
    old=open(path(ent[a]['Source']),encoding='latin1',newline='').read(); crlf='\r\n' in old
    new=open(ME+'/proven/%s.cpp'%a,encoding='latin1',newline='').read().replace('\r\n','\n')
    d=D.get(a)
    if d and d['side'] in('SELF','THIRD','FAM') and (a in SDD or any(t.startswith('self:%s:'%a) for t in R[a]['tasks'].split()) and '%s: '%a not in R[a]['note']):
        new=re.sub(r'^(\s*// Leaf:)[^\n]*',lambda m:m[1]+' '+d['P'],new,count=1,flags=re.M)
    o=old.replace('\r\n','\n')
    if o==new: continue
    import subprocess
    ol=old.splitlines(True) if '\f' not in old and '\v' not in old and '\x85' not in old else re.findall(r'[^\n]*\n|[^\n]+$',old); e='\r\n' if 2*sum(l.endswith('\r\n') for l in ol)>len(ol) else '\n'
    on=[l.rstrip('\r\n') for l in ol]; nn=new.split('\n'); tail=nn.pop() if nn else ''
    if tail: nn.append(tail)
    raw=[]
    for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,on,nn,autojunk=False).get_opcodes():
        raw+=ol[i1:i2] if tg=='equal' else [l+e for l in nn[j1:j2]]
    raw=''.join(raw)
    if tail and raw.endswith(e) and not old.endswith('\n'): raw=raw[:-len(e)]
    p1,p2=ME+'/tmp/a.txt',ME+'/tmp/b.txt'; open(p1,'w',encoding='latin1',newline='').write(old); open(p2,'w',encoding='latin1',newline='').write(raw)
    body=subprocess.run(['diff','-U2','--label','a/'+rel(a),'--label','b/'+rel(a),p1,p2],capture_output=True).stdout.decode('latin1')
    if a in EN.STOP: open(ME+'/blocks/rows_header_stop/%s.patch'%a,'w',encoding='latin1',newline='').write(body); PR[a]='PROVEN, header stop'; continue
    open(ME+'/blocks/rows/%s.patch'%a,'w',encoding='latin1',newline='').write(body); wrote[a]=1
# headers: the opt-ins whose macro a proven row defines
used=set()
for a in list(wrote)+[x for x in EN.STOP if os.path.exists(ME+'/blocks/rows_header_stop/%s.patch'%x)]: used|=set(re.findall(r'^\+#define (FABLE_RETAIL_\w+_HPORT_\w+)',open(ME+'/blocks/%s/%s.patch'%('rows' if a in wrote else 'rows_header_stop',a),encoding='latin1').read(),re.M))
hp='';HM=collections.defaultdict(set)
for h in sorted({l.split('\t')[0] for l in open(ME+'/data/optins.tsv') if l.startswith('rebuild/include')}):
    old=open(W+'/'+h,encoding='latin1',newline='').read(); new=open(ME+'/ov/'+h,encoding='latin1',newline='').read(); crlf='\r\n' in old
    new=new.replace('\r\n','\n'); o=old.replace('\r\n','\n')
    for m in set(re.findall(r'#ifdef (FABLE_RETAIL_\w+_HPORT_\w+)\n',new)):
        if m not in used and '#ifdef %s\n'%m not in o: new=re.sub(r'#ifdef %s\n.*?#endif\n?'%m,'',new,flags=re.S)
        elif m in used: HM[m].add(h)
    if new!=o: hp+=''.join(l+('\n' if l.startswith(('---','+++','@@')) else '\r\n' if crlf else '\n') for l in difflib.unified_diff(o.split('\n'),new.split('\n'),'a/'+h,'b/'+h,lineterm='',n=3))
open(ME+'/blocks/headers.patch','w',encoding='latin1',newline='').write(hp)
miss=[m for m in used if m not in HM and not any('#ifdef %s'%m in open(f,encoding='latin1').read() for f in glob.glob(W+'/rebuild/include/engine/*.h') if m.split('_HPORT')[0].split('_')[-1].lower() in f.lower())]
print('macros without a header block:',miss)
# --- per entry
E=open(ME+'/EDITS.tsv','w'); E.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\n')
FO=open(ME+'/FOR_OTHERS.tsv','w'); FO.write('row\taccount\thome\told\tnew\tfinding\n')
OP=open(ME+'/OPEN.tsv','w'); OP.write('home\tname_used\tlanded_or_standing\treason\twhat_settles_it\n')
cnt=collections.Counter(); G=collections.defaultdict(lambda: dict(closes=0,rows=set(),hand=0,other=0,open=0,homes=set()))
seen=set(); c1=lambda s: s.replace('\t',' ').replace('\n',' ')
for o in O:
    h,U,P=o['home'],o['U'],o['P']; g=grp(h,P); st=o['state']; ev=c1(BASE[h]); G[g]['homes'].add(h)
    selfch=o['side'] in('SELF','THIRD','FAM') and FX.get(h) and FX[h][0]!=P
    rows=o['rows'].split()
    if st in('hand','auto') and selfch and h in SDD and SDD[h]['verdict']=='PROVEN':
        pass
    if st=='nocall': E.write('\t'.join([g,'none',h,U,P,h,'no call or slot of the listed rows ('+(o['copy'] or 'none')+') uses the name for the row\'s own function: unreferenced copy or data; nothing to edit; '+ev,'1'])+'\n'); cnt['auto']+=1; G[g]['closes']+=1; G[g]['none']=G[g].get('none',0)+1; continue
    if st=='for_others':
        hs=[x for x in ([h] if claim(h) and (selfch or o['side']=='BPLAN') else [])+[u for u in o['held'].split() if U!=P]] or [h]
        for x in dict.fromkeys(hs):
            fr=[u for u in o['real'].split() if u in wrote]
            FO.write('\t'.join([x,claim(x) or 'B',h,U,P,c1(o['why'])+'; '+ev+(' ; plan '+BP.SRC[x] if x in BP.SRC else '')+(' ; recipe: explicit instantiation from stlport/fable_containers.h, proven against retail (tools/famgen.py one %s)'%x if x in run.fam.F else '')+(' ; unheld users proven in blocks/rows: '+' '.join(fr) if fr and U!=P else '')])+'\n')
        cnt['for_others']+=1; G[g]['other']+=1; continue
    if st=='open': OP.write('\t'.join([h,U,P,c1(o['why']),''])+'\n'); cnt['open']+=1; G[g]['open']+=1; continue
    first=True; LN=[]
    for x in ([h] if selfch else [])+[r for r in rows if r!=h]:
        old=FX[h][0] if x==h else next((s for s,t in FX[x][1].items() if int(h,16) in t and s!=P),U) if FX.get(x) else U
        okr=EN.okrow(x,h) or (x in SDD and SDD[x]['verdict']=='PROVEN')
        if okr and x not in wrote: okr=False
        m='auto_respell' if okr else 'hand'; n1='1' if first else '0'
        w=('PROVEN: blocks/rows/%s.patch; '%x if okr else 'by hand: '+c1(R.get(x,{}).get('note','not run'))[:260]+'; ')+ev
        key=(x,h,old,P)
        if key in seen and not first:
            if not okr: LN.append([g,m,x,old,P,h,'same edit as an earlier line; '+w,'0'])
            continue
        seen.add(key); LN.append([g,m,x,old,P,h,w,'0']); first=False; G[g]['rows'].add(x)
        if okr and any(mm in used for mm in re.findall(r'FABLE_RETAIL_\w+_HPORT_\w+',open(ME+'/blocks/rows/%s.patch'%x,encoding='latin1').read())): G[g].setdefault('hdr',set()).update(hh for mm in re.findall(r'FABLE_RETAIL_\w+_HPORT_\w+',open(ME+'/blocks/rows/%s.patch'%x,encoding='latin1').read()) for hh in HM.get(mm,()))
    if LN:      # the entry counts on one line: a by-hand line when anything is left to do by hand
        next((l for l in LN if l[1]=='hand' and st=='hand'),LN[0])[7]='1'
    for l in LN: E.write('\t'.join(l)+'\n')
    if not LN: print('entry without a line',h,U[:80],st)
    if st=='auto': cnt['auto']+=1; G[g]['closes']+=1
    else: cnt['hand']+=1; G[g]['hand']+=1
for a in EXTRA:
    for x in [a]+[k for k,v in FX.items() if v and any(int(a,16) in t for s,t in v[1].items() if s!=D[a]['P'])]:
        old=FX[a][0] if x==a else next(s for s,t in FX[x][1].items() if int(a,16) in t); okr=x in wrote and '%s: '%a not in R.get(x,{}).get('note','')
        E.write('\t'.join(['SORT_FAMILIES','auto_respell' if okr else 'hand',x,old,D[a]['P'],a,('PROVEN: blocks/rows/%s.patch; '%x if okr else 'by hand: '+c1(R.get(x,{}).get('note','not run'))[:200]+'; ')+BASE[a],'0'])+'\n'); G['SORT_FAMILIES']['rows'].add(x)
E.close();FO.close();OP.close()
RW=open(ME+'/ROWS.tsv','w'); RW.write('row\tverdict\tpatch\tin_C_range\tclaim\tself_and_uses\tedit\tnote\n')
for a in sorted(set(R)|set(SDD)):
    r=R.get(a,{}); v=PR.get(a) or r.get('verdict','')
    if v=='nothing to do' and a not in SDD: continue
    RW.write('\t'.join([a,v,'blocks/rows/%s.patch'%a if a in wrote else 'blocks/rows_header_stop/%s.patch'%a if a in EN.STOP else '','yes' if inC(a) else 'NO',claim(a) or '',r.get('tasks',''),(r.get('ops','') if a not in SDD or SDD[a]['verdict']!='PROVEN' else 'thin row: #include of the row '+SDD[a]['includes']+' ('+r.get('tasks','')[:0]+'lands with it)'),c1(r.get('note','') if a not in SDD else SDD[a]['note'])[:700]])+'\n')
RW.close()
RISK=dict(SORT_FAMILIES='low: own functions equal retail; whole row text replaced, tests must be rerun; land the family rows of one family together (callee names)',INTELLIGENT_POINTER='low per row; many callers outside C',CRESOURCE_DTOR='low; six rows of one form',PERSIST_TRANSFEROUT='low; 3 homes + users in one kit',DELETING_DTORS='medium: thin row includes the destructor row, which must land first; main holds the mass conversion',STL_CONTAINERS='low for the proven rows',SELF_NAMES='medium: self name changes need the row test and index renamed; opt-in header blocks',USE_NAMES='low')
order=sorted(G,key=lambda g:-G[g]['closes']/max(1,len([x for x in G[g]['rows'] if x in wrote])))
order=['SORT_FAMILIES']+[g for g in order if g!='SORT_FAMILIES']
GG=open(ME+'/GROUPS.tsv','w'); GG.write('order\tgroup\tcloses_proven\tcloses_by_hand\tfor_others\topen\trows_with_patch\trows_by_hand\theaders\trisk\tcomes_first\tcallers_outside_C_to_claim\thomes\n'); cum=0; curve=[]
FIRST=dict(DELETING_DTORS='the destructor rows (X_dtor -> ??1X) named in ROWS.tsv',SELF_NAMES='blocks/headers.patch',USE_NAMES='blocks/headers.patch',INTELLIGENT_POINTER='nothing; shares engine/CIntelligentPointer.h with C3\'s half: merge both lists')
allout=set()
for i,g in enumerate(order,1):
    v=G[g]; pr=sorted(x for x in v['rows'] if x in wrote); hd=sorted(x for x in v['rows'] if x not in wrote); out=[x for x in sorted(v['rows']) if not inC(x)]; allout|=set(out); cum+=v['closes']; curve.append((g,len(pr),cum))
    GG.write('\t'.join([str(i),g,str(v['closes']),str(v['hand']),str(v['other']),str(v['open']),str(len(pr)),str(len(hd)),' '.join(sorted(os.path.basename(z) for z in v.get('hdr',()))),RISK[g],FIRST.get(g,'nothing'),' '.join(out),' '.join(sorted(v['homes']))])+'\n')
GG.close()
print(cnt,sum(cnt.values())); print(curve); print('patches',len(wrote),'headers',len({x for v in HM.values() for x in v}),'outside C',len(allout),[a for a in allout if claim(a)])
