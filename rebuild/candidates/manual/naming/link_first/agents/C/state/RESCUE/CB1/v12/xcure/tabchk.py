"""tabchk.py ADDR...: every class table in the draft objects o2/obj: length and each slot's symbol against the name of its home (the draft's Leaf line, else HEAD's census name)"""
import os,sys,re,struct
A=[x for x in sys.argv[1:]]; L=os.environ['L']+'/'; sys.path[:0]=[L+'v12/tb',L+'t']; import slotn as N; from neqx import read
Z=N.Z; U=L+'v12/xcure/'; import glob
lf={}
for f in glob.glob(U+'src/*.cpp'):
    m=re.search(r'^// Leaf: *(\S+)',open(f,encoding='latin-1').read(),re.M)
    if m: lf[os.path.basename(f)[:8]]=m[1]
name=lambda v: lf.get('%08x'%v) or N.leaf('%08x'%v) or '(none)'
byrt={}
for k,v in Z.cls.items():
    if 0 in v: byrt[re.sub(r'^\.\?A[VU]','',k)]=v[0]
eq=lambda a,b:a.replace('??_E','??_G',1)==b.replace('??_E','??_G',1)
for a in A:
    p=U+'obj/%s.obj'%a
    if not os.path.exists(p): print(a,'NOOBJ'); continue
    S,Y=read(p)
    for y in Y:
        if not y[0].startswith('??_7') or y[2]<=0: continue
        k=y[0][4:].split('6B@')[0]; t=byrt.get(k); s=S[y[2]]
        if not t: print(a,'  table without RTTI match',y[0]); continue
        r={(o-y[1])//4:n for o,n,ty in s[2] if o>=y[1]}; e=Z.slots(t); bad=[]
        while len(e)>(max(r)+1 if r else 0) and name(e[-1])=='(none)' and e[-1]!=0xbfea08 and (e[-1]&0xff00ff00)==0 or e and e[-1]%16 and name(e[-1])=='(none)' and len(e)>(max(r)+1 if r else 0): e=e[:-1]   # text behind the table
        n=max(r)+1 if r else 0
        for i in range(max(n,len(e))):
            w=name(e[i]) if i<len(e) and e[i]!=0xbfea08 else ('__purecall' if i<len(e) else '-'); g=r.get(i,'-')
            if not eq(g,w): bad.append('      slot %d %s: ours %s home %s'%(i,'%08x'%e[i] if i<len(e) else '-',g[:110],w[:110]))
        print(a,'%08x'%t,y[0],'ours %d exe %d %s'%(n,len(e),'OK' if not bad and n==len(e) else 'WRONG'))
        if bad: print('\n'.join(bad[:12]))
