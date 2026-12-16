// CIEngine::SetSeaBodyToRender(CCharString) -- retail 0x00b23610
// Leaf: ?SetSeaBodyToRender@CIEngine@@UAEXVCCharString@@@Z
//
// Retail bytes: 8d 4c 24 04 | e8 c7 b4 e7 ff | c2 04 00
//   lea ecx,[esp+4]      -- address of the by-value CCharString parameter
//   call CCharString::~CCharString   (rel32 masked; target retail 0x0099eae0)
//   ret 4                -- thiscall stack cleanup of the one by-value arg
//
// This is the standard MSVC epilogue shape for a thiscall member function whose
// only by-value parameter needs cleanup and whose body is otherwise empty (the
// function does nothing with the string other than accept-and-discard it, or
// the meaningful work was fully optimized away, leaving just the temporary's
// destructor call before the ordinary ret). 'this' (ecx on entry) is unused,
// consistent with the retail bytes never touching the incoming ecx register
// after the lea overwrites it.
//
// CCharString (fable_string.h): its destructor is out of line (0x0099EAE0), so the call stays a genuine call.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?SetSeaBodyToRender@CIEngine@@UAEXVCCharString@@@Z (vftable 0x012A0D24
//   slot 63, retail RTTI .?AVCIEngine@@; Ego_r + FableWin name sets), the virtual of engine/CIEngine.h under FABLE_RETAIL_CIENGINE (as the
//   landed slots 0x00B232F0 / 0x00B23300). Was the row-local subclass CIEngine_Methods with a local CCharString model.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"

void CIEngine::SetSeaBodyToRender(CCharString /*bodyName*/)
{
    // Body empty: the by-value parameter's destructor call at scope exit is the entire retail function.
}
