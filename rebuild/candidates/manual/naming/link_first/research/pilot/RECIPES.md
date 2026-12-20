# Recipes (RP1 pilot, 2026-12-20)

Each address takes the first recipe that fits, in the order below. Counts are over all 4,727 open addresses (`EVIDENCE_ALL.tsv`); the sample count is in brackets.
"Tier" is what an apply tool could do: A = evidence-backed name and a rename-only edit; B = rename-only edit but the name is a link-only stand-in; C = name known, the row or caller must move onto a model or header; C2 = link-only name and a port; D = hand.
"Rename-only" has one mechanical test (`same_form` in evidence.py): old and new spelling are the same kind (free / member / the same special member), neither is a template instance, and their signatures are equal once every named type is masked. Anything else is a port.
Each row also carries what the link probe saw (`probe_wrong_binding`, `probe_self_dup`, `probe_unresolved`), so a caller respell is only proposed where the probe's break is on a caller spelling.
Columns named below are columns of EVIDENCE.tsv. Backtest numbers are from `BACKTEST.txt` (2,035 self renames of the landed 2026-12 kits that still stand at HEAD) and the 3,000-address holdout in `evidence.py --holdout`.

## Name recipes (retail name with evidence)

### R1_RTTI_DTOR: deleting destructor in an RTTI vftable slot. 60 [3]
- Test: the address is a slot of one or more RTTI vftables (`vft_slots`); the body ends `ret 4` and tests bit 0 of the flags argument; the slot classes have one most-base class in the RTTI base arrays. Name = `??_G<class>@@UAEPAXI@Z` (`??_E` when the body also tests bit 1). Where the tracker already holds an `rtti` spelling, that is used.
- Ruling: "Mis-named ??_G rows with an RTTI slot" (LF8) and "Port that reaches a made-up ??_G home".
- Kit form: where the self is already a `??_G` on a row-local class (38): class rename in the row, respell_batch prep/build, the existing construction scaffold kept. Where the self is a free function (22): the row moves onto the class header with a virtual destructor and a scaffold (EVTBASE / EVTGDEL form). DESCRIPTIVE line with an RTTI basis only when no PDB set has the spelling.
- Backtest: 17 right, 0 wrong. Map `vt` family: 2,288 / 0 against the tracker.
- Falls back to hand: slot classes unrelated; the `??_G` is not the trivial shape; last definer of a made-up global spelling (precursor kit rule); a `_G` / `_E` disagreement between the body and a donor PDB (seen on 0x00A211E0).

### R1b_STORE_DTOR: deleting destructor in slot 0 of a table with no RTTI. 23 [2]
- Test: the address is slot 0 of a `.rdata` code-pointer table that has no RTTI locator; exactly one class's `??0` / `??1` row (name not made-up) stores that table address; deleting-destructor shape.
- Ruling: CSalContext precedent ("Table identity rests on constructor vtable stores via VT_ACCEPT (no RTTI)"). Needs a new ruling to use it as a general rule.
- Kit form: as R1 free-function form, plus VT_ACCEPT.tsv.
- Confidence: medium only when the storer is agree_pdb and the `??_G` spelling is in a PDB set (0x00DD1F20: Ego_r object order names the same class); otherwise low (0x00C6D350: SDK class name).
- Falls back to hand: a derived ctor with an inlined base ctor stores both tables, so the class may be the base's. No backtest cases.

### R2_TRACKER_PDB: the tracker's PDB spelling differs from the self. 408 [5]
- Test: tracker `pdb_spelling` is set and differs from the self (split_fixable: a landed caller binds a spelling that a PDB set holds).
- Ruling: one-PDB rule (owner 2026-11-30); "A self respell ships with every exact-spelling binder".
- Kit form: self respell, X_self line in KIT.tsv, respell_batch prep/build. 136 keep their source form (local class rename). 272 change form (free stand-in to a destructor, a template instance, a member of a class with a shared header): explicit instantiation on the shared header, or DEFDTOR harness for compiler-generated destructors.
- Not backtested (the callers were respelled by the kits, so HEAD is contaminated). 171 of 408 rest on FableWin alone.
- Falls back to hand: the address has byte-identical twins and the name is a template instance (53 twins at 0x004E787C, 2 at 0x0065D691): the "template-instance twins split by their element run" ruling asks for the run and label_trust checks, which the tool only lists (`twins`, `neighbours`). A new self often clashes with a pick-any copy in a caller row (6b); R4b then applies.

