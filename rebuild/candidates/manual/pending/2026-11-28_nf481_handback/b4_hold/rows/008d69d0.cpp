// CModeDragonRearUp::OnActivate  @ 008d69d0
// void __fastcall OnActivate(CModeDragonRearUp* this)

struct CModeDragonRearUp;

class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
struct CSomeState {
    char pad[0x10];
    unsigned char flag;   // +0x10
};

// base OnActivate: thiscall on this (ecx). Declared extern -> real call.
// Naming (NF481 gen): 0x00861D00 ?OnDeactivate@CModeStandBase@@UAEXXZ (was ?DragonRear_BaseActivate@@YIXPAUCModeDragonRearUp@@@Z, MEMBER)
class CModeStandBase { public: virtual void OnDeactivate(void); };  /* NF481: PDB declaration (bodiless, r3) */

struct CModeDragonRearUp {
    void* vtbl;           // +0x00
    CSomeState* state;    // +0x04
    void OnActivate();
};

void CModeDragonRearUp::OnActivate() {
    reinterpret_cast<CModeStandBase*>(this)->OnDeactivate();
    CSomeState* s = this->state;
    if (s->flag == 1) {
        ((CThingAICreature*)s)->SuspendAI(0, this);
    }
}