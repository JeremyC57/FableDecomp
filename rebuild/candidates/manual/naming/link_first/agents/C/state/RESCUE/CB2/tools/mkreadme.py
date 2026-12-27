"""mkreadme.py KIT CMPDIR ROWFILE PROSE.py : README of a copy kit from cmpcopies / idcheck results. PROSE defines title, intro, why, notchecked, qsub, body, extra"""
import os,re,sys,csv,collections,subprocess
sys.argv,av=[sys.argv[0],sys.argv[2],sys.argv[3]],sys.argv
L=os.environ['L'];W=os.environ['W']
src=open(L+'/tools/facts.py').read().split("if __name__=='__main__':")[0]; exec(src)
sys.path.insert(0,L+'/tools'); import cmpcopies as CM
KIT,PR=av[1],av[4]; P=dict(); exec(open(PR).read(),P)
X=lambda x:'0x'+x.upper(); FE=os.environ['PL']+'/C6/EDITS.tsv'
CP_={}
for q in csv.reader(open(W+'/rebuild/candidates/manual/naming/link_first/name_risk/COPIES.tsv'),delimiter='\t',quoting=3): CP_[q[0]]=q
ident=collections.defaultdict(dict)
for q in csv.reader(open(O+'/ident.tsv'),delimiter='\t',quoting=3):
    if q[0]!='row': ident[q[0]][(q[1],q[2],q[3])]=q[4].startswith('IDENTICAL')or('selection' in q[4] and 'bytes' not in q[4] and 'relocs' not in q[4] and 'size' not in q[4])
plan=collections.defaultdict(list)
for q in csv.reader(open(FE),delimiter='\t',quoting=3):
    m=re.match(r'diffs/([0-9a-f]{8})\.diff',q[3])
    if m and m.group(1) in rows and (m.group(1),q[5][2:].lower()) not in P.get('nottaken',()): plan[m.group(1)].append(q)
D=collections.defaultdict(list);E=collections.defaultdict(list);VIA=[];IDLE=[];HL=collections.defaultdict(list);BAD=[];DIRECT=0;FOLLOW=[];sizes={}
def reach(a,sym):
    S_=CM.sect(O+'/%s.head.obj'%a); lead=lambda k:k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else str(k[2]))
    G=collections.defaultdict(set)
    for k,v in S_.items(): G[lead(k)]|={r[2] for r in v[4]}
    seen=set();todo=[R[a]['leaf']]
    from objeq_rename import N
    todo=[N(R[a]['leaf'])]
    while todo:
        s=todo.pop()
        if s in seen: continue
        seen.add(s); todo+=[t for t in G.get(s,())]
    return N(sym) in seen
def named(a,sym):   # does the new object still name it?
    from objeq_rename import N
    return any(r[2]==N(sym) for v in CM.sect(O+'/%s.new.obj'%a).values() for r in v[4])
for a in rows:
    for g in R[a]['gone']:
        if g['home']=='-': HL[a].append(U(g['sym'])); BAD+=[(a,g,'still named')] if named(a,g['sym']) else []; continue
        D[(g['home'],g['sym'])].append(a); h=g['home'].split(',')
        if set(h)&set(g['census']): DIRECT+=1; continue
        v=[x for x in g['via'] if set(x[1])&set(h) and any(ok for (c,s,hm),ok in ident[a].items() if hm==x[0])]
        if v: VIA.append((a,g,v[0][0])); continue
        if not reach(a,g['sym']): IDLE.append((a,g)); continue
        if not named(a,g['sym']): FOLLOW.append((a,g)); continue   # only copies that leave used it
        BAD.append((a,g))
    for k in('chg','new'):
        for g in R[a][k]:
            ok=[o for (c,s,hm),o in ident[a].items() if s==g['sym'] and hm in g['home'].split(',')]
            if not ok or not all(ok): BAD.append((a,g,'not identical'))
            E[(g['home'],g['sym'])].append(a+('+' if k=='new' else ''))
