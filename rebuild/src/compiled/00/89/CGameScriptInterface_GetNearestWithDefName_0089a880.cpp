// CGameScriptInterface::GetNearestWithDefName(const CScriptThing& from, const CCharString& defName) const -- of all things with the given def name, return the one nearest (2D) to `from` other than `from` itself (only when there are at least two), the first one when none qualifies, or an empty handle when there is none
// Shape: the "not the same thing" test is a named `CScriptThing* fromItem = from.PImp.Data;` INSIDE the distance-test block
// (`if (distance < nearestDistance) { ...; if (!(thing == fromItem) && things.size() > 1) ... }`): VC then
// evaluates the whole `from` chain first (`mov ecx,[esp+38h] ; mov eax,[ecx+4]`) before loading the call's `this`
// (`mov ecx,[esp+28h]`), as retail. The one-expression `!(thing == from)` interleaves the two loads and rotates the scratch
// registers of the size() check after it; a named local before the `if` hoists the chain above the distance test.
// Leaf: ?GetNearestWithDefName@CGameScriptInterface@@UBE?AVCScriptThing@@ABV2@ABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089A880, 496 bytes, `ret 0xc` (hidden CScriptThing result).
// Callees: own slot 80 GetAllThingsWithDefName (by reference into a local vector), CBaseClass::CBaseClass 0x0099A2D0 /
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC (counted-pointer block), free 0x00BFEA14 (vector storage),
//   _ftol 0x00BFEA70; CScriptThing slot 0 (virtual destructor, in-place) and slot 6 GetPos (the static zero vector
//   0x0143E8E0 for a handle without implementation).
// Layout: CScriptThing {vptr 0x01238C8C, CCountedPointer PImp +4/+8} and the retail 12-byte STLport vector, as in the landed
//   CQ_HangingTreeGoodScript::ReassignLeader 0x00D74F80.
// Shape: the best squared distance is a `long` (fild/_ftol) compared as `distance < best` (start 100000); each element is copied into a
//   local handle whose GetPos (`if (!Data) return zero;` order) is devirtualised and inlined while `from`'s goes through
//   the vtable. The vector destructor is STLport's `_Destroy(_M_start, _M_finish)` (by-value pair: the end pointer cached
//   in ebx) then free(): an in-place `for (p = _M_start; p != _M_finish; ...)` loop shifts the whole register allocation.
#include "fable_compiler.h"
extern "C" void free(void* p);                           // 0x00BFEA14
void operator delete(void* p);                           // 0x00BFE9BC
class CCharString { public: void* PStringData; };
#include "engine/C3DVector.h"

#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL         // operator== (0x008AAE20) in place: the call of slot 78 IsEqualTo
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() { }
// NF326 one-definition respell: the body in the shape of the self row 0x004AA980 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
inline const C3DVector& CScriptThing::GetPos() const { CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
template <class T> FABLE_FORCEINLINE void _Destroy(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:                       // STLport vector (retail 12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    FABLE_FORCEINLINE ~vector()
    {
        _Destroy(_M_start, _M_finish);
        if (_M_start)
            free(_M_start);
    }
    T* begin() { return _M_start; }
    T* end() { return _M_finish; }
    bool empty() const { return _M_start == _M_finish; }
    unsigned int size() const { return _M_finish - _M_start; }
};
}
using std::vector;

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"

CScriptThing CGameScriptInterface::GetNearestWithDefName(const CScriptThing& from, const CCharString& defName) const
{
    vector<CScriptThing> things;
    GetAllThingsWithDefName(defName, things);
    if (things.empty())
        return CScriptThing();
    long nearestDistance = 100000;
    CScriptThing* nearest = things.begin();
    for (CScriptThing* it = things.begin(); it != things.end(); ++it) {
        CScriptThing thing = *it;
        const C3DVector& pos = thing.GetPos();
        const C3DVector& fromPos = from.GetPos();
        float dx = pos.X - fromPos.X;
        float dy = pos.Y - fromPos.Y;
        float distance = dx * dx + dy * dy;
        if (distance < nearestDistance) {
            const CScriptThing& fromItem = from;
            if (!(thing == fromItem) && things.size() > 1) {
                nearestDistance = (long)distance;
                nearest = it;
            }
        }
    }
    return *nearest;
}