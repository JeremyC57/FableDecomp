// COwner_00517650::`scalar deleting destructor'(unsigned int) -- non-virtual: the std::_List_base<C2DLineF, std::allocator<C2DLineF> > member at +0x8 destroyed out of line, flag-tested delete
// Leaf: ??_GCOwner_00517650@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00517650, oracle length 33 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x8] ; call std::_List_base<C2DLineF, std::allocator<C2DLineF> >::~std::_List_base<C2DLineF, std::allocator<C2DLineF> > ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// `??_G` of a NON-polymorphic class (no vtable store anywhere): VC7.1 emits a scalar deleting
// destructor for any class with a non-trivial destructor that a translation unit deletes. The
// implicit destructor is inlined: the std::_List_base<C2DLineF, std::allocator<C2DLineF> > member at +0x8 is destroyed through its
// out-of-line destructor @ 0x005127A0, then bit 0 of the flag argument selects the flag-tested
// operator delete @ 0x00BFE9BC. The manifest label (`vector deleting destructor` of
// CLandscapeBackgroundPatch) is propagated across the family; the owner is named descriptively.
// One of 10 bodies of this shape.
class C2DLineF;
namespace std { template <class T> class allocator; template <class T, class A> class _List_base { public: void* _M_node; ~_List_base(); }; }

struct COwner_00517650 {
    unsigned char _pad[0x8];
    std::_List_base<C2DLineF, std::allocator<C2DLineF> > m_08;            // +0x8
};

// The delete-expression that makes the compiler emit COwner_00517650::`scalar deleting destructor'.
void Destroy_COwner_00517650(COwner_00517650* object)
{
    delete object;
}