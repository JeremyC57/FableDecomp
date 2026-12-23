"""tabs.py HEADDIR NEWDIR ROW... : rows whose class tables change. Every section except ??_7 and .debug/.drectve must be equal (bytes and relocation names) or be named here; every table slot that has a landed name is
read in Fable.exe: table address = the one the landed set gives (reloc_bindings / the table names), printed; a slot whose relocation name is a landed row must hold that row's address."""
import sys,os,re,struct,collections
sys.path[:0]=[os.environ['KEEP']]
import prove2 as P; DC=P.DC;N=P.N
hd,nd=sys.argv[1:3];rows=sys.argv[3:];S_=P.selfs(rows);AT=collections.defaultdict(set)
for k,v in S_.items(): AT[N(v)].add(int(k,16))
def secs(f):
    s,y=DC.read(f);o={}
    for i,sc in enumerate(s):
        nm=[N(z['name']) for z in y.values() if z['sec']==i+1 and z['cls']==2 and z['name'][:1]!='.']
        for k in nm[:1]: o[k]=(sc,[(a,N(y[x]['name']),t) for a,x,t in sc['rel']])
    return o
BIND=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]): BIND[N(q[0])].add(int(q[1],16))
for a in rows:
    h=secs(hd+'/'+a+'.obj');n=secs(nd+'/'+a+'.obj');print('==',a)
    for k in sorted(set(h)|set(n)):
        if k not in h or k not in n: print('  only in','new' if k in n else 'HEAD',k[:110]); continue
        same=h[k][1]==n[k][1] and all(h[k][0].get(q)==n[k][0].get(q) for q in ('data','raw','size','ch'))
        if k.startswith('??_7'):
            t=sorted(BIND.get(k,())); print('  table',k[:90],[hex(x) for x in t],'slots %d -> %d'%(len(h[k][1]),len(n[k][1])))
            for o,x,_ in n[k][1]:
                r=[struct.unpack('<I',P.rd(b+o))[0] for b in t]; w=AT.get(x,set())|BIND.get(x,set())
                print('     +%02x %-100s exe %s landed %s %s'%(o,x[:100],[hex(v) for v in r],[hex(v) for v in sorted(w)][:4],'OK' if r and all(v in w for v in r) else 'LOOK'))
        elif not same: print('  DIFFERS',k[:110])
