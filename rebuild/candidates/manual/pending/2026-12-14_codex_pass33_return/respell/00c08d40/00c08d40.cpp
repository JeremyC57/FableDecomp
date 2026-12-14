// Leaf: ?LoadBank@CSoundSystem@@UAEPAVCBank@LHA@@PBGABVCLoadBankOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc /GS
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_SOUND_BANK_API_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CSoundSystem.h"
#include "libpk/CScriptHost.h"
#include "libpk/PKCFileManager.h"
extern PKCCriticalSection g_lock_0143bb14;
extern void (FABLE_FASTCALL* g_pfnAssertHook)(const char*);
void FABLE_FASTCALL WideToMultiByte(const unsigned short*, char*, int);
bool FABLE_FASTCALL OpenBankFile(PKCFileManager*,const unsigned short*,CScriptHost*,const SBankRequest*);
template <class T> class PKCAutoDelete {
public:
    PKCAutoDelete(T* object) : m_pObject(object) { }
    ~PKCAutoDelete() { if (m_pObject) delete m_pObject; }
    T* GetChecked();                                           // 0x00C09920
    T* Release();                                              // 0x00C099F0
    T* m_pObject;
};


#pragma auto_inline(off)
template <class T> T* PKCAutoDelete<T>::GetChecked()
{
    if (m_pObject == 0) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDelete.h" << "(" << 32L << ") : " << "Should have checked first..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pObject;
}
template <class T> T* PKCAutoDelete<T>::Release()
{
    if (m_pObject == 0) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDelete.h" << "(" << 42L << ") : " << "Shouls have checked first..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    T* object = m_pObject;
    m_pObject = 0;
    return object;
}
#pragma auto_inline(on)


LHA::CBank* CSoundSystem::LoadBank(const unsigned short* fileName, const LHA::CLoadBankOptions& params)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CScriptHost* bank = new CScriptHost(this);
    PKCAutoDelete<CScriptHost> autoBank(bank);
    if (bank == 0) {
        {
            CString line;
            line << ".\\CSystem.cpp" << "(" << 54L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    SBankRequest desc;
    if (params.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        desc.NumberTriggers = &Locks;
    else if (params.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        desc.NumberTriggers = &bank->Locks;
    if (params.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        desc.CriteriaTriggers = &Locks;
    else if (params.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        desc.CriteriaTriggers = &bank->Locks;
    desc.SampleNameTriggers = params.GenerateEventTriggersFromWavNames;
    desc.NamedTriggers = params.StoreFullText;
    desc.Option76 = params.AllowSubEventDecoding;
    desc.Option74 = params.ProcessGainSendFaderFlags;
    desc.Option75 = params.ProcessPitchSendFaderFlags;
    desc.EnableBothExtra = params.ProcessEnvironmentFlags;
    unsigned long alignment = bank->GetAlignment();
    desc.Chunk = (Capacity + alignment - 1) / alignment * alignment;
    if (desc.CriteriaTriggers) desc.CriteriaTriggers->Lock();
    if (desc.NumberTriggers) desc.NumberTriggers->Lock();
    bank->Lock();
    bool loaded = OpenBankFile(reinterpret_cast<PKCFileManager*>(Loader), fileName, autoBank.GetChecked(), &desc);
    bank->Unlock();
    if (desc.CriteriaTriggers)
        desc.CriteriaTriggers->Unlock();
    if (desc.NumberTriggers)
        desc.NumberTriggers->Unlock();
    if (!loaded)
        return 0;
    CString name;
    char buffer[0x100];
    WideToMultiByte(fileName, buffer, 0x100);
    name = buffer;
    if (name.Right(4).CompareNoCase(".lug") == 0 || name.Right(4).CompareNoCase(".lut") == 0) {
        void* file = Loader->Open(fileName);
        if (file == 0)
            return 0;
        bank->Payload = file;
    }
    return reinterpret_cast<LHA::CBank*>(autoBank.Release());
}
