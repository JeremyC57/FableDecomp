// Leaf: ?SetParams@CCoda3DSource@@QAEXABU_C3DSOURCE@@@Z
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#define FABLE_RETAIL_CCODA3DSOURCE_PROPERTY_OWNERS
#include "engine/CCoda3DSource.h"

// GameCODA 2.10 Coda3DSource.obj defines the three vector setters and SetParams together.
void CCoda3DSource::SetPosition(const CCodaVector& position)
{
    if (m_vPosition.x != position.x || m_vPosition.y != position.y || m_vPosition.z != position.z) {
        m_vPosition = position;
        m_ffCommit |= 0x8000;
    }
}

void CCoda3DSource::SetVelocity(const CCodaVector& velocity)
{
    if (m_vVelocity.x != velocity.x || m_vVelocity.y != velocity.y || m_vVelocity.z != velocity.z) {
        m_vVelocity = velocity;
        m_ffCommit |= 0x10000;
    }
}

void CCoda3DSource::SetConeDirection(const CCodaVector& direction)
{
    if (m_vConeDirection.x != direction.x || m_vConeDirection.y != direction.y || m_vConeDirection.z != direction.z) {
        m_vConeDirection = direction;
        m_ffCommit |= 0x80000;
    }
}

void CCoda3DSource::SetDirect(int value)
{
    if (m_iDirect != value) {
        m_iDirect = value;
        m_ffCommit |= 0x400000;
    }
}

void CCoda3DSource::SetDirectHF(int value)
{
    if (m_iDirectHF != value) {
        m_iDirectHF = value;
        m_ffCommit |= 0x400000;
    }
}

void CCoda3DSource::SetParams(const _C3DSOURCE& source)
{
    SetPosition(CCodaVector(source.vPosition));
    SetVelocity(CCodaVector(source.vVelocity));
    SetConeDirection(CCodaVector(source.vConeDirection));
    SetMaxDistance(source.fMaxDistance);
    SetMinDistance(source.fMinDistance);
    SetRefDistance(source.fRefDistance);
    SetConeInner(source.uiConeInner);
    SetConeOuter(source.uiConeOuter);
    SetConeOuterGain(source.fConeOuterGain);
    SetRolloff(source.fRolloff);
    SetDoppler(source.fDoppler);
    SetDirect(source.iDirect);
    SetDirectHF(source.iDirectHF);
}
