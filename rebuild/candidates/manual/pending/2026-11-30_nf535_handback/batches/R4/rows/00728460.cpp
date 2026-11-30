// Retail 0x00728460. Stores the incoming interface pointer at +0x18 and then
// Leaf: ?SetAppearanceSeed@CTCRandomAppearanceMorph@@QAEXK@Z
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up AddToInterface (in no PDB name set) to its own
//   class's PDB name ?SetAppearanceSeed@CTCRandomAppearanceMorph@@QAEXK@Z (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x008A0200; the +0x18 word is the seed (row-local member respelled, same size).
// re-runs CTCRandomAppearanceMorph::UpdateMorphSet (0x007280C0).
class CTCRandomAppearanceMorph { public:
    char m_leading[0x18];
    unsigned long AppearanceSeed;
    private: void UpdateMorphSet(); public:
    void SetAppearanceSeed(unsigned long seed);
};

void CTCRandomAppearanceMorph::SetAppearanceSeed(unsigned long seed) {
    AppearanceSeed = seed;
    UpdateMorphSet();
}