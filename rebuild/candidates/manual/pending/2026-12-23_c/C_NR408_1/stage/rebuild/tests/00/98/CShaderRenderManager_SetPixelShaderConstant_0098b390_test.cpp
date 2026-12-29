// Test for 0x0098B390 CShaderRenderManager::SetPixelShaderConstant: the function under test comes from the object of its row, here it is only declared. The search in the
// map and the two push_back are small models; the test looks at what they are called with and at the table.
#include <stdio.h>
#include <string.h>
namespace std { template <class T0, class T1> class vector; }
namespace std { template <class T0> class allocator; }
template <class T0> class CIndexedArray;
class CCharString { public: void* PStringData; };
#include "engine/C4DVector.h"
struct CNameIndexNode { long color; CNameIndexNode* parent; CNameIndexNode* left; CNameIndexNode* right; CCharString key; long index; };
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"
struct CNameIndexMap { CNameIndexNode* header; unsigned long count; unsigned long compare; };
template <> class CIndexedArray<CCharString > { public:
    CCharString* first; CCharString* last; CCharString* end_of_storage; CNameIndexMap Map;
    void push_back(CCharString const&);
};
namespace std {
template <> class vector<C4DVector, std::allocator<C4DVector> > { public:
    C4DVector* first; C4DVector* last; C4DVector* end_of_storage;
    void push_back(C4DVector const&);
};
}
class CShaderRenderManager { public:
    unsigned char _pad000[0x3b4]; CIndexedArray<CCharString > PSConstNames; std::vector<C4DVector, std::allocator<C4DVector> > PSConstTable; unsigned int UpdateFlags;
    void SetPixelShaderConstant(const CCharString& name, const C4DVector& value);     // the row
};
static CNameIndexNode g_header, g_nodes[8]; static C4DVector g_table[8];
static int g_n, g_finds, g_names, g_values, g_bad; static const void* g_searched; static const void* g_named; static const void* g_pushed;
typedef std::pair<const CCharString, long> SPair;
typedef std::_Rb_tree<CCharString, SPair, std::_Select1st<SPair>, std::less<CCharString>, std::allocator<SPair> > STree;
namespace std {
template <> template <> _Rb_tree_node<SPair>* STree::_M_find(const CCharString& name) const
{
    ++g_finds; g_searched = this;
    for (int i = 0; i < g_n; ++i)
        if (g_nodes[i].key.PStringData == name.PStringData) return (_Rb_tree_node<SPair>*)&g_nodes[i];
    return (_Rb_tree_node<SPair>*)&g_header;
}
void vector<C4DVector, std::allocator<C4DVector> >::push_back(C4DVector const& value) { ++g_values; g_pushed = this; *last++ = value; last[-1].X = -1.0f; }   // X is wrong on purpose: the row stores the value again
}
void CIndexedArray<CCharString >::push_back(CCharString const& name) { ++g_names; g_named = this; g_nodes[g_n].key = name; g_nodes[g_n].index = g_n; ++g_n; }
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); ++g_bad; } } while (0)
static bool Is(int i, const C4DVector& v) { return memcmp(&g_table[i], &v, sizeof v) == 0; }
int main()
{
    static CShaderRenderManager m;
    CHECK((char*)&m.PSConstTable - (char*)&m == 0x3cc && (char*)&m.UpdateFlags - (char*)&m == 0x3d8);
    m.PSConstNames.Map.header = &g_header; m.PSConstTable.first = m.PSConstTable.last = g_table; m.PSConstTable.end_of_storage = g_table + 8; m.UpdateFlags = 0x10;
    CCharString a, b; a.PStringData = &a; b.PStringData = &b;
    C4DVector v(1, 2, 3, 4), w(5, 6, 7, 8), x(9, 10, 11, 12);
    m.SetPixelShaderConstant(a, v);                                         // a new name
    CHECK(g_finds == 1 && g_searched == &m.PSConstNames.Map && g_names == 1 && g_named == &m.PSConstNames && g_values == 1 && g_pushed == &m.PSConstTable);
    CHECK(Is(0, v) && m.UpdateFlags == 0x12);
    m.SetPixelShaderConstant(b, w);                                         // another new name goes behind it
    CHECK(g_names == 2 && g_values == 2 && Is(0, v) && Is(1, w));
    m.UpdateFlags = 0;
    m.SetPixelShaderConstant(a, x);                                         // a known name: its own place, nothing new
    CHECK(g_names == 2 && g_values == 2 && Is(0, x) && Is(1, w) && m.UpdateFlags == 2);
    g_nodes[1].index = -1;                                                  // a name with the index -1 counts as new
    m.SetPixelShaderConstant(b, v);
    CHECK(g_names == 3 && g_values == 3 && Is(2, v) && Is(1, w) && g_finds == 4);
    puts(g_bad ? "0098b390_TEST FAIL" : "0098b390_TEST PASS");
    return g_bad != 0;
}
