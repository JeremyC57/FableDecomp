import re
K='/opt/fable_lane/p9_b6/k53/'
PAT={'0053c9bc':'0053c9bc_TEST PASS','00a17570':'00a17570_TEST PASS'}; PAT.update({a:'PASS_'+a for a in '006153c0 0090b7d0 00936910 009c6730 009c67d0 00a16cb0'.split()}); PAT.update({a:'OK_'+a for a in '0065f1fa 0065f300 00660611 005bb5ae 005f8908'.split()})
for a,p in PAT.items():
    s=open(K+'thin/'+a+'.cpp').read(); code='\n'.join(l for l in s.split('\n') if not l.startswith('//') and not l.startswith('#pragma') and not l.startswith('template std') and l.strip())
    ty=re.search(r'template (std::_List_base<.*>)::~_List_base\(\);',s)[1]; clr='CLEAR_OUTOFLINE' in code; A=a.upper()
    decl=re.search(r'^// (std::_List_base<.*?>)::~_List_base\(\)',s)[1]
    if clr:
        t=f'''// Behaviour test for 0x{A} {decl}::~_List_base(): one call of clear(), then one free of the sentinel; no free for a null sentinel.
#include <stdio.h>
{code}

static int g_armed = 0, g_frees = 0, g_clears = 0, g_clear_after_free = 0;
static void* g_freed = 0;
static void* g_cleared = 0;
// Stands for the C runtime's free (0x00BFEA14): counts while armed and releases nothing (the node is static).
extern "C" void __cdecl free(void* p)
{{
    if (g_armed) {{ g_freed = p; ++g_frees; }}
}}
typedef {ty} CListBase;
template<> void {ty}::clear() {{ ++g_clears; g_cleared = this; if (g_frees) g_clear_after_free = 1; }}

int main(void)
{{
    static std::_List_node_base head;
    head._M_next = head._M_prev = &head;
    std::_List_node_base* storage = &head;      // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    bool ok = g_clears == 1 && g_cleared == &storage && g_frees == 1 && g_freed == &head && !g_clear_after_free && sizeof(CListBase) == 4;
    storage = 0; g_clears = g_frees = 0;
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    ok = ok && g_clears == 1 && g_frees == 0;
    printf(ok ? "{p}\\n" : "FAIL_%d_%d\\n", g_clears, g_frees);
    return ok ? 0 : 1;
}}
'''
    else:
        t=f'''// Behaviour test for 0x{A} {decl}::~_List_base(): frees both nodes and the sentinel, once each.
#include <stdio.h>
{code}

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed[8];
// Stands for the C runtime's free (0x00BFEA14): counts while armed around the call under test and releases nothing (the nodes are static).
extern "C" void __cdecl free(void* p)
{{
    if (g_armed) {{ if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }}
}}
typedef {ty} CListBase;

int main(void)
{{
    static std::_List_node_base head, a, b;
    head._M_next = &a; a._M_next = &b; b._M_next = &head;
    head._M_prev = &b; b._M_prev = &a; a._M_prev = &head;
    std::_List_node_base* storage = &head;      // the list is one word: the sentinel pointer
    g_armed = 1;
    ((CListBase*)&storage)->~CListBase();
    g_armed = 0;
    bool ok = g_frees == 3 && g_freed[0] == &a && g_freed[1] == &b && g_freed[2] == &head && sizeof(CListBase) == 4;
    printf(ok ? "{p}\\n" : "FAIL_%d\\n", g_frees);
    return ok ? 0 : 1;
}}
'''
    open(K+'tests/'+a+'_test.cpp','w').write(t)
