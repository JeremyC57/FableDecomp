# vq2.py ADDR...: name a virtual method from its class-table slot. For each table that holds ADDR it finds the same class table in
# Ego_r (E) and FableWin (W), aligns the two on the nearest slots whose landed name is a PDB name, and prints what the donor has
# at that distance. Accept when both donors and an anchor on each side agree; "N folded" = the donor folded that slot.
# Input vt.pkl (vt.py) through vq.py. Without arguments it reads vrows.txt.
import sys; from vq import *
def flt(x,c):
    if len(x)<5: return x
    y=[i for i in x if '@'+c.split('@')[0]+'@' in i]
    return y or '%d folded'%len(x)
rows=open('vrows.txt').read().split()
for a in (sys.argv[1:] or rows):
    A=int(a,16); print('##',a,T.get(a,('',))[0], T[a][1])
    for v,k in at.get(A,())[:4]:
        cls,off=vt[v]; L=len(fn[v])
        kin={t for j,f in enumerate(fn[v]) for t in share[j,f]}-{v}
        vote=collections.Counter()
        for t in kin:
            if k<len(fn[t]) and fn[t][k]!=A:
                s,st,_=T.get(h(fn[t][k]),('','',''))
                if st=='agree_pdb': vote[s.split('@')[0]]+=1
        print('  %s %s off %d slot %d/%d votes %s'%(h(v),cls,off,k,L,vote.most_common(3)))
        for tag in 'EW':
            for n,l in donors[tag].items():
                if n.startswith('??_7'+cls.rstrip('@')+'@@6B'):
                    # align: anchor on nearest landed agree_pdb neighbour above/below
                    r=[]
                    for d in range(1,L):
                        for j in (k-d,k+d):
                            if 0<=j<L:
                                s,st,_=T.get(h(fn[v][j]),('','',''))
                                if st=='agree_pdb':
                                    p=[i for i,x in enumerate(l) if s in x]
                                    if len(p)==1: r.append((j-k,s[:28],flt(l[p[0]+k-j],cls) if 0<=p[0]+k-j<len(l) else None))
                        if len(r)>=2: break
                    print('    ',tag,n[:70],len(l),' ; '.join('via %+d %s -> %s'%x for x in r[:3]))
        nb=[]
        for j in (k-1,k+1):
            if 0<=j<L: s,st,_=T.get(h(fn[v][j]),('','','')); nb.append('[%d] %s %s %s'%(j,h(fn[v][j]),st,s[:80]))
        print('      nb',' | '.join(nb))
