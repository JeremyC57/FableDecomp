# 0x0045951B slot order (HP29 hold) -- verdict: the pair is a row-local-model artifact, NOT a respell. 0x0045951B is the deleting destructor.

Pair (HP28 SLOT_PDB_CLASSES line 111): `?Transfer@CThingPhysicalSwitchDef@@UAEXAAVCPersistContext@@@Z` at `??_7CThingPhysicalSwitchDef@@6B@#0`,
witness 0x00454F7C, target 0x0045951B, self `?CThingPhysicalSwitchDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z` (self_symbols, RELOCATION_MATCH).

1. Retail vftable (rebuild/manifest/rtti-vtables-full.tsv, vtable 0x0123339C, col 0, TD .?AVCThingPhysicalSwitchDef@@, 25 slots):
   slot 0 = 0x0045951B (n_slots_of_func 1), slot 18 = 0x00454FC3, slot 19 = 0x00464531, slot 20 = 0x00454FBD.
   - slot 19 0x00464531 = landed `?Copy@CThingPhysicalSwitchDef@@UAEXPBVCDefClassBase@@@Z` (self_symbols MATCH);
   - slot 20 0x00454FBD = landed `?GetSizeofClass@CThingPhysicalSwitchDef@@UAEKXZ` (self_symbols MATCH);
   - slot 18 0x00454FC3 = CThingPhysicalSwitchDef::Transfer (auto-re-candidates line 719; its callees in reloc_bindings / reloc_audit are the
     Transfer body: CThingBaseDef::Transfer 0x00676BE0, CPersistContext::Transfer<EPSwitchTriggerType> 0x00455008);
   - slot 0 is the deleting destructor in every CDefClassBase-derived vftable (cf. CCarrySlotDef / CThingBaseDef slot 0 = ??_E rows).
2. 0x0045951B's own table line: `?CThingPhysicalSwitchDef_Destruct@@YIXPAX@Z -> 0x00454B4C` (witness 0x0045951B); 0x00454B4C is FableWin
   `??1CThingBaseDef@@UAE@XZ` (NAME_FIXES_QUEUE nf355: "7 retail ??_G rows call it"). So 0x0045951B = scalar deleting dtor calling the implicit
   ~CThingPhysicalSwitchDef (= ~CThingBaseDef body, the derived members are trivially destructible).
3. The witness 0x00454F7C (CThingPhysicalSwitchDef ctor) uses a ROW-LOCAL model: `class CThingBaseDef { CThingBaseDef(); virtual void
   Transfer(CPersistContext&); unsigned char _body[0x70-4]; }` and `CThingPhysicalSwitchDef : CThingBaseDef { ... virtual void Transfer(...); }`.
   With Transfer the only virtual, VC7.1 puts it at slot 0 of the emitted `??_7CThingPhysicalSwitchDef@@6B@`; the slot reader maps slot 0 to
   retail slot 0 = 0x0045951B. The row's own comment says "slots 18/20 are the landed Transfer 0x00454FC3 and GetSizeofClass 0x00454FBD".
4. Names (PDB sets): FableWin `??_GCThingPhysicalSwitchDef@@UAEPAXI@Z` (0x0191D922) and `??1CThingPhysicalSwitchDef@@UAE@XZ`; Ego_d carved
   `??_ECThingPhysicalSwitchDef@@UAEPAXI@Z`; FableWin/Ego_r `?Transfer@CThingPhysicalSwitchDef@@UAEXAAVCPersistContext@@@Z` belongs to 0x00454FC3.

Verdict:
- Do NOT respell 0x0045951B to Transfer. Its PDB self is `??_GCThingPhysicalSwitchDef@@UAEPAXI@Z` (one PDB, FableWin: used as proven), slot
  spelling `??_ECThingPhysicalSwitchDef@@UAEPAXI@Z` (Ego_d). That is a deleting-dtor row for the header lane's *Def queue (item 4 form,
  HP29's 0x004A9710 emission form if the header gives the implicit virtual dtor; HEADER_LANE_SCREEN has the ??_E line for this class only if
  HP28 listed it -- it did not: the class's slot-0 pair was this false Transfer pair).
- The real defect is the witness 0x00454F7C's row-local model (slot order): port_onto_header (engine/CThingPhysicalSwitchDef.h on the retail
  CThingBaseDef, R520-2) so its `??_7` slot 0 becomes the deleting dtor and slot 18 Transfer. Until then the slot-0 pair it witnesses is
  false and must not be derived into reloc_bindings (no table line names it today: grep).
