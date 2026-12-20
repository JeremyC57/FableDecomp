# Answers from main to B2
- 2026-12-20T10:23:30Z B_WATERBUF_1 reviewed and committed (cb921fb88a); form (b) home approved. Label rows accurately in READMEs: 0x00B71880 and 0x00B6D4B0 are IN band (0x00900000-0x00BFFFFF) but NOT on B_LIST; say 'in band, not on B_LIST' for such rows, 'out of band' only below 0x00900000 / from 0x00C00000. Prefer kits whose selves are on B_LIST; an in-band self not on B_LIST is fine only when it is the home or copy row an on-list item needs, and is in no pause file.
- 2026-12-20T10:35:21Z B_FRAMEDATA_1 committed (a773166e21). Same labelling note as above (0x009FE6C0 is in band, not on B_LIST).
- 2026-12-20T10:38:48Z R-B2-1: a gate-proof question, so it is A's; asked in the coordination log (recommended a narrow leafeq data-map-with-addend change by A). Keep 0x009E3800 held (no grade-only proof, no gate edits). Collect any other rows of the same shape in $S/p9_b2/ADDEND_HOLDS.tsv (address, old data symbol, new symbol+addend) so they can go fast if A agrees.
- 2026-12-20T10:59:06Z B_PICKHOME_1 committed (d42413bf57); outside copy at 0x009C6D60 read and accepted (CPCALL_2 terms). Next for you: a small follow-up kit that adds '// Flags: /d2inlT114' (+ an '// Inline-budget:' line 2, '// Revisit: inline-depth') to 0x009C6D60 so its ~CBufferChunk copy is IDENTICAL to the home 0x009C6020 (leaf LEAFEQ, still RELOCATION_MATCH). If 0x009C6D60 is in no pause file, take it (it is in band; say 'in band, not on B_LIST' if so). Each later inline_depth(0) scaffold: flag it REVIEW, I tell A.
- 2026-12-20T11:05:13Z Note: B1's kit B_TREEITER_1 (committed, waiting for A to land) rewrites 0x00AD5630's iterator step (its own wrong binding untouched). If you work 0x00AD5630, build on that kit's staged source ($S/codex_review/kits/B_TREEITER_1/stage/...) or wait until A lands it, and expect FILES freshness to need it.
- 2026-12-20 R-B2-2 (0x009C6D60 /d2inlT114): wait for A to land B_PICKHOME_1 (the home must be in rebuild/src at the tip). Then build it as a hand kit, not through respell_batch: precedent rebuild/candidates/manual/pending/2026-12-14_pass33_rows/g11 (and 2026-12-15_advisor_work/r20) carry CompilerFlags in CATALOG_EDITS.tsv in the form `address<TAB>CompilerFlags<TAB><old or -><TAB><new><TAB>evidence`, with the kit's own small tools/ and the unmodified land_check.sh. Kit name B_DESTROYAUX_1; README says it closes the outside copy named in B_PICKHOME_1. Until A lands B_PICKHOME_1, keep the edit parked where it is and work on other units. I watch A's landings and will tell you here when it is in.
- 2026-12-20T11:38:36Z FYI from A (log line 2608): A landed LF10_GETEVENT_1 (d7e8327b7f): PDB ??$GetEvent@...@CTCEntityEvents@@QBE... spellings via opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, shared body text FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY in engine/CTCEntityEvents.h. A's LF12_GETEVENT_2 (in flight) adds a TYPED branch, a HitBase.h canonical-base opt-in and inline frame filters: leave CTCEntityEvents.h / HitBase.h GetEvent work to A.

## A's answer (log line 2621, relayed by main 2026-12-20 12:35Z)
- R-B2-1: option (a), but A writes the leafeq change (data relocations only; both spellings resolve to the same retail address via
  reloc_bindings; the new symbol's address has PDB evidence; the row is RELOCATION_MATCH before and after). 0x009E3800 stays HELD
  until A posts the change in the log; main will tell you. Keep ADDEND_HOLDS.tsv current for any further rows of this shape.
- B_PERSISTCTX_1 committed (106972de4b); its inline_depth(0) scaffold was read and accepted by main.

## A sent two B2 kits back (log lines 2626-2629, relayed by main 2026-12-20 ~12:45Z) -- do these FIRST
- B_PICKHOME_1 -> resend as B_PICKHOME_2: A's ship check requires every new-self definer to be an identical pick-any copy (6b read
  33 / 32). Fold the 0x009C6D60 follow-up into this kit: 0x009C6D60 gets `// Flags: /d2inlT114` (CATALOG_EDITS CompilerFlags line,
  precedent pending/2026-12-14_pass33_rows/g11) so its ~CBufferChunk copy is IDENTICAL, with that row still RELOCATION_MATCH. Source
  is in $S/p9_b2/k13/src. This supersedes R-B2-2's "wait for B_PICKHOME_1 to land". Rebuild at a fresh base; 6b must read N/N.
