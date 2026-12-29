// Links the row object: CBankFile::FindIndexByFilename: the entries of the lowered file name, the first of the data type asked for.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_strings, g_wrong; static const void* g_live[40];                 // the objects that live, by their address
static void Born(const void* p) { ++g_strings; for (int i = 0; i < 40; ++i) if (!g_live[i]) { g_live[i] = p; return; } ++g_wrong; }
static bool Dies(const void* p) { --g_strings; for (int i = 0; i < 40; ++i) if (g_live[i] == p) { g_live[i] = 0; return true; } ++g_wrong; return false; }
class CCharString { public: CCharString(); CCharString(const char* text, long length); CCharString(const CCharString& other); ~CCharString(); CCharString GetAsLowerCase() const;
    const CCharString& operator+=(const char* text); const CCharString& operator+=(const CCharString& other); char* Text; };
static char* Copy(const char* a, const char* b) { char* r = (char*)malloc(strlen(a) + strlen(b) + 1); strcpy(r, a); strcat(r, b); return r; }
CCharString::CCharString() : Text(Copy("", "")) { Born(this); }
CCharString::CCharString(const char* text, long length) : Text(Copy(text, length == -1 ? "" : "!")) { Born(this); }
CCharString::CCharString(const CCharString& other) : Text(Copy(other.Text, "")) { Born(this); }
CCharString::~CCharString() { if (Dies(this)) free(Text); Text = 0; }

namespace std { struct pairless; template<class A, class B> struct pair { A first; B second; }; template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator;
template<class V> struct _Rb_tree_node { long color; _Rb_tree_node *parent, *left, *right; V value; };
template<class K, class V, class S, class C, class A> class _Rb_tree { _Rb_tree_node<V>* _M_lower_bound(const K& key) const; _Rb_tree_node<V>* _M_upper_bound(const K& key) const; }; }
typedef std::pair<const CCharString, unsigned long> Pair; typedef std::_Rb_tree_node<Pair> Node;
static Node *g_low, *g_high; static const void* g_tree; static char g_key[32]; static int g_bad, g_packed; static const void *g_bank, *g_types;
template<class K, class V, class S, class C, class A> std::_Rb_tree_node<V>* std::_Rb_tree<K, V, S, C, A>::_M_lower_bound(const K& key) const { if (this != g_tree) ++g_bad; strcpy(g_key, key.Text); return g_low; }
template<class K, class V, class S, class C, class A> std::_Rb_tree_node<V>* std::_Rb_tree<K, V, S, C, A>::_M_upper_bound(const K& key) const { if (this != g_tree) ++g_bad; if (strcmp(key.Text, "x.lug")) ++g_bad; return g_high; }
template class std::_Rb_tree<CCharString, Pair, std::_Select1st<Pair>, std::less<CCharString>, std::allocator<Pair> >;
class CPackedUIntArray { public: unsigned long operator[](unsigned long index) const; };
unsigned long CPackedUIntArray::operator[](unsigned long index) const { if (this != g_types) ++g_bad; ++g_packed; return 10 + index; }
class CBankFile { public: unsigned long FindIndexByFilename(const CCharString& path, long type) const; private: CCharString ConvertPathToFilename(const CCharString& path) const; };
CCharString CBankFile::ConvertPathToFilename(const CCharString& path) const { if (this != g_bank) ++g_bad; return CCharString(strrchr(path.Text, '/') + 1, -1); }
CCharString CCharString::GetAsLowerCase() const { CCharString r(*this); for (char* p = r.Text; *p; ++p) if (*p >= 'A' && *p <= 'Z') *p += 32; return r; }
#define CHECK(x) if (!(x)) { printf("009ccdf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long bank[64], place[10][6], table[12][3]; Node* node = (Node*)place; int i; memset(bank, 0, sizeof bank); memset(place, 0, sizeof place); memset(table, 0, sizeof table);
    CHECK(sizeof(Node) == 24)
    // the tree 1 to 8 in order, with node[0] as its head: root 4, its sons 2 and 8, under 2 the sons 1 and 3, under 8 the left son 5 with the right sons 6 and 7
    node[0].parent = &node[4]; node[0].left = &node[1]; node[0].right = &node[8]; node[4].parent = &node[0]; node[4].left = &node[2]; node[4].right = &node[8];
    node[2].parent = node[8].parent = &node[4]; node[2].left = &node[1]; node[2].right = &node[3]; node[1].parent = node[3].parent = &node[2];
    node[8].left = &node[5]; node[5].parent = &node[8]; node[5].right = &node[6]; node[6].parent = &node[5]; node[6].right = &node[7]; node[7].parent = &node[6];
    for (i = 1; i < 9; ++i) { node[i].value.second = i; ((unsigned char*)table[i])[8] = (unsigned char)(200 + i); }
    bank[0x20 / 4] = (unsigned long)table; g_bank = bank; g_tree = &bank[0xc4 / 4]; g_types = &bank[0x58 / 4]; g_low = &node[1]; g_high = &node[0];
    const CBankFile* self = (const CBankFile*)bank;
    {
        CCharString path("Data/Dir/X.LUG", -1);
        CHECK(self->FindIndexByFilename(path, -1) == 1 && strcmp(g_key, "x.lug") == 0)
        for (i = 1; i < 9; ++i) CHECK(self->FindIndexByFilename(path, 200 + i) == (unsigned long)i)       // the walk through the tree
        CHECK(self->FindIndexByFilename(path, 7) == 0 && g_packed == 0)
        g_low = &node[3]; CHECK(self->FindIndexByFilename(path, -1) == 3 && self->FindIndexByFilename(path, 202) == 0)
        g_high = &node[5]; CHECK(self->FindIndexByFilename(path, 204) == 4 && self->FindIndexByFilename(path, 205) == 0)
        bank[0x5c / 4] = 1; CHECK(self->FindIndexByFilename(path, 12) == 3 && self->FindIndexByFilename(path, 13) == 4 && g_packed == 3)     // the packed types, from entry 1 on
        g_low = g_high; CHECK(self->FindIndexByFilename(path, -1) == 0)
    }
    CHECK(g_strings == 0 && g_wrong == 0 && g_bad == 0)
    printf("009ccdf0_TEST PASS\n");
    return 0;
}
