# in/O_LOCALDETAIL: the local-detail primitives write their whole class tables
import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; src=open(L+'r/shader1.py').read()
exec(src[:src.index('for C,UP,cto')]); K=L+'in/O_SHADER/'; H=K+'hdr/'; O=K+'src/'
i=src.index('def cut('); exec(src[i:src.index("GD='FABLE")])
ed('CLocalDetailPrimitiveMeshZSpriteBatch.h',[
('class CLocalDetailPrimitiveBase : public CMovableResource {\npublic:\n','''class CLocalDetailPrimitiveBase : public CMovableResource {
public:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
    // Opt-in: the constructor (retail expands it in the constructors of the three primitives) and the overrides of the slots 1 and 2 of CMovableResource.
    CLocalDetailPrimitiveBase(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) : Next(0), Type(type), Map(map) { }
    virtual void RelocateData(long, void*, void*, long);                 // slot 1  0x00BDF700
    virtual bool CanRelocateData(long) const;                            // slot 2  0x00BF9A80
#endif
'''),
('class CLocalDetailPrimitiveMeshZSpriteBatch : public CLocalDetailPrimitiveBase {\npublic:\n','''class CLocalDetailPrimitiveMeshZSpriteBatch : public CLocalDetailPrimitiveBase {
public:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_TABLE
    // Opt-in: the other functions of the class table 0x012A82D8 (names: Ego_r.pdb and FableWin.pdb). Declarations only.
    CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);   // 0x00BFAC70
    virtual ~CLocalDetailPrimitiveMeshZSpriteBatch();                    // slot 0  0x00BFBD80
    virtual void RelocateData(long, void*, void*, long);                 // slot 1  0x00BFA8A0
    virtual void AddObjectsToPrimitiveRenderer();                        // slot 5  0x00BFACC0
    virtual bool NeedsRenderUpdate();                                    // slot 6  0x00BFBBA0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;                 // slot 9  0x00BFBBB0
    static void __fastcall operator delete(void* block, CMovableResource* owner);
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }   // both names: FableWin.pdb; expanded in 0x00BFBD80
#endif
''')])
ed('CLocalDetailPrimitiveRepeatedMesh.h',[('    virtual ~CLocalDetailPrimitiveRepeatedMesh();\n','''    virtual ~CLocalDetailPrimitiveRepeatedMesh();
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE
    // Opt-in: both names stand in FableWin.pdb; expanded in 0x00BFBC50.
    static void __fastcall operator delete(void* block, CMovableResource* owner);
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }
#endif
''')])
open(H+'CLocalDetailPrimitiveMesh.h','w').write('''#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
// CLocalDetailPrimitiveMesh : CLocalDetailPrimitiveBase : CMovableResource (RTTI in Fable.exe), 0x74 bytes. Names and members: Ego_r.pdb and FableWin.pdb.
// Class table 0x012A7E04, 10 slots; the slots 1, 2, 3, 4, 6 and 7 are the base's. Needs the switches of engine/CLocalDetailPrimitiveMeshZSpriteBatch.h.
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
class CLocalDetailPrimitiveMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);   // 0x00BDFB50
    virtual ~CLocalDetailPrimitiveMesh();                                // slot 0  0x00BDFD60, body 0x00BDFD80
    virtual void AddObjectsToPrimitiveRenderer();                        // slot 5  0x00BFA920
    virtual bool Load(CDataInputStream& stream);                         // slot 8  0x00BFA0F0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;                 // slot 9  0x00BDFBA0
    static void __fastcall operator delete(void* block, CMovableResource* owner);   // 0x00BF9920
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }   // FableWin.pdb ??3CLocalDetailPrimitiveMesh@@SIXPAX@Z, expanded in 0x00BDFD60
private:
    CMatrix3x4 Matrix;                                                   // +0x38
    float Scale;                                                         // +0x68
    CEnginePrimitiveHandle PrimitiveHandle;                              // +0x6C
};
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveMesh) == 0x74);
#endif // FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
''')
B=['FABLE_RETAIL_CMOVABLERESOURCE','FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29','FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','FABLE_RETAIL_CIVCOUNTEDPOINTER','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR']
Z=['FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_'+x for x in('LOAD','ONPOSTRELOCATION','TABLE')]
R2=['FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD','FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30','FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE']
LR=['FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER']
def body(r,a):
    t=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n'); return t[t.index('\n'+a)+1:]
