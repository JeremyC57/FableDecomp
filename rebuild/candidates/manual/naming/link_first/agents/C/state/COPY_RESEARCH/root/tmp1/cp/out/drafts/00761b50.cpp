// CTCShapeManager::GetBestTrack(const NShape::CTrack** out) const -- find the first persistent shape that is a track; write it through out and return whether one exists
// Leaf: ?GetBestTrack@CTCShapeManager@@QBE_NPAPBVCTrack@NShape@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00761B50, 56 bytes, `ret 4`.
// Identity: Ego_r.pdb ?GetBestTrack@CTCShapeManager@@QBE_NPAPBVCTrack@NShape@@@Z (the manifest's "Map_FindByKey" is a
//   forge autoname). Callers: CTCCameraPointTrack::Validate 0x0075DC48, CTCCameraPointTrack::GetActiveCameraPosition
//   0x0075DCA6, 0x0087B893.
// Callee: STLport __find_if<CCountedPointer<NShape::CShape>*, NShape::CIsShapeTrack>(first, last, pred,
//   const random_access_iterator_tag&) @ 0x007649D0 (/Gr: first ecx, last edx; the unrolled-by-4 loop that copies each
//   element into the by-value predicate, calls CShape slot 1 GetType and tests `== 1`).
// Shape: `std::find_if(PersistantShapes.begin(), PersistantShapes.end(), NShape::CIsShapeTrack())` -- the empty POD
//   predicate is value-initialised (`mov byte [esp+8],0`) and pushed as a dword, the iterator tag is homed in the out
//   argument slot; end is re-read after the call; the hit's shape pointer is stored through out.
// Layout: retail CTCShapeManager (as the landed 0x00760910): PersistantShapes (vector<CCountedPointer<NShape::CShape> >,
//   8-byte elements {Data, Info}) +0x0C/+0x10/+0x14, SelectedShape +0x18.
class CThing;
#include "engine/CCountedPointer.h"

namespace NShape {
class CShape {
public:
    virtual void v00();
    virtual long GetType() const;                           // slot 1 (+0x04)
    void DeleteData();
};
class CTrack : public CShape {
};
}


namespace NShape {
class CIsShapeTrack { public:
    bool operator()(CCountedPointer<CShape> shape) const { return shape->GetType() == 1; }
};
}

namespace std {
struct input_iterator_tag { };
struct forward_iterator_tag : public input_iterator_tag { };
struct bidirectional_iterator_tag : public forward_iterator_tag { };
struct random_access_iterator_tag : public bidirectional_iterator_tag { };
template <class _Tp> inline random_access_iterator_tag iterator_category(const _Tp*)
{
    return random_access_iterator_tag();
}

// 0x007649D0 is retail's out-of-line COMDAT; the same-TU body (STLport's loop, the tag never touched) lets VC7.1 home
// the caller's empty tag temporary in the out argument slot as retail does.
template <class _RandomAccessIter, class _Predicate>
_RandomAccessIter __fastcall __find_if(_RandomAccessIter __first, _RandomAccessIter __last,
                                                            _Predicate __pred, const random_access_iterator_tag&)
{
    int __trip_count = (__last - __first) >> 2;

    for (; __trip_count > 0; --__trip_count) {
        if (__pred(*__first)) return __first;
        ++__first;

        if (__pred(*__first)) return __first;
        ++__first;

        if (__pred(*__first)) return __first;
        ++__first;

        if (__pred(*__first)) return __first;
        ++__first;
    }

    switch (__last - __first) {
    case 3:
        if (__pred(*__first)) return __first;
        ++__first;
    case 2:
        if (__pred(*__first)) return __first;
        ++__first;
    case 1:
        if (__pred(*__first)) return __first;
    case 0:
    default:
        return __last;
    }
}

template <class _InputIter, class _Predicate>
inline _InputIter find_if(_InputIter __first, _InputIter __last, _Predicate __pred)
{
    return __find_if(__first, __last, __pred, iterator_category(__first));
}

template <class _Tp> class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    const _Tp* begin() const { return _M_start; }
    const _Tp* end() const { return _M_finish; }
};
}

class CTCShapeManager {
public:
    virtual void v00();
    CThing* ParentThing;                                                  // +0x04 (CTCBase)
    bool ToBeRemoved;                                                     // +0x08
    bool IsInGlobalUpdateTCs;                                             // +0x09
    std::vector<CCountedPointer<NShape::CShape> > PersistantShapes;      // +0x0C
    const CCountedPointer<NShape::CShape>* SelectedShape;                 // +0x18
    bool GetBestTrack(const NShape::CTrack** out) const;
};

bool CTCShapeManager::GetBestTrack(const NShape::CTrack** out) const
{
    const CCountedPointer<NShape::CShape>* it =
        std::find_if(PersistantShapes.begin(), PersistantShapes.end(), NShape::CIsShapeTrack());
    if (it != PersistantShapes.end()) {
        *out = static_cast<const NShape::CTrack*>((*it).operator->());
        return true;
    }
    return false;
}
