// CTCInventoryQuests::ProcessButtonBReleased @ 0061b5f0
// void __fastcall (modelled __fastcall self in ecx)

// Naming (NF481 gen): 0x0061AC60 ?DeactivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ (was ?CTCInventoryQuests_HelperA@@YIXPAVCTCInventoryQuests@@@Z, MEMBER)
class CTCInventoryQuests { public:
    char pad[0x157];
    unsigned char m_flag;   // +0x157
public: void DeactivateSelectedTestQuest(void);  /* NF481: PDB member added to the row's model */ };

// helper A @ 0x61ac60 (non-virtual member call on this)

// helper B @ 0x5bc66f (tail-called member on this)
void __fastcall CTCInventoryQuests_HelperB(CTCInventoryQuests* quests);

void __fastcall CTCInventoryQuests_ProcessButtonBReleased(CTCInventoryQuests* quests)
{
    if (quests->m_flag)
        reinterpret_cast<CTCInventoryQuests*>(quests)->DeactivateSelectedTestQuest();
    CTCInventoryQuests_HelperB(quests);
}