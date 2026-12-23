// CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing& thing) -- thing-component constructor: the CTCUserActionPointBase base, the vtable, then the empty member vector
// Leaf: ??0CTCNamedUserActionPoints@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0398, 35 bytes, thiscall, `ret 4` (size-optimised module).
// Identity (proven): stores vtable 0x01241F24 (RTTI .?AVCTCNamedUserActionPoints@@); Ego_r.pdb ??0CTCNamedUserActionPoints@@QAE@AAVCThing@@@Z with Names (vector<CCharString>) at +0x34, right after the 0x34-byte CTCUserActionPointBase (two 12-byte vectors, two longs, an intelligent pointer after the CTCBase part); the base constructor 0x007FEC60 is Ego_r.pdb ??0CTCUserActionPointBase@@QAE@AAVCThing@@@Z; its caller is CTCNamedUserActionPoints::Alloc 0x004E23FF.
// Callees: CTCUserActionPointBase::CTCUserActionPointBase(CThing&) 0x007FEC60.
// Shape (family M098, representative 0x004DEBD4): `: CTCUserActionPointBase(thing) {}` -- the vtable store, then the STLport vector's inline
//   default constructor (three zero stores); `optimize("s")`.
// Header debt: CTCBase modelled locally (engine/CTCBase.h flattens the vptr), the intermediate base by its retail size.
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#include "engine/CTCUserActionPointBase.h"
class C3DVector; class CCharString; class CRightHandedSet; class CThing; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
namespace std {
template <class _Tp> class allocator { public: allocator() { } };
template <class _Tp, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _STLP_alloc_proxy(const _Alloc& __a, _Tp __p) : _Alloc(__a), _M_data(__p) { }
    _Tp _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base(const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0) { }
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    explicit vector(const _Alloc& __a = _Alloc()) : _Vector_base<_Tp, _Alloc>(__a) { }
};
}
class CCharString;
class CTCNamedUserActionPoints : public CTCUserActionPointBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool IsActionPointIndexBlocked(CThing &, C3DVector &, CRightHandedSet &, long) const;

public:
    CTCNamedUserActionPoints(CThing& thing);
    unsigned char _tail_of_base[40];                      // the shared base class is 40 bytes shorter than retail's
    std::vector<CCharString> Names;                      // +0x34
};
CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing& thing)
    : CTCUserActionPointBase(thing)
{
}