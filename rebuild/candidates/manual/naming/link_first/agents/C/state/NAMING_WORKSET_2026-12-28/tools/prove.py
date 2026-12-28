"""prove.py: reads ORDER.tsv, KIT_FILES.tsv, LATER.tsv and the jsonl files afresh"""
import json,glob,collections as C,os
O=os.path.dirname(os.path.abspath(__file__))+'/';bad=0
def say(t,b):
    global bad;bad+=len(b);print(('ok   ' if not b else 'FAIL ')+t,len(b),b[:8] if b else '')
D={}
for f in sorted(glob.glob(O+'../[BS]*.jsonl')):
    for l in open(f):
        if l.strip():
            d=json.loads(l);assert d['a'] not in D,d['a'];D[d['a']]=d
rd=lambda f:[l.split('\t') for l in open(O+f).read().split('\n')[1:] if l]
K={r[2]:r for r in rd('ORDER.tsv')};L={r[0] for r in rd('LATER.tsv')};F=C.defaultdict(set)
for k,f in rd('KIT_FILES.tsv'):F[k].add(f)
where=C.defaultdict(list)
for k,r in K.items():
    if r[4]!='-':
        for a in r[4].split(','):where[a].append(k)
need={k:set() if r[8]=='-' else set(r[8].split(', ')) for k,r in K.items()}
print(len(D),'addresses,',len(K),'kits,',len(set().union(*F.values())),'files,',len(L),'lines in LATER')
say('address neither in a kit nor in LATER',[a for a in D if a not in where and a not in L])
say('address in two kits, or in a kit and in LATER',[a for a in where if len(where[a])>1 or a in L])
say('address in a kit without a decision',[a for a in where if a not in D])
say('needed kit that does not exist',[(k,n) for k in need for n in need[k] if n not in K])
anc={}
def up(k,path=()):
    if k in path:raise SystemExit('FAIL circle '+' '.join(path+(k,)))
    if k not in anc:anc[k]=set().union(*[{n}|up(n,path+(k,)) for n in need[k]]) if need[k] else set()
    return anc[k]
for k in K:up(k)
print('ok   needs have no circle')
say('needed kit with a later number',[(k,n) for k in need for n in need[k] if int(K[n][0])>=int(K[k][0])])
own=C.defaultdict(list)
for k in F:
    for f in F[k]:own[f].append(k)
pairs=[(f,a,b) for f,v in own.items() for i,a in enumerate(v) for b in v[i+1:]]
say('file in two kits without an order between them (any lane)',[p for p in pairs if p[1] not in anc[p[2]] and p[2] not in anc[p[1]]])
print('     files in more than one kit, all with an order:',sum(len(v)>1 for v in own.values()),'of them headers:',[(f.split('/')[-1],v) for f,v in own.items() if len(v)>1 and '/include/' in f])
APP='rebuild/oracles/descriptive_names.tsv'
FIX={k for k,r in K.items() if r[3]=='open kit'}
say('file of an edit that its kit does not list',[(a,e['f']) for a in where if where[a][0] not in FIX for e in D[a]['edits'] if e['f']!=APP and e['f'] not in F[where[a][0]]])
NEW='CIntelligentPointer_SizeDeletingDtor.h'
say('changed header that its kit does not list',[(a,h) for a in where if where[a][0] not in FIX for h in D[a]['hdr'] if h not in F[where[a][0]] and NEW not in h])
w=lambda n:where[n][0] if n in where else None
say('address whose need is built later',[(a,n) for a in where for n in D[a]['needs'] if n in D and w(n) and w(n)!=w(a) and w(n) not in anc[w(a)]])
say('address whose needed kit is not before it',[(a,n) for a in where for n in D[a]['needs'] if n in K and n!=w(a) and n not in anc[w(a)]])
print('     needs on an address of LATER:',[(a,n) for a in where for n in D[a]['needs'] if n in L])
print('     needs on kits not in the plan:',sorted({n for a in where for n in D[a]['needs'] if n not in D and n not in K}))
print('RESULT','all proved' if not bad else '%d faults'%bad)
