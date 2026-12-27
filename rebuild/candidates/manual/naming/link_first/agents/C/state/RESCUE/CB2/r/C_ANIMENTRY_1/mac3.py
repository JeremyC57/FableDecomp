import os,sys,subprocess
A=os.environ['L']+'/r/C_ANIMENTRY_1/'; H=A+'inc/engine/CAnimationEntry.h'; o=open(H,encoding='latin-1').read()
d='#pragma optimize("s", on)\ninline CAnimationEntry::~CAnimationEntry() {}\n#pragma optimize("", on)\n'; assert o.count(d)==1
m='if (Object) { CIVCountedPointeeBase* object = Object; if (object->Release() == 0) object->Delete(); Object = 0; }'
M2='CIVCountedPointeeBase* object = Object; if (object) { if (--object->IVRefCount == 0) object->Delete(); Object = 0; }'
F={'y1 no pragma':lambda t:t.replace(d,'inline CAnimationEntry::~CAnimationEntry() {}\n'),
'y2 no pragma, M2':lambda t:t.replace(d,'inline CAnimationEntry::~CAnimationEntry() {}\n').replace(m,M2),
'y3 M2 direct dtor':lambda t:t.replace(m,M2).replace('~CIVCountedPointer() { Release(); }','~CIVCountedPointer() { FABLE_CANIMATIONENTRY_RELEASE_COMPONENTS }'),
'y4 plain inline':lambda t:t.replace(m,M2).replace('template<> FABLE_FORCEINLINE void CIV','template<> inline void CIV').replace('template<> FABLE_FORCEINLINE CIV','template<> inline CIV'),
'y5 M2 cast':lambda t:t.replace(m,'CIVCountedPointeeBase* object = Object; if (object) { if (--(long&)object->IVRefCount == 0) object->Delete(); Object = 0; }')}
try:
    for k,f in F.items():
        u=f(o); assert u!=o,k; open(H,'w',encoding='latin-1').write(u); print(k,end=' ',flush=True); r=subprocess.run(['python3',A+'cmpown.py','a']+sys.argv[1:],capture_output=True,text=True); print([x[:25]+x[-50:] for x in r.stdout.strip().split('\n')],flush=True)
finally: open(H,'w',encoding='latin-1').write(o)
