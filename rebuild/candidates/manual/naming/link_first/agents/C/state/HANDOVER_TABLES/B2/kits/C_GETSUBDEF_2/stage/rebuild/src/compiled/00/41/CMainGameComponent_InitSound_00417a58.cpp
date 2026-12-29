// CMainGameComponent::InitSound() -- configure localized, normal and atmosphere sound banks and retain the main sample bank.
// Leaf: ?InitSound@CMainGameComponent@@IAEXXZ
// Inline-budget: FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ (a switch of fable_string.h) -- Fable.exe has the comparison of wide strings expanded here; without the switch this function has 1,972 bytes for 2,097.
// GetDef<CSoundDef> 0x004196B2 is the shared body of engine/CDefinitionManager.h; its copy here takes the size mode with a frame pointer that this file sets above.
// Flags:
// Retail: 0x00417a58,2097 bytes,thiscall,no arguments.
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",off)
#endif
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INITSOUND
#define FABLE_RETAIL_CASOUNDMANAGER_BANKREGISTRATION
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_GETPSOUNDBANK_LONG
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CSoundDef.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundBank.h"
#include "engine/CAFile.h"
namespace NLocalisation { CCharString FABLE_FASTCALL GetSoundDefName(); }
namespace NResourceDirectoryNames {
    CWideString FABLE_FASTCALL GetDVDDialogueDir();
    CWideString FABLE_FASTCALL GetDefDir();
    CWideString FABLE_FASTCALL GetDVDSoundDir();
    CWideString FABLE_FASTCALL GetHDSoundDir();
}
namespace NProfileTimer {
    void FABLE_FASTCALL StartProfile(const CCharString&,long);
    void FABLE_FASTCALL EndProfile(long);
}
namespace NProgressDisplay {
    void FABLE_FASTCALL DisplayProgress(const CCharString&,float,bool,bool);
}
void CMainGameComponent::InitSound()
{
    PSampleBank=0;
    if(!PSoundManager)return;
    NProfileTimer::StartProfile("Lut reg" "ister",100);
    CDefPointer<const CSoundDef> localised;
    CGameDefinitionManager::Get().GetDef(NLocalisation::GetSoundDefName(),&localised);
    for(unsigned long index=0;index<localised->SoundBankEntries.size();++index) {
        NProgressDisplay::DisplayProgress("Init Localised Sound Bank Entries",-1.0f,false,false);
        const CSoundBankEntry& entry=localised->SoundBankEntries[index];
        CWideString filename=entry.Filename.ToWideString();
        CWideString name,extension;
        CAFile::SplitPath(filename,0,0,&name,&extension);
        if(extension==L".lut")extension=L".lug";
        filename=name+extension;
        CWideString bankPath=CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetDVDDialogueDir()+entry.Filename.ToWideString());
        CWideString symbolPath=CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetDefDir()+entry.SymbolFilename.ToWideString());
        NProgressDisplay::DisplayProgress("Registering Localised Sound Bank",-1.0f,false,false);
        PSoundManager->RegisterSoundBank(entry.ID,filename,bankPath,symbolPath,entry.LipSyncBankHandle);
    }
    NProfileTimer::EndProfile(100);
    CDefPointer<const CSoundDef> main;
    CGameDefinitionManager::Get().GetDef("MAIN_SOUND_SETUP",&main);
    for(unsigned long index=0;index<main->SoundBankEntries.size();++index) {
        NProgressDisplay::DisplayProgress("Init Sound Bank Entries",-1.0f,false,false);
        const CSoundBankEntry& entry=main->SoundBankEntries[index];
        CWideString filename=entry.Filename.ToWideString();
        NProfileTimer::StartProfile("Normal lug reg" "ister "+entry.Filename,100);
        CWideString name,extension;
        CAFile::SplitPath(filename,0,0,&name,&extension);
        CWideString dataExtension=extension;
        if(extension==L".lug")dataExtension=L".met";
        else if(extension==L".lut")extension=L".lug";
        filename=name+extension;
        CWideString bankPath;
        if(entry.DVD)bankPath=CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetDVDSoundDir()+name+dataExtension);
        else bankPath=CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetHDSoundDir()+name+dataExtension);
        CWideString symbolPath=CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetDefDir()+entry.SymbolFilename.ToWideString());
        NProgressDisplay::DisplayProgress("Registering Sound Bank",-1.0f,false,false);
        PSoundManager->RegisterSoundBank(entry.ID,filename,bankPath,symbolPath,entry.LipSyncBankHandle);
        if(dataExtension==L".met")
            PSoundManager->GetPSoundBank(entry.ID)->SetBinaryLocation(NResourceDirectoryNames::GetHDSoundDir()+name+L".lug");
        NProfileTimer::EndProfile(100);
    }
    for(unsigned long index=0;index<main->AtmosBankEntries.size();++index) {
        NProgressDisplay::DisplayProgress("Registering Atmos Sound Bank",-1.0f,false,false);
        const CAtmosBankEntry& entry=main->AtmosBankEntries[index];
        CWideString filename=entry.Filename.ToWideString();
        NProfileTimer::StartProfile("Atmos lug reg" "ister "+entry.Filename,100);
        CWideString name,extension;
        CAFile::SplitPath(filename,0,0,&name,&extension);
        filename=name+L".met";
        PSoundManager->RegisterAtmosSoundBank(entry.ID,filename,CAFile::ConvertPathToFullPath(NResourceDirectoryNames::GetHDSoundDir()+filename));
        CWideString hdSource=NResourceDirectoryNames::GetHDSoundDir()+name+L".lug";
        CWideString dvdSource=NResourceDirectoryNames::GetDVDSoundDir()+name+L".lug";
        PSoundManager->GetPSoundBank(entry.ID)->SetBinaryLocation(hdSource);
        NProfileTimer::EndProfile(100);
    }
    PSampleBank=PSoundManager->GetPSoundBank(1);
}