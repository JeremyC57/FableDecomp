// CUserProfileManager::IsCameraPCBowYZInverted() const -- the new-profile flag when UseNewProfileValues is set, else the old-profile one
// Leaf: ?IsCameraPCBowYZInverted@CUserProfileManager@@QBE_NXZ
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ?IsCameraPCBowYZInverted@CUserProfileManager@@QAEDXZ (char, non-const) respelled to Ego_r.pdb /
//   FableWin.pdb ?IsCameraPCBowYZInverted@CUserProfileManager@@QBE_NXZ (bool, const; the spelling the table binds here, witness 0x00548B50). engine/CUserProfileManager.h
//   declares it (line 41, inline) with that mangling. The three flags take their Ego_r type bool (NF535-5; same size and offset), so the
//   byte loads stay plain `mov al` reads.
class CUserProfileManager { public: char pad[0xc]; bool UseNewProfileValues; char pad_lo[20-0xd]; bool blo; char pad_hi[212-(20+1)]; bool CameraPCBowYZInvertedNewProfile; bool IsCameraPCBowYZInverted() const; };
bool CUserProfileManager::IsCameraPCBowYZInverted() const { if(this->UseNewProfileValues) return this->CameraPCBowYZInvertedNewProfile; return this->blo; }