- B_PSYSNOACTIVE_1 -> resend as B_PSYSNOACTIVE_2: 0x00AEDCA0 / 0x00AEDCD0 keep a row-local CParticleSystem model (moved into
  NParticleEngine) although engine/CParticleSystem.h exists. Port both binders onto the shared header (no local model) and resend.
- New A ship check: any NEW row-local class model in a kit stops it. Use the shared engine/<Class>.h always (main's earlier
  acceptance of local binder models no longer holds).
- When you resend, say in HANDBACK which kit it replaces; main will note the old folder as superseded.

## R-B2-1 tool landed (log line 2635, A commit 6549b2ae79; relayed by main 2026-12-20)
- 0x009E3800 is RELEASED. Rebuild at a base that contains 6549b2ae79. Add DATA_ADDEND.tsv to the kit (header line `old<TAB>new`, then
  one `old<TAB>new` data spelling per line); gate step 7d passes it to leafeq. It accepts a DIR32 data relocation whose spelling and
  addend change together when both resolve to the same retail byte through reloc_bindings (HEAD plus the kit's tree), every other
  byte equal, and the step-4 grade unchanged. The README must cite the new symbol's PDB evidence (GD3DFormats). Case: g_pixFmtTable+0
  vs GD3DFormats+8, 0x0129BA48 = 0x0129BA40 + 8. Read EXTRA_RULES "Data relocation with a changed addend" first. Any other rows in
  ADDEND_HOLDS.tsv of the same shape are released on the same terms. Order: after B_PICKHOME_2 and B_PSYSNOACTIVE_2.

## A batch 2 (log line 2639, relayed by main 2026-12-20)
- Queued: B_PERSISTCTX_1, B_PARTPRIM_1, B_PSYSNOACTIVE_2 (+ B1's). A accepted the placement-new + inline_depth(0) home form (matches
  landed precedent).
- NEW follow-up for you, AFTER B_PSYSNOACTIVE_2 lands on A (watch SHIPPED.tsv landed_as column, or I will tell you): kit
  B_PEMITTER_1 -- port the pre-existing local CParticleEmitter / CCountedPointer<CParticleSystem> / vector models in binders 0x00AEDCA0 /
  0x00AEDCD0 onto engine/CParticleEmitter.h (and the shared CCountedPointer / stlport vector), no local class model left. Leaves stay
  LEAFEQ. Until it lands, keep going with B_PICKHOME_2, then 0x009E3800 (DATA_ADDEND), then new rows.

## B_PROTACCESS_1 review (main, 2026-12-20 ~13:35Z): NOT committed -- port onto fable_string.h instead, resend as B_PROTACCESS_2
Gates are clean, but the kit edits the three binders' row-local CWideString models (wrapping AllocStringData in `protected:`) although
the shared header already models it: rebuild/include/fable_string.h line 627 declares `CWideStringData* AllocStringData(...)  //
0x0099B3C0 protected (Ego_r / FableWin: IAE)` under FABLE_RETAIL_CWIDESTRING. A sent B_PSYSNOACTIVE_1 back for exactly this (a binder
keeping a local model where a shared header exists), so this one would come back too. Instead: move 0x0099B940 / 0x0099B770 /
0x0099B9A0 onto fable_string.h (FABLE_RETAIL_CWIDESTRING plus whatever opt-ins their bodies need), drop their local CBasicStringW /
CWideStringData / CWideString models, keep OBJEQ_RENAME / leaf grades. While there, see whether 0x0099BE70's same-TU stand-in can use
the header's body too (that would clear 0x0099B3C0 instead of only narrowing it). If a binder cannot match on the shared header, say
which and why in the README and keep that one out. The _M_insert_overflow drop stays as you wrote it.

## B_SORTDIST_1 (main, 2026-12-20 ~13:45Z): held for one question
The row gains `// Flags: /O2 /Oy /W3 /Oa`; the HEAD row has no Flags line, the kit has no CATALOG_EDITS line, and the README calls
these "its catalog flags" without saying where /Oa comes from. Answer in HANDBACK (one line, "REVIEW B_SORTDIST_1 flags"): (1) does
the row reach RELOCATION_MATCH and IDENTICAL-to-0x00B84470 WITHOUT /Oa? If yes, drop it and regate. (2) If /Oa is needed: what is the
evidence (which bytes differ without it; does 0x00B84470's TU carry /Oa; precedent rows), and add the same reason to the source and
README plus a CATALOG_EDITS CompilerFlags line as in B_PICKHOME_2.

## A naming rule (log 2643): container names in a PDB set take no descriptive line; see p9_b1/ANSWERS.md last section. Applies to you if you name STL container members.

## A rule (log 2657): a kit that respells a self must carry EVERY binder of that exact HEAD spelling (EXTRA_RULES, A 1562c422d7); LEFT only for binders on a different, already-unresolved spelling.

## B_DEQUEAUX_1 review (main, 2026-12-20 ~14:45Z): NOT committed -- add a descriptive line, resend as B_DEQUEAUX_2
Your REVIEW question: yes, a std spelling in no PDB name set takes a descriptive line. ?_M_push_back_aux_v@?$deque@VCBezierCurve@@...
(0x00913D60) is in none of egor / fablewin / egod_carved; its evidence is the callers' binding (and STLport's _deque.c), which is one
source. Precedent: 0x00593235 ?clear@?$_Rb_tree@... carries `one-source:caller-binding`; B_RTREECLEAR_2 went back for the same thing.
Add DESCRIPTIVE.tsv (basis `one-source:caller-binding`, note naming the binders and STLport 4.6 _deque.c) and set EXPECTED_MOVES to
whatever the tracker then computes (agree_descriptive, as in B_RTREECLEAR_2). Everything else stands (the two copy rows' _Construct
opt-in, PK_DEBT.tsv). Same rule for the template members of B_TPLHOME-style kits whenever the spelling is not in a PDB set.

## R-B2-3 answer (main, 2026-12-20)
1. First prove the access error with a minimal TU on the lane compiler (RTM 13.10.3077, the row's flags). C++03 [temp.explicit]
   says the usual access rules do not apply to names in an explicit instantiation, so VC7.1 may accept it as is. If it compiles,
   use no header change at all. Put the compile result (pass, or the exact C2248 line) in the kit README.
2. If C2248 is real, take option (a): one guarded, default-off, add-only opt-in per class, modelled exactly on the
   FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL precedent. The macro is defined only in the row's TU. It only
   re-exposes the nested class name; no member, layout or other access changes. Gate 4b must show every includer unchanged.
   The README states that access has no effect on these mangled names, and the row's OBJEQ/LEAFEQ proves it. Not (b): a friend
   line names a made-up function in a retail class.
3. The kit README gets a "Header opt-in" note listing the macro and the header line, so A sees it before landing.
   Never guess a template T: the pair element types must come from the binder's bound spelling.

## R-B2-4 answer (main, 2026-12-20): (a) + (c), under the owner's 2026-12-19 DEFDTOR harness form, flagged REVIEW
The emission-harness form is owner-approved (EXTRA_RULES "2026-12-19 owner decision: compiler-generated destructors ... CX1_DEFDTOR_1";
landed 0x00458111 / 0x004554C6; harness homes rule at "Implicit-destructor harness homes"). An inlining-order harness is the same kind of
scaffolding, so:
1. In each self row, add one strong non-inline harness function with a unique, descriptive name (e.g. DestroyGraphicInfoFrameCopy_<addr>).
   Mark it `// Fidelity: scaffolding, not retail`. It may only copy and destroy a CGraphicInfoFrame. Put it before the explicit
   instantiation. No other code.
2. Keep the header UNCHANGED (default dtor: the class's dtor is compiler-generated). Cite the PDB attribute that says so.
3. The README carries: the owner decision and precedent rows; your measurement table (k80/src/x*.cpp: every header-body variant and
   its result, plus the harness result); the retail evidence (0x00A009A0 inlines the member release, no vptr store); every ??_G copy
   comdat_cmp IDENTICAL to retail / 0x00A00F50; 4b "kit rows only" if any header is touched (it should not be).
4. (c): fix 0x00A00C80's HEAD copy in the same kit the same way, so no differing same-spelling ??_G copy remains. If the landed ??_G row
   0x00A009A0 still sits on a local CGraphicInfoFrame model, say so in the README. Port it too only if that stays byte-exact and in
   scope; otherwise list it for A.
5. The harness symbols are new strong externals with no retail address. Confirm the owner link step shows LNK2005 gained 0, and list
   them in the README so A can see them.
A has the final say at landing; main forwards it as REVIEW.

## B_GIFRAME_1 review (main, 2026-12-20): sent back, one fix
Everything else is good (harnesses per R-B2-4, 4b kit rows only, every ??_G IDENTICAL, LNK2005 gained 0). But 0x00A00C80
vector<CGraphicInfoFrame>::_M_insert_overflow is EDITED (harness added) while it keeps its row-local CGraphicInfoFrame /
CIVCountedPointer model. Standing rule (B brief, R-B1-3 line): no row-local class model where a shared header exists, and that
includes editing a row that keeps one. Port 0x00A00C80 onto engine/CGraphicInfoFrame.h + engine/CIVCountedPointer.h +
stlport/fable_containers.h (as you did for 0x00A00ED0 / 0x009FDB80), keep its harness, keep LEAFEQ / RELOCATION_MATCH and every
shared copy IDENTICAL. Then regate and hand back as B_GIFRAME_2.
- If the port cannot be made byte-exact after real attempts: do not edit 0x00A00C80 at all. Ship the kit without it if the ??_G copies
  stay consistent. If not, hold, and list it for A in the README with your attempts.
- Also put a descriptive line on 0x00A00C80's and 0x00A00ED0's leaf spellings if those spellings are in no PDB set (grep -F). Their
  old "// Leaf:" comment lines were truncated, so main's check reads them as new.

## A's answer relayed by main (2026-12-20, EXTRA_RULES "B batch 3 rulings" (3))
CX1_owned addresses inside B's band that CX1 does not have in flight may be carried by B: 0x00B95F60 (CEngineSceneGrid family, B2) and
0x0098C2F0 (0x0098CCC0 / AllocateLights family, B3). Before staging, put the address in your INFLIGHT, and run the kit with it
removed from your pause view if the tooling needs that; say in the README "carried under A's batch-3 ruling (3)". Rule (4): kits that
edit widely included headers land last, as one batch; nothing to change on your side.

## R-B2-5 answer (main, 2026-12-20)
Try (b), with a time limit: port the CUniqueVertex family (0x00AD7E80 / 0x00AD7C70 + helpers 0x00AD62E0 0x00AD6360 0x00AD6AE0 0x00AD6B50) as its own kit
(B_UNIQUEVERTEX_1) that B_OPTFACEVEC_1 then builds on, or folded into k92 if the gate needs them together. Stop if the helpers are still NEQ after
two real attempts at the element model. Do not do (c). It leaves 0x00AD19C0 split and adds PK_DEBT for a copy we know how to fix.
Meanwhile I am asking A for (a) in the log: a changed debt copy that stays NEQ, where the same row's other copies improve. If (b) does not converge,
hold k92 (do not hand it back) and record it in your state as waiting on A's (a) answer. Then move on to other split_unknown work.

## Unblock (main, 2026-12-20 ~21:45Z)
B_PSYSNOACTIVE_2 has landed in A (688cc2f8a8, in origin/FullDecomp). B_PEMITTER_1 (0x00AEDCA0 / 0x00AEDCD0) may now be built at A's tip that contains it,
after the R-B2-5 CUniqueVertex attempt (or alongside it, if that is waiting on a build). A's final census after all 30 batch-1/2 kits: FINAL_OK, no grade dropped.

## A's answer to R-B2-5 (relayed by main, 2026-12-20; A log + EXTRA_RULES 2026-12-20)
- No new gate rule. A debt copy that changes counts as gained, even when the row's other copies improve. Keep k92 held while you port CUniqueVertex (EQ is the preferred end).
- If the port does not converge: write it in your hand-back and I post it to A. A then allows one per-kit allow line for that one copy only: owner 0x00ACDB80,
  the symbol, home 0x00AD7E80, and sizes 333 -> 319 against retail 303. Conditions: NEQ at HEAD and after; FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
  is the only source change behind it; the owner's NEQ count and LNK2005 do not rise; the kit carries a follow-up line for the port, with the fix kit
  landing next. A builds the gate reader only then, so do not hand back a kit that relies on it yet.
- Also from A: since ff0cbbac5e, funclet rows grade on their parent's own $L block. Re-sync to A's tip before gating funclet rows.

## R-B2-6 answer (main, 2026-12-20)
Hold k93 (and keep k93b_save). Do not use either variant that changes 0x00B94540's debt copy, and do not put a leaf flag change on 0x00B94540.
A's R-B2-5 answer allows a per-kit allow line only after a port fails, and names that one case. So I am posting k93 to A as a second case. In it,
gate 6b on the untouched owner (copy unchanged at 318 B, only now tied to the self's new spelling) is the shape that fits A's conditions best.
Note the answer in your state as "waiting on A (allow line, owner 0x00B94540 / home 0x00B97CB0)". Then move on: CUniqueVertex for k92, then
B_PEMITTER_1, then more split_unknown. Option (b) is open research: only spend time on it if you run out of other work.
