// Address-of-member accessor (`lea`) at this+0xc. __fastcall this=ecx.
// Leaf: ?GetIndexSlot@CSoundEvent@@UAEPAJXZ
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
#pragma pack(push,1)
struct CSoundEvent {
    char pad[0xc - 4];                     // the vptr is +0x00
    long Index;                            // +0x0c
    virtual long* GetIndexSlot();          // vftable slot 0 of 0x012B3674
};
#pragma pack(pop)
long* CSoundEvent::GetIndexSlot() { return &this->Index; }