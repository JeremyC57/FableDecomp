// CSmokeGeneratorDef::Transfer(CPersistContext& context) -- persist GenerationDistance and ParticleEmitter
// Leaf: ?Transfer@CSmokeGeneratorDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD9DD.
// Name: slot 18 of the class table 0x0123E924; Ego_r.pdb 0x004F5B7F, FableWin.pdb 0x01B96ED6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSmokeGeneratorDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CSmokeGeneratorDef::Transfer(CPersistContext& context)
{
    context.Transfer(GenerationDistance);
    context.Transfer(ParticleEmitter);
}
