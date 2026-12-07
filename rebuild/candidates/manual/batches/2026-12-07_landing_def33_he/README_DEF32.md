# runs/he (DEF32, BRIEF_DEF32 scope 2): ~CTCHeroExperience 0x006DB7E0 ported, one unit of 3 rows

| row | self | change |
|---|---|---|
| 0x006D7170 (344 B incl. pad) | ??0CTCHeroExperience@@QAE@AAVCThing@@@Z (unchanged) | port: was a row-local model (CRetailVector / CRetailList / CDefBase, local CGameDefinitionManager) |
| 0x006DB7E0 (147 B) | ??1CTCHeroExperience@@UAE@XZ (unchanged; the landed `// Leaf:` was truncated to `??1CTCHeroExperience`) | port: the implicit destructor, emitted by the TU that defines the ctor |
| 0x006DA9A0 (62 B) | `??1?$_List_base@U?$pair@W4EDamageAttribute@@J@std@@V?$allocator@U?$pair@W4EDamageAttribute@@J@std@@@2@@std@@QAE@XZ` (was `SortTreeRecursively_00436900`, a propagated fastcall model) | port: explicit instantiation (the 0x0053C965 form, /O2: clear expanded); relabel.tsv `StdList_Clear_006da9a0` -> `~_List_base` |

- **Why the ctor is in the dtor's TU (R1 "the way retail does"):** Ego_r.pdb and FableWin.pdb type records mark ~CTCHeroExperience
  `public virtual compiler-generated` (LF_ONEMETHOD in the CTCHeroExperience field lists; `$S/w23/agentBEH/pdbq/*_types.txt`;
  ~CTCInGameMenu, for contrast, is `public virtual`). Retail 0x006DB7E0 stores no vtable; a user-declared empty destructor on the shared
  class compiles to the same 51 instructions plus `mov [esi],??_7` (probe), as the landed user-declared ~CTCForcePushPower 0x007A5460 does
  in retail. So the class declares no destructor (opt-in below) and the implicit one is emitted, with the vtable 0x0125F6C4 and ??_G
  0x006DB7C0 (vtgate: ??_G bytes EQ), by the TU that defines the constructor, as retail's tc_hero_experience.obj (precedents: CTCAIScratchpad
  0x007ADAA0, CTCBoss 0x007AFF70; here with retail's own ctor body, which matches 0x006D7170, so the ctor row is ported in the same unit and
  both rows carry the same code).
