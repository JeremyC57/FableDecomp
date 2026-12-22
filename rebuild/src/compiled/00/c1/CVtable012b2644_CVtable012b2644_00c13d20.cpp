// std::length_error::length_error(const std::length_error&) -- the implicit copy constructor
// Leaf: ??0length_error@std@@QAE@ABV01@@Z
// Flags: /EHsc /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), as the landed
//   libpk rows 0x00C28DC0 and 0x00C28E50. /MD makes `exception` the MSVCR71 import and basic_string<char> the MSVCP71 import.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13D20, 25 bytes.
// Identity: vtable 0x012B2644 is std::length_error's: CatchableType 0x0136A9F8 (type `.?AVlength_error@std@@`, 0x28 bytes, copy function
//   0x00C13D20), the first entry of ThrowInfo 0x0136AA24. Its slots are 0x00C109F0 (deleting destructor) and 0x00C109A0 (logic_error::what).
// Layout: exception {vptr, _m_what, _m_doFree} (0x0C bytes), then the message string _Str at +0x0C; 0x28 bytes in all.
// Implicit member: <stdexcept> declares no copy constructor for the class, so the compiler generates this one, and the exe names it as the
//   copy function of the class's CatchableType (0x0136A9F8). Ego_r.pdb, FableWin.pdb and Ego_d.pdb flag it compiler-generated too, on the
//   record of a newer Dinkumware (another layout). It copies the base (0x00C13A00) and stores the class's vtable.
// Form: the body is generated from the class in <stdexcept>, so the object holds it as a pick-any copy; the function below only makes the compiler emit it.
#include <new>
#include <stdexcept>

namespace {
// Emits the graded copy; not part of retail.
std::length_error* EmitLengthErrorCopyConstructor(void* at, const std::length_error& other)
{
    return new (at) std::length_error(other);
}
}
