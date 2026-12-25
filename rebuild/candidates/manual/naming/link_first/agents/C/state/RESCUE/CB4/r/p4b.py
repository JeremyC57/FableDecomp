import re,glob
W='/tmp/claude-0/s/912842151751/scratchpad/'; I=W+'lanes/CB4/in/O_P4/'; T=W+'wt_cb4_t/rebuild/'
def hd(n): return open(T+'include/engine/%s.h'%n).read()
def wr(n,t):
    o=hd(n)
    def f(k): return 'FABLE_STATIC_ASSERT_AT(%d, %s);'%(o[:o.index(k[0])].count('\n')+1,k[1])
    t=re.sub(r'FABLE_STATIC_ASSERT\((.*)\);',f,t); open(I+'hdr/%s.h'%n,'w').write(t)
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
def path(a): return glob.glob(T+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0].split('/rebuild/')[1]
def src(a,t): open(I+'src/%s.cpp'%a,'w').write(t)
def thin(a,leaf,first,unit,why): src(a,'%s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n// TU: %s 0x%s, included below with no code of its own (Option S).\n#include "../%s"\n'%(first,leaf,a.upper(),why,unit.upper(),path(unit)))
G='VC7.1 writes it beside the class table, in the unit of the constructor'
for n,p in (('CEnginePrimitiveChangerManager',''),('CEnginePrimitiveGroupManager',''),('CEnginePrimitiveManagerOcclusionBase','')):
    t=hd(n); d='    virtual ~%s();\n'%n; sw='FABLE_RETAIL_%s_IMPLICIT_DTOR'%n.upper()
    t=one(t,d,'#ifndef %s   // opt-in (%s): both PDBs flag the destructor as compiler-generated\n%s#endif\n'%(sw,{'CEnginePrimitiveChangerManager':'row 0x00BC5570'}.get(n,'row 0x00BC61F0'),d)); wr(n,t)
t=hd('CEngineLayerRenderer')
a='''    CEngineLayerRenderer(EEngineRenderLayer layer, ERenderRenderLayerFlags flags, unsigned long scene_filter_flags)
        : Layer(layer), Flags(flags), SceneFilterFlags(scene_filter_flags) { }
'''
t=one(t,a,'#ifdef FABLE_RETAIL_CENGINELAYERRENDERER_CTOR_DECL   // opt-in: the row 0x00B29720 defines the constructor\n    CEngineLayerRenderer(EEngineRenderLayer layer, ERenderRenderLayerFlags flags, unsigned long scene_filter_flags);\n#else\n'+a+'#endif\n'); wr('CEngineLayerRenderer',t)
t=hd('CEngineLocalDetailGenerator')
a='    virtual unsigned long PeekSceneFilterFlags() const;\n'
t=one(t,a,'''#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS
    // Opt-in (row 0x00B59B60): the destructor, the overrides of slots 1 and 3 (table 0x012A2588) and the members that its constructor sets, with the names of both PDBs. No layout change.
    virtual ~CEngineLocalDetailGenerator();                                                  // slot 0, 0x00B59BE0
    virtual void FrameStart(const CEngineComponentParams& params);                          // slot 1, 0x00B59A30
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams& params);            // slot 3, 0x00B599C0
#endif
'''+a)
a='#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_ZSPRITE_PASS26\n'
t=one(t,a,'''#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS
private:
    struct CRuntimeFadeDistanceModiferTableEntry {
        float DistanceClampMin;
        float DistanceFactor;
    };
    CArray<CLocalDetailObjectCollectionType*> ObjectCollectionTypes;     // +0x0c
    unsigned char _pad_0x18[0xc];                                        // +0x18 (retail has 12 bytes for the 0x40 of Ego_r.pdb; not modelled)
    bool  ZSpriteGenerationEnabled;                                      // +0x24
    long  StippleAlphaMeshBias;                                          // +0x28
    long  RepeatedMeshBatchSize;                                         // +0x2c
    float LocalDetailMaxUpdateTime;                                      // +0x30
    bool  LocalDetailEnabled;                                            // +0x34
    bool  DynamicUpdateEnabled;                                          // +0x35
    long  MinimumFileBlockSize;                                          // +0x38
    CRuntimeFadeDistanceModiferTableEntry RuntimeFadeDistanceModiferTable[8];   // +0x3c
#elif defined(FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_ZSPRITE_PASS26)
''')
t=one(t,'class CEngineInit;\n','class CEngineInit;\n#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS\n#include "engine/CArray.h"\nclass CLocalDetailObjectCollectionType;\n#endif\n'); wr('CEngineLocalDetailGenerator',t)
def head(a): # leading comment block of the landed text
    o=open(T+path(a)).read().split('\n'); k=[]
    for l in o:
        if l.startswith('//'): k.append(l)
        elif l.strip()=='' : continue
        else: break
    return o,k
