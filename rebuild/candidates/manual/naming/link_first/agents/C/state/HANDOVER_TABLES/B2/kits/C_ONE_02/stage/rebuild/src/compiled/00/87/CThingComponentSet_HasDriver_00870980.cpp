// Leaf: ?HasDriver@CThingComponentSet@@QBE_NXZ
// CThingComponentSet::HasDriver() -- whether any entry names a driver component (an SGI find_if over the entries)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870980, 62 bytes (+ int3 padding).
// Callees: __find_if<CEntry*, CPred_EntryIsDriver>(first, last, pred, const random_access_iterator_tag&) @ 0x00870530
//          (the SGI algorithm TU is /Gr: first in ecx, last in edx, the by-value predicate and the tag reference on
//          the stack; it is unrolled by four; manifest "CWorldDriver_FindClosestMeshVolume" is propagated).
// Shape: the inline SGI find_if front end evaluates the iterators first (before the stack arguments); the empty predicate is value-initialised (`mov byte ptr [..],0` then its dword pushed), the tag is an empty
//   class with a user constructor bound to the const reference (its frame byte left untouched); the result is compared
//   with end() re-computed after the call (a separate statement: in one expression the end is CSE'd with the
//   argument) and returned through `return a != b;` (`xor edx,edx ; setne dl ; mov al,dl`).
class CPred_EntryIsDriver;
namespace std {
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class RandomAccessIter, class Predicate>
RandomAccessIter __fastcall __find_if(RandomAccessIter first, RandomAccessIter last, Predicate pred, const random_access_iterator_tag&);   // 0x00870530
template <class InputIter, class Predicate>
inline InputIter find_if(InputIter first, InputIter last, Predicate pred)
{
    return __find_if(first, last, pred, random_access_iterator_tag());
}
}
#pragma pack(push, 1)
class CDefString { public:
    long TablePos;
    CDefString() : TablePos(-1) { }
};
#pragma pack(pop)
template<class T, int N> class CSmallVector { public:
    T* Start;                                       // +0x00
    signed char Size;                               // +0x04
    const T* begin() const { return Start; }
    const T* end() const { return Start + Size; }
};
class CThingComponentSet { public:
#pragma pack(push, 1)
    class CEntry { public:
        CDefString Name;                            // +0x00
        unsigned long DriverType;                   // +0x04
        bool Override;                              // +0x08
        CEntry() : DriverType(0), Override(false) { }
    };
#pragma pack(pop)
    CSmallVector<CEntry, 8> Entries;                // +0x00
    bool HasDriver() const;
};
class CPred_EntryIsDriver { public:
    bool operator()(const CThingComponentSet::CEntry& entry) const;
};
bool CThingComponentSet::HasDriver() const
{
    const CEntry* found = std::find_if(Entries.begin(), Entries.end(), CPred_EntryIsDriver());
    return found != Entries.end();
}
