import os
D=os.environ['L']+'/v12/sh/src/'
C=[('004d545a','Throw','ThrowPredictive','Base',''),('004d54b2','ThrowPredictive','ThrowPredictive','Throw',''),('004d5500','TearInGround','TearInGround','Base',''),
('004d5575','DragonFireball','DragonFireball','Base',''),('004db15e','DrainLife','DrainLife','Base',', AmountToHeal(0.0f), PSoulEffect(0)'),('004dc991','Projectile','ProjectilePredictive','Base',''),
('004dca3a','SpreadShotProjectile','SpreadShotProjectile','Projectile',''),('004dca62','NymphFun','NymphFun','Projectile',', TrapCreated(false)'),('004dca91','ProjectilePredictive','ProjectilePredictive','Projectile',''),
('004dcab9','ForcePushBall','ForcePushBall','Projectile',', DistanceToPush(0.0f)'),('004dcae9','FireballSpell','FireballSpell','Projectile',''),
('007bbc65','MultiArrow','MultiArrow','Base',', Acceleration(0.0f, 0.0f, 0.0f), StraightArrow(false)'),('007bcf67','QueenHornetShot','SpreadShotProjectile','SpreadShotProjectile','')]
for a,c,h,b,x in C:
    open(D+a+'.cpp','w').write('''// Leaf: ??0CTCShotDefinition%s@NThingShot@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
%s#include "engine/NThingShot_CTCShotDefinition%s.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinition%s::CTCShotDefinition%s(CThing& thing)
    : CTCShotDefinition%s(thing)%s
{%s}
'''%(c,'#include "engine/CThing.h"\n' if c=='DrainLife' else '',h,c,c,b,x,'\n    SetMultiArrowShotType(true);\n' if c=='MultiArrow' else '\n'))
