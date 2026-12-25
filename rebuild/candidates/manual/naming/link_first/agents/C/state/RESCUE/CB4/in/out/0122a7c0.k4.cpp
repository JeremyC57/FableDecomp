// static map<long, NProfileTimer::CProfilingInfo> tree @ 0x013CA86C atexit destructor -- clear (recursive _M_erase @ 0x009D8460 from the root, header relinked to itself, size zeroed) then free the header node (free @ 0x00BFEA14)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A7C0, oracle length 84 bytes.
// Leaf: _$E2
//
// Retail bytes:  mov eax,[size] ; test eax,eax ; je F ; mov eax,[header] ; mov ecx,[eax+4] ; push ecx ; mov ecx,offset tree ; call _M_erase ; mov eax,[header] ; mov [eax+8],eax ; mov edx,[header] ; mov dword ptr [edx+4],0 ; mov eax,[header] ; mov [eax+0Ch],eax ; mov dword ptr [size],0 ; F: mov eax,[header] ; test eax,eax ; je R ; push eax ; call free ; pop ecx ; R: ret
// Compiler-generated dynamic atexit destructor (`??__F`) of a static STLport-style tree object at
// 0x013CA86C (header pointer, then the node count): the inlined destructor clears the tree when it
// holds nodes -- the recursive node release @ 0x009D8460 from the root, the header's left,
// parent and right links reset (each through a fresh load of the header pointer, since the
// stores may alias the static) and the count zeroed -- then returns the header node to the
// allocator, which frees it when non-null (free @ 0x00BFEA14). The manifest label is a
// descriptive name for the static; the element type is irrelevant here. One of 15
// bodies of this shape.
namespace NProfileTimer { class CProfilingInfo; }
namespace std { template <class A, class B> struct pair; }
namespace std { template <class T> struct less; }
namespace std { template <class T> class allocator; }
namespace std { template <class T> struct _Rb_tree_node; }
namespace std { template <class K, class V, class S, class C = less<K>, class A = allocator<V> > class _Rb_tree; }
namespace std { template <class T> struct _Select1st; }
extern "C" void __cdecl free(void* block);

namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
struct _Rb_tree_node<std::pair<long const, NProfileTimer::CProfilingInfo> > {
    long m_color;                          // +0
    _Rb_tree_node* m_parent;                       // +4
    _Rb_tree_node* m_left;                         // +8
    _Rb_tree_node* m_right;                        // +0xC
};
}

namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class _Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo> > > {
public:
    std::_Rb_tree_node<std::pair<long const, NProfileTimer::CProfilingInfo> >* m_header;                       // +0
    long m_size;                           // +4
    private: void _M_erase(std::_Rb_tree_node<std::pair<long const, NProfileTimer::CProfilingInfo> >*); public:               // 0x009D8460 recursive node release
    void Clear()
    {
        if (m_size != 0) {
            _M_erase(m_header->m_parent);
            m_header->m_left = m_header;
            m_header->m_parent = 0;
            m_header->m_right = m_header;
            m_size = 0;
        }
    }
    ~_Rb_tree()
    {
        Clear();
        if (m_header)
            free(m_header);
    }
};
}

static std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo> > > g_Cleanup_LTextTreeWalker_6_0122a7c0;             // 0x013CA86C
