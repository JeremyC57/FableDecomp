# runs/rs44 (agent BEH15): CThing vftable slot 44 IsFrameUpdated as an Option S unit with IsRenderedThisFrame, and its two binders
One unit (UNITS.tsv): lands whole or not at all.
- 0x004C78F0 ?IsRenderedThisFrame@CThing@@QBE_NXZ (Ego_r + FableWin; was QAE): port (R522-7) and Option S OWNER. Retail thing.obj holds both
  bodies (Ego_r release\thing.obj #24 0x004C9430 / #54 0x004C9880, FableWin debug\thing.obj #40 / #192); IsFrameUpdated inlines
  IsRenderedThisFrame because they share that TU (/O2 = /Ob2), not because the header marks it inline, so the owner holds both bodies in
  retail address order. Row-local CThing / CTCGraphicAppearance / CThingBaseDef models gone: engine/CThing.h ORIGINAL_VTABLE + _MOREACCESS +
  _HASBASEDEF, engine/CThingBaseDef.h (read only) PeekBaseDef / AlwaysFrameUpdate.
- The appearance query: retail inlines the PUBLIC inline ?IsChanged@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ (FableWin, one PDB set:
  debug\thing.obj #41 0x01CF0130, between CThing::IsRenderedThisFrame #40 0x01CF00C0 and the protected GetUpdatePrimitiveReasons #42 0x01CF0150
  that it wraps), NOT WasRenderedLastFrame (out of line at 0x004BD200, a different body, already declared by _WASRENDERED). New add-only opt-in
  in NGraphicAppearance_CTCGraphicAppearance.h: FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ISCHANGED (`bool IsChanged() const { return
  GetUpdatePrimitiveReasons() != 0; }`, needs the existing _SETPRIMITIVE). No friend needed (an earlier friend draft was dropped).
- 0x004C7BF0 ?IsFrameUpdated@CThing@@UBE_NXZ (slot 44; Ego_r + FableWin; was QAE): port; Option S thin row of 0x004C78F0.
- 0x0051EAB0 CThingManager::PreparePrimitivesForEngine (binder, self unchanged): rename (R522-7: `const` added to the callee declaration in its
  local CThing model, which already has a vptr; no layout / member / slot change). objmap HEAD v new: MAP_EQUAL under RENAME_MAP.tsv. A
  `// Leaf:` comment line was added (the file had none). Strict headers fail on its pre-existing local models (HEAD state, as BEH14's rsL
  binder); non-strict RELOCATION_MATCH PASS (logs/vland_new.log). Its HEAD test is self-contained and unchanged.
- 0x007040E0 ?IsFrameUpdated@CThingObject@@UBE_NXZ (slot 44 of CThingObject 0x01264DCC; Ego_r + FableWin; was the QBE non-virtual
  spelling): PORT (its local CThing had no vptr, so a rename was impossible). Now engine/CThingObject.h (new add-only
  FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED) over CThingGameObject / CThingPhysical / CThing.h ORIGINAL_VTABLE + _GETTC_EXPANDED (PeekTC
  <const CTCCarryable>, LowerBound 0x004365B0), CTCCarryable.h _ISCARRIED (the made-up CTC47 / m_pActive is TCI_CARRYABLE 71 / PCarryingTC
  +0x10), CTCPhysicsBase.h _MOVE_ACCESSORS + _COLLISION_RESPONSE (IsMoving, FableWin inline). New test links the row object.
- Grades: strict headers + strict leaf (logs/vland_new_strict.log): 0x004C78F0 MATCH PASS, 0x004C7BF0 MATCH PASS, 0x007040E0 RELOCATION_MATCH
  PASS; 0x0051EAB0 HEADER_POLICY (pre-existing locals), non-strict RELOCATION_MATCH PASS. The thin row compiles the owner through
  `../src/compiled/...`, so the new side was graded with FABLE_ROOT = a shadow of the worktree holding rows/004c78f0.cpp at its landed path.
  The lander must write the owner before (or with) the thin row; HEAD's own owner file would give the thin row the old QAE body.
- Gates: pk_all 0 NEQ on all four objects (owner / thin objects: NOADDR 8 = seven inline helpers + the other unit member, whose new
  spelling is not in the worktree tables yet; post-landing pk should read it EQ at its address) (gained NOADDR inline-helper COMDATs: IsChanged, GetUpdatePrimitiveReasons, HasBaseDef, PeekBaseDef, CDefPointer
  Get/IsNull/operator*, IsCarried, IsMoving, bitset helpers, __stl_throw_out_of_range; LowerBound EQ to 0x004365B0, as HEAD). No ??_7 emitted
  (vtgate2 GATE2 OK x4). xcheck 0x007040E0: LowerBound = 0x004365B0's self; ?IsFrameUpdated@CThing@@UBE_NXZ = this run's 0x004C7BF0 self.
  hdrcheck2 (logs/hdrcheck2.txt): both headers CHANGED, default=same, all 74 macro entries =same. Includer proof (tools/incproof.sh, revinc.py
  transitive includers): 409 SAME / 0 DIFF ($A/proofs/rs44_includers_pp.txt.gz). No landed row or test includes the four row files.
- Option S gate: coordinator/s_unit_check.py on a shadow root with both files: `OK owner 004c78f0 ... members 004c7bf0 (objects: DEF checked)`.
  UNITS.tsv kind `S` for the owner and the thin row (land_scripted grades them strict-leaf); the binders are plain unit members.
  Same-.obj evidence in both PDBs (Ego_r release\\thing.obj, FableWin debug\\thing.obj).
- TABLE_CHANGES.tsv: replace QAE -> QBE IsRenderedThisFrame (target 004c78f0, witness 0051eab0); replace QBE -> UBE IsFrameUpdated (target
  004c7bf0, witness 007040e0). Tracker (trksim): exactly EXPECTED_MOVES.tsv (three moves to agree_pdb); apply_table --dry: replace 2, misses 0, multi-target 22 -> 22.
