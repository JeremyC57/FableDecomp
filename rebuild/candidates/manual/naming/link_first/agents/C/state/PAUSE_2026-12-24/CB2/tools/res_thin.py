"""RES group: thin rows, slot renames, own-name fixes"""
import glob,os
def src(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
out=[]
def put(a,t,sym):
    old=open(src(a),newline='').read(); c='\r\n' in old
    open(src(a),'w',newline='').write(t.replace('\n','\r\n') if c else t); out.append(a+'='+sym)
def ed(a,sym,*R):
    t=open(src(a),newline='').read(); c='\r\n' in t; t=t.replace('\r\n','\n')
    for o,n in R:
        assert t.count(o)==1,(a,t.count(o),o); t=t.replace(o,n)
    open(src(a),'w',newline='').write(t.replace('\n','\r\n') if c else t)
    if sym: out.append(a+'='+sym)
def thin(a,cls,p,v,how,mang,note=''):
    A='0x'+a.upper(); P='0x'+p.upper(); sym='??_G%s@@UAEPAXI@Z'%mang
    put(a,'''// %s::`scalar deleting destructor'(unsigned int) -- %s
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ %s.
// Identity: %s is slot 0 of the vftable %s, which RTTI gives to %s, and stands in no other table.%s
// Option S thin row: the landed unit %s stores this vftable and emits this function as a pick-any COMDAT with retail's bytes;
//   it is included below with no code of its own.
#include "../%s"
'''%(cls,how,sym,A,A,v,cls,note,P,src(p)[len('rebuild/src/'):] if 0 else src(p)[len('rebuild/'):]),sym)
d=', then deletes when bit 0 of the flags is set'
thin('009cb330','NGameText::CTextEntry','009c8250','0x0129B4A4','calls ~CTextEntry 0x009CB350'+d,'CTextEntry@NGameText')
thin('00a010a0','CGraphicInfoFrame::CFrameData','009fe6c0','0x0129C89C','calls ~CFrameData 0x009FE6C0'+d,'CFrameData@CGraphicInfoFrame')
thin('00a2db10','C3DAnimationInfo::CAnimationData','00a26860','0x0129CE50','calls ~CAnimationData 0x00A26860'+d,'CAnimationData@C3DAnimationInfo')
thin('00a353f0','C3DMeshStats','00a2f190','0x0129CF04','calls ~C3DMeshStats 0x00A2F190'+d,'C3DMeshStats')
thin('00a758e0','CContainmentVolume','00a752f0','0x0129DC94','calls ~CContainmentVolume 0x00A752F0'+d,'CContainmentVolume')
thin('00abf0c0','C3DMeshMaterial::CFilenames','00abf100','0x0129EDB4','the implicit destructor expanded (four CCharString members, last first, then the root vftable)'+d,'CFilenames@C3DMeshMaterial')
thin('00ae8520','CParticleProgram','00ae3670','0x0129F0D8','calls ~CParticleProgram 0x00AE3670'+d,'CParticleProgram')
thin('00af1bd0','NParticleEngine::CParticleEmitterInfo::CEmitterData','00af19a0','0x0129F354','the implicit destructor expanded (~CCountedPointer<CParticleEmitter> 0x00AE94A0, ~CCountedPointer<CBankFileAsyncData> 0x009A4400, ~CResource 0x009FC550)'+d,'CEmitterData@CParticleEmitterInfo@NParticleEngine')
thin('00bf8d10','CLandscapeBackgroundSubNodeSplitBranch','00bf8c80','0x012A8258',"the implicit destructor expanded (both tree nodes, 0x00BF73A0, then the root vftable), then the class's own operator delete (landscape memory manager)",'CLandscapeBackgroundSubNodeSplitBranch')
put('009c7e00','''// NGameText::CTextEntry::UnloadResource() -- unless the entry's asynchronous bank read is still pending, let the owning bank entry drop its counted text entry; always reports true
// Leaf: ?UnloadResource@CTextEntry@NGameText@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7E00, length 64 bytes.
// Identity: slot 2 of NGameText::CTextEntry's vftable 0x0129B4A4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished() @ 0x009D54E0, the text entry's virtual slot 1 (Delete) when its count at +4 reaches zero.
// Shape: as CEmitterData::UnloadResource @ 0x00AF1440, but the pending case ALSO answers true (`je` to the shared `mov al,1`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/NGameText_CDataBank.h"
bool NGameText::CTextEntry::UnloadResource()
{
    if (PFileData.IsNull() || PFileData->IsFinished())
        Owner->Unload();
    return true;
}
''','?UnloadResource@CTextEntry@NGameText@@UAE_NXZ')
FD='''#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICINFO_TEXTURETYPE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
%s#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"
'''
put('009fd7f0','''// CGraphicInfoFrame::CFrameData::IsResourceLoaded() const -- loaded unless an asynchronous bank read (FileData +0x30) is still running
// Leaf: ?IsResourceLoaded@CFrameData@CGraphicInfoFrame@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD7F0, length 20 bytes.
// Identity: slot 4 of CFrameData's vftable 0x0129C89C and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0 (thiscall, bool in al).
// Shape: `if (p && !p->IsFinished()) return false; return true;` -- the `||` expression form gives the 32-bit `xor eax,eax` / `mov eax,1`
//   pair instead; here the null test jumps to the shared `mov al,1`, a finished read jumps there too, and the unfinished case returns the
//   call's own zero al (`ret` straight after the `jne`).
'''+FD%''+'''bool CGraphicInfoFrame::CFrameData::IsResourceLoaded() const
{
    if (!FileData.IsNull() && !FileData->IsFinished())
        return false;
    return true;
}
''','?IsResourceLoaded@CFrameData@CGraphicInfoFrame@@UBE_NXZ')
put('009fd830','''// CGraphicInfoFrame::CFrameData::GetUnloadableMemory() const -- with an async bank read pending (+0x30): its byte count (+0x10) once it has finished, else 0; otherwise the byte length of mip level 0 of the frame's texture
// Leaf: ?GetUnloadableMemory@CFrameData@CGraphicInfoFrame@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD830, length 64 bytes.
// Identity: slot 3 of CFrameData's vftable 0x0129C89C and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0 (a bool in al), CTexture::GetLevelByteLength @ 0x009F9E80 (on the texture, level 0).
// Shape: three `xor eax,eax` returns folded into one tail, the frame pointer walked through esi.
'''+FD%'''#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_GETLEVELBYTELENGTH
'''+'''#include "engine/CTexture.h"                       // CTexture::GetLevelByteLength(long) const 0x009F9E80 (Ego_r.pdb QBEJJ)
unsigned long CGraphicInfoFrame::CFrameData::GetUnloadableMemory() const
{
    if (!FileData.IsNull()) {
        if (FileData->IsFinished())
            return FileData->DataSize;
        return 0;
    }
    if (Frame.FrameData && Frame.FrameData->PTexture)
        return Frame.FrameData->PTexture->GetLevelByteLength(0);
    return 0;
}
''','?GetUnloadableMemory@CFrameData@CGraphicInfoFrame@@UBEKXZ')
put('00a23fc0','''// C3DAnimationInfo::CAnimationData::IsResourceLoaded() const -- loaded unless the asynchronous bank read (FileData +0x30) is still running
// Leaf: ?IsResourceLoaded@CAnimationData@C3DAnimationInfo@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A23FC0, length 15 bytes.
// Identity: slot 4 of CAnimationData's vftable 0x0129CE50 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callee: CBankFileAsyncData::IsFinished @ 0x009D54E0 (tail jump).
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DAnimationInfo.h"
bool C3DAnimationInfo::CAnimationData::IsResourceLoaded() const
{
    if (!FileData.IsNull())
        return FileData->IsFinished();
    return true;
}
''','?IsResourceLoaded@CAnimationData@C3DAnimationInfo@@UBE_NXZ')
put('00a25470','''// C3DMeshLODInfo::OnResourceLoaded() -- with file data present, build the mesh; when that fails remove this LOD from the owning mesh info
// Leaf: ?OnResourceLoaded@C3DMeshLODInfo@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A25470, length 48 bytes.
// Identity: slot 5 of C3DMeshLODInfo's vftable 0x0129CDA4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: 0x00A24520 C3DMeshLODInfo::BuildMesh(bool, bool), 0x00A249A0 C3DMeshInfo::RemoveLOD(unsigned long, bool) const
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_CBANKFILEASYNCDATA_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
class C3DMeshInfo { public:
private:
    void RemoveLOD(unsigned long lod, bool keepStats) const;   // 0x00A249A0 ?RemoveLOD@C3DMeshInfo@@ABEXK_N@Z (private; the LOD info is its friend)
    friend class C3DMeshLODInfo;
public:
};
#include "engine/C3DMeshLODInfo.h"
void C3DMeshLODInfo::OnResourceLoaded()
{
    if (!FileData.IsNull()) {
        if (!BuildMesh(true, false))
            MeshInfo->RemoveLOD(LOD, false);
    }
}
''','?OnResourceLoaded@C3DMeshLODInfo@@UAEXXZ')
put('00a755a0','''// CContainmentVolume::RelocateData(long, void* old_base, void* new_base, long) -- moves the plane pointer along with its block
// Leaf: ?RelocateData@CContainmentVolume@@UAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A755A0.
// Identity: slot 1 of CContainmentVolume's vftable 0x0129DC94 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CCONTAINMENTVOLUME
#include "engine/CContainmentVolume.h"
void CContainmentVolume::RelocateData(long, void* oldBase, void* newBase, long)
{
    if (ContainmentPlanes)
        ContainmentPlanes = (CPlane*)((char*)ContainmentPlanes - (char*)oldBase + (char*)newBase);
}
''','?RelocateData@CContainmentVolume@@UAEXJPAX0J@Z')
LM='''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
'''
def lm(a,cls,m,s,vt,slot,body,what,sig):
    put(a,'''// %s::%s -- %s
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.
// Identity: slot %d of %s's vftable %s and of no other table; the spelling (private) is in Ego_r.pdb and FableWin.pdb.
%s%s
{
%s}
'''%(cls,m,what,s,a.upper(),slot,cls,vt,LM,sig,body),s)
lm('00bdc130','CEngineLandscapeMap','RelocateData(long, void*, void*, long)','?RelocateData@CEngineLandscapeMap@@EAEXJPAX0J@Z','0x012A7D6C',1,'','empty: nothing in the map points into its own block','void CEngineLandscapeMap::RelocateData(long, void*, void*, long)')
lm('00bdc140','CEngineLandscapeMap','CanRelocateData(long) const','?CanRelocateData@CEngineLandscapeMap@@EBE_NJ@Z','0x012A7D6C',2,'    return !MemoryFreeingLocked;\n','not while memory freeing is locked (+0x5C)','bool CEngineLandscapeMap::CanRelocateData(long) const')
lm('00bf3840','CEngineLandscapePatch','CanRelocateData(long) const','?CanRelocateData@CEngineLandscapePatch@@EBE_NJ@Z','0x012A8200',2,'    return !Map->MemoryFreeingLocked;\n','not while memory freeing is locked in its map (+0x5C)','bool CEngineLandscapePatch::CanRelocateData(long) const')
ed('00bddde0','?RelocateData@CObjectTypeCollection@CLocalDetailCacheMap@@UAEXJPAX0J@Z',('// Leaf: RelocateData\n','// Leaf: ?RelocateData@CObjectTypeCollection@CLocalDetailCacheMap@@UAEXJPAX0J@Z\n'),
 ('struct CObjectTypeCollection {                              // CLocalDetailCacheMap::CObjectTypeCollection\n','class CLocalDetailCacheMap { public: class CObjectTypeCollection; };\nclass CLocalDetailCacheMap::CObjectTypeCollection { public:\n'),
 ('    void RelocateData(long blockType, void* oldBase, void* newBase, long size);\n','    virtual void RelocateData(long blockType, void* oldBase, void* newBase, long size);   // slot 1\n'),
 ('void CObjectTypeCollection::RelocateData','void CLocalDetailCacheMap::CObjectTypeCollection::RelocateData'))
S='CLandscapeBackgroundSubNodeSplitBranch'
def sb(a,m,s,slot,body,what,sig,extra=''):
    put(a,'''// %s::%s -- %s
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.
// Identity: slot %d of the vftable 0x012A8258 (%s) and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#include "engine/%s.h"
%s%s
{
%s}
'''%(S,m,what,s,a.upper(),slot,S,S,extra,sig,body),s)
sb('00bf8cc0','IsPatch()','?IsPatch@%s@@UAE_NXZ'%S,4,'    return false;\n','a split branch is not a patch','bool %s::IsPatch()'%S)
sb('00bf8cd0','RelocateData(long, void*, void*, long)','?RelocateData@%s@@UAEXJPAX0J@Z'%S,1,'','empty','void %s::RelocateData(long, void*, void*, long)'%S)
ed('00bf6d10','?OnPostRelocation@%s@@UAEXXZ'%S,('#include "engine/%s.h"\n'%S,'''// %s::OnPostRelocation() -- tells both embedded tree nodes that their block has moved
// Leaf: ?OnPostRelocation@%s@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6D10.
// Identity: slot 7 of the vftable 0x012A8258 (%s) and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#include "engine/%s.h"
'''%(S,S,S,S)),
('''struct CLandscapeBackgroundSubNodeSplitBranch_Methods : CLandscapeBackgroundSubNodeSplitBranch {
    virtual void OnPostRelocation();
};

void CLandscapeBackgroundSubNodeSplitBranch_Methods::OnPostRelocation() {
    CLandscapeBackgroundSubNodeSplitBranch* branch =
        reinterpret_cast<CLandscapeBackgroundSubNodeSplitBranch*>(this);
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(branch->LeftBranch)->OnPostRelocation();
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(branch->LeftBranch + 0xe8)->OnPostRelocation();
''','''void CLandscapeBackgroundSubNodeSplitBranch::OnPostRelocation() {
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(LeftBranch)->OnPostRelocation();
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(RightBranch)->OnPostRelocation();
'''))
put('00bf6b40','''// CLandscapeBackgroundTreeNode::RelocateData(long, void*, void*, long) -- empty
// Leaf: ?RelocateData@CLandscapeBackgroundTreeNode@@EAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6B40.
// Identity: slot 1 of CLandscapeBackgroundTreeNode's vftable 0x012A8240 and of no other table; the spelling (private) is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#include "engine/CLandscapeBackgroundTreeNode.h"
void CLandscapeBackgroundTreeNode::RelocateData(long, void*, void*, long)
{
}
''','?RelocateData@CLandscapeBackgroundTreeNode@@EAEXJPAX0J@Z')
ed('00b2b120','?ReleaseTexture@CCompositeSurfaceCache@@UAEXXZ',('struct CCompositeSurfaceCache_Retail {\n    virtual void v00();\n','class CCompositeSurfaceCache { public:\n    virtual ~CCompositeSurfaceCache();\n'),
 ('    void ReleaseTexture();\n','    virtual void ReleaseTexture();                              // slot 10 0x00B2B120\n'),('void CCompositeSurfaceCache_Retail::Rel','void CCompositeSurfaceCache::Rel'))
ed('00af1440','?UnloadResource@CEmitterData@CParticleEmitterInfo@NParticleEngine@@UAE_NXZ',
 ('struct CEmitterData {\n    unsigned char               _pad[0x1c];\n','namespace NParticleEngine { class CParticleEmitterInfo { public: class CEmitterData; }; }\nclass NParticleEngine::CParticleEmitterInfo::CEmitterData { public:\n    virtual ~CEmitterData();\n    unsigned char               _pad[0x18];\n'),
 ('    bool UnloadResource();\n','    virtual bool UnloadResource();                 // slot 2 0x00AF1440\n'),('bool CEmitterData::Unl','bool NParticleEngine::CParticleEmitterInfo::CEmitterData::Unl'),
 ('// No PDB layout for CEmitterData; member names are descriptive.\n','// Leaf: ?UnloadResource@CEmitterData@CParticleEmitterInfo@NParticleEngine@@UAE_NXZ\n// Identity: slot 2 of the vftable 0x0129F354 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb. Members: Ego_r.pdb CEmitterData.\n'),
 ('    CBankFileAsyncData*         m_pAsyncData;      // +0x1c\n    unsigned char               _pad20[0x0c];\n    CIVCountedPointer_Resource* m_pResourceHolder; // +0x2c\n','    CBankFileAsyncData*         FileData_Data;     // +0x1c CCountedPointer<CBankFileAsyncData>::Data\n    unsigned char               _pad20[0x0c];\n    CIVCountedPointer_Resource* Owner;             // +0x2c (the owner\'s counted pointer is its first word)\n'),
 ('    if (m_pAsyncData != 0) {\n        if (!m_pAsyncData->','    if (FileData_Data != 0) {\n        if (!FileData_Data->'),('    *m_pResourceHolder =','    *Owner ='))
ed('00af19a0','??0CEmitterData@CParticleEmitterInfo@NParticleEngine@@QAE@AAV12@@Z',(' PEmitter;   // +0x24',' EmitterTemplate;   // +0x24'),('        unsigned long   m_size;             // +0x2c\n','        CParticleEmitterInfo* Owner;        // +0x2c\n'),
 ('        CEmitterData(unsigned long size);\n','        CEmitterData(CParticleEmitterInfo& owner);\n'),('::CEmitterData(unsigned long size)\n    : CResource()\n{\n    m_size = size;\n','::CEmitterData(CParticleEmitterInfo& owner)\n    : CResource()\n{\n    Owner = &owner;\n'),
 ('::CEmitterData(unsigned long size) -- base CResource(), own vtable, four null members, the size\n','::CEmitterData(CParticleEmitterInfo& owner) -- base CResource(), own vtable, two null counted pointers, the owner\n// Leaf: ??0CEmitterData@CParticleEmitterInfo@NParticleEngine@@QAE@AAV12@@Z\n'))
for a,s in (('00a2f190','??1C3DMeshStats@@UAE@XZ'),('00a5c6e0','??1CMemoryBlock@CSimpleMemoryPool@@UAE@XZ'),('00a752f0','??1CContainmentVolume@@UAE@XZ')):
    t=open(src(a),newline='').read()
    import re
    t=re.sub(r'// Leaf: \?\?1[^\r\n]*','// Leaf: '+s,t,1)
    if '// Leaf:' not in t: i=t.index('\n')+1; t=t[:i]+'// Leaf: '+s+('\r\n' if '\r\n' in t else '\n')+t[i:]
    open(src(a),'w',newline='').write(t); out.append(a+'='+s)
h='rebuild/include/engine/CLandscapeBackgroundSubNodeSplitBranch.h'; t=open(h,newline='').read()
o1='    unsigned char LeftBranch[0xf0];                          // +0x04 CLandscapeBackgroundTreeNode'; i=t.index(o1); n=o1.replace('0xf0','0xe8'); t=t[:i]+n+t[i+len(o1):]
o2='    unsigned char RightBranch[0xf0];                         // +0xf4 CLandscapeBackgroundTreeNode'; i=t.index(o2); t=t[:i]+o2.replace('0xf0','0xe8').replace('0xf4','0xec')+t[i+len(o2):]
open(h,'w',newline='').write(t)
open(os.environ['L']+'/res_ren.txt','w').write('\n'.join(out)+'\n')