DEL='''class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block);                       // 0x00BD9B90
};
inline void __fastcall %s::operator delete(void* block, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }

'''
cut('00bdfb50','CLocalDetailPrimitiveMesh::CLocalDetailPrimitiveMesh(',B,['engine/CLocalDetailPrimitiveMesh.h'])
cut('00bfaa80','',B+R2+LR,['engine/CLocalDetailPrimitiveRepeatedMesh.h','engine/CEngineLandscapeRenderer.h'],body=DEL%'CLocalDetailPrimitiveRepeatedMesh'+body('00bfaa80','CLocalDetailPrimitiveRepeatedMesh::CLocal'))
cut('00bfac70','',B+Z+LR,['engine/CLocalDetailPrimitiveMeshZSpriteBatch.h','engine/CEngineLandscapeRenderer.h'],body=DEL%'CLocalDetailPrimitiveMeshZSpriteBatch'+body('00bfac70','CLocalDetailPrimitiveMeshZSpriteBatch::CLocal'))
cut('00bdf6d0','',['FABLE_RETAIL_CMOVABLERESOURCE','FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29']+B[3:],['engine/CLocalDetailPrimitiveMeshZSpriteBatch.h'],body="void CLocalDetailPrimitiveBase::RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float)\n{\n}")
x=open(O+'00bdf6d0.cpp').read(); open(O+'00bdf6d0.cpp','w').write("""// CLocalDetailPrimitiveBase::RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float) -- the base does nothing
// Leaf: ?RenderUpdate@CLocalDetailPrimitiveBase@@UAEXABVCEngineCamera@@_NKPBVCLocalDetailObjectCollectionType@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDF6D0, `ret 14h`; slot 4 of the class tables 0x012A7E04 and 0x012A82AC.
// Name: Ego_r.pdb, FableWin.pdb (0x02E36730) and Ego_d.pdb. The landed row had five parameters of type int and was not virtual.
"""+x[x.index('#define'):])
def thin(r,cls,leaf,rc,what,note):
    f=glob.glob(f'rebuild/src/compiled/*/*/*_{rc}.cpp')[0][len('rebuild/'):]
    open(O+r+'.cpp','w').write(f"""// {cls}::{what}
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {note}
// TU: VC7.1 writes it with the class table, in the unit of 0x{rc.upper()}, included below with no code of its own (Option S).
#include "../{f}"
""")
SD="`scalar deleting destructor'(unsigned int)"
thin('00bdfd60','CLocalDetailPrimitiveMesh','??_GCLocalDetailPrimitiveMesh@@UAEPAXI@Z','00bdfb50',SD,"slot 0 of the class table 0x012A7E04; the class's own operator delete 0x00BF9920 is called with an owner of 0.")
thin('00bfbc50','CLocalDetailPrimitiveRepeatedMesh','??_GCLocalDetailPrimitiveRepeatedMesh@@UAEPAXI@Z','00bfaa80',SD,"slot 0 of the class table 0x012A82AC; the class's own operator delete is expanded (FreeVirtual 0x00BD9B90).")
thin('00bfbd80','CLocalDetailPrimitiveMeshZSpriteBatch','??_GCLocalDetailPrimitiveMeshZSpriteBatch@@UAEPAXI@Z','00bfac70',SD,"slot 0 of the class table 0x012A82D8; the class's own operator delete is expanded (FreeVirtual 0x00BD9B90).")
cut('00bdf720','',['FABLE_RETAIL_CMOVABLERESOURCE'],['engine/CMovableResource.h'],body="""// Scaffolding, not retail: CMovableResource is abstract, so the unit makes an object of a derived class of its own. The implicit ??_G of that
// class names the base's class table, and with it VC7.1 writes the base's deleting destructor.
namespace {
class CAnyResource : public CMovableResource {
    virtual void RelocateData(long, void*, void*, long) { }
};
void* MakeOne()
{
    return new CAnyResource;
}
}""")
MM=['FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER','FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_CTOR']
cut('00bd9ed0','CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager(',MM+['FABLE_RETAIL_LANDSCAPE_LOAD_SCENE_PASS33'],['engine/CEngineLandscapeMemoryManager.h'])
thin('00bdaf60','CEngineLandscapeMemoryManager','??_GCEngineLandscapeMemoryManager@@UAEPAXI@Z','00bd9ed0',SD,'slot 0 of the class table 0x012A7CBC.')
thin('00bdaec0','CEngineLandscapeMemoryManager','??_ECEngineLandscapeMemoryManager@@W3AEPAXI@Z','00bd9ed0',"`vector deleting destructor' `adjustor{4}'(unsigned int)","slot 0 of the class table 0x012A7CA8, the table of the base CMovableResource at +4: `sub ecx,4 ; jmp 0x00BDAF60`.")
ed('CLandscapeBackgroundPatch.h',[('    virtual ~CLandscapeBackgroundPatch();                                // slot 0 through','''#ifdef FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_CTOR
    // Opt-in: FableWin.pdb 0x02CDB8A0 ??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@@Z. Declaration only.
    CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent);     // 0x00BE5FA0
#endif
    virtual ~CLandscapeBackgroundPatch();                                // slot 0 through''')])
