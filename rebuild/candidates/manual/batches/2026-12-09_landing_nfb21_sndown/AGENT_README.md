# run sndown (agent NFB21, 2026-12-09): 0x00C13470 / 0x00C11D00 onto libpk/CSoundEventManager.h (R-NFB20-2 (b), R-NFB21-1; sub-run 2 of 2)

12 rows, all ACCEPT.
- **Non-strict:** 11 RELOCATION_MATCH + 0x00C25E90 MATCH, every test PASS.
- **Strict:** 0x00C13470 goes HEADER_POLICY -> RELOCATION_MATCH PASS. 0x00C11D00 stays HEADER_POLICY, now on one class only (its local
  CSoundSystem, R-NFB20-2 (a): libpk/CSoundSystem.h is parked as nfb22); at HEAD it was 4 classes (CSoundSystem / CSoundEventSet / CFader /
  CSoundEventManager). The funclets and 0x00C25E90 pass.

**Stacked on main after run ares** (batches/2026-12-09_landing_nfb21_ares), built on wt_BEH69 at 5318520e78 with ares's rows, header and
tables applied first, as NFB19's rmbuf:
- **Inputs read from the main checkout (read-only):**
  - orig/ (all 12 rows and tests; only 00c13470.cpp differs from $W: it is the landed ares source);
  - head/payload.json (recheck.py run there, read-only);
  - the four libpk headers (main's CAudioResources.h == HEADERS/libpk/CAudioResources.h, i.e. no change of this run; CSoundEventSet.h /
    CFader.h / CSoundEventManager.h == $W);
  - every oracle line on the closure.
- **Expected land_check difference at $W:** the stale stage reports `00c13470: orig differs from HEAD` (evidence/land_check_rest.txt). At main
  they are equal.

## Ruling R-NFB21-1 (main, 2026-12-09: ACCEPTED, condition met)
~CSoundEventSet 0x00C22520 is QAE: the set is non-polymorphic, and the 0x012B3EC8 list is its first MEMBER.
- **0x00C22520:** no vptr store at entry. Its only [this] stores are the tail pair 0x012B3EC8 / 0x012B1AB0 around the +8 tree dtor
  0x00C19250, after the members +0x334..+0x30.
- **The ctor 0x00C222D0:** stores only 0x012B3EC8.
- **The list's own vtable:** slot 4 of 0x012B3EC8 = 0x00C25640, a ??_G that calls only 0x00C25280, the list's 0x30-byte dtor.
- **PDB sets:** none has CSoundEventSet.
- **Condition met:** the opt-in models the list as a member (`CVtable_012b3ec8 : PKCTRList<CPooledResource>`, its landed class name, with the
  four comparators declared, so it is not abstract) at +0. It pads only the unnamed rest, and keeps Pool (+0x334) typed. Static asserts:
  - sizeof(list) 0x30;
  - offsetof(List) 0, offsetof(Pool) 0x334;
  - sizeof(set) 0x784.
  The list's tree at +8 is a 0x28-byte pad: PKCTRRedblackTree is defined only under FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23.
- Debt D-NFB21-1: the default branch still models the list as the base.

## Rows
| row | change |
|---|---|
| 0x00C11D00 | Was a local model. Now the owned-parts branch:<br>- the three listener vectors are C3DVector (engine/C3DVector.h init-list ctor; was a local CVec3; coffeq: same bytes, RELOCATION_MATCH);<br>- the set is the aggregate;<br>- CFader comes with its ctor;<br>- the helpers / timer / owner are completed locally (CVtable_012b4030 / CVtable_012b401c / CTimerHost under their landed names; CSoundSystem stays local until nfb22).<br>Callee spellings unchanged. |
| 0x00C13470 | Was a local model. Now the owned-parts branch:<br>- the +0x7D8 fader dtor is `??1CFader@@QAE@XZ` (was the stand-in `??1CMember7D8_00c13470`);<br>- the helpers take 0x00C11D00's class names (were CPartD / CPartC_00c13470), each completed with its +0xC worker queue;<br>- the +0x7C4 timer is deleted through its landed stand-in CPartA_00c13470 (cast; binding unchanged: run `timer` respells it). |
| 0x00C25E90 | `?M@C00c25e90@@QAEXXZ` -> `??1CFader@@QAE@XZ`: `CFader::~CFader() {}` on the CFader.h opt-in (1 byte `ret`, MATCH). Its only references are 0x00C13470 and the unwinds 0x01211642 / 0x0121181E (evidence/XREFS.txt). `style` line. |
| funclets 0x0121180A / 15 / 23, 0x0121162E / 39 / 47 / 52 / 5D / 68 | Sources unchanged (each includes its parent), regraded. |

Tests: all 12 unchanged (standalone fixtures). passchk: each HEAD test prints its catalog PassPattern.

