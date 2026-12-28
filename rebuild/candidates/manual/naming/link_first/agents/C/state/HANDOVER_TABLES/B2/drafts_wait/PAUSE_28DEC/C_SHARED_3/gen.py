"""gen.py: the eight iterator rows of C_SHARED_3 and their tests"""
import os
D=os.path.dirname(os.path.abspath(__file__))+'/'
T={'J':'std::pair<long, long>','C':'NUISystem::CList*','W':'std::pair<CWideString, long>','K':'NUISystem::CComponent*'}
R=[('005b1546','+','C'),('005b167f','+','J'),('005b16e8','+','W'),('005b172e','+','K'),('005b198d','-','J'),('005b199e','-','C'),('005b19af','-','W'),('005b19c0','-','K')]
W={'005b1546':'It stands before std::__distance of the same iterator 0x005B155A, which has it expanded; all four source orders tried put it there.',
'005b167f':'It stands before 0x005B1690, a constructor that copies 4 and 8 bytes, as pair<CComponent* const, pair<long, long> > has it; all four source orders tried put it there.',
'005b16e8':'It stands before operator++ of the const iterator of map<long, long> 0x005B16FF, as in the model with the source order of FableWin.pdb; other orders give another place.',
'005b172e':'It stands behind operator++ of the const iterator of map<long, long> 0x005B16FF, as in the model with the source order of FableWin.pdb; other orders give another place.'}
OK={**{a:'PASS_'+a for a,_,_ in R},'005b1546':'REGIONX_OK',**{a:'RBTREEMAX_%s_PASS'%a for a,s,_ in R if s=='-'}}      # the pass texts of the catalog
M='First of four operator--|Second of four operator--|Third of four operator--|Fourth of four operator--'.split('|')
for i,(a,s,t) in enumerate(R):
    V='std::pair<NUISystem::CComponent* const, %s >'%T[t]; I='std::_Rb_tree_iterator<%s, std::_Nonconst_traits<%s > >'%(V,V); w='increment' if s=='+' else 'decrement'
    P={'J':'U?$pair@JJ@std@@','C':'PAVCList@2@','W':'U?$pair@VCWideString@@J@std@@','K':'PAV12@'}[t]; Q='U?$pair@QAVCComponent@NUISystem@@%s@std@@'%P
    leaf='??%s?$_Rb_tree_iterator@%sU?$_Nonconst_traits@%s@2@@std@@QAEAAU01@XZ'%('E' if s=='+' else 'F',Q,Q)
    why=W.get(a) or M[i-4]+' that stand together from 0x005B198D; their order is the one of the model with the source order of FableWin.pdb; other orders change it.'
    c=f'''// {I}::operator{s*2}() -- STLport 4.6
// The iterator of map<NUISystem::CComponent*, {T[t]} > in the object of CTCInventoryTrade: the node goes one step {"on" if s=="+" else "back"} through std::_Rb_global<bool>::_M_{w} ({"0x004292C0" if s=="+" else "0x004294E2"}).
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 17 bytes, compiled for size. Nothing in Fable.exe refers to it.
// Name: the operator is proven by the code. The element type comes from the place in the object, compared with a compiled model in the source order of FableWin.pdb; it may be
//   exchanged within the four types of the file. No PDB has the name: all three were built with another standard library.
//   {why}
'''
    if s=='+': c+='#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment only declared, as in the other rows of this file\n'
    c+='#include "stlport/fable_map.h"\n#pragma optimize("s", on)\nnamespace NUISystem { class CComponent; %s}\n%s\n'%('class CList; ' if t=='C' else '','class CWideString;' if t=='W' else '')
    c+='template %s&\n    %s::operator%s();\n'%(I,I,s*2); c=c.replace('\n\n\ntemplate','\n\ntemplate'); open(D+f'src/{a}.cpp','w').write(c)
    h=f'''// Behaviour test for 0x{a.upper()}: operator{s*2} of a tree iterator
// It links the row's own object. Expected from the code of Fable.exe: '''
    if s=='+':
        b=h+f'''the node of the iterator goes once to _M_increment, the result is stored, the iterator itself comes back.
#include <stdio.h>
static int g_fails, g_calls;
#define CHECK(c) do {{ if (!(c)) {{ ++g_fails; if (g_fails < 20) printf("line %d: %s\\n", __LINE__, #c); }} }} while (0)
namespace std {{ struct _Rb_tree_node_base {{ int words[4]; }};
template <class T> class _Rb_global {{ public: static _Rb_tree_node_base* __cdecl _M_increment(_Rb_tree_node_base* node); }}; }}
static std::_Rb_tree_node_base g_nodes[3]; static const int g_next[3] = {{ 2, 0, 1 }};
template <> std::_Rb_tree_node_base* __cdecl std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base* node)
{{
    ++g_calls; CHECK(node >= g_nodes && node < g_nodes + 3);
    return g_nodes + g_next[node - g_nodes];
}}
extern "C" void* __fastcall Function(void* iterator);
#pragma comment(linker, "/alternatename:@Function@4={leaf}")
int main()
{{
    for (int start = 0; start < 3; ++start)
    {{
        void* memory[3] = {{ (void*)0x11111111, g_nodes + start, (void*)0x22222222 }}; int at = start;
        for (int step = 0; step < 4; ++step)
        {{
            g_calls = 0; at = g_next[at];
            CHECK(Function(&memory[1]) == &memory[1]); CHECK(g_calls == 1); CHECK(memory[1] == g_nodes + at);
            CHECK(memory[0] == (void*)0x11111111 && memory[2] == (void*)0x22222222);
        }}
    }}
'''
    else:
        b=h+f'''the iterator goes to the node before it, from the end to the last one, and comes back itself. The object has _M_decrement of its own, equal to 0x004294E2.
#include <stdio.h>
static int g_fails;
#define CHECK(c) do {{ if (!(c)) {{ ++g_fails; if (g_fails < 20) printf("line %d: %s\\n", __LINE__, #c); }} }} while (0)
struct Node {{ bool black; Node* parent; Node* left; Node* right; }};
static Node g_head, g_n[7];                                                         // nodes 0 to 6 in the order of the keys, 3 on top, 1 and 5 below it
static void Set(int i, bool black, Node* parent, Node* left, Node* right) {{ g_n[i].black = black; g_n[i].parent = parent; g_n[i].left = left; g_n[i].right = right; }}
extern "C" void* __fastcall Function(void* iterator);
#pragma comment(linker, "/alternatename:@Function@4={leaf}")
int main()
{{
    g_head.black = false; g_head.parent = &g_n[3]; g_head.left = &g_n[0]; g_head.right = &g_n[6];
    Set(3, true, &g_head, &g_n[1], &g_n[5]); Set(1, false, &g_n[3], &g_n[0], &g_n[2]); Set(5, false, &g_n[3], &g_n[4], &g_n[6]);
    Set(0, true, &g_n[1], 0, 0); Set(2, true, &g_n[1], 0, 0); Set(4, true, &g_n[5], 0, 0); Set(6, true, &g_n[5], 0, 0);
    void* memory[3] = {{ (void*)0x11111111, &g_head, (void*)0x22222222 }};
    for (int i = 6; i >= 0; --i)
    {{
        CHECK(Function(&memory[1]) == &memory[1]); CHECK(memory[1] == &g_n[i]);
        CHECK(memory[0] == (void*)0x11111111 && memory[2] == (void*)0x22222222);
    }}
'''
    b+=f'''    printf(g_fails ? "{a}_TEST FAIL\\n" : "{OK[a]}\\n");
    return g_fails ? 1 : 0;
}}
'''
    open(D+f'tests/{a}.cpp','w').write(b)
