import pickle,collections,csv,sys
vt,fn,donors,at,share,ps=pickle.load(open('vt.pkl','rb')); T=pickle.load(open('trk.pkl','rb'))
h=lambda a:'%08x'%a
def q(a,verbose=True):
    for v,k in at.get(a,()):
        cls,off=vt[v]
        kin={t for j,f in enumerate(fn[v]) for t in share[j,f]}-{v}
        vote=collections.Counter()
        for t in kin:
            if k<len(fn[t]) and fn[t][k]!=a:
                s,st,_=T.get(h(fn[t][k]),('','',''))
                if st=='agree_pdb': vote[s.split('@')[0]]+=1
        print('  table %s %s off %d slot %d of %d  kin %d votes %s'%(h(v),cls,off,k,len(fn[v]),len(kin),vote.most_common(4)))
        for tag in 'EW':
            for n,l in donors[tag].items():
                if n.startswith('??_7'+cls.rstrip('@')+'@@6B') : print('    ',tag,n[:80],'len',len(l),'slot',k,(l[k] if k<len(l) else None))
        # neighbours in the table
        if verbose:
            for j in range(max(0,k-2),min(len(fn[v]),k+3)):
                f=fn[v][j]; s,st,_=T.get(h(f),('','',''))
                print('      [%d] %s %s %s'%(j,h(f),st,s[:110]))
if __name__=='__main__':
    for a in sys.argv[1:]:
        print('##',a,T.get(a,('',))[0]); q(int(a,16))
