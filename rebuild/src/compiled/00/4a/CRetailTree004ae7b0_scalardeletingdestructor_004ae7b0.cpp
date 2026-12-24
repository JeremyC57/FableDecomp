// std::_Rb_tree<long, pair<const long, CScriptConversation>, ...>::`scalar deleting destructor'(unsigned int flags) -- destroy the STLport tree of a map<long, CScriptConversation>: when it holds nodes (+4) erase the subtree under the head's parent (0x004AE490, _M_erase), relink the head (+8/+0xc to itself, +4 null) and zero the count; free the head node (0x00BFEA14) and the tree for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE7B0, length 96 bytes.
// Leaf: ??_G?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAEPAXI@Z
// The chunk label is propagated; the element type is the one whose destructor 0x004AE0E0 the _M_erase 0x004AE490 calls. Shape: no vtable, the head re-read after every store (the stores may alias it), `this` in esi, `ret 4`.
class CScriptConversation;
namespace std { template <class A, class B> struct pair; }
namespace std { template <class T> struct less; }
namespace std { template <class T> class allocator; }
namespace std { template <class T> struct _Rb_tree_node; }
namespace std { template <class K, class V, class S, class C = less<K>, class A = allocator<V> > class _Rb_tree; }
namespace std { template <class T> struct _Select1st; }
void __cdecl operator delete(void* block);         // 0x00BFE9BC
extern "C" void __cdecl free(void* block);        // 0x00BFEA14
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
struct _Rb_tree_node<std::pair<long const, CScriptConversation> > {                           // retail tree node: +4 parent, +8 left, +0xc right
    unsigned char   _pad[4];
    _Rb_tree_node* m_pParent;                     // +0x04
    _Rb_tree_node* m_pLeft;                       // +0x08
    _Rb_tree_node* m_pRight;                      // +0x0c
};
}
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class _Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation> > > {
public:
    std::_Rb_tree_node<std::pair<long const, CScriptConversation> >* m_pHead;                       // +0x00
    long            m_size;                        // +0x04
    private: void _M_erase(std::_Rb_tree_node<std::pair<long const, CScriptConversation> >*); public:              // 0x004AE490 (landed as CTreeOwner_004ae490::FreeTree; labelled "LTextTreeWalkThrough::BuildTreeArray")
    ~_Rb_tree()
    {
        if (m_size != 0) {
            _M_erase(m_pHead->m_pParent);
            m_pHead->m_pLeft = m_pHead;
            m_pHead->m_pParent = 0;
            m_pHead->m_pRight = m_pHead;
            m_size = 0;
        }
        if (m_pHead)
            free(m_pHead);
    }
};
}

void Kill_004ae7b0(std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation> > >* object)                      // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete object;
}