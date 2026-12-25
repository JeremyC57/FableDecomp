# in/O_PRIMMAN: the primitive managers' constructors and destructors on the shared headers, whole class tables
import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; src=open(L+'r/shader1.py').read()
exec(src[:src.index('for C,UP,cto')]); K=L+'in/O_PRIMMAN/'; H=K+'hdr/'; O=K+'src/'
i=src.index('def cut('); exec(src[i:src.index("GD='FABLE")]); GD='FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE'
src2=open(L+'r/ldet.py').read(); i=src2.index('def thin('); exec(src2[i:src2.index('SD=')]); SD="`scalar deleting destructor'(unsigned int)"
def body(r,a):
    t=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n'); return t[t.index('\n'+a)+1:]
SHD=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CVERTEXSHADER','FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY','FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY',GD,'FABLE_RETAIL_CVERTEXBUFFERWIN32','FABLE_RETAIL_CMOVABLERESOURCE','FABLE_RETAIL_CINDEXBUFFER','FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS']
ed('CEnginePrimitiveManagerDecal.h',[('#include "engine/CEnginePrimitiveManager.h"\n','''#include "engine/CEnginePrimitiveManager.h"
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#endif
'''),
('    virtual ~CEnginePrimitiveManagerDecal();\n','''#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS   // implicit in retail: 0x00BBBBC0 stores no class table of its own
    virtual ~CEnginePrimitiveManagerDecal();
#endif
'''),
('    unsigned char Unmodeled_0xc[','''#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS
    // Opt-in (rows 0x00BBA480 and 0x00BBBBC0): the members with their types, names and offsets of Ego_r.pdb.
    CVertexBufferWin32 MeshDecalVertexBuffer;                   // +0x0c
    CIndexBuffer       MeshDecalIndexBuffer;                    // +0x40
    unsigned long      PointLightShaderIndex[6];                // +0x54
    CVertexShader      LandscapeDecalVertexShader[3];           // +0x6c
    CVertexShader      MeshDecalVertexShader[3];                // +0x84
    CVertexShader      MeshDecalTwoPassStencilVertexShader;     // +0x9c
    CVertexShader      MeshDecalOnePassStencilVertexShader;     // +0xa4
    CVertexShader      MeshDecalStencilClearVertexShader;       // +0xac
    CPixelShader       LandscapeDecalPixelShader;               // +0xb4
    CPixelShader       MeshDecalPixelShader;                    // +0xbc
    CPixelShader       MeshDecalTwoPassStencilPixelShader;      // +0xc4
    CPixelShader       MeshDecalOnePassStencilPixelShader;      // +0xcc
    CPixelShader       MeshDecalStencilClearPixelShader;        // +0xd4
    CVertexBufferWin32 LandscapeDecalVertexBuffer;              // +0xdc
    CIndexBuffer       LandscapeDecalIndexBuffer;               // +0x110
#else
    unsigned char Unmodeled_0xc['''),
('LandscapeDecalIndexBuffer +0x110\n','LandscapeDecalIndexBuffer +0x110\n#endif\n')])
DD=SHD+['FABLE_RETAIL_CENGINEPRIMITIVEMANAGERDECAL_MEMBERS','FABLE_RETAIL_CENGINERESOURCEMANAGER']
GP='namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98\n\n'
cut('00bba480','',DD,['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CShaderResource.h','engine/CEnginePrimitiveManagerDecal.h'],body=GP+body('00bba480','CEnginePrimitiveManagerDecal::CEnginePrimitiveManagerDecal('))
thin('00bbbbc0','CEnginePrimitiveManagerDecal','??1CEnginePrimitiveManagerDecal@@UAE@XZ','00bba480','~CEnginePrimitiveManagerDecal()','the implicit destructor of 488 bytes; its only caller is the deleting destructor 0x00BBBBA0, slot 0 of the class table 0x012A5B6C.')
p='CEnginePrimitiveManagerRepeatedZSprites.h'
ed(p,[('''class CEngineScene;
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
class CEngineInternalPrimitiveBase;''','''class CEngineScene;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS
#include "engine/CPixelShader.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/C3DVector.h"
class C3DMeshInfo;
class CSurface;
class CTexture;
class CEngineInternalPrimitiveRepeatedZSprite;
class CEngineBillboard {                                     // as in the TYPED_PASS26 branch above
public:
    CTexture*     Texture;                                   // +0x00
    CSurface*     ZBuffer;                                   // +0x04
    C3DVector     Offset;                                    // +0x08
    float         Scale;                                     // +0x14
};
#endif
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
class CEngineInternalPrimitiveBase;'''),
('    unsigned char Unmodeled_0x20[0xc4 - 0x20];\n','''#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS
    // Opt-in (row 0x00BABB50): the members of the generated layout below with their types of Ego_r.pdb, and the private BuildBuffers (both PDBs).
    void BuildBuffers();                                     // 0x00BAA6A0
    CVertexShader      VertexShader;                         // +0x20
    CPixelShader       PixelShader;                          // +0x28
    CPixelShader       PixelShaderNoStipple;                 // +0x30
    CVertexBufferWin32 VertexBuffer;                         // +0x38
    CIndexBuffer       IndexBuffer;                          // +0x6c
    CArray<CEngineInternalPrimitiveRepeatedZSprite*> PrimitiveSortList; // +0x80
    CEngineBillboard   BillboardTexture;                     // +0x8c
    long               BillboardTextureHandle;               // +0xa4
    long               ZBufferTextureHandle;                 // +0xa8
    long               DynamicTexturePageHandle;             // +0xac
    float              NonStippleAlphaFactor;                // +0xb0
    bool               EnableZSpriteAlpha;                   // +0xb4
    float              VerticalControlPointWeightingFactor;  // +0xb8
    float              ControlPointWeightingPower;           // +0xbc
    C3DMeshInfo*       CurrentRenderedMesh;                  // +0xc0
#else
    unsigned char Unmodeled_0x20[0xc4 - 0x20];
#endif
''')])
ZD=SHD+['FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES','FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS','FABLE_RETAIL_CENGINERESOURCEMANAGER','FABLE_RETAIL_CPIXELFORMAT','FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_TEXTURES','FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ALLOCATEDEPTHBUFFERSURFACE']
cut('00babb50','',ZD,['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CShaderResource.h','engine/CPixelFormat.h','engine/C2DExtentsI.h','engine/CGPUScratchBufferTextureManager.h','engine/CEnginePrimitiveManagerRepeatedZSprites.h'],
 sub=[('RegisterEnable(','AddEnableConsoleVariable('),('BillboardTexture.Surface','BillboardTexture.ZBuffer')],body=GP+body('00babb50','CEnginePrimitiveManagerRepeatedZSprites::CEnginePrimitiveManagerRepeatedZSprites('),hs=[('CEnginePrimitiveManager::RegisterEnable @','CEnginePrimitiveManager::AddEnableConsoleVariable @')])
