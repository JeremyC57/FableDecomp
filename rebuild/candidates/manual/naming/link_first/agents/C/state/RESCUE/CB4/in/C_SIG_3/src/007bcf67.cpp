// Leaf: ??0CTCShotDefinitionQueenHornetShot@NThingShot@@QAE@AAVCThing@@@Z
// NThingShot::CTCShotDefinitionQueenHornetShot::CTCShotDefinitionQueenHornetShot(CThing& thing) -- base CTCShotDefinitionSpreadShotProjectile(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BCF67, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile ; mov dword ptr [esi],offset CTCShotDefinitionQueenHornetShot::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DCA3A; the compiler then stores this class's vtable (0x0126DFEC, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "fable_string.h"
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33
#define FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33
#define FABLE_RETAIL_CTCSHOTDEFINITIONPROJECTILE_INITMOVEMENT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePersistentPrimitiveBase.h"
#define FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s",on)

namespace NThingShot {
CTCShotDefinitionQueenHornetShot::CTCShotDefinitionQueenHornetShot(CThing& thing)
    : CTCShotDefinitionSpreadShotProjectile(thing)
{
}
}
