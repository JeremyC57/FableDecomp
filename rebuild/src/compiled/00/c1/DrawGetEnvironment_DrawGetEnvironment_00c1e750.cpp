// CDriverGroup::GetOtherDriverCount() const -- the number of drivers in the group's second list (+0x14, its count at +0x1c)
// Leaf: ?GetOtherDriverCount@CDriverGroup@@QBEKXZ
// Naming (kit C_PKLISTS_3, 2026-12-25): the class was named by address. The function stands between the constructor 0x00C1E6D0 and AddDriver 0x00C1E780 of the
//   sound bank's driver group, reads the count of the list that AddDriver fills last, and has one caller, CAmbientEmitter's constructor 0x00C44EB0. The member name is descriptive.
#define FABLE_RETAIL_CDRIVERGROUP_COUNTS
#include "libpk/CDriverGroup.h"

unsigned long CDriverGroup::GetOtherDriverCount() const
{
    return m_otherDrivers.m_count;
}
