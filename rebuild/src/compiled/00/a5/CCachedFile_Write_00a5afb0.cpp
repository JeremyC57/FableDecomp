// CCachedFile::Write(const void* data, long size, CASuspendableProcess* process) -- a cached file is read-only: always throws a CBBBFileException (type 8) carrying "File is not open for writing"
// Retail-span: int3-after-noreturn row -- the 0xCC after the final call _CxxThrowException belongs to the function (GOTCHAS 2026-10-22); graded against the 97-byte retail span
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5AFB0, length 96 bytes (vtable 0x012724D4 slot 4,
// ?Write@CCachedFile@@UAEXPBXJPAVCASuspendableProcess@@@Z; Ego_r.pdb donor order Close / Write / SetPosition / MovePosition /
// SetLength / GetLength = retail 0x00A5AFA0 / 0x00A5AFB0 / 0x00A5B020 / 0x00A5B0A0 / 0x00A5B190 / 0x00A5B200).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, operator+(const CCharString&, const char*) @ 0x0099F600
// (__fastcall, result by hidden pointer), CCharString::~CCharString @ 0x0099EAE0, CCharString::CCharString(const CCharString&)
// @ 0x0099EC30, CCharString::operator const char* @ 0x0099E4C0, _CxxThrowException @ 0x00BFEB84 with the CBBBFileException
// throw info @ 0x01369380. Literals: "" @ 0x0122D70E, "File is not open for writing" @ 0x0129A878.
// Shape: the PDB constructor ??0CBBBFileException@@QAE@VCCharString@@W4EFileExceptionType@0@@Z takes the message BY VALUE:
// the copy is built in the empty-string temporary's dead slot, converted to `const char*` (the reporting sink compiled out)
// and destroyed by the inlined constructor; the exception object (Type 8, as CDiskFileWin32::Write 0x0099AA90 uses for
// the same text) takes the third frame word. No /EHsc: the message local is never destroyed on the throwing path.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a5afb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Write@CCachedFile@@UAEXPBXJPAVCASuspendableProcess@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"
#include "engine/CBBBFileException.h"
inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

void CCachedFile::Write(const void*, long, CASuspendableProcess*)
{
    CCharString message = CCharString("") + "File is not open for writing";
    throw CBBBFileException(message, CBBBFileException::NOT_OPEN_FOR_WRITING);
}
