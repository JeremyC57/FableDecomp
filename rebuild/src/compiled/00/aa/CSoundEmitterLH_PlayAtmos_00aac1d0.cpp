// Leaf: ?PlayAtmos@CSoundEmitterLH@@UAEKABVCCharString@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "engine/CSoundManagerLH.h"
#include "engine/GFGetTime.h"
#include "engine/CSoundEmitterLH.h"

unsigned long CSoundEmitterLH::PlayAtmos(const CCharString& name)
{
    CSoundAtmosLH* atmos = PManager->FindByName(name);
    if (atmos) {
        C3DVector position(0.0f, 0.0f, 0.0f);
        position.X = GetPos().X;
        position.Y = GetPos().Y;
        position.Z = GetPos().Z;
        long sampleID = atmos->Play(EmitterID, 1.0f, &position, 0, 0);
        if (sampleID >= 0) {
            ActiveSounds.push_back(CCountedPointer<CActiveSound>(new CActiveSound(sampleID, atmos, (float)GFGetTime())));
            Playing = true;
            return sampleID;
        }
    }
    return -1;
}