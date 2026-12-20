# STATE_LF7: link-first producer, group 1 (collisions), all addresses. Successor of LF5 (handback 03:20, 2026-12-20).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor state: $S/p9_lf5/STATE_LF5.md (read it first).

## Setup (03:25)
- Env overlays $S/p9_lf7_1.env / $S/p9_lf7_3.env = LF5 overlays + FABLE_KIT_PREFIX=LF7_ HPORT_KIT_PREFIX=LF7_. INFLIGHT stays $S/p7_inflight/LF1.txt.
- Tools $S/p9_lf7/tools: build_kits.sh / gate_kits.sh (LF5 copies on the LF7 env), try.sh (one-row grade against $S/p9_lf7/proot), mkproot.sh.
- Kits: inherited LF1_/LF3_/LF5_ kits stay in $S/p9_lf1/kits and $S/p9_lf3/kits; new LF7_ kits in $S/p9_lf3/kits (lane 3) unless LF1-shaped.
- Worktree lock: $S/p9_lf5/tools/lf5lock.sh (same tree $S/wt_p3_root; one chain at a time).

## Inherited detached chains (LF5)
- chain20 regate LF5_CLOTHBONES_1; chain21 rebuild LF5_PERSISTVEC_2 (5 rows); chain22w -> gate GATHERPT_1, PERSISTVEC_2, MAKEONE_1.
- main 03:45: GATHERPT_1 queued (b440e2c001), CLOTHBONES_1 queued. Later (after Compare pilot + MAKEONE_1): small LF7 respell kit for
  0x007FFD50 CTCGatherPointBuilding::Init and 0x007FFD60 CTCGatherPointRadialArea::IsPointInside (vfunc_NN placeholders), if PDB set + slots confirm.

