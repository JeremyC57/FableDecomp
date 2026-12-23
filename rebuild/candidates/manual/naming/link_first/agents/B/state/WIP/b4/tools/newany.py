"""newany.py ROWS [OBJROOT] : pick-any functions that a row's new object defines and its HEAD object does not, whose name is the self of a landed row outside the kit"""
import os,sys
S='/opt/fable_lane/p9_b4/'; sys.path.insert(0,S+'lh'); from st import defs
rows=open(sys.argv[1]).read().split(); own={}
for l in open(S+'k10/leaves.tsv'):
    q=l.rstrip('\n').split('\t'); own.setdefault(q[2],q[0])
for l in open(S+'w2/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: own[q[1]]=q[0]
D=set()
for l in open('/opt/fable_lane/sr/loc/defs.tsv'):
    n,_,r=l.rstrip('\n').partition('\t'); 
    if n in own: D.add(n)
for a in rows:
    n=defs(S+'k10/f/%s/%s.obj'%(a,a)); h={x[0] for x in defs(S+'k10/g/%s_h/%s.obj'%(a,a))}
    for s,k,z in n:
        if s not in h and s in own and own[s]!=a: print(a,'home',own[s],'IN KIT' if own[s] in rows else 'outside',k,z,s[:110])
