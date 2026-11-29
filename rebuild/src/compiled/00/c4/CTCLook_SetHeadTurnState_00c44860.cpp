class C2DAudioObject { public:
    char pad0[0x14];
    unsigned long flags;   // +0x14
    char pad1[0x100 - 0x18];
    long direct;           // +0x100
    void SetDirect(long state);
};

void C2DAudioObject::SetDirect(long state)
{
    if (this->direct != state) {
        this->direct = state;
        this->flags |= 0x2000;
    }
}
// Naming (NF493, 2026-11-29): self ?SetHeadTurnState@CTCLook@@QAEXJ@Z (0x007517B0's name, NF492: this is a libpk / CODA function) -> ?SetDirect@C2DAudioObject@@QAEXJ@Z, best guess under the vendor rule (one-source:caller-binding): the table binds it here from the landed caller 0x00C4EA30; C2DAudioObject is the class of the next libpk rows 0x00C448D0 InitSpeakerMaps / 0x00C449C0 Open (descriptive_names.tsv). Body: store the level and raise flag 0x2000 when it changes.