## Kits (LF7)
| kit | rows | state |
|---|---|---|
| LF7_COMPARE_1 | 0075d2b0 (Compare pilot, rule 3 (b)) | GATES_PASS 541e10c895; main queued 6345a22d45, pilot accepted |
| LF7_LINKSGL_1 | 0065b854 (rule 1 decl IS_THING_ALIVE), 00664d00 (rule 3 (a) home IsBlocking), 00d16bb0 00d167c0 00f08c30 00f08a30 (spawned ctors FABLE_SPAWNEDFUNC_INLINE via CSpawnedFunc1.h, main's instruction) | rebuild+gate c2 (first gate stopped 3b on the identity self line -> POST_BUILD RESIDUAL_OK) |
| LF7_MAKEONE_2 | 41 MakeOne(CThing..) + 8 held ?MakeOne@@YAPAXXZ rows (tests rewritten to static local construction) | sources ready in p9_lf3/kits; build after MAKEONE_1 lands |

## Compare_00411570 family split (re-count at c33e93a737; main approved scaling family by family 03:50)
Spelling ?Compare_00411570@@YIJPBD0@Z. 34 definers (32 census referencers that define + 004b2fe0 + 00787f29, which define it but have no census pair), 10 declarers (9 census + 004b0f10).
(0051f070 / 0051fba0 declare `int __fastcall Compare_00411570` = ?Compare_00411570@@YIHPBD0@Z: a different spelling, not this family.)
- A _Rb_tree<CCharString,pair<const CCharString,long>> (DEF 7): 0047547d 004754c6 00475861 004758e3 004759ad 00475d07 00475d50
- B CQuestManager (DEF 7: 004affa0 004b0030 004b2fe0 004b3060 004b3260 004b33e0 004b35e0; DEF std::find_if 004b91f0; decl 5: 004af670 004af740 004b0f10 004b2490 004b3900)
- C CGameScriptThing (DEF 7: 008d04e0 008d19a0 008d1fd0 008d29c0 008d2bb0 008d2d90 008d2f80; decl 1: 008d0730)
- D NScript scripts (DEF 7: 00cbf9de 00e32080 00e569d0 00e5f2b0 00e6a000 00ec2240 00ee07e0)
- E misc (DEF 5: 0075d2b0 [COMPARE_1] 006b9460 00702b10 00787f29 00a26530; decl 4: 009c7ef0 009e50c0 00aee180 00aee1e0)
Rules (main): each kit = every definer + declarer of its family (X_caller line per declarer); "link items cleared" only in the kit moving the last definer, others "renamed / definers reduced"; rows keep fable_string.h, never a new local model; a row whose port does not grade stays on the stand-in.

## Holds / pending
- 00ce1200 ??_GCActiveEntityScriptBase (link test v 00ce1110): the ??_G needs the vtable, which only the inline ctor (a pick-any copy v strong home 00ce1110, 137 v 153 bytes, DIFFERENT) emits in this TU.
  Attempts: (1) ctor declaration only -> no vtable / ??_G; (2) explicit implicit-dtor call scaffolding -> no vtable store, no ??_G; (3) FABLE_FORCEINLINE ctor -> still a pick-any COMDAT;
  (6) rule 3 home on 00ce1110 -> copy not IDENTICAL (copy calls/arranges differently). (4) forceinline CSpawnedFuncBase ctor to make the copy identical: pending.
  Retail ??_G 0x00CE1200 sits right after the ctor 0x00CE1110 (same TU): this is the gthin shape (??_G emitted by the ctor's TU), which is CX1d's mini-pilot -> likely hold for gthin ruling.
- 04:00 main approved the 3-row ctor kit (after Compare family C): 0x00CDD450 home + 0x00CE1110 home (no-helper shape, kit 1 of 3 -> main before queue) + 0x00CE1200 copy.
  CSpawnedFuncBase ctor body = NEW guarded opt-in on engine/CSpawnedFuncBase.h (off by default, 4b "kit rows only"); both homes respell the 0x00A44740 callee to
  ??0CSuspendableProcessMicrothread@@IAE@_NJM@Z (0x00A44740 stays unresolved, say so). Send: Homes lines, 6b new-self all identical, comdat_cmp IDENTICAL per copy, leafeq x3, owner link.
  0x00CE1200 v5 recipe: FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY makes the ctor copy 153 bytes = retail (aes6/00ce1200.cpp).
- FINDING: pre-existing LNK2005 0x00CE1200 v 0x00CDD450 (??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z pick-any copy v strong home), missing from preexisting_lnk2005.txt.

## 04:10 status
- LF7_LINKSGL_1 GATES_PASS 69d0b27a88 (reported; main queued b0bfbe7c18). LF5_PERSISTVEC_2 GATES_PASS 09835f3a6f (reported).
- LF5_MAKEONE_1: gate stopped HEAD_MOVED (CCountedPointer.h changed) -> rebuild+gate in c3.sh (after LF7_COMPARE_2).
- LF7_COMPARE_2 (family C clean: 008d04e0 008d29c0 + declarer 008d0730): built 0 LEFT, gating in c3.
- LF7_COMPARE_3 (B+E clean: 004b2fe0 004b3060 004b3260 004b33e0 004b35e0 004b91f0 006b9460 00702b10 00a26530 + declarer 004b0f10): queued c4 (after c3).
- Compare table (sent to main 04:10): nested-clean 12 definers; needs-flat 5 (C 008d19a0 008d1fd0 008d2bb0 008d2d90 008d2f80, main: EQ_FLAT only on CPTR_2 terms
  after type-record check; FableWin has ??8CCharString@@QBE_NABV0@@Z 0x018D4500 -> nested layer is real); neither 17 (A 7: needs inline CBasicString< over Compare;
  D 7: DIFFER 12-38 B on TEXT_EQ_INLINE; 004affa0 004b0030 00787f29 + 8 declarers: helpers on local types, hand port needed).
  Tools: $S/p9_lf7/portcmp2.py (generic port), tools/pair.sh DIR ADDR.. (grade head/new, leafeq with Compare map, copy cmp). Work dirs p9_lf7/fam{A,B,C,D,E}.
- Ctor kit LF7_CTORHOME_1: NOT built. Sources p9_lf7/ctor/new/*.cpp; header patches $S/p9_lf3/hdr/LF7_CSpawnedFuncBase.patch, LF7_CActiveEntityScriptBase.patch
  (applied to p9_lf7/proot include). Blocker: IMPLICIT_COPY emits a 30-byte ??_GCScriptThing copy v the 87-byte home 0x004AB170 (row-text inline ~CScriptThing);
  also NEQ ??1CSpawnedFuncBase copies (try FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY). 00cdd450 leafeq map also needs ??0CScriptProcessBase@@QAE@_NJM@Z -> PDB. Awaiting main (4-row kit or hold).

## 04:25 RESUME POINT (LF7 handback, context nearly full)
Running detached, all under $S/p9_lf5/tools/lf5lock.sh (one tree $S/wt_p3_root):
- c3.sh (log p9_lf7/c3.log, c3m.log): LF7_COMPARE_2 GATES_PASS a9be9bd496 (main queued it); now REBUILD LF5_MAKEONE_1 (196 rows) then gate it.
- c4w.sh -> c4.sh (c4.log / c4b.log): build + gate LF7_COMPARE_3 (10 rows) after c3 finishes (waits for 2 GATE_ALL_DONE in c3.log; if MAKEONE_1's build fails with no GATE_ALL_DONE, start c4 by hand).
- c5w.sh -> c5.sh (c5.log / c5b.log): build + gate LF7_CTORHOME_1 (4 rows) after c4. Main pre-approved it to gate; send GATES_PASS with the 6b new-self line,
  the 4b "kit rows only" line and the owner link; main reviews before shipping. ??_GCBaseClass EQ_AMBIG copy: OK if booked EQ / no-home unreached; stop if 6b reads clash.
Reported to main: CLOTHBONES_1, GATHERPT_1, PERSISTVEC_2, COMPARE_1, LINKSGL_1, COMPARE_2 (all GATES_PASS). Queued/landed by main: COMPARE_1, LINKSGL_1, COMPARE_2, GATHERPT_1, CLOTHBONES_1.
Next (in order):
1. MAKEONE_1 GATES_PASS -> report; after it lands build+gate LF7_MAKEONE_2 ($S/p9_lf3/kits/LF7_MAKEONE_2, 49 rows, sources ready).
2. Family A (approved FABLE_RETAIL_CBASICSTRING_LESS_VIA_COMPARE, patch $S/p9_lf3/hdr/LF7_fable_string.patch, applied in p9_lf7/proot): leaves all
   RELOCATION_MATCH (famA/new, famA2/new), BUT the /Os TUs emit differing pick-any copies of real spellings: ?Compare@?$CBasicString (37 v home 40),
   ??M?$CBasicString (25 v 0x00429950), ??MCCharString, ??R?$less<CCharString>, _M_create_node. Moving the include above `#pragma optimize("s")` does not help
   (VC generates COMDATs with the TU's end state). BLOCKED (R4b: differing copies). Not yet told to main in detail -> tell main; options: hold family A, or
   per-row pk-debt ruling. Follow-up (0x00429950 LESS_BODY -> one line) not done.
3. Family C EQ_FLAT one-row pilot (allowed, low priority): retail inlines IS_THING_ALIVE in the 5 rows (no out-of-line call), so the 0x008D29C0 idea is skipped.
4. Families B / D / E hand ports (helper-on-local-type rows: 004affa0 004b0030 00787f29 + declarers 004af670 004af740 004b2490 004b3900 009c7ef0 009e50c0 00aee180
   00aee1e0; D 7 rows DIFFER on TEXT_EQ_INLINE), one family per kit.
5. Then: main's request 0x007FFD50 / 0x007FFD60 vfunc respell kit; HELD_PERSISTVEC_3; rest of group 1 (prompt_LF5).
In-flight ($S/p7_inflight/LF1.txt) holds every LF7 kit address (COMPARE_1/2/3, LINKSGL_1, MAKEONE_2, CTORHOME_1); clear each when landed.
