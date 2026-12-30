// Behaviour test for 0x005542F0 NUISystem::CMorphingSprite::GetDataFromDef(), linked with the row's object: every state's graphic goes into GraphicIndices under the state's number, its first frame starts loading
// and is then asked for at once; the four ways of GetFrame (loaded, no data yet, data without a frame, a coarser level loaded) are all taken.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
struct Entry : Node { unsigned long Key, Value; };
static char g_def[0x228], g_sprite[0x19c], g_bank[0x1f0], g_manager[0x20], g_infos[5][0x2c], g_frames[5][0x10], g_datas[5][0x44], g_images[5][0x20], g_owner[2][0x30], g_managed[0x20];
static char g_new[0x44];
static int FrameOf(const void* p) { for (int i = 0; i < 5; ++i) if (p == g_frames[i]) return i; return -1; }
static int DataOf(const void* p) { for (int i = 0; i < 5; ++i) if (p == g_datas[i]) return i; return p == g_new ? 9 : -1; }
static void Two(unsigned long a, unsigned long b) { Word("("); Number((long)a); Word(","); Number((long)b); Word("); "); }
class CGraphicInfoFrame {
public:
    class CFrameData { public: CFrameData(const CGraphicInfoFrame* frame); void BeginLoading(unsigned long mipmap_level, unsigned long flags); };
    void BeginLoading(unsigned long mipmap_level, unsigned long flags) const;
private:
    bool InternalGetFrameForcedLoading(unsigned long flags) const;
};
static bool g_forced = false;
CGraphicInfoFrame::CFrameData::CFrameData(const CGraphicInfoFrame* frame) { Word("make "); Number(FrameOf(frame)); Word((void*)this == g_new ? "; " : "?; "); }                       // 0x009FE380
void CGraphicInfoFrame::CFrameData::BeginLoading(unsigned long m, unsigned long f) { Word("load data "); Number(DataOf(this)); Two(m, f); }                                               // 0x009FDE80
void CGraphicInfoFrame::BeginLoading(unsigned long m, unsigned long f) const { Word("load "); Number(FrameOf(this)); Two(m, f); }                                                         // 0x009FE620
bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long f) const { Word("force "); Number(FrameOf(this)); Word("("); Number((long)f); Word("); "); return g_forced; }     // 0x009FF6B0
class CResource { private: void ListInsert(CResource* before, CResource* after); void ListRemove(); };
static const char* Resource(const void* p) { return p == g_managed ? "texture" : DataOf(p) >= 0 ? "data" : "?"; }
void CResource::ListInsert(CResource* before, CResource* after) { Word("insert "); Word(Resource(this)); Word((void*)before == g_owner[0] || (void*)before == g_owner[1] ? "" : "?"); Word((char*)after == (char*)before + 4 ? "; " : "?; "); }   // 0x009FBF90
void CResource::ListRemove() { Word("remove "); Word(Resource(this)); Word("; "); }                                                                                                       // 0x009FBFB0
class CGraphicFrameData { public: void Uninitialise(); };
void CGraphicFrameData::Uninitialise() { Word("uninitialise; "); }                                                                                                                         // 0x009FCBA0
namespace NUISystem { class CManager { public: static CManager* __fastcall GetInstance(); }; class CMorphingSprite { public: void GetDataFromDef(); }; }
NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance() { return (CManager*)g_manager; }                                                                                        // 0x0041E5F2
void* __cdecl operator new(size_t size) { Word(size == 0x44 ? "new; " : "new?; "); return g_new; }
void __cdecl operator delete(void*) { Word("delete? "); }
static void* g_table[112];
static void* __fastcall LoadAndReturnDef(void* self, int, void** result) { Word(self == g_sprite ? "def; " : "def? "); *result = g_def; return result; }
static void __fastcall DeleteDef(void* self) { Word(self == g_def ? "def gone; " : "def? "); }

