struct Pair; struct Alloc;
// Naming (NF481 gen): 0x008688F0 ?IsExplosionStrike@CHitParameters@@QBE_NXZ (was ?cons_helper_008688f0@@YIXPAX@Z, MEMBER)
class CHitParameters { public: bool IsExplosionStrike(void) const; };  /* NF481: PDB declaration (bodiless, r3) */
void __fastcall Cons_val(Alloc* self, Pair* dst, char* val){ (void)self; (void)dst; reinterpret_cast<const CHitParameters*>(*reinterpret_cast<void**>(val + 8))->IsExplosionStrike(); }