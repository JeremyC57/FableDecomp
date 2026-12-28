// CDefendingCombatantInfo::CCombatRing::GetAllProngs(vector<CProng*>& prongs) -- append the address of every prong of this combat ring to the caller's vector
// Leaf: ?GetAllProngs@CCombatRing@CDefendingCombatantInfo@@QAEXAAV?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EAB00, 81 bytes, thiscall, `ret 4`.
// Identity (proven): Ego_r.pdb CDefendingCombatantInfo::CCombatRing (RotationAngle, DeltaRotation, Index, RingThickness,
//   Prongs vector<CProng> +0x10) with 0x1C-byte CProng elements (POccupier CIntelligentPointer at +0x14); the PDB's two
//   vector<CProng*>& collectors are GetAllFreeProngs then GetAllProngs in donor order, and retail has the free-prong filter
//   (IS_THING_ALIVE on +0x14) at 0x006EAA90 right before this unfiltered copy. The catalog label
//   "CMusicManager::ResetMusicEntriesOffsets" is propagated (that PDB function takes no argument).
// Callees: vector<CProng*>::_M_insert_overflow(pos, x, __true_type, 1, true) 0x006F25A0 (both collectors call it).
// Shape: STLport push_back inlined over a plain iterator loop (end re-read each pass); `&*it` is an rvalue, so VC7.1 homes
//   it in the dead `prongs` argument slot and the empty __true_type temporary shares that slot -- with the overflow
//   callee's STLport body in sight under auto_inline(off) (the landed 0x0070D0A0 idiom).
extern "C" void* __cdecl malloc(unsigned int size);                              // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                                       // 0x00BFEA14
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int size); // 0x00BFEAE6
inline void* operator new(unsigned int, void* where) { return where; }

namespace std {
struct __true_type { __true_type() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
inline void* __copy_trivial(const void* __first, const void* __last, void* __result)
{
    return (__last == __first) ? __result
                               : ((char*)memmove(__result, __first, ((const char*)__last - (const char*)__first)))
                                     + ((const char*)__last - (const char*)__first);
}
template <class _OutputIter, class _Size, class _Tp>
inline _OutputIter fill_n(_OutputIter __first, _Size __n, const _Tp& __value)
{
    for (; __n > 0; --__n, ++__first)
        *__first = __value;
    return __first;
}
template <class _Tp> class allocator {
public:
    allocator() { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* iterator;
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    typedef _Tp* pointer;
    typedef unsigned int size_type;
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    protected:
    void _M_clear()
    {
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __true_type&, unsigned int __fill_len, bool __atend);   // 0x006F25A0
    public:
    void push_back(const _Tp& __x)
    {
        if (this->_M_finish != this->_M_end_of_storage._M_data) {
            new (this->_M_finish) _Tp(__x);
            ++this->_M_finish;
        }
        else
            _M_insert_overflow(this->_M_finish, __x, __true_type(), 1UL, true);
    }
};
// STLport's POD growth 0x006F25A0, out of line in retail; its body is in sight: VC7.1 uses what it learns from it.
#pragma auto_inline(off)
template <class _Tp, class _Alloc>
__declspec(noinline) void vector<_Tp, _Alloc>::_M_insert_overflow(_Tp* __position, const _Tp& __x, const __true_type&, unsigned int __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = (pointer)__copy_trivial(this->_M_start, __position, __new_start);
    __new_finish = fill_n(__new_finish, __fill_len, __x);
    if (!__atend)
        __new_finish = (pointer)__copy_trivial(__position, this->_M_finish, __new_finish);
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}
#pragma auto_inline(on)
}

class CThingCreatureBase;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"

class CDefendingCombatantInfo {
public:
    class CProng {
    public:
        bool                                    Blocked;              // +0x00
        unsigned char                           _prong[0xC];          // +0x01 C3DVector Prong (packed)
        long                                    ProngBlockageTimer;   // +0x10 (retail +0x10)
        CIntelligentPointer<CThingCreatureBase> POccupier;            // +0x14
    };
    class CCombatRing {
    public:
        float RotationAngle;                                // +0x00
        float DeltaRotation;                                // +0x04
        long  Index;                                        // +0x08
        float RingThickness;                                // +0x0C
        std::vector<CProng> Prongs;                         // +0x10
        void GetAllProngs(std::vector<CProng*>& prongs);
    };
};

void CDefendingCombatantInfo::CCombatRing::GetAllProngs(std::vector<CProng*>& prongs)
{
    for (std::vector<CProng>::iterator it = Prongs.begin(); it != Prongs.end(); ++it)
        prongs.push_back(&*it);
}