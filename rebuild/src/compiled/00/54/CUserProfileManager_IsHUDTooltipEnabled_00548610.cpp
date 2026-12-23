// Leaf: ?IsHUDTooltipEnabled@CUserProfileManager@@QBE_NXZ
// Naming (N3 S1_SIG2): one PDB (FableWin) ?IsHUDTooltipEnabled@CUserProfileManager@@QBE_NXZ: a const bool getter over bool members.
class CUserProfileManager { public: char pad[0xc]; unsigned char UseNewProfileValues; char pad_lo[25-0xd]; bool blo; char pad_hi[217-(25+1)]; bool HUDTooltipEnabledNewProfile; bool IsHUDTooltipEnabled() const; };
inline bool CUserProfileManager::IsHUDTooltipEnabled() const { if(this->UseNewProfileValues) return this->HUDTooltipEnabledNewProfile; return this->blo; }

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef bool (CUserProfileManager::*FunctionPtr)() const;
FunctionPtr AddressOfFunction() { return &CUserProfileManager::IsHUDTooltipEnabled; }
}
