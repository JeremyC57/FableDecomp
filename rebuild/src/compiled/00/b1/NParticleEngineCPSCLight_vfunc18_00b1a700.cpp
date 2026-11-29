// NParticleEngine::CPSCLight::DatabaseCopy(const CPSCBase& other) -- copy the light's database fields; retail 0x00B1A700, 361 bytes (vtable slot 18).
// Leaf: DatabaseCopy
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// The vtable maps this entry to CPSCLight slot 18. No generated CPSCLight header is
// present, so this local model follows struct_layouts_egor.tsv (112-byte CPSCLight).
// The copy order and bit units are confirmed by adjacent DatabaseCopy code and retail
// loads. LightUserPointsArray is the PDB CArray<C3DVector>, a 12-byte STLport vector;
// its reserve is 0x00920FF0 and resize is 0x0075C040. Timer state, primitive handle,
// and StartedTimer are intentionally not copied.
#include "engine/C3DVector.h"
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector {      // STLport vector (12 bytes)
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    T& operator[](unsigned int n) const { return _M_start[n]; }
    void reserve(unsigned int count);                           // 0x00920FF0 ?reserve@?$vector@VC3DVector@@...@std@@QAEXI@Z
    void resize(unsigned int newSize, const T& value = T());    // 0x0075C040 ?resize@?$vector@VC3DVector@@...@std@@QAEXIABVC3DVector@@@Z
};
}
// NF486 class port (2026-11-29, route B / R482-1): the base is the shared NParticleEngine::CPSCBase (its engine header under the landed define
// block below, copied from the landed includer 00/b1/NParticleEngineCPSCAttractor_DatabaseClone_00b18740.cpp), replacing this row's stand-in `CPSCBase`; CPSCLight stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#include "engine/CPSCBase.h"
namespace NParticleEngine {
class CParticleSystem;
struct CRGBColour { unsigned int Colour; };
class CPSCLight : public NParticleEngine::CPSCBase { public:
    long LightLifeTimer;
    long LightRespawnDelayTimer;
    bool LightIsAlive;
    unsigned int LightPositionParam;
    float LightLifeSecs;
    float LightRespawnDelaySecs;
    float LightStartTime;
    float LightTimelineSecs;
    float LightStartRenderWorldRadius;
    float LightEndRenderWorldRadius;
    long LightAttenuationFactor;
    long LightFadeInEndInteger;
    long LightFadeOutBeginInteger;
    float LightWorldRadiusFadeMinimum;
    CRGBColour LightColourFadeMinimum;
    bool LightWorldRadiusFadeEnable : 1;
    bool LightUseLifeSecs : 1;
    bool LightEnabled : 1;
    bool LightRespawns : 1;
    bool LightColourFadeEnable : 1;
    bool LightUseStartColour : 1;
    bool LightUseMidColour : 1;
    bool LightUseEndColour : 1;
    bool LightUseFadeColour : 1;
    bool LightUseTimelineSecs : 1;
    bool StartedTimer : 1;
    CRGBColour LightStartColour;
    CRGBColour LightMidColour;
    CRGBColour LightEndColour;
    unsigned int PrimHandleData;
    unsigned int PrimHandleInfo;
    std::vector<C3DVector> LightUserPointsArray;
    void DatabaseCopy(const CPSCBase& other);
};
void CPSCLight::DatabaseCopy(const CPSCBase& other)
{
    const CPSCLight* src = (const CPSCLight*)&other;
    LightEnabled = src->LightEnabled;
    LightPositionParam = src->LightPositionParam;
    LightUseLifeSecs = src->LightUseLifeSecs;
    LightLifeSecs = src->LightLifeSecs;
    LightRespawns = src->LightRespawns;
    LightRespawnDelaySecs = src->LightRespawnDelaySecs;
    LightStartRenderWorldRadius = src->LightStartRenderWorldRadius;
    LightEndRenderWorldRadius = src->LightEndRenderWorldRadius;
    LightAttenuationFactor = src->LightAttenuationFactor;
    LightFadeInEndInteger = src->LightFadeInEndInteger;
    LightFadeOutBeginInteger = src->LightFadeOutBeginInteger;
    LightWorldRadiusFadeEnable = src->LightWorldRadiusFadeEnable;
    LightWorldRadiusFadeMinimum = src->LightWorldRadiusFadeMinimum;
    LightUseFadeColour = src->LightUseFadeColour;
    LightColourFadeEnable = src->LightColourFadeEnable;
    LightColourFadeMinimum = src->LightColourFadeMinimum;
    LightUseStartColour = src->LightUseStartColour;
    LightUseMidColour = src->LightUseMidColour;
    LightUseEndColour = src->LightUseEndColour;
    LightStartColour = src->LightStartColour;
    LightMidColour = src->LightMidColour;
    LightEndColour = src->LightEndColour;
    LightStartTime = src->LightStartTime;
    LightTimelineSecs = src->LightTimelineSecs;
    LightUseTimelineSecs = src->LightUseTimelineSecs;
    unsigned int count = src->LightUserPointsArray.size();
    LightUserPointsArray.reserve(count);
    LightUserPointsArray.resize(count);
    for (unsigned int i = 0; i < count; ++i)
        LightUserPointsArray[i] = src->LightUserPointsArray[i];
}
}