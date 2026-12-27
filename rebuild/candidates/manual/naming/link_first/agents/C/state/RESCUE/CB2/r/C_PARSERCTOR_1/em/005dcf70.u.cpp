// CAnimationSet::Remove(const CCharString& name) -- take out the animations of the default group that have the name's checksum
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DCF70, 273 bytes, `ret 4`. Nothing in Fable.exe calls it or points to it.
// Name: ?Remove@CAnimationSet@@QAEXABVCCharString@@@Z stands in all three PDBs.
// Callees: CCRC::Calc 0x004014A0 (inlined up to the call), CDefStringTable::GetString 0x009D49B0, CCharString copy ctor 0x0099EC30 and
//   dtor 0x0099EAE0, CDefString::operator== 0x004B7980, the copy of the entries 0x005E18B0.
// Shape: the walk moves on before the erase, so the entry behind an erased one is not looked at, and when the last entry is erased the
//   walk passes the end (0x005DD02B..0x005DD06E). That is Fable.exe's own code.
// Leaf: ?Remove@CAnimationSet@@QAEXABVCCharString@@@Z
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CDEFSTRING_EQ_CHARSTRING
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_REMOVE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY
#define FABLE_RETAIL_STLP_DESTROY_PAIR_ULONG_CANIMATIONENTRY_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCRC.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"

void CAnimationSet::Remove(const CCharString& name)
{
    unsigned long key = CCRC::Calc(0, name.GetAsCharArray(), name.GetLength());
    for (TAnimMap::iterator it = Anims.begin(); it != Anims.end(); ) { if (it->first == key && it->second.GroupName == GetDefaultGroupName()) { TAnimMap::iterator position = it; ++it; ::operator delete(0); Anims.erase(position); } else ++it; }
}
