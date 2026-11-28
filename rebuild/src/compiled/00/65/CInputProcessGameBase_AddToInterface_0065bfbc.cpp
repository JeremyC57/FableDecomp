struct IF { char pad[0x98]; int f98; };
// Naming (NF481 gen): 0x0065A852 ?SetEnemyToHeroStatus@CTCVillage@@AAEXXZ (was ?h_0065bfbc@@YIXPAUIF@@@Z, MEMBER)
class CTCVillage { friend void __fastcall fn_0065bfbc(IF* self, int _edx, int arg); private: void SetEnemyToHeroStatus(void); };  /* NF481: PDB declaration (bodiless, r3) */
void __fastcall fn_0065bfbc(IF* self, int _edx, int arg){ self->f98 = arg; reinterpret_cast<CTCVillage*>(self)->SetEnemyToHeroStatus(); }