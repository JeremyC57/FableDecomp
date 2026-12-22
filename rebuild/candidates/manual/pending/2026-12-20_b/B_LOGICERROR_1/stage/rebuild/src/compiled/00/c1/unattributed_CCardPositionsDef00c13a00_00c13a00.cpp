// std::logic_error::logic_error(const std::logic_error&) -- the implicit copy constructor
// Leaf: ??0logic_error@std@@QAE@ABV01@@Z
// Flags: /EHsc /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), as the landed
//   libpk rows 0x00C28DC0 and 0x00C28E50. /MD makes `exception` the MSVCR71 import and basic_string<char> the MSVCP71 import.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13A00, 89 bytes.
// Identity: vtable 0x012B263C is std::logic_error's: CatchableType 0x0136A9DC (type `.?AVlogic_error@std@@`, 0x28 bytes, copy function
//   0x00C13A00) in the throw chain of ThrowInfo 0x0136AA24 (length_error : logic_error : exception).
//   The former label CCardPositionsDef was propagated; the PDB class of that name (a definition class, 0x004EBE96) is unrelated.
// Layout: exception {vptr, _m_what, _m_doFree} (0x0C bytes), then the message string _Str at +0x0C; 0x28 bytes in all.
// Implicit member: <stdexcept> declares no copy constructor for the class, so the compiler generates this one, and the exe names it as the
//   copy function of the class's CatchableType (0x0136A9DC). Ego_r.pdb, FableWin.pdb and Ego_d.pdb flag it compiler-generated too, on the
//   record of a newer Dinkumware (another layout). It copies the base and _Str and stores the class's vtable.
// Form: the body is generated from the class in <stdexcept>, so the object holds it as a pick-any copy; the function below only makes the compiler emit it.
#include <new>
#include <stdexcept>

namespace {
// Emits the graded copy; not part of retail.
std::logic_error* EmitLogicErrorCopyConstructor(void* at, const std::logic_error& other)
{
    return new (at) std::logic_error(other);
}
}
