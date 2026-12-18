// Leaf: ?EndUpdateEntries@CBankFile@@QAEXXZ
// CBankFile::EndUpdateEntries() -- finish an update pass: a retail-mode bank just closes its file; otherwise write the file information block, delete the crash-recovery file if one exists and clear the solid / updating flags
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CEA70, 108 bytes (+4 int3), __fastcall, no arguments.
// Callees: CDiskFile virtual slot 2 (Close), CBankFile::WriteFileInformation(bool) 0x009CE370,
// CBankFile::GetRecoveryFilePath() const 0x009CBFE0 (CWideString by hidden pointer), PathExists(const
// CWideString&) 0x00999230 (__fastcall, bool), CWideString::GetAsCharArray() 0x0099AF10, kernel32
// DeleteFileW (IAT 0x0143FE34), CWideString::~CWideString 0x0099B510.
// Layout: the retail CBankFile layout of the landed rows (engine/CBankFile.h is the PDB layout, 0x10 higher
// from +0x38 on): BankFile_Data +0x7C, RetailMode +0x8C, Solid +0x8F, UpdatingFlag +0x95.
// Shape: the retail-mode arm returns early with its own epilogue; the recovery path is a named local in
// the `push ecx` frame word, scoped so its destructor runs before the two flag stores.
// Header port (kit P2_BF_1): the row-local CBankFile_Retail / CDiskFileCalls / CWideString / CAFile models are replaced by the shared
//   engine/CBankFile.h (retail layout: BankFile_Data +0x7C as CDiskFileWin32*, RetailMode +0x8C, Solid +0x8F, UpdatingFlag +0x95; ENTRIES +
//   EDITOR_ENTRY_UPDATE declare EndUpdateEntries, WRITEFILEINFORMATION_DECL / RECOVERYFILEPATH the private callees), engine/CDiskFileWin32.h
//   (Close, vtable slot 2) and engine/CAFile.h (static PathExists). Callees take their Ego_r.pdb / FableWin.pdb spellings
//   ?WriteFileInformation@CBankFile@@AAEX_N@Z and ?GetRecoveryFilePath@CBankFile@@AAE?AVCWideString@@XZ (was a const QBE stand-in).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CBANKFILE_EDITOR_ENTRY_UPDATE
#define FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION_DECL
#define FABLE_RETAIL_CBANKFILE_RECOVERYFILEPATH
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CBankFile.h"
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* fileName);

void CBankFile::EndUpdateEntries()
{
    if (RetailMode) {
        BankFile_Data->Close();
        UpdatingFlag = false;
        return;
    }
    WriteFileInformation(true);
    {
        CWideString recoveryPath = GetRecoveryFilePath();
        if (CAFile::PathExists(recoveryPath))
            DeleteFileW(recoveryPath.GetAsCharArray());
    }
    Solid = false;
    UpdatingFlag = false;
}