// NParticleEngine::CParticleEmitterInfo::CEmitterData::UnloadResource() -- refuse while an asynchronous bank read is still pending; otherwise drop the resource's counted pointer (held through the pointer at +0x2c) and report true
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF1440, length 56 bytes.
// Callees: CBankFileAsyncData::IsFinished() @ 0x009D54E0 (on the async record at +0x1c), the counted object's virtual slot 1 (Destroy) when its count at +4
// reaches zero. Shape: the pending test returns the IsFinished result's zero byte straight (`pop esi ; ret`); the release is the landed counted-pointer
// Unload shape (test, `dec [ecx+4] ; jne`, `call [eax+4]`, null inside the branch, null again) applied through the holder pointer at +0x2c, then `mov al,1`.
// Leaf: ?UnloadResource@CEmitterData@CParticleEmitterInfo@NParticleEngine@@UAE_NXZ
// Identity: slot 2 of the vftable 0x0129F354 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb. Members: Ego_r.pdb CEmitterData.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CBankFileAsyncData.h"
#include "engine/NParticleEngine_CParticleEmitterInfo.h"

bool NParticleEngine::CParticleEmitterInfo::CEmitterData::UnloadResource()
{
    if (FileData.Data != 0) {
        if (!FileData.Data->IsFinished())
            return false;
    }
    Owner->Data.Reset(0);
    return true;
}
