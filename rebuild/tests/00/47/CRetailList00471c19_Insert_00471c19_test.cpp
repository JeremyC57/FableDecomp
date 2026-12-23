// 0x00471C19 std::list<COpinionTransientOffset>::insert(pos, first, last): the row's function hands its three iterators and the false-type tag to the dispatcher 0x00471C40
#include "../src/compiled/00/47/CRetailList00471c19_Insert_00471c19.cpp"
#include <stdio.h>
static int g_calls; static void *g_this, *g_pos, *g_first, *g_last;
template<> template<> void TTransientOffsets::_M_insert_dispatch<TTransientOffsets::const_iterator>(TTransientOffsets::iterator pos, TTransientOffsets::const_iterator first,
    TTransientOffsets::const_iterator last, const std::__false_type&)
{ ++g_calls; g_this = this; g_pos = pos._M_node; g_first = (void*)first._M_node; g_last = (void*)last._M_node; }
int main()
{
    void* nodes[3][8]; void* storage = nodes[0];
    TTransientOffsets& x = *(TTransientOffsets*)(void*)&storage;
    TTransientOffsets::iterator pos; TTransientOffsets::const_iterator first, last;
    *(void**)&pos = nodes[0]; *(void**)&first = nodes[1]; *(void**)&last = nodes[2];
    x.insert(pos, first, last);
    bool ok = g_calls == 1 && g_this == (void*)&x && g_pos == (void*)nodes[0] && g_first == (void*)nodes[1] && g_last == (void*)nodes[2];
    printf(ok ? "00471c19_TEST PASS\n" : "00471c19_TEST FAIL\n");
    return ok ? 0 : 1;
}
