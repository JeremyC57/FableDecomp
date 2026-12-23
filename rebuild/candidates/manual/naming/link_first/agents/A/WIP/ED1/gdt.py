"""gdt.py OBJ GADDR : the deleting destructor(s) ??_G/??_E the object emits against retail's at GADDR (slot 0), and the ??1 it calls against the retail callee; prints EQUAL or the first differing offset, and the call targets"""
import sys,os,struct,re
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
def rd(va,l):
    for i in range(n):
        vs,v,rs,r=struct.unpack_from('<4I',E,so+40*i+8)
        if v<=va-0x400000<v+vs: return E[va-0x400000-v+r:][:l]
    return b''
def fn(p):
    D=open(p,'rb').read(); S,y=coff(p); o={}
    for v in y.values():
        if v['sec']>0 and v['cls']==2 and v['name'].startswith('?'):
            k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); o[v['name']]=(D[pr:pr+sz],[(ra,y[i]['name'],t) for ra,i,t in S[k]['rel']])
    return o
def cmp(F,s,a,seen,d=0,out=None):
    b,R=F[s]; r=rd(a,len(b)); m={x for ra,_,_ in R for x in range(ra,ra+4)}; w=[i for i in range(len(b)) if i not in m and b[i]!=r[i:i+1][0]]
    print('  '*d+'%08x %s %d %s'%(a,s[:80],len(b),'EQUAL' if not w else 'differs +%x'%w[0]))
    if w: return
    for ra,nm,t in R:
        if t!=20: continue
        c=(a+ra+4+struct.unpack_from('<i',r,ra)[0])&0xffffffff
        if nm in F and nm not in seen and d<3: seen.add(nm); cmp(F,nm,c,seen,d+1)
        else: print('  '*(d+1)+'%08x <- %s'%(c,nm[:100]))
if __name__=='__main__':
    F=fn(sys.argv[1])
    for s in [x for x in F if x.startswith('??_G') and (len(sys.argv)<4 or sys.argv[3] in x)]: cmp(F,s,int(sys.argv[2],16),{s})
