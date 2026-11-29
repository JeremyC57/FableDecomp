# HP11 (2026-11-29): derived-class slot headers by script, the CGameScriptThing pilot, CCombatSequenceGeneric's list, the MsgIsHitBy unit


## Setup
- Sandbox include trees in work/: inc_head (copy of rebuild/include at start; `diff -rq` equal), inc_new (edited), inc_tok (planted
  equiv tokens), inc_head_eq (second HEAD copy for equiv); work/root_{head,new} symlink the repo with rebuild/include, rebuild/build and
  work/ pointed into my folder (no .git link). Controls through FABLE_HDR_OVERLAY (work/ov_*).
- Tools: HP10's copied, agentHP10 -> agentHP11, lock screen HP10 -> HP11. New: gen_virtuals.py (the derived-class list generator),
  port_cgst.py (row generator), pdbpresence.py, splitpay2.py, mkrun11.py, census_cc.py, copyhash.py; vtproof.py gains a scope check.

## Item 1: the derived-class slot route by script (RHP10-2) -> SLOTS.md
- CGameScriptThing.h already has its retail branch (`: public CScriptThing`, chunk 715); what was missing is the override list. The
  script (tools/gen_virtuals.py) writes it, and the same script, unedited, wrote CCombatSequenceGeneric's (item 2) and
  CScriptGameResourceObjectScriptedThing's (third by short-address count, 3). Rerun on HEAD it reproduces each header byte for byte.
- `??_7` proof per class (RHP10-7, VC7.1 probe): exactly retail's slot count, every override slot flips HEAD -> new, one dropped
  override turns that slot alone DIFF, and a coexistence probe defines `_VIRTUALS` with every other opt-in of the header (SLOTS.md).
- vtproof gained a scope check (advisor): an undeclared override used to pass as PDB2 on the base's own name.
- Pilot rows: tools/port_cgst.py, no hand edit. 30 of the 38 addresses (79%, over the 60% stop line) port and pass every gate; 8 are
  sub-shapes with routes (VERDICTS.tsv). One unit per row in UNITS/hp11_cgst (30 rows, rows.txt, head/payload.json from orig/ checked
  equal to HEAD, SELF_SYMBOLS / RESULTS / UNITS.tsv). Tests unchanged (RQ HP11-3).
- Beyond the 38: 9 more rtti_identified rows sit behind CGameScriptThing's vftable (0x008CFE00, 0x008CFF10, 0x008D0470, 0x008D0AC0,
  0x008D1890, 0x008CFF30, 0x008D0820, 0x008D03A0, 0x008D4690; free-function / non-virtual stand-ins). Not in this pass.

## Item 2: CCombatSequenceGeneric
- Header list generated and proven (20 / 20). Slots 1 / 2 / 15 are `__purecall` on the base (HEAD probe with the base `_VIRTUALS`)
  and ?OnCreate / ?GetName / ?GetZone@CCombatSequenceGeneric on the new probe; slot 19 (OnCreateSpecial, STLport map mangling) PDB2.
- The 7 rows were not ported: each is its own shape (placeholders reading Def fields; local _Retail models), and no
  engine/CCombatSequenceDef.h exists. Sub-shapes and routes in VERDICTS.tsv.

## Item 3: 0x00DA7830 + 0x004AAB30 (RHP10-3) -> UNITS/hp11_msgishitby
- Census (tools/census_cc.py, each of the 257 namers compiled at HEAD with its catalog flags; tools/copyhash.py): 27 objects emit
  ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z: 25 EQ (17 B), 2 NEQ (20 B, one hash): 0x00DA7830 and 0x00F09950; 230 emit no
  copy (evidence/CENSUS_MSGISHITBY.tsv). No NOADDR case: the address is given.
- IsAlive (R502-2): the same census for ?IsAlive@CScriptThing@@UBE_NXZ finds 2 EQ copies (28 B), both from the inline body
  `return !PImp.IsNull() && PImp->IsAlive();` over the shared CCountedPointer (0x00D7E0C0, 0x00E20210); 25 NEQ in 7 hashes
  (evidence/CENSUS_ISALIVE.tsv; the other NEQ copies are in rows outside this unit and are not leaf-checked here).
