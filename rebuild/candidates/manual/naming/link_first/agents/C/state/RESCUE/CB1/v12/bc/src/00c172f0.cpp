// ExtractBankMetaData(PKCFileManager* files, const wide char* path, unsigned int bufferSize, PKSerialiseCWriter* writer): opens the bank file, reads its data and writes them to the writer; false when there is no file or an error
// Leaf: ?ExtractBankMetaData@@YI_NPAVPKCFileManager@@PBGIPAVPKSerialiseCWriter@@@Z
// Flags: /EHsc /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C172F0, 269 bytes, __fastcall (files ecx, path edx, size and writer on the stack, `ret 8`), C++ EH frame
//   (handler 0x01211E3B: state 0 = the PKCAutoFile, 1 = the CLoadLog) and a /GS cookie (0x0139C8A8, __security_check_cookie 0x00BFE9F9) for the 256-byte ANSI name buffer.
// Identity: libpk has no PDB and no RTTI, so the name is descriptive. Its only caller, CSoundSystem::ExtractMetaData 0x00C09110, passes the file manager at +0x5C, the path, the
//   buffer size of SetBankParsingBufferSize at +0x80 (an unsigned int of LHA::CSystem; not read here) and its writer. The body calls slot 0 of the first argument with
//   the path, converts the path from wide characters (0x00C16760), and hands the writer to 0x00C17260. It is the sister of OpenBankFile 0x00C17640, which loads the same file into a bank.
// Callees: PKCFileManager slot 0 (Open), PKCAutoFile ctor 0x00C31D80 / dtor 0x00C31D90 / GetChecked 0x00C31DB0 (the
//   PKCAutoFile.cpp trio: `mov [ecx],arg`, `if (m_pFile) m_pFile->slot3()`, the ".\PKCAutoFile.cpp(26) : Should have
//   checked first..." accessor), CLoadLog ctor 0x00C308F0 / dtor 0x00C30940 / IsOk 0x00C307C0 (+0x30 status byte, set by
//   the ctor, cleared by AddError 0x00C30840), CLoadLog::SetSourceName 0x00C308A0, WideToMultiByte 0x00C16760 (size 0x100),
//   and the same-TU static LoadBank 0x00C17260.
// Shape: LoadBank is a TU-local static, so VC7.1 (plain /O2, no /GL) gives it a private convention: the log in esi
//   (`lea esi,[esp+14h]` before the call); `__stdcall` gives retail's callee-pop `ret 8`. Its body is written here (from
//   the retail bytes 0x00C17260: a CBankData 0x00C2EED0 / 0x00C2EF30 on the stack, ReadBankData 0x00C30F60 with chunk
//   0x2000, then the "There was a problem serialising the extracted meta data." error) so the register choice is VC's
//   own. Each `return` destroys the log and the file in place (two cleanup copies).
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int, unsigned long, const unsigned short*, int, char*, int, const char*, int*);
void __fastcall WideToMultiByte(const unsigned short* source, char* dest, int destSize);   // 0x00C16760

// The file owner, file manager, log, string and bank data are the shared libpk classes, as in 0x00C17640.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoFile.h"
#include "libpk/PKCFileManager.h"
#include "libpk/CStreamSoundBank.h"
class PKSerialiseCWriter;
bool __fastcall SerialiseBankMetaData(CBankData* data, PKSerialiseCWriter* writer);   // 0x00C17820 (descriptive)
void __fastcall ReadBankData(void* file, CBankData* data, unsigned long chunk, CLoadLog* log);   // 0x00C30F60 (descriptive)

static void __stdcall LoadBank(CLoadLog* log, void* file, PKSerialiseCWriter* writer)
{
    CBankData data;
    ReadBankData(file, &data, 0x2000, log);
    if (log->IsOk()) {
        if (!SerialiseBankMetaData(&data, writer))
            log->AddError() << "There was a problem serialising the extracted meta data.";
    }
}

bool __fastcall ExtractBankMetaData(PKCFileManager* files, const unsigned short* path, unsigned int bufferSize, PKSerialiseCWriter* writer)
{
    PKCAutoFile file(files->Open(path));
    if (!file.m_pFile)
        return false;
    CLoadLog log;
    LoadBank(&log, file.GetChecked(), writer);
    char buffer[0x100];
    WideToMultiByte(path, buffer, 0x100);
    log.SetSourceName(buffer);
    if (!log.IsOk())
        return false;
    return true;
}