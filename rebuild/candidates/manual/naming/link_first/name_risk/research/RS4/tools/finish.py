"""finish.py: puts causes (report.py), proofs (work/proven_*.tsv, work/proven_header.tsv) and names (spell.py) together: PROVEN.tsv, EDITS.tsv, GROUPS.tsv, OPEN.tsv, FOR_B.tsv, TOP100.tsv, CAUSES.tsv.
Every copy of the input gets exactly one state; the sum is checked."""
import os,re,sys,pickle,collections as C
S=os.environ['S'];H=S+'/research/RS4/'; sys.path.insert(0,H+'tools'); import report as Q, spell as P
L=pickle.load(open(H+'work/final.pkl','rb')); inC=Q.inC; Bl=Q.Bl
def rd(p): 
    p=H+'work/'+p; return [l.rstrip('\n').split('\t') for l in open(p)][1:] if os.path.exists(p) else []
_m={}
for w in rd('proven_home.tsv')+rd('proven_copies.tsv'): _m[(w[0],w[2])]=w                  # the last run of a pair counts (rows with several edits: all together)
HM=[w for w in _m.values() if w[1].startswith('auto_home')]; CP=[w for w in _m.values() if not w[1].startswith('auto_home')]; HD=rd('proven_header.tsv')
ph={(w[0],w[2]):w for w in HM+CP if w[1].startswith('auto_home')}; pc={(w[0],w[2]):w for w in CP if not w[1].startswith('auto_home')}; hd={w[0]:w for w in HD}
OUT={}; f=lambda n:open(H+n,'w'); path=lambda a: os.path.relpath(Q.src[a],Q.SNP) if a in Q.src else a
stale=lambda a: a in Q.ch
with f('PROVEN.tsv') as o:
    o.write('row\tmethod\tfunction\tverdict\tcompiled\town_function_against_retail\tcopy\tremark\n')
    for w in sorted(HM+CP): o.write('\t'.join(w)+'\n')
    for w in HD: o.write('\t'.join((w[0],'auto_header engine/CSpawnedFuncBase.h',Q.SPAWN,w[1],w[2],w[3],w[4]+' copies equal their row now',w[5]))+'\n')
E=[]; note=lambda a: (' STALE: the row changed after 83b8c40e2a, run batch.py again.' if stale(a) else '')+(' claim: '+Q.claim(a) if Q.claim(a) else '')
# spelling: (file, wrong name, right name) -> copies
sp=C.defaultdict(list); spo=[]
def spelling(d):
    a,b=P.D[d['n']][P.home[d['n']]][1],P.D[d['n']][d['ob']][1]; r=[]
    for x,y in zip(a,b):
        if x==y: continue
        x,y=re.sub(r'\+[0-9a-f]+$','',x[2]),re.sub(r'\+[0-9a-f]+$','',y[2]); ax,ay=P.addr.get(x),P.addr.get(y)
        if ax and not ay: r.append((d['ob'],y,x,min(ax)))
        elif ay and not ax: r.append((d['home'],x,y,min(ay)))
        else: return None
    return r
state={}
usedbad=C.defaultdict(C.Counter)                     # per function: weak copies that differ and that their own object uses (EXTRA_RULES S2_SELFIX-5), or that do not provably behave the same (Unused copies, owner 2026-12-23, point c)
for d in L:
    if d['sel']==2 and (d['reach']!='none' or d['beh']!='same'): usedbad[d['n']][d['beh']]+=1
for d in L:
    k=(d['n'],d['ob']); m=d['method']; o=d['ob']; t='row' if d['used'] else 'none'
    if m=='auto_home':
        w=ph.get((d['home'],d['n'])); s=('auto','HOME' if not usedbad[d['n']] else 'HOME_SAME' if set(usedbad[d['n']])=={'same'} else 'HOME_DIFF') if w and w[3]=='PASS' else ('hand','HOME_HAND')
    elif m=='auto_header': s=('auto','CSPAWN') if hd and hd.get(o,['','PASS'])[1] in('PASS','UNCHANGED') else ('hand','CSPAWN_HAND')
    elif m in('auto_declare','auto_define','auto_nodtor'):
        w=pc.get((o,d['n'])); s=('auto','COPY') if w and w[3]=='PASS' and 'TEST' not in w[1] else ('hand','COPY_HAND')
    elif m=='auto_respell':
        r=spelling(d); s=('hand','SPELL') if r and not any(inC(x[0]) or x[0] in Bl for x in r) else ('C','C') if r and any(inC(x[0]) for x in r) else ('B','B') if r else ('open','SPELL_OPEN')
        if s[0]=='hand': [sp[x].append(d) for x in r]
        if s[0]=='open': spo.append(d)
    elif m=='leave': s=('no edit','ORDER')
    elif m=='for_c': s=('C','C')
    elif m=='for_b': s=('B','B')
    elif m=='hand': s=('hand','COPY_HAND')
    else: s=('open','UNDECIDED')
    if s[0]=='hand' and s[1]=='COPY_HAND' and d['beh']=='not decided': s=('open','UNDECIDED')
    # a weak differing copy that nothing in its own object calls, or whose row needs the body in sight: the order of the objects decides (question 1)
    state[k]=s; d['state']=s
