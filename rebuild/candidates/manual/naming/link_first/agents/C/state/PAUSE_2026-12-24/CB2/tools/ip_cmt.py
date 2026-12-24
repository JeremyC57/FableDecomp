import glob,re,os
S6='00bbea70 00bc3410 00bb8690 00bc1420 00bc4cd0 00be1a00'.split()
SYM='??0?$_List_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z'
PA='// Pick-any: %s -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x0053DCD0\'s copy (EXTRA_RULES 2026-12-18 pick-any debt)\n'%SYM
MD='// Model: the primitives are the shared headers\' classes with their retail virtual functions and compiler-made destructors; only the constructor bodies, expanded in retail, are defined here.\n'
names={'00bbea70':'ParticleSpriteTrailGroup','00bc3410':'ParticleMeshGroup','00be1a00':None}
thin=['00bbf180','00bc2240','00bc3be0','00bc53e0','00be1b30','00bb9960','00bc2100','00bc5320']
def src(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
for a in S6:
    f=src(a); t=open(f,newline='').read()
    L=t.split('\n'); i=next(k for k,l in enumerate(L) if not l.startswith('//'))
    h=[l for l in L[:i] if not re.match(r'// (Plan phase [34]|Layout: shared base|Pick-any:|Model: )',l)]
    c=names.get(a)
    if a in('00bbea70','00bc3410') and not any(l.startswith('// Leaf:') for l in h):
        h.insert(1,'// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManager%s@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z'%c)
    h+= [MD.rstrip('\n'),PA.rstrip('\n')]
    open(f,'w',newline='').write('\n'.join(h+L[i:]))
for a in thin:
    f=src(a); t=open(f,newline='').read()
    if 'Pick-any:' not in t: t=t.replace('#include "../',PA+'#include "../',1)
    open(f,'w',newline='').write(t)
f=src('00bc7a00'); t=open(f,newline='').read()
t=t.replace('// Naming: was ??1CEngineInternalPrimitive2DText@@UAE@XZ on a row-local class model.\n','// Naming: was ??1CEngineInternalPrimitive2DText@@UAE@XZ, concluded from the caller alone; the string is a member of CEngineInternalPrimitiveText.\n'); open(f,'w',newline='').write(t)