IM='#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR\n#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS\n'
src('00bc5570','''// CEnginePrimitiveChangerManager::CEnginePrimitiveChangerManager(CArray<CEngineScene*>& scenes) -- base constructor, then add the "EnableChangingPrimitives" console variable
// Leaf: ??0CEnginePrimitiveChangerManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC5570, 62 bytes, thiscall, `ret 4`, no EH frame. Class table 0x012A65D4 (RTTI .?AVCEnginePrimitiveChangerManager@@), 13 slots.
// Callees: CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>&) 0x00BACDB0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   CEnginePrimitiveManager::AddEnableConsoleVariable(const CCharString&) 0x00BACD80 (the Ego_r.pdb name; a retail no-op, `ret 4`).
// Shape (family L115): the literal goes through the implicit const char* -> const CCharString& conversion; the temporary lives in the dead argument slot.
// Destructors: both PDBs flag those of this class, CEnginePrimitiveManager and CEnginePrimitiveRenderUtil as compiler-generated, so the deleting destructor 0x00BC5E10
//   (a thin row on this unit) calls ~CBaseClassNonCopyable 0x0099A300, as retail does.
#define FABLE_RETAIL_CCHARSTRING
'''+IM+'''#define FABLE_RETAIL_CENGINEPRIMITIVECHANGERMANAGER_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveChangerManager.h"

CEnginePrimitiveChangerManager::CEnginePrimitiveChangerManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    AddEnableConsoleVariable("EnableChangingPrimitives");
}
''')
src('00bc61f0','''// CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes) -- the base constructor, then this class's table
// Leaf: ??0CEnginePrimitiveGroupManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC61F0, 25 bytes. Class table 0x012A66AC (13 slots). Name: Ego_r.pdb and FableWin.pdb.
// Callee: CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>&) 0x00B90270.
// Destructors: compiler-generated in both PDBs; the deleting destructor 0x00BC67B0 calls that of the base, 0x00B38590, directly.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
'''+IM+'''#define FABLE_RETAIL_CENGINEPRIMITIVEGROUPMANAGER_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveGroupManager.h"

CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerOcclusionBase(scenes)
{
}
''')
LR='''#define FABLE_RETAIL_CENGINELAYERRENDERER_CTOR_DECL
#include "engine/CEngineLayerRenderer.h"

CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer layer, ERenderRenderLayerFlags flags, unsigned long scene_filter_flags)
    : Layer(layer), Flags(flags), SceneFilterFlags(scene_filter_flags)
{
}
'''
src('00b29720','''// CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer, ERenderRenderLayerFlags, unsigned long) -- the layer, its flags, the scene filter flags and an empty list of components
// Leaf: ??0CEngineLayerRenderer@@QAE@W4EEngineRenderLayer@@W4ERenderRenderLayerFlags@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B29720, 64 bytes, `ret 0Ch`. Class table 0x012A0F04. Name: FableWin.pdb 0x02C99F80 (one PDB). CEngine::Initialise 0x00B26360 has it expanded (0x00B26A51).
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
'''+LR)
o,k=head('00b29780'); i=[j for j,l in enumerate(o) if l.startswith('#')][0]
src('00b29780','\n'.join(l for l in o[:i] if 'Local model:' not in l)+'\n#include "engine/CEngineLayerRenderer.h"\n\nCEngineLayerRenderer::~CEngineLayerRenderer()\n{\n}\n')
def strip(a,cls):
    return
