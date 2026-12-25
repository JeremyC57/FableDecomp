"""gone.py: VT_GONE.tsv from HEAD's and the new trial tables; emitter = the row of the kit that still stores the table (Alloc)"""
import re,glob,os
P='SDIR/lanes/CB3/script1/'; I=P+'../in/C_SCRIPTSLOTS_1/'
fac={}
for l in open(P+'facts.tsv'): t,c,s,r,_=l.rstrip('\n').split('\t'); fac[r]=t
fac.update({'00cdec30':'012c3208','00cdeb40':'012c3208','00cded90':'012c3208'})
def tb(f): return dict((s,t) for s,t in re.findall(r'(\?\?_7\S+) retail (\w{8})',open(f).read()))
rows=open(I+'rows.txt').read().split(); N={r:tb(P+f'try/z/n/{r}.vt') for r in rows}; al={}
for r in rows:
    if re.search(r'^// Leaf: *\?Alloc@',open(P+f'src/{r}.cpp').read(),re.M): al[fac[r]]=r
o=['address\thead_table\temitter\temitter_table']
for r in rows:
    h=tb(P+f'head/{r}.vt')
    for s,t in sorted(h.items()):
        if s in N[r]: continue
        e=r if t in N[r].values() else al.get(fac.get(r)); es=[x for x,y in N[e].items() if y==t]; o.append('\t'.join((r,s,e,es[0])))
for r in('00cdeb40','00cdec30','00cded90'): e=r if N[r] else '00cdeb40'; o.append('\t'.join((r,'??_7CEntityScriptRoot@@6B@',e,'??_7CEntityScriptBase@@6B@')))   # HEAD's local root of the same table 0x012C3224
open(I+'VT_GONE.tsv','w').write('\n'.join(o)+'\n'); print(len(o)-1)
