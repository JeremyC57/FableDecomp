// Behaviour test for 0x00A80500 std::map<long, CANavQuadTreeNode*>::find(const long&) const (advisor kit r12): the row unit is included (no
// pasted copy). The tree's const find (0x00A7F880) is a fixture: the wrapper must forward its own tree and the caller's key reference and return
// the tree's iterator, for three keys (negative, zero, LONG_MAX).
#include <stdio.h>
#include "../src/compiled/00/a8/stdmaplongCANavQuadTreeNode_find_00a80500.cpp"
CCharString::CCharString():PStringData(0){}CCharString::CCharString(const CCharString&x):PStringData(x.PStringData){}CCharString::~CCharString(){}
static const void* expectedTree; static const void* expectedInput; static int calls, bad;
static std::_Rb_tree_node_base node;   // only its address is used
template<class K,class V,class Select,class Cmp,class A> template<class _KT>
typename std::_Rb_tree<K,V,Select,Cmp,A>::const_iterator std::_Rb_tree<K,V,Select,Cmp,A>::find(const _KT& key) const
{
    ++calls; if ((const void*)this != expectedTree || (const void*)&key != expectedInput) bad = 1;
    return const_iterator((typename const_iterator::_Link_type)(void*)&node);
}
int main()
{
    std::map<long, CANavQuadTreeNode*>* storage = (std::map<long, CANavQuadTreeNode*>*)new char[sizeof(std::map<long, CANavQuadTreeNode*>)];
    const std::map<long, CANavQuadTreeNode*>& values = *storage;
    long keys[] = { -4, 0, 2147483647L }; expectedTree = &values._M_t; bool ok = true;
    for (int i = 0; i < 3; ++i) {
        expectedInput = &keys[i];
        std::map<long, CANavQuadTreeNode*>::const_iterator result = values.find(keys[i]);
        ok = ok && !bad && result._M_node == (std::_Rb_tree_node_base*)(void*)&node;
    }
    ok = ok && calls == 3;
    puts(ok ? "00a80500_TEST PASS" : "00a80500_TEST FAIL");
    return ok ? 0 : 1;
}
