# NFB2 hand-back (2026-12-08, held whole): the SalSw stand-in respell wave

Agent NFB2 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB2.md`) landed nothing. Before porting, it rebuilt the wave's one-name closure by
address from retail's code references and the relocations of all 116 CODAApi.lib Release objects (`AGENT_CLOSURE.tsv`, 50 lines). The wave is at
least ~40 landed rows, not NFB1's ~20 (`runs/buf/README.md`, `runs/buf/evidence/RETAIL_REFS_BY_FUNCTION.txt`), and it crosses the brief's header
set at engine/CSalBaseVoice.h, the folded destructor 0x00C3E4C0 and CSalOpenALVoice::Update 0x00C73050. The closure lists B's 0x00C5B7C0 as a user
only; it stays B's.

Staged and held (not landed):
- `held/bufstage`: 0x00C5CF00 Add, 0x00C5CF20 Remove, 0x00C5CFD0 ZeroChannel, 0x00C5CEA0 Invalidate on engine/CSalSwBuffer.h; MATCH, test PASS,
  strict and non-strict, existing opt-ins only; their deletes in `TABLE_CHANGES_STAGED.tsv`.
- `held/voice`: 0x00C5AF50 `?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z` RELOCATION_MATCH PASS strict (needs FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23),
  with exactly the alias warnings option (b) would bind.

## Rulings (coordinator)
1. **R-NFB2-1: (a), the whole closure as one unit.** Stacked staged runs on a cumulative overlay, nothing landed until the closure is whole,
   with the header set widened to engine/CSalBaseVoice.h (add-only; H-NFB2-1 granted: a default-ctor declaration for 0x00C59BA0) and the
   CSalOpenALVoice header. Not (b): its alias lines put a second spelling on 0x00C5CF00, 0x0143BF68 and the rest, the multi-name state R-NFB1-1
   rejected; an exception to one-address-one-name is the owner's to grant. Not (a0) on the coordinator's authority: EXTRA_RULES' accepted
   RELOC_NAME case is a wrong propagated label on a vendor callee, not landed stand-in selves.
   - **Early unblock check (bounded):** the next agent first tests whether the three voice rows grade strict MATCH / PASS as CSalSwBaseVoice
     members while referencing only spellings landed today (no alias line, no RELOC_NAME). Their addresses have no landed caller or binding.
     If that needs new row-local stand-in models or fails the strict gate, it stops, and the (b) question goes to the owner.
2. **R-NFB2-2: accept the forced self flips; no friend opt-in.** The access letter is part of the SDK symbol (`m_ProcessBuffer` private `0`,
   `m_FormatBuffer` protected `1`). The four static-storage rows are re-authored as the SDK static definitions.
3. **R-NFB2-3: deferred, not blocking.** 0x00C3E4C0's spelling waits for the owning class of each non-buffer unwind (01215208 / 01216168 /
   012161f8); then the ICF precedent applies (one self, binders). Staged bindings of `??1CSalSwBuffer@@UAE@XZ` to the fold are fine meanwhile.
4. **Gates added for the wave:** vtgate2 / vtmi on the voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B8AE0 / 0x012B5D70 first (to size the closure),
   and a read-only regrade of B's 0x00C5B7C0 draft against the cumulative overlay at the end. Every header change stays add-only.

B's 0x00C5B7C0: 4 of 7 RELOC_NAME warnings remain (ProcessSamples 0x00C5B480, SetNextPlayBuffer 0x00C5B300, ProcessSilence 0x00C5AF50, and the
GetDesc alias at 0x00C3C4A0 that B already accepted).

## Rulings R-NFB4-1..4 (coordinator, 2026-12-08; agent NFB4's questions in `nfb4/AGENT_RULINGS_NEEDED.tsv`)
1. **R-NFB4-1: accepted, as an add-only opt-in in engine/CSalVoice.h.**
   - The opt-in declares retail's slot order (Create, Release, SetBuffer, IsSoftware, Is3D, IsCreated, ...) under
     `#if defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) && defined(FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER)`.
   - The existing branch stays byte-for-byte. ppid must show every current includer identical. Pin moved asserts with `lane_merge/pin_asserts.py`.
   - engine/CSalVoice.h joins the wave's header set.
   - Debt: two slot orders for one class cannot stay. Once the wave lands, every landed voice includer moves to the retail order and the old
     branch is retired, as its own unit.