thin('00bac970','CEnginePrimitiveManagerRepeatedZSprites','??_GCEnginePrimitiveManagerRepeatedZSprites@@UAEPAXI@Z','00babb50',SD,'slot 0 of the class table 0x012A5314.')
IM='FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR'
# implicit destructors all the way down
for r in ('00bba480','00babb50'):
    x=open(O+r+'.cpp').read(); open(O+r+'.cpp','w').write(x.replace('#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS\n','#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS\n#define '+IM+'\n'))
ed('CEngineClothRenderer.h',[('''    CEngineClothRenderer();
    virtual ~CEngineClothRenderer();
''','''    CEngineClothRenderer();
#ifndef FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR   // implicit in retail: 0x00BB6730 stores no class table of its own
    virtual ~CEngineClothRenderer();
#endif
''')])
x=open(glob.glob('rebuild/src/compiled/*/*/*_00bb5040.cpp')[0]).read().replace('\r\n','\n')
x=x.replace('#define FABLE_RETAIL_CENGINECLOTHRENDERER_MEMBERS\n',f'#define FABLE_RETAIL_CENGINECLOTHRENDERER_MEMBERS\n#define FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR\n#define {IM}\n#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY\n#define {GD}\n#include "fable_compiler.h"\n')
open(O+'00bb5040.cpp','w').write(x)
thin('00bb6730','CEngineClothRenderer','??1CEngineClothRenderer@@UAE@XZ','00bb5040','~CEngineClothRenderer()','the implicit destructor of 537 bytes; its only caller is the deleting destructor 0x00BB6710, slot 0 of the class table 0x012A56EC.')
thin('00bb6710','CEngineClothRenderer','??_GCEngineClothRenderer@@UAEPAXI@Z','00bb5040',SD,'slot 0 of the class table 0x012A56EC.')
cut('00b8b600','',[IM],['engine/CEnginePrimitiveRenderUtil.h'],body="""namespace {
void* MakeOne() { return new CEnginePrimitiveRenderUtil; }   // scaffolding, not retail: with the object VC7.1 writes the class table and the deleting destructor
}""")
x=open(O+'00b8b600.cpp').read(); x=re.sub(r'(?m)^// Leaf:.*$','// Leaf: ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z',x); open(O+'00b8b600.cpp','w').write(x)
LD=[d for d in SHD]+[IM,'FABLE_RETAIL_PASS22_PARTICLE_LINE_RENDER','FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL','FABLE_RETAIL_CENGINERESOURCEMANAGER','FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32']
cut('00bc5420','',[d for d in LD if 'RESIZE' not in d and 'RESOURCEMANAGER' not in d and 'POOL' not in d],['fable_compiler.h','fable_string.h','engine/CEnginePrimitiveManagerParticleLineGroup.h'],body="""namespace {
// Scaffolding, not retail: the destructor is the implicit one; a use of it makes VC7.1 write it.
void DestroyOne(CEnginePrimitiveManagerParticleLineGroup* manager) { manager->CEnginePrimitiveManagerParticleLineGroup::~CEnginePrimitiveManagerParticleLineGroup(); }
}""")
x=open(O+'00bc5420.cpp').read(); x=re.sub(r'(?ms)^//   classes CIndexBuffer / CVertexBufferWin32.*?layout alias\.\n','//   classes are the shared ones: engine/CEnginePrimitiveManagerParticleLineGroup.h with its typed members; the destructor is the implicit one.\n',x); open(O+'00bc5420.cpp','w').write(x)
ed('CEnginePrimitiveManagerRepeatedStaticMeshes.h',[('''    virtual ~CEnginePrimitiveManagerRepeatedStaticMeshes();
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_OVERRIDES
''','''    virtual ~CEnginePrimitiveManagerRepeatedStaticMeshes();
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_TABLE
    // Opt-in (rows 0x00B99D90 / 0x00B999F0 / 0x00B9C6D0): the other overrides in the class table 0x012A3E9C, spellings of Ego_r.pdb and FableWin.pdb.
    virtual void FrameStart();                                                                                // slot 3  0x00B99B50
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_RENDERSUB
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass);            // slot 5  0x00B9AC30
#endif
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase& primitive, const C3DVector& pos, unsigned long flags);   // slot 9  0x00B9BCC0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_OVERRIDES
''')])
RM='FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES'
RD=[d for d in SHD if 'BUFFER' not in d and 'MOVABLE' not in d]+[IM,'FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS','FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_IMPLICIT_DTOR',RM,RM+'_TABLE',RM+'_OVERRIDES','FABLE_RETAIL_CENGINERESOURCEMANAGER','FABLE_RETAIL_CDISPLAYMANAGER_PIXELSHADERVERSION']
t=body('00b99d90','CEnginePrimitiveManagerRepeatedStaticMeshes::CEnginePrimitiveManagerRepeatedStaticMeshes(')
cut('00b99d90','',RD,['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CShaderResource.h','engine/Direct3D9Types.h','engine/CDisplayManager.h','engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h'],
 sub=[('(CEngineSceneArray* scenes)','(CArray<CEngineScene*>& scenes)'),('CEnginePrimitiveGroupManager(','CEnginePrimitiveManagerMeshBase(')],
 body=GP.rstrip()+'\nnamespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }   // 0x01436E1C\nclass CMemoryAllocator { public: static void* __fastcall AllocateAligned(unsigned long, long); };   // 0x009F2BE0\n\n'+t)
