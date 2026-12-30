// CSoundSystem::LoadBank(const unsigned short* fileName, const LHA::CLoadBankOptions& options): a new bank with the samples, drivers and event triggers of a file; 0 when the file has a fault.
// Leaf: ?LoadBank@CSoundSystem@@UAEPAVCBank@LHA@@PBGABVCLoadBankOptions@3@@Z
// Flags: /EHsc /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08D40, 964 bytes.
// Identity: slot 10 of table 0x012B1E24, which implements LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb): name and parameters are the interface's. The assertion names .\\CSystem.cpp, line 54.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?LoadBank@CSystem@@UAEPAVCUnprovenPKObject_00c099f0@@PBGABUCBankParams_00c08d40@@@Z.
#define FABLE_RETAIL_CITEMDISPATCHER_LOCK
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_LEFT
#define FABLE_RETAIL_CSTRING_ASSIGN_SETAT
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemOwner.h"
#include "libpk/PKCAutoDelete.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // the class of the file manager
#include "libpk/PKCFileManager.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14
void __fastcall WideToMultiByte(const unsigned short* source, char* dest, int destSize);   // 0x00C16760
bool __fastcall OpenBankFile(PKCFileManager* files, const unsigned short* path, CStreamSoundBank* bank, const SBankRequest* request);        // 0x00C17640

LHA::CBank* CSoundSystem::LoadBank(const unsigned short* fileName, const LHA::CLoadBankOptions& options)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CStreamSoundBank* bank = new CStreamSoundBank(this);
    PKCAutoDelete<CStreamSoundBank> owner(bank);
    if (bank == 0) {
        {
            CString line;
            line << ".\\CSystem.cpp" << "(" << 54L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    SBankRequest request;
    if (options.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        request.NumberTriggers = &m_items;
    else if (options.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        request.NumberTriggers = &bank->m_items;
    if (options.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        request.CriteriaTriggers = &m_items;
    else if (options.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        request.CriteriaTriggers = &bank->m_items;
    request.SampleNameTriggers = options.GenerateEventTriggersFromWavNames;
    request.NamedTriggers = options.StoreFullText;
    request.Option76 = options.AllowSubEventDecoding;
    request.Option74 = options.ProcessGainSendFaderFlags;
    request.Option75 = options.ProcessPitchSendFaderFlags;
    request.EnableBothExtra = options.ProcessEnvironmentFlags;
    unsigned long alignment = bank->GetAlignment();
    request.Chunk = (Capacity + alignment - 1) / alignment * alignment;
    if (request.CriteriaTriggers)
        request.CriteriaTriggers->Lock();
    if (request.NumberTriggers)
        request.NumberTriggers->Lock();
    bank->Lock();
    bool loaded = OpenBankFile(Loader, fileName, owner.GetChecked(), &request);
    bank->Unlock();
    if (request.CriteriaTriggers)
        request.CriteriaTriggers->Unlock();
    if (request.NumberTriggers)
        request.NumberTriggers->Unlock();
    if (!loaded)
        return 0;
    CString name;
    char buffer[0x100];
    WideToMultiByte(fileName, buffer, 0x100);
    name = buffer;
    if (name.Right(4).CompareNoCase(".lug") == 0 || name.Right(4).CompareNoCase(".lut") == 0) {
        CStreamBlockReader* stream = reinterpret_cast<CStreamBlockReader*>(Loader->Open(fileName));
        if (stream == 0)
            return 0;
        bank->m_pStream = stream;
    }
    return owner.Release();
}
