// CThingNoise::ConstructFromParams(long, const C3DVector&) -- private: CThing::ConstructFromParams 0x004CA010 with the def index, player 5, the
//   map number the current world map gives for the position (CWorldMap vftable slot 16, GetMapNumberAt(const C3DVector&)) and addToMap true
// Leaf: ?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838580, 42 bytes, __fastcall, `ret 8`: mov eax,[0x013B8A1C] ; push esi ; mov esi,ecx ;
//   mov ecx,[eax+28h] ; mov eax,[esp+0Ch] ; mov edx,[ecx] ; push 1 ; push eax ; call [edx+40h] ; mov ecx,[esp+0Ch] ; push eax ; push 5 ;
//   push ecx ; mov ecx,esi ; call 0x004CA010 ; pop esi ; ret 8. No rel32 caller in the image (Create 0x008385B0, the same TU, inlines it).
// New row (agent BEH25, 2026-12-06, landing beh24_u4C9030 ruling 2): Ego_r.pdb (0x0082C380) + FableWin.pdb (0x02802430)
//   ?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z, declared by engine/CThingNoise.h FABLE_RETAIL_CTHINGNOISE_CONSTRUCTFROMPARAMS.
//   Thin row of the Create row 0x008385B0 (Option S): that TU defines the function out of line (the `bool CThingNoise::ConstructFromParams`
//   body there), so its object holds this COMDAT; the reads bind ?PCurrentThingManager@CThing@@0PAVCThingManager@@A 0x013B8A1C and
//   ?ConstructFromParams@CThing@@IAE_NJJJ_N@Z 0x004CA010.
#include "../src/compiled/00/83/CThingNoise_Create_008385b0.cpp"