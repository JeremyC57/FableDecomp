// public: bool __thiscall CTCCreatureGenerator::AreAllCreaturesAlive(void) const
// Leaf: ?AreAllCreaturesAlive@CTCCreatureGenerator@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00749DC0.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CTCCreatureGenerator { public: bool AreAllCreaturesAlive() const; };  // PDB declaration (bodiless)
bool CTCCreatureGenerator::AreAllCreaturesAlive() const
{
    return false;
}
