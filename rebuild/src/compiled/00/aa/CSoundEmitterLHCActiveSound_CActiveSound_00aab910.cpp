// Leaf: ??0CActiveSound@CSoundEmitterLH@@QAE@JPAVCSoundAtmosLH@@M@Z
#include "engine/CSoundEmitterLH.h"


CSoundEmitterLH::CActiveSound::CActiveSound(long sampleID, CSoundAtmosLH* atmos, float startTime)
    : State(2)
    , SampleID(sampleID)
    , PBank(0)
    , StartTime(startTime)
    , Started(true)
    , Stopping(false)
    , Sample(0)
    , Name()
    , PAtmos(atmos)
{
}