### R3_CALLER_RESPELL: the self is already the PDB name. 212 [4]
- Test: self equals tracker `pdb_spelling` (or the proven map name / object-order name) and no other landed row defines it; other binder spellings exist.
- Ruling: exact-spelling-binder rule; NAME_FIXES practice.
- Kit form: binder-only retypes (HAND.tsv `owner old new target` lines), respell_batch prep/build. No self or table change.
- Tier: only 6 of 212 are rename-only in the caller (tier A). 206 are caller ports (tier C): in 40 the caller uses a local class while the target class has a shared header (0x00A059E0: `CRenderStateManager_Methods`), in 166 the caller's declaration changes kind, template arguments or signature.
- Probe check: every one of the 212 has its break on a caller spelling. For 118 the self spelling also has a copy in another object, so the caller respell clears only part of the address's link items.

### R4_MAP_PROVEN: symbol map tier P1-P3 with a non-tracker source. 64 [0]
- Test: `map` column tier P1/P2/P3 and at least one source other than `trk`; name differs from self.
- Ruling: one-PDB / two-source rules. Needs a new ruling to accept the map as a source by itself.
- Backtest: 704 right, 28 wrong (96.2 %). 17 of the 28 have a byte-identical twin body (CCountedPointer DeleteData / ShareData instances): the map's `byt` and `ref` families cannot split them.
- Kit form: as R2. Falls back to hand: any address with `twins`; Dinkumware-flavoured names from FableWin / Ego_d (`_List_val`, `_Buynode`), which retail's STLport never spells.

### R5_PDB_ORDER: donor object proc order between two agree_pdb neighbours. 9 [0]
- Test: the nearest agree_pdb neighbours on both sides sit in one donor object, the count of procs between them equals the count of retail functions between them, both donors give the same name or Ego_r's proc has the retail size; the name is free; the address has no byte-identical twin.
- Ruling: "PDB-set names placed by neighbour order" and "Sibling-class PDB proc in the retail run".
- Holdout (3,000 agree_pdb addresses, address hidden): both donors agree 152 / 4 (97 %); Ego_r + equal size 135 / 9 (94 %); one donor without size 522 / 452 (not used). Backtest on kits: 204 / 1.
- Kit form: as R2; README lists both proc orders and the neighbours.

### R12_PDB_SCOPE_NAME: the only PDB name with the self's or a caller's `?Name@Class@@` scope. 18 [1]
- Test: plain member (no template, no operator), scope not made-up; exactly one decorated name with that scope in the three PDB sets; no other address holds it.
- Ruling: one-PDB rule. The address rests on the landed label, so this is one source for placement.
- Backtest from the kits' old spellings: 256 right, 20 wrong (93 %). The wrong ones are propagated labels (libpk rows labelled `CTCCreatureNavigation::IsNewDestinationGoingToResetNavigation`).
- Example: 0x0071DBD0, self and caller both spell `AddCompositeTexture@CTCHeroMorph` with wrong letters and types; both PDBs have the `ABEX...CVectorMap` form.
- Falls back to hand: types need a header (the self must take real parameter types).

### R7_BINDER_PDB: a caller's spelling is in a PDB set and unique to this address. 5 [0]. As R2, basis `one-source:caller-binding` plus the PDB set.

### R6_MAP_CANDIDATE: map CAND tier from ref2 / cdxr / fwe. 37 [1]
- Never applied by a tool. Backtest: 17 right, 5 wrong; ref1 / refx candidates 41 / 33 and are only a note.

## Link recipes (no retail name; the build only needs one address = one spelling)

### R8a_BINDER_HEADER: a caller's spelling comes from shared headers, the self is a local model. 370 [8]
- Test: a non-self binder spelling that is unique to this address and not made-up; the binder row declares no local struct or local `namespace std` for that scope; the self row does.
- Ruling: `one-source:caller-binding` descriptive basis (NF440 precedent); "Home linkage follows where retail put the body"; R4b for differing caller copies.
- Kit form: the self row moves onto the header the caller uses (explicit instantiation or header member), DESCRIPTIVE line unless a PDB set has it. Tier C.
- Example: 0x00C1B9E0, self `GetFloatTLX@CGraphicFrameData` (a propagated label in the libpk range), two callers bind `GetPitch@CSoundPlayParameters` from libpk/CSoundPlayParameters.h.
- Falls back to hand: the instance's copies must read IDENTICAL in 6b; size-TU callers.