2. **R-NFB4-2: a split is allowed only along a cut closed under one name. Otherwise (a2) stands.**
   - Option (a1) as proposed ("U1 = definers + their non-voice users") would leave the voice-class binders of U1's respelt addresses on the old
     spellings. That is two names at one address, the state R-NFB1-1 / R-NFB2-1 reject.
   - A unit may land on its own only if every landed caller and every reloc_bindings witness of each address whose spelling it changes is in
     the same unit. Check this by address against CLOSURE.tsv plus a reloc_bindings witness pass.
   - Stand-in spellings the unit does not touch may stay; that is today's state, not a new second name.
   - If no such cut exists, the wave stays one unit, staged across several agent contexts on a cumulative overlay kept in this folder.
   - This amends R-NFB2-1 (a), which was the coordinator's own ruling.
3. **R-NFB4-3: a fact question, so the wave agent's first step.**
   - Run `label_trust.py` on 0x00C59880's self, and check the bytes and every retail reference.
   - If it is an identical-code fold of a real Fable `CObservable::AddExclusiveObserver(long, long)` with the vendor slot, the PDB self stays
     and the SDK `?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z` gets a fold_list.tsv line (the ~CAFile precedent).
   - If the PDB self is a propagated label, the self becomes the SDK spelling, with a descriptive_names line (one-source SDK name).
4. **R-NFB4-4: `??1CSalSwBuffer@@UAE@XZ` is accepted for 0x00C3E4C0, on condition that a port reaches the bytes.**
   - Probe first; NFB4 recorded that no probe was compiled.
   - If reaching retail's body needs ~CCodaObjectBase defined in the same TU, so that a second name lands at or near this address, stop and
     hand that back.
   - The name is SDK-derived. Add a descriptive_names line unless a PDB set has it.
5. **Also for the wave:** slot 19 of the voice vtables has two spellings.
   - B's 0x00C724F0 is `?GetBufferID@CSalOpenALVoice@@MAEHAAVCSalBuffer@@AAI@Z`.
   - A's landed override 0x00C73340 is the descriptive `?GetSampleData@CAudioDeviceOpenAL@@...`. B's notes are in
     `batches/2026-12-08_landing_acctB_b12b16/NOTES_00c724f0.md`.
   - Respell 0x00C73340 to the derived voice's GetBufferID once the 2D / 3D class of 0x012B8D48 is proven.

Not B-blocking. B's EAXSet / EAXGet (0x00C71E10 / 0x00C71E90) do not wait on the wave (COORDINATION_LOG A->B 2026-12-08).

## NFB18 (2026-12-09; files in `nfb18/`, resume point `nfb18/stage/README.md`)
- Landed: `batches/2026-12-09_landing_nfb18_slotleaf{,b}` (16 leaf slot selves onto GameCODA SDK spellings; opt-ins
  FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES, FABLE_RETAIL_CSALSWBUFFER_MOVEFROM).
- R-NFB4-3 answered: 0x00C59880's self is a propagated label in no PDB set (F-NFB18-1), not a fold. It takes the SDK self
  `?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z` with a descriptive line (staged in `nfb18/stage/DESCRIPTIVE_NAMES_STAGED.tsv`),
  landing together with its binder 0x00C5A2E0.
- R-NFB4-1 opt-in FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER is written and ppid-proven (54 same) on the stage overlay only
  (`nfb18/stage/HEADERS/engine/CSalVoice.h`); no landed row uses it yet.
- Stage: the bufdef + queue group is not closed alone (needs binder ports of 12 rows, listed in the stage README); smaller pair cuts exist
  but would put binders on two buffer models, so the next agent does the group as one unit. Not started: step 03, the 0x00C3E4C0 probe
  (R-NFB4-4), steps 04-06, 0x00C5ACB0, the g_OpenAL family, slot 19, the read-only regrade of B's rows.

### R-NFB18-1 (coordinator, 2026-12-09): accepted as best-evidence names
- 0x00C3F450 -> `?IsCreated@CSalBaseVoice@@UBE_NXZ` (slot 6) and 0x00C3F460 -> `?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z` (slot 3).
- Basis: each is the same entry at that slot in all five voice vftables (and the OpenAL voice tables), and every other slot of those tables
  matches the SDK's override pattern; the bodies differ from SDK 2.10 because the native classes are a fork (F-NFB18-2). A name that rests
  on slot position is a layout-predictor name under the owner's best-guess rule (2026-11-25): it lands with a descriptive_names line whose
  basis says `slot-position (SDK 2.10 fork; body differs)`, so later evidence can correct it.
- Both rows close alone (no code reference, no binding, leaf); they may land as their own small run or with step 03, whose vftable emitters
  spell slots 3 and 6 from the header.

### R-NFB19-1 (coordinator, 2026-12-09): accepted, as R-NFB18-1
- 0x00C44270 takes the SDK `?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z` as a best-evidence name: structure, size class and caller set
  (Advance 0x00C44320; the second retail caller at 0x00C35A6C lies in the unlanded 0x00C35A60, not in 0x00C35A10 as first stated) are the SDK pair's; the one difference is the ref-count release, which the native
  fork does through the buffer-level helper 0x00C3C5F0 instead of the inline CCodaRefCounter::DecRefCount. Descriptive line, basis
  `one-source:gamecoda-sdk (native fork; ref-count release through 0x00C3C5F0)`.
