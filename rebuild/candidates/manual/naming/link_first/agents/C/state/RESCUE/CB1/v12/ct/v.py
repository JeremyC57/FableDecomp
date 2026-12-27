# v.py SWITCH...: PeekTC<const CTCCarrying> of 0x008039A0 as a size specialization, with the given switches
import sys
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/ct/'
exec(open(D+'cure2.py').read())
h='#include "engine/CTCTargeted.h"\n'
t=t.replace(h,'''#pragma optimize("y", off)
#pragma optimize("s", on)
template<> FABLE_FORCEINLINE bool CThing::PeekTC<const CTCCarrying>(const CTCCarrying** result) const   // compiled for size, as its home 0x0059422B is
{
    if (HasTC(TCI_CARRYING)) {
        const CTCBase& tc_base = GetTC(TCI_CARRYING);
        *result = GFDebugPDynamicCast(&tc_base, (const CTCCarrying*)0);
        return true;
    }
    return false;
}
#pragma optimize("", on)
'''+h)
t=t.replace('#define FABLE_RETAIL_CTHING\n',''.join('#define %s\n'%x for x in sys.argv[1:])+'#define FABLE_RETAIL_CTHING\n')
open(D+'src/008039a0.cpp','w').write(t)
