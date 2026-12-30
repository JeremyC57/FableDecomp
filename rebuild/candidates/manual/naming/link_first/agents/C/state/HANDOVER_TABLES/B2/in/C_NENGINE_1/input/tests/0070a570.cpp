// Behaviour test for 0x0070A570: CTCTextureDecal::PeekEngineDecals
// Decals over up to three textures in every order: one engine decal per texture, sorted by texture, the blends in the order of the decals; an unchanged object gives its list at once. The tree and the vectors are the test's own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Blend { long Texture; long Type; long Diffuse; long Specular; }; struct Blends { Blend* First; Blend* Last; Blend* End; }; struct Decal { long Texture; long Id; Blends List; };
static int g_copies;
static void SetDecal(Decal* d, int k, Blend* blends) { d->Texture = 100 + k; d->Id = 200 + k; d->List.First = blends; d->List.Last = blends + 1 + k % 3; d->List.End = d->List.Last; for (int i = 0; i < 3; ++i) { blends[i].Texture = 1000 * k + i; blends[i].Type = i; blends[i].Diffuse = 7 * k; blends[i].Specular = ~k; } }
static bool SameBlends(const Blends& a, const Blends& b) { int n = b.Last - b.First; return a.Last - a.First == n && (n == 0 || a.First != b.First) && !memcmp(a.First, b.First, n * sizeof(Blend)); }
static bool SameDecal(const Decal& a, const Decal& b) { return a.Texture == b.Texture && a.Id == b.Id && SameBlends(a.List, b.List); }
struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; long Key; Decal Value; }; struct Tree { TNode* Header; unsigned int Count; };
extern "C" Vec* __fastcall Function(char* self); static TNode* g_treeHeader;
#pragma comment(linker, "/alternatename:@Function@4=?PeekEngineDecals@CTCTextureDecal@@QAEABV?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@XZ")
class CEngineTextureDecal; namespace std { template<class A, class B> struct pair; template<class T> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class T> struct _Nonconst_traits; template<class T, class R> struct _Rb_tree_iterator { void* At; _Rb_tree_iterator(void* at) : At(at) { } };
template<class K, class V, class S, class L, class A> class _Rb_tree { public: template<class Q> _Rb_tree_iterator<V, _Nonconst_traits<V> > find(const Q& key); }; }
typedef std::pair<const long, CEngineTextureDecal> Value; typedef std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> > StdTree; typedef std::_Rb_tree_iterator<Value, std::_Nonconst_traits<Value> > StdIt;
template<> template<> StdIt StdTree::find<long>(const long& key) { Tree* t = (Tree*)this; TNode* n = t->Header->Parent; while (n && n->Key != key) n = key < n->Key ? n->Left : n->Right; return StdIt(n ? n : t->Header); }
extern "C" Blends* __fastcall CopyBlends(Blends* self, void*, const Blends* x) { ++g_copies; int n = x->Last - x->First; self->First = n ? (Blend*)malloc(n * sizeof(Blend)) : 0; self->Last = self->End = self->First + n; if (n) memcpy(self->First, x->First, n * sizeof(Blend)); return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z=@CopyBlends@12")
struct Item { long Key; Decal Value; };
extern "C" TNode** __fastcall InsertUnique(Tree* t, void*, TNode** result, const Item* x) { if (!t->Header->Parent) { CHECK(t->Count == 0 && t->Header->Color == false && t->Header->Left == t->Header && t->Header->Right == t->Header); g_treeHeader = t->Header; } TNode* y = t->Header; bool left = true; for (TNode* n = y->Parent; n; ) { y = n; left = x->Key < n->Key; CHECK(x->Key != n->Key); n = left ? n->Left : n->Right; } TNode* z = (TNode*)malloc(sizeof(TNode)); z->Color = true; z->Left = z->Right = 0; z->Parent = y; z->Key = x->Key; z->Value.Texture = x->Value.Texture; z->Value.Id = x->Value.Id; CopyBlends(&z->Value.List, 0, &x->Value.List);
    TNode* h = t->Header; if (y == h) h->Parent = h->Left = h->Right = z; else if (left) { y->Left = z; if (y == h->Left) h->Left = z; } else { y->Right = z; if (y == h->Right) h->Right = z; } ++t->Count; result[0] = z; ((char*)result)[4] = 1; return result; }
extern "C" void __fastcall EraseTree(Tree* t, void*, TNode* n) { while (n) { EraseTree(t, 0, n->Right); TNode* l = n->Left; free(n->Value.List.First); free(n); n = l; } }
extern "C" void __fastcall PushBlend(Blends* v, void*, const Blend* x) { int n = v->Last - v->First; if (v->Last == v->End) { Blend* p = (Blend*)malloc((n + 2) * sizeof(Blend)); if (n) { memcpy(p, v->First, n * sizeof(Blend)); free(v->First); } v->First = p; v->Last = p + n; v->End = p + n + 2; } *v->Last++ = *x; }
extern "C" Decal* __fastcall EraseRange(Vec* v, void*, Decal* first, Decal* last) { CHECK((char*)first == v->First && (char*)last == v->Last); for (Decal* d = first; d != last; ++d) free(d->List.First); v->Last = (char*)first; Log("cleared"); return first; }
static Decal g_storage[8]; static int g_grown;
extern "C" void __fastcall Overflow(Vec* v, void*, Decal* position, const Decal* x, const void* tag, unsigned int n, bool atEnd) { CHECK((char*)position == v->Last && tag != 0 && n == 1 && atEnd); ++g_grown; int have = (v->Last - v->First) / 20; memmove(g_storage, v->First, 20 * have); v->First = (char*)g_storage; v->Last = v->First + 20 * have; v->End = v->Last + 40; Decal* d = (Decal*)v->Last; d->Texture = x->Texture; d->Id = x->Id; CopyBlends(&d->List, 0, &x->List); v->Last += 20; }
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJVCEngineTextureDecal@@@2@@Z=@InsertUnique@16")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@Z=@EraseTree@12")
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEXABVCCompositeBlendDesc@@@Z=@PushBlend@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEPAVCEngineTextureDecal@@PAV3@0@Z=@EraseRange@16")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXPAVCEngineTextureDecal@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
struct Node { Node* Next; Node* Prev; long EntryId; long Texture; Blend Value; };
int main()
{
    for (int n = 0; n < 6; ++n) { int all = 1, i; for (i = 0; i < n; ++i) all *= 3; for (int code = 0; code < all; ++code) for (int old = 0; old < 2; ++old) {
        char self[0x24]; Node head, d[5]; head.Next = head.Prev = &head; int c = code; for (i = 0; i < n; ++i, c /= 3) { d[i].EntryId = 900 + i; d[i].Texture = 60 - 7 * (c % 3); d[i].Value.Texture = 10 + i; d[i].Value.Type = i; d[i].Value.Diffuse = i * i; d[i].Value.Specular = ~i; d[i].Prev = head.Prev; d[i].Next = &head; head.Prev->Next = &d[i]; head.Prev = &d[i]; }
        Decal first[3]; Fresh(); g_on = 1; for (i = 0; i < old; ++i) { first[i].Texture = 5; first[i].List.First = (Blend*)malloc(16); first[i].List.Last = first[i].List.End = first[i].List.First + 1; } At<Node*>(self, 0xC) = &head; Vec* v = &At<Vec>(self, 0x10); v->First = (char*)first; v->Last = (char*)(first + old); v->End = (char*)(first + 1); At<long>(self, 0x1C) = 3; self[0x20] = 1; g_grown = 0;
        g_treeHeader = 0; Poison(); CHECK(Function(self) == v); EXPECT("cleared "); if (n) CHECK(g_treeHeader && g_freed[g_frees - 1] == g_treeHeader && g_treeHeader->Parent == 0 && g_treeHeader->Left == g_treeHeader && g_treeHeader->Right == g_treeHeader); CHECK(self[0x20] == 0 && At<long>(self, 0x1C) == 3); Decal* p = (Decal*)v->First; int count = 0; for (int t = 46; t <= 60; t += 7) { int k = 0; for (i = 0; i < n; ++i) if (d[i].Texture == t) { CHECK((char*)&p[count] < v->Last && p[count].Texture == t && p[count].Id == 0 && k < p[count].List.Last - p[count].List.First && !memcmp(&p[count].List.First[k], &d[i].Value, sizeof(Blend))); ++k; } if (k) { CHECK(p[count].List.Last - p[count].List.First == k); ++count; } }
        CHECK(v->Last == (char*)(p + count) && g_grown == (count > 1 ? count > 3 ? 2 : 1 : 0)); CHECK(g_mallocs - g_frees == count);
        Fresh(); Poison(); CHECK(Function(self) == v); EXPECT(""); CHECK(v->Last == (char*)(p + count) && g_mallocs + g_frees == 0);
    } }
    printf(g_fails ? "0070a570_TEST FAIL\n" : "0070a570_TEST PASS\n");
    return g_fails ? 1 : 0;
}
