"""ov.py CLASS...: per class every slot of its tables in Fable.exe that differs from the direct base's table (or is new), with the landed self name(s) and the PDB names of the class with that function name"""
import os,sys,collections
W=os.environ['W']; T=collections.defaultdict(dict); O={}
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0].startswith('NPlayerGui::'): T[(q[0],q[4])][int(q[2])]=q[3]; O[(q[0],q[4])]=q[1]
B={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1].startswith('NPlayerGui::'): B[q[1]]=[x.split('@')[0] for x in q[3].split(';')]
S={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[0],[]).append(q[1])
if __name__=='__main__':
    for c in sys.argv[1:]:
        c='NPlayerGui::'+c; print('==',c,'base',B.get(c,'?')[:3])
        b=next((x for x in B.get(c,[]) if x.startswith('NPlayerGui::')),None)
        for (k,o),t in sorted(T.items()):
            if k!=c: continue
            bt=T.get((b,o),{}); print('  table',O[(k,o)],'+'+o,len(t),'slots; base has',len(bt))
            for i in sorted(t):
                if t[i]!=bt.get(i): print('   %3d %s %s %s'%(i,t[i],'NEW ' if i not in bt else 'over',' '.join(S.get(t[i],['-']))[:200]))
