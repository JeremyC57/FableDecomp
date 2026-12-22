// std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_insert_overflow(position, x, __false_type, n, at_end) -- STLport 4.6 _vector.c
// Leaf: ?_M_insert_overflow@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@IAEXPAVCDialogueLayerDef@NSpeechGainManager@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472D79, size-optimised unit.
// Identity: called by _M_fill_insert 0x00472C2A. Was a local vector without its allocator argument.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
inline void* operator new(unsigned int, void* where) { return where; }

namespace NSpeechGainManager {
class CDialogueLayerDef { public:                          // retail sizeof 0x40, polymorphic
    unsigned long Data[15];                         // +0x04
    CDialogueLayerDef(const CDialogueLayerDef& other);   // 0x004663E7
    virtual ~CDialogueLayerDef();
};
}

namespace std {
struct __false_type { __false_type() { } };

template <class T> FABLE_FORCEINLINE const T& (max)(const T& a, const T& b) { return a < b ? b : a; }

template <class T1, class T2> FABLE_FORCEINLINE void _Construct(T1* p, const T2& value)
{
    new (p) T1(value);
}

template <class InputIter, class ForwardIter>
FABLE_FORCEINLINE ForwardIter __uninitialized_copy(InputIter first, InputIter last, ForwardIter result, const __false_type&)
{
    ForwardIter cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}

template <class ForwardIter, class Size, class T>
FABLE_FORCEINLINE ForwardIter __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&)
{
    ForwardIter cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(&*cur, x);
    return cur;
}

template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start;                                    // +0x00
    T* _M_finish;                                   // +0x04
    T* _M_end_of_storage;                           // +0x08
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    static FABLE_FORCEINLINE T* allocate(unsigned int n) { return n != 0 ? static_cast<T*>(malloc(n * sizeof(T))) : 0; }
protected:
    void _M_clear();                                // 0x0046638B
    FABLE_FORCEINLINE void _M_set(T* s, T* f, T* e) { _M_start = s; _M_finish = f; _M_end_of_storage = e; }
    void _M_insert_overflow(T* position, const T& x, const __false_type&, unsigned int fillLength, bool atEnd);
};

template <class T, class A>
void vector<T, A>::_M_insert_overflow(T* position, const T& x, const __false_type&, unsigned int fillLength, bool atEnd)
{
    const unsigned int oldSize = size();
    const unsigned int length = oldSize + (max)(oldSize, fillLength);
    T* newStart = allocate(length);
    T* newFinish = __uninitialized_copy(_M_start, position, newStart, __false_type());
    if (fillLength == 1) {
        _Construct(newFinish, x);
        ++newFinish;
    }
    else
        newFinish = __uninitialized_fill_n(newFinish, fillLength, x, __false_type());
    if (!atEnd)
        newFinish = __uninitialized_copy(position, _M_finish, newFinish, __false_type());
    _M_clear();
    _M_set(newStart, newFinish, newStart + length);
}

template void vector<NSpeechGainManager::CDialogueLayerDef>::_M_insert_overflow(NSpeechGainManager::CDialogueLayerDef* position,
    const NSpeechGainManager::CDialogueLayerDef& x, const __false_type&, unsigned int fillLength, bool atEnd);
}