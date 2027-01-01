"""sel.py ROW.. : strong functions of the HEAD object and of the stage object (static and pick-any ones left out)"""
import sys,os,struct; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
def sel(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn
    fl=[struct.unpack_from('<I',b,20+oh+40*i+36)[0] for i in range(ns)]; se={}; syms=[]; i=0
    while i<nn:
        r=b[ps+18*i:ps+18*i+18]; n=r[:8]; n=b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0'*4 else n.rstrip(b'\0')
        v,s,ty,sc,na=struct.unpack('<IhHBB',r[8:])
        if sc==3 and na and v==0 and s>0 and n[:1]==b'.': se[s]=b[ps+18*(i+1)+14]
        else: syms.append((n.decode('latin1'),s,ty,sc))
        i+=1+na
    return {n:('static' if sc==3 else 'strong' if not(fl[s-1]&0x1000) or se.get(s)==1 else 'any') for n,s,ty,sc in syms if ty==32 and s>0}
if __name__=='__main__':
    K=os.environ['L']+'/kit_C_STRONG_1/'; H=os.environ['S']+'/lanes/LK2/lp5/obj/'
    for a in A:
        for d,p in (('head',H),('new ',K+'st/on/')):
            if not os.path.exists(p+a+'.obj'): print(a,d,'no object'); continue
            o=sel(p+a+'.obj'); print(a,d,'strong',[(f[:40],'/'.join(sorted(T.get(f,['-'])))[:17]) for f,x in o.items() if x=='strong'],'static',[f[:30] for f,x in o.items() if x=='static' and '$' not in f])
