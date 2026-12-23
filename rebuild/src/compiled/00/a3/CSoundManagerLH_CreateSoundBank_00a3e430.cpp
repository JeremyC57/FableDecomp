// CSoundManagerLH::CreateSoundBank() -- create the LH sound bank for a bank file (CSoundBankLH, 0x20 bytes) and load it
// Name (agentSND, 2026-11-10): vtable slot 1 (+0x4); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_1.
// Leaf: ?CreateSoundBank@CSoundManagerLH@@UAEPAVCASoundBank@@ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E430, length 64 bytes (80 with padding).
// Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 1.
// Callees: 0x00BFEA1A (operator new, 0x20 bytes), 0x00A0BAC0 (CSoundBankLH::CSoundBankLH, the manager as its
// one argument; landed, its stored word at +0x0c), slot 1 (+4) of the new bank: CSoundBankLH::Open(const CWideString&)
// @ 0x00A0B630 (FINDINGS chunk 415: it converts the name with CAFile::ConvertPathToFullPath and loads the bank; the landed
// caller 0x0042E17C passes a CWideString too). The argument word is forwarded unchanged, so it is the same reference.
// Shape: the `new` expression's null test; VC7.1 duplicates the tail (the slot-1 call and `return`) into
// both the constructed and the null arm (`xor esi,esi` then the same call through a null pointer).
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#define FABLE_RETAIL_CSOUNDMANAGERLH_CREATESOUNDBANK
#include "engine/CSoundBankLH.h"

CASoundBank* CSoundManagerLH::CreateSoundBank(const CWideString& fileName)
{
    CSoundBankLH* result = new CSoundBankLH(this);
    result->Open(fileName);
    return result;
}
