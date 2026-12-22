// CASoundManager::RegisterAtmosSoundBank(long id, const CWideString& name, const CWideString& fileName) -- create an ambient (atmos) sample bank through the platform factory, flag it, show "Register Atmos Sound Bank" progress, and add its (id, record) entry to the sorted bank map
// Leaf: ?RegisterAtmosSoundBank@CASoundManager@@QAEXKABVCWideString@@0@Z
// Flags: /Gr
// Descriptive name, not a PDB name: the retail string is "Register Atmos Sound Bank".
// Retail: Fable.exe (TLC, VC7.1) @ 0x00991C10, 338 bytes, thiscall `ret 0Ch`. Class RTTI "CASoundManager" (vtable 0x0129A574).
//   One caller 0x0041816A. String 0x0129A67C "Register Atmos Sound Bank".
// Callees: CreateSoundBank (this slot 1), the bank's slot 8 (+0x20), CCharString(const char*, long) 0x0099EBF0,
//   DisplayProgress 0x009E9F40, ~CCharString 0x0099EAE0, CCharString() 0x0099E4B0 (x4), ToCharString 0x0099B2C0,
//   CCharString::operator= 0x0099EFB0, CCountedPointer<CASoundBank>::Reset 0x0042FD6F, the record copy constructor 0x009922F0
//   (pair copy and push_back's _Construct), vector::_M_insert_overflow 0x00993310, ~CRegisteredBank 0x00992510, sort 0x009939B0.
// Name (NE3, 2026-12-22): the bank record is the nested class CASoundManager::CRegisteredBank (public symbol of the Fable Anniversary 360 PDB, lib_sound_manager_base.cpp; the
//   landed 0x009919C0 has it), was the descriptive CSoundBankRecord; the row-local models go, engine/CASoundManager.h has the class.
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
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#include "engine/CLipSyncDataBank.h"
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
