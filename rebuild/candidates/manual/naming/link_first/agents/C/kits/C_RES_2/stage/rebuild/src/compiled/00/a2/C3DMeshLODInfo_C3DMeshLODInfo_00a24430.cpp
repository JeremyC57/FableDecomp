// C3DMeshLODInfo::C3DMeshLODInfo(const C3DMeshInfo* meshInfo, unsigned long lod) -- CResource base, this class's vtable, two empty counted pointers, owner and LOD index stored, UsedMeshStats false
// Leaf: ??0C3DMeshLODInfo@@AAE@PBVC3DMeshInfo@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A24430, length 64 bytes.
// Callees: 0x009FBEC0 CResource::CResource()
// Local model (the engine header is a flat PDB layout and cannot express the base constructor call); the
// offsets are the header's. The compiler groups the zero stores (four pointers and the bool) ahead of the
// argument stores.
//
#include "rebuild_abi.h"

#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CIVCountedPointeeBase.h"
class CResource : public CIVCountedPointeeBase { public:
    virtual ~CResource();
    virtual bool UnloadResource();
    virtual unsigned long GetUnloadableMemory() const;
    virtual bool IsResourceLoaded() const;
    virtual void OnResourceLoaded();
    virtual bool CanAbortResourceLoad(long) const;
    virtual void OnResourceLoadAborted();
    virtual unsigned long GetDebugMemoryInUse() const;
    virtual void ResetDebugMemoryInUse();

    CResource();                                   // 0x009FBEC0
    unsigned char _body[0x14];                     // ResourceList, PrevResource, NextResource, ResourceSize, LastUsedFrame (sizeof 0x1c)
};
class CCPPointerInfo;
template<class T> class CCountedPointer { public:
    T* m_pData; CCPPointerInfo* m_pInfo;
    CCountedPointer() : m_pData(0), m_pInfo(0) {}
};
class C3DMesh2; class CBankFileAsyncData; class C3DMeshInfo;
class C3DMeshLODInfo : public CResource {
public:
    virtual ~C3DMeshLODInfo();
    virtual bool UnloadResource();
    virtual bool IsResourceLoaded() const;
    virtual void OnResourceLoaded();
    virtual bool CanAbortResourceLoad(long) const;
    virtual void OnResourceLoadAborted();
private:
 public:
    CCountedPointer<C3DMesh2>           Mesh;            // +0x1c
    CCountedPointer<CBankFileAsyncData> FileData;        // +0x24
    C3DMeshInfo*                        MeshInfo;        // +0x2c
    unsigned char                       LOD;             // +0x30
    bool                                UsedMeshStats;   // +0x31   sizeof == 0x34
private:
    C3DMeshLODInfo(const C3DMeshInfo* meshInfo, unsigned long lod);   // private in both PDBs (AAE)
};
FABLE_STATIC_ASSERT(sizeof(C3DMeshLODInfo) == 0x34);
C3DMeshLODInfo::C3DMeshLODInfo(const C3DMeshInfo* meshInfo, unsigned long lod)
    : MeshInfo(const_cast<C3DMeshInfo*>(meshInfo)), LOD(static_cast<unsigned char>(lod)), UsedMeshStats(false)
{
}