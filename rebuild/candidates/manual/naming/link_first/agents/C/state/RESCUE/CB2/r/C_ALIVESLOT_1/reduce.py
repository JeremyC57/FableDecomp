# reduce.py NAME ADDR ORDER : drop every switch and include of v/NAME.cpp whose loss leaves the object the same -> v/NAME_r.cpp
import sys,re,subprocess,struct,os
R=os.path.dirname(os.path.abspath(__file__))+'/'; S='/tmp/claude-0/s/912842151751/scratchpad/'
n=sys.argv[1]
def obj(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; st,k=struct.unpack_from('<II',d,8); sb=st+18*k; opt=struct.unpack_from('<H',d,16)[0]
    def nm(o): return d[sb+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')
    syms={};i=0;byse={}
    while i<k:
        o=st+18*i; v,se,t,c,a=struct.unpack_from('<IhHBB',d,o+8); syms[i]=(nm(o),v,se)
        if c==2 and se>0: byse.setdefault(se,[]).append((nm(o),v))
        i+=1+a
    r=set()
    for j in range(ns):
        o=20+opt+40*j; name=d[o:o+8].rstrip(b'\0'); sz,rp,rl=struct.unpack_from('<III',d,o+16); nr=struct.unpack_from('<H',d,o+32)[0]
        if name.startswith(b'.debug') or name==b'.drectve': continue
        rel=[]
        for q in range(nr):
            va,sy,ty=struct.unpack_from('<IIH',d,rl+10*q); s=syms[sy]; rel.append((va,ty,re.sub(rb'\$(SG|L|T)\d+',b'$',s[0])))
        r.add((name,d[rp:rp+sz] if rp else sz,tuple(rel),tuple(byse.get(j+1,()))))
    return r
def cc(t):
    p=R+'v/%s_q.cpp'%n; open(p,'w').write(t); o=R+'v/%s_q.obj'%n
    if os.path.exists(o): os.remove(o)
    subprocess.run(['bash','-c','. %slanes/CB2/e.sh; cd %swt_cb2_h; timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py %s %s -I%sinc -I$PWD/rebuild/include </dev/null >/dev/null 2>&1'%(S,S,p,o,R)])
    return obj(o) if os.path.exists(o) else None
t=open(R+'v/%s.cpp'%n).read(); base=cc(t); assert base
L=t.split('\n'); i=0; gone=[]
for x in [x for x in L if x.startswith('#include')]+[x for x in L if x.startswith('#define FABLE_RETAIL')]:
    M=[y for y in L if y!=x]
    if cc('\n'.join(M))==base: L=M; gone.append(x.split()[1])
open(R+'v/%s_r.cpp'%n,'w').write('\n'.join(L)); print(n,'gone',len(gone),' '.join(g.replace('FABLE_RETAIL_','') for g in gone)); print('  left',sum(x.startswith('#') for x in L))
