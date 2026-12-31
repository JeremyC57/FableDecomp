// Behaviour test for 0x005957D9 NUISystem::CFrontEndManager::VerifySignatureCached: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@destroy@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@copy_wide@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z=@insert@16")
#pragma comment(linker, "/alternatename:?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z=@verify@4")
#pragma comment(linker, "/alternatename:@row@12=?VerifySignatureCached@CFrontEndManager@NUISystem@@QAE_NABVCWideString@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Node { long color; Node* parent; Node* left; Node* right; long key; unsigned char value; unsigned char pad[3]; };
struct Tree { Node* header; unsigned count; };
struct Pair { long key; unsigned char value; unsigned char pad[3]; };
static int g_bad;
static int g_finds, g_verifies, g_inserts, g_live, g_verdict; static const long* g_name; static Tree* g_tree; static Node* g_found; static void* g_strings[8];
extern "C" long* __fastcall copy_wide(long* t, void*, const long* from) { if (g_live < 8) g_strings[g_live] = t; ++g_live; *t = *from; return t; }
extern "C" void __fastcall destroy(long* t) { int i = 0; while (i < g_live && g_strings[i] != t) ++i; if (i == g_live) ++g_bad; else g_strings[i] = g_strings[--g_live]; *t = -1; }
static Node* __fastcall find(Tree* t, void*, const long* key) { ++g_finds; if (t != g_tree || key != g_name) ++g_bad; return g_found; }
class CWideString { public: long text; };
namespace std {   // the find template, by its linker name
template <class A, class B> struct pair; template <class P> struct _Select1st; template <class K> struct less; template <class T> class allocator; template <class V> struct _Rb_tree_node;
template <class K, class V, class S, class C, class A> class _Rb_tree { template <class X> _Rb_tree_node<V>* _M_find(const X& k) const; };
template <class K, class V, class S, class C, class A> template <class X> _Rb_tree_node<V>* _Rb_tree<K, V, S, C, A>::_M_find(const X& k) const { return (_Rb_tree_node<V>*)find((Tree*)this, 0, &k.text); }
typedef pair<const CWideString, bool> TPair; typedef _Rb_tree<CWideString, TPair, _Select1st<TPair>, less<CWideString>, allocator<TPair> > TTree;
template _Rb_tree_node<TPair>* TTree::_M_find<CWideString>(const CWideString&) const;
}
extern "C" int __fastcall verify(const long* name) { ++g_verifies; if (name != g_name || g_finds != 1 || g_inserts) ++g_bad; return 0x5500 | g_verdict; }
extern "C" void* __fastcall insert(Tree* t, void*, void** result, const Pair* v) { ++g_inserts; if (t != g_tree || g_verifies != 1 || v->key != *g_name || &v->key == g_name || v->value != g_verdict) ++g_bad; result[0] = 0; result[1] = 0; return result; }
extern "C" int __fastcall row(unsigned char* t, void*, const long* name);

int main()
{
    for (int found = 0; found < 2; ++found) for (int value = 0; value < 2; ++value) for (int verdict = 0; verdict < 2; ++verdict) {
        ++g_case;
        unsigned char o[216], was[216]; for (int i = 0; i < (int)sizeof o; ++i) o[i] = (unsigned char)(i * 3);
        Node header, node; memset(&header, 0x5A, sizeof header); memset(&node, 0x5A, sizeof node); header.value = (unsigned char)!value; node.value = (unsigned char)value;
        g_tree = (Tree*)(o + 0xC4); g_tree->header = &header; g_found = found ? &node : &header; memcpy(was, o, sizeof o);
        long name = 4242; g_name = &name; g_verdict = verdict; g_finds = g_verifies = g_inserts = g_live = g_bad = 0;
        int r = row(o, 0, &name) & 0xff;
        CHECK(g_bad == 0 && g_live == 0 && name == 4242 && g_finds == 1 && memcmp(o, was, sizeof o) == 0);
        CHECK(r == (found ? value : verdict) && g_verifies == !found && g_inserts == !found);
    }
    puts("005957d9_TEST PASS");
    return 0;
}
