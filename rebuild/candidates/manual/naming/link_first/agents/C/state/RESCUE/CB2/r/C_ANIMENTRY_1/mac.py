# mac.py ROW DEFS.. : macro forms for the release in CAnimationEntry.h, tried for one row
import os,sys,subprocess
sys.argv,av=['x',''],sys.argv; A=os.environ['L']+'/r/C_ANIMENTRY_1/'; H=A+'inc/engine/CAnimationEntry.h'; o=open(H,encoding='latin-1').read()
a='if (Object) { CIVCountedPointeeBase* object = Object; if (object->Release() == 0) object->Delete(); Object = 0; }'; assert o.count(a)==1
F={'k1':'const CIVCountedPointeeBase* object = Object; if (object) { if (object->Release() == 0) object->Delete(); Object = 0; }',
'k2':'if (Object) { const CIVCountedPointeeBase* object = Object; if (object->Release() == 0) object->Delete(); Object = 0; }',
'k3':'const CIVCountedPointeeBase* object = Object; if (object) { if (--object->IVRefCount == 0) object->Delete(); Object = 0; }',
'k4':'const CIVCountedPointeeBase* object = Object; if (object) { unsigned long& count = object->IVRefCount; if (--count == 0) object->Delete(); Object = 0; }'}
try:
    for k,v in F.items():
        open(H,'w',encoding='latin-1').write(o.replace(a,v)); print(k,end=' ',flush=True); r=subprocess.run(['python3',A+'cmpown.py',os.environ.get('TT','a'),av[1]],capture_output=True,text=True); print(r.stdout.strip()[:20],r.stdout.strip()[-60:],flush=True)
finally: open(H,'w',encoding='latin-1').write(o)
