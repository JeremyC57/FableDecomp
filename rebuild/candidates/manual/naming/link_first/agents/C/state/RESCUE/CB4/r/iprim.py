# in/O_PT4: the CreateInternalPrimitive functions write the whole class tables of their primitives. Run from $S/wt_coord
import re,glob,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=L+'in/O_PT4/'; O=K+'src/'; H=K+'hdr/'
os.makedirs(O,exist_ok=True); os.makedirs(H,exist_ok=True)
def P(r): return glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]
def row(r): return open(P(r)).read().replace('\r\n','\n')
def hd(n): return open(f'rebuild/include/engine/{n}.h').read().replace('\r\n','\n')
D=lambda s:''.join(f'#define {x}\n' for x in s)
B=['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE','FABLE_RETAIL_CIVCOUNTEDPOINTER']
NEW='void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A\n'
def ed(n,subs):
    t=hd(n)
    for a,b in subs:
        assert t.count(a)==1,(n,a[:70],t.count(a)); t=t.replace(a,b)
    open(H+n+'.h','w').write(t)
def ctor(C,args,row): return f'''#ifdef FABLE_RETAIL_{C.upper()}_CTOR
    // Opt-in: the constructor, expanded in 0x{row.upper()}. No layout change.
    {C}() : CEngineInternalPrimitiveBase({args}) {{ }}
#endif
'''
I='CEngineInternalPrimitive'
def after(C,key,args,row,extra=()):
    ed(C,[(key,key+ctor(C,args,row))]+list(extra))