int main()
{
    int i; for (i = 0; i < 112; ++i) g_table[i] = (void*)UnusedSlot;
    g_table[108] = (void*)LoadAndReturnDef; static void* defTable[2]; defTable[0] = (void*)UnusedSlot; defTable[1] = (void*)DeleteDef;
    static const unsigned long graphics[4] = { 2, 0, 4, 1 };                                              // of the four states: loaded, no data, data without a frame, a coarser level
    static char states[4][0x7c]; for (i = 0; i < 4; ++i) Put(states[i], 0x3c, graphics[i]);
    Put(g_def, 0, (void*)defTable); Put(g_def, 4, 1L); Put(g_def, 0x40, (void*)states); Put(g_def, 0x44, (void*)(states + 4));
    static long bankInfo[3]; bankInfo[0] = 4; Put(g_manager, 0x10, (void*)g_bank); Put(g_manager, 0x14, (void*)bankInfo);
    Put(g_bank, 0x1e0, (void*)g_infos); Put(g_bank, 0x1e4, (void*)(g_infos + 5)); Put(g_bank, 0x194, 777L);
    for (i = 0; i < 5; ++i) { Put(g_infos[i], 0x28, (void*)g_frames[i]); Put(g_infos[i], 0x20, (void*)g_bank); Put(g_frames[i], 0x0c, (void*)g_infos[i]); Put(g_images[i], 0, 1L); }
    for (i = 1; i < 5; ++i) Put(g_frames[i], 8, (void*)g_datas[i]);
    Put(g_datas[2], 0x1c, (void*)g_images[2]); g_datas[2][0x3a] = 5; g_datas[2][0x38] = 0;                  // graphic 2: loaded, level 0, last touched at level 5
    Put(g_datas[2], 0x24, (void*)g_managed); Put(g_managed, 8, (void*)g_owner[0]); Put(g_managed, 0x18, 1L); Put(g_owner[0], 0x2c, 50L);
    Put(g_datas[2], 8, (void*)g_owner[1]); Put(g_datas[2], 0x18, 1L); Put(g_owner[1], 0x2c, 60L);
    Put(g_owner[0], 0x10, (void*)g_owner[0]); Put(g_owner[1], 0x10, (void*)g_owner[1]);
    Put(g_datas[1], 0x1c, (void*)g_images[1]); g_datas[1][0x38] = 2; g_datas[1][0x3a] = 0;                  // graphic 1: only level 2 is there
    static Node header; header.Left = header.Right = &header; Put(g_sprite, 0x18c, &header); Put(g_sprite, 0, (void*)g_table);
    ((NUISystem::CMorphingSprite*)g_sprite)->GetDataFromDef();
    CHECK(strcmp(g_words, "def; "
        "load 2(0,16); remove texture; insert texture; remove data; insert data; "
        "load 0(0,16); new; make 0; load data 9(0,1); force 0(1); "
        "load 4(0,16); load data 4(0,1); force 4(1); "
        "load 1(0,16); load data 1(0,1); def gone; ") == 0);
    CHECK(AT(long, g_datas[2], 0x3c) == 777 && AT(long, g_datas[1], 0x3c) == 777 && g_datas[2][0x3a] == 0 && AT(long, g_managed, 0x18) == 50 && AT(long, g_datas[2], 0x18) == 60 && AT(void*, g_frames[0], 8) == g_new);
    CHECK(AT(long, g_sprite, 0x190) == 4 && bankInfo[0] == 4);
    unsigned long key = 0; Node* n = header.Left;                                                         // the map: state number -> graphic
    for (n = header.Parent; n->Left; n = n->Left) { }
    for (; n && key < 4; n = n->Right, ++key) CHECK(((Entry*)n)->Key == key && ((Entry*)n)->Value == graphics[key]);
    CHECK(key == 4);
    for (i = 0; i < 5; ++i) CHECK(AT(long, g_images[i], 0) == 1);                                          // the local frame gives its reference back
    puts("005542f0_TEST PASS");
    return 0;
}
