// CSoundManagerLH::ExtractMetaData() -- extract the meta data of a bank source through the sound system
// Leaf: ?ExtractMetaData@CSoundManagerLH@@UAE_NABVCWideString@@PAVCBinaryFileDataWriter@@@Z
// Name (agentSND, 2026-11-10): vtable slot 51 (+0xCC); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was CNamedOwner_00a3e800::SetNamedValue.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E800, length 37 bytes.
// Callees: CCharString::operator const char* @ 0x0099AF10 (on the first argument), the object's virtual slot 1 (+4). Shape: the object's vtable is loaded into
// edi, the value pushed, then the string converted (its address re-read from the stack) and pushed; the object pointer is re-read from +0x40 for `this`.
// The chunk label "CEnginePrimitiveRenderer::ClearAllChildPrimitives" is propagated (the 0x00A3xxxx module is game code); the class is named by address.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?ExtractMetaData@CSoundManagerLH@@QAEXABUCCharString@N_0099af10@@J@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#include "engine/CSoundManagerLH.h"

bool CSoundManagerLH::ExtractMetaData(const CWideString& fileName, CBinaryFileDataWriter* writer)
{
    if (SoundSystem)
        return SoundSystem->ExtractMetaData(fileName, *reinterpret_cast<LHA::CBinaryDataWriter*>(writer));
    return false;
}
