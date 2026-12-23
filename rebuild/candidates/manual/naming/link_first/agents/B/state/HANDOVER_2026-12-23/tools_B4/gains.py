"""gains.py KDIR : NEQ copies in the new object that HEAD's object does not have as NEQ (what the builder counts)"""
import sys,re
K=sys.argv[1]; H={}
for l in open('w2/rebuild/oracles/self_symbols.tsv'): pass
def neq(p):
    r=set()
    try: t=open(p).read()
    except OSError: return None
    for l in t.split('\n'):
        if re.match(r'\s+NEQ\s',l): q=l.split(); r.add((q[2],q[-1],'use' if 'reach=y' in l else ''))
    return r
for a in open(K+'/rows.txt').read().split():
    n=neq('k10/f/%s/out'%a); h=neq('k10/g/%s_h/out'%a)
    if n is None or h is None: print(a,'missing',n is None,h is None); continue
    hn={(x[0],x[1]) for x in h}
    for x in sorted(n):
        if (x[0],x[1]) not in hn: print(a,x[0],x[2],x[1][:110])
