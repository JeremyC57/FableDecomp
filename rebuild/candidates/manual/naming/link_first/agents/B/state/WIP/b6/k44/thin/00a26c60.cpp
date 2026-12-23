// C3DAnimationInfo::GetAnimation(const C3DMesh2&) const -- touch the animation data, return the cached instance for the mesh, else build one
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Note: the instance map is the STLport map; its member-template find 0x00A2ADC0 stays visible and out of line, because the bytes need its body
//   (early key store into the dead mesh slot, `lea esi,[eax+1Ch]`). Data->Animations is read at the call and at the end() test.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A26C60, length 224 bytes (`ret 8`: hidden result + mesh).
// Ego_r.pdb: ?GetAnimation@C3DAnimationInfo@@QBE?AV?$CCountedPointer@$$CBVC3DAnimation2@@@@ABVC3DMesh2@@@Z.
// Callees: CResource::ListRemove @ 0x009FBFB0, CResource::ListInsert @ 0x009FBF90, the instance map's find(const unsigned long&)
// @ 0x00A2ADC0 (by hidden pointer; catalog "RBTree_FindNearestLE_uint"), C3DAnimationInfo::BuildAnimationInstance(const C3DMesh2&)
// @ 0x00A26AD0 (by value), operator delete @ 0x00BFE9BC.
// Model: the landed GetAnimationStats 0x00A269C0 (Data +0xc; CAnimationData : CResource with the inline Touch(); the
// instance map at +0x1c, 12 bytes in retail). Shape: the mesh key (+0xe8) copied into a local (homed in the dead mesh
// slot) for find() on a map reference local (esi); `it != end()`; both returns convert CCountedPointer<C3DAnimation2> to the
// const pointer (copy + add-ref), the built instance through a temporary released after the copy.
// Leaf: ?GetAnimation@C3DAnimationInfo@@QBE?AV?$CCountedPointer@$$CBVC3DAnimation2@@@@ABVC3DMesh2@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
class CResourceList;
class CResource { public:
    virtual void v00();
    unsigned long IVRefCount;                  // +4
    CResourceList* ResourceList;           // +8
    CResource* PrevResource;               // +0xc
    CResource* NextResource;               // +0x10
    unsigned long ResourceSize;            // +0x14
    unsigned long LastUsedFrame;           // +0x18
private:
    void ListRemove();                     // 0x009FBFB0
    void ListInsert(CResource* prev, CResource* next);   // 0x009FBF90
public:
    void Touch();
};
class CResourceList { public:
    long m_pad0;                           // +0
    CResource Head;                        // +4
    unsigned long ResourceCount;           // +0x20
    long AllocatedMemory;                  // +0x24
    long MaximumMemory;                    // +0x28
    unsigned long CurrentFrame;            // +0x2c
};
inline void CResource::Touch()
{
    if (ResourceList && LastUsedFrame != ResourceList->CurrentFrame) {
        ListRemove();
        ListInsert(ResourceList->Head.PrevResource, &ResourceList->Head);
        LastUsedFrame = ResourceList->CurrentFrame;
    }
}
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE   // the find's body visible but called out of line (0x00A2ADC0)
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DAnimation2;
typedef std::map<unsigned long, CCountedPointer<C3DAnimation2> > CAnimationMap;   // Ego_r.pdb CAnimationData::Animations (12 bytes in retail)
struct CAnimationData : CResource {
    CAnimationMap Animations;              // +0x1c
};
class C3DMesh2 { public:
    unsigned char _pad[0xe8];
    unsigned long MeshID;                  // +0xe8 the instance-map key
};
class C3DAnimationInfo { public:                  // engine/C3DAnimationInfo.h offsets
    virtual void v00();
    void* Bank;                            // +4
    unsigned long Index;                   // +8
    CAnimationData* Data;                  // +0xc
private:
    CCountedPointer<C3DAnimation2> BuildAnimationInstance(const C3DMesh2& mesh) const;   // 0x00A26AD0
public:
    CCountedPointer<const C3DAnimation2> GetAnimation(const C3DMesh2& mesh) const;
};

CCountedPointer<const C3DAnimation2> C3DAnimationInfo::GetAnimation(const C3DMesh2& mesh) const
{
    if (Data) {
        Data->Touch();
        unsigned long key = mesh.MeshID;
        CAnimationMap::iterator it = Data->Animations.find(key);
        if (it != Data->Animations.end())
            return it->second;
    }
    return BuildAnimationInstance(mesh);
}
