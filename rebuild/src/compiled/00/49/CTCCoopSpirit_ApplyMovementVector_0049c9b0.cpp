// Leaf: ?SetGuildSealRecallPos@CWorld@@QAEXABVC3DVector@@@Z
// CWorld::SetGuildSealRecallPos(const C3DVector& pos) -- stores the recall position of the guild seal (+0x154)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049C9B0, thiscall, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_TYPED_SAVE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CWORLD_UPDATEREGIONLOAD_CALLEES
#include "engine/C3DVector.h"
#include "engine/CWorld.h"

// Inline in world.hpp (FableWin.pdb: line 596), so the object holds it as a pick-any function.
inline void CWorld::SetGuildSealRecallPos(const C3DVector& pos)
{
    GuildSealRecallPos = pos;
}
// Fidelity: scaffolding, not retail. The unused helper makes the compiler write the inline function.
namespace {
void SetPos(CWorld& world, const C3DVector& pos) { world.SetGuildSealRecallPos(pos); }
}
