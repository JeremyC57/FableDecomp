"""copyck.py HEADOBJ NEWOBJ LEAF : functions the new object defines besides LEAF whose name has a home (self_symbols) and whose bytes are not retail's there (address fields masked); 'gained' when HEAD's object lacks it or has other bytes. Prints home, name, sizes, used/unused"""
import os,sys,struct
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); from objeq_rename import coff
_H=None
def homes():
    global _H
    if _H is None:
        _H={}
        for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>1: _H.setdefault(q[1],q[0])
    return _H
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
def ex(va,l):
    for i in range(n):
        vs,v,rs,r=struct.unpack_from('<4I',E,so+40*i+8)
        if v<=va-0x400000<v+vs: return E[va-0x400000-v+r:][:l]
def funcs(p):
    D=open(p,'rb').read(); S,y=coff(p); o={}
    for v in y.values():
        if v['sec']>0 and v['cls']==2:
            k=v['sec']-1; h=20+40*k; ch=struct.unpack_from('<I',D,h+36)[0]
            if not ch&0x20: continue
            sz,pr=struct.unpack_from('<II',D,h+16); b=bytearray(D[pr:pr+sz]); r=[]
            for ra,i,t in S[k]['rel']: b[ra:ra+4]=b'\0'*4; r.append((ra,y[i]['name']))
            o[v['name']]=(bytes(b),r)
    return o
def tabrefs(p):
    """names that the data of the object refers to (class tables; ??_E stands for ??_G, main 2026-12-24)"""
    S,y=coff(p); code={v['sec'] for v in y.values() if v['sec']>0 and v['type']==0x20} if 'type' in next(iter(y.values())) else set(); o=set()
    D=open(p,'rb').read()
    for k in range(len(S)):
        if struct.unpack_from('<I',D,20+40*k+36)[0]&0x02000020 or D[20+40*k:28+40*k].startswith(b'.debug'): continue
        for ra,i,t in S[k]['rel']:
            n=y[i]['name']; o.add(n); o.add(n.replace('??_E','??_G',1))
    return o
def check(head,new,leaf):
    T=tabrefs(new)
    H=funcs(head) if os.path.exists(head) else {}; N=funcs(new); r=[]
    for s,(b,rel) in N.items():
        if s==leaf or s not in homes(): continue
        a=homes()[s]; x=bytearray(ex(int(a,16),len(b)) or b'')
        for ra,_ in rel: x[ra:ra+4]=b'\0'*4
        if bytes(x)!=b and H.get(s)!=(b,rel): r.append((a,s,len(b),s in T or any(s==q[1] for f,(c,re_) in N.items() if f!=s for q in re_)))
    return r
if __name__=='__main__':
    for x in check(*sys.argv[1:4]): print(*x)
