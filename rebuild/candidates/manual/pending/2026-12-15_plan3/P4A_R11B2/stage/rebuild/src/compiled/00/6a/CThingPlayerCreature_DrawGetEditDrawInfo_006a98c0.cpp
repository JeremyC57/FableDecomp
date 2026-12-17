// CThingPlayerCreature::DrawGetEditDrawInfo(float time, CEditEngineDrawInfo* info) const -- constant-return override: the player creature has no
// editor draw info (returns false). Retail 0x006A98C0, 5 bytes (`xor al, al; ret 8`).
// Leaf: ?DrawGetEditDrawInfo@CThingPlayerCreature@@UBE_NMPAVCEditEngineDrawInfo@@@Z
// P4A_R11B2: the virtual const override at vftable 0x012457FC slot 25 (CThingPlayerCreature) (Ego_r + FableWin: virtual public; anchor the base body
// 0x006A4E90 ?DrawGetEditDrawInfo@CThingPhysical@@UBE_NMPAVCEditEngineDrawInfo@@@Z); was the stand-in ?DrawGetEditDrawInfo@CThingPlayerCreature@@QAE_NHH@Z.
class CEditEngineDrawInfo;
class CThingPlayerCreature { public: virtual bool DrawGetEditDrawInfo(float time, CEditEngineDrawInfo* info) const; };
bool CThingPlayerCreature::DrawGetEditDrawInfo(float, CEditEngineDrawInfo*) const { return false; }