def pin(n):   # line-number asserts: keep the old numbers
    old=hd(n).split('\n'); t=open(H+n+'.h').read().split('\n'); pos={}
    for i,l in enumerate(old,1):
        if l.startswith('FABLE_STATIC_ASSERT('): pos.setdefault(l,[]).append(i)
    out=[]
    for l in t:
        if l in pos and pos[l]: l=l.replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({pos[l].pop(0)}, ',1)
        out.append(l)
    open(H+n+'.h','w').write('\n'.join(out))
after(I+'2DSprite','    virtual unsigned long GetRenderLayerMask() const;   // slot 28 0x00BACEB0\n#endif\n','0x22, 0x80000000','00bacfd0'); pin(I+'2DSprite')
after(I+'2DClockSprite','    virtual unsigned long GetRenderLayerMask() const;   // slot 28 0x00BACEC0\n#endif\n','0x23, 0x80000000','00bacfd0'); pin(I+'2DClockSprite')
for n,a in (('Light','15, 1'),('ShadowedSpotLight','16, 1')):
    t=hd(I+n); m=re.search(r'    virtual unsigned long GetRenderLayerMask\(\) const; +// slot 28 [^\n]*\n',t); after(I+n,m[0],a,'00b44eb0'); pin(I+n)
def newhdr(C,r,table,args,cr,drop=()):   # class text of the landed deleting destructor -> new shared header
    t=row(r); i=t.index('class '+C+' :'); j=t.index('\n',t.index('FABLE_STATIC_ASSERT(sizeof('+C))+1; c=t[i:j]
    inc=[x for x in re.findall(r'#include "[^"]*"\n',t[:i])]
    c=c.replace('public:\n','public:\n    '+C+'()'+args+'\n',1)
    open(H+C+'.h','w').write(f'''#ifndef FABLE_ENGINE_{C.upper()}_H
#define FABLE_ENGINE_{C.upper()}_H
// {C}: names and members of Ego_r.pdb and FableWin.pdb, base classes from the RTTI of Fable.exe; class table 0x{table.upper()}, the slots without a number are the base's.
// Needs the switches of engine/CEngineInternalPrimitiveBase.h that make it the class with its virtual functions (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED).
{''.join(inc)}
{c}#endif // FABLE_ENGINE_{C.upper()}_H
''')
    k=t.index('namespace {',j-1); pre=t[:i]
    for x in inc: pre=pre.replace(x,'')
    open(O+r+'.cpp','w').write(pre.rstrip('\n')+f'\n#include "engine/{C}.h"\n\n'+t[k:])
newhdr(I+'WeatherMask','00bb6ca0','012a570c',' : CEngineInternalPrimitiveBase(0x1f, 0x200000) { }          // expanded in 0x00BB6A50','')
newhdr(I+'Decal','00bbbb80','012a5ae4',' : CEngineInternalPrimitiveBase(0x28, 0x4000) { }            // expanded in 0x00BBA440','')
newhdr(I+'Line','00bc99c0','012a68f4',' : CEngineInternalPrimitiveBase(6, 0x2000000) { }            // expanded in 0x00BC7E50','')
a='''#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_CTOR
'''
ed(I+'Sprite',[(a,'''#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR
protected:
    // Opt-in: FableWin.pdb ??0CEngineInternalPrimitiveSprite@@IAE@W4EEnginePrimitiveType@@K@Z, for the derived flare sprite; expanded in 0x00BCDF50. No layout change.
    CEngineInternalPrimitiveSprite(EEnginePrimitiveType type, unsigned long flags) : CEngineInternalPrimitiveBase(type, flags) { }
public:
#endif
'''+a)]); pin(I+'Sprite')
newhdr(I+'FlareSprite','00bce340','012a6ba4',' : CEngineInternalPrimitiveSprite(ENGINE_PRIMITIVE_FLARE_SPRITE, 0xc00000) { FlareVisibilityTestHandle = 0xffffffff; FadeIn = 0.0f; }   // expanded in 0x00BCDF50','')
def conv(r,sw,inc,marks=(),keep=None,body=None):
    t=row(r); i=t.index(NEW.split('(')[0]); c=t[:i]; k=t.index('CEngineInternalPrimitiveBase* CEngine',i); k=t.index('\n',t.rindex('}',0,k))+1 if False else k
    m=t[i:k]; tail=''.join(x+'\n' for x in m.split('\n') if x.startswith(('#define','#include')) and 'EEnginePrimitiveType.h' not in x)
    e=re.search(r'enum EEnginePrimitiveType; .*?\n};\n',m,re.S); tail+=('\n'+e[0] if e else '')
    c=c.replace("   The primitive class keeps HEAD's row-local model (unchanged).",'').replace("//   The primitive class keeps HEAD's row-local model (unchanged). Was",'//   Was').replace("//   The two primitive classes keep HEAD's row-local models (unchanged). Was",'//   Was')
    open(O+r+'.cpp','w').write(c+NEW+'\n'+D(B+sw)+''.join(f'#include "engine/{x}.h"\n' for x in inc)+tail+'\n'+t[k:])
conv('00bacf90',['FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_CTOR'],[I+'Sprite'])
conv('00bacfd0',['FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE_CTOR','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE_CTOR'],[I+'2DSprite',I+'2DClockSprite'])
G=['FABLE_RETAIL_C3DVECTOR','FABLE_RETAIL_C3DBOUNDINGBOX','FABLE_RETAIL_C3DBOUNDINGSPHERE','FABLE_RETAIL_CMATRIX3X4']
conv('00bb6a50',G,[I+'WeatherMask'])
conv('00bba440',['FABLE_RETAIL_C2DVECTOR','FABLE_RETAIL_C3DVECTOR','FABLE_RETAIL_CRIGHTHANDEDSET'],[I+'Decal'])
conv('00bc7e50',['FABLE_RETAIL_C3DVECTOR'],[I+'Line'])
p=O+'00bce340.cpp'; x=open(p).read(); a='#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL\n'; assert a in x; open(p,'w').write(x.replace(a,a+'#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR\n'))
conv('00bcdf50',['FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR'],[I+'FlareSprite'])
conv('00b44eb0',['FABLE_RETAIL_CENGINEINTERNALPRIMITIVELIGHT_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVELIGHT_CTOR','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESHADOWEDSPOTLIGHT_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESHADOWEDSPOTLIGHT_CTOR'],[I+'Light',I+'ShadowedSpotLight'])

# CEngineInternalPrimitiveBase 0x00B8FF00: class table 0x012A3D7C, 28 slots
t=row('00b8ff00'); i=t.index('class CEngineSceneGridCell;'); k=t.index('CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long renderLayerMask)\n')
c=t[:i]; a=' Members are the PDB names (engine/CEngineInternalPrimitiveBase.h: opaque bitfield group\n// there, so the class is modelled locally with real types).'; assert a in c; c=c.replace(a,' The class is that of engine/CEngineInternalPrimitiveBase.h.')
b=t[k:].replace('InterpolationSet = 0;','InterpolationSet = (EEngineInterpolationSet)0;')
open(O+'00b8ff00.cpp','w').write(c+D([x for x in B if 'HANDLE' not in x]+['FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR','FABLE_RETAIL_CENGINESCENEGRIDPOS_INLINE','FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR'])+'#include "engine/CEngineInternalPrimitiveBase.h"\n\n// Fable.exe expands it here; it has no copy of its own (FableWin.pdb ??0CEnginePersistentPrimitiveBase@@QAE@J@Z).\ninline CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long type)\n    : Type(type)\n{\n}\n\n'+b)
# CEngineInternalPrimitiveGroup 0x012A66E4
ed(I+'Group',[('public:\n    virtual void ClearChildPrimitive(unsigned long);\n',"""public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_CTOR
    // Opt-in: ??0CEngineInternalPrimitiveGroup@@QAE@XZ (Ego_r.pdb and FableWin.pdb), expanded in 0x00BC64F0. No layout change.
    CEngineInternalPrimitiveGroup() : CEngineInternalPrimitiveOcclusionBase(1, 0), PrimitiveFlags(0) { SetPostRenderEnable(true); }
#endif
    virtual void ClearChildPrimitive(unsigned long);
""")])
open(O+'00bc67d0.cpp','w').write("""// CEngineInternalPrimitiveGroup::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCEngineInternalPrimitiveGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC67D0, slot 0 of the class table 0x012A66E4. Callees: ~CArray<CEnginePrimitiveHandle> 0x00AF7210, ~CEngineInternalPrimitiveOcclusionBase 0x00B9C660.
// TU: VC7.1 writes it with the class table, in the unit of 0x00BC64F0, included below with no code of its own (Option S).
#include "../src/compiled/00/bc/CEnginePrimitiveGroupManager_CreateInternalPrimitive_00bc64f0.cpp"
""")
conv('00bc64f0',['FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEGROUP','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_CTOR','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETPOSTRENDERENABLE'],[I+'Group'])
# CEngineInternalPrimitiveParticleGroup 0x012A59D4
ed(I+'ParticleGroup',[("""#ifdef FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
protected:
    CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType,unsigned long);
#endif
    TPrimitiveList Primitives;
""","""#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_CTOR
public:
    // Opt-in: FableWin.pdb ??0CEngineInternalPrimitiveParticleGroup@@QAE@XZ, expanded in 0x00BBCEB0. Forced: plain inline leaves it out of line.
    FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup() : CEngineInternalPrimitiveBase(ENGINE_PRIMITIVE_PARTICLE_GROUP, 0x80000) { }
#endif
#ifdef FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
protected:
    CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType,unsigned long);
#endif
    TPrimitiveList Primitives;
""")]); pin(I+'ParticleGroup')
t=row('00bbceb0'); i=t.index('void* __cdecl operator new'); c=t[:i].replace('#include "fable_compiler.h"\n','').replace(' The primitive classes keep HEAD\'s row-local models\n//   (unchanged). Was',' Was')
PG=re.search(r'#define FABLE_RETAIL_PARTICLE.*?#include "engine/CEngineInternalPrimitiveParticleGroup.h"\n',row('00bba1e0'),re.S)[0]
k=t.index('CEngineInternalPrimitiveBase* CEnginePrimitiveManagerParticleGroup::Create')
open(O+'00bbceb0.cpp','w').write(c+'#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS\n#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_CTOR\n#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_CTOR\n'+PG.replace('#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n','')+'#include "engine/CEnginePrimitiveManagerParticleGroup.h"\n'+NEW+'\n'+t[k:].replace('(0x18, 0x80000)',''))
open(O+'00bbceb0.cpp','w').write(open(L+'r/iprim_00bbceb0.cpp').read())   # finished by hand (list constructor for size, scaffold)
for r in ('00b3acf0','00bcde40'):   # destructors: the root is the shared class (table 0x012354D0, two slots)
    x=row(r); n=re.search(r'class CIVCountedPointeeBase \{ public:.*?\n\};\n',x,re.S)[0]
    x=x.replace(n,'#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "rebuild_abi.h"\n#include "engine/CIVCountedPointeeBase.h"                // the root, table 0x012354D0: deleting destructor 0x004664E0, Delete 0x0042D930\n')
    if r=='00b3acf0':
        x=x.replace('template <class T> class CIVCountedPointer { public:','template <class T> class CIVCountedPointer { public:',1)
    else:
        a='    float FallOffTime;                             // +0x78\n    virtual void v00();\n'; assert a in x
        x=x.replace(a,'    float FallOffTime;                             // +0x78\n').replace('unsigned char _pad_04[0x58];','unsigned char _pad_08[0x54];')
    open(O+r+'.cpp','w').write(x)
open(K+'rows.txt','w').write('\n'.join(sorted(f[:8] for f in os.listdir(O)))+'\n'); open(K+'names.txt','w').write('00bc67d0=??_GCEngineInternalPrimitiveGroup@@UAEPAXI@Z\n')
print(open(K+'rows.txt').read().split())
