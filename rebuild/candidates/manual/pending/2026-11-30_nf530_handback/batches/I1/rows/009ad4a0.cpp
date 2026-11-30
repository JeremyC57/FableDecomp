// CParentDefClassBase::GetPSubDefInfo(const CCharString&) const -- CRC the name, look it up in the sub-def map, return the const info record or null
// Leaf: ?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AD4A0, length 98 bytes (padded to 112). Vtable 0x01230CBC slot 14 (RTTI
//   .?AVCParentDefClassBase@@); Ego_r.pdb + FableWin.pdb ?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z.
//   The landed vftable emitters (e.g. 0x00456851's ??_7CCameraManagerSetDef) bind this spelling at slot 14 to 0x009AD4A0.
// Callees: CCRC::Calc @ 0x004014A0 (the CRC of the name written out: length first, then the NullChar select; not the
//   GETCRC_INLINE opt-in, whose pick-any ?GetCRC@CCharString@@QBEKXZ copy duplicates the landed strong 0x00404310 at link),
//   CVectorMap<unsigned long, CDefClassBase::CSubDefInfo>::LowerBound(const
//   unsigned long&) const @ 0x009B2130 (engine/CVectorMap.h; the callee row's own self spelling).
// Layout: engine/CParentDefClassBase.h with the typed members (SubDefInfoMap at +0x29, retail 0x39 bytes).
// Shape: the header's inline CVectorMap::Find (LowerBound, then the `key < it->first` test), the end pointer re-read for the `it != end()`
//   test; the found arm returns &it->second (+4).
// Port (NF530, 2026-11-30): was ?GetPSubDefInfo@CParentDefClassBase@@QBEPBUCSubDefInfo@@ABVCCharString@@@Z on a row-local packed model.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CCRC.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString& name) const
{
    const std::pair<unsigned long, CSubDefInfo>* it = SubDefInfoMap.Find(CCRC::Calc(0, name.GetAsCharArray(), name.GetLength()));
    if (it != SubDefInfoMap.end())
        return &it->second;
    return 0;
}
