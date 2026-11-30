// CBankFile::ConvertPathToFilename(const CCharString& path) const -- strip the directory from a path: split it (as a wide string) into name and extension and return name + extension as a narrow string
// Leaf: ?ConvertPathToFilename@CBankFile@@ABE?AVCCharString@@ABV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CBE10, 121 bytes (+7 int3), __fastcall (`this` unused), ret 8 (hidden result + path).
// Callees: CWideString::CWideString() 0x0099AED0, CCharString::ToWideString() const 0x0099E480 (hidden result),
// SplitPath 0x00997620 (__fastcall: path in ecx, drive in edx, then directory, name, extension on the stack),
// CWideString::~CWideString 0x0099B510, CWideString::operator+= 0x0099B8D0, CWideString::ToCharString()
// const 0x0099B2C0 (hidden result).
// Shape: the two wide-string locals are built first; SplitPath's stack arguments are pushed before its first
// argument is evaluated, so the ToWideString temporary (homed in the dead `path` argument slot) is built
// between the pushes and the call and destroyed right after it; the result is converted straight into the
// caller's hidden return slot (the converted temporary IS the return value), then both locals die.
// NF556 (2026-11-30): onto engine/CBankFile.h (FABLE_RETAIL_CBANKFILE_FILENAMEINDICES declares the private const member, line 310) with
//   the shared CCharString / CWideString (fable_string.h) and the CAFile wide SplitPath opt-in (FABLE_RETAIL_CAFILE_SPLITPATH_WIDE): the self
//   is the PDB ?ConvertPathToFilename@CBankFile@@ABE?AVCCharString@@ABV2@@Z (Ego_r + FableWin) the table binds from 0x009CE050 (was the
//   stand-in CBankFile_Retail view).
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#include "engine/CBankFile.h"
#include "engine/CAFile.h"

CCharString CBankFile::ConvertPathToFilename(const CCharString& path) const
{
    CWideString name;
    CWideString extension;
    CAFile::SplitPath(path.ToWideString(), 0, 0, &name, &extension);
    name += extension;
    return name.ToCharString();
}
