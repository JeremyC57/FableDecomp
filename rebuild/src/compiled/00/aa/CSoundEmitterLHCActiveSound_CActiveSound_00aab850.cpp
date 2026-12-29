// CSoundEmitterLH::CActiveSound::CActiveSound(long sampleID, CASoundBank& bank, long sample, float startTime, bool started, bool stopping) -- CBase, the four argument words, the two flag bytes, this class's vtable, a cleared count, an empty name, a cleared word at +0x20
// Leaf: ??0CActiveSound@CSoundEmitterLH@@QAE@JAAVCASoundBank@@JM_N1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAB850, length 84 bytes (+ int3 padding).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CCharString::CCharString() @ 0x0099E4B0 (on +0x1c).
// Identity: the manifest label "CTCAISummon::CTCAISummon" is propagated; the vtable stored is 0x0129E67C =
// CSoundEmitterLH::CActiveSound (rtti-vtables.tsv). This is the overload next to the landed
// CActiveSound(a, b, const char* name, d, e, f) @ 0x00AAB8B0: here the third argument is stored as the
// word at +0x18 (the landed overload clears it), the name string is default-constructed and the word
// at +4 starts at 0 (1 in the landed overload). No PDB layout exists for the nested class; the members of
// engine/CSoundEmitterLH.h are descriptive.
//
// Shape: `ret 18h` = six stack arguments; the argument words and bytes are loaded in a shuffled order
// around the vtable store (scheduling of the plain init-list members), the string member's
// `lea ecx,[esi+1Ch]` sits before the +4 / +0x14 / +0x18 stores, the trailing word follows the string.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDEMITTERLH_ACTIVESOUND_BANK_CTOR
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CASoundBank.h"
#include "fable_string.h"
#include "engine/CSoundEmitterLH.h"

CSoundEmitterLH::CActiveSound::CActiveSound(long sampleID, CASoundBank& bank, long sample, float startTime, bool started, bool stopping)
    : CBaseClassNonCopyable()
    , State(0)
    , SampleID(sampleID), PBank(&bank), StartTime(startTime)
    , Started(started), Stopping(stopping)
    , Sample(sample)
    , Name()
    , PAtmos(0)
{
}
