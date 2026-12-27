// CSoundEmitterLH::GetActiveSampleInfo(const CASoundBank& bank, long sample, std::vector<CActiveSoundInfo>& infos) const -- when the sound system is up: append a CActiveSoundInfo {sample, bank, start time} for every active sound of this emitter playing that sample of that bank
// Leaf: ?GetActiveSampleInfo@CSoundEmitterLH@@UBEXABVCASoundBank@@JAAV?$vector@VCActiveSoundInfo@@V?$allocator@VCActiveSoundInfo@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAC5E0, 136 bytes, thiscall `ret 0Ch`; CSoundEmitterLH vtable 0x0129E6EC slot 24.
// Name: engine/CASoundEmitter.h's slot-24 name (descriptive: no PDB covers the audio module, no Anniversary counterpart); the catalog
//   label `CSoundEmitterLH::GetActiveSoundInfo` is respelled to the shared header's name (NAME_FIXES.tsv). Argument order: the shared
//   opt-in FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER (the caller 0x006E2ED0 pushes the vector first; the body reads the bank first).
// Model: engine/CSoundEmitterLH.h, engine/CSoundManagerLH.h (SoundSystem +0x40) and engine/CActiveSoundInfo.h. The loop is that of IsSamplePlaying 0x00AABC50 with `return true`.
// Unit: with the constructor 0x00AAB810 of the record, which this function expands. The compiler adds the deleting destructor 0x00AAC7D0. Class table: 0x0129E674 (CActiveSoundInfo).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 / ~CBaseClass 0x0099A2E0, vector<CActiveSoundInfo>::push_back 0x00AACEF0 (out of line:
//   FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE).
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE (declaration only) -- retail calls push_back 0x00AACEF0 (0x00AAC645); with the
//   STLport body visible VC7.1 expands it here: DIFFER(267v136) (measured 2026-11-19, ATTEMPTS.log).
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#define FABLE_RETAIL_CACTIVESOUNDINFO_LH_CTOR
#define FABLE_RETAIL_CACTIVESOUNDINFO_CTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"
#include "engine/CASoundBank.h"
#include "engine/CActiveSoundInfo.h"
#include "stlport/fable_containers.h"

// 0x00AAB810. Outside the class: the order of the functions in Fable.exe allows both places, so this one is not proven; here the home stays strong. GetActiveSampleInfo expands it.
CActiveSoundInfo::CActiveSoundInfo(const CASoundBank* pbank, long sample_index, float start_time)
    : SampleIndex(sample_index), PBank(pbank), StartTime(start_time)
{
}

void CSoundEmitterLH::GetActiveSampleInfo(const CASoundBank& bank, long sample,
                                          std::vector<CActiveSoundInfo, std::allocator<CActiveSoundInfo> >& infos) const
{
    if (PManager->SoundSystem) {
        for (std::list<CCountedPointer<CActiveSound> >::const_iterator it = ActiveSounds.begin(); it != ActiveSounds.end(); ++it) {
            CActiveSound* sound = it->Data;
            if (sound->PBank == &bank && sound->Sample == sample)
                infos.push_back(CActiveSoundInfo(sound->PBank, sound->Sample, sound->StartTime));
        }
    }
}