- 0x00DA7830: that body over its local CCPPointerImp (with IsNull / operator-> added) is EQ but emits non-PDB ??CCCPPointerImp /
  IsNull@CCPPointerImp copies (R499-3b); with `typedef CCountedPointer<CScriptThing> CCPPointerImp` (the shared instance) both copies
  are EQ and every gained symbol is a PDB name (RQ HP11-5).
- 0x00F09950: the 24-row EQ MsgIsHitBy form (HP7's cst_wrap_t3 text) plus the IsAlive EQ form (RQ HP11-4).
- 0x004AAB30: HP7's row as handed back (its test equals HEAD's).
- Gates: vland HEAD / new PASS (RELOCATION_MATCH / MATCH); strict not worse (0x004AAB30 HEADER_POLICY -> PASS); leaf raw-equal;
  objcmp deltas exactly the listed copies; pk: the leaf-referenced IsAlive copy EQ, no NEQ copy added or made reachable; link of the
  257 namers' HEAD objects + the unit: 0 duplicates added over HEAD, planted strong MsgIsHitBy +1 (stated before the run,
  evidence/link/da_*); callee pairs_same; no table line witnessed; no hash-list line.

## Item 4: CPlayerGui padded fields -> not run (measured only)
- The 13 rows read retail offsets at Ego_r - 8 in the drawer block (the 0x160 rows are the MiniMap accessors, 0x198
  DrawReceivedItems, 0x1d0 AddGuildSealMessage, 0x1d8 ToggleQuickAccessCharge, 0x210 DrawBettingHUD ...), and - 20 past the three
  STLport vectors (0x294 = GuiMode for IsOpen). HP10's ITEM3_FIELDMAP pdb_member column used Ego_r offsets and is one member off.
- FABLE_RETAIL_CPLAYERGUI_MEMBERS already models +0x138..+0x188 at the retail offsets (PDrawMiniMap +0x160), so the five MiniMap rows
  may port by gen_port with that macro alone (untested). Lead: FABLE_RETAIL_CPLAYERGUI_GUIMODE may already model GuiMode for IsOpen (untested). Route: extend `_MEMBERS` add-only through +0x338 with the shifted Ego_r members
  (CCountedPointer<NPlayerGui::CDraw*> forward-declared), then gen_port; stop rule as briefed. Not attempted for budget.

## Item 5
- 0x009F2E70: blocked (HOLDS.tsv): the operator= TU also defines and inlines Uninitialise, 0x009F2E20's strong self. Route: Option S
  owned by 0x009F2E20. The Swizzle twins' descriptive lines stay.
- CEngineLandscapeRenderer definers: measured (evidence/CELR_DEFINERS.txt, DEBT.tsv): `_VIRTUALS` per row changes no code byte, only
  the table's 5 relocation targets; not turned on while slot 4 / 11 selves do not bind those names.

## Gates, header side
- Add-only: HEADERS.diff 163 `+` lines, 0 removed, 3 headers; no `__asm` / `naked` / `_emit`.
- pin_asserts: 0 to pin (every assert in the three headers is `_AT`).
- equiv_check copy v copy over the includer closure (hclosure: 79 rows): HEAD v new 0 differ; a token planted in all three headers
  flags 79 of 79.
- `??_7` definers: CGameScriptThing's (0x008D4740) and the CScriptGameResourceObjectScriptedThing / CCombatSequenceGeneric ctor and
  dtor rows do not define the new macros; equiv shows their input unchanged.
- Tracker (evidence/tracker/all.*, baseline and dry run back to back, REPO_STABLE, catalog relabel applied): 31 rtti_identified ->
  agree_pdb (30 CGST + 0x004AAB30), 0 new splits, 0 narrowed.
- T3 lines naming unit addresses: nf306 (0x0040DCE0) and nf308 (0x008D46D0) name 0x008D29C0 / 0x008D0610 in their reason text only
  (not reserved; not answered). nf301 and nf326 have 0x00F09950 in the address column (its binders / its own self port): pull for
  the run and restore unchanged (RHP9-5); not answered.
