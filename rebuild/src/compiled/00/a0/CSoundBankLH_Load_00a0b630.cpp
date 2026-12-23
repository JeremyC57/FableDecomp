// CSoundBankLH::Open(const CWideString& fileName) -- load the bank file through the sound library, unless a bank is open or there is no library system
// Leaf: ?Open@CSoundBankLH@@UAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B630, 130 bytes, thiscall. Slot 1 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 1 there); CSoundBankLH itself is in no PDB, the override carries the name.
// Callees: CAFile::ConvertPathToFullPath 0x00999110, CWideString::GetAsCharArray 0x0099AF10, ~CWideString 0x0099B510, LHA::CSystem::LoadBank (+0x28).
// Shape: the options' constructor is expanded (its zero bytes +8, +9, +0xB survive, before the two scopes); the four flags are set in the order
//   +0xE, +0xA, +0xD, +0xC. The converted path lives in the dead argument slot; the system is read again after the conversion.
#define FABLE_RETAIL_CAFILE
#include "engine/CAFile.h"
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

void CSoundBankLH::Open(const CWideString& fileName)
{
    if (BackendBank == 0 && Manager->SoundSystem) {
        LHA::CLoadBankOptions options;
        options.ProcessEnvironmentFlags = true;
        options.AllowSubEventDecoding = true;
        options.ProcessPitchSendFaderFlags = true;
        options.ProcessGainSendFaderFlags = true;
        CWideString path = CAFile::ConvertPathToFullPath(fileName);
        LHA::CSystem* system = Manager->SoundSystem;
        BackendBank = system->LoadBank(path.GetAsCharArray(), options);
    }
}
