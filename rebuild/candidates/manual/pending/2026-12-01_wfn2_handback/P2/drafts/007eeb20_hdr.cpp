// WN2B probe (header lane evidence): CTCSmashableBarrier::Smash over engine/CTCSmashableBase.h (the 0x004DB040 prelude).
// Leaf: ?Smash@CTCSmashableBarrier@@MAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CTCSmashableBase.h"
#include "engine/C3DVector.h"
class CSmashableDef { public:
    virtual void v00();
    unsigned char _pad04[0x2c - 0x04];
    long          SmashParticleEmitter;                  // +0x2c
};
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880
};
class CTCSmashableBarrier : public CTCSmashableBase
{
protected:
    virtual void Smash();
};
void CTCSmashableBarrier::Smash()
{
    CTCSmashableBase::Smash();
    if (Definition->SmashParticleEmitter)
        CTCDParticleEmitter::Create(Definition->SmashParticleEmitter, ParentThing->GetPos(), false);
}