LP=['FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER','FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER','FABLE_RETAIL_CMOVABLERESOURCE']+['FABLE_RETAIL_LANDSCAPE_BACKGROUND_'+x for x in('SUB_NODE_BASE','SUB_NODE_BASE_PASS22_ISPATCH','SUB_NODE_BASE_SLOTS_5_TO_8','PATCH','PATCH_VIRTUALS','PATCH_CTOR')]+['FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR']
cut('00be5fa0','CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(',LP,['engine/CEngineLandscapeMemoryManager.h','engine/CEngineLandscapeRenderer.h','engine/CLandscapeBackgroundPatch.h'])
thin('00be8e60','CLandscapeBackgroundPatch','??_GCLandscapeBackgroundPatch@@UAEPAXI@Z','00be5fa0',SD,"slot 0 of the class table 0x012A803C; the class's own operator delete is expanded (FreeVirtual 0x00BD9B90).")
ed('CFailedAllocationHandler.h',[('    virtual ~CFailedAllocationHandler();\n','''#ifdef FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
    virtual ~CFailedAllocationHandler() { }                  // Opt-in (row 0x00BD9ED0): retail expands it, here and in 0x009D5140
#else
    virtual ~CFailedAllocationHandler();
#endif
''')])
ed('CPatchTesselationEdgeStrip.h',[('class CPatchTesselationEdgeStrip : public CBaseClassNonCopyable {\npublic:\n','''class CPatchTesselationEdgeStrip : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL
    CPatchTesselationEdgeStrip();                                        // Opt-in (row 0x00BE5FA0): 0x00BFC370, out of line in retail
#endif
''')])
MM+=['FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE']; LP+=['FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL']
cut('00bd9ed0','CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager(',MM+['FABLE_RETAIL_LANDSCAPE_LOAD_SCENE_PASS33'],['engine/CEngineLandscapeMemoryManager.h'])
cut('00be5fa0','CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(',LP,['engine/CEngineLandscapeMemoryManager.h','engine/CEngineLandscapeRenderer.h','engine/CLandscapeBackgroundPatch.h'])
p=H+'CLandscapeBackgroundPatch.h'; t=open(p).read(); a='    CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent);     // 0x00BE5FA0\n'
assert t.count(a)==1; open(p,'w').write(t.replace(a,a+'''    // Ego_r.pdb ??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@MMJJJJJJJPBVCSubPatchTreeLODLockElement@@1JJJ@Z; retail 0x00BE5E70
    CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent, float minZ, float maxZ, long mapX, long mapY, long width, long height, long lodBand, long textureWidthNeeded, long textureHeightNeeded, const CSubPatchTreeLODLockElement* uvLockTreeU, const CSubPatchTreeLODLockElement* uvLockTreeV, long lockedGridSpacingX, long lockedGridSpacingY, long waterOnly);
'''))
cut('00be5e70','CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(',LP,['engine/CEngineLandscapeMemoryManager.h','engine/CEngineLandscapeRenderer.h','engine/CLandscapeBackgroundPatch.h'])
f=O+'00be5e70.cpp'; x=open(f).read()
for m in 'UV':
    x=x.replace(f'    UVLockTree{m} = uvLockTree{m};',f'    UVLockTree{m} = const_cast<CSubPatchTreeLODLockElement*>(uvLockTree{m});')
open(f,'w').write(x)
import shutil
x=open(O+'00bdf720.cpp').read(); y=open(glob.glob('rebuild/src/compiled/*/*/*_009d5110.cpp')[0]).read().replace('\r\n','\n')
i=y.index('class CMovableResource'); open(O+'009d5110.cpp','w').write(y[:i]+x[x.index('#define'):])
cut('009d5140','',['FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE'],['engine/CFailedAllocationHandler.h'],body="""// Scaffolding, not retail: CFailedAllocationHandler is abstract, so the unit makes an object of a derived class of its own. The implicit ??_G of
// that class names the base's class table, and with it VC7.1 writes the base's deleting destructor.
namespace {
class CAnyHandler : public CFailedAllocationHandler {
    virtual bool HandleFailedAllocation(unsigned long) { return false; }
};
void* MakeOne()
{
    return new CAnyHandler;
}
}""")
