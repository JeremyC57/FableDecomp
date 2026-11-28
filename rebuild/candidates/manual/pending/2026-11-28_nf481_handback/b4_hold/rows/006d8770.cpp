// CTCElectrocutedEffect::OnInitialActivate @ 006d8770
// Leaf: OnInitialActivate
class CTCElectrocutedEffect { public:
    char pad[0x30];
    int f30; // +0x30
};

// helper called with arg 0; no stack cleanup at call site => stdcall
extern void __stdcall helper_6d7f20(int a);
// base tail method (this)
// Naming (NF481 gen): 0x006D7E70 ?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ (was ?base_6d7e70@@YIXPAVCTCElectrocutedEffect@@@Z, MEMBER)
class CTCHeroExperience { friend void __fastcall CTCElectrocutedEffect_OnInitialActivate(CTCElectrocutedEffect* self); private: void OnComboMultiplierDecrease(void); };  /* NF481: PDB declaration (bodiless, r3) */

void __fastcall CTCElectrocutedEffect_OnInitialActivate(CTCElectrocutedEffect* self)
{
    self->f30 = 0;
    helper_6d7f20(0);
    reinterpret_cast<CTCHeroExperience*>(self)->OnComboMultiplierDecrease();
}