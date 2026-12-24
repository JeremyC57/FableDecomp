exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_GPLAND_1/mk.py').read())
import re
def ge(r): return open(K+'e/'+r+'.cpp',newline='').read().replace('\r\n','\n')
def pu(r,t): open(K+'e/'+r+'.cpp','w',newline='').write(t)
def one(t,a,b): assert t.count(a)==1,(t.count(a),a[:80]); return t.replace(a,b)
def cut(t,a,b):  # drop from line a up to (not incl.) b
    i=t.index(a); j=t.index(b,i); return t[:i]+t[j:]
MR='#define FABLE_RETAIL_CMOVABLERESOURCE\n'
# 00be5d80
t=ge('00be5d80'); t=one(t,'class CMovableResource { public:\n    virtual ~CMovableResource();\n};\n',''); t=one(t,M,MR+M); pu('00be5d80',t)
# 00bf6b70
t=ge('00bf6b70'); t=cut(t,'class CMovableResource { public:','#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER\n')
t=one(t,M,MR+M); t=cut(t,'struct SLandscapeMapHeader {','struct CLandscapeBackgroundLoadTask {')
t=one(t,'struct CLandscapeBackgroundLoadTask {','''#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#include "engine/CLandscapeBackgroundSubNodeBase.h" // slot 8 OnPostParentRelocation
class CEngineLandscapeMap;
struct CLandscapeBackgroundLoadTask {''')
i=t.index('struct CLandscapeBackgroundLoadTask {'); j=t.index('};',i)
t=t[:i]+'''struct CLandscapeBackgroundLoadTask {              // 16 bytes, no vtable; member names of Ego_r.pdb
    CLandscapeBackgroundSubNodeBase* LoadingTree;  // +0x00 (the PDB has the derived CLandscapeBackgroundSubNodeSplitBranch*)
    void*         FileBlockManager;                // +0x04
    long          FileBlockPos;                    // +0x08
    unsigned char LOD;                             // +0x0c
    bool          IsPatchLoadTask;                 // +0x0d
    bool          BlockLoading;                    // +0x0e
    unsigned char _pad0f;
'''+t[j:]
t=cut(t,'struct CLandscapeBackgroundSubNodeBase : CMovableResource {','class CLandscapeBackgroundTreeNode : public')
t=cut(t,'    CLandscapeBackgroundPatch* GetPatch()','    void OnPostRelocation();'); t=cut(t,'class CLandscapeBackgroundPatch : public','void CLandscapeBackgroundTreeNode::OnPostRelocation()'); t=t.replace('m_pOwner','LoadingTree'); pu('00bf6b70',t)
# 00bf9b40 / 00bf9b90
def two(r,c,sw):
    t=ge(r); t=one(t,'class CMovableResource;\n',''); t=one(t,M,MR+M)
    j=t.index('\n',t.index('#include "engine/CEngineLandscapeRenderer.h"'))+1; k=t.index('void %s::OnPostRelocation()'%c)
    return t[:j]+''.join('#define %s\n'%s for s in sw)+'#include "engine/%s.h"\n\n'%c+t[k:]
B=['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','FABLE_RETAIL_C3DVECTOR','FABLE_RETAIL_C3DBOUNDINGBOX','FABLE_RETAIL_C3DBOUNDINGSPHERE','FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29']
t=two('00bf9b40','CLocalDetailPrimitiveRepeatedMesh',B+['FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD','FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30'])
for a,b in (('m_pBlock50','WindDelayArray'),('m_pBuffer54','LandscapeNormalArray'),('m_pBuffer44','SubSections'),('m_pBlock48','ObjectMatricies'),('m_pBuffer4c','ObjectOffsets')): t=one(t,a,b)
t=one(t,'// Leaf: OnPostRelocation\n','// Leaf: ?OnPostRelocation@CLocalDetailPrimitiveRepeatedMesh@@UAEXXZ\n'); pu('00bf9b40',t)
t=two('00bf9b90','CLocalDetailPrimitiveMeshZSpriteBatch',B+['FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_ONPOSTRELOCATION'])
for a,b in (('m_pIndexBlock','ZSpriteEntries'),('m_pVertexBlock','Objects')): t=one(t,a,b)
t=one(t,'// Leaf: OnPostRelocation\n','// Leaf: ?OnPostRelocation@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXXZ\n'); pu('00bf9b90',t)
h='rebuild/include/engine/CLocalDetailPrimitiveMeshZSpriteBatch.h'
t=subprocess.check_output(['git','show','origin/FullDecomp-C:'+h],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode(); cr='\r\n' in t; t=t.replace('\r\n','\n')
a='''#ifndef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
private:
'''
t=one(t,a,'''#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_ONPOSTRELOCATION
    // Opt-in (account C, 2026-12-24, row 0x00BF9B90): Ego_r.pdb / FableWin.pdb ?OnPostRelocation@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXXZ, slot 7 of
    // the class table 0x012A82D8. Declaration only: an override of the base's function, no new slot.
    virtual void OnPostRelocation();                                    // 0x00BF9B90
#endif
'''+a); open(K+'inc/engine/CLocalDetailPrimitiveMeshZSpriteBatch.h','w',newline='').write(t.replace('\n','\r\n') if cr else t)
t=ge('00bdd8e0'); t=one(t,'''class CLocalDetailPrimitiveBase : public CMovableResource { public:   // Ego_r.pdb: Next is its first member
    CLocalDetailPrimitiveBase* Next;               // +0x04
};
''',''.join('#define %s\n'%s for s in B)+'#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"   // CLocalDetailPrimitiveBase: Next +0x04\n'); pu('00bdd8e0',t)