- 0x00C3C5F0 keeps its landed self unless a source names it; no SDK spelling is invented for a helper the SDK does not have.

## Ruling R-NFB19-2 (coordinator, 2026-12-09; NFB19's R-NFB4-4 probe, `$S/w23/agentNFB19/evidence/R-NFB4-4_probe_00c3e4c0.txt`)
**Accepted; this closes R-NFB2-3.**
- **Self:** 0x00C3E4C0 takes `??1CSalSwBuffer@@UAE@XZ` as a best-evidence name, with descriptive basis `one-source:gamecoda-sdk (inline pick-any dtor)`.
- **Evidence for the self:**
  - Under the existing NF404 opt-in FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR, `~CSalSwBuffer() {}` gives retail's 7 bytes.
  - SDK 2.10 carries the same 7-byte pick-any COMDAT in three objects.
- **Pick-any COMDATs:** the copies the TU also emits (`??1CCodaObjectBase`, `??_GCCodaObjectBase`, `??_7CCodaObjectBase`) are accepted as pick-any symeq copies (T3 debt), as in the NF404 precedent rows. They are not new selves and must stay symeq in pk.
- **Non-buffer unwinds** (0x01215208 / 0x01216168 / 0x012161F8) follow the ICF precedent: one self, with binders. A later owner adds its own spelling as a further table line to 0x00C3E4C0, so nothing waits on those owners.
- **Follow-up:** 0x00C3C840's landed self `??_GCVtable_012b5868` is a placeholder-style name. Its vtable 0x012B5868 is `??_7CCodaObjectBase@@6B@`, so it should become `??_GCCodaObjectBase@@UAEPAXI@Z` (SDK one-source) in a small run of its own if cheap.

### R-NFB22-1 (coordinator, 2026-12-09): accepted, as R-NFB18-1
0x00C5A5B0 keeps `?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z`, but its basis in descriptive_names.tsv is now
`slot-position (SDK 2.10 fork; body differs)`: the SDK body is 235 bytes, retail 250, and they differ from the first bytes. The name rests on
slot 23, the ProcessSamples call and the m_FormatBuffer access. The other five names NFB22 landed keep `one-source:gamecoda-sdk`; their notes
now carry the body comparison (0x00C59860 byte-identical; the other four the SDK length with 3 to 5 differing displacement bytes).

### NFB22 (2026-12-09): step 03 done except the ctor unit; step 04 started
Landed: `batches/2026-12-09_landing_nfb22_{flipa,flipb,srcv,cur}` (10 rows). Resume point: `nfb22/stage/README.md`, then `nfb22/AGENT_NOTES.md`.
Held: ctor 0x00C5B1A0 (with funclets 0x012162F0 / 0x012162F8 and 0x0143C5C0 / 0x0143CBC0): its vftable emitter needs 10 more CSalSwBaseVoice
selves (dtor, ??_G, Create, Release, PlayQueue, Update, SetPlayBuffer, InitParams, Mix, StartRunOut) and 22 at the CSalBaseVoice / CSalVoice
level; it is the last emitter of the stand-ins g_mixRing / g_monoRing. Not started: the rest of steps 04-06, 0x00C5ACB0, the g_OpenAL family, slot 19.
Flags: F-NFB22-1 seven rows still declare an unused `extern g_mixRing`; F-NFB22-2 0x00C5C290 fits `?InitPlay@CSalSw2DVoice@@MAEXXZ` (waits on
the 0x00C5CE00 cut); F-NFB22-3 0x00C3C4A0 still has four spellings.

### R-NFB23-1 (coordinator, 2026-12-09): same instruction sequence keeps the SDK basis
A body with the SDK's exact instruction sequence whose length differs only by disp8 v disp32 encodings and padding (Mix 0x00C5B0F0, 116 v 119
bytes; CalcParams 0x00C5ACB0, 653 v 662; later InitParams 0x00C5BD00, 200 v 203) keeps `one-source:gamecoda-sdk`. The note must say so.
`slot-position (SDK 2.10 fork; body differs)` is for a body whose instructions differ (R-NFB18-1, R-NFB22-1).

### R-NFB23-2 (coordinator, 2026-12-09): accepted
A run may carry a descriptive_names line for an address that is not one of its rows when the run leaves that address with one bound name
(0x00C5ACB0 CalcParams, nfb23_swleaf). The line is per address, not per row.

