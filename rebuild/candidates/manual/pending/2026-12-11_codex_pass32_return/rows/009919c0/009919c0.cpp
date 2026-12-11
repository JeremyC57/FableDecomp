// Leaf: ?RegisterSoundBank@CASoundManager@@QAEXKABVCWideString@@00ABVCCharString@@@Z
// Flags: /Gr
// Inline-budget: the established CVectorMap key/value Insert opt-in expands its pair construction and STLport append at +0x1B4.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_BANKREGISTRATION
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CLipSyncDataBank.h"
#include "engine/CASoundBank.h"
#include "engine/CASoundManager.h"
#include "engine/NProgressDisplay.h"

void CASoundManager::RegisterSoundBank(unsigned long id, const CWideString& symbolName,
                                       const CWideString& fileName, const CWideString& symbolFileName,
                                       const CCharString& lipSyncFileName)
{
    NProgressDisplay::DisplayProgress("Register Sound Bank 1", -1.0f, false, false);
    CASoundBank* bank = CreateSoundBank(fileName);
    NProgressDisplay::DisplayProgress("Register Sound Bank 2", -1.0f, false, false);
    if (symbolFileName != L"")
        bank->InitSymbols(symbolFileName);

    CRegisteredBank record;
    record.SymbolName = symbolName.ToCharString();
    record.FileName = fileName.ToCharString();
    record.SymbolFileName = symbolFileName.ToCharString();
    record.LipSyncFileName = lipSyncFileName;
    record.PSoundBank.Reset(bank);

    bool loaded = false;
    if (!lipSyncFileName.IsEmpty()) {
        record.PLipSyncBank.Reset(new CLipSyncDataBank);
        record.PLipSyncBank->SetResourceBank(ResourceBank);
        loaded = record.PLipSyncBank->OpenReadOnly(lipSyncFileName, 2);
    }
    if (!loaded)
        record.PLipSyncBank.ReleaseData();
    RegisteredBanks.Insert(id, record);
    RegisteredBanks.Update();
}
