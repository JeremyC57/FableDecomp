// Behaviour test for 0x00A8B990 C3DMesh2::InitialiseBones, linked with the row's object: every bone chunk becomes a counted bone (its children counted anew) and a name, the bones that GetUsedBones marks are kept with all their
// parents, in the order of the file, the map old number -> new number goes to RemapBoneIndices, the kept names are packed (PackBoneNames is in the row's object) and CalculateBoneKeyframes runs last. No room for the names: false.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[4096];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 4088) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
template <class T> class allocator; template <class T> struct less; template <class A, class B> struct pair;
template <class K, class V, class C, class A> class map { public: struct Node : _Rb_tree_node_base { K Key; V Value; }; _Rb_tree_node_base* Header; unsigned long Count; };
}
typedef std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > > Map;
static int g_strings = 0, g_news = 0, g_errors = 0;
class CCharString { public: long Id; CCharString(); CCharString(const CCharString&); ~CCharString(); const CCharString& operator=(const CCharString&); };
CCharString::CCharString() : Id(-1) { ++g_strings; }
CCharString::CCharString(const CCharString& other) : Id(other.Id) { ++g_strings; }
CCharString::~CCharString() { Id = -2; --g_strings; }
const CCharString& CCharString::operator=(const CCharString& other) { Id = other.Id; return *this; }
void* __cdecl operator new(size_t size) { ++g_news; void* p = malloc(size); memset(p, 0xCD, size); return p; }
void __cdecl operator delete(void* p) { if (p) { --g_news; free(p); } }

