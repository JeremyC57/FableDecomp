// std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&) -- STLport copy constructor
// Leaf: ??0?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DFDE30, length 93 bytes.
// Callees: the vector base constructor @ 0x00DFDE90 (zero the three pointers, allocate n elements, set
// first/last/end), the element placement copy @ 0x008AC120 (`__fastcall`, destination in ecx, source in
// edx: store the vtable, copy the counted pointer and bump its count).
// The manifest label (CCombatWheel::ResetRings) is propagated; this body is a 12-byte-element vector copy
// (caller: CQ_TraderConflictGoodScript::AttackPeople @ 0x00DFD600; size() is the signed /12 reciprocal multiply). Shape: base-constructed with other.size() and a copied allocator (an empty temporary
// homed in the dead `other` argument slot), then the element copies into `_M_start` with other's bounds in
// callee-saved registers, and the running destination stored as `_M_finish`.
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

namespace std {
template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& value);   // 0x008AC120 for <CScriptThing, CScriptThing>
template <class T> class allocator { public: allocator() { } };   // empty; the user constructor keeps the temporary store-free

template <class T, class A> class _Vector_base { public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    _Vector_base(unsigned int n, const A& a);                 // 0x00DFDE90
};

static inline CScriptThing* CopyThings(const CScriptThing* first, const CScriptThing* last, CScriptThing* result)
{
    for (; first != last; ++first, ++result)
        _Construct(result, *first);
    return result;
}

template <class T, class A = allocator<T> > class vector : public _Vector_base<T, A> { public:
    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    A get_allocator() const { return A(); }
    vector(const vector& other) : _Vector_base<T, A>(other.size(), other.get_allocator())
    {
        this->_M_finish = CopyThings(other._M_start, other._M_finish, this->_M_start);
    }
};
}

template std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&);
