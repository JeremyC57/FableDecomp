// CTCInventoryExperience::ResetExperienceSpendValues() -- undo all pending spending: currentSpend = initialSpend everywhere
// Retail 0x0056F03D, 83 bytes. Three counted loops over the ExperienceSpendInfo vectors
// ({currentSpend, initialSpend, levelUpSpend}, 12 bytes): the 4 pools (ExperienceSpendValuesPool,
// retail +0x1E0), the 10 stats (ExperienceSpendValuesStats, +0x1EC) and abilities 1..19
// (ExperienceSpendValuesAbility, +0x1F8 -- entry 0 is skipped: the loop starts at `push 0Ch ; pop edx`),
// then ExperienceSpendMagnitude (+0x204) = 0 (`and dword ptr [ecx+204h],0`, /Os).
// The vector start is re-read every iteration (the element store may alias it) and the index is
// strength-reduced to a byte offset (`add edx,0Ch ; cmp edx,30h`).
// Retail offsets: the PDB header has these at +0x224/+0x234/+0x244/+0x254 (16-byte vectors there,
// 12-byte STLport vectors in retail), so a local retail-offset model is used.
// Leaf: ?ResetExperienceSpendValues@CTCInventoryExperience@@QAEXXZ
// Host of the thin rows 0x0056F497 ProcessInventoryInputLeft, 0x0056F4A1 ProcessInventoryInputRight and 0x0056F4B0 ProcessButtonYReleased
//   (`call 0x0056F03D ; jmp <base handler>`, 10 bytes each): retail does not reload ecx after the call, because VC7.1 has seen that this body
//   leaves ecx alone. That holds only for a plain member of the same .cpp file, so the four functions stand in one source.
// Local model: no engine header for CTCInventoryExperience / CTCInventoryBase; retail offsets as landed 0x0056F03D.
namespace NInventory {

class CTCInventoryBase {
public:
    virtual ~CTCInventoryBase();
    virtual void _v01();
    virtual void _v02();
    virtual void _v03();
    virtual void _v04();
    virtual void _v05();
    virtual void _v06();
    virtual void _v07();
    virtual void _v08();
    virtual void _v09();
    virtual void _v10();
    virtual void _v11();
    virtual void _v12();
    virtual void _v13();
    virtual void _v14();
    virtual void _v15();
    virtual void _v16();
    virtual void _v17();
    virtual void _v18();
    virtual void _v19();
    virtual void _v20();
    virtual void _v21();
    virtual void _v22();
    virtual void _v23();
    virtual void _v24();
    virtual void _v25();
    virtual void _v26();
    virtual void _v27();
    virtual void OnSelectedCategoryChanged();              // slot 28 (+0x70)
    virtual void OnHighlightedItemChanged();               // slot 29 (+0x74)
    virtual void _v30();
    virtual void _v31();
    virtual void _v32();
    virtual void _v33();
    virtual void _v34();
    virtual void _v35();
    virtual void _v36();
    virtual void _v37();
    virtual void ProcessInventoryInputUp();                // slot 38 (+0x98)
    virtual void ProcessInventoryInputDown();              // slot 39 (+0x9c)
    virtual void ProcessInventoryInputLeft();              // slot 40 (+0xa0)
    virtual void ProcessInventoryInputRight();             // slot 41 (+0xa4)
    virtual void _v42();
    virtual void _v43();
    virtual void _v44();
    virtual void _v45();
    virtual void _v46();
    virtual void _v47();
    virtual void _v48();
    virtual void _v49();
    virtual void _v50();
    virtual void _v51();
    virtual void _v52();
    virtual void _v53();
    virtual void _v54();
    virtual void _v55();
    virtual void _v56();
    virtual void _v57();
    virtual void _v58();
    virtual void _v59();
    virtual void _v60();
    virtual void ProcessButtonYReleased();                 // slot 61 (+0xf4)
};

} // namespace NInventory

struct ExperienceSpendInfo {
    long currentSpend;      // +0x0
    long initialSpend;      // +0x4
    long levelUpSpend;      // +0x8
};

struct SSpendInfoVector {
    ExperienceSpendInfo* _M_start;
    ExperienceSpendInfo* _M_finish;
    ExperienceSpendInfo* _M_end_of_storage;
};

class CTCInventoryExperience : public NInventory::CTCInventoryBase {   // RTTI .?AVCTCInventoryExperience@@, vtable 0x0124F11C
public:
    unsigned char _pad_004[0x1E0 - 4];
    SSpendInfoVector ExperienceSpendValuesPool;     // +0x1E0
    SSpendInfoVector ExperienceSpendValuesStats;    // +0x1EC
    SSpendInfoVector ExperienceSpendValuesAbility;  // +0x1F8
    long ExperienceSpendMagnitude;                  // +0x204
    void ResetExperienceSpendValues();              // 0x0056F03D (Ego_r.pdb QAEXXZ, 83 bytes in both builds)
    virtual void ProcessInventoryInputLeft();         // slot 40 (0056f497)
    virtual void ProcessInventoryInputRight();        // slot 41 (0056f4a1)
    virtual void ProcessButtonYReleased();            // slot 61 (0056f4b0)
};

#pragma optimize("s", on)
void CTCInventoryExperience::ResetExperienceSpendValues()
{
    long i;
    for (i = 0; i < 4; ++i)
        ExperienceSpendValuesPool._M_start[i].currentSpend = ExperienceSpendValuesPool._M_start[i].initialSpend;
    for (i = 0; i < 10; ++i)
        ExperienceSpendValuesStats._M_start[i].currentSpend = ExperienceSpendValuesStats._M_start[i].initialSpend;
    for (i = 1; i < 20; ++i)
        ExperienceSpendValuesAbility._M_start[i].currentSpend = ExperienceSpendValuesAbility._M_start[i].initialSpend;
    ExperienceSpendMagnitude = 0;
}

void CTCInventoryExperience::ProcessInventoryInputLeft()    // 0x0056F497
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessInventoryInputLeft();          // 0x005BC638
}

void CTCInventoryExperience::ProcessInventoryInputRight()   // 0x0056F4A1
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessInventoryInputRight();         // 0x005BC649
}

void CTCInventoryExperience::ProcessButtonYReleased()       // 0x0056F4B0
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessButtonYReleased();             // 0x005BC692
}