## Headers (HEADERS/libpk/, add-only, default off; ppid HEADERS/logs/ppid.txt: 71 transitive includers same, 0 DIFF; controls 13470 / 11D00 / 25E90 DIFF; no landed file defines any of the macros)
- **CSoundEventSet.h** `FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE`: the alternate non-polymorphic body above. The existing struct sits in its
  `#else` unchanged.
- **CFader.h** `FABLE_RETAIL_CFADER_CTOR_DTOR`: `CFader(float timeStep);` (0x00C26010), `~CFader();` (0x00C25E90). Declarations only.
- **CSoundEventManager.h** `FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS`: a new top-level branch before the STREAMED one (that one sits in
  its `#else`, unchanged).
  - Slot 0 SetHeadroomBits only (later slots: F-NFB20-2).
  - ctor 0x00C11D00 / non-virtual dtor 0x00C13470 / `Shutdown()` 0x00C123B0 (landed QAE spelling; it is table slot 19, F-NFB21-4).
  - Members at the retail offsets, with header names reused where a branch had them: ListenerPosition / ListenerFront / ListenerTop,
    m_events, Resources, HemisphereMirroringEnabled (+0x885), m_nextId (+0x88C), m_fader. The new names are descriptive.
  - Static asserts on +0x2C / +0x7B4 / +0x7D8 / +0x88C.
- **CAudioResources.h:** equals main after ares. It is carried only so the overlay grades at $W; no change of this run.
- **hdrcheck2** (evidence/HDRCHECK2.txt): default=same for all four; every pre-existing macro =same; only the new macros DIFF.

## Cut (closed under one name, R-NFB4-2)
- **Retail references** (XREFS.txt):
  - 0x00C25E90 <- 0x00C13555 (13470), 0x01211642 (11D00 unwind), 0x0121181E (13470 unwind): all in the run;
  - 0x00C22520 <- 13470 + both unwinds: unchanged spelling ??1CSoundEventSet@@QAE@XZ (now from the header).
  - Callers of 13470 / 11D00 (0x00C09380, 0x00C09810, 0x00C094A0): selves unchanged, so their bindings hold.
- **reloc_bindings:** one line moves, `??1CMember7D8_00c13470@@QAE@XZ 00c25e90 00c13470`. Every other line witnessed by the 12 rows is reproduced
  (control 18 of 18 on the ares+sndown after sandbox).
- **UNMATCHED_ROWS / T3_PORT_QUEUE:** no line names any row.

## Tables
- **SELF_SYMBOLS:** 1 (insert: 0x00C25E90 has no line at HEAD).
- **TABLE_CHANGES:** delete `??1CMember7D8_00c13470@@QAE@XZ 00c25e90 00c13470`; add `??1CFader@@QAE@XZ 00c25e90 00c13470` (derive; the pair does not
  exist at HEAD).
- **Other tables:** relabel 1 (00c25e90 CFader ~CFader). DESCRIPTIVE_NAMES 1 (`style`, ADDED). HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES:
  none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt.
  - The head grades are of $W (pre-ares 13470). The landed ares 13470 was graded in ares's after sandbox: RELOCATION_MATCH, strict
    HEADER_POLICY.
  - After (ares + sndown at their landed paths + both runs' tables): 12/12 PASS non-strict; strict 11/12 + 0x00C11D00 HEADER_POLICY
    (CSoundSystem only).
- **relsym:** 11 problems at HEAD, 12 at $W. The one extra is `??1CAudioResources@@QAE@XZ`, which ares's tables (now in main) bind. 0
  vftables are unbound at the retail address.
- **pk** (PK_MAIN_RUN.txt, against main's tables, now with ares, + this run's): 0 NEQ.
  - 13470 / 11D00 keep their NOADDR sets, renamed: ??_GCPartC/D -> ??_GCVtable_012b401c/4030 (no retail copy), ??0CVec3 -> ??0C3DVector.
  - ??_GCAudioResources is EQ at 00c135b0.
- **symeq** (SYMEQ.txt): the gained deleting destructors (renamed pick-any COMDATs) are listed; ??_GCAudioResources v 0x00C135B0 EQ.
- **Witness:** control 18 of 18; derive 0 missing (after the CFader add).
- **Tracker** (ares + sndown, v $W): ares's 4 moves plus 00c25e90 split_unknown -> agree_descriptive (EXPECTED_MOVES.tsv).
- **purity:** 12 genuine / genuine. **passchk:** 12 unchanged tests.
- **land_check:**
  - pre stops at the claim stage only.
  - lcrest: holds OK and results OK. Stale fails only on 00c13470 orig != $W HEAD, as expected (main == orig).

## Left open
- **0x00C25C20 / 0x00C13590 (CTimerHost):** run `timer`.
- **0x00C222D0's JJJ self v the MMM binding** (F-NFB21-5, nfb22).
- **The list class's UAE / one-name** (F-NFB21-1).
