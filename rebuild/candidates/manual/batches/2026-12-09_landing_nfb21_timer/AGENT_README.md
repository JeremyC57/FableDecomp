# run timer (agent NFB21, 2026-12-09): CTimerHost's dtor 0x00C25C20 and scalar deleting dtor 0x00C13590 (closes sndown's "left open")

6 rows, all ACCEPT. No header change.
- **Non-strict:** 6/6 RELOCATION_MATCH PASS.
- **Strict:**
  - 0x00C25C20 LEAF_MISMATCH -> RELOCATION_MATCH PASS (the leaf is now its own self);
  - 0x00C13590 HEADER_POLICY -> RELOCATION_MATCH PASS (the local CLandscapeBackgroundPatch stand-in is gone);
  - 0x00C13470 HEADER_POLICY -> RELOCATION_MATCH PASS (the HEAD grade is of $W's pre-ares/sndown 13470; landed sndown 13470 was already strict PASS);
  - the funclets PASS.

**Stacked on main after ares + sndown** (main HEAD 2604270f2e; built on wt_BEH69 at 5318520e78 with the ares and sndown rows, headers and tables applied
first, as NFB19's rmbuf):
- **Inputs read from the main checkout (read-only):** orig/ (00c13470.cpp is the landed sndown source; 00c25c20 / 00c13590 / the funclets equal
  $W) and head/payload.json (recheck.py run there, read-only).
- **Headers:** graded with the sndown HEADERS overlay, which equals main's four libpk headers. This run carries no HEADERS of its own.
- **Expected land_check difference at $W:** stale reports `00c13470: orig differs from HEAD`. At main they are equal.

## The name
CTimerHost is the class name of the landed ctor `??0CTimerHost@@QAE@MJPAUPKCTimerTarget@@PBUSThreadParams_00c355e0@@@Z` 0x00C25B10, which
0x00C11D00 builds at +0x7C4. That name is libpk light descriptive (standin in the tracker). Its own NOTES already call 0x00C25C20 ~CTimerHost.
- **Not in any name source:** Ego_r / FableWin / Ego_d name sets, the FSE manifest, retail strings.
- **Descriptive lines:** two `style` lines (DESCRIPTIVE_NAMES.tsv), one name per address.
- **0x00C25C20 is the dtor**, not a Close:
  - ~CSoundEventManager 0x00C13470 calls it on [this+0x7C4] (0x00C134D5) and then operator delete; the call and the delete are the inline
    `delete Timer` of a non-virtual-dtor class.
  - The only other caller is 0x00C13590 (0x00C13593).
  - The body: PKCTimerManager::InitiateShutdown on the +0 member, then destroy + delete of the owned +0x14 module, then null it.
- **0x00C13590** is the pick-any `??_G` that the `delete` emits:
  - no retail reference (refs.py), calls 0x00C25C20, 30 bytes;
  - cmpsym EQ both from 13470's COMDAT and from its own row (SYMEQ.txt);
  - 0x00C09810 / 0x00C135B0 precedent (forcing function `Kill_00c13590`).

## Rows
| row | change |
|---|---|
| 0x00C25C20 | `?Close@CTimerHost_00c25c20@@QAEXXZ` -> `??1CTimerHost@@QAE@XZ`: the same body as a dtor of a local `class CTimerHost { PKCTimerManager m_timers; CInputObject_00c48290* m_pModule; }` (callees unchanged). |
| 0x00C13590 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` (a __fastcall stand-in with no evidence for the class) -> `??_GCTimerHost@@QAEPAXI@Z`. The row form is `void Kill_00c13590(CTimerHost* host) { delete host; }` with a 0x18-byte opaque CTimerHost. It had no self_symbols line, and the new one is an insert. |
| 0x00C13470 | sndown's landed body. The +0x7C4 timer is `delete Timer;` on a 0x18-byte opaque CTimerHost (was CPartA_00c13470 + cast), so its dtor call is `??1CTimerHost@@QAE@XZ` and its pick-any `??_GCTimerHost` matches retail 0x00C13590. |
| funclets 0x0121180A / 15 / 23 | Sources unchanged (each includes its parent), regraded. |

Tests: all 6 unchanged (standalone fixtures); passchk: each HEAD test prints its catalog PassPattern. The 00c13590 test still calls its fixture
`CLandscapeBackgroundPatch` (cosmetic, standalone; left for a test-hygiene pass).

## Cut
- **Retail references** (XREFS.txt): 0x00C25C20 <- 0x00C134D5 (13470), 0x00C13593 (13590). Both are in the run. 0x00C13590 has none.
- **reloc_bindings:** one line moves: `??1CPartA_00c13470@@QAE@XZ 00c25c20 00c13470` -> `??1CTimerHost@@QAE@XZ 00c25c20 00c13470`. The witness
  derive shows 13590 -> 25c20 under the same symbol (other_witness, self). There is one line per (symbol, target).
- **UNMATCHED_ROWS / T3_PORT_QUEUE:** no line names any row.

## Tables
- **SELF_SYMBOLS:** 2 (0x00C25C20 update, 0x00C13590 insert).
- **TABLE_CHANGES:** 1 delete + 1 add (above).
- **relabel:** 2 (CTimerHost ~CTimerHost / `scalar deleting destructor'). DESCRIPTIVE_NAMES: 2 (`style`, ADDED).
- **HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES:** none. The catalog's PassPatterns are unchanged.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt. After = ares + sndown + timer at their landed paths with all three runs' tables.
- **relsym** (at $W): 6 problems, all symbols that ares / sndown tables bind in main (??1CAudioResources, ??1CFader,
  ?SetHeadroomBits@CSoundEventManager), 0 vftables unbound.
- **pk** (PK_MAIN_RUN.txt, against main's tables + this run's): 0 NEQ. `??_GCTimerHost` EQ 00c13590 and `??_GCAudioResources` EQ 00c135b0 from
  13470.
- **gates** ($W HEAD v new): no NEW NEQ. 13470 gains `??_GCTimerHost` (EQ above); the other gains are sndown's, already in main.
- **Witness** (ares + sndown + timer): control 19 of 19 reproduced. Derive 0 missing. The 13470 -> 25c20 other_spelling pair that sndown left is
  now self.
- **Tracker** (ares + sndown + timer, v $W): the sndown/ares moves plus 00c25c20 split_unknown -> agree_descriptive and 00c13590 standin ->
  agree_descriptive (EXPECTED_MOVES.tsv).
- **purity:** 6 genuine / genuine.
- **land_check:** pre stops at the claim stage. lcrest: see land_check_rest.txt (stale on 00c13470 only, expected).

## Left open
- **CTimerHost is completed locally in 3 rows** (25c20 full, 13590 / 13470 opaque 0x18), plus the 25b10 ctor's own model. One name everywhere. A
  shared libpk/CTimerHost.h is a later hygiene step.
- **0x00C354A0** `??1CInputObject_00c48290@@QAE@XZ` (the +0x14 module's dtor) stays a stand-in. Not in this cut.