### NFB23 (2026-12-09): steps 04-05 partly done; the ctor unit still held
Landed: `batches/2026-12-09_landing_nfb23_{swleaf,bvleaf,bufsz,create}` (13 rows plus a calls-only port of the held ctor). Resume point:
`nfb23/stage/README.md`, then `nfb23/AGENT_NOTES.md`; slot state in `nfb23/evidence/SLOT_STATE_after_nfb23.tsv` (33 of 50 slot targets named).
Held: ctor 0x00C5B1A0 (closure in `nfb23/AGENT_HELD.tsv`). Still open at the two base vtables: ??_G 0x00C3F5A0 / 0x00C3F470, Create 0x00C5A1D0 /
0x00C596E0, Release 0x00C5A1F0 / 0x00C59710, InitParams 0x00C5BD00, the destructors 0x00C3F490 / 0x00C3F3D0, plus 0x00C59BA0, 0x00C6B9A0 and
binders 0x00C3F600 / 0x00C3F760 / 0x00C555E0.
Not started: the InitParams cut (0x00C5BD00 with 0x00C551D0 / 0x00C5C2D0), the Create pair (with 0x00C556E0 / 0x00C5C1B0 / 0x00C72930), InitQueue
0x00C59BC0 (F-NFB23-1; cut 00c59bc0 / 00c5b250 / 00c72fe0), F-NFB22-3, six F-NFB22-1 rows, 0x00C5ACB0's own re-author, the g_OpenAL family, slot 19.
### R-NFB24-1 (coordinator, 2026-12-09): 0x00C72600 is A's row; a calls-only port is allowed
Correction of an earlier line here: 0x00C72600 (the other caller of 0x00C59BA0) IS a landed A row (`rebuild/src/compiled/00/c7/C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp`,
`batches/2026-11-24_landing_nf383_b1`); it is not in UNMATCHED_ROWS and no acctB batch has it as a row (B's
`batches/2026-12-08_landing_acctB_b12b16/NOTES_00c724f0.md` only mentions it). The ctor unit may port it calls-only (self unchanged; only the
base-ctor spelling moves), with a read-only regrade of B's 0x00C724F0 afterwards.
B's 0x00C5B7C0 / 0x00C724F0 / 0x00C71E10 / 0x00C71E90 regraded read-only with all four runs stacked: unchanged.

## NFB24 (2026-12-09, finished): initp, createp, initq, objctor landed; the ctor unit is still held
Hand-back in `nfb24/` (AGENT_NOTES.md, AGENT_FLAGS.tsv F-NFB24-1..10, AGENT_HELD.tsv, stage/ with the unproven header overlays and the
compiled probe of the six core bodies, evidence/CTOR_PROBE.txt). The Release / dtor / ctor unit (about 25 rows around 0x00C5B1A0) was not
started as a run. It needs: T3 nf370 narrowed (below), T3 lines nf285 / nf334 / nf445 read, `FABLE_RETAIL_CSALVOICE_PURE_SLOTS` widened to every
`__purecall` slot of 0x012B8F78, a header home for the inline empty `~CSalSwBuffer`, ppid for four staged headers, and a lookup of the unit
rows in the acctB batches.

Rulings (coordinator, 2026-12-09):
- **R-NFB24-2:** 0x00C5C1B0 keeps `slot-position (SDK 2.10 fork; body differs)`. R-NFB23-1 covers encoding-length differences only; a
  different instruction count (six gain channels v four) is a body difference.
- **R-NFB24-3:** write the release test in line in the two destructor rows. No name is invented for an inline no source names.
- **R-NFB24-4:** the `friend class CSalBaseVoice;` opt-in on CCodaSource.h is accepted (CSalBuffer.h precedent).
- **R-NFB24-5:** a row under a T3 hold does not land, calls-only or not. But the nf370 identity question is answered for 0x00C596A0 by the
  byte-identical SDK `??0CSalVoice` COMDAT (F-NFB24-6): the next run may respell it `??0CSalVoice@@QAE@XZ` (one-source:gamecoda-sdk, descriptive
  line) with its calls-only port, and at that landing the nf370 line is narrowed to 0x00C3F600.
- Open debts: F-NFB24-7 (stale `??_7CMorphAction_00c3dde0@@6B@` line; listener-class respell cut), F-NFB24-10 (0x00C33100 is the out-of-line
  `??3CCodaObjectBase@@SAXPAX@Z` copy; respell with a table line), F-NFB24-1 / -9 (declaration-only leftovers in four stand-in rows).

## NFB25 (2026-12-09, finished): salvoice and delobj landed; units U1 / U2 still held
Hand-back in `nfb25/` (stage/README.md is the step list for U1 and U2; evidence/IDENT_00c3f600_00c3f760.txt). Landed:
`batches/2026-12-09_landing_nfb25_{salvoice,delobj}`. Not started: U1 (Release pair, both destructors, `??0CSalBaseVoice`, eight binder
ports) and U2 (the Sw ctors).

