// CPersistContext::GetDefaultVal<CCharString>() -- the default of a string setting: a local string, returned as a copy
// Leaf: ??$GetDefaultVal@VCCharString@@@CPersistContext@@KI?AVCCharString@@XZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0040E1E0, 39 bytes.
// Callees: CCharString::CCharString() 0x0099E4B0, the copy constructor 0x0099EC30, ~CCharString 0x0099EAE0. The compiler keeps the returned string
// in a flag of the frame, because the local is copied and not built in place.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "engine/CPersistContext.h"

template <class T>
T FABLE_FASTCALL CPersistContext::GetDefaultVal()
{
    T value;
    return value;
}
template CCharString FABLE_FASTCALL CPersistContext::GetDefaultVal<CCharString>();
