// Retail opt-in (Codex pass21): FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST exposes original targeting helpers; row00804020 retains both-PDB/donor/native proof.
#ifndef FABLE_ENGINE_NPLAYERTARGETING_H
#define FABLE_ENGINE_NPLAYERTARGETING_H
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#ifdef FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30
// The existing 008028D0 linker name is retained by the 00802D10 binder port.
class CTargetingDef;
#ifdef FABLE_RETAIL_NPLAYERTARGETING_UNNAMED_RANGE_ONE
namespace {
#endif
float FABLE_FASTCALL GetTargetingRangeForTargetType(unsigned long, const CTargetingDef&, const CThing&, const CThing*);
#ifdef FABLE_RETAIL_NPLAYERTARGETING_UNNAMED_RANGE_ONE
}   // Ego_r.pdb, FableWin.pdb: ?GetTargetingRangeForTargetType@?A0x..@@YI, 0x008028D0
#endif
#endif
namespace NPlayerTargeting {
// Original PDB class, size28: intelligent pointer0, index8, vector12, frame24.
#ifdef FABLE_RETAIL_TARGET_SIZE_OWNERS_PASS33
// Fidelity: scaffolding, not retail. Match 004D7A76's size-optimised build.
// The reset restores the command line, so do not issue a row-head optimize before this include.
#pragma optimize("s", on)
#endif
class CTargetPoint {
public:
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
 CTargetPoint():Index(-1),FrameRejected(-1){}
 // Original copy constructor is compiler-generated (__that in donor module262).
 bool operator==(const CTargetPoint& other){return PThing==other.PThing && Index==other.Index;}
#else
 CTargetPoint();
 bool operator==(const CTargetPoint&);
#endif
 CIntelligentPointer<CThing> PThing;
 long Index;
 C3DVector TargetingPosition;
 long FrameRejected;
};
#ifdef FABLE_RETAIL_TARGET_SIZE_OWNERS_PASS33
#pragma optimize("", on)
#endif
}

#ifdef FABLE_RETAIL_TARGET_SIZE_OWNERS_PASS33
// Fidelity: scaffolding, not retail. These three STLport instances are
// the size-optimised 004DBE58, 004DFBC6 and 004E1AAF owner bodies.
// The reset restores the command line, so do not issue a row-head optimize before this include.
#pragma optimize("s", on)
namespace std {
template<> inline void FABLE_FASTCALL __destroy_aux<NPlayerTargeting::CTargetPoint*>(
    NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last, const __false_type&)
{
    for (; first != last; ++first)
        first->~CTargetPoint();
}
template<> inline void FABLE_FASTCALL _Destroy<NPlayerTargeting::CTargetPoint*>(
    NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last)
{
    __destroy_aux(first, last, __false_type());
}
template<> inline vector<NPlayerTargeting::CTargetPoint>::~vector()
{
    __destroy_aux(this->_M_start, this->_M_finish, __false_type());
}
}
#pragma optimize("", on)
namespace std {

// STLport 4.6 _vector.c. The grouped caller needs this body visible.
// A declaration alone changes UpdateTargetList and drops a destructor.
template<> inline vector<NPlayerTargeting::CTargetPoint>&
vector<NPlayerTargeting::CTargetPoint>::operator=(const vector<NPlayerTargeting::CTargetPoint>& source)
{
    if (&source != this) {
        const size_type count = source.size();
        if (count > capacity()) {
            NPlayerTargeting::CTargetPoint* data = _M_allocate_and_copy(count, source.begin(), source.end());
            _M_clear();
            this->_M_start = data;
            this->_M_end_of_storage._M_data = data + count;
        } else if (size() >= count) {
            NPlayerTargeting::CTargetPoint* tail = __copy_ptrs(source.begin(), source.end(), this->_M_start, _IsPODType());
#ifdef _MSC_VER
            // Inline-budget: 008085C0 calls 004DFBC6 at +D3. Without this
            // local control the range destructor expands to a second loop.
#pragma inline_depth(0)
#endif
            _Destroy(tail, this->_M_finish);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        } else {
            __copy_ptrs(source.begin(), source.begin() + size(), this->_M_start, _IsPODType());
            __uninitialized_copy(source.begin() + size(), source.end(), this->_M_finish, _IsPODType());
        }
        this->_M_finish = this->_M_start + count;
    }
    return *this;
}
}
#endif
#endif
