"""home_readme.py KIT "left-open text file" : README.md of a home kit from its files (EVIDENCE.tsv, DIFFCOPY_OK.txt, STRONGDEF.txt, logs, finish log). Numbers are read, none is typed."""
import os,re,sys,subprocess,collections
k=sys.argv[1]; E=os.environ; K=E['KITS']+'/'+k; L=E['L']; W=E['W']; B=E['KEEP']+'/HOME_2/'
R=open(K+'/rows.txt').read().split(); ev={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(B+'EVIDENCE.tsv')}
CU=[r for r in R if r not in ev]; ALL=len(R); R=[r for r in R if r in ev]; X=L+'/kit_%s/cured.txt'%k; assert bool(CU)==os.path.exists(X)      # rows that only cure a copy: described in cured.txt, which names each
ok=[re.match(r'- home 0x(\w{8}) (\S+): 0x(\w{8}), (.*?); (.*)',l).groups() for l in (open(K+'/DIFFCOPY_OK.txt') if os.path.exists(K+'/DIFFCOPY_OK.txt') else []) if l.startswith('- home')]
sd=open(L+'/ho_%s/STRONGDEF.txt'%k).read(); eq=collections.Counter(); df=set(); head=[]
for l in sd.splitlines():
    m=re.match(r'(\w+)\t(?:0x)?(\w{8}) .*? v 0x(\w{8}) \(\w+\): (\S+)(.*)',l)
    if not m: sys.exit('unread line '+l[:200])
    if m[1]=='HEAD': head.append((m[2],m[3],m[4])); continue
    if m[1]=='CLASH' or 'DIFFERENT' in m[5]: df.add((m[2].lower(),m[3].lower()))
    else: eq[m[2].lower()]+=1
assert df=={(h.lower(),a.lower()) for h,_,a,_,_ in ok}, 'step 6b and DIFFCOPY_OK.txt disagree'
pairs=sorted({h.lower()+':'+a.lower() for h,_,a,_,_ in ok}); o=''
wrong=[]
if pairs:
    p=subprocess.run(['python3','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py']+pairs,cwd=W,capture_output=True,text=True); o=p.stdout.strip(); m=re.search(r'in the wrong order now: (\d+)(.*)',o); wrong=re.findall(r'\w{8}:\w{8}',m[2]); assert len(wrong)==int(m[1]),o
    assert not re.search('ring',re.sub('known rings','',o)),o
fin=open(L+'/finish_%s.log'%k).read(); g=lambda r,s=fin:(re.search(r,s) or sys.exit('missing '+r))
st=g(r'strict leaf \+ headers: (\d+) / (\d+)'); assert st[1]==st[2]; ts=g(r'KIT_TESTS \S+ (\d+) rows, 0 not PASS'); ct=g(r'CALLTARGETS \S+ (\d+) references, 0 BAD, 0 BAD VALUE, (\d+) stand-in'); g(r'PKGATE \S+ PASS'); vh=g(r'vthead \S+ (\d+) objects, 0 refused'); g('orphans: 0'); g('KIT_%s_PRECHECK_PASS'%k)
sel=re.search(r'SELECTION_CHANGE summary: (.*)',open(K+'/logs/precheck.log').read()); commit=subprocess.run(['git','log','-1','--format=%h'],cwd=W,capture_output=True,text=True).stdout.strip()
def cls(e): return 'C' if e.startswith('compiler') else 'T' if e.startswith('template') else 'B' if e.startswith('two') else 'O' if e.startswith('one object') else 'X'
c=collections.Counter(cls(ev[r][1]) for r in R); word={'C':'compiler-generated in Ego_r.pdb and FableWin.pdb (type record flag)','T':'template functions, pick-any by the compiler\'s own rule','B':'taken from different objects by two builds','O':'one object only, and it is not the class\'s own'}
D=collections.Counter(h.lower() for h,*_ in ok); U=collections.Counter(h.lower() for h,_,a,u,_ in ok if u.startswith('used')); none=[r for r in R if not eq[r] and not D[r]]
hc=[l.split('\t')[0] for l in open(K+'/HOME_CHANGE.tsv')][1:]
rn=[l.rstrip('\n').split('\t') for l in open(K+'/RENAME.tsv')][1:] if os.path.exists(K+'/RENAME.tsv') else []; mv=[l.rstrip('\n').split('\t') for l in open(K+'/EXPECTED_MOVES.tsv')][1:] if os.path.exists(K+'/EXPECTED_MOVES.tsv') else []
t=[]; A=t.append
A('# %s: %d landed functions become pick-any homes\n'%(k,len(R)))
A('Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`), groups HOME, HOME_SAME and HOME_EQUAL. %d rows%s; no header, flag or test changes%s'%(ALL,', %d of them homes'%len(R) if CU else '',', and no name.' if not rn else '.'))
A('Built with `respell_batch.py prep / build --model` at %s; every check below ran on that commit.\n'%commit)
A('## 1. What changes, and why\n')
A('**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail every object that used the function had a pick-any copy.\n')
A('**Edit.** The definition becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper", as in E2_HOME_1. The helper is never called.\n')
A('**Home changes: '+', '.join('0x'+r.upper() for r in R)+'**\n')
A('Why each may be pick-any (the table names it per row):')
for x in 'CTBO':
    if c[x]: A('- %d: %s'%(c[x],word[x]))
for r in R:
    if cls(ev[r][1])=='X': A('- 0x%s: %s'%(r.upper(),ev[r][1]))
