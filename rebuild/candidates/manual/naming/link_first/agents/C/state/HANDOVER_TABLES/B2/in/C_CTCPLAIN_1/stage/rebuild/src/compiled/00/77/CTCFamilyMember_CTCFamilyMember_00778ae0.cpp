// CTCFamilyMember::CTCFamilyMember(CThing& thing) -- the component base and an empty list of family members
// Leaf: ??0CTCFamilyMember@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00778AE0, 36 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800.
// Class table: 0x0126AADC.
// Unit: the file also has 0x00778D20, 0x00778D00, as in Fable.exe.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCFAMILYMEMBER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCFamilyMember.h"

CTCFamilyMember::CTCFamilyMember(CThing& thing)
    : CTCBase(thing)
{
}
