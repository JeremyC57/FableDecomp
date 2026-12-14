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