o,k=head('00b7a880')
SW='#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS\n#include "engine/CTriangleStripifier2.h"\n'
src('00b7a880','''// CTriangleStripifierBase::CTriangleStripifierBase() -- the base constructor, then this class's table
// Leaf: ??0CTriangleStripifierBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B7A880, 18 bytes. Class table 0x012A3310: the deleting destructor and one pure virtual function. Callee: CBaseClassNonCopyable 0x0099A2F0.
// Compiler-generated in Ego_r.pdb and FableWin.pdb; written out here, as the definition of the row.
'''+SW.replace('#include','#define FABLE_RETAIL_CTRIANGLESTRIPIFIERBASE_CTOR_DECL\n#include')+'''
CTriangleStripifierBase::CTriangleStripifierBase()
{
}
''')
src('00b7add0','''// CTriangleStripifier2::CTriangleStripifier2() -- the base constructors, then this class's table
// Leaf: ??0CTriangleStripifier2@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B7ADD0, 18 bytes. Class table 0x012A331C (2 slots). Callee: CBaseClassNonCopyable 0x0099A2F0; the constructor of CTriangleStripifierBase is expanded and its store dropped.
// Compiler-generated in Ego_r.pdb and FableWin.pdb; written out here, as the definition of the row.
'''+SW.replace('#include','#define FABLE_RETAIL_CTRIANGLESTRIPIFIER2_CTOR_DECL\n#include')+'''
CTriangleStripifier2::CTriangleStripifier2()
{
}
''')
t=hd('CTriangleStripifier2'); a='class CTriangleStripifierBase : public CBaseClassNonCopyable {\npublic:\n'
t=one(t,a,a+'#ifdef FABLE_RETAIL_CTRIANGLESTRIPIFIERBASE_CTOR_DECL\n CTriangleStripifierBase();                                               // 0x00B7A880, defined by its row\n#endif\n')
a='class CTriangleStripifier2 : public CTriangleStripifierBase {\npublic:\n'
t=one(t,a,a+'#ifdef FABLE_RETAIL_CTRIANGLESTRIPIFIER2_CTOR_DECL\n CTriangleStripifier2();                                                  // 0x00B7ADD0, defined by its row\n#endif\n'); wr('CTriangleStripifier2',t)
o=open(T+path('00b59b60')).read(); k=o[:o.index('struct CEngineBaseGenerator')]; b=o[o.index('CEngineLocalDetailGenerator::CEngineLocalDetailGenerator(bool dynamicUpdate)\n'):]
src('00b59b60',k.replace('// Leaf: ??0CEngineLocalDetailGenerator\n','// Leaf: ??0CEngineLocalDetailGenerator@@QAE@_N@Z\n')+'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS\n#include "engine/CEngineLocalDetailGenerator.h"\n\n'+b)
thin('00b5bb00','??_GCEngineScreenEffectColourFilter@@UAEPAXI@Z',"// CEngineScreenEffectColourFilter::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x012A25CC: run the destructor 0x00B5A0D0, then free the object when flag bit 0 is set",'00b5a0d0','VC7.1 writes it beside the class table, in the unit of the destructor')
nm=[]
for g,c,tab,u,d in (('00bc67b0','CEnginePrimitiveGroupManager','0x012A66AC','00bc61f0','the destructor of the base 0x00B38590'),('00b29760','CEngineLayerRenderer','0x012A0F04','00b29720','the destructor 0x00B29780')):
    thin(g,'??_G%s@@UAEPAXI@Z'%c,"// %s::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table %s: run %s, then free the object when flag bit 0 is set"%(c,tab,d),u,G); nm.append((g,'??_G%s@@UAEPAXI@Z'%c))
nm.append(('00b29720','??0CEngineLayerRenderer@@QAE@W4EEngineRenderLayer@@W4ERenderRenderLayerFlags@@K@Z'))
n=dict(l.split('=',1) for l in open(I+'names.txt').read().split('\n') if l); n.update(nm); open(I+'names.txt','w').write(''.join('%s=%s\n'%q for q in n.items()))