A('\n%d of the %d are stated in HOME_CHANGE.tsv; the others are templates.'%(len(hc),len(R)))
A('\n**Copies.** Step 6b compares every pick-any copy of these names in the other landed objects with the home: %d are equal, %d differ. %d homes have differing copies; %d have equal ones only; %d have no copy at all%s.\n'%(sum(eq.values()),len(ok),len(D),len([r for r in R if eq[r] and not D[r]]),len(none),(' ('+', '.join('0x'+r.upper() for r in none)+')') if none else ''))
A('| Home | Function | Why | Equal copies | Differing copies (used) |\n|---|---|---|---|---|')
for r in R: A('| 0x%s | `%s` | %s | %d | %d (%d) |'%(r.upper(),ev[r][2][:100].replace('|','\\|'),{'C':'compiler-generated','T':'template'}.get(cls(ev[r][1]),ev[r][1]),eq[r],D[r],U[r]))
if CU:
    c_=open(X).read().rstrip(); assert all('0x'+r.upper() in c_ for r in CU); A('\n'+c_)
if rn:
    A('\n**Names.** %d of the homes called a made-up name although the callee is landed under its PDB name. They now stand on the shared headers and call the landed names; a pick-any home that stands first in the link must not bring such a name along.\n'%len({r[2] for r in rn}))
    A('| Row | Old callee name | Landed name |\n|---|---|---|')
    for r in rn: A('| 0x%s | `%s` | `%s` |'%(r[2].upper(),r[0],r[1]))
    X=L+'/kit_%s/names.txt'%k
    if os.path.exists(X): A('\n'+open(X).read().rstrip())
if ok:
    A('\n## 2. Differing copies that stay\n')
    A('All %d behave like the home (owner, 2026-12-23: harmless copies may stay). The kit changes none of these objects. %d are used by the code of their object; those that step 6b would stop stand in DIFFCOPY_REF.tsv. "Not used" means that nothing in the object refers to the copy.\n'%(len(ok),sum(U.values())))
    G=collections.OrderedDict()
    for h,s,a,u,w in ok: G.setdefault((h,s,w,u.startswith('used')),[]).append(a)
    A('| Home | Copies in the objects of | Used | Shown by |\n|---|---|---|---|')
    for (h,s,w,u),a in G.items(): A('| 0x%s | %s | %s | %s |'%(h,' '.join('0x'+x for x in a),'yes' if u else 'no',w.replace('|','\\|')+(' (RS4, COVERAGE.tsv)' if w.startswith('every block') else ' (RS4, COPIES_CAUSES.tsv)' if w.startswith('same source') else '')))
    A('\n**Link order.** `order_link.py` read all %d pairs: %s'%(len(pairs),'every home stands first already; no line is needed.' if not wrong else 'in %d the home stands later than the copy. No ring. Please add them to `rebuild/oracles/link_order_first.tsv` with `order_link.py --write %s`.'%(len(wrong),' '.join(wrong))))
A('\n## %d. Checks\n'%(3 if ok else 2))
A('- Strict leaf: %s of %s (the %d rows and %d that include one of them). Own functions: %s'%(st[1],st[2],ALL,int(st[1])-ALL,'bytes as in HEAD\'s objects, references too except the %d callee names above; the selection changes.'%len(rn) if rn else 'bytes and references as in HEAD\'s objects; only the selection changes.'))
if sel: A('- Selection report: %s.'%sel[1])
A('- Behaviour tests: %s rows, 0 not PASS. No test was changed.'%ts[1])
A('- Pre-check: KIT_%s_PRECHECK_PASS, %d tracker moves%s.'%(k,len(mv),': '+', '.join('0x%s %s to %s'%(m[0].upper(),m[1],m[2]) for m in mv) if mv else ''))
A('- Call targets: %s references, 0 bad, %s stand-in. Pick-any copies (gate step 5): PASS. Orphaned names: 0.'%(ct[1],ct[2]))
A('- Class tables: %s objects compared with HEAD\'s, 0 refused. Wrong entries that stood there at HEAD are still there; they are not part of this kit.'%vh[1])
for a,b,s in head: A('- As at HEAD: the object of 0x%s also holds a %s of `%s`, whose home 0x%s is strong.'%(a.upper(),'second strong definition' if re.search(r'HEAD\t%s \(strong\) v 0x%s \(strong\): '%(a,b)+re.escape(s),sd,re.I) else 'pick-any copy',s,b.upper()))
A('\n## %d. Not done, and left open\n'%(4 if ok else 3))
A('- The full gate and a whole link were not run by me.')
if len(sys.argv)>2: A(open(sys.argv[2]).read().rstrip())
A('\n## Landing\n- Queue subject: `land: %d functions become pick-any homes%s (%s)`'%(len(R),', copies in %d rows cured'%len(CU)+'' if CU else '',k))
A('- Body: `Name-risk work, research list RS4. In retail these functions were written by the compiler, were templates, or stood inline in a header, but their landed rows defined them strongly beside the copies in other objects. Own functions keep their bytes.%s %s`'%(' %d homes also call the landed names instead of made-up ones.'%len({r[2] for r in rn}) if rn else '','%d copies with other bytes or names and the same behaviour stay in other landed objects.'%len(ok) if ok else 'All copies in other landed objects are equal.'))
open(K+'/README.md','w').write('\n'.join(t)+'\n'); print(len(R),'homes',dict(c),'differing',len(ok),'wrong order',wrong)
