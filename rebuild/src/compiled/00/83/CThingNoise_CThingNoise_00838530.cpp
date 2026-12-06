// CThingNoise::CThingNoise() -- the noise thing: the CThing base with class type 14 (THING_NOISE, CThingNoise::StatGetType), then this class's vftable
// Leaf: ??0CThingNoise@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838530, 20 bytes, thiscall: `push esi ; push 0Eh ; mov esi,ecx ; call 0x004C9030 ;
//   mov dword ptr [esi],0x01272EE4 ; mov eax,esi ; pop esi ; ret`. Stores ??_7CThingNoise@@6B@ 0x01272EE4 (46 slots), so this TU also emits
//   that vftable and its deleting destructor ??_GCThingNoise@@UAEPAXI@Z (retail 0x00838740, slot 0; Ego_r names it ??_ECThingNoise, VC7.1's
//   weak alias of ??_G): `call ~CThing 0x004C8310 ; ... call ??3CThing@@KIXPAX@Z 0x004C73B0`.
// Callee: CThing::CThing(unsigned long) 0x004C9030, Ego_r + FableWin ??0CThing@@IAE@K@Z (protected).
// Agent BEH23 (2026-12-06, the 0x004C9030 unit): off the local N_004c9030 model (it bound the made-up ??0CThing@N_004c9030@@QAE@J@Z) onto
//   engine/CThingNoise.h: FABLE_RETAIL_CTHINGNOISE_CTOR (Ego_r + FableWin ??0CThingNoise@@QAE@XZ, public, user-declared: R1) and the new
//   add-only _OVERRIDES (slots 8 / 19 / 36, so ??_7CThingNoise gates under ruling 9); CThing.h _CLASSTYPE_CTOR (IAE), _DTOR (protected
//   virtual ~CThing, so the ??_G calls ??1CThing@@MAE@XZ) and _OPERATORDELETE (??3CThing@@KIXPAX@Z). CThingNoise declares no destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGNOISE_CTOR
#define FABLE_RETAIL_CTHINGNOISE_OVERRIDES
#include "fable_string.h"
#include "engine/CThingNoise.h"

CThingNoise::CThingNoise()
    : CThing(14)
{
}
