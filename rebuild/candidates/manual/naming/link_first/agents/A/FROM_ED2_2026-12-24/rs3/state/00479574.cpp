// COpinionDeedReactionDef::COpinionDeedReactionDef() -- the definition's default constructor: CParentDefClassBase, the vtable, then the empty member vector and the unset string
// Leaf: ??0COpinionDeedReactionDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479574, 33 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x012361DC (RTTI .?AVCOpinionDeedReactionDef@@); the zeroed vector at +0x3c is Ego_r.pdb
//   COpinionDeedReactionDef's vector member Attitudes; the -1 store at +0x48 = Ego_r.pdb Animation (CDefString, TablePos -1) (12-byte retail vectors after the 0x39-byte CParentDefClassBase part).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// Shape (family M066, representative 0x00479574): `optimize("s", on)` -- the base constructor out of line, the vtable
//   store, then each STLport vector's inline default constructor (three zero stores; CDefString's inline constructor is the `or -1`).
// Header debt: the base is modelled by its retail size, the scalar members before the first vector as opaque bytes
//   (Ego_r.pdb: none).
// CDefString is defined above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant.
class CDefString { public: CDefString() : TablePos(-1) { } long TablePos; };   // Ego_r.pdb { long TablePos; }
#pragma optimize("s", on)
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
enum EOpinionAttitudeType { EOPINIONATTITUDETYPE_NONE = 0 };
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CDefClassBase;
class CPersistContext;
class COpinionDeedReactionDef : public CParentDefClassBase {
public:
    virtual ~COpinionDeedReactionDef();                                                        // slot 0  0x0047200D
    virtual void Transfer(CPersistContext &);                                                  // slot 18  0x00472095
    virtual void Copy(const CDefClassBase *);                                                  // slot 19  0x00472046
    virtual unsigned long GetSizeofClass();                                                    // slot 20  0x00471F93
public:
    COpinionDeedReactionDef();
    std::vector<EOpinionAttitudeType> Attitudes; // +0x3c
    CDefString Animation;           // +0x48
};
COpinionDeedReactionDef::COpinionDeedReactionDef()
{
}