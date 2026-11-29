// Naming (NF485 hand): 0x0085EF70 ?IsCarryingTooHeavyWeapon@NCreatureMode@@YI_NABVCThing@@@Z (was ?ewu_probe@@YIEPAUSub@@@Z, FREE)
struct Sub; class CThing; namespace NCreatureMode { bool __fastcall IsCarryingTooHeavyWeapon(CThing const &); }  // NF485: PDB declaration (r3)
struct S { char pad[4]; Sub* f4; };
bool __fastcall EditWorldUpdate(S* self){ return NCreatureMode::IsCarryingTooHeavyWeapon(*reinterpret_cast<const CThing*>(self->f4)) ? false : true; }