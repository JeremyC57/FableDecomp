# CX1_GFSER_1: four GFSerialiseVectorBinaryOut<T> instances (EWeaponClass, EActionRegisteredType, CDefIndex, CDefString) define their template names instead of one shared stand-in, and their callers bind them

CX1 link-first hand kit (group 1, collisions: one stand-in shared by eight rows (coordinator ruling (b): shared template body in engine/CPersistContext.h)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_GFSER_1.tsv`, `logs/edits.patch`). Built at c5dd902b59. Gated at c5dd902b59: `KIT_CX1_GFSER_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00463F6A `??$GFSerialiseVectorBinaryOut@W4EWeaponClass@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EWeaponClass@@V?$allocator@W4EWeaponClass@@@std@@@std@@@Z` (was `?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z`), 0x0046CAC2 `??$GFSerialiseVectorBinaryOut@W4EActionRegisteredType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EActionRegisteredType@@V?$allocator@W4EActionRegisteredType@@@std@@@std@@@Z` (was `?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z`), 0x004E89C5 `??$GFSerialiseVectorBinaryOut@VCDefIndex@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z` (was `?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z`), 0x004E95F5 `??$GFSerialiseVectorBinaryOut@VCDefString@@@@YIXAAVCDataOutputStream@@ABV?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@@Z` (was `?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z`).

**Headers.** Two guarded add-only opt-ins: engine/CPersistContext.h FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY (the shared body of the global template GFSerialiseVectorBinaryOut<T>, by reference and by const reference, as the landed 0x005665B0 writes it; coordinator ruling (b)) and engine/CDefIndex.h FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR (the inline default constructor storing 0, citing the default element store `mov [ebp-8],esi` (esi = 0) of GFSerialiseVectorBinaryIn<CDefIndex> 0x004E89F7; FableWin.pdb names ??0CDefIndex@@QAE@XZ, Ego_r.pdb has no out-of-line copy). Default layout and every other includer unchanged.

**Binders (4, respelt in the kit).** The callers 0x00463F3C, 0x0046CA94, 0x004E8997 (CPersistContext::TransferBinary instances) and 0x004E959D (CPersistTraits<CObjectAugmentationParticleSet>::TransferBinaryOut) call the template instance through an explicit specialisation declaration without a body, so each object only references the retail copy (no COMDAT copy gained). VC7.1 adds an /alternatename for these, so their own leaves are proven by LEAFEQ.
**0x005665B0.** The landed instance with this body stays as it is (not in the kit).
**Left (1, ruled).** 0x0074DE50 (CPersistContext::Transfer<CDefIndex> over a row-local vector<T> stand-in) still calls the old spelling `?GFSerialiseVectorBinaryOut@@YIXPAVCDataOutputStream@@AAU?$vector@VCDefIndex@@@@@Z`: binding the std::vector instance needs that row ported onto the shared STLport vector (its own self, its clear callee 0x0074D5D0 and its TransferableVector vtable). Coordinator ruling (b): LEFT.tsv line `binder respell left for a follow-up kit`, MOVES_ADD 0x004E89C5 split_unknown -> split_fixable; picked up by the (b) follow-up kit.
**Names.** FableWin.pdb names each instance (one PDB, used as proven; no descriptive_names line).

**Link items renamed (1).** 0x004E89C5 (renamed; its binder 0x0074DE50 keeps the old spelling for the ruled follow-up kit, so the address moves to split_fixable, not cleared)

**Link items cleared (3).** 0x00463F6A, 0x0046CAC2 and 0x004E95F5 (all were ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z): each row now defines its own instance spelling and every binder calls it, so the shared stand-in collision is gone for them.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00463f6a split_unknown -> agree_pdb; 0046cac2 split_unknown -> agree_pdb; 004e95f5 split_unknown -> agree_pdb; 004e89c5 split_unknown -> split_fixable.

**Left.** 1 line (LEFT.tsv): owner 0x0074DE50, target 0x004E89C5 (binder respell left for a follow-up kit (CPersistContext::Transfer<CDefIndex> over a row-local vector<T> stand-in: binding the std::vector instance needs the ro).

## Landing
- Queue subject: `land: four GFSerialiseVectorBinaryOut<T> instances (EWeaponClass, EActionRegisteredType, CDefIndex, CDefString) define their template names instead of one shared stand-in, and their callers bind them, 59 rows, 4 tracker moves (CX1 kit CX1_GFSER_1)`
- Body: `Four instances of the global template GFSerialiseVectorBinaryOut<T> (EWeaponClass, EActionRegisteredType, CDefIndex, CDefString; FableWin.pdb names) now define their template names from the shared body in engine/CPersistContext.h instead of one stand-in eight rows defined, and their four callers bind the instances; 0x0074DE50 is left for the ruled follow-up kit. Built at c5dd902b59: 4 moves expected (split_unknown -> agree_pdb, split_unknown -> split_fixable).`
