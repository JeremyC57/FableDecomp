#ifndef FABLE_ENGINE_ATTACKPARTICLEANDENDPOINTS_H
#define FABLE_ENGINE_ATTACKPARTICLEANDENDPOINTS_H
#include "engine/BasicParticleAndEndPoints.h"
#include "engine/CIntelligentPointer.h"
class CThing;
// Layout: complete original Ego_r/FableWin member records; native STLport containers are twelve bytes.
struct AttackParticleAndEndPoints:public BasicParticleAndEndPoints{
public:
 CIntelligentPointer<CThing> ParticleEffect;
#ifdef FABLE_RETAIL_ATTACKPARTICLEANDENDPOINTS_COPY_DECL_ONE   // opt-in (row 0x0076BC70): retail calls the copy constructor 0x00769040
 AttackParticleAndEndPoints(const AttackParticleAndEndPoints& other);
#endif
};
FABLE_STATIC_ASSERT_AT(11, sizeof(AttackParticleAndEndPoints)==24);
#endif
