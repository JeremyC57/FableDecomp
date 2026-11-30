// CUserProfileManager::IsGuildMasterEnabled() const -- the new-profile flag when UseNewProfileValues is set, else the old-profile one
// Leaf: ?IsGuildMasterEnabled@CUserProfileManager@@QBE_NXZ
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ?IsGuildMasterEnabled@CUserProfileManager@@QAEDXZ (char, non-const) respelled to Ego_r.pdb /
//   FableWin.pdb ?IsGuildMasterEnabled@CUserProfileManager@@QBE_NXZ (bool, const; the spelling the table binds here, witness 0x00548B50). engine/CUserProfileManager.h
//   does not declare it. The three flags take their Ego_r type bool (NF535-5; same size and offset), so the
//   byte loads stay plain `mov al` reads.
class CUserProfileManager { public: char pad[0xc]; bool UseNewProfileValues; char pad_lo[24-0xd]; bool blo; char pad_hi[216-(24+1)]; bool GuildMasterEnabledNewProfile; bool IsGuildMasterEnabled() const; };
bool CUserProfileManager::IsGuildMasterEnabled() const { if(this->UseNewProfileValues) return this->GuildMasterEnabledNewProfile; return this->blo; }