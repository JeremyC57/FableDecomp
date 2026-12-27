import os,sys,subprocess
A=os.environ['L']+'/r/C_ANIMENTRY_1/'; H=A+'inc/engine/CIVCountedPointeeBase.h'
o=open(os.environ['S']+'/wt_coord/rebuild/include/engine/CIVCountedPointeeBase.h',encoding='latin-1').read(); a='#elif defined(FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES)\n'; assert o.count(a)==1
F={'r1':'long Release() const { unsigned long& count = IVRefCount; if (--count == 0) { Delete(); return 0; } return count; }',
'r2':'long Release() const { unsigned long* count = &IVRefCount; if (--*count == 0) Delete(); return 0; }',
'r3':'__forceinline static bool Dec(unsigned long& count) { return --count == 0; }\n    long Release() const { if (Dec(IVRefCount)) { Delete(); return 0; } return IVRefCount; }',
'r5':'__forceinline static bool Dec(unsigned long& count) { return --count == 0; }\n    void Release() const { if (Dec(IVRefCount)) Delete(); }',
'r6':'void Release() const { if (--IVRefCount == 0) Delete(); }',
'r4':'__forceinline static bool Dec(unsigned long& count) { return --count == 0; }\n    __forceinline long Release() const { if (Dec(IVRefCount)) Delete(); return 0; }'}
src=open(A+'v/005e3c60_a.cpp').read()
M=open(A+'inc/engine/CAnimationEntry.h',encoding='latin-1').read(); m='|| defined(FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT)'
try:
    open(A+'inc/engine/CAnimationEntry.h','w',encoding='latin-1').write(M.replace(m,m+' || defined(TT)').replace('if (Object) { Object->Release(); Object = 0; }   // the pointee','CIVCountedPointeeBase* object = Object; if (object) { object->Release(); Object = 0; }   // the pointee'))
    open(A+'v/005e3c60_r.cpp','w').write('#define TT\n'+src)
    for k,v in F.items():
        open(H,'w',encoding='latin-1').write(o.replace(a,'#elif defined(TT)\n    '+v+'\n'+a)); print(k,end=' ',flush=True); r=subprocess.run(['python3',A+'cmpown.py','r','005e3c60'],capture_output=True,text=True); print(r.stdout.strip()[:20],r.stdout.strip()[-60:],r.stderr[-200:],flush=True)
finally:
    os.unlink(H); open(A+'inc/engine/CAnimationEntry.h','w',encoding='latin-1').write(M)