def cure(d):
    w=pc.get((d['ob'],d['n'])); why=(' Tried: '+w[7].strip()+' '+w[5]) if w else ''; clash=1 in(d['sel'],d['hsel'])
    if d['sel']==1 or (d['hsel']==1 and d['sel']==1): t='strong second definition of a landed function (LNK2005): '+('replace the body by the shared header or a declaration' if d['cs']!='none' else 'the definition comes from a macro or an #include; make it a declaration')
    elif d['cs']=='row': t="give the row the shared class/body of the landed row instead of its own text ("+d['cf']+')'
    elif d['cs']=='hdr': t='correct the shared text '+d['cf']+' (or its opt-in) so that it compiles to the landed row, then recompile every row that includes it'
    else: t='made by the compiler from a member or base of a row-local class: compare the class with the shared header'
    return (t+'.'+(' First difference: '+d['emu'][3] if d['beh']=='differs' else '')+why)[:600]
rows_=C.defaultdict(list)
for w in HM+CP:
    if w[3]=='PASS' and 'TEST' not in w[1]: rows_[w[0]].append(w)
cl=C.Counter((d['home'],d['n']) for d in L if d['state'][1] in('HOME','HOME_SAME','HOME_DIFF'))
for a,ws in sorted(rows_.items()):
    mix=' (this file holds all %d edits of the row)'%len(ws) if len(ws)>1 else ''
    for w in ws:
        if w[1].startswith('auto_home'): u=usedbad[w[2]]; g='HOME_EQUAL' if not cl[(a,w[2])] else 'HOME' if not u else 'HOME_SAME' if set(u)=={'same'} else 'HOME_DIFF'; c=cl[(a,w[2])]; new='inline + helper: whole file in proven/%s.cpp'%a; old='strong definition'; ad=Q.addr[w[2]][0] if Q.addr[w[2]] else a
        else: g='COPY'; c=1; new=w[1]+': whole file in proven/%s.cpp'%a; old='body or declaration in the row'; ad=(Q.addr[w[2]] or [''])[0]
        E.append((g,'auto_header' if 0 else 'auto_file',path(a),old+' of '+w[2],new,'0x'+ad.upper(),'compiled; own function = retail; copy: '+w[6]+mix+note(a),c))
n=sum(d['state']==('auto','CSPAWN') for d in L)
E.append(('CSPAWN','auto_header','rebuild/include/engine/CSpawnedFuncBase.h','(nothing)','blocks/CSpawnedFuncBase.h','0x00CDD4F0','every row that includes the header compiled: PROVEN.tsv',n))
for (a,old,new,ad),v in sorted(sp.items(),key=lambda t:-len(t[1])): E.append(('SPELL','hand',path(a),old,new,'0x'+ad.upper(),'landed name of the address (self.tsv); same bytes, so only the name inside changes; not compiled'+note(a),len(v)))
hh=C.defaultdict(list)
for d in L:
    if d['state'][1] in('COPY_HAND','CSPAWN_HAND'): hh[(d['n'],d['cf'] if d['cs']=='hdr' else d['ob'],d['cs'])].append(d)
for (n_,c,_),v in sorted(hh.items(),key=lambda t:-len(t[1])):
    d=v[0]; E.append(('COPY_HAND','hand',('rebuild/include/'+d['cf']).replace('rebuild/include/src/','rebuild/src/') if d['cs']=='hdr' else path(d['ob']),n_,cure(d),'0x'+d['row_addr'].upper(),'rows: '+','.join(x['ob'] for x in v[:12])+note(d['ob']),len(v)))
hb=C.defaultdict(list); [hb[(d['home'],d['n'])].append(d) for d in L if d['state'][1]=='HOME_HAND']
for (h,n_),v in hb.items(): w=ph.get((h,n_)); E.append(('HOME_HAND','hand',path(h),n_,'landed row is a strong definition: make it inline with a helper by hand. Tried: '+(w[7] if w else 'nothing'),'0x'+v[0]['row_addr'].upper(),note(h),len(v)))
for w in HM:
    if w[3]!='PASS' and (w[0],w[2]) not in hb: E.append(('HOME_HAND','hand',path(w[0]),w[2],'same; only equal copies clash. Tried: '+w[7],'0x'+w[0].upper(),note(w[0]),0))
