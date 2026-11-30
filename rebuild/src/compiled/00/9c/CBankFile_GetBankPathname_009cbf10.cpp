// CBankFile::GetBankPathname() const -- the pathname of the bank's underlying disk file
// Leaf: ?GetBankPathname@CBankFile@@QBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CBF10, 20 bytes: `mov ecx,[ecx+7Ch] ; mov eax,[ecx] ; push esi ; mov esi,[esp+8] ; push esi ;
//   call [eax+2Ch] ; mov eax,esi ; pop esi ; ret 4` -- CDiskFileWin32::GetPathname (virtual slot 11) on BankFile (+0x7C), the caller's
//   hidden CWideString result pointer forwarded to the callee and handed back in eax.
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the CBankFile_Retail stand-in view (and its
//   CDiskFileWin32Calls slot model) replaced by the shared engine/CBankFile.h (retail layout, sizeof 0x110) with
//   FABLE_RETAIL_CBANKFILE_GETBANKPATHNAME (the opt-in of the landed caller 0x009D56C0, which declares this const member); BankFile +0x7C
//   is the header's flattened CCountedPointer<CDiskFileWin32> (BankFile_Data; the typed member needs _WRITEFILEINFORMATION's whole switch
//   set), and engine/CDiskFileWin32.h gives the virtual GetPathname. Defined on the real class in the Ego_r.pdb / FableWin.pdb spelling ?GetBankPathname@CBankFile@@QBE?AVCWideString@@XZ,
//   which the table already binds to this address (witness 0x009D56C0). Was ?GetBankPathname@CBankFile_Retail@@QAE?AVCWideString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_GETBANKPATHNAME
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CBankFile.h"

CWideString CBankFile::GetBankPathname() const
{
    return BankFile_Data->GetPathname();
}
