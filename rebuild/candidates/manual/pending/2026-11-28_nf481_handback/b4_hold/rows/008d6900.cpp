// CModeChargeForcePush::OnActivate  @ 008d6900
// Leaf: OnActivate
// __fastcall void OnActivate(CModeChargeForcePush* this)

class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
struct CMember {
    char pad[0x10];
    unsigned char flag;                    // +0x10
};

struct CModeChargeForcePush {
    void*    base;        // +0x00
    CMember* member;      // +0x04
};

// external target
// Naming (NF481 gen): 0x00861D00 ?OnDeactivate@CModeStandBase@@UAEXXZ (was ?CMode_Base_OnActivate@@YIXPAX@Z, MEMBER)
class CModeStandBase { public: virtual void OnDeactivate(void); };  /* NF481: PDB declaration (bodiless, r3) */      // 0x861d00

void __fastcall CModeChargeForcePush_OnActivate(CModeChargeForcePush* self)
{
    CMember* m;
    reinterpret_cast<CModeStandBase*>(self)->OnDeactivate();
    m = self->member;
    if (m->flag == 1)
        ((CThingAICreature*)m)->SuspendAI(0, 0);
}