O_=['HOME','COPY','CSPAWN','HOME_EQUAL','HOME_SAME','HOME_DIFF','SPELL','COPY_HAND','HOME_HAND']; E.sort(key=lambda e:(O_.index(e[0]),-e[7]))
one=lambda x: str(x).replace('\t',' ').replace('\n',' ')
with f('EDITS.tsv') as o:
    o.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\n'); o.writelines('\t'.join(map(one,e))+'\n' for e in E)
X=C.Counter(d['state'] for d in L)
with f('OPEN.tsv') as o:
    o.write('kind\tfunction\tretail_address\tcopies\trows\treason\twhat_settles_it\n')
    nc=lambda s: sum(d['state'][1]==s for d in L); ne=lambda g: sum(e[0]==g for e in E)
    o.write('QUESTION 1 (owner)\t-\t-\t%d\t-\tMay a pick-any copy with other bytes that behaves like retail (emulator, or same text) stay as it is, if the landed row is first in link order? (link.exe keeps the first definition: proved with 3 pairs in both orders)\tProposal: yes. lists/link_order.txt puts every landed row first except 8 ring cases; tools/firstwins.py checks it before each link.\n'%(nc('ORDER')))
    o.write('QUESTION 2 (owner)\t-\t-\t%d\t-\tMay a strong landed row become pick-any while a USED copy with other bytes, same behaviour, is left (EXTRA_RULES S2_SELFIX-5 says no; Unused copies 2026-12-23 covers only unused ones)?\tProposal: yes with the landed row first (HOME_SAME, %d proven files); no where the copy behaves differently or is not decided (HOME_DIFF, %d files wait until those copies are cured).\n'%(nc('HOME_SAME'),ne('HOME_SAME'),ne('HOME_DIFF')))
    g=C.defaultdict(list); [g[(d['n'],d['emu'][0])].append(d) for d in L if d['state'][0]=='open']
    for (n_,e),v in sorted(g.items(),key=lambda t:-len(t[1])):
        d=v[0]; o.write('\t'.join(map(one,(d['state'][1],n_,'0x'+d['row_addr'].upper(),len(v),','.join(x['ob'] for x in v[:12]),('names inside have no landed row on either side' if d['state'][1]=='SPELL_OPEN' else 'behaviour not decided: '+d['emu'][0]+', '+str(d['emu'][1])+' runs, blocks '+str(d['emu'][2])+'; '+d['emu'][3][:150]),('land or name the callee' if d['state'][1]=='SPELL_OPEN' else 'landed row first in link order settles it at run time; in the source: read both texts side by side ('+d['cf']+')'))))+'\n')
with f('FOR_B.tsv') as o:
    o.write('row\tfunction\tretail_address\tbehaviour\tfinding\n')
    for d in L:
        if d['state'][0]=='B': o.write('\t'.join(map(one,(d['ob'] if d['ob'] in Bl else d['home'],d['n'],'0x'+d['row_addr'].upper(),d['beh'],d['cause']+('; LNK2005' if 1 in(d['sel'],d['hsel']) else '')+('; copy in '+d['ob'] if d['ob'] not in Bl else '')+'; '+d['emu'][3][:120])))+'\n')
with f('TOP100.tsv') as o:
    o.write('function\tretail_address\tcopies\tsame\tdiffers\tnot_decided\tdouble_definition\tstate\tmain_cause\n'); g=C.defaultdict(list); [g[d['n']].append(d) for d in L]; T=sorted(g.items(),key=lambda t:-len(t[1]))
    for n_,v in T[:100]: b=C.Counter(d['beh'] for d in v); o.write('\t'.join(map(one,(Q.U.get(n_,n_),'0x'+v[0]['row_addr'].upper(),len(v),b['same'],b['differs'],b['not decided'],sum(1 in(d['sel'],d['hsel']) for d in v),' '.join('%s:%d'%(k[1],c) for k,c in C.Counter(d['state'] for d in v).most_common()),C.Counter(d['cause'] for d in v).most_common(1)[0][0])))+'\n')
    print('top 100 hold',sum(len(v) for _,v in T[:100]),'of',len(L))
