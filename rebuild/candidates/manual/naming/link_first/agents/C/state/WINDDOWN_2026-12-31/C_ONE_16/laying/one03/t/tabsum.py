"""tabsum.py TABSFILE HAND [md]: per class table: rows, slots and wrong slots before / after; a BAD slot whose wanted old name the kit replaces is counted as cured"""
import sys,re,collections
new={q[3]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(sys.argv[2])) if len(q)==4}
T=collections.OrderedDict(); a=w=None; t=None
for l in open(sys.argv[1]):
    m=re.match(r'## (\S+) (\S+)',l)
    if m: a,w=m.groups(); t=None; continue
    m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\S+) slots (\d+)',l)
    if m:
        t=T.setdefault(m[2],{'n':set(),'obj_old':{},'obj':{}}); t[w][a]=t[w].get(a,[int(m[3]),[]]); r=t[w][a]
        if w=='obj': t['n'].add(m[1])
        continue
    m=re.match(r'\s+(\d+) BAD (\S+) (\S+)',l)
    if m and t:
        if not(w=='obj' and m[2] in new and new[m[2]]==m[3]): r[1].append((m[1],m[2],l.strip()[:200]))
    elif 'RETAIL_LONGER' in l and t: r[1].append(('end','','')) if w=='obj' else None
rg=lambda s:'%d'%min(s) if len(set(s))==1 else '%d to %d'%(min(s),max(s))
tot=0
for k,t in T.items():
    if not t['obj'] : print('ONLYOLD',k,t['obj_old'],file=sys.stderr); continue
    b=[v for v in t['obj_old'].values()]; n=[v for v in t['obj'].values()]
    bad=sum(len(v[1]) for v in n)
    if 'md' in sys.argv: print('| %s | 0x%s | %d | %s | %s | %s | %s |'%(sorted(t['n'])[0].split('@')[0][4:]+{'I':'','O':'','A':''}.get('', ''),k.upper(),len(n),rg([v[0] for v in b]) if b else '-',rg([len(v[1]) for v in b]) if b else '-',rg([v[0] for v in n]),rg([len(v[1]) for v in n])))
    else: print(k,sorted(t['n']),len(b),len(n),'before',rg([v[0] for v in b]) if b else '-','wrong',rg([len(v[1]) for v in b]) if b else '-','now',rg([v[0] for v in n]),'bad',bad)
    if bad and 'md' not in sys.argv:
        for x in {z for v in n for z in v[1]}: print('     ',x)
