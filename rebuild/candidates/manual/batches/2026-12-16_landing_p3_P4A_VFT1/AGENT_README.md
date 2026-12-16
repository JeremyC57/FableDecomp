# PLAN4 kit P4A_VFT1: six rtti_conflict vftables move onto their RTTI classes with their constructors

Staged and gated; nothing is landed. PLAN4 wave 2, item 5 (pilot), agent A, under ruling R3.

- Gated on origin tip 2da40eccac (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_VFT1_GATES_PASS`.
- Run 1 stopped at step 3b: the text census found `CDrawBase::CDrawBase` in 8 sources that call the base ctor under its PDB spelling. Run 2 passed after one RESIDUAL_OK line (below).

**Tracker moves: 13.** EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).

| address | what | from | to |
|---|---|---|---|
| 0x0064D2E1 | NPlayerGui::CDrawRenown ctor | split_fixable | agree_pdb |
| 0x0064D2FD | NPlayerGui::CDrawMorality ctor | split_fixable | agree_pdb |
| 0x0064D319 | NPlayerGui::CDrawCrime ctor | split_fixable | agree_pdb |
| 0x0064D36D | NPlayerGui::CDrawAutoPickups ctor | split_fixable | agree_pdb |
| 0x00656BA2 | CQuestInfoElementCounter(const CCounter&, long, float) | split_fixable | agree_pdb |
| 0x00656BD8 | CQuestInfoElementCounter(long, long, float) | split_fixable | agree_pdb |
| 0x00656C0A | CQuestInfoElementCounterList(long, long, float) | split_fixable | agree_pdb |
| 0x0125A550 | `??_7CDrawRenown@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |
| 0x0125A55C | `??_7CDrawMorality@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |
| 0x0125A568 | `??_7CDrawCrime@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |
| 0x0125A58C | `??_7CDrawAutoPickups@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |
| 0x0125A4F0 | `??_7CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |
| 0x0125A504 | `??_7CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@6B@` | rtti_conflict | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (P4A_VFT1) | 13 |

- No address gains a spelling.
- 0x0064CC65 (CDrawBase ctor) goes from 3 spellings to 2. The other is 0x0064E8DC's `??0CDrawBase@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z`.
- 0x00656795 keeps 3: its `??0CQuestInfoElement@NPlayerGui@@QAE@M@Z` line stays, because 0x00656C3C (CQuestInfoElementTick ctor) still references it (step 3d census).

**Result: 12 rtti_conflict vftables in the pilot set. 6 built and passed, 0 failed in the gate, 6 left with T3 lines (no build).**

| kind | vftables | built / passed | left (T3_ADD) |
|---|---:|---:|---:|
| NPlayerGui CDraw* (scope drop `NPlayerGui::`) | 4 | 4 / 4 | 0 |
| NPlayerGui::CDrawQuestInfo elements (scope drop `CDrawQuestInfo::`) | 3 | 2 / 2 (Counter, CounterList) | 1 (Bar: slot owner) |
| CPersistContext_TransferableVector (template argument differs) | 5 | 0 | 5 (coordinator: outside R3) |

## Ruling R3 check: PDB type-record scope = RTTI class
The TPI streams of Ego_r.pdb and FableWin.pdb were read directly. llvm-pdbutil refuses both ("Too many directory blocks"), so a small MSF reader extracted stream 2.
- Both give the LF_CLASS record unique names `VCDrawRenown@NPlayerGui@@`, `VCDrawMorality@NPlayerGui@@`, `VCDrawCrime@NPlayerGui@@`, `VCDrawAutoPickups@NPlayerGui@@`, `VCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@` and `VCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@`.
  - Ego_r type indices: 0x36A9, 0x3397, 0xBE5F, 0xBE40, 0x39735, 0x39736.
  - FableWin type indices: 0x2CDD, 0x29B3, 0xBB33, 0xBB14, 0x3DCC7, 0x3DCC8.
  - Those are the forward-reference records. Each PDB also has the definition records under the same names (prop without 0x80): Ego_r 0x39B50,
    0x39B5C, 0x39B74, 0x39B98, 0x3978C, 0x3979C; FableWin 0x3E0F3, 0x3E0FF, 0x3E117, 0x3E13B, 0x3DD1E, 0x3DD2E. Ego_d shows the same scope for
    NPlayerGui::CDrawRenown (the one class checked there).
- Retail RTTI: `.?AV<same>` type descriptors, from the COL of each vftable (rtti-vtables-full.tsv).
- STLport: the CDraw* ctors' PDB spellings carry `std::vector<NPlayerGui::CDrawBase*>&`.
  - The rename map renames no STLport instance self; no `?$...@std@@` symbol is defined or renamed in any object.
  - The vector selves (0x00656806 push_back, 0x0065625E _M_insert_overflow) were already scoped.

## Rows (7 owners, in place; no source renamed)
| row | new self (Ego_r / FableWin publics) | model | vtgate2 (HEAD: "retail vftable not found") |
|---|---|---|---|
| 0x0064D2E1 | `??0CDrawRenown@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z` (0x00690B30 / 0x020E2E2B) | engine/NPlayerGui_CDrawBase.h (CTOR + VSLOTS); row-local class in NPlayerGui with its slot-0 override | GATE2 OK (slot 0 0x0064427C unbound, PDB name NOTE) |
| 0x0064D2FD | `??0CDrawMorality@NPlayerGui@@...` (0x00690B4C / 0x020E309D) | as above | GATE2 OK (slot 0 0x00644295 unbound, PDB NOTE) |
| 0x0064D319 | `??0CDrawCrime@NPlayerGui@@...` (0x00690B68 / 0x020E3BBC) | as above | GATE2 OK |
| 0x0064D36D | `??0CDrawAutoPickups@NPlayerGui@@...` (0x00690BF5 / 0x020E5786) | as above | GATE2 OK |
| 0x00656BA2 | `??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@ABVCCounter@@JM@Z` (0x0069900F / 0x020EA7F7) | engine/NPlayerGui_CDrawQuestInfo.h (existing COUNTER + QUEST_INFO_ADD_PASS33 ctor) | GATE2 OK (4 slots) |
| 0x00656BD8 | `??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z` (0x00699046 / 0x020EA94A) | as above | GATE2 OK |
| 0x00656C0A | `??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z` (0x0069907D / 0x020EAA8E) | header + new opt-in COUNTERLIST_CTOR | GATE2 OK |

Evidence and checks:
- **Table witnesses:** the table already binds each new self at its row: 0x0043B570 (CPlayerGui::CPlayerGui) for the four CDraw ctors, and 0x0064F9A7 / 0x0064FA0F / 0x0064FA77 for the three element ctors.
- **Slots:** each CDraw vftable is [own ClearPrimitivesIfNecessary, CDrawBase::ClearPrimitives 0x00442760].
  - The Crime and AutoPickups slot-0 rows are landed under the PDB names.
  - Renown 0x0064427C and Morality 0x00644295 are unlanded. Their names are in both PDBs (Ego_r 0x00687234 / 0x0068733C).
  - The element vftables are [DrawAt, CQuestInfoElement::Update 0x006567B8, CQuestInfoElement::Clear 0x00644FE5, GetType]. All are landed under the PDB names.
- **Members:** the element ctors take Ego_r's member names from the header: PCounter, Graphic, Value, MaxValue. The old local models had descriptive m_count / m_total ... names, and one parameter type (`unsigned long`) that was descriptive.
- **Bytes:** each ctor COMDAT is unchanged (LEAFEQ, below).
  - Each element-ctor object now also emits an unreferenced `??1CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@XZ` (the base's implicit destructor; FableWin only, no address in our tables). It is listed, not reached.
- **Tests:** each test now links the row object and checks the arguments, the vptr (the class's own), and slot behaviour. The old tests were host-side simulations.
- **Includers:** none of the 7 row files is included anywhere; include_gate 0 lines.
- **Pending overlap:** no pending kit names any of the rows or either header.
- **Whole-type:** step 3d censused the 14 symbols that leave the tables: 0 landed objects define or reference any of them.
  - The new spellings are referenced only by their table witnesses (orphan_check `--symbols`).
  - The unscoped `?OnVisibilityChange@CDrawAutoPickups@@` (0x00C43FD0) and `?SelectAndDrawPrimitive@CDrawAutoPickups@@` (0x00C43DE0) are not this kit's symbols, and the kit does not touch them. Their identity was not checked; no PDB name set has either spelling.

## Shared header (1, claimed with the coordinator)
- engine/NPlayerGui_CDrawQuestInfo.h gains one guarded declaration under `#ifdef FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR`: `CQuestInfoElementCounterList(long graphic, long maxValue, float scale);`.
  - Add-only, no layout change. Its FABLE_STATIC_ASSERT_AT lines are already pinned (131 to 133).
- 4b: 81 includers, 1 differs (kit rows only).
- engine/CPlayerGui.h is not staged: it already forward-declares the scoped classes.

## Tables
- reloc_bindings: 7 lines, misses 0.
  - 6 replaces: each vftable's old spelling becomes the RTTI / PDB-scope spelling, same witness.
  - 1 delete: `??0CDrawBase@@QAE@PAVCPlayerGui@@PAX@Z` at 0x0064CC65 (bound only by the four CDraw rows).
- Multi-target: 44 -> 44.
- self_symbols: 7 replaced. **Step 3c: 1,026 -> 1,026.**
- Catalog, oracle and manifest: the four CDraw ctors take Module / name `NPlayerGui::CDraw*`, as 0x0064D335.
- RESIDUAL_OK (1 line): `??0CDrawBase@@QAE@PAVCPlayerGui@@PAX@Z`.
  - The text hits are the home 0x0064CC65 and seven derived CDraw* ctors. They call the same function under its PDB spelling.
  - The object census found 0 references to the stand-in spelling.

## Gates (`logs/land_check.log`, run 2)
- **1:** include_gate 0 not carried; 1e 0 gained warnings (4 notes).
- **3d:** 14 symbols lose their last address; 0 uncleared. 3b: 0 residual binders (1 RESIDUAL_OK).
- **4:** 7 / 7 RELOCATION_MATCH with PASS (strict headers and strict leaf). 4b: 81 includers, kit rows only differ.
- **5:** pk_all EQ 0, NOADDR 3, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 3 listed (the `??1CQuestInfoElement` copies above).
- **6:** vtgate2, 7 objects: 7 OK, 0 VT_ACCEPT. HEAD's verdict for each was BAD ("retail vftable not found").
- **6b:** strong-definition 0 clashes, 0 HEAD debt.
  - New-self check: 7 new selves, 50 candidate objects, 0 define a self.
  - **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 7 / 7 (28 B / 50 B / 46 B, each with 2 relocations mapped: the base ctor and the vftable).
- **7b owner link:** LNK2005 0, LNK1169 0 (HEAD also 0); gained 0.
- **8:** moves 13 == expected 13; 0 addresses gain a spelling. 8b: 6 T3 lines.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 3; 3d uncleared 0.

## T3
**Added (T3_ADD.tsv, 6 lines, source `p4a_vft1`):**
- **0x0125A444 CQuestInfoElementBar** (R3 met, not built).
  - Retail slot 1, 0x006463FF, is landed as the non-virtual stand-in `?Update@CQuestInfoElementBar@@QAE_NXZ`. Without a port of that 360-byte row the vftable reads one BAD slot, which is an added line, so it is not improvement-only.
  - The two ctors also need a header ctor declaration and the CIntelligentPointer callee 0x00655145, which is spelled three ways.
  - Binder 0x0064F885's counted-pointer stand-ins went to agent B (`$S/p4a/for_B.tsv`).
- **The 5 CPersistContext_TransferableVector vftables** (0x0124C5CC, 0x01257164, 0x01257178, 0x0125718C, 0x012571A0), one line each, with the measured coupling.
  - Each emitter's PDB spelling takes a `std::vector<T>` (STLport) where the landed self takes a local stand-in vector. The rename map would therefore touch STLport instances, so none goes to a build.
  - Two of the five change the argument type itself, not just its scope: EOnlineScoreboardActivity -> `int`, and CTeleportUIDRecord -> `unsigned __int64`.

## Landing block
Queue subject: `land: six NPlayerGui vftables move onto their RTTI classes with their constructors (PLAN4 kit P4A_VFT1)`

Body:
> The CDrawRenown, CDrawMorality, CDrawCrime and CDrawAutoPickups constructors (0x0064D2E1, 0x0064D2FD, 0x0064D319, 0x0064D36D) and the
> CDrawQuestInfo element constructors 0x00656BA2, 0x00656BD8, 0x00656C0A take their Ego_r + FableWin names in the NPlayerGui scope
> that both PDBs' type records and retail RTTI give (ruling R3). Their vftables 0x0125A550, 0x0125A55C, 0x0125A568, 0x0125A58C,
> 0x0125A4F0, 0x0125A504 now read GATE2 OK against retail (each was "retail vftable not found"). engine/NPlayerGui_CDrawQuestInfo.h gains
> one guarded ctor declaration. Tracker: 13 moves to agree_pdb.