class C3DBone2 { public: unsigned long NameCRC; long Parent, OriginalNoChildren; float Matrix[12]; };
class C3DMeshFileBoneChunk { public: const C3DBone2 GetBone() const; };
struct Count { unsigned long Refs; void (__fastcall* Gone)(void*); void* Object; };
template <class T> class CCountedPointer { public: T* Data; Count* Info; CCountedPointer(T* d, Count* i) : Data(d), Info(i) { if (i) ++i->Refs; } CCountedPointer(const CCountedPointer& o) : Data(o.Data), Info(o.Info) { if (Info) ++Info->Refs; } ~CCountedPointer() { if (Info) --Info->Refs; } };
template <class T> class CArray { public: T *First, *Last, *End; };
class C3DMeshFileSubMeshChunk { public:
    CCountedPointer<const C3DMeshFileBoneChunk> FindFirstBone() const;
    CCountedPointer<const C3DMeshFileBoneChunk> FindNextBone(const CCountedPointer<const C3DMeshFileBoneChunk>&) const;
};
static char g_chunks[40][0x70], g_file, g_mesh[0xec], g_want[0xec], g_pool, g_block[512]; static Count g_infos[40]; static long g_parents[40]; static int g_bones = 0; static unsigned long g_marks = 0, g_marks2 = 0; static bool g_room = true;
static C3DBone2 g_array[40];
static void __fastcall ChunkGone(void*) { ++g_errors; }
typedef CCountedPointer<const C3DMeshFileBoneChunk> ChunkPointer;
static ChunkPointer Chunk(int i) { return i < g_bones ? ChunkPointer((const C3DMeshFileBoneChunk*)g_chunks[i], &g_infos[i]) : ChunkPointer(0, 0); }
ChunkPointer C3DMeshFileSubMeshChunk::FindFirstBone() const { if ((void*)this != &g_file) ++g_errors; return Chunk(0); }                                      // 0x00ABA6A0
ChunkPointer C3DMeshFileSubMeshChunk::FindNextBone(const ChunkPointer& last) const { if ((void*)this != &g_file) ++g_errors; return Chunk((int)(((char*)last.Data - g_chunks[0]) / 0x70) + 1); }   // 0x00ABA730
const C3DBone2 C3DMeshFileBoneChunk::GetBone() const                                                                                                       // 0x00AB9DD0
{
    int i = (int)(((char*)this - g_chunks[0]) / 0x70), k; C3DBone2 b; b.NameCRC = 1000 + i; b.Parent = g_parents[i]; b.OriginalNoChildren = 77; for (k = 0; k < 12; ++k) b.Matrix[k] = (float)(i * 16 + k); return b;
}
class CHandleBasedMemoryPool { public: void* GetPointerFromHandle(long handle); };
void* CHandleBasedMemoryPool::GetPointerFromHandle(long handle) { if ((void*)this != &g_pool || handle != 0x4321) ++g_errors; return g_block; }
class CMovableResource; class CMovableResourceMemoryPool { public: bool AllocateResource(long* handle, CMovableResource* owner, unsigned long size, unsigned long flags); };
bool CMovableResourceMemoryPool::AllocateResource(long* handle, CMovableResource* owner, unsigned long size, unsigned long flags)
{
    if ((void*)this != &g_pool || (void*)handle != g_mesh + 0x84 || (void*)owner != g_mesh || flags) ++g_errors; Word("room "); Number((long)size); Word("; "); if (g_room) *handle = 0x4321; return g_room;
}
class CDataOutputStream { public: void WriteNullTerminatedString(const CCharString& s); };
class CMemoryDataOutputStream { public: CMemoryDataOutputStream(); virtual ~CMemoryDataOutputStream(); virtual unsigned long GetPosition() const; unsigned long GetLength() const; const void* PeekData() const; };
static unsigned long g_place = 0; static char g_text[256]; static int g_streams = 0;
CMemoryDataOutputStream::CMemoryDataOutputStream() { ++g_streams; g_place = 0; }
CMemoryDataOutputStream::~CMemoryDataOutputStream() { --g_streams; }
unsigned long CMemoryDataOutputStream::GetPosition() const { return g_place; }
unsigned long CMemoryDataOutputStream::GetLength() const { return g_place; }
const void* CMemoryDataOutputStream::PeekData() const { return g_text; }
void CDataOutputStream::WriteNullTerminatedString(const CCharString& s) { Word("name "); Number(s.Id); Word("; "); g_text[g_place] = (char)s.Id; g_text[g_place + 1] = 0; g_place += 2; }
class C3DMesh2 { public: bool Run(const C3DMeshFileSubMeshChunk& c) { return InitialiseBones(c); }
private:
    bool InitialiseBones(const C3DMeshFileSubMeshChunk& sub_mesh); void GetUsedBones(CArray<bool>& used) const; void RemapBoneIndices(Map& remap); void CalculateBoneKeyframes();
};
void C3DMesh2::GetUsedBones(CArray<bool>& used) const
{
    int i; Word("used "); Number(used.Last - used.First); Word("; "); if ((void*)this != g_mesh) ++g_errors;
    for (i = 0; i < used.Last - used.First; ++i) { if (used.First[i]) ++g_errors; used.First[i] = ((i < 32 ? g_marks >> i : g_marks2 >> (i - 32)) & 1) != 0; }
}
static void Walk(std::_Rb_tree_node_base* n) { if (n) { Walk(n->Left); Number(((Map::Node*)n)->Key); Word(">"); Number(((Map::Node*)n)->Value); Word(" "); Walk(n->Right); } }
void C3DMesh2::RemapBoneIndices(Map& remap) { Word("remap "); Number(remap.Count); Word(": "); Walk(remap.Header->Parent); Word("; "); if ((void*)this != g_mesh) ++g_errors; }
void C3DMesh2::CalculateBoneKeyframes() { Word("keyframes; "); if ((void*)this != g_mesh) ++g_errors; }

