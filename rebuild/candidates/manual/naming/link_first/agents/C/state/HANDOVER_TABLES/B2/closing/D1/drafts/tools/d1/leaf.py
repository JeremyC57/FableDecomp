"""leaf.py : own function of every kit row in the trial objects (n = kit, h = HEAD): bytes against Fable.exe with the relocated words masked, every call / data target against the known
address of its name, COMDAT selection h -> n; then strong definitions that stand in two objects of the kit (thin rows left out)."""
import sys,struct,re,os,glob,collections
sys.argv=['x','/nonexistent']; exec(open('SDIR/lanes/CB3/d1/slots.py').read().split("bad=0; tot=0")[0])
def b_(va,k):
    for vs,v,rs,rp in sec:
        if v+0x400000<=va<v+0x400000+rs: return E[rp+va-0x400000-v:][:k]
def load(f):
    b=open(f,'rb').read(); ns,_,ps,nsym,os_=struct.unpack_from('<HIIIH',b,2); st=ps+18*nsym; sy=[]; i=0
    def s(x):
        if x[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',x,4)[0]; return b[st+o:b.index(b'\0',st+o)].decode('latin1')
        return x.rstrip(b'\0').decode('latin1')
    while i<nsym:
        r=b[ps+18*i:ps+18*i+18]; v,sn,ty,sc,na=struct.unpack_from('<IhHBB',r,8); sy.append((s(r[:8]),v,sn,sc,b[ps+18*i+18:ps+18*i+36] if na else b'')); sy+=[None]*na; i+=1+na
    SC={}
    for k in range(ns):
        h=20+os_+40*k; sz,rp,rl=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; ch=struct.unpack_from('<I',b,h+36)[0]
        R=[struct.unpack_from('<IIH',b,rl+10*j) for j in range(nr)]; SC[k+1]=[b[rp:rp+sz],[(a,sy[q][0],t) for a,q,t in R],ch,0]
    for y in filter(None,sy):
        if y[3]==3 and y[4] and y[2]>0 and y[1]==0 and SC[y[2]][2]&0x1000 and not SC[y[2]][3]: SC[y[2]][3]=y[4][14]
    return sy,SC
V=S+'/lanes/CB3/nv/vtp/C_CTCTAB_4/'; ok=0; D=collections.defaultdict(list); SELN={0:'strong',1:'NODUPLICATES',2:'ANY',5:'ASSOC'}
gone=collections.Counter()
for r in open(I+'rows.txt').read().split():
    t=open(I+'src/'+r+'.cpp').read(); lf=re.search(r'^// Leaf: *(\S+)',t,re.M)[1]; thin='../src/compiled' in t
    sel={}
    for x in 'hn':
        sy,SC=load(V+x+'/'+r+'.obj')
        cand=[y for y in filter(None,sy) if y[2]>0 and y[3]==2 and (y[0]==lf if x=='n' else True)]
        if x=='h':
            hs=[y for y in cand if y[0]==lf] or [y for y in cand if '('in y[0] or y[0] in names[int(r,16)]]
            sel['h']=SELN.get(SC[hs[0][2]][3]) if hs else '?'; continue
        if not cand: print(r,'NO LEAF',lf); break
        y=cand[0]; code,R,ch,se=SC[y[2]]; sel['n']=SELN.get(se); code=code[y[1]:]; nxt=[z[1]-y[1] for z in filter(None,sy) if z[2]==y[2] and z[1]>y[1] and z[3]==2]; code=code[:min(nxt)] if nxt else code
        ret=b_(int(r,16),len(code)); mask=bytearray(code); rt=bytearray(ret); e=[]
        for a,nm,ty in R:
            a-=y[1]
            if not 0<=a<len(code): continue
            add=struct.unpack_from('<i',code,a)[0]; va=struct.unpack_from('<i',ret,a)[0]
            tgt=(int(r,16)+a+4+va)&0xffffffff if ty==0x14 else (va&0xffffffff); 
            if ty==6: tgt=(tgt-add)&0xffffffff
            ho=set(homes.get(nm,()))
            if tgt not in ho: e.append('%x %s -> %08x known %s'%(a,nm,tgt,['%08x'%q for q in sorted(ho)][:3]))
            mask[a:a+4]=rt[a:a+4]=b'\0\0\0\0'
        eq=mask==rt; ok+=eq
        print(r,'len',len(code),'EQ' if eq else 'DIFF at %x'%next(i for i in range(len(rt)) if rt[i]!=mask[i]),'sel',sel.get('h'),'->',sel['n'],'thin' if thin else '', '| '.join(e))
        if not thin:
            for z in filter(None,sy):
                if z[2]>0 and z[3]==2 and z[0][:1]=='?' and SC[z[2]][3] in (0,1) and SC[z[2]][2]&0x20: D[z[0]].append(r)
print('own functions equal',ok,'; strong functions defined by two files of the kit:',{k:v for k,v in D.items() if len(v)>1})
print('strong functions besides the own one:'); 
for k,v in sorted(D.items(),key=lambda q:q[1]):
    lf=re.search(r'^// Leaf: *(\S+)',open(I+'src/'+v[0]+'.cpp').read(),re.M)[1]
    if k!=lf: print('  ',v,k,['%08x'%q for q in homes.get(k,())])
