K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_GPLAND_1/'
def rd(p): return open(K+p,newline='').read()
def ed(r,*prs):
    t=rd('head/'+r+'.cpp'); nl='\r\n' if '\r\n' in t else '\n'
    for a,b in prs:
        a=a.replace('\n',nl); b=b.replace('\n',nl); assert t.count(a)>=1,(r,a[:70]); t=t.replace(a,b)
    open(K+'e/'+r+'.cpp','w',newline='').write(t)
p='inc/engine/CEngineLandscapeMemoryManager.h'; t=rd(p); nl='\r\n' if '\r\n' in t else '\n'
import subprocess
t=subprocess.check_output(['git','show','origin/FullDecomp-C:rebuild/include/engine/CEngineLandscapeMemoryManager.h'],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode()
a="    void* AllocVirtual(long size, CMovableResource* owner);"
assert t.count(a)==1
t=t.replace(a,"""#ifdef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
    // Opt-in (account C, 2026-12-24, row 0x00BD9AB0 and its callers, the OnPostRelocation functions): Ego_r.pdb 009c2220 / FableWin.pdb
    // ?SetVirtualBlockMovableResource@CEngineLandscapeMemoryManager@@QAEXPAXPAVCMovableResource@@@Z; retail 0x00BD9AB0 is an empty `ret 8`, the
    // first function of the object as in Ego_r (then FrameStart, SetAlignedVirtualBlockMovableResource, AllocVirtual). Declaration only.
    void SetVirtualBlockMovableResource(void* block, CMovableResource* resource);   // 0x00BD9AB0
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DEFRAGMENT
    // Opt-in (account C, 2026-12-24, row 0x00B3B1A0): Ego_r.pdb 009c22c0 / FableWin.pdb ?Defragment@CEngineLandscapeMemoryManager@@QAEXXZ;
    // retail 0x00BD9B50 is an empty `ret`. Declaration only.
    void Defragment();                                                   // 0x00BD9B50
#endif
""".replace('\n',nl)+a); open(K+p,'w',newline='').write(t)
G="#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8\n"
M="#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER\n"
I='#include "engine/CEngineLandscapeMemoryManager.h"\n#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)\n'
ed('00b3b1a0',("""struct CEngineGlobal_01436ea8 {
    unsigned char _pad[0x6b0];
    void*         m_pBuffers;                      // +0x6b0
};
extern CEngineGlobal_01436ea8* g_pEngine_01436ea8;   // 0x01436EA8

struct CBufferOwner_00bd9b50 {
    void Defragment();                             // 0x00BD9B50 (an empty `ret` in retail)
};
""",G+M+"#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DEFRAGMENT\n"+I),
("""    if (g_pEngine_01436ea8)
        ((CBufferOwner_00bd9b50*)g_pEngine_01436ea8->m_pBuffers)->Defragment();""","""    if (NEngineInternal::GPLandscapeRenderer)
        NEngineInternal::GPLandscapeRenderer->MemoryManager->Defragment();"""),
("then the engine global's buffer owner at +0x6b0","then the landscape renderer's memory manager at +0x6b0"),
("the buffer owner's defragment @ 0x00BD9B50","CEngineLandscapeMemoryManager::Defragment @ 0x00BD9B50"))
ed('00be3660',("""class CEngineLandscapeMemoryManager { public:
    CIndexBuffer* AllocateIndexBuffer(CMovableResource* owner, long size, unsigned long usage, EIndexBufferFormat format, EPrimitiveType type);   // 0x00BDA360
    CVertexBufferWin32* AllocateVertexBuffer(CMovableResource* owner, EVertexType type, long count, long size, unsigned long usage);   // 0x00BDA3D0
};
""",""),("""class CEngine { public:
    unsigned char                  _pad[0x6b0];
    CEngineLandscapeMemoryManager* LandscapeMemoryManager;   // +0x6b0
};
extern CEngine*                g_pEngine_01436ea8;          // 0x01436EA8
""",G+M+I),("g_pEngine_01436ea8->LandscapeMemoryManager","NEngineInternal::GPLandscapeRenderer->MemoryManager"))
ed('00be61b0',("""struct CLandscapeTesselatorBase {
    bool TesselatePatch(CTesselationData* data, CMovableResource* owner);   // 0x00BE3910 (Ego_r.pdb + FableWin.pdb)
};
struct CEngineGlobal { unsigned char _pad[0x66c]; CLandscapeTesselatorBase Tesselator; };   // +0x66C
extern CEngineGlobal* g_pEngine;                    // 0x01436EA8
""","#define FABLE_RETAIL_CENGINELANDSCAPERENDERER\n"+G+'#include "engine/CEngineLandscapeRenderer.h"        // Tesselator +0x66c (CLandscapePatchTesselator; TesselatePatch 0x00BE3910)\n'),
("g_pEngine->Tesselator","NEngineInternal::GPLandscapeRenderer->Tesselator"))
ed('00b428e0',("struct CStaticMapEngineState {unsigned char UnrelatedState[0x6b0];CEngineLandscapeMemoryManager* Pool;};\nextern CStaticMapEngineState* gStaticMapEngineState; //01436ea8\n",G+'#include "engine/CEngineLandscapeRenderer.h" // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)\n'),
("gStaticMapEngineState->Pool->","NEngineInternal::GPLandscapeRenderer->MemoryManager->"))
W="""// CWaterPatchMesh::OnPostRelocation() -- after the mesh moved in landscape memory, register it again as the owner of its vertex buffer.
// Leaf: ?OnPostRelocation@CWaterPatchMesh@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEAA30.
// Identity: Ego_r.pdb + FableWin.pdb ?OnPostRelocation@CWaterPatchMesh@@QAEXXZ. (1) 0x00BF3980 calls it on its water patch mesh; (2) the member read
//   at +0x10 is CWaterPatchMesh::VertexBuffer (engine/CWaterPatchMesh.h); (3) Ego_r lists it directly before CanRelocateData, which is
//   retail 0x00BEAA50. The old name CBankFileAsyncData::ChangeLoadingPriority was a propagated label.
// Callee: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) 0x00BD9AB0.
"""
open(K+'e/00beaa30.cpp','w').write(W+G+M+"#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE\n#define FABLE_RETAIL_CWATERPATCHMESH\n"+I+"""#include "engine/CWaterPatchMesh.h"

void CWaterPatchMesh::OnPostRelocation()
{
    if (VertexBuffer)
        NEngineInternal::GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(VertexBuffer, this);
}
""")
# ---- callers of 0x00BD9AB0: the callee takes its PDB name
N='SetVirtualBlockMovableResource'
import re
def cal(r,*prs,strict=True):
    t=rd('head/'+r+'.cpp')
    n0=t
    # declarations inside the row's own view of the class
    t=re.sub(r'void (RebindBlockOwner|DisposeVertexBuffer)\((void\*|SVertexBufferNode_00bdd8e0\*) (block|node), ([A-Za-z_0-9 ]+\*) owner\)',r'void '+N+r'(void* block, CMovableResource* resource)',t)
    t=t.replace('void SetMovableResourceHandler(void* block, CMovableResource* handler)','void '+N+'(void* block, CMovableResource* resource)')
    t=re.sub(r'(manager|memory|MemoryManager)->(RebindBlockOwner|DisposeVertexBuffer|SetMovableResourceHandler)\(',r'\1->'+N+'(',t)
    t=t.replace("the landscape memory manager's RebindBlockOwner(block, owner)","CEngineLandscapeMemoryManager::"+N+"(block, resource)").replace('CEngineLandscapeMemoryManager::SetMovableResourceHandler(block, handler)','CEngineLandscapeMemoryManager::'+N+'(block, resource)')
    for a,b in prs:
        assert t.count(a)>=1,(r,a); t=t.replace(a,b)
    assert t!=n0,r
    open(K+'e/'+r+'.cpp','w',newline='').write(t)
cal('00be5d80'); cal('00bf6b70'); cal('00bf9b90'); cal('00bfc510'); cal('00bfdd70'); cal('00bde0c0')
cal('00bf9b40',('RebindBufferOwner','SetAlignedVirtualBlockMovableResource'))
# ---- CLocalDetailCacheMap's nested classes from the shared header
p='rebuild/include/engine/CLocalDetailCacheMap.h'
t=subprocess.check_output(['git','show','origin/FullDecomp-C:'+p],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode(); nl='\r\n' if '\r\n' in t else '\n'
def ins(t,a,b,after=True):
    a=a.replace('\n',nl); b=b.replace('\n',nl); assert t.count(a)==1,(t.count(a),a); return t.replace(a,a+b if after else b+a)
SW='FABLE_RETAIL_CLOCALDETAILCACHEMAP_ONPOSTRELOCATION'
t=ins(t,"        void ClearLoadRequest(CEngineStaticMapFileBlockManager* block_manager);\n","""#ifdef """+SW+"""
        // Opt-in (account C, 2026-12-24, rows 0x00BDD8E0 / 0x00BDDCB0 and their callers): Ego_r.pdb / FableWin.pdb ?OnPostRelocation@CQuadTreeElement@
        // CLocalDetailCacheMap@@QAEXXZ and the same function of the two collections below. Declarations only, no layout change.
        void OnPostRelocation();                                           // 0x00BDDCB0
#endif
""")
t=ins(t,"    void LoadHeader(CMemoryDataInputStream& stream);\n","#ifdef "+SW+"\n    void OnPostRelocation();\n#endif\n")
t=ins(t,"    virtual bool CanRelocateData(long) const;                              // 0x00BDD910\n","#ifdef "+SW+"\n    void OnPostRelocation();                                               // 0x00BDD8E0\n#endif\n")
open(K+'inc/engine/CLocalDetailCacheMap.h','w',newline='').write(t)
HD="""#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define """+SW+"""
#include "engine/CLocalDetailCacheMap.h"
"""
MM=G+M+"#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE\n"+I
RP="""
template <class T> inline void RelocatePointer(T*& p, void* oldBase, void* newBase)
{
    if (p)
        p = (T*)((long)p + ((long)newBase - (long)oldBase));
}
"""
def com(r,*prs):
    h=[]
    for l in rd('head/'+r+'.cpp').replace('\r\n','\n').split('\n'):
        if l.startswith('//'): h.append(l)
        else: break
    s='\n'.join(h)+'\n'
    for a,b in prs:
        assert s.count(a)>=1,(r,a); s=s.replace(a,b)
    return s
open(K+'e/00bdd8e0.cpp','w').write("""// CLocalDetailCacheMap::CObjectTypeCollection::OnPostRelocation() -- after this collection moved in landscape memory, register it again as the owner of every
//   primitive in its chain.
// Leaf: ?OnPostRelocation@CObjectTypeCollection@CLocalDetailCacheMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDD8E0, length 43 bytes (48 with padding).
// Identity: Ego_r.pdb + FableWin.pdb. (1) CObjectCacheGroupCollection::RelocateData 0x00BDDEE0 calls it on the collection it moved; (2) the chain at +8 with the
//   next pointer at +4 is Primitives and CLocalDetailPrimitiveBase::Next. The old label DestroyProceduralTextureVertexBuffers was a propagated one.
// Callee: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (an empty `ret 8` in retail).
// Shape: the manager is read into ebx before the chain's null test (a named local), the loop is bottom-tested with the successor loaded after the call.
"""+HD+MM+"""class CLocalDetailPrimitiveBase : public CMovableResource { public:   // Ego_r.pdb: Next is its first member
    CLocalDetailPrimitiveBase* Next;               // +0x04
};

void CLocalDetailCacheMap::CObjectTypeCollection::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (CLocalDetailPrimitiveBase* primitive = Primitives; primitive; primitive = primitive->Next)
        manager->SetVirtualBlockMovableResource(primitive, this);
}
""")
open(K+'e/00bddcb0.cpp','w').write(com('00bddcb0',("CEngineLandscapeMemoryManager member @ 0x00BD9AB0 ((block, owner), an empty","CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (an empty"))+HD+MM+"""
void CLocalDetailCacheMap::CQuadTreeElement::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (long i = 0; i < 4; ++i) {
        if (Children[i])
            manager->SetVirtualBlockMovableResource(Children[i], this);
    }
    for (CObjectCacheGroupCollection* collection = ObjectCacheGroupCollections; collection; collection = collection->Next)
        manager->SetVirtualBlockMovableResource(collection, this);
}
""")
b=rd('head/00bddee0.cpp').replace('\r\n','\n'); b=b[b.index('void CObjectCacheGroupCollection::RelocateData('):].replace('void CObjectCacheGroupCollection::','void CLocalDetailCacheMap::CObjectCacheGroupCollection::')
open(K+'e/00bddee0.cpp','w').write(com('00bddee0')+HD+RP+'\n'+b)
b=rd('head/00bde0c0.cpp').replace('\r\n','\n'); b=b[b.index('void CQuadTreeElement::RelocateData('):].replace('void CQuadTreeElement::','void CLocalDetailCacheMap::CQuadTreeElement::')
open(K+'e/00bde0c0.cpp','w').write(com('00bde0c0')+HD+MM+RP+"""
inline void CLocalDetailCacheMap::CObjectCacheGroupCollection::OnPostRelocation()   // Ego_r.pdb + FableWin.pdb; expanded here
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (CObjectTypeCollection* collection = ObjectTypeCollections; collection; collection = collection->Next)
        manager->SetVirtualBlockMovableResource(collection, this);
}

"""+b)
for r,n,w in (('00bd9ab0','SetVirtualBlockMovableResource','SETVIRTUALBLOCKMOVABLERESOURCE'),('00bd9ae0','SetAlignedVirtualBlockMovableResource','SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE')):
    open(K+'e/'+r+'.cpp','w').write("""// CEngineLandscapeMemoryManager::%s(void* block, CMovableResource* resource) -- does nothing in retail (`ret 8`).
// Leaf: ?%s@CEngineLandscapeMemoryManager@@QAEXPAXPAVCMovableResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.
// Identity: Ego_r.pdb + FableWin.pdb. The object's first functions stand in the same order in Ego_r (SetVirtualBlockMovableResource 0x009C2220, FrameStart,
//   SetAlignedVirtualBlockMovableResource 0x009C2250, AllocVirtual) and in retail (0x00BD9AB0 .. 0x00BD9AE0, 0x00BD9AF0); every caller passes a block of
//   landscape memory and the resource that owns it, after a relocation.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_%s
#include "engine/CEngineLandscapeMemoryManager.h"

void CEngineLandscapeMemoryManager::%s(void* block, CMovableResource* resource)
{
}
""" % (n,n,r.upper(),w,n))
q='inc/engine/CEngineLandscapeMemoryManager.h'; t=rd(q); nl='\r\n' if '\r\n' in t else '\n'
t=ins(t,"#ifdef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DEFRAGMENT\n","""#ifdef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE
    // Opt-in (account C, 2026-12-24, rows 0x00BD9AE0 / 0x00BF9B40): Ego_r.pdb 009c2250 / FableWin.pdb
    // ?SetAlignedVirtualBlockMovableResource@CEngineLandscapeMemoryManager@@QAEXPAXPAVCMovableResource@@@Z; retail 0x00BD9AE0 is an empty `ret 8`. Declaration only.
    void SetAlignedVirtualBlockMovableResource(void* block, CMovableResource* resource);   // 0x00BD9AE0
#endif
""",False); open(K+q,'w',newline='').write(t)
B4=rd('head/00b3b4a0.cpp').replace('\r\n','\n')
ed('00b3b4a0',(re.search(r'(?s)struct CEngineGlobal_01436ea8 \{.*?struct CBufferOwner_00bd9b50 \{.*?\};\n',B4).group(0),G+M+"#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DEFRAGMENT\n"+I),
("    if (g_pEngine_01436ea8)\n        ((CBufferOwner_00bd9b50*)g_pEngine_01436ea8->m_pBuffers)->Defragment();","    if (NEngineInternal::GPLandscapeRenderer)\n        NEngineInternal::GPLandscapeRenderer->MemoryManager->Defragment();"))
for r in ('00bdda50','00bde020'):
    ed(r,("class CEngineLandscapeMemoryManager { public:\n    void RebindBlockOwner(void* block, CQuadTreeElement* owner);   // 0x00BD9AB0 (an empty `ret 8` in retail)\n};\n\n",""))
p='rebuild/include/engine/CEngineWaterBackgroundSubPatch.h'
t=subprocess.check_output(['git','show','origin/FullDecomp-C:'+p],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode(); nl='\r\n' if '\r\n' in t else '\n'
t=ins(t,"    CEngineLandscapeMap* Map;                                // +0x04\n","""#ifdef FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_ONPOSTRELOCATION
    // Opt-in (account C, 2026-12-24, row 0x00BFD3B0): Ego_r.pdb 00a4bad0 / FableWin.pdb 02e063b0
    // ?OnPostRelocation@CEngineWaterBackgroundSubPatch@@QAEXXZ. Declaration only, no layout change. Use with the CMovableResource base above.
    void OnPostRelocation();                                 // 0x00BFD3B0
#endif
""",False)
open(K+'inc/engine/CEngineWaterBackgroundSubPatch.h','w',newline='').write(t)
W=re.search(r'(?s)class CEngineLandscapeMemoryManager \{ public:.*?\};\n',rd('head/00bfd3b0.cpp').replace('\r\n','\n')).group(0)
S1=re.search(r'(?s)struct CEngineWaterBackgroundSubPatch_OnPostRelocation : .*?\};\n\n',rd('head/00bfd3b0.cpp').replace('\r\n','\n')).group(0)
ed('00bfd3b0',(G+'#include "engine/CEngineWaterBackgroundSubPatch.h"\n\n' if False else '#include "engine/CEngineWaterBackgroundSubPatch.h"\n','#define FABLE_RETAIL_CMOVABLERESOURCE\n#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22   // the CMovableResource base\n#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_ONPOSTRELOCATION\n#include "engine/CEngineWaterBackgroundSubPatch.h"\n'),
 (W,'#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER\n#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE\n#include "engine/CEngineLandscapeMemoryManager.h"\n'),
 (S1,''),('CEngineWaterBackgroundSubPatch_OnPostRelocation::OnPostRelocation','CEngineWaterBackgroundSubPatch::OnPostRelocation'),
 ('memory->RebindBlockOwner(','memory->SetVirtualBlockMovableResource('),("the landscape memory manager's RebindBlockOwner(block, owner)","CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource)"),
 (" (the method is attached through a derived shell: the header is a plain layout struct)",""))
f=K+'e/00bde0c0.cpp'; t=open(f).read(); a="manager's RebindBlockOwner(void* block, CMovableResource* owner) @ 0x00BD9AB0"; assert a in t
open(f,'w').write(t.replace(a,"manager's SetVirtualBlockMovableResource(void* block, CMovableResource* resource) @ 0x00BD9AB0"))
# the local view of the manager gives way to the shared header
for r in ('00be5d80','00bf6b70','00bf9b90','00bfc510','00bfdd70','00bf9b40'):
    f=K+'e/'+r+'.cpp'; t=open(f,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    m=re.search(r'(?s)(class|struct) CEngineLandscapeMemoryManager \{( public:)?.*?\n\};\n',t); assert m,r
    new='#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER\n#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE\n'
    if r=='00bf9b40': new+='#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE\n'
    t=t[:m.start()]+new+'#include "engine/CEngineLandscapeMemoryManager.h"\n'+t[m.end():]
    open(f,'w',newline='').write(t.replace('\n',nl))
