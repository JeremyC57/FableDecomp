from lib import *
VX=pickle.load(open('vx.pkl','rb'));dr,_=pickle.load(open('refs.pkl','rb'))
starts=sorted(VX)
R=[r['address'] for r in rows if r['current_self']=='_Compare@8']
tab=collections.defaultdict(dict);
for a in R:
    for s,x in dr[int(a,16)]:
        if s!='.rdata' or not 0x12b1000<x<0x12b9000:continue
        v=starts[bisect.bisect_right(starts,x)-1];tab[v][(x-v)//4]=a
if __name__=='__main__':
    for v in sorted(tab):
        print('VT %08x'%v,'slots',{k:tab[v][k] for k in sorted(tab[v])})
        for i in range(0,5):
            h='%08x'%u(v+4*i);print('    s%d %s%s %s'%(i,h,'*' if h in R else '',SELF.get(h,'')[:110]))
        for f in sorted(VX[v]):h='%08x'%f;print('     ref',h,(SELF.get(h) or '')[:130],'| MAP',M.get(h,{}).get('name','')[:100],'| CAND',(CAND.get(h,['',''])[1])[:60])
