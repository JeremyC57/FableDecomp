// CTCKraken::InitTentaclesAndHead @ 0x007fc710
// Leaf: ?CTCKraken_InitTentaclesAndHead@@YIXPAVCTCKraken@@@Z
struct ListNode { ListNode* next; };
// Naming (NF481 gen): 0x007FC210 ?CreateTentacles@CTCKraken@@AAEXXZ (was ?CTCKraken_ClearTentacles@@YIXPAVCTCKraken@@@Z, MEMBER)
class CTCKraken {
public:
    void EndHeadEffects();   // 0x007FB150 (Ego_r.pdb ?EndHeadEffects@CTCKraken@@QAEXXZ)
private: public:
    char pad[0x44];
    ListNode* list; // +0x44

public:
    void RaiseSunkenTentacles();   // 0x007FB610
friend void __fastcall CTCKraken_InitTentaclesAndHead(CTCKraken* self); private: void CreateTentacles(void);  /* NF481: PDB member added to the row's model */ };

   // 0x7fc210

void __fastcall CTCKraken_InitTentaclesAndHead(CTCKraken* self)
{
    ListNode* head = self->list;
    if (head->next == (ListNode*)head)
        reinterpret_cast<CTCKraken*>(self)->CreateTentacles();
    ((CTCKraken*)(self))->RaiseSunkenTentacles();
    ((CTCKraken*)self)->EndHeadEffects();
}