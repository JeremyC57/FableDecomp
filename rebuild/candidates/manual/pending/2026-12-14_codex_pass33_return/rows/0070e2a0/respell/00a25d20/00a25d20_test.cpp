#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CCPPointerInfo { public:                            // CCountedPointer's shared block
    long RefCount;
    void (__fastcall* DeleteFunc)(void* data);
    void* Data;
};
template <class T> class CCountedPointer { public:
    CCountedPointer():Data(0),Info(0){}
    CCountedPointer(T* p,CCPPointerInfo* q):Data(p),Info(q){}
    CCountedPointer(const CCountedPointer& r):Data(r.Data),Info(r.Info){if(Info)++Info->RefCount;}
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


class C3DMeshFile {};
class CMovableResourceMemoryPool {};
static C3DMeshFile file;static CMovableResourceMemoryPool pool;static char payload[32];
static CPhysicsMeshManager manager;static CPhysicsMeshInfo info;static CBankFileAsyncData bank;
static CPhysicsMeshInfo::CMeshData data;
static C3DMeshFileLoader loader;static unsigned phase,sizeSet,bankDrops,fileDrops,oldDrops,errors;
static unsigned mySize,idx;
static void __fastcall dropFile(void* p){if(p!=&file)++errors;++fileDrops;}
static void __fastcall dropBank(void* p){if(p!=&bank)++errors;++bankDrops;}
inline void* CBankFileAsyncData::GetData(){if(this!=&bank)++errors;return payload;}
inline unsigned long CBankFileAsyncData::Sizeof()const{return 67;}
void CPhysicsMesh::v00(){++errors;}
inline void CPhysicsMesh::Destroy(){++oldDrops;}
inline CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& value,CMovableResourceMemoryPool* area):RefCount(1){if(&value!=&file||area!=&pool)++errors;}
inline long CPhysicsMesh::Sizeof()const{return mySize;}
inline CCountedPointer<C3DMeshFile> C3DMeshFileLoader::LoadMeshFileCompressed(void const* value,unsigned long size,CHandleBasedMemoryPool& area){
    if(this!=&loader||value!=payload||size!=bank.Size||&area!=reinterpret_cast<CHandleBasedMemoryPool*>(&pool))++errors;
    CCPPointerInfo* count=new CCPPointerInfo;count->RefCount=1;count->DeleteFunc=dropFile;count->Data=&file;
    return CCountedPointer<C3DMeshFile>(&file,count);
}
inline bool CResourceList::MakeFreeSpace(unsigned long bytes){
    if(this!=&manager.ResourceList|| (phase==0 && bytes!=bank.Size) || (phase==4 && bytes!=0) || (phase!=0&&phase!=4))++errors;
    ++phase;return true;
}
inline void CResourceList::AddResource(CResource& res){if(&res!=&data||this!=&manager.ResourceList||phase++!=3)++errors;}
inline void CResource::RemoveFromResourceList(){if(this!=&data||phase++!=2)++errors;}
inline void CResource::SetResourceSize(unsigned long size){if(this!=&data||phase++!=1)++errors;sizeSet=size;}
int main(){
    manager.MeshFileLoader=&loader;manager.MemoryPool=&pool;info.Manager=&manager;data.Owner=&info;
    bank.GetData();bank.Sizeof();{CCountedPointer<C3DMeshFile> warm=loader.LoadMeshFileCompressed(payload,0,*reinterpret_cast<CHandleBasedMemoryPool*>(&pool));}
    manager.ResourceList.MakeFreeSpace(0);data.SetResourceSize(0);data.RemoveFromResourceList();manager.ResourceList.AddResource(data);
    for(idx=0;idx<4096;++idx){
        mySize=idx%409+4;bank.Size=idx%707+5;CPhysicsMesh* old=new CPhysicsMesh(file,&pool);old->RefCount=(idx&1)?1:2;old->Sizeof();
        data.Mesh.Data=(idx&2)?old:0;data.FileData.Data=&bank;CCPPointerInfo* count=new CCPPointerInfo;
        count->RefCount=(idx&4)?1:2;count->Data=&bank;count->DeleteFunc=dropBank;data.FileData.Info=count;
        phase=sizeSet=oldDrops=fileDrops=bankDrops=errors=0;data.BuildMesh();
        if(errors||phase!=5||oldDrops!=unsigned((idx&3)==3)||fileDrops!=1||bankDrops!=unsigned((idx&4)!=0)||sizeSet!=0x2c+mySize+4+8 ||
           !data.Mesh.Data||data.Mesh.Data==old||data.FileData.Data||data.FileData.Info)return 1;
        if(!(idx&4)){if(count->RefCount!=1)return 1;delete count;}
        delete old;delete data.Mesh.Data;data.Mesh.Data=0;
    }
    puts("00a25d20_TEST PASS 4096 mesh replacements, pool ownership and resource registration cases");return 0;
}