### R3c_UNIFY_TO_HEADER_SELF: the reverse. 67 [3]
- The self is header-made and unique; callers spell it from local models. Callers move onto the header. Tier C.
- Hand case found in VERIFY20: 0x0042AB01, where the caller binds `??0list` to the `_List_base` ctor's address. That is an inlining difference in the caller, not a spelling.

### R3b_UNIFY_TO_SELF: neither side header-made, self unique. 423 [10]. Tier D after the hand check
- First cut: respell the callers to the self. 392 of these are group 2.
- Hand check of six sample rows (VERIFY20 rows 21-26): the direction was right in 2 (both are caller ports), wrong in 2 (0x004B8770: the callers' `vector<CCharString, allocator>` is the STLport form and the self's is a local model; 0x0075BB00: STLport's `_M_fill_insert` is protected, the caller's `IAE` is right and the self's `QAE` wrong), and undecidable in 2 (const / non-const iterator instances, byte-identical pointer copies over different element types).
- So no rule picks the side. The table gives an agent both spellings, the probe line and the twins; a person or agent decides. Only 2 of 423 would be rename-only even with the direction given.
- A rule that might recover part of it (not built): compile the STLport / shared header instance once per spelling and read which spelling the real header emits.

### R8b_BINDER_STANDIN: callers' made-up spelling, self is a shared stand-in. 269 [7]
- The self takes the callers' spelling. 72 are rename-only (tier B). 197 change form (0x00C466B0: `_Forward` to an `operator==`), so the self row is rewritten or the callers are retyped: tier C2.
- 245 of the names carry an address, 4 carry `Unproven`.

### R8c_BINDER_MODEL: callers' local-model spelling, self made-up. 515 [11]
- 17 rename-only (tier B), 498 change form (free stand-in to a destructor, `_M_clear`, a member template): tier C2.
- As R8b; the callers' name looks real (e.g. `??$GetDef@VCSoundThemeDef@@@CDefinitionManager`) but only the caller's author vouches for it. DESCRIPTIVE line, basis `one-source:caller-binding`.

### R9_UNIQUE_STANDIN: no name evidence. 2,159 [40]
- Test: none of the above; the self is shared with other addresses.
- 2,149 have no landed binder of their spelling: the fix is one row edit. See REPORT.md section "R9" for linkage and naming options.
- Ruling: needs a new ruling (generated address-suffixed descriptive stand-ins).

### R10_NOT_SELF (61 [2]), R10b_SELF_COPY (1) and R11_BOTH_HEADER_DIFFER (26 [2]): hand
- R10b: an R3-family row where the probe's break is on the self spelling only (a copy elsewhere defines it); respelling callers would clear nothing.
- R10: self and binders agree and are unique; the break is a non-row copy (header instance, caller copy, C decoration). R4b declaration edit or a home question.
- R11: self and a caller both compile from shared headers and still differ (const / iterator types): one side's types are wrong.

## The 52 families (`FAMILIES.tsv`, every member run, 2,305 addresses)
- 25 families take R9 for 90 % or more of their members: all the unreferenced helper families (Reset@AutoTinyCountedHandle 165, Release@CIVCP 130, CTCCarryable_OnKill 135 at 90 %, OnInitialActivate 37, AddChildPrimitive 31, Adopt@CIVCP 19, ...), the no-RTTI table slots (`_Compare@8` 85, Run@T 49, Do@T 30, GetAddr@T 41, Get@T 123) and the deleting-destructor stand-ins (CLandscapeBackgroundPatch_vector_deleting_destructor 199 at 92 %, VecDel@T 166, VecDel@Slot 46).
- 1 family takes R1 whole (`??_GCIVCountedPointeeBase` 14), 1 takes R8b (BuildTreeArray 11), 1 takes R8c (DoublyLinkedList_InitializeEmpty 10).
- 24 are mixed. The called families split by what their callers bind: `??1T` 161 = R8b 136 + R8a 20; CActiveFile_OnReadFinished 67 = R9 27, R8b 11, R8c 10, R2 9, R4 7; `_Forward` 43 = R9 14, R2 9, R8b 9, R8a 7.
- A family is a shape cluster, not a function: the 199 CLandscapeBackgroundPatch rows have 4 body shapes, Release@CIVCP has 95, VecDel@T 73. No family takes one name recipe. Every family does take the same edit form per recipe.
- The deleting-destructor families are the one place where more names can be had: 159 + 102 + 47 members sit in no-RTTI tables. R1b names only 23 because most tables are stored by rows whose own class name is made-up (`CVtable_012b2fb8`).