- **Header (HEADERS/ + HEADERS.diff), engine/CTCHeroExperience.h (granted to DEF32, add-only; not in BRIEF_BEH38's set):**
  `FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES`: a new first branch of the member-layout `#if` chain (the old `#ifdef ..._MULTISTRIKE`
  became `#elif defined(...)`) with every member at its Ego_r.pdb type on the retail STLport containers (vectors +0x18 / +0x24 / +0x44,
  Pickups list<pair<long,long> > +0x40, AttackHistory list<pair<EDamageAttribute,long> > +0x50, the three CDefPointer<const ...Def>), and
  includes engine/EDamageAttribute.h + stlport/fable_containers.h; `FABLE_RETAIL_CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR`: declares the ctor
  (public, both PDBs) and, under it, no `virtual ~CTCHeroExperience();` (the `#else` keeps the existing line). Sizeof 96 assert unchanged
  (pin 0). hdrcheck2: all `=same`, but vacuous for this header (each macro alone leaves the generated branch, 51 lines), so the proof is the
  preprocess compare: closure = the header itself; 93 landed includer rows and 11 includer tests preprocess identically (PPINCLUDERS.txt).
- **Rows:** ctor + dtor rows share one body (FABLE_RETAIL_CTCBASE / DEF_CLASS_BASE / STLP_LIST / CRESOURCELIST / CDEFINITIONMANAGER /
  CGAMEDEFINITIONMANAGER_DEFPOINTERS / HUD_STAMINA_PASS30 for FableWin.pdb `GetPHeroStatsDef`, the two new opt-ins); headers CHeroStatsDef.h,
  CDefPointer.h, CGameDefinitionManager.h, CTCHeroExperience.h. Tests unchanged (self-contained; registered pass lines kept).
- **Grades (evidence/grade_*):** strict headers + strict leaf RELOCATION_MATCH PASS x3 (HEAD strict: 006D7170 / 006DB7E0 HEADER_POLICY).
  The one warning, RELOC_NAME 0x006DA9A0 labelled `StdList_Clear_006da9a0`, goes with relabel.tsv.
- **pk_all v HEAD (evidence/PK.txt):** 0x006DA9A0 0 NEQ. 0x006D7170 / 0x006DB7E0 each gain the same five NEQ pick-any STLport COMDATs this
  speed TU emits and retail's linker discarded for the copies of other objects: `_List_base<pair<long,long> >` clear 0x0053C8A9 (47 v 39),
  ctor 0x0053C94A (32 v 27), dtor 0x0053C965 (62 v 23; the /Os ui_list copy), `_Vector_base<long>(n)` 0x005D82F3 (56 v 52),
  `vector<long>(n)` 0x00D38F30 (98 v 58). For the dtor row the 0x0053C965 one is leaf-referenced (the call to Pickups' destructor): its
  bytes cannot be the /Os copy in an /O2 TU whose own leaf, ctor, ??_G and 0x006DA9A0 copy are all retail /O2 (RULINGS_NEEDED R32-2).
  The TU's ~_List_base<pair<long,long> > copy is instruction-identical to its ~_List_base<pair<EDamageAttribute,long> > copy, which is EQ
  retail 0x006DA9A0 (evidence/SYMEQ_LISTBASE.txt): the discarded copy has retail's /O2 shape.
- relsym 0 problems x3. vtgate UNBOUND=0. vtgate2 (evidence/VTGATE2.txt, by the ctor and dtor objects): ??_7CTCHeroExperience@@6B@ 28 slots
  = retail, ??_G bytes EQ; GATE2 BAD on slots 6 / 11 / 12 only because the landed slot owners carry made-up selves
  (`?OnInitialActivate@CTCHeroExperience_Retail@@QAEXXZ` 0x006D8B00, `?DrawPreparePrimitivesForRendering@CTCHeroExperience@@QAEXH@Z`
  0x006D6330, `?Copy@CTCHeroExperience_Retail@@QAEXPBU1@@Z` 0x006D8CA0); ours are the PDB spellings (NAME_FIXES; RULINGS_NEEDED R32-3, the R27-2 form).
- **Derived slot lines (evidence/SLOTX.txt, SLOT_TABLE_CHANGES.tsv, SLOT_ok.tsv):** the ctor / dtor TU emits the 28-slot vftable: 10 SELF,
  11 BOUND, 3 NEW (slot 8 ?HasFrameUpdate@CTCHeroExperience@@UBE_NXZ 0x006DB540, slot 21 ?GetInterfaceType@..@@UBE?AW4ETCInterfaceType@@XZ
  0x006DB510, slot 23 ?IsComponentSerialisable@..@@UBE_NXZ 0x006DB550; slotscreen keeps 3 of 3), 4 CONFLICT (slot 0 the ??_E, never
  applied; slots 6 / 11 / 12 the made-up landed selves). With the 3 kept lines the moves are unchanged (evidence/MOVES_WITH_DERIVED.txt).
- ppcheck same x3.
- **TABLE_CHANGES:** add the ~_List_base<pair<EDamageAttribute,long> > at 006da9a0; delete the made-up `??1CAttackHistoryList@@QAE@XZ`
  (006da9a0) and `??1CPickupList@@QAE@XZ` (0053c965); 0x0053C965's STLport spelling is already bound (witness 0x0053852B), not re-added.
- **EXPECTED_MOVES (gen/trkruns.sh he v the worktree):** 0x0053C965 and 0x006DA9A0 split_unknown -> agree_std.
- land_check pre: evidence/land_check_pre.txt + land_check_rest.txt. Catalog flags (no FLAGS.tsv).
