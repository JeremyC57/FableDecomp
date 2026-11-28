// CModeDragonRearUp::OnDeactivate  @ 008d6a10

struct CModeDragonRearUp;

class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
struct SomeState {
    char pad[0x10];
    unsigned char flag;   // +0x10
};

struct CModeDragonRearUp {
    void* vfptr;          // +0
    SomeState* state;     // +4
    void OnDeactivate();
};

// base-class deactivate, tail-called (thiscall) -- 0x861d00
// Naming (NF481 gen): 0x00861D00 ?OnDeactivate@CModeStandBase@@UAEXXZ (was ?DragonRearUpBase_861d00@@YIXPAUCModeDragonRearUp@@@Z, MEMBER)
class CModeStandBase { public: virtual void OnDeactivate(void); };  /* NF481: PDB declaration (bodiless, r3) */

void CModeDragonRearUp::OnDeactivate()
{
    SomeState* s = this->state;
    if (s->flag == 1)
        ((CThingAICreature*)s)->SuspendAI(0, this);
    reinterpret_cast<CModeStandBase*>(this)->OnDeactivate();
}