# kit_overlap.py : rows and headers that stand in more than one waiting or open kit (FILES.tsv of built kits, KIT.tsv of drafts)
import os,re,glob,collections
S='/opt/fable_lane'; B='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/B/kits'
WAIT='B_OWN_3_2 B_PRIMHANDLE_3 B_REVERB_3A B_PRIMHANDLE_4'.split()
D={}
def files(p):
    r=set()
    for l in open(p,errors='replace').read().splitlines()[1:]:
        for m in re.findall(r'rebuild/(?:src/compiled|include)/[^\t ]+',l): 
            a=re.search(r'_([0-9a-f]{8})\.cpp$',m); r.add(a[1] if a else m.replace('rebuild/include/',''))
    return r
for k in WAIT: D[k]=files(f'{B}/{k}/FILES.tsv')
for k in ('B_TREE_BOUNDS_1','B_DSHOW_2','B_DELDTOR_4','B_CALLTARGETS_1'):
    p=f'{S}/codex_review/kits/{k}/FILES.tsv'
    if os.path.exists(p) and k not in D: D[k]=files(p)
for d in 'b4/k_d4 b4/k_sa b4/k_v3 b6/k44 b6/k47 b6/k53 b6/k54 b7/krw b7/kmv b7/k31b b7/kvt b7/kc1 b7/kss b7/kst b7/kc2 b7/kow b7/k35s b7/kfs b7/kch'.split():
    p=f'{S}/p9_{d}/KIT.tsv'
    if os.path.exists(p): D[d]={l.split('\t')[0].lower() for l in open(p,errors='replace').read().splitlines()[1:] if re.match(r'0[01][0-9a-fA-F]{6}\b',l)}
    for q in glob.glob(f'{S}/p9_{d}/rows*.txt')[:1]: D.setdefault(d,set()).update(re.findall(r'\b0[01][0-9a-f]{6}\b',open(q).read()))
    for q in glob.glob(f'{S}/p9_{d}/thin/*'):
        m=re.search(r'([0-9a-f]{8})',os.path.basename(q)); D.setdefault(d,set()).update([m[1]] if m else [])
c=collections.defaultdict(list)
A={l.strip() for l in open(S+'/p7_inflight/A_INFLIGHT.txt')}
for k,r in D.items():
    if r&A: print('ON A LIST',k,' '.join(sorted(r&A)))
for k,r in D.items():
    for a in r: c[a].append(k)
SAME=[{'B_TREE_BOUNDS_1','b6/k44'},{'B_DSHOW_2','b4/k_d4'},{'B_DELDTOR_4','b6/k47'},{'B_CALLTARGETS_1','b7/kc1'}]
for a,k in sorted(c.items()):
    if len(k)>1 and set(k) not in SAME: print(a,' '.join(k))
print({k:len(v) for k,v in D.items()})