Rulings (coordinator, 2026-12-09):
- **R-NFB25-1:** 0x00C3F450 is `?IsCreated@CSalVoice@@UBE_NXZ` (slot 6 of vftable 0x012B8F78); corrects the class of R-NFB18-1's name.
- **R-NFB25-2:** a T3-held row takes no port, calls-only or not, until its identity is settled with evidence.
- **R-NFB25-3:** when 0x00C59BA0 is respelt, 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 become thin rows of it and
  `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` is retired.
- **R-NFB25-4:** (a) T3 nf370 (0x00C3F600) and nf334 (0x00C3F760) are released for the U2 cut on the IDENT evidence: 0x00C3F600 is the
  byte-identical SDK `??0CSalSwVoice` COMDAT; 0x00C3F760 stores vftable 0x012B5D70 whose slot 1 is the landed `?Create@CSalSw2DVoice`. The U2
  run carries both T3_PULL lines. (b) Basis: 0x00C3F600 `one-source:gamecoda-sdk`; the EH-framed 0x00C3F760 / 0x00C555E0 take
  `slot-position (SDK 2.10 fork; body differs)` with a note that the class comes from the vftable they store.
- Landing notes: an open agent claim that names a row address makes land_check hold the row (claims are now written without addresses);
  CATALOG_CHANGES flags are applied after the pre step, before the land step (a flag set earlier reads as a stale payload).

## NFB26 (2026-12-09): unit U1 landed as `batches/2026-12-09_landing_nfb26_u1`; U2 not started
Hand-back in `nfb26/` (AGENT_NOTES.md, stage/README.md with the U2 resume steps). Rulings (coordinator):
- R-NFB26-1: EH-framed destructors of the family (0x00C3F3D0, 0x00C3F490, 0x00C55130) and their deleting forms take basis
  `slot-position (SDK 2.10 fork; body differs)`; SDK-identical bodies take `one-source:gamecoda-sdk`.
- R-NFB26-2: forwarders 0x00C564B0 / 0x00C56850 / 0x00C568E0 / 0x00C3F630 are implicit derived destructors; they go with the classes of U2, held until then.
- R-NFB26-3: T3 nf445's header line stays, annotated: a row that defines FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER may name SetBuffer / Release through CSalVoice.h.
- Landing rule learned: a header change that retires a macro a landed row still defines is installed after land_check pre (see the batch README).
Successor: agent NFB27 (`BRIEF_NFB27.md`).

