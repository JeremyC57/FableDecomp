// Leaf: ?IsCameraYZInverted@CUserProfileManager@@QBE_NXZ
// Naming (N3 S1_SIG2): one PDB (FableWin) ?IsCameraYZInverted@CUserProfileManager@@QBE_NXZ: a const bool getter over bool members.
class CUserProfileManager { public: char pad[0xc]; unsigned char UseNewProfileValues; char pad_lo[16-0xd]; bool blo; char pad_hi[208-(16+1)]; bool CameraYZInvertedNewProfile; bool IsCameraYZInverted() const; };
inline bool CUserProfileManager::IsCameraYZInverted() const { if(this->UseNewProfileValues) return this->CameraYZInvertedNewProfile; return this->blo; }

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef bool (CUserProfileManager::*FunctionPtr)() const;
FunctionPtr AddressOfFunction() { return &CUserProfileManager::IsCameraYZInverted; }
}