RS={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    q=l.split('\t',3)
    if len(q)>2: RS[q[0].lower()]=q[2]
def sz(sym,rs,h):
    v=sorted({g['size'].split('->')[0] for a in rs for k in('gone','chg') for g in R[a[:8]][k] if g['sym']==sym})
    return '%s / %s'%(' '.join(v) or '-',RS.get(h.split(',')[0],'?'))
def left(sym,done):
    q=CP_.get(sym)
    if not q: return 'not listed'
    n=int(q[2])+int(q[3]); rest=[x for x in q[5].split() if x not in rows]; d=len([a for a in done if a[-1]!='+'])
    if n<=8: return '%d; %s'%(n,'none left' if not rest else 'left: '+' '.join(X(x) for x in rest))
    return str(n)
out=[]; o=out.append
o('# %s: %s\n'%(KIT,P['title'])); o(P['intro'].strip()+'\n')
o('## 1. What changes, and why\n'); o(P['why'].strip()+'\n')
if D:
    o('**Copies that leave: %d.** The row now only declares the function. The last column gives the differing copies of the function in all landed objects as `name_risk/COPIES.tsv` counts them (made before this kit).\n'%sum(map(len,D.values())))
    o('| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |\n|---|---|---|---|---|')
    for (h,s),r in sorted(D.items()): o('| %s | %s | %s | %s | %s |'%(' '.join(X(x) for x in h.split(',')),U(s),' '.join(X(x) for x in r),sz(s,r,h),left(s,r)))
    o('')
if E:
    o('**Copies that become equal to the landed row: %d**%s.\n'%(sum(map(len,E.values())),' (+ marks a copy that the object did not have before)' if any(a[-1]=='+' for r in E.values() for a in r) else ''))
    o('| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |\n|---|---|---|---|---|')
    for (h,s),r in sorted(E.items()): o('| %s | %s | %s | %s | %s |'%(' '.join(X(x) for x in h.split(',')),U(s),' '.join(X(x[:8])+x[8:] for x in r),sz(s,r,h),left(s,r)))
    o('')
ng=collections.Counter((q[0],q[7]) for a in rows for q in plan[a]); tot=sum(ng.values())
o('**Plan entries.** Plan C6 (`agents/C/plans/C6/EDITS.tsv`): %d entries closed, %s. %s\n'%(tot,', '.join('%d %s'%(n,k[0].split(':',1)[1].replace('FABLE_RETAIL_','')) for k,n in sorted(ng.items())),P.get('plan','').strip()))
o('## 2. Evidence\n')
o('Every row was compiled at HEAD and with the kit, and the two objects were compared section by section. The function of the row itself is byte-equal in all %d rows (LEAFEQ.tsv); so is every other function that the tables here do not name.\n'%len(rows))
if D:
    o('**Copies that leave (rule R4b).** For %d of them the census of retail calls binds the call of the row itself to the landed row.'%DIRECT+(' %d are called one step further on: the row holds a copy of the caller, that copy is identical to its landed row, and the census of that landed row binds the call.'%len(VIA) if VIA else '')+(' %d were idle: the compiler emitted them, but nothing that the row\'s function reaches used them.'%len(IDLE) if IDLE else '')+(' %d were used only by copies in this table, which leave too.'%len(FOLLOW) if FOLLOW else '')+'\n')
    if VIA:
        o('| Row | Function that leaves | Caller, landed at | Its census gives |\n|---|---|---|---|')
        for a,g,v in VIA: o('| %s | %s | %s | %s |'%(X(a),U(g['sym']),X(v),' '.join(X(x) for x in g['home'].split(','))))
        o('')
    if FOLLOW: o('Used only by copies that leave: '+'; '.join('%s in %s'%(U(g['sym']),X(a)) for a,g in FOLLOW)+'.\n')
    if IDLE:
        o('Idle copies: '+'; '.join('%s in %s'%(U(s),' '.join(X(a) for a in r)) for s,r in sorted((lambda d:[d[g['sym']].append(a) for a,g in IDLE] and d)(collections.defaultdict(list)).items()))+'.\n')
if HL:
    o('**Helpers that leave with them.** Pick-any inline functions without a landed row, which only the copies above used'+(' (nothing in the new objects names them)' if 1 else '')+': '+'; '.join('%s: %s'%(X(a),', '.join(sorted(set(v)))) for a,v in sorted(HL.items()))+'.\n')
if E: o('**Copies that become equal.** Each was compared with the landed row\'s own object: same bytes, same relocations, same names behind them.\n')
if P.get('extra'): o(P['extra'].strip()+'\n')
o('## 3. Checks\n'); o(P['checks'].strip()+'\n')
o('**Not checked.** '+P['notchecked'].strip()+'\n')
o('## Landing\n'); o('- Queue subject: '+('' if P['qsub'].strip().startswith('land: ') else 'land: ')+P['qsub'].strip()); o('- Body: '+P['body'].strip())
open(os.environ['KITS']+'/'+KIT+'/README.md','w').write('\n'.join(out)+'\n')
print(KIT,'gone',sum(map(len,D.values())),'direct',DIRECT,'via',len(VIA),'idle',len(IDLE),'equal',sum(map(len,E.values())),'plan',tot,'BAD',len(BAD),'helpers',sum(map(len,HL.values())))
for b in BAD: print('BAD',b[0],b[1]['sym'],b[1]['home'],b[1]['users'][:200],b[1]['via'],b[2:])
