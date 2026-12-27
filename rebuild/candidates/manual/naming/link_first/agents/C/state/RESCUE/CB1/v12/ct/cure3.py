import sys,os
B,o,kw1,kw2=sys.argv[1:5]; t=open(B).read(); a='} // namespace std\ntemplate <class T> class CArray'; assert t.count(a)==1
t=t.replace(a,'''// Fidelity: scaffolding, not retail. The two functions of the symbol trees with their text above, compiled for size as their homes 0x005795C3 and 0x0057988C are;
// ~CBankFile, which is compiled for speed, expands both.
#pragma optimize("s", on)
typedef _Rb_tree<CCharString, pair<const CCharString, unsigned long>, _Select1st<pair<const CCharString, unsigned long> >, less<CCharString>,
    allocator<pair<const CCharString, unsigned long> > > TSymbolTree;
template <> %s void TSymbolTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(_M_root());
        _M_leftmost() = this->_M_header._M_data;
        _M_root() = 0;
        _M_rightmost() = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
template <> %s TSymbolTree::~_Rb_tree() { clear(); }
#pragma optimize("", on)
'''%(kw1,kw2)+a); open(o,'w').write(t)
