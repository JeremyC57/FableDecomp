// Flags: /O2 /Oy /W3
// CPhysicsMeshData::BuildMesh() -- build the physics mesh from the loaded file data and register the resource
// Leaf: ?BuildMesh@CMeshData@CPhysicsMeshInfo@@QAEXXZ
// NF539 (2026-11-30; item 3, F537-7): the row-local CResourceList::AddResource respelled from the untabled pointer stand-in
//   ?AddResource@CResourceList@@QAEXPAVCResource@@@Z to its self, Ego_r.pdb / FableWin.pdb ?AddResource@CResourceList@@QAEXAAVCResource@@@Z
//   (engine/CResourceList.h; agree_pdb 0x009FBFE0, witness 0x00A6A670), as NF537 S4 did for 0x00A6A540: the same pushed address.
//   The row had no Leaf line: added with its unchanged self.
// Shape: the pool for the loader call is a named local read before the size and loader locals (retail loads pool, FileData, size, then the Owner->Manager->MeshFileLoader chain in ebx); the CPhysicsMesh ctor re-reads it inside the new-expression (`pool = manager->MemoryPool`) so it lands in the dying manager register edi
// Name fix (agentNF6 2026-11-10): CResource::RemoveFromResourceList 0x009FC440 (?RemoveFromResourceList@CResource@@QAEXXZ, Ego_r.pdb / FableWin.pdb; body: if the resource is in a list (+8), the list unlinks it, call 0x009FC020).
void operator delete(void* p);                     // 0x00BFE9BC
class CCPPointerInfo { public:                            // CCountedPointer's shared block
    long RefCount;
    void (__fastcall* DeleteFunc)(void* data);
    void* Data;
};
template <class T> class CCountedPointer { public:
    T*              Data;
    CCPPointerInfo* Info;
    T* operator->() const { return Data; }
    unsigned long Sizeof() const { return Data ? Data->Sizeof() + 8 : 8; }
    void Reset()
    {
        if (Info) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Info = 0;
        Data = 0;
    }
    ~CCountedPointer()
    {
        if (Info) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Data = 0;
        Info = 0;
    }
};
template <class T> class CIVCountedPointer { public:      // intrusive counted pointer
    T* Data;
    void Clear() { if (Data) { Data->Release(); Data = 0; } }
    CIVCountedPointer& operator=(T* p) { Clear(); Data = p; return *this; }
    long Sizeof() const { return Data ? Data->Sizeof() + 4 : 4; }
};
class CBankFileAsyncData { public:
    unsigned char _pad00[0x10];
    unsigned long Size;                            // +0x10
    void* GetData();                               // 0x009D5530
public:
    unsigned long Sizeof() const;   // 0x009D5620
};
class C3DMeshFile;
class CMovableResourceMemoryPool;
class CPhysicsMesh { public:
    virtual void v00();
    virtual void Destroy();                        // slot 1 (+0x04)
    long RefCount;                                 // +0x04
    unsigned char _pad08[0xc0 - 0x08];
    CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool);   // 0x00A6DA40 (NF374: Ego_r + FableWin ??0CPhysicsMesh@@QAE@ABVC3DMeshFile@@PAVCMovableResourceMemoryPool@@@Z)
    void Release() { if (--RefCount == 0) Destroy(); }
public:
    long Sizeof() const;   // 0x00A6C900
};
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A9B740 ?LoadMeshFileCompressed@C3DMeshFileLoader@@QAE?AV?$CCountedPointer@VC3DMeshFile@@@@PBXKAAVCHandleBasedMemoryPool@@@Z (was ?LoadMeshFileCompressed@C3DMeshFileLoader@@QAE?AV?$CCountedPointer@VC3DMeshFile@@@@PAXKPAVCMovableResourceMemoryPool@@@Z)
class CHandleBasedMemoryPool;
struct C3DMeshFileLoader {
    CCountedPointer<C3DMeshFile> LoadMeshFileCompressed(void const*, unsigned long, CHandleBasedMemoryPool&);   // 0x00A9B740
};
class CResource;
class CResourceList { public:
    bool MakeFreeSpace(unsigned long size);        // 0x009FC4F0
    void AddResource(CResource& resource);         // 0x009FBFE0
};
struct CPhysicsMeshManager {
    unsigned char               _pad000[0x164];
    C3DMeshFileLoader*          MeshFileLoader;    // +0x164
    unsigned char               _pad168[0x2e8 - 0x168];
    CResourceList               ResourceList;      // +0x2e8
    unsigned char               _pad2e9[0x370 - 0x2e9];
    CMovableResourceMemoryPool* MemoryPool;        // +0x370
};
class CPhysicsMeshInfo { public:
    class CMeshData;
    void*                __vftable;
    CPhysicsMeshManager* Manager;                  // +0x04
};
class CResource { public:                                 // 0x1c bytes
    void* __vftable;
    unsigned char _pad04[0x18];
    void SetResourceSize(unsigned long size);      // 0x009FBF20
    void RemoveFromResourceList();                               // 0x009FC440 (labelled CTCActivationTrigger::OnKill)
};
class CPhysicsMeshInfo::CMeshData : public CResource {
public:
    CCountedPointer<CBankFileAsyncData> FileData;  // +0x1c
    CIVCountedPointer<CPhysicsMesh>     Mesh;      // +0x24
    CPhysicsMeshInfo*                   Owner;     // +0x28
    void BuildMesh();
};

void CPhysicsMeshInfo::CMeshData::BuildMesh()
{
    CPhysicsMeshManager* manager = Owner->Manager;
    CResourceList& resources = manager->ResourceList;
    resources.MakeFreeSpace(FileData->Size);
    CMovableResourceMemoryPool* pool = manager->MemoryPool;
    unsigned long size = FileData->Size;
    C3DMeshFileLoader* loader = Owner->Manager->MeshFileLoader;
    CCountedPointer<C3DMeshFile> file = loader->LoadMeshFileCompressed(reinterpret_cast<void const*>(FileData->GetData()), size, *reinterpret_cast<CHandleBasedMemoryPool*>(pool));
    Mesh = new CPhysicsMesh(*file.Data, pool = manager->MemoryPool);
    FileData.Reset();
    SetResourceSize(0x2c + Mesh.Sizeof() + FileData.Sizeof());
    RemoveFromResourceList();
    resources.AddResource(*this);
    resources.MakeFreeSpace(0);
}