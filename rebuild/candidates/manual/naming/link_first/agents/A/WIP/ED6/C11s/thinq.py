# HOME:ROW.. : is the row's own function in the home's object (and back), equal to Fable.exe? selection of both
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
def load(a):
    for d in ('w/T10/ho','/tmp/x'): pass
    p=S+'/lanes/LK2/lp5/obj/%s.obj'%a; o=Ob(p); b=open(p,'rb').read(); ps,nn=struct.unpack_from('<II',b,8); o.sel={}; i=0
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in o.sel: o.sel[sc]=b[q+32]
        i+=1+ax
    return o
def has(o,a):
    f=LEAF.get(a); f=f if f in o.fn else next((x for x in o.fn if f and x.startswith(f+'@')),None)
    return '-' if f is None else '%s/sel%d%s'%(compare(o,f,a)[0],o.sel.get(o.fn[f][0],0),'(static)' if o.fn[f][2]==3 else '')
def thin(a):
    s=open(W+P[a],encoding='latin1').read(); m=re.search(r'#include "[^"]*src/compiled/([^"]*)"',s); return m and m.group(1)[-12:-4]
P={p[-12:-4]:p for p in open('w/J/cpps.txt').read().split()}
if __name__=='__main__':
    for x in A:
        h,r=x.split(':'); oh,orr=load(h),load(r); print(h,r,'| home obj: home',has(oh,h),'row',has(oh,r),'| row obj: home',has(orr,h),'row',has(orr,r),'| thin of',thin(h),thin(r),'|',LEAF.get(r,'')[:70])
