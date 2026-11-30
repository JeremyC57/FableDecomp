// CDateAndTime::IsValid() const -- a date is valid when its Month (+0x04) is set
// Leaf: ?IsValid@CDateAndTime@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E9C60: the dword +0x04 compared with zero.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in T::IsSet replaced by the shared
//   engine/CDateAndTime.h (FABLE_RETAIL_CDATEANDTIME_VALID: the original PDB declaration, native 0x009E9C60; Month +0x04 in its
//   Ego_r.pdb member order). Defined on the real class in the PDB spelling ?IsValid@CDateAndTime@@QBE_NXZ, which the table already
//   binds to this address (witness 0x0047E196). Was ?IsSet@T@@QAE_NXZ.
#define FABLE_RETAIL_CDATEANDTIME_VALID
#include "engine/CDateAndTime.h"
bool CDateAndTime::IsValid() const
{
    return Month != 0;
}
