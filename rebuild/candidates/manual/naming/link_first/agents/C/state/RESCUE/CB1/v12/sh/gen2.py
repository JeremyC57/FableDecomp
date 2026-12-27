import os
D=os.environ['L']+'/v12/sh/src/'
C=[('004d8d9c','Throw','ThrowPredictive'),('004d8dd8','ThrowPredictive','ThrowPredictive'),('004d8e14','TearInGround','TearInGround'),('004d8e50','DragonFireball','DragonFireball'),
('004dea57','Projectile','ProjectilePredictive'),('004dea93','SpreadShotProjectile','SpreadShotProjectile'),('004deacf','NymphFun','NymphFun'),('004deb0b','ProjectilePredictive','ProjectilePredictive'),
('004deb83','FireballSpell','FireballSpell'),('004d5414','QueenHornetShot','SpreadShotProjectile')]
for a,c,h in C:
    open(D+a+'.cpp','w').write('''// Leaf: ?Alloc@CTCShotDefinition%s@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinition%s.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinition%s::Alloc(CThing& thing)
{
    return new CTCShotDefinition%s(thing);
}
'''%(c,h,c,c))