- Hash-keyed lists: no unit address in datum_witnesses / einit_anchors / einit_thunks.
- Table: 14 reloc_bindings lines are witnessed by CGST unit rows; all 14 re-derive from the new objects (TABLE_CHANGES empty).

## Gates added after review (advisor)
- Orig check at hand-back: every UNITS/*/orig/<a>.cpp and _test.cpp is byte-equal to the landed file (the repo moved between my two
  tracker runs); every census object is newer than its source; rebuild/include still equals work/inc_head.
- Old spelling (RHP6-2), CGST unit: the made-up scope CGameScriptThingMethods is named by 5 sources outside the 38 (0x008D08A0,
  0x008D1440, 0x008D1890, 0x008D23C0, 0x008D3DD0); three mention respelled member names, so they were compiled (0x008D1440,
  0x008D23C0; 0x008D1890 from the census): each object defines only its own stand-in self and references no CGameScriptThingMethods
  symbol (evidence/OLDSPELL_CGST.txt). reloc_bindings has no CGameScriptThingMethods line.
- `??_7CScriptThing@@6B@` in the MsgIsHitBy unit (tools/vtread.py, evidence/VT_CSCRIPTTHING_DA.txt): 0x00DA7830's table (its local
  VPAD model: 76 DIFF names, HEAD debt) and 0x00F09950's (DTOR + 76 EQ + 2 PDB2) are identical HEAD v new.
- Strict: derived from the vland warning lines that feed HEADER_POLICY (SHARED_HEADER_AVAILABLE, GENERIC_STRUCT), the text diffed
  HEAD v new per row (evidence/STRICT_CGST.txt): CGST 10 HEADER_POLICY both (same text), 20 PASS both; 0x00DA7830 / 0x00F09950
  HEADER_POLICY both; 0x004AAB30 HEADER_POLICY -> PASS. No STRICT=1 vland pass was run.

## For the coordinator
1. Land order: CATALOG.tsv (0x008D0FB0 relabel), then HEADERS/ (3 files, add-only, 163 `+` lines), then UNITS/hp11_cgst (30 units,
   one row each) and UNITS/hp11_msgishitby (one unit, 3 rows). Both run dirs have head/payload.json from orig/ (checked equal).
2. hp11_msgishitby supersedes UNITS/hp10_da7830 and HP7's cst_wrap_t3 004aab30.cpp / 00f09950.cpp; whoever lands the rest of
   cst_wrap_t3 must not overwrite this 0x00F09950 text. It answers the research HOLDS lines for 0x00DA7830 and 0x004AAB30 (R502-2 /
   RHP10-3). It goes past RHP9-4's text twice (RQ HP11-4, HP11-5). T3 lines nf301 and nf326 (0x00F09950) are pulled for the run and
   restored unchanged.
3. TABLE_CHANGES, NAME_FIXES, DESCRIPTIVE: empty. HOLDS.tsv: one address per line. Locks (LOCKS.txt, owner HP11): the 33 unit rows.

## Departures (recorded)
- 0x008D0FB0's test was TOOLCHAIN_ONLY under clang (VC7.1 <ostream>) and was graded without a prior `cl /Zs` (E1: the landed test,
  unchanged; it passes in vland HEAD and new).
- The 0x00DA7830 measurement variants (work/da v4 / v5 / v6) were compiled before their `cl /Zs`; the unit's row passed `cl /Zs`
  before its vland grade (RHP7-2; its HEAD source fails clang with the same error).
- The census was first launched with FABLE_ROOT = the repo and no LANDVERIFY_WORK; I stopped it after about 20 rows (its own PID)
  and relaunched with the sandbox root and my work dir. It wrote only objects in my folder; rebuild/build/landverify already existed.
- 0x00F09950 and the 0x00DA7830 model change go past the brief's text (RQ HP11-4 / HP11-5).
- Item 4 not run, items 2 / third-class rows not ported (budget).
