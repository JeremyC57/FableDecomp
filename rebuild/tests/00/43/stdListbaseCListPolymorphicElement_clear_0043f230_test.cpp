// Behaviour test for 0x0043F230 std::_List_base<CIntelligentPointer<const CThing>>::clear (DEF24 port): the shared STLport body verbatim over a
// model element with a virtual destructor. Checks: every element destroyed once, every node freed, the sentinel relinked to itself and kept;
// clearing an empty list does nothing.
#include <new>
#include <stdio.h>
#include <stdlib.h>
static int g_fail = 0, g_dtors = 0, g_frees = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
// Model of the element: CBaseIntelligentPointer's virtual destructor (engine/CIntelligentPointer.h) counted.
struct CElement { virtual ~CElement() { ++g_dtors; } void* Pointer; };
static void FreeCounted(void* p) { ++g_frees; free(p); }
struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
struct _List_node : _List_node_base { CElement _M_data; };
// The shared stlport/fable_containers.h bodies (clear(): _list.c; ~_List_base(): clear() then deallocate(_M_node._M_data, 1)).
struct _List_base {
    _List_node* _M_data;
    void clear() {
        _List_node* cur=(_List_node*)_M_data->_M_next;
        while(cur!=_M_data) {
            _List_node* tmp=cur;
            cur=(_List_node*)cur->_M_next;
            tmp->_M_data.~CElement();
            FreeCounted(tmp);
        }
        _M_data->_M_next=_M_data;
        _M_data->_M_prev=_M_data;
    }
    void destroy() { clear(); if (_M_data) FreeCounted(_M_data); }
};
static void Build(_List_base& l, int n) {
    l._M_data = (_List_node*)malloc(sizeof(_List_node)); l._M_data->_M_next = l._M_data; l._M_data->_M_prev = l._M_data;
    for (int i = 0; i < n; ++i) { _List_node* x = (_List_node*)malloc(sizeof(_List_node)); new (&x->_M_data) CElement();
        x->_M_next = l._M_data; x->_M_prev = l._M_data->_M_prev; l._M_data->_M_prev->_M_next = x; l._M_data->_M_prev = x; }
}
int main()
{
    _List_base l; Build(l, 3);
    _List_node* s = l._M_data;
    l.clear();
    CHECK(g_dtors == 3 && g_frees == 3);
    CHECK(l._M_data == s && s->_M_next == s && s->_M_prev == s);
    l.clear();
    CHECK(g_dtors == 3 && g_frees == 3);
    free(s);
    if (g_fail == 0) printf("0043f230_TEST PASS\n");
    return g_fail;
}