f=O+'00b99d90.cpp'; x=open(f).read(); x=re.sub(r'(?m)^// Leaf:.*$','// Leaf: ??0CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z',x); open(f,'w').write(x)
thin('00b9c6d0','CEnginePrimitiveManagerRepeatedStaticMeshes','??_GCEnginePrimitiveManagerRepeatedStaticMeshes@@UAEPAXI@Z','00b99d90',SD,'slot 0 of the class table 0x012A3E9C.')
M='FABLE_RETAIL_CLOCALDETAILCACHEMAP_'
MD=['FABLE_RETAIL_CMOVABLERESOURCE','FABLE_RETAIL_C3DVECTOR','FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER','FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER']+[M+x for x in('SUBOBJECTS','LOADSTATICCONTENTS','CLEARCACHE','OBJECTTYPECOLLECTION')]+['FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST']
MI=['stlport/fable_containers.h','engine/CEngineLandscapeMemoryManager.h','engine/CEngineLandscapeRenderer.h','engine/CEngineStaticMapFileBlockManager.h','engine/CLocalDetailCacheMap.h']
def dele(c): return f'''inline void __fastcall CLocalDetailCacheMap::{c}::operator delete(void* p, CMovableResource* owner) {{ NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }}
inline void __fastcall CLocalDetailCacheMap::{c}::operator delete(void* p) {{ operator delete(p, (CMovableResource*)0); }}   // both PDBs / FableWin.pdb; expanded in the deleting destructor

'''
q=body('00bdde80','CLocalDetailCacheMap::CObjectCacheGroupCollection::~').replace('    ClearLoadRequest(Map->FileBlockManager);\n','''    if (Loading) {
        Map->FileBlockManager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
''')
cut('00bdde80','',MD,MI,body=dele('CObjectCacheGroupCollection')+q)
cut('00bddfb0','',MD,MI,body=dele('CQuadTreeElement')+body('00bddfb0','CQuadTreeElement::~').replace('CQuadTreeElement::~','CLocalDetailCacheMap::CQuadTreeElement::~',1))
cut('00bddd10','',MD[:2]+[M+'SUBOBJECTS'],['engine/CLocalDetailCacheMap.h'],body=body('00bddd10','bool CQuadTreeElement::').replace('bool CQuadTreeElement::','bool CLocalDetailCacheMap::CQuadTreeElement::'))
for r,n in(('00bddd10','?CanRelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UBE_NJ@Z'),('00bdde80','??1CObjectCacheGroupCollection@CLocalDetailCacheMap@@UAE@XZ'),('00bddfb0','??1CQuadTreeElement@CLocalDetailCacheMap@@UAE@XZ')):
    x=open(O+r+'.cpp').read(); x=re.sub(r'(?m)^// Leaf:.*$',lambda m:'// Leaf: '+n,x); open(O+r+'.cpp','w').write(x)
