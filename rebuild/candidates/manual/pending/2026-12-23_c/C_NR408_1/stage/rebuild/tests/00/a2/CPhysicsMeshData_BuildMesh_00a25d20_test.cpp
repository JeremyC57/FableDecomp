// Test for 0x00A25D20 CPhysicsMeshInfo::CMeshData::BuildMesh: the function under test comes from the object of its row, here it is only declared. Everything that it calls
// writes one line into a list; the test looks at the order, the arguments, the counts and the fields afterwards.
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
class CCPPointerInfo { public: long RefCount; void (__fastcall* DeleteFunc)(void* data); void* Data; };
class CBankFileAsyncData { public: unsigned char _pad00[0x10]; unsigned long Size; void* GetData(); unsigned long Sizeof() const; };
class C3DMeshFile { public: long tag; };
class CMovableResourceMemoryPool;
class CHandleBasedMemoryPool;
// a constructor and no destructor: the class is still returned through the hidden pointer, and this test never touches a count
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; CCountedPointer() { } CCountedPointer(T* d, CCPPointerInfo* i) : Data(d), Info(i) { } };
template <class T> class CIVCountedPointer { public: T* Data; };
class CPhysicsMesh { public:
    virtual void v00(); virtual void Destroy(); long RefCount; unsigned char _pad08[0xc0 - 0x08];
    CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool);
    long Sizeof() const;
};
struct C3DMeshFileLoader { CCountedPointer<C3DMeshFile> LoadMeshFileCompressed(void const*, unsigned long, CHandleBasedMemoryPool&); };
class CResource;
class CResourceList { public: bool MakeFreeSpace(unsigned long size); void AddResource(CResource& resource); };
struct CPhysicsMeshManager {
    unsigned char _pad000[0x164]; C3DMeshFileLoader* MeshFileLoader; unsigned char _pad168[0x2e8 - 0x168]; CResourceList ResourceList; unsigned char _pad2e9[0x370 - 0x2e9];
    CMovableResourceMemoryPool* MemoryPool;
};
class CPhysicsMeshInfo { public: class CMeshData; void* __vftable; CPhysicsMeshManager* Manager; };
class CResource { public: void* __vftable; unsigned char _pad04[0x18]; void SetResourceSize(unsigned long size); void RemoveFromResourceList(); };
class CPhysicsMeshInfo::CMeshData : public CResource { public:
    CCountedPointer<CBankFileAsyncData> FileData; CIVCountedPointer<CPhysicsMesh> Mesh; CPhysicsMeshInfo* Owner;
    void BuildMesh();                           // the row
};
static char g_log[4096]; static bool g_on, g_changePool; static void* g_block; static int g_bad; static CPhysicsMeshManager g_manager;
static void Log(const char* f, ...) { va_list a; va_start(a, f); vsprintf(g_log + strlen(g_log), f, a); va_end(a); strcat(g_log, ";"); }
// the objects: tables and blocks that stay for the whole test
static CPhysicsMeshInfo::CMeshData g_data; static CPhysicsMeshInfo g_info; static CBankFileAsyncData g_file; static CCPPointerInfo g_fileInfo, g_meshInfo; static C3DMeshFile g_meshFile;
static C3DMeshFileLoader g_loader; static long g_bytes; static char g_pool1[4], g_pool2[4]; static __declspec(align(8)) unsigned char g_new[0x100]; static bool g_noMemory;
static const char* Nm(const void* p)
{
    struct { const void* p; const char* n; } t[] = { { 0, "0" }, { &g_data, "data" }, { &g_file, "file" }, { &g_fileInfo, "fileinfo" }, { &g_meshInfo, "meshinfo" }, { &g_meshFile, "meshfile" },
        { &g_loader, "loader" }, { &g_bytes, "bytes" }, { g_pool1, "pool1" }, { g_pool2, "pool2" }, { g_new, "new" }, { &g_manager.ResourceList, "list" } };
    for (int i = 0; i < sizeof t / sizeof t[0]; ++i) if (t[i].p == p) return t[i].n;
    return "?";
}
extern "C" void* __cdecl malloc(unsigned int); extern "C" void __cdecl free(void*);
void* operator new(unsigned int size) { if (!g_on) return malloc(size); Log("new %x", size); return g_noMemory ? 0 : (void*)g_new; }
void operator delete(void* p) { if (!g_on) { free(p); return; } Log("delete %s", Nm(p)); }
static void __fastcall Kill(void* p) { Log("kill %s", Nm(p)); }
void* CBankFileAsyncData::GetData() { Log("GetData %s", Nm(this)); return &g_bytes; }
unsigned long CBankFileAsyncData::Sizeof() const { Log("filesize"); return 0x5000; }
CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool) : RefCount(1) { Log("mesh %s %s", Nm(&file), Nm(pool)); }
void CPhysicsMesh::v00() { Log("v00"); }
void CPhysicsMesh::Destroy() { Log("destroy"); }
long CPhysicsMesh::Sizeof() const { Log("meshsize %s", Nm(this)); return 0x700; }
CCountedPointer<C3DMeshFile> C3DMeshFileLoader::LoadMeshFileCompressed(void const* p, unsigned long size, CHandleBasedMemoryPool& pool)
{
    Log("load %s %s %x %s", Nm(this), Nm(p), size, Nm(&pool));
    if (g_changePool) g_manager.MemoryPool = (CMovableResourceMemoryPool*)g_pool2;
    return CCountedPointer<C3DMeshFile>(&g_meshFile, &g_meshInfo);
}
bool CResourceList::MakeFreeSpace(unsigned long size) { Log("space %s %x", Nm(this), size); return true; }
void CResourceList::AddResource(CResource& r) { Log("add %s %s", Nm(this), Nm(&r)); }
void CResource::SetResourceSize(unsigned long size) { Log("size %s %x", Nm(this), size); }
void CResource::RemoveFromResourceList() { Log("remove %s", Nm(this)); }
static void Run(const char* want, int line)
{
    g_log[0] = 0; g_on = true; g_data.BuildMesh(); g_on = false;
    if (strcmp(g_log, want)) { printf("line %d:\n got  %s\n want %s\n", line, g_log, want); ++g_bad; }
}
static void Set(long fileRefs, long meshRefs)
{
    g_file.Size = 0x123; g_fileInfo.RefCount = fileRefs; g_fileInfo.DeleteFunc = Kill; g_fileInfo.Data = &g_file; g_meshInfo.RefCount = meshRefs; g_meshInfo.DeleteFunc = Kill; g_meshInfo.Data = &g_meshFile;
    g_manager.MeshFileLoader = &g_loader; g_manager.MemoryPool = (CMovableResourceMemoryPool*)g_pool1; g_info.Manager = &g_manager; g_data.Owner = &g_info;
    g_data.FileData.Data = &g_file; g_data.FileData.Info = &g_fileInfo; g_data.Mesh.Data = 0;
}
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); ++g_bad; } } while (0)
int main()
{
    Set(1, 1);                                                                  // both blocks have their last count
    Run("space list 123;GetData file;load loader bytes 123 pool1;new c0;mesh meshfile pool1;kill file;delete fileinfo;meshsize new;size data 738;remove data;add list data;space list 0;kill meshfile;delete meshinfo;", __LINE__);
    CHECK(g_data.Mesh.Data == (CPhysicsMesh*)g_new && g_data.FileData.Data == 0 && g_data.FileData.Info == 0 && g_fileInfo.RefCount == 0 && g_meshInfo.RefCount == 0);
    Set(3, 2); g_changePool = true;                                             // both are shared; the pool of the manager changes during the load; an old mesh goes
    CPhysicsMesh old(g_meshFile, 0); old.RefCount = 1; g_data.Mesh.Data = &old;
    Run("space list 123;GetData file;load loader bytes 123 pool1;new c0;mesh meshfile pool2;destroy;meshsize new;size data 738;remove data;add list data;space list 0;", __LINE__);
    CHECK(old.RefCount == 0 && g_data.Mesh.Data == (CPhysicsMesh*)g_new && g_fileInfo.RefCount == 2 && g_meshInfo.RefCount == 1 && g_data.FileData.Data == 0 && g_data.FileData.Info == 0);
    Set(2, 2); g_changePool = false; g_noMemory = true;                         // no memory for the mesh; an old mesh that others hold only loses a count
    CPhysicsMesh held(g_meshFile, 0); held.RefCount = 2; g_data.Mesh.Data = &held;
    Run("space list 123;GetData file;load loader bytes 123 pool1;new c0;size data 38;remove data;add list data;space list 0;", __LINE__);
    CHECK(held.RefCount == 1 && g_data.Mesh.Data == 0);
    puts(g_bad ? "00a25d20_TEST FAIL" : "00a25d20_TEST PASS");
    return g_bad != 0;
}