## NFB27 (2026-12-09): unit U2 landed as `batches/2026-12-09_landing_nfb27_{u2a,u2b,oal}` (32 rows)
Hand-back in `nfb27/`. Rulings (coordinator): R-NFB27-1 (add-only opt-in on a header carrying B's opt-ins, with includer proof and a log line),
RN-NFB27-1 / -2 (slot-position basis for the ProcessReverbMix names and compiler-generated OpenAL members), RN-NFB27-3 (T3 rename2 lines of
0x00C56860 / 0x00C56CD0 set aside for a calls-only port), RN-NFB27-4 (second opt-in accepted). pk waiver kinds for this family are listed in
the u1 / u2a batch READMEs. 0x00C72600 is `??0CSalOpenALVoice`. Open: the OpenAL 2D / 3D class cut, 0x00C54F30, 0x00C5CA00 (no row), scope 3.
Successor: agent NFB28 (`BRIEF_NFB28.md`).

## NFB28 (2026-12-09)
Four runs, 16 rows, all landed: `batches/2026-12-09_landing_nfb28_{oal23,oal2d_gb,mix3d,oalv_gpc}`. Hand-back in `nfb28/` (stage/README.md has
the resume steps and three traps). Ruling RN-NFB28-1: the two OpenAL `??_G` take basis slot-position (as R-NFB26-1). Corrections to earlier
flags: the 3D implicit destructor is 0x00C568E0 and the 2D one 0x00C56850; F-NFB27-1b was wrong (the 2D table has 20 slots; 0x00C56E40 is slot 0
of the next vftable 0x012B8D98, class unknown, F-NFB28-2). oal23's pk stage had 18 findings of the known waiver kinds (batch README).
Open: CSalOpenALVoice slots 1 / 2 / 8 / 9 / 11 / 14, the CSalOpenAL platform class cut (F-NFB28-1), 0x00C4E1B0 (F-NFB28-4), debt D-NFB28-2
(mixer kernels, behind B's 0x00C6AD10), scope 3 of BRIEF_NFB26. Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB29.md`.

## NFB29 (2026-12-09)
Six one-row runs, all landed: `batches/2026-12-09_landing_nfb29_{stop,spc,pq,create,release,update}` (every open A slot of `??_7CSalOpenALVoice`
0x012BEE40). Hand-back in `nfb29/`. Ruling RN-NFB29-1 (coordinator): a body that is the SDK's instruction sequence once the compare is bounded
to the row length takes basis `one-source:gamecoda-sdk`; Update keeps that basis. NFB28's "Update body differs" was a tool artefact (the compare
ran past the unpadded row end), so earlier `body differs` verdicts on unpadded rows need an audit (F-NFB29-1; first scope of BRIEF_NFB30).
The agent's corrected run READMEs and the three-emitter slot proof were copied into the batch records after landing.
Open: debts D-NFB29-1 (0x00C72E00 / 0x00C72C40 through row-local binders) and D-NFB29-2 (row-local platform model), the CSalOpenAL platform
class cut, 0x012B8D98, 0x00C4E1B0, scope 3 of BRIEF_NFB26. Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB30.md`.

## NFB30 (2026-12-09)
Three runs, 10 rows, all landed: `batches/2026-12-09_landing_nfb30_{calc,pause,play}`. Hand-back in `nfb30/` (stage/evidence has
SDK_PLATFORM_NAME_LEADS.tsv, 52 rows of shape classes, not names). The audit F-NFB29-1 changed nothing: all 34 landed `body differs` rows give the
same verdict bounded to the row (`batches/2026-12-09_landing_nfb30_calc/SDK_COMPARE_AUDIT.tsv`).
Rulings (coordinator): RN-NFB30-1 accepted: a row may include engine/CSalOpenALVoice.h to reach engine/CSalOpenAL.h (a direct include cannot be
graded through a header overlay; the one-line fix of that header is B's to make, flagged F-NFB30-5). RN-NFB30-2 accepted: a header inline under
the real SDK name beside a stand-in self row is allowed as stated debt (D-NFB30-3) until the row is respelt.
Rule for the rest of the platform cut: size runs by caller, not by member (the verifier refuses one address under two spellings in a row).
Open: vftable 0x012B8C18 and its slots, the remaining CAudioContext rows, 0x00C4D740 / 0x0143BDB0 respells of the remaining callers,
0x012B8D98, 0x00C4E1B0, scope 3 of BRIEF_NFB26. Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB31.md`.

## NFB31 (2026-12-09)
Six runs, 17 rows, all landed: `batches/2026-12-09_landing_nfb31_{ool3,src3,lst3,eaxa,eaxb,alc2}`. Every row is a self-only respell of a landed
`CAudioContext_*` row onto its `CSalOpenAL` SDK name (basis one-source:gamecoda-sdk). Hand-back in `nfb31/` (stage/README.md has the ordered
next work; stage/evidence/PLATFORM_CALLER_TABLE.txt the caller table). Debt D-NFB30-3 is ended for three rows (0x00C57550 remains); D-NFB31-1:
0x012BEEA0 keeps two spellings until 0x00C56D70 is ported.
Rulings (coordinator): RN-NFB31-1 accepted (per-member `_OUTOFLINE` switches, four wrapping B's inlines unchanged in `#else`). RN-NFB31-2 is B's
to answer (one consolidated named entry-point branch on engine/CSalOpenAL.h; asked in the log); until then one add-only macro per run.
RN-NFB31-3: 0x00C4D9B0 is not B's (not unmatched, in no acctB batch or pool, landed 2026-11-08); A may port it with 0x00C56420. RN-NFB31-4
accepted (compile-and-read proof of an out-of-run rewitness target).
Corrections: F-NFB31-2 the agents' inherited ownership check was vacuous on its acctB leg (fixed; the coordinator's retro-check of 127 rows is in
`batches/2026-12-09_landing_nfb31_ool3/README.md`); F-NFB31-8 the first GATES.txt of eaxa / eaxb named the wrong symbols on their pk EQ lines
(the agent's corrected text is kept as AGENT_GATES.txt in those two batch records).
Open: SourceStop pair, 0x00C4D740 self, SetCaps, the virtual slots and vftable 0x012B8C18, the buffer / error unit (about 17 rows, one run),
the create / release unit, 0x012B8D98, 0x00C4E1B0, scope 3 of BRIEF_NFB26. Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB32.md`.

## NFB32 (2026-12-09)
Five runs, 9 rows, all landed: `batches/2026-12-09_landing_nfb32_{stop,gpa,caps,vs1,vs2}` (SourceStop and its caller, ALGetProcAddress, SetCaps,
SetHeadroom / ProcessStart / ProcessEnd, the virtual EAXSet / EAXGet). Hand-back in `nfb32/` (stage/README.md resume steps; stage/evidence has
SLOT_MAP.txt and the create-unit SDK compares). Four default-off macros on engine/CSalOpenAL.h, none wrapping a line B wrote.
Rulings (coordinator): RN-NFB32-1..3 answered at landing (mention-only ownership; slot-position names for ProcessStart / ProcessEnd; two macros
in run stop). RN-NFB32-4: the 27 unresolved entry-point slots take the SDK's member names if the SDK debug library's CodeView lists them
(research first; basis one-source:gamecoda-sdk), else offset-named pointers listed as descriptive; the one-macro layout that wraps B's opaque
lines is the same question as RN-NFB31-2 and waits on B. RN-NFB32-5: the friend-line form (add-only, under the unit's macro) until B says
which class 0x00C4D9B0 belongs to.
Findings: F-NFB32-1 retail 0x00C55850 (SDK-identical `CSalOpenAL::EAXErrorToCRESULT`, 70 bytes, no call site) has no manifest row; F-NFB32-2
g_SalCaps 0x0139C988 is bound under six spellings and interior fields under others; F-NFB32-3 0x012B8D98 is not CSalOpenALReverb.
Not checked: run gpa relabelled a row with 119 call sites and no caller binding the stand-in spelling was regraded afterwards (the table
line they bind is unchanged).
Open: the create / release / vftable unit (about 23 rows; waits on B for the layout), the buffer / error unit (about 17 rows, one run),
0x012B8D98 / 0x00C56E40 / 0x00C56D60, 0x00C4E1B0, scope 3 of BRIEF_NFB26. Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB33.md`.

## NFB33 (2026-12-09)
One run, 17 rows, landed: `batches/2026-12-09_landing_nfb33_buf` (the buffer / error unit: eleven CSalOpenAL members and six caller ports).
Hand-back in `nfb33/`; stage/evidence has SDK_SLOT_MEMBERS.tsv (the SDK Debug library's CodeView: all 68 data members of CSalOpenAL with
offsets and the retail differences), SDK_CSALOPENAL_METHODS.tsv, GPA_CALLERS_REGRADE.txt and DS_OUTPUT_CLASS_LEADS.tsv.
Rulings (coordinator, in the batch README): RN-NFB33-1 accepted (Suspend / Resume, SDK body plus one store), RN-NFB33-2 accepted
(GetEnumValue is a style guess, retail-only slot +0xEC), RN-NFB33-3 accepted until B answers (ten macros; friend line and m_nRefCount only
under the macro). RN-NFB33-4 (a new header engine/CSalOutputDs.h deriving from B's CSalOutput, and a name for vftable 0x012B8ED4) is put
to B in the log; the successor builds the cut in its work dir meanwhile. RN-NFB32-4 naming half is answered by SDK_SLOT_MEMBERS.tsv.
Check for run gpa: 20 landed rows regraded, 20 of 20 match non-strict; strict shows 7 LEAF_MISMATCH from truncated Leaf lines (inferred not
caused by gpa: one non-binder control shows the same).
Leads (bounded compares, nothing built): 0x012B8DF8 = `??_7CSalOutputDs@@6B@`, 0x012B8D98 = `??_7CSalOutputDsReverb@@6B@`, 0x012B8ED4 a
retail-only CSalOutput subclass; about 17 rows plus T3 pulls (nf372, nf404).
Open: the DS output cut, 0x00C56D70 (D-NFB31-1), the 0x00C4E1B0 class (F-NFB28-4), the remaining binders of the stand-in GetProcAddress
spelling outside the create unit (0x00C57B60, 0x00C57C90, 0x00C71820, 0x00C72620), the create / release unit (waits on B), scope 3 of
BRIEF_NFB26. B's unmatched 0x00C72D00 calls 0x00C4DBE0-family members and must bind the CSalOpenAL spellings when authored (told to B).
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB34.md`.

## NFB34 (2026-12-09)
Five runs, 8 rows, landed: `batches/2026-12-09_landing_nfb34_{d70,q2,rvb,rel,ip}`. d70 respells the EAX buffer property-set datum
(0x012BEEA0, ends D-NFB31-1); q2 / rvb / rel / ip port seven callers off the row-local `CAudioContext::GetProcAddress` stand-in onto
engine/CSalOpenAL.h (one add-only macro, `FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE`). Hand-back in `nfb34/`.
Rulings (coordinator): RN-NFB34-1 accepted (three rows beyond the brief's list, found by the compiled census). RN-NFB34-2: no. 0x00C3EC80
is the target of T3 rename2, so it stays held (RN75-3); the successor resolves rename2 as its own run first, and the constructor run takes
the caller only after that, else it leaves the stand-in constructor lines tabled. RN-NFB34-3 accepted (as RN-NFB33-3).
RN-NFB33-4: B has not answered. The DS output cut touches no B row and no B file (a NEW header engine/CSalOutputDs.h that includes B's
engine/CSalOutputKS.h unchanged), so the successor builds it; the coordinator checks at landing that B's branch has no file of that name.
Pre-flight result: the cut is 18 rows; retail orders the CSalOutputDs members m_pDsBuffer +4, m_pDs +8, m_outputOffset +0xC,
m_outputBufferSize +0x10, m_outputFrameSize +0x14 (differs from the SDK). Name-collision check needed against def76's display-manager
respells (`??1CDisplayManager`, `??_7CDisplayManager` stand-ins in the cut).
Open: 0x00C880A0 (last binder of the stand-in outside the create unit, D-NFB32-1), the DS output cut, 0x00C4E1B0, scope 3 of BRIEF_NFB26,
the create / release unit (waits on B). Not clean: the eight rows keep stand-in classes and descriptive selves; relsym shows one undefined
`?v00@CAudioContextBase_00c71cf0@@UAEXXZ` on 0x00C71CF0 at HEAD and after; stale comments in 0x00C57C90 / 0x00C72AF0 (D-NFB34-5).
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB35.md`.

## NFB35 (2026-12-09)
Four runs, 25 rows, landed: `batches/2026-12-09_landing_nfb35_{csd,ds1,ds2,ds3}`. csd resolves T3 rename2 (0x00C3EC80 =
`CSalPlatform::CreateSwDirectSound`, descriptive); ds1..ds3 are the 18-row DirectSound output cut on the NEW header engine/CSalOutputDs.h
(GameCODA CSalOutputDs / CSalOutputDsReverb with the retail member order, proven by compile; B's headers unchanged) and resolve T3 nf372 and
nf404. Hand-back in `nfb35/`.
Rulings (coordinator, in the batch READMEs): RN-NFB35-1 accepted (0x00C53260 in ds1). RN-NFB35-2: ds1's two GUID data lines stay as landed.
RN-NFB35-3: the class name of vftable 0x012B8ED4 is decided with its own cut (proposal `CSalOutputOpenAL`, style). RN-NFB35-4 accepted
(style resolution of nf404 after a reference census). RN-NFB35-5: csd's 7 and ds3's 3 pk findings waived with byte evidence (by-name
artefacts of renamed EH functions; precedent wfm4_eax). RN-NFB35-6 accepted (/Ob1 on 0x00C56D60; the unit's other three rows in a follow-up).
Finding worth a tool fix (F-NFB35-1): the landing pk stage compares copies by name, so every respelled EH function shows its own
`__ehhandler$` as gained and funclet rows read bogus addresses; the agent's tools/pkland.py mirrors the stage for pre-landing checks.
Open: 0x00C880A0, the 0x00C4E1B0 class port, the 0x012B8ED4 class cut, leads `??1CSalOutput` = 0x00C56E60 and `??_GCSalOutput` likely
0x00C572D0 (no table line yet), 0x00C56EC0's class is `CSalWaveFormatExtensible` in the SDK, the /Ob1 follow-up (D-NFB35-5), stand-in file
names (D-NFB35-6). No successor started (one agent at a time, owner 2026-12-09); next brief `pending/2026-12-06_alloc_factories/BRIEF_NFB36.md`.

## NFB36 (2026-12-09)

Agent NFB36 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB36.md`, wt_BEH69) closed four runs; all four landed:
a3d (0x00C880A0 -> `CSalOpenAL3DVoice::CalcParams`, SDK name; add-only opt-in `FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST` on
engine/CSalOpenAL.h; the last `?GetProcAddress@CAudioContext` binding outside the create unit is gone), sld (0x00C4E1B0 ->
`CSalOpenALBuffer::SetLocalDesc`, 0x00C4DE00 -> `MakeStereoBuffer`), cso (the CSalOutput destructor pair 0x00C56E60 / 0x00C572D0, add-only guard
`FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY` on engine/CSalOutputKS.h, both nf404 T3 lines rewritten) and ob1 (/Ob1 on the unit's other
three rows). Stage, notes and resume steps in `nfb36/` (`nfb36/stage/README.md`).
Rulings (coordinator): RN-NFB36-1 accepted (ob1's /Ob1 follows RN-NFB35-6). RN-NFB36-2 accepted (cso's per-TU decl-only guard, the landed
KSPIN_DTOR_DECL_ONLY pattern).
Open: item 5, the OpenAL create / release / vftable unit (about 23 rows; A decides the CSalOpenAL layout from NFB33's SDK_SLOT_MEMBERS.tsv);
D-NFB36-3 (0x00C56EC0 -> CSalWaveFormatExtensible, binder 0x00C57140; the 0x012B8ED4 class cut, CSalOutputOpenAL, style); F-NFB36-1
(0x0143BDB0 carries two names: 4 rows still bind ?g_AudioContext, the rest g_OpenAL). Agent work paused by the owner after this run
(2026-12-09); no successor started.
