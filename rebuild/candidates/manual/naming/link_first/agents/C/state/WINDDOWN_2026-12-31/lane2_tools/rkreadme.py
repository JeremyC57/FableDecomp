"""rkreadme.py KIT : README of a plain renaming kit from r/KIT (ren, pairs, rk2, rk3, used_*), extra/KIT (DESCRIPTIVE, CATALOG_EDITS), r/KIT/readme.txt (hand text: sections '[title]', '[subject]', '[body]', '[intro]', '[more]', '[open]')"""
import sys,re,os,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; R=f'{L}/r/{K}/'; X=f'{L}/extra/{K}/'; G='/home/user/FableDecomp/ghidra_out/'
def tsv(p): return [l.rstrip('\n').split('\t') for l in open(p,errors='replace')] if os.path.exists(p) else []
hand=collections.defaultdict(str); cur=None
if os.path.exists(R+'readme.txt'):
    for l in open(R+'readme.txt'):
        m=re.match(r'\[(\w+)\]$',l.strip())
        if m: cur=m.group(1); continue
        if cur: hand[cur]+=l
rows=open(R+'all.txt').read().split(); ren=dict(l.rstrip('\n').split('=',1) for l in open(R+'ren.txt'))
slf={q[0]:q[1] for q in tsv(S+'/wt_cb2_g/rebuild/oracles/self_symbols.tsv') if len(q)>1}
import pickle,glob
_P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
for a in rows:
    if _P.get(a+'#self'): slf[a]=_P[a+'#self']
