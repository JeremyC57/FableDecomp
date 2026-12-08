# Agent DEF55 (2026-12-08): naming lane after DEF54 (worktree wt_DEF55)

## Status
Runs in `runs/` (land_scripted format as DEF54: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv,
EXPECTED_MOVES.tsv, evidence/; me also TABLE_CHANGES.tsv, relabel.tsv, tests/, DESCRIPTIVE_NAMES.tsv; mi tests/, DESCRIPTIVE_NAMES.tsv).

| run | rows | what | moves | lands |
|---|---|---|---|---|
| cc | 2 | 0x00535AB0 / 0x00535AC0 (Q52-1): the row-local CComponent family model -> engine/NUISystem_CComponent.h (0x005334A0's TU); strict HEADER_POLICY -> strict RELOCATION_MATCH PASS | 0 | yes |
| me | 3 | 0x00592BCE self respelt to the STLport map<long,NUISystem::CComponent*> `_M_erase` (descriptive line); its binders 0x00593235 (self respelt to the STLport `clear` already bound there; descriptive line) and 0x00625ED0 (CRbTree -> shared std::map; GlobalUpdate respelt to the PDB virtual `UAEX_N`); TABLE_CHANGES delete + add; relabel 2 | 2 | yes |
| mi | 1 | 0x004292C0 self respelt to `?_M_increment@?$_Rb_global@_N@std@@...` (already bound there; descriptive line); MATCH strict | 0 | yes |

**Landing order:** cc, me, mi — independent (no shared file, header or table line; stacked tracker = the sum: exactly 2 moves,
runs/EXPECTED_MOVES_ALL.tsv). No header changes (no hdrcheck2 / includer proof needed). No flags changes (no `// Flags:` line changed; catalog
CompilerFlags unchanged for all six rows). No T3_PORT_QUEUE line names any row (no T3_PULL).

## Hand-back checks (per run README for detail)
- Grades strict + non-strict, HEAD and new; relsym; ppcheck; vtgate2 / vtmi (per slot for cc); pk_all v HEAD; pk_all against the main repo's
  current bindings (evidence/PK_MAIN.txt, FABLE_ROOT=/home/user/FableDecomp, rerun just before hand-back): same verdicts as the worktree;
  link tests (R52-1); tracker (trkrun with the descriptive_names lines simulated); witness stage; land_check pre (stops at the claim
  line, as every agent run) + lcrest PASS.
- NEQ copies, and whether a landed object already emits them symeq-identical:
  - cc: 10 new NEQ per object (shared-header STLport / CCountedPointer / CDeletion COMDATs) + the base `??_GCActionParam` exempt copy:
    yes, all — each new object is symeq-identical to 0x005334A0's landed object (SAME 112, relocations included). The base copies keep
    their RETAIL_DISCARDED lines (bb 00535ab0 / 00535ac0: chain via the ctor EQ at 0x005334A0, hash 47f4026e5097).
  - me: no NEQ (0x00625ED0's first form emitted an /O2 clear copy NEQ at 0x00593235 that no landed object emits; fixed by the /Os
    specialisation 0x00628000 uses: now EQ, symeq = 0x005F519F's copy).
  - mi: none.
- Object-level gate for the one new binding (`_M_erase` at 0x00592BCE): census of 203 sources (the include closure of engine/CTCInventory.h, every source naming the map type, and every
  CTCInventoryTrade.h includer), 3 landed definers, all EQ with the after tables (runs/me/evidence/OBJECT_GATE_MERASE.txt). No RETAIL_DISCARDED.
- Tracker moves (all, including those the table lines cause): 0x00592BCE split_unknown -> agree_descriptive; 0x00625ED0 agree_unverified ->
  agree_pdb. The TABLE_CHANGES lines and the relabels (applied in trkrun) cause no further move: the same 2 moves before and after the derived add line.

## Learned
- VC7.1 instantiates class-template member bodies at the end of the TU: neither `#pragma optimize("s")` around the include nor an explicit
  instantiation inside an /Os region changes the emitted COMDAT's code. An explicit specialisation (an ordinary function definition) in an
  /Os region does (0x00628000's form).
- An inline template member that every call site expands is still emitted as an unreferenced COMDAT in the object, so pk sees it: a shared
  inline clear in an /O2 TU makes an /O2 copy at the bound /Os address.
- Making a row-local class polymorphic over a non-polymorphic base: give the base the virtual (here the PDB's virtual CTCBase::GlobalUpdate)
  so the vfptr stays at +0.

## Process disclosures
- git: none (shim/git as DEF54 for land_check's stale stage, F54-1). No pkill / kill; background jobs were my own grade / census / witness /
  land_check chains, waited on; none left running. Landing marker polled by every gated script (grade_run2, gates, census2, cc1, lnk, wit,
  lcall, mkrun, rest). Not polled: clang pre-checks, symdiff / symh, pk_all, objdump reads (read-only).
- Writes outside $A: F55-1 (/tmp scratch list, removed at once). F55-6 (two words in backticks run as commands, read-only).
- Evidence files: address + mnemonic only.
- Tools changed (agent copies under gen/ only): paths to DEF55; mkrun_payload.py `// Pass:` line (F55-3); new symh.py / symdiff_lib.py
  (hash of one symbol across objects). No gate tool or land_check patched.
