// std::vector::push_back(const CScriptThing& x) -- append a script thing (placement copy with a counted-pointer reference) or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ADF90, length 72 bytes (+ int3 padding), `ret 4`.
// Identity: 38 callers across the script interface (0x008A8208 ... 0x00E622A4, e.g. the landed
//   CGameScriptInterface::GetAllCreaturesExcludingHero 0x008A89D0 inlines the same push_back). The catalog label
//   "Vector_PushBack_ScriptThing" is descriptive.
// Callees: vector<CScriptThing>::_M_insert_overflow @ 0x008AD5F0 (thiscall; position, x, the empty __false_type tag by
//   reference, fill length 1, at-end true).
// Shape: STLport 4.x `push_back`: `new (_M_finish) CScriptThing(x)` (placement null test, vtable 0x01238C8C, the
//   CCountedPointer copy constructor adding a reference) then `++_M_finish` (`add dword ptr [ecx+4],0Ch`); the
//   overflow call homes the empty tag in x's live argument slot, which VC7.1 does only with _M_insert_overflow's body
//   visible in the TU (GOTCHAS: a same-TU auto_inline(off) stand-in that reads x through its reference and never
//   touches the tag).
inline void* operator new(unsigned int, void* where) { return where; }
void __cdecl operator delete(void* p);                  // 0x00BFE9BC

#include "engine/CCountedPointer.h"


#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass {                // Ego_r.pdb, 12 bytes; vtable 0x01238C8C
public:
    CCountedPointer<CScriptThing> PImp;                 // +0x04
    virtual ~CScriptThing();
public:
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
};

namespace std {
struct __false_type { __false_type() { } };

template <class _Tp> class allocator;

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector {
public:
    _Tp* _M_start;                                      // +0x00
    _Tp* _M_finish;                                     // +0x04
    _Tp* _M_end_of_storage;                             // +0x08
    void push_back(const _Tp& __x);
protected:
    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend);
};

// Same-TU stand-in for the growth member 0x008AD5F0 (reads x through its reference only, never the tag).
#pragma auto_inline(off)
template <class _Tp, class _Alloc>
__declspec(noinline) void vector<_Tp, _Alloc>::_M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend)
{
    if (*(void* const*)&__x != (void*)__position)
        return;
    _M_finish = __position + __fill_len + __atend;
}
#pragma auto_inline(on)

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::push_back(const _Tp& __x)
{
    if (_M_finish != _M_end_of_storage) {
        new (_M_finish) _Tp(__x);
        ++_M_finish;
    }
    else
        _M_insert_overflow(_M_finish, __x, __false_type(), 1UL, true);
}
template void vector<CScriptThing>::push_back(const CScriptThing&);
}