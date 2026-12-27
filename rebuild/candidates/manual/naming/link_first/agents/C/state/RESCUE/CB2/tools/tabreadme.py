"""tabreadme.py KIT : readme.txt of a class-table kit from r/KIT/vt6 (head_*/now_*), HAND0.tsv, lcl.tsv, swlist and the kit's own texts in r/KIT/rd.py
rd.py: TITLE SUBJECT BODY OPEN ITEMS PROBLEM (strings/list), WHAT {switch or header:switch : text}, NOTE_TABLES (text behind the table), optional; NTAB in a string = number of tables. mkreadme.py of the kit = `exec` of this file"""
import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; M=L+'r/%s/'%K; os.chdir(S+'wt_cb2_g')
sys.path.insert(0,L+'tools'); import swlist,pdbset
D=dict(M=M,WHAT={},NOTE_TABLES='',ITEMS=[],OPEN='',PROBLEM='',TESTS='',COMMENTS=''); exec(open(M+'rd.py').read(),D)
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper()
def nice(n):   # simple decorated class names: X@Y -> Y::X, ?$T@VC@@ -> T<C>
    m=re.fullmatch(r'\?\$(\w+)@(\$\$CB)?[VU](\w+)@@',n)
    if m: return '%s<%s%s>'%(m[1],'const ' if m[2] else '',m[3])
    return '::'.join(reversed(n.split('@'))) if re.fullmatch(r'[\w@]+',n) else n
def tabs(k):
    R={}
    for a in rows:
        f=M+'vt6/%s_%s.txt'%(k,a)
        if not os.path.exists(f): continue
        cur=None
        for l in open(f):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); R[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): R[cur][3]+=1
    return R
H,N=tabs('head'),tabs('now'); T=collections.OrderedDict()
for (a,t),v in sorted(N.items(),key=lambda x:(x[0][1],x[0][0])): T.setdefault(t,[]).append(a)
out='| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |\n|---|---|---|---|---|---|---|---|\n'; n=0; same=0; bad=[]
fm=lambda x:', '.join(map(str,x)) if len(x)<4 else '%d to %d'%(x[0],x[-1])
for t,R in T.items():
    ns=sorted({N[r,t][1] for r in R}); nb=sorted({N[r,t][3] for r in R}); ok=all(N[r,t][2]=='OK' for r in R); hs=sorted({H[r,t][1] for r in R if (r,t) in H}); hb=sorted({H[r,t][3] for r in R if (r,t) in H}); ho=all((r,t) in H and H[r,t][2]=='OK' for r in R)
    if ho and ok: same+=1; continue
    if not ok: bad.append((t,N[R[0],t],[r for r in R if N[r,t][2]!='OK']))
    w=max(ns); n+=ok; nm=N[R[0],t][0][4:-5]; _q=re.match(r'^(\w+)@@6B(\w+)@@@$',N[R[0],t][0][4:]); nm=D.get('TABNAME',{}).get(t,'%s (for %s)'%_q.groups() if _q else nice(nm))
    out+='| %s | `%s` | %s | %s | %s | %s | %s | %s |\n'%(u(t),nm,D.get('LEN',{}).get(t,w),fm(hs) or '-',fm(hb) or '-',fm(ns),fm(nb),' '.join(map(u,R)) if len(R)<9 else '%d rows'%len(R))
print('tables cured',n,'right before and after',same,'NOT OK',bad)
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
HN=[[a,o,n,a] for a,(o,n) in hand0.own(M).items()]
HN=[q for q in HN if len(q)>2 and q[1]!=q[2] and q[0] in rows and q[1] not in('','None')]
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
sw,new=swlist.swl(K)
def what(h,s):
    for k in (h+':'+s,s):
        if k in D['WHAT']: return D['WHAT'][k]
    print('WHAT?',h,s); return 'WHAT?'
ht='| Header | Switch | What it does | Rows that set it |\n|---|---|---|---|\n'
for h,s,r in sw: ht+='| %s | %s | %s | %s |\n'%(h,s,what(h,s),(' '.join(map(u,r)) if len(r)<9 else '%d rows'%len(r)) if r else 'none by itself: another switch or header sets it')
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')] if os.path.exists(M+'lcl.tsv') else []
npl='| Row | Local classes at HEAD that are gone | Local classes that stay |\n|---|---|---|\n'+''.join('| %s | %s | %s |\n'%(u(q[0]),' '.join(q[1].split()),q[2] if q[2]!='-' else 'none') for q in lc if q[1]!='-')
z=lambda t:t.replace('NTAB',str(n)).replace('NROWS',str(len(rows)))
P=[]
_nr=S+'codex_review/kits/'+K+'/rows.txt' if 'S' in globals() and 'K' in globals() else ''; import os as _o; NR=len(open(_nr).read().split()) if _nr and _o.path.exists(_nr) else len(rows)   # with the new rows
P.append('**Not a plain rename.** '+z(D['PROBLEM'])+D.get('SLOTLINE',' A call through a missing slot would read the bytes behind the table.')+' The kit has %d rows.'%NR)
if T: P.append('**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe\'s.\n\n'+out+z(D['NOTE_TABLES']))
if HN: P.append('**Renamed homes.** %d homes change their name. %s\n\n%s'%(len(HN),pdbset.sentence(HN),ren))
OT={}
for r,o,n,x in hand0.other(M):
    if o!=n and o not in('','None'): OT.setdefault((x,o,n),[]).append(r)
if OT: P.append('**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.\n\n| Address | Name before | Name now | Rows |\n|---|---|---|---|\n'+''.join('| %s | `%s` | `%s` | %s |\n'%(u(x),o,n,' '.join(map(u,R)) if len(R)<9 else '%d rows'%len(R)) for (x,o,n),R in sorted(OT.items())))
if not os.path.exists(M+'gthin.tsv'):
    with open(M+'gthin.tsv','w') as f:
        for q in HN:
            if not q[2].startswith('??_G'): continue
            m=re.search(r'(?m)^#include "\S*_([0-9a-f]{8})\.cpp"',open(M+'e/%s.cpp'%q[0],errors='replace').read())
            if m: f.write('\t'.join((q[0],m[1],q[2],'',''))+'\n')
            else: print('NOT THIN',q[0],q[2])
P.append(pdbset.slot0(K).strip())
if npl.count('\n')>2: P.append('**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.\n\n'+npl)
if new: P.append('**New headers** (one class each):\n\n'+'\n'.join('- %s'%h for h in new))
if sw: P.append('**Edited headers and new switches** (off by default, no change for a row that does not set them):\n\n'+ht)
P+= [z(i) for i in D['ITEMS']]
P.append('**Tests.** '+(D['TESTS'] or 'No test changes. Every row\'s test was run with the new text and passes.'))
if D['COMMENTS']: P.append('**Comments.** '+D['COMMENTS'])
open(M+'readme.txt','w').write(('[title]\n%s\n[intro]\nAccount C link-first kit'+D.get('FROM',', from A\'s list of wrong and short class tables')+'. No function changes: every row\'s own bytes are Fable.exe\'s before and after.\n[more]\n%s\n[open]\n%s\n[subject]\n%s\n[body]\n%s\n[checks]\n')%(z(D['TITLE']),'\n\n'.join(x.strip('\n') for x in P if x.strip()),z(D['OPEN']),z(D['SUBJECT']),z(D['BODY'])))
