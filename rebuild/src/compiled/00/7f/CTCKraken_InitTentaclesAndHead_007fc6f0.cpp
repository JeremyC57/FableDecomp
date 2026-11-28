// Byte-exact reconstruction of CTCKraken::InitTentaclesAndHead @ 0x007fc6f0
// Leaf: InitTentaclesAndHead

struct ListNode {
    ListNode* next;
};

// Naming (NF481 gen): 0x007FC210 ?CreateTentacles@CTCKraken@@AAEXXZ (was ?Kraken_sub_7fc210@@YIXPAVCTCKraken@@@Z, MEMBER)
class CTCKraken {
public:
    void EndHeadEffects();   // 0x007FB150 (Ego_r.pdb ?EndHeadEffects@CTCKraken@@QAEXXZ)
private: public:
    char pad[0x44];
    ListNode* list; // +0x44

public:
    void RaiseSunkenTentacles();   // 0x007FB610
friend void __fastcall InitTentaclesAndHead(CTCKraken* self); private: void CreateTentacles(void);  /* NF481: PDB member added to the row's model */ };

// callees (thiscall members modeled as __fastcall free fns)


void __fastcall InitTentaclesAndHead(CTCKraken* self)
{
    ListNode* n = self->list;
    if (n->next == n) {
        reinterpret_cast<CTCKraken*>(self)->CreateTentacles();
    }
    ((CTCKraken*)(self))->RaiseSunkenTentacles();
    ((CTCKraken*)self)->EndHeadEffects();
}