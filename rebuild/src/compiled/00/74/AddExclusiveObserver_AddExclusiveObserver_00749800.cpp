// CTCNoise::SetDistanceCanBeHeardFrom(float) -- store the distance the noise can be heard from (DistanceCanBeHeardFrom, +0x44)
// Leaf: ?SetDistanceCanBeHeardFrom@CTCNoise@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00749800, 10 bytes: mov eax,[esp+4] ; mov [ecx+44h],eax ; ret 4. Called only from
//   CThingNoise::Create 0x008385B0 (0x008386A6 / 0x008386C2).
// Respell + port (agent BEH24, 2026-12-06, the 0x004C9030 unit, with the Create port that binds this spelling): the made-up self
//   ?M@C_00749800@@QAEXK@Z (an unsigned-long store on a local padded struct; manifest SetMember_dword0x44) is Ego_r.pdb 0x0075B880 + FableWin.pdb
//   0x025990D0 ?SetDistanceCanBeHeardFrom@CTCNoise@@QAEXM@Z (public): the Ego_r-to-retail delta 0x12080 is SetCreator's (0x0075B900 -> 0x00749880,
//   landed), the neighbouring GetCreator 0x007498D0 reads +0x48 Creator, and Ego_r's CTCNoise puts DistanceCanBeHeardFrom at +0x44.
//   engine/CTCNoise.h FABLE_RETAIL_CTCNOISE_SETDISTANCECANBEHEARDFROM declares it (granted, landing beh23_rsN HEADER_REQUESTS 1).
#define FABLE_RETAIL_CTCNOISE_SETDISTANCECANBEHEARDFROM
#include "engine/CTCNoise.h"

void CTCNoise::SetDistanceCanBeHeardFrom(float distance)
{
    DistanceCanBeHeardFrom = distance;
}
