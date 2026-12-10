// CObjectFamilyDef::GetRandomObject() const -- pick one object of the family at random, weighted by each entry's Probability: sum the
//   weights, draw GFRandom(total) from the world seed, then return the first entry whose running weight exceeds the draw; 0 for an
//   empty family (or when no entry exceeds it).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ED590, 166 bytes, thiscall; Ego_r.pdb / FableWin.pdb ?GetRandomObject@CObjectFamilyDef@@QBEJXZ
//   (caller 0x0074E860 binds it).
// Callees: GFROR13 @ 0x00497890 (the inline GFRandom, engine/GFRandom.h); reads CMainGameComponent::PMainGameComponent 0x013B86A0
//   (inline Get() / GetWorldSeed(): `PMainGameComponent + 0x1613C`).
// Shape: one exit (`if (!Objects.empty()) { ... } return 0;`), two index loops over Objects.size() (STLport vector<CObjectFamilyEntry>,
//   8-byte entries: Object +0, Probability +4); the draw is compared signed (`jl`).
// Leaf: ?GetRandomObject@CObjectFamilyDef@@QBEJXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#include "engine/CObjectFamilyDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
long CObjectFamilyDef::GetRandomObject() const
{
    if (!Objects.empty())
    {
        unsigned long total_probability = 0;
        for (unsigned long i = 0; i < Objects.size(); ++i)
            total_probability += Objects[i].Probability;
        long random_number = GFRandom(total_probability, CMainGameComponent::Get()->GetWorldSeed());
        long running_probability = 0;
        for (unsigned long j = 0; j < Objects.size(); ++j)
        {
            running_probability += Objects[j].Probability;
            if (random_number < running_probability)
                return Objects[j].Object;
        }
    }
    return 0;
}
