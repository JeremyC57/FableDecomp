// CBankFile::ReadData(unsigned long offset, void* buffer, unsigned long size) const -- set the bank's file to `offset` and read `size` bytes into `buffer`
// Leaf: ?ReadData@CBankFile@@IBEXKPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBF60, length 48 bytes, `ret 0Ch`.
// Identity: Ego_r.pdb + FableWin.pdb ?ReadData@CBankFile@@IBEXKPAXK@Z (protected). Its caller CBankFileAsyncEntry::SetupRead 0x009D5970 passes the entry's data
//   offset, the buffer and the size on the bank; the object at +0x7C is CBankFile::BankFile (CCountedPointer<CDiskFileWin32>), slot 5 sets the
//   position and slot 3 reads. The old label CMapsAndRegionsDialog::OpenMapDialog was propagated over an equal body.
// Shape: `this` in esi, the file and its vtable re-read for the second call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CBANKFILE_READDATA_DECL
#include "engine/CBankFile.h"
#include "engine/CDiskFileWin32.h"
void CBankFile::ReadData(unsigned long offset, void* buffer, unsigned long size) const
{
    BankFile_Data->SetPosition(offset);
    BankFile_Data->Read(buffer, size);
}
