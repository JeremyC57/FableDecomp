// Naming (NF491 sr491): self ?SetHeroOpinionEnemy@CTCCreatureOpinionOfHero@@QAEXD@Z -> ?SetHeroOpinionEnemy@CTCCreatureOpinionOfHero@@QAEX_N@Z (int p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
class CTCCreatureOpinionOfHero { public:
    char pad[0x33c];
    int m_opinionValue;   // +0x33c
    char pad2[0x342 - 0x33c - 4];
    char m_isEnemy;       // +0x342

    void SetHeroOpinionEnemy(bool bEnemy);
};

void CTCCreatureOpinionOfHero::SetHeroOpinionEnemy(bool bEnemy)
{
    this->m_isEnemy = bEnemy;
    this->m_opinionValue = bEnemy ? 3 : 18;
}