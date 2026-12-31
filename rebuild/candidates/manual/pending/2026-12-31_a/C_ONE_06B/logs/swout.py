"""swout.py PART PAIRS : each control taken out once. PAIRS lines ADDR<TAB>text of the line (substring). Prints own function size, targets equal, and named copies whose bytes change."""
import sys,os,glob,shutil,subprocess,re; sys.path.insert(0,'.')
part,pf=sys.argv[1:3]; sys.argv=['x']
from chk import *
P=[l.rstrip('\n').split('\t') for l in open(pf) if '\t' in l]; R={}
for a,s in P: R.setdefault(a,[]).append(s)
import struct
def allf(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; d={}
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and ty==0x20 and c==2:
            sz,rp=struct.unpack_from('<II',b,20+oh+40*(s-1)+16); d[nm.decode('latin1')]=(sz,b[rp:rp+sz])
        i+=1+a
    return d
def tree(st):   # the whole include tree with the part's headers on top (a header of HEAD's folder takes its neighbours from there)
    shutil.rmtree(st,ignore_errors=True); os.makedirs(st+'/rebuild'); subprocess.check_call(['cp','-rs',W+'rebuild/include',st+'/rebuild/include']); subprocess.check_call(['cp','-r','--remove-destination','w/%s/rebuild/include/.'%part,st+'/rebuild/include'])
tree('w/swb')
for a in R: p,=glob.glob('w/%s/rebuild/src/compiled/*/*/*%s.cpp'%(part,a)); q='w/swb'+p[len('w/'+part):]; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(p,q)
open('w/swb/rows','w').write('\n'.join(R)+'\n'); subprocess.run(['python3','-B','sample.py','w/swb/rows','w/swb','w/swb/on'],capture_output=True)
for k in range(max(map(len,R.values()))):
    st='w/swo'; tree(st); rows=[]
    for a,L in R.items():
        if k>=len(L): continue
        p,=glob.glob('w/%s/rebuild/src/compiled/*/*/*%s.cpp'%(part,a)); t=open(p,encoding='latin1',newline='').read(); ls=t.split('\n'); m=[i for i,l in enumerate(ls) if L[k] in l and l.lstrip().startswith('#')]
        assert len(m)==1,(a,L[k],len(m)); ls[m[0]]=''
        q=st+p[len('w/'+part):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write('\n'.join(ls)); rows.append(a)
    open(st+'/rows','w').write('\n'.join(rows)+'\n'); subprocess.run(['python3','-B','sample.py',st+'/rows',st,st+'/on'],capture_output=True)
    for a in rows:
        o=st+'/on/obj/%s.obj'%a
        if not o or not os.path.exists(o): print(a,R[a][k],'DOES NOT COMPILE'); continue
        x,y=allf('w/swb/on/obj/%s.obj'%a),allf(o); df=[(n[:60],x[n][0],y[n][0]) for n in x if n in y and x[n]!=y[n]]; print(a,R[a][k],'| changed',df[:4],len(df),'| gone',len(set(x)-set(y)),'new',[n[:50] for n in sorted(set(y)-set(x))][:3])
