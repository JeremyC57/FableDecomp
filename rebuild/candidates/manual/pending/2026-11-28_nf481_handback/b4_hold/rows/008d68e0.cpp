// CModeSummonerSummon::OnActivate  @ 008d68e0
// __fastcall void OnActivate(CModeSummonerSummon* this)

class CThingAICreature { public:
    char pad0[0x10];
    unsigned char flag;   // +0x10
public:
    void SuspendAI(bool, void*);   // 0x00833A10
};

// base-class OnActivate (direct thiscall member call @ 0x8621a0)
// Naming (NF481 gen): 0x008621A0 ?OnActivate@CModeStandBase@@UAEXXZ (was ?BaseMode_OnActivate@@YIXPAX@Z, MEMBER)
class CModeStandBase { public: virtual void OnActivate(void); };  /* NF481: PDB declaration (bodiless, r3) */

struct CModeSummonerSummon {
    void* vtbl;          // +0x00
    CThingAICreature* state;   // +0x04
    void OnActivate();
};

void CModeSummonerSummon::OnActivate()
{
    reinterpret_cast<CModeStandBase*>(this)->OnActivate();
    CThingAICreature* s = this->state;
    if (s->flag == 1)
        s->SuspendAI(1, 0);
}