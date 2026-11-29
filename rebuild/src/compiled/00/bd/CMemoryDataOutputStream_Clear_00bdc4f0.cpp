// Naming (NF485 hand): 0x00BDC450 ?Clear@CEngineLandscapeMap@@QAEXXZ (was ?cl_h_00bdc4f0@@YIXPAUS@@@Z, MEMBER: one-argument __fastcall = thiscall)
struct S; class CEngineLandscapeMap { public: void Clear(void); };  // NF485: PDB declaration (bodiless, r3)
struct S { char pad[32]; int fo; void M(); };
void S::M(){ reinterpret_cast<CEngineLandscapeMap*>(this)->Clear(); this->fo = 0; }