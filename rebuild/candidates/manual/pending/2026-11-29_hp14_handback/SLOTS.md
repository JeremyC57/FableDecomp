# HP14 slot lists

## CTCPhysicsBase (F506-2), engine/CTCPhysicsBase.h flat branch, FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS
- Retail vftable 0x0125D2C4, 97 slots (rtti-vtables-full.tsv); base CTCBase vftable 0x0125BE0C (28 slots: CTCBase.h's retail branch
  0-27; the full list's slot 28 for CTCBase, 0x00646E45, is the string "End" after the table per CTCBase.h's own note, so CTCPhysicsBase's
  slot 28 GetOffsetVector is its first new slot).
- Base first (RHP9-6): the opt-in derives the flat class from the polymorphic retail CTCBase (FABLE_RETAIL_CTCBASE, defined by the
  includer; RHP10-1: the _VIRTUALS macro defines no cross-header macro and #errors without it), then the class's own 80 declarations
  (11 CTCBase overrides + 69 new, slots 28-96), copied verbatim from the header's retail branch (tools/patch_ctcpb.py).
- Probe (tools/vtproof.py + VT_HDR, tools/vt_i1.sh; evidence/i1/vt_final.tsv), all four flat-branch opt-ins defined (RHP11-1: no
  flat-branch opt-in declares a slot, so no #ifndef is needed):
  - new: 97 of 97 slots, DTOR 1, EQ 12, PDB2 29, PDB1 54, PURE 1 (slot 22 GetClassTypeName stays pure, as retail); 0 DIFF, 0 DIFF_SCOPE,
    0 MISSING, 0 EXTRA. HEAD: NOT_EMITTED (the flat class has no virtuals; evidence/i1/vt_head.tsv).
  - control (OnCreate dropped from the block): slot 4 -> DIFF (?OnCreate@CTCBase@@UAEXXZ in place of ?OnCreate@CTCPhysicsBase@@UAEXXZ).
    An earlier control dropping ResetPosition (slot 31, no expected name there) showed only downstream DIFF / MISSING (evidence/i1/vt_ctl.tsv).
  - row model (the rows' local CTCPhysicsLight with its three letters over the base list): 97 slots; slots 4, 31, 87 carry
    ?OnCreate@ / ?ResetPosition@ / ?Move@CTCPhysicsLight@@UAE... (PDB2, the three new selves): the letters are overrides at retail's
    slots, not appended slots. Its other DIFF / DIFF_SCOPE slots (22, 30, 48, 89) are CTCPhysicsLight overrides the probe model does not
    declare (no CTCPhysicsLight header). CTCPhysicsControlled (0x00724F80) has a row-local CTCPhysicsStandard base: its slot 4 override is by
    signature (OnCreate() is the base's slot-4 declaration; the row's own CTCPhysicsStandard::OnCreate turns UAE with it).
- One-set names: the 54 PDB1 slots are FableWin-only spellings (Ego_r folds the trivial bodies; none in Ego_d carved). They are the
  retail branch's existing declarations; RHP11-2 registers each when a row self lands at its address (none in this pass). RQ HP14-3.