static int Run(int bones, unsigned long marks, unsigned long marks2, bool room, bool chain)
{
    static char want[4096]; char b[64]; int i, k, kept = 0, children[40]; bool keep[40]; g_bones = bones; g_marks = marks; g_marks2 = marks2; g_room = room; g_words[0] = want[0] = 0;
    for (i = 0; i < bones; ++i) {
        g_parents[i] = i == 0 || i == 9 ? -1 : chain ? i - 1 : (i - 1) / 2; memset(g_chunks[i], 0x5A, 0x70); Put(g_chunks[i], 0x6c, (long)(i + 1)); Count c = { 1, ChunkGone, g_chunks[i] }; g_infos[i] = c; children[i] = 0; keep[i] = ((i < 32 ? marks >> i : marks2 >> (i - 32)) & 1) != 0;
    }
    for (i = bones - 1; i >= 0; --i) if (g_parents[i] != -1) { ++children[g_parents[i]]; if (keep[i]) keep[g_parents[i]] = true; }
    memset(g_mesh, 0x33, sizeof g_mesh); Put(g_mesh, 4, (void*)&g_pool); Put(g_mesh, 0x9c, (void*)g_array); memset(g_array, 0x44, sizeof g_array); memset(g_block, 0x3C, sizeof g_block); memcpy(g_want, g_mesh, sizeof g_mesh);
    bool answer = ((C3DMesh2*)g_mesh)->Run(*(C3DMeshFileSubMeshChunk*)&g_file);
    sprintf(b, "used %d; ", bones); strcat(want, b); for (i = 0; i < bones; ++i) kept += keep[i];
    sprintf(b, "remap %d: ", kept); strcat(want, b); for (i = k = 0; i < bones; ++i) if (keep[i]) { sprintf(b, "%d>%d ", i, k++); strcat(want, b); } strcat(want, "; ");
    for (i = 0; i < bones; ++i) if (keep[i]) { sprintf(b, "name %d; ", i + 1); strcat(want, b); }
    if (kept) { sprintf(b, "room %d; ", kept * 4); strcat(want, b); } if (room || !kept) strcat(want, "keyframes; ");
    CHECK(strcmp(g_words, want) == 0); CHECK(answer == (room || !kept)); CHECK(g_errors == 0 && g_strings == 0 && g_news == 0 && g_streams == 0);
    for (i = 0; i < bones; ++i) CHECK(g_infos[i].Refs == 1);
    Put(g_want, 0x98, (long)kept); if (kept) { Put(g_want, 0xac, (long)(kept * 2)); if (room) { Put(g_want, 0x84, 0x4321L); Put(g_want, 0xa4, (void*)g_block); Put(g_want, 0xa8, (void*)(g_block + kept * 2)); } }
    CHECK(memcmp(g_mesh, g_want, sizeof g_mesh) == 0);
    for (i = k = 0; i < bones; ++i) if (keep[i]) {
        const C3DBone2& a = g_array[k]; CHECK(a.NameCRC == (unsigned long)(1000 + i) && a.Parent == g_parents[i] && a.OriginalNoChildren == children[i]); for (int m = 0; m < 12; ++m) CHECK(a.Matrix[m] == (float)(i * 16 + m));
        if (room) CHECK(AT(unsigned short, g_block, k * 2) == k * 2 && g_block[kept * 2 + k * 2] == i + 1 && g_block[kept * 2 + k * 2 + 1] == 0); ++k;
    }
    CHECK(AT(long, &g_array[k], 0) == 0x44444444); CHECK(AT(long, g_block, room && kept ? kept * 4 : 0) == 0x3C3C3C3C);
    return 0;
}
int main()
{
    static const unsigned long marks[8] = { 0, 1, 2, 0x20, 0x44, 0x300, 0x0F0F0F0F, 0xFFFFFFFF }; int bones, i, room, chain;
    for (bones = 0; bones <= 38; bones += bones < 12 ? 1 : 13) for (i = 0; i < 8; ++i) for (room = 0; room < 2; ++room) for (chain = 0; chain < 2; ++chain) if (Run(bones, marks[i], marks[i] ^ (i & 1), room != 0, chain != 0)) return 1;
    printf("00a8b990_TEST PASS\n");
    return 0;
}