pdb=[{y for q in tsv(G+f) for y in q[:2]} for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv')]
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
pdb=[p|set(pdbraw.pub(n)) for p,n in zip(pdb,pdbraw.N)]
# the lists leave out public symbols that share an address with others: names missing in a list are looked up in the PDB file itself
import mmap
for _i,_f in enumerate(('Ego_r.pdb','FableWin.pdb','Ego_d.pdb')):
    with open(S+'/pdb/debug tlc/'+_f,'rb') as _h2:
        _m=mmap.mmap(_h2.fileno(),0,access=mmap.ACCESS_READ)
        for _n in set(ren.values()):
            if _n.startswith('?') and _n not in pdb[_i] and _m.find(_n.encode('latin-1')+b'\0')>=0: pdb[_i].add(_n)
        for _n in set(ren.values()):   # an unnamed namespace: each PDB has the hash of its own build
            if '?A0x' in _n and _n not in pdb[_i] and re.search(re.sub(rb'\\\?A0x[0-9a-f]{8}',rb'\\?A0x[0-9a-f]{8}',re.escape(_n.encode('latin-1')))+rb'\0',_m): pdb[_i].add(_n)
        _m.close()
sx={q[0]:q[1] for q in tsv(R+'src_extra.tsv')} if os.path.exists(R+'src_extra.tsv') else {}
PN=('Ego_r.pdb','FableWin.pdb','Ego_d.pdb'); desc={q[1]:q for q in tsv(X+'DESCRIPTIVE.tsv') if q[0] in ('add','replace')}
def und(ns):
    ns=list(ns); o=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-member-type']+ns,capture_output=True,text=True).stdout.split('\n'); d={}
    for i,l in enumerate(o):
        if l in ns and i+1<len(o): d.setdefault(l,o[i+1])
    return d
pairs=[q for q in tsv(R+'pairs.tsv') if len(q)>3]; call=collections.defaultdict(lambda:[set(),set()])
for o,a,b,t in pairs:
    if t in ren and b==ren[t]: continue
    call[(t,b)][0].add(a); call[(t,b)][1].add(o)
U=und({n for n in ren.values()}|{b for _,b in call}|{slf.get(a,'') for a in ren if slf.get(a,'')[:1]=='?'})
def sh(n,k=170):
    u=U.get(n) or n; u=re.sub(r'\b(class|struct|enum|union) ','',u).replace('|','\\|'); u=re.sub(r', std::allocator<[^<>]*(<[^<>]*(<[^<>]*>)?[^<>]*>)?[^<>]*>','',u)
    return u if len(u)<=k else u[:k-3]+'...'
ax=lambda a:'0x'+a.upper()
def src(n):
    s=[PN[i] for i in range(3) if n in pdb[i]]
    return ', '.join(s) if s else ''
o=[]; w=o.append
w(f"# {K}: {hand['title'].strip()}\n"); w(hand['intro'].strip()+'\n')
_h=[x[6:] for x in open(R+'more.patch',errors='replace').read().split('\n') if x.startswith('+++ b/rebuild/include/')] if os.path.exists(R+'more.patch') else []; _n=open(R+'more.patch',errors='replace').read().count('\nnew file mode')+(open(R+'more.patch',errors='replace').read()[:400].count('\nnew file mode')*0) if _h else 0
HE='No shared header is edited.' if not _h else f'Shared headers: {len(_h)-_n} edited, {_n} new; see below.'
w(f"## 1. What changes\n"); w(f"{len(open(S+'/codex_review/kits/'+K+'/rows.txt').read().split()) if os.path.exists(S+'/codex_review/kits/'+K+'/rows.txt') else len(rows)} rows. {len(ren)} functions take another name; the others keep theirs and only call by better names. {HE}\n")
if ren: w(f"**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/{K}.tsv.\n"); w('| Row | At HEAD | Kit | Source |\n|---|---|---|---|')
for a,n in sorted(ren.items()):
    s=src(n) or sx.get(a) or ('descriptive: '+desc[a][3] if a in desc else 'SOURCE?'); w(f"| {ax(a)} | {('`'+sh(slf.get(a,'?'),90)+'`')} | `{sh(n)}` | {s} |")
w('\n**Called names.** Calls and data of the kit\'s rows that take the name of the address they have in Fable.exe '+('(calls to the rows above not repeated)' if ren else '')+':\n'); w('| Target | Name | Rows |\n|---|---|---|')
for (t,b),(old,ow) in sorted(call.items()): w(f"| {ax(t)} | `{sh(b,120)}` | {', '.join(ax(a) for a in sorted(ow)) if len(ow)<9 else str(len(ow))+' rows'} |")
ce=[q for q in tsv(X+'CATALOG_EDITS.tsv')[1:]]
if ce: w('\n**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): '+', '.join(f"{ax(q[0])} {q[2]} -> {q[3]}" for q in ce)+'.')
if hand['more'].strip(): w('\n'+hand['more'].strip())
w("\n## 2. Evidence\n"); w("- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.")
one=[a for a,n in ren.items() if sum(n in p for p in pdb)==1]
if one: w('- Names in one PDB name set (used as proven, noted): '+', '.join(ax(a) for a in sorted(one))+'.')
if desc: w(f'- Descriptive names: {len(desc)}, each with its basis in DESCRIPTIVE.tsv.')
vt=[l for l in open(R+'rk3.txt') if l.startswith('VT ') and l.split()[1] in rows]
b=[l for l in vt if 'new: GATE2 OK' in l]; s=[l for l in vt if 'head: GATE2 BAD | new: GATE2 BAD' in l]; z=[l for l in vt if 'head: GATE2 OK | new: GATE2 BAD' in l]
_g=lambda w,a:(['GATE2 '+l.split()[1] for l in open(R+'vt6/%s_%s.txt'%(w,a),errors='replace') if l.startswith('GATE2 ')] or ['none'])[-1] if os.path.exists(R+'vt6/%s_%s.txt'%(w,a)) else None   # 2026-12-27: the results of the pre-check on the built kit (with the kit's bindings), when they are there; rk3.txt is from before the build
_v={a:(_g('head',a),_g('now',a)) for a in rows}
if any(n for h,n in _v.values()): vt=['VT %s head: %s | new: %s'%(a,h,n) for a,(h,n) in _v.items()]; b=[l for l in vt if 'head: GATE2 BAD | new: GATE2 OK' in l]; s=[l for l in vt if 'head: GATE2 BAD | new: GATE2 BAD' in l]; z=[l for l in vt if 'new: GATE2 BAD' in l and 'head: GATE2 BAD' not in l]
print('RKREADME class tables better',len(b),'as at HEAD wrong',len(s),'worse',len(z),z[:3])
w('- Class tables (`vtgate2.py`), HEAD against kit: '+('no row gets worse' if not z else 'WORSE?')+('; better in '+', '.join(ax(l.split()[1]) for l in b) if b else '')+('; wrong as at HEAD in '+', '.join(ax(l.split()[1]) for l in s) if s else '')+'.')
if z: print('WORSE TABLE',z)
assert not any('Traceback' in open(R+'used_%s.txt'%z,errors='replace').read() for z in ('new','head')), 'the reader of used copies broke off'
u=[l for l in tsv(R+'used_new.txt') if len(l)>5 and l[0] in rows and l[1]!='NONAME']; h={(l[0],l[1]) for l in tsv(R+'used_head.txt') if len(l)>5}
_bound={}   # copies read as different only because the reader has HEAD's binding: every reason is "CALL <name> not <address>" and this kit gives <name> that address
for q in tsv(S+'/codex_review/kits/'+K+'/TABLE_CHANGES.tsv'):
    if q[0]=='add' and len(q)>2: _bound[q[1]]=q[2]
def _stale(l):
    m=re.match(r'DIFF(?: at \d+)? (.*)',l[5]); return bool(m) and all((x:=re.match(r'(\S+) not ([0-9a-f]+)$',c.strip())) and _bound.get(x[1])==x[2] for c in m[1].split('CALL ') if c.strip())
_cc=open(R+'cc/new.out',errors='replace').read().split('\n') if os.path.exists(R+'cc/new.out') else []   # 2026-12-27: the reader compares with HEAD's home of a name that this kit moves; the copy counts as equal only when copychk read it EQUAL at the new home, or the row is that home
def _moved(l):
    n=l[-1]; return _bound.get(n) not in (None,l[1]) and (_bound[n]==l[0] or 'EQUAL %s %s USED'%(l[0],n) in _cc)
for l in u:
    if _moved(l): print('moved name, equal at its new home',l[0],_bound[l[-1]],l[-1])
u=[l for l in u if not _moved(l)]
_s=[l for l in u if _stale(l)]; u=[l for l in u if not _stale(l)]
if _s: print('read as different only through the binding of HEAD:',len(_s))
new=[l for l in u if (l[0],l[1]) not in h]
if new: print('NEW USED COPY',new)
if u: w('- Used copies that differ from their home, the same as at HEAD (open work):'); [w(f"  - {ax(l[0])}: `{l[-1][:150]}` (home {ax(l[1])}, {l[2]} bytes)") for l in u]
else: w('- No used copy in the kit\'s objects differs from its home.')
_nu=collections.OrderedDict()   # unused copies that differ, as at HEAD (copychk.sh, cc/new.out)
if os.path.exists(R+'cc/new.out'):
    for l in open(R+'cc/new.out',errors='replace').read().split('\n'):
        q=l.split('\t')
        if len(q)>=6 and q[4].strip()=='unused' and 'DIFF' in q[5]: _nu.setdefault((q[1],q[-1]),[]).append(q[0])
if _nu: w('- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):'); [w(f"  - `{k[1][:150]}` (home {ax(k[0])}) in {', '.join(ax(a) for a in v)}") for k,v in _nu.items()]
if hand['evidence'].strip(): w(hand['evidence'].strip())
out=collections.defaultdict(set); hm=[]
for l in open(R+'rk2.txt'):
    if l[:4]=='OUT ' : out[l.split()[1]].update(re.findall(r'\b00[0-9a-f]{6}\b',l.split('|')[-1]))
    if l[:4]=='HOME': hm.append(l.split()[1])
# 2026-12-25: a caller whose only spelling for the target is already the kit's new name of it is no open work (0x007ED560 of C_ACTION_6)
_nn={}
for l in open(R+'rk2.txt'):
    m=re.match(r'OUT ([0-9a-f]{8}) \S.* -> (\S+) \|',l)
    if m: _nn[m[1]]=m[2]
if _nn:
    _bb=collections.defaultdict(set)
    for l in open(S+'/wt_cb2_g/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>2 and q[1] in _nn and q[1] in out:
            for a in re.findall(r'[0-9a-f]{8}',q[2]): _bb[q[1],a].add(q[0])
    for t in list(out):
        out[t]={a for a in out[t] if not (t in _nn and _bb[t,a]=={_nn[t]})}
        if not out[t]: del out[t]
w('\n## 3. Open work\n')
hm=[x for x in hm if x not in open(R+'all.txt').read().split()]
if hm: w('- Called by the right name here, while the row of the home still has another name: '+', '.join(ax(t) for t in sorted(set(hm)))+'.')
if out: w('- Rows outside the kit that still call one of these functions by another name (target: rows): '+'; '.join(f"{ax(t)}: "+(', '.join(ax(a) for a in sorted(v)) if len(v)<9 else str(len(v))+' rows') for t,v in sorted(out.items()))+'.')
if hand['open'].strip(): w(hand['open'].strip())
w('\n## 4. Checks\n'); w((hand['checks'].strip() or 'CHECKS?')+'\n'); w('## Landing\n'); w('- Queue subject: '+('' if hand['subject'].strip().startswith('land: ') else 'land: ')+hand['subject'].strip()); w('- Body: '+hand['body'].strip())
o=[l.replace('GPosition`','GPosition`+4 (Y)') if l.startswith('| 0x013B8ADC |') else l for l in o]
os.makedirs(X,exist_ok=True); open(X+'README.md','w').write('\n'.join(o)+'\n'); t='\n'.join(o); print('README',len(t),'open marks',re.findall(r'SOURCE\?|CHECKS\?|/tmp/\S+',t))
