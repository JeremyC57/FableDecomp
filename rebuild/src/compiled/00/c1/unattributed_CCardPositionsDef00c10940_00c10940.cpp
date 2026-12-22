// std::logic_error::~logic_error() -- _Str destroyed, then the exception base
// Leaf: ??1logic_error@std@@UAE@XZ
// Flags: /EHsc /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), as the landed
//   libpk rows 0x00C28DC0 and 0x00C28E50. /MD makes `exception` the MSVCR71 import and basic_string<char> the MSVCP71 import.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10940, 84 bytes.
// Identity: vtable 0x012B263C is std::logic_error's: CatchableType 0x0136A9DC (type `.?AVlogic_error@std@@`, 0x28 bytes, copy function
//   0x00C13A00) in the throw chain of ThrowInfo 0x0136AA24 (length_error : logic_error : exception).
//   The former label CCardPositionsDef was propagated; the PDB class of that name (a definition class, 0x004EBE96) is unrelated.
// Layout: exception {vptr, _m_what, _m_doFree} (0x0C bytes), then the message string _Str at +0x0C; 0x28 bytes in all.
// Form: the body comes from <stdexcept>, so the object holds it as a pick-any copy; the function below only makes the compiler emit it.
#include <new>
#include <stdexcept>

namespace {
// Emits the graded copy; not part of retail.
void EmitLogicErrorDestructor(std::logic_error* error)
{
    error->std::logic_error::~logic_error();
}
}