thin('00bdfa10','CLocalDetailCacheMap::CQuadTreeElement','??_GCQuadTreeElement@CLocalDetailCacheMap@@UAEPAXI@Z','00bddfb0',SD,"slot 0 of the class table 0x012A7DF0; the class's own operator delete is expanded (FreeVirtual 0x00BD9B90).")
thin('00bdf9e0','CLocalDetailCacheMap::CObjectCacheGroupCollection','??_GCObjectCacheGroupCollection@CLocalDetailCacheMap@@UAEPAXI@Z','00bdde80',SD,"slot 0 of the class table 0x012A7DDC; the class's own operator delete is expanded (FreeVirtual 0x00BD9B90).")
cut('00bdda50','',MD,MI,body=dele('CObjectCacheGroupCollection')+body('00bdda50','void CQuadTreeElement::').replace('void CQuadTreeElement::','void CLocalDetailCacheMap::CQuadTreeElement::'))
x=open(O+'00bdda50.cpp').read(); x=re.sub(r'(?m)^// Leaf:.*$','// Leaf: ?RemoveObjectCollections@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ',x); open(O+'00bdda50.cpp','w').write(x)
OD=['FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS','FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK','FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE','FABLE_RETAIL_CBANKFILE_ENTRYQUERY','FABLE_RETAIL_CRESOURCELIST','FABLE_RETAIL_CMESHDATABANKENTRY']+[d for d in SHD if 'BUFFER' not in d and 'MOVABLE' not in d and 'PIXEL' not in d]+['FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS'][:0]+[IM]+['FABLE_RETAIL_CENGINERESOURCEMANAGER','FABLE_RETAIL_CENGINERESOURCEMANAGER_PEEKMESHBANK','FABLE_RETAIL_CMESHDATABANK','FABLE_RETAIL_CMESHDATABANK_BASES','FABLE_RETAIL_CBANKFILE_ENTRIES','FABLE_RETAIL_CMESHDATABANK_PEEKSTATICANIMATED','FABLE_RETAIL_C3DMESHINFO_GETMESH']
cut('00b90270','',OD,['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CShaderResource.h','engine/CMeshDataBank.h','engine/C3DMeshInfo.h','engine/CEnginePrimitiveManagerOcclusionBase.h'],body=GP+'''CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)1)->GetVertexShader("VSHADER_STATIC_UNLIT");
    const CMeshDataBank* bank = NEngineInternal::GPResourceManager->PeekMeshBank((EMeshBankNo)2);
    if (bank) {
        unsigned long index = bank->FindIndexBySymbol("MESH_ENGINE_UNIT_BOX");
        if (index)
            bank->PeekStaticMesh(index)->GetMesh(UnitBox, 0, 1);
    }
    SilhouetteTreshold = 0.1f;
}''')
x=open(O+'00b90270.cpp').read(); x=re.sub(r'(?m)^// Leaf:.*$','// Leaf: ??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z',x); open(O+'00b90270.cpp','w').write(x)
# ---- engine components (13 slots; bases CEngineComponent on the shared header)
NOB=[d for d in SHD if 'BUFFER' not in d and 'MOVABLE' not in d]
BD=NOB+[IM,'FABLE_RETAIL_CENGINECOMPONENT','FABLE_RETAIL_CENGINEBILLBOARDGENERATOR','FABLE_RETAIL_CENGINEBILLBOARDGENERATOR_RENDERBILLBOARD','FABLE_RETAIL_CENGINERESOURCEMANAGER']
cut('00b8b630','',BD,['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CShaderResource.h','engine/CEngineBillboardGenerator.h'],body=GP+body('00b8b630','CEngineBillboardGenerator::CEngineBillboardGenerator('))
thin('00b8c7c0','CEngineBillboardGenerator','??1CEngineBillboardGenerator@@UAE@XZ','00b8b630','~CEngineBillboardGenerator()','the implicit destructor; its only caller is the deleting destructor 0x00B8C7A0, slot 0 of the class table 0x012A3BF4.')
thin('00b8c790','CEngineBillboardGenerator','??_ECEngineBillboardGenerator@@W3AEPAXI@Z','00b8b630',"`vector deleting destructor'(unsigned int) `adjustor{4}'",'slot 0 of the CEngineComponent class table 0x012A3BFC.')
cut('00b8cee0','',['FABLE_RETAIL_CENGINECOMPONENT','FABLE_RETAIL_CENGINEENVIRONMENT','FABLE_RETAIL_CENGINEENVIRONMENT_WIND','FABLE_RETAIL_ENVIRONMENT_FRAMESTART_PASS30','FABLE_RETAIL_CENGINEENVIRONMENT_WORLDFRAMEUPDATE_PASS26'],['fable_compiler.h','engine/C3DVector.h','engine/CEngineEnvironment.h'],body=body('00b8cee0','CEngineEnvironment::CEngineEnvironment('))
cut('00b898d0','',NOB+['FABLE_RETAIL_CSURFACE','FABLE_RETAIL_CSURFACE_COPYFROMMEMORY','FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR','FABLE_RETAIL_CENGINECOMPONENT','FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW','FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_MEMBERS','FABLE_RETAIL_CENGINERESOURCEMANAGER','FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE','FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE','FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE'],['fable_compiler.h','fable_string.h','engine/CEngineResourceManager.h','engine/CGPUScratchBufferTextureManager.h','engine/CEngineScreenEffectOutlineGlow.h'],body=GP+body('00b898d0','CEngineScreenEffectOutlineGlow::~CEngineScreenEffectOutlineGlow('))
for r,n in (('00b8cee0','??0CEngineEnvironment@@QAE@XZ'),('00b898d0','??1CEngineScreenEffectOutlineGlow@@UAE@XZ')):
    x=open(O+r+'.cpp').read(); x=re.sub(r'(?m)^// Leaf:.*$',lambda m:'// Leaf: '+n,x); open(O+r+'.cpp','w').write(x)
thin('00b8cfd0','CEngineEnvironment','??_GCEngineEnvironment@@UAEPAXI@Z','00b8cee0',SD,'slot 0 of the class table 0x012A3C68.')
import os; os.path.exists(O+'00bb5040.cpp') and os.remove(O+'00bb5040.cpp')   # stands in CB3's C_NONAME_4 with the same switch
os.makedirs(K+'after_billboard',exist_ok=True)   # rows of CB2's C_BILLBOARD_1; 00bb6710 waits for its header switch
for r in ('00b8b600','00b8b630','00b8c790','00b8c7c0','00bb6730','00bb6710'): os.replace(O+r+'.cpp',K+'after_billboard/'+r+'.cpp')
os.replace(H+'CEngineClothRenderer.h',K+'after_billboard/CEngineClothRenderer.h')
