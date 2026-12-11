// Leaf: ?RegisterAtmosSoundBank@CASoundManager@@QAEXKABVCWideString@@0@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_BANKREGISTRATION
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CASoundBank.h"
#include "engine/CASoundManager.h"
#include "engine/NProgressDisplay.h"

void CASoundManager::RegisterAtmosSoundBank(unsigned long id, const CWideString& name, const CWideString& fileName)
{
    CASoundBank* bank = CreateSoundBank(fileName);
    bank->SetAtmos();
    NProgressDisplay::DisplayProgress("Register Atmos Sound Bank", -1.0f, false, false);
    CRegisteredBank record;
    record.SymbolName = name.ToCharString();
    record.FileName = fileName.ToCharString();
    record.PSoundBank.Reset(bank);
    RegisteredBanks.Insert(id, record);
    RegisteredBanks.Update();
}
