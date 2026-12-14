// CBBBFileException::CBBBFileException(CCharString name, void* object) -- two-argument constructor: reads the name's C string (result unused), keeps the object pointer, destroys the by-value name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099AE50, length 33 bytes.
// Callees: CCharString::operator const char*() @ 0x0099E4C0 (landed), CCharString::~CCharString
// @ 0x0099EAE0 (landed-trusted). `ret 8`: the first argument is a BY-VALUE CCharString (one
// pointer wide; its address is taken with `lea ecx,[esp+8]` for the two member calls, which a
// reference would not need), the second an opaque pointer stored at +0. The class has no vtable
// and nothing else is touched, so it cannot be named from the body; the manifest label
// "CAIStateGroupBase::CAIStateGroupBase" is propagated and rejected. The C-string result is
// dropped (eax is overwritten by the argument load) -- a stripped debug use of the name; the
// out-of-line conversion call survives. The by-value parameter's destructor runs before `this`
// is returned. One of two identical bodies (0x009D1E70).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099ae50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CBBBFileException@@QAE@VCCharString@@W4EFileExceptionType@0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "fable_string.h"
#include "engine/CBBBFileException.h"

inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

// Fidelity: scaffolding, not retail. Instantiate the actual by-value
// constructor as a selectable copy, as in the disk-file callers.
template<class E> inline E MakeFileError(const CCharString& message, CBBBFileException::EFileExceptionType code)
{
    return E(message,code);
}
template CBBBFileException MakeFileError<CBBBFileException>(const CCharString&,CBBBFileException::EFileExceptionType);
