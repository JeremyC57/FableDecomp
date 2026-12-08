# Landing DEF53 (2026-12-08): the State, ULONG and SLONG CActionParam `??_G` bindings, with their preconditions

Seven runs land (9 rows) in two passes, with 3 tracker moves.

| record | rows | kind |
|---|---|---|
| this (oe) | 0x004804DE, 0x004830A1, 0x0058AF10 define the SLONG / ULONG / State inline-dtor opt-ins (od's recipe); their 6 out-of-line `??_G` copies become the `/Os` inline body | port x3 |
| `..._rb` | 0x0058578B: the SLONG / State opt-ins. Only its two `??_G` copies change; T3 nf391 pulled and restored unchanged | port |
| `..._sg` | 0x0047E196 SaveGame: `// Flags: /O1` (was `/O1 /Oy-`) plus `optimize("y", on)` after SaveGame (the row already had `optimize("y", off)` before it), plus the SLONG opt-in. Leaf unchanged | port |
| `..._ra` | 0x0056AD40 CTCBoastUI::Activate: `FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY` plus the SLONG opt-in. The three local 53-byte `??1?$CCountedPointer` bodies are no longer emitted; T3 nf383's 0x0056AD40 line retired | port |
| `..._bs` | 0x0047CE87 respelt to Ego_d's `??_GCActionParamState@NUISystem@@UAEPAXI@Z` (one PDB; RTTI slot 0). Every landed copy is EQ; nothing exempt | binding |
| `..._bu` | 0x0041C8C5 respelt to FableWin's `??_GCActionParamULONG@NUISystem@@UAEPAXI@Z`. 3 `/O2` copies listed in RETAIL_DISCARDED.tsv | binding |
| `..._bl` | 0x0047CEBD respelt to FableWin's `??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z`. 9 `/O2` copies listed in RETAIL_DISCARDED.tsv | binding |

`rebuild/candidates/manual/naming/RETAIL_DISCARDED.tsv` is new: Q50-2's exempt copies, kept apart from DEBT.tsv. Each line records the
object, symbol, bound address, symeq hash and the Q52-2 reachability chain.

## Rulings (advisor decisions, 2026-12-08)
1. **Q53-1: yes.** ra lands with `DTOR_DECL_ONLY`, and nf383's 0x0056AD40 line retires by exact content.
   - Q52-4 named `RELEASEDATA_DECL_ONLY` only because the T3 line did. The line's defect is the local 53-byte `??1` body, which ra removes.
   - DEF53 reported that the `RELEASEDATA_DECL_ONLY` form differs from retail (a grade from before the container restart).
2. **Q53-2: yes, sg replaces the frame-pointer exemption.**
   - Q52-3's first condition fails: no copy in 0x0047E196's object is EQ only under `/O1 /Oy-` (`..._sg/evidence/Q52_3_MATRIX.txt`). So that
     flag set is unproven, and no frame-pointer shape goes on RETAIL_DISCARDED.
   - sg's form (frame pointers off around SaveGame only, the TU at `/O1`) is the same scoped-pragma form as the landed bpb rows. It carries
     that label and no new debt line.
3. **Q53-3: the def lane.** engine/NUISystem_CClickable.h joins the def lane's set, add-only, and lands with held/str. Its includer proof is a
   preprocess or one-path compare: an hdrcheck2 line marked `(cpp-err)` proves nothing.

## Coordinator checks
- No source, test or header changed since the agent's worktree names CActionParam. No header is edited in any run.
- **Pass 1 (oe, rb, sg, ra):**
  - land_check pre PASS; land 3 / 1 / 1 / 1, 0 held.
  - Tracker: 0 moves.
  - pk OK: every NEQ line is also NEQ in HEAD's object.
  - Witness OK.
  - The T3 queue diff is exactly nf383's one line; nf391 is back byte-identical.
- **Before the bindings:**
  - sg pk per symbol, HEAD v new: EQ 7 → 7, no HEAD-EQ copy lost.
  - land_check did not update the catalog, so the coordinator set 0x0047E196's CompilerFlags to `/O2 /Oy /W3 /O1`.
- **Pass 2 (bs, bu, bl):**
  - pre PASS; land 1 / 1 / 1.
  - Tracker: exactly the 3 expected moves, each agree_std → agree_pdb.
  - pk OK; witness OK.
- **Object-level gate (`coordinator/OBJECT_GATE.txt`).** land_check's pk sees only each binding's self row, so the coordinator compiled the 60
  landed objects that define a State / ULONG / SLONG `??_G` (DEF53's census, which includes the pass-1 rows) by the catalog route. pk_all ran
  with the landed bindings:

  | spelling | EQ | NEQ |
  |---|---|---|
  | State | 7 | 0 |
  | ULONG | 18 | 3 |
  | SLONG | 38 | 9 |

  - Every NEQ copy is a RETAIL_DISCARDED line, and every line was seen NEQ.
  - All 12 copies are symeq 47f4026e5097, relocations included: one shape, retail 0x0054A480's `/O2` form.
  - ra's object leaves all three `??1?$CCountedPointer` undefined.
  - 0x00544D20's leaf section carries 3 relocations to `??_7CActionParamULONG`. DEF52's "no vftable" was a tool artefact (F53-1).
- Derived lines: all `??_E` / `?v0N@`; none applied.
- agree_pdb is now 34,106.

## Held, and open (`PRIORITY def54`)
- **The String binding (held/str):** with the NUISystem_CClickable.h add-only opt-in (ruling 3), then 0x0054DAE0's ctor name
  (`??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z`).
- **The base binding, last:** 0x0041C88F → `??_GCActionParam@NUISystem@@UAEPAXI@Z` (Ego_d, one PDB).
- DEF53's scope 3 and 4 (HELD.tsv): the CComponent port of oc's three rows, 0x00592BCE, the CTCFishing.h port, the four Q50-1 opt-out
  re-ports, the 53 flattened sources, F49-5, 0x004292C0, and the C-pragma probe.
