# runs/uLC (agent BEH45, 2026-12-07): the CCombatSequenceBase lifecycle rows on engine/CCombatSequenceBase.h, the 15 base slot selves, the 0x008B0650 catalog label -- READY

19 rows, ACCEPT 19/19 (strict headers + strict leaf, first attempt each; logs/vland_s1.log): MATCH 16, RELOCATION_MATCH 3 (0x008B0A60 / 0x008B3430 / 0x008B0B60) + test PASS (HEAD's registered standalone tests,
unchanged).

| address | change | grade |
|---|---|---|
| 0x008B0A60 ~CCombatSequenceBase | port: row-local class + hand-written CRetailVector + made-up `DestroyRange(..., SNonscalarPtrIteratorTag)` -> the shared header, its STLport `std::vector<CCombatAction>` (stlport/fable_containers.h) and engine/CCombatAction.h; FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL (tag homed in the `push ecx` slot), FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (pick-any ReleaseData EQ its owner 0x0085A640). Self unchanged | RELOCATION_MATCH PASS |
| 0x008B3430 ??_G | port: same source as 0x008B0A60 (the retail TU's out-of-line virtual dtor; its vptr store emits the vtable and this ??_G, which expands the dtor: no __forceinline needed). Leaf now the full `??_GCCombatSequenceBase@@UAEPAXI@Z` (was the prefix) | RELOCATION_MATCH PASS |
| 0x008B0B60 CCombatSequenceGeneric::OnCreateSpecial | port onto the header: NEW opt-in `_CLONEACTIONS` (protected CloneActions decl, Ego_r 0x008EC0D0 + FableWin), `_ACCESSORS` (PushAction, GetCreature / GetTarget); CreateCalled set through the qualified `CCombatSequenceBase::OnCreate()` (0x008B0650, defined in the row and expanded, as retail's TU) since the members are private | RELOCATION_MATCH PASS |
| 0x008B0650 | source unchanged; relabel.tsv: catalog / manifest `_global::SetMemberConst_008b0650` -> `CCombatSequenceBase::OnCreate` (self ?OnCreate@CCombatSequenceBase@@UAEXXZ, Ego_r + FableWin) -- clears vland WARN RELOC_NAME on every OnCreate row | MATCH PASS |
| 0x008B3290 / 0x008B32A0 / 0x006F06E0 / 0x006F06F0 / 0x006F0700 / 0x006F0710 / 0x006F0720 / 0x006F0730 / 0x006F0740 / 0x008B32B0 / 0x008B32C0 / 0x008B32D0 / 0x008B32E0 / 0x008B32F0 / 0x008B3300 | port + respell: the free __fastcall stand-ins `?CCombatSequenceBase_<X>@@YI...` (in no PDB set) -> the PDB members (Ego_r + FableWin; vftable 0x01278FEC slots 3-14 and 16-18) on the header's `_VIRTUALS` opt-in, so the vtable the ported dtor / ??_G emit binds every slot. Enum constants cast as the landed overrides spell them; GetZone's 0x80 is COMBAT_ZONE_OUTER_RING (engine/ECombatZone.h) | MATCH PASS x15 |

- TABLE_CHANGES: 1 delete, `?DestroyRange@@YIXPAVCCombatAction@@0ABUSNonscalarPtrIteratorTag@@@Z` -> 0x008B3010 (witness 0x008B0A60, the only emitter;
  made-up, in no PDB set); the ported row calls `??$__destroy_aux@PAVCCombatAction@@@std@@YIXPAVCCombatAction@@0ABU__false_type@0@@Z`, already
  bound there (witness 0x008B3430). The two `?Dtor@CCombatSequence...@@QAEXXZ` binder lines at 0x008B0A60 (witnesses 0x008B4F50 / 0x008B5480) are
  emitted by rows outside the run: NAME_FIXES leads, not HAND lines. No binder line names any old slot-self spelling.
- T3: the 15 slot rows retire their nf324 lines (T3_PULL.tsv, exact lines); land_check pre (no-claim) PASS with
  T3PORT="<addr>:nf324" for the 15 (work/t3port_uLC.txt).
- Header: engine/CCombatSequenceBase.h (not in BRIEF_DEF37.md's set nor any DEF brief): NEW `_CTOR` (public ctor decl, used by uLC2) and
  `_CLONEACTIONS`, add-only; its one assert was already pinned. hdrcheck2 CHANGED, default and every macro `=same`; includer proof 221/221 SAME.
  Byte-identical to uLC2's copy.
- Gates: pk_all NEQ=0 on every row except 0x008B0B60's two NEQ pick-any copies (ReleaseData<CCombatActionBase>, vector<CCombatAction>::_M_insert_overflow),
  both present in HEAD's object too with the same bytes (logs/symeq_008b0b60.txt: symeq hashes HEAD = new for both; not gained; RELEASEDATA or OVERFLOW_DECL_ONLY there change the leaf); the ported dtor / ??_G objects' copies of
  __destroy_aux / ReleaseData / ??_G are EQ (HEAD's dtor row emitted a NEQ ??_G). vtgate2: 17/19 GATE2 OK against HEAD; the two vtable emitters
  (0x008B0A60 / 0x008B3430) read 19/19 slots OK with the run's SELF_SYMBOLS as VTG_EXTRA (logs/vtgate2_extra.txt, on objects rebuilt with tools/clc.sh from the same sources and overlay, since the vland objects are deleted at finish; slot 0 ??_G bytes EQ); against
  HEAD they read BAD only at the 15 stand-in slot selves this run respells. Relocation symbols logs/relocs.txt; wsweep nothing missing.
- EXPECTED_MOVES: the 15 slot selves rtti_identified -> agree_pdb. Evidence: evidence/retail_<addr>.dis (address + mnemonic) for all 19.
- 0x008B3350 (vector<CCombatAction>::_M_insert_overflow) stays on its landed row-local std: the shared header's overflow body (default, OVERFLOW_OUTOFLINE,
  OVERFLOW_OUTOFLINE + FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N) is NEQ against it in every mix tried, so PushAction (uLC2) uses OVERFLOW_DECL_ONLY.
- Brief note: BRIEF_BEH45 pairs the labels the other way round; 0x008B0B60 is OnCreateSpecial and 0x008B3430 the ??_G. PushAction is 80 bytes
  (to the `ret 4` at 0x008B0B5D), not 78.