CU=[('flags or pragmas: same text','leave; no naming fault. Same behaviour. (Only where the inline function is DEFINED does a pragma count: moving the pragma below the include cured 3 of 6, never for templates)'),
('incomplete class','#define '+Q.DEC+' before the first include (define:<macro>)'),
('spelling','respell the call to the name of the landed row at that address (SPELL lines; which side is wrong: tools/spell.py)'),
('inlining','the "same" ones: leave. The "differs" ones: the class text differs: a ??_G whose local class declares a destructor that the landed class lacks: auto_nodtor (1,100 copies, nearly all C); else take the shared class. Landed row first in link order covers what is left'),
('same text, other code around it','leave if the same behaviour'),
("other text or layout; the row's local","include the shared header; if only the destructor is too much: auto_nodtor; if nobody needs the body in sight: auto_declare (rare: the own function changes in most rows)"),
('other text or layout; two row-local','the same; both rows should take one shared class'),
('other text or layout; the landed row has a model','put the landed row\'s text into the shared header, recompile its users with prove_header.py'),
('other text or layout; both from shared','two opt-ins of one header: same behaviour in most cases, leave; else one text'),
('other text or layout','compare the member and base lists of the two classes')]
with f('CAUSES.tsv') as o:
    o.write('cause\tcopies\tsame\tdiffers\tnot_decided\tin_C_ranges\tdouble_definition\tgeneral_cure\n'); g=C.defaultdict(list); [g[d['cause'].replace('; other optimisation too','')].append(d) for d in L]
    for c,v in sorted(g.items(),key=lambda t:-len(t[1])): b=C.Counter(d['beh'] for d in v); o.write('\t'.join(map(str,(c,len(v),b['same'],b['differs'],b['not decided'],sum(inC(d['ob']) for d in v),sum(1 in(d['sel'],d['hsel']) for d in v),next(q for k,q in CU if c.startswith(k)))))+'\n')
    v=[d for d in L if d['sel']==2 and d['hsel']==1]; o.write('strong landed row, weak copy (LNK2005)\t%d\t%s\t%d\t%d\tauto_home: the landed row becomes inline with a helper; 890 of 900 rows tried keep their bytes\n'%(len(v),'\t'.join(str(sum(d['beh']==b for d in v)) for b in('same','differs','not decided')),sum(inC(d['ob']) for d in v),len(v)))
GR=C.defaultdict(lambda:[0,set(),0,set()])
for e in E:
    g=GR[e[0]]; g[0]+=e[7]; g[1].add(e[2]); a=re.search(r'_([0-9a-f]{8})\.cpp',e[2])
    if a and Q.claim(a[1]): g[3].add(Q.claim(a[1])+':'+a[1])
    if a and stale(a[1]): g[2]+=1
RK={'CSPAWN':('0','none in own functions: all includers compiled','agree with C: the header reaches mostly C rows'),'HOME':('0','none: every row compiled, own function = retail. The differing copies are used by nothing in their own object and behave the same; owner rule Unused copies (c) shown in COPIES_CAUSES.tsv, (e) removal still to be tried per copy','link order (lists/link_order.txt)'),
'HOME_SAME':('0','none in the row. Used copies with other bytes, same behaviour in the emulator, stay behind: rule S2_SELFIX-5 forbids the landing today','owner question 1'),'HOME_DIFF':('0','the edit would turn a loud LNK2005 into a silent choice of a copy that behaves differently, or may; only with the landed row first in link order','owner question 1, or first the differing copies'),'COPY':('0','none: compiled','-'),
'SPELL':('all','low: only a name in a call or data reference; not compiled','names of the RS groups that own the address'),'HOME_EQUAL':('0','none: every row compiled; closes no line of the input, ends 1 or more LNK2005 with an equal copy','with HOME'),'COPY_HAND':('all','high: class or header text changes; shared headers reach many rows','after COPY; decide question 1 first'),'HOME_HAND':('all','medium','with HOME')}
with f('GROUPS.tsv') as o:
    o.write('order\tgroup\tcloses\tedits\tfiles_touched\trows_to_recompile\trows_changed_since_the_snapshot\trisk\topen_claims\tcomes_after\n')
    for i,g in enumerate(O_): v=GR[g]; o.write('\t'.join(map(str,(i+1,g,v[0],sum(e[0]==g for e in E),len(v[1]),RK[g][0]+(' (proven; landing gate only)' if RK[g][0]=='0' else ''),v[2],RK[g][1],' '.join(sorted(v[3])[:15])+(' ... %d'%len(v[3]) if len(v[3])>15 else ''),RK[g][2])))+'\n')
print('states',X.most_common(),sum(X.values())); print('edit lines',C.Counter((e[0],e[1]) for e in E)); print('stale',{k:v[2] for k,v in GR.items()})
n=0; t=sum(e[7] for e in E); q=0
for i,e in enumerate(sorted(E,key=lambda e:-e[7])):
    n+=e[7]
    if i+1 in(1,10,50,100,200,500): print('first %d edits close %d = %.0f %%'%(i+1,n,100*n/t))
print('total closed by edits',t); print({b:C.Counter(d['beh'] for d in L if d['state']==s) for s,b in((('hand','COPY_HAND'),'COPY_HAND'),(('auto','HOME'),'HOME'),(('auto','HOME_SAME'),'HOME_SAME'),(('auto','HOME_DIFF'),'HOME_DIFF'),(('auto','COPY'),'COPY'),(('C','C'),'C'),(('B','B'),'B'))})
