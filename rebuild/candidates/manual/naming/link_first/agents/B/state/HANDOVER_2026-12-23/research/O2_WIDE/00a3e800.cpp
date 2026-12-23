// CSoundManagerLH::ExtractMetaData(const CWideString& fileName, CBinaryFileDataWriter* writer) -- write the meta data of a sound bank file through the sound system
// Leaf: ?ExtractMetaData@CSoundManagerLH@@UAE_NABVCWideString@@PAVCBinaryFileDataWriter@@@Z
// Name (agentSND, 2026-11-10): vtable slot 51 (+0xCC); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E800, length 39 bytes.
// Callees: CWideString::GetAsCharArray @ 0x0099AF10; LHA::CSystem slot 1 (+0x04) ExtractMetaData(const wchar_t*, CBinaryDataWriter&) (FableWin.pdb type record).
// Return: bool like the base and the inner function (LHA::CSystem, type records of all three PDBs); there is no return on the path without a sound system, retail
//   leaves al unset there (a tail `return false` gives 45 bytes, an early exit 48, an unset local 47; retail 39). The caller at 0x00418D58 does not read it.
// Shape: the system's vtable is loaded into edi, the writer pushed, then the text; the system pointer is re-read from +0x40 for the call.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33
#define FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#define FABLE_RETAIL_CSOUNDMANAGERLH_WIDE_NAMES
#include "fable_string.h"
#include "engine/CSoundManagerLH.h"
#include "engine/CBinaryFileDataWriter.h"

bool CSoundManagerLH::ExtractMetaData(const CWideString& fileName, CBinaryFileDataWriter* writer)
{
    if (SoundSystem)
        return SoundSystem->ExtractMetaData(fileName.GetAsCharArray(), reinterpret_cast<LHA::CBinaryDataWriter&>(*writer));
}
