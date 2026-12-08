# Landing nfb12_pkdtor (2026-12-08): the libpk event-script destructors (B's acctB_b12b16, queue lines 14452-14459)

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`), coordinator account A. Agent README: AGENT_README.md, which
includes a "Re-hand" section.

## Rows (7 respelt)
- 0x00C2CC60 `??1CEventScript@@UAE@XZ`: the destructor is virtual (vtable 0x012B46FC slot 7 = ??_G 0x00C2D0A0). Its row-local models now carry the
  header's virtual slots 0..7. Strict is HEADER_POLICY, exactly as at HEAD (R-NFB11-3).
- Six thin rows. Each includes B's 0x00C2CBD0 TU with no code of its own (the nf251 thin-row pattern), and B's source is untouched:
  - 0x00C2C700 `??1CScriptRoot@@UAE@XZ`
  - 0x00C2CD90 `??1?$PKCTRList@UCEvent@@@@UAE@XZ`
  - 0x00C2D030 `??1CEventContainer@@UAE@XZ`
  - 0x00C147D0 `??1CFlagOverride@@UAE@XZ`
  - 0x00C2D0A0 `??_GCEventScript@@UAEPAXI@Z`
  - 0x00C2D080 `??_GCEventContainer@@UAEPAXI@Z`
- Names: no PDB set has any of these (Ego_r, FableWin and Ego_d checked). They are best-evidence names from the libpk header plus the vtables,
  so all 7 get descriptive_names lines (logs/DESC_pkdtor.tsv), as B's 0x00C2CBD0 line does.

## Catalog (CATALOG_CHANGES.tsv)
- `CompilerFlags = '/O2 /Oy /W3 /EHsc'` on 0x00C2C700, 0x00C2CD90, 0x00C147D0, 0x00C2D0A0 and 0x00C2D080. That is the parent 0x00C2CBD0's
  value, which 0x00C2CC60 / 0x00C2D030 already carry.
- The lander compiles with the catalog flags, not the row's `// Flags:` line.
- Applied by logs/catalog_pkdtor.py as a hook after the pre stage (def60_c298 precedent).

## First hand-back reverted (2026-12-08)
Without /EHsc in the catalog, the four thin rows emitted a no-EH ~CEventContainer (25 B v retail 73) and ??_GCEventContainer (45 B v 30) at
the addresses this run respells: post pk NF532-4.

## Gates (re-land)
- Lander: 7 landed, 0 held; multi-target lines 21 -> 21.
- Tracker: exactly the 12 expected moves:
  - the 7 selves -> agree_descriptive;
  - the parent's funclets 0x01213A0B / 13 / 1E / 29 / AA0 -> agree_std.
- reloc_bindings: 2 adds, both witnessed in the run:
  - `??1CEventScript@@UAE@XZ -> 00c2cc60` (witness 0x00C2D0A0);
  - `??1CEventContainer@@UAE@XZ -> 00c2d030` (witness 0x00C2D080: under /EHsc its ??_G calls the dtor out of line, as retail does).
- pk: 0 NF532-4. The 73 B / 30 B forms are now in every object, and every gained ??_G / ??1 has one hash across the objects (evidence/SYMEQ.txt).
- Two R524-1 findings remain: the reachable 10-byte `__ehhandler$` statics of the two respelt dtors (0x00C2D030, 0x00C2CC60).
  - HEAD's objects have the same stubs under the old self names (`__ehhandler$??1CVtable_012b46b8@@QAE@XZ`, `__ehhandler$??1CEventScript@@QAE@XZ`).
  - Disassembly in both: `mov eax, offset $T<FuncInfo>; jmp ___CxxFrameHandler`. Only the local label number and the owner name differ.
  - Coordinator: accepted as rename-only, the def60_c298 precedent.
- The witness stage was run on its own after that pk report: 0 of 7 rows miss a pair, control 8 of 8, no derived adds (logs/witness.log).

## Held (AGENT_HELD.tsv, held/)
- 0x00C2C6E0 ??_GCFlagOverride and 0x00C2C6B0: they need a declared `virtual ~CFlagOverride();` in libpk/CEventScript.h.
- 0x00C38550: queue line 14460. Its made-up value-returning self binds 0x00C0B7B0 as `@SubPeek@8`. The class is unidentified. B's
  0x00C0B7B0 is untouched.
- libpk header requests (AGENT_HEADER_REQUESTS.tsv) are relayed to B in the coordination log.

## Pre-existing, seen in the witness table (not this run)
- 0x00C2C8F0 is bound `?HandleEvent@CEventScript@@QAEXPAUCEvent@@@Z`, but its self is the made-up `?HandleBlockParryEvent@CCombat_00c2c8f0@@...`.
- 0x00C19250 is bound as ??1PKCTRRedblackTree (QAE and UAE), but its self is `??1CListNode_00c19250@@QAE@XZ`.
