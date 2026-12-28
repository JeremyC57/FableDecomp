// Behaviour test for 0x005B16E8: operator++ of a tree iterator
// It links the row's own object. Expected from the code of Fable.exe: the node of the iterator goes once to _M_increment, the result is stored, the iterator itself comes back.
#include <stdio.h>
static int g_fails, g_calls;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std { struct _Rb_tree_node_base { int words[4]; };
template <class T> class _Rb_global { public: static _Rb_tree_node_base* __cdecl _M_increment(_Rb_tree_node_base* node); }; }
static std::_Rb_tree_node_base g_nodes[3]; static const int g_next[3] = { 2, 0, 1 };
template <> std::_Rb_tree_node_base* __cdecl std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base* node)
{
    ++g_calls; CHECK(node >= g_nodes && node < g_nodes + 3);
    return g_nodes + g_next[node - g_nodes];
}
extern "C" void* __fastcall Function(void* iterator);
#pragma comment(linker, "/alternatename:@Function@4=??E?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAEAAU01@XZ")
int main()
{
    for (int start = 0; start < 3; ++start)
    {
        void* memory[3] = { (void*)0x11111111, g_nodes + start, (void*)0x22222222 }; int at = start;
        for (int step = 0; step < 4; ++step)
        {
            g_calls = 0; at = g_next[at];
            CHECK(Function(&memory[1]) == &memory[1]); CHECK(g_calls == 1); CHECK(memory[1] == g_nodes + at);
            CHECK(memory[0] == (void*)0x11111111 && memory[2] == (void*)0x22222222);
        }
    }
    printf(g_fails ? "005b16e8_TEST FAIL\n" : "PASS_005b16e8\n");
    return g_fails ? 1 : 0;
}
