// CUserProfileManager::IsCameraXYInverted() const -- the new-profile flag when UseNewProfileValues is set, else the old-profile one
// Leaf: ?IsCameraXYInverted@CUserProfileManager@@QBE_NXZ
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ?IsCameraXYInverted@CUserProfileManager@@QAEDXZ (char, non-const) respelled to Ego_r.pdb /
//   FableWin.pdb ?IsCameraXYInverted@CUserProfileManager@@QBE_NXZ (bool, const; the spelling the table binds here, witness 0x00548B50). engine/CUserProfileManager.h
//   declares it (line 38, inline) with that mangling. The three flags take their Ego_r type bool (NF535-5; same size and offset), so the
//   byte loads stay plain `mov al` reads.
//   The landed 0x0087BD70 emits this name from the header's inline body as a pick-any copy that reads EQ here (18 B, pk --addrs), so
//   the self is pick-any too (NF535-1 form: row-carried `inline` + an anonymous-namespace inline_depth(0) use), one symbol at link.
class CUserProfileManager { public: char pad[0xc]; bool UseNewProfileValues; char pad_lo[15-0xd]; bool blo; char pad_hi[207-(15+1)]; bool CameraXYInvertedNewProfile; bool IsCameraXYInverted() const; };
inline bool CUserProfileManager::IsCameraXYInverted() const { if(this->UseNewProfileValues) return this->CameraXYInvertedNewProfile; return this->blo; }

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the inline member, compiled with inline expansion off, so this object
//   emits ?IsCameraXYInverted@CUserProfileManager@@QBE_NXZ as a pick-any COMDAT (the NF535-1 form). Internal to this TU.
#pragma inline_depth(0)
bool UseIsCameraXYInverted(const CUserProfileManager& profile)
{
    return profile.IsCameraXYInverted();
}
#pragma inline_depth()
}
