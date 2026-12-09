# run delobj (agent NFB25, 2026-12-09): 0x00C33100 -> `??3CCodaObjectBase@@SAXPAX@Z` (F-NFB24-10)

Base: wt_BEH69 = main at cf7522be6d. Independent of run salvoice (no shared row, header or table line). HAND_TABLE_CHANGES and T3_PULL are
empty; CATALOG_CHANGES has 1 line (CompilerFlags gains /EHsc). No header change (no ppid).

| row | self (old -> new) | change | grade new / after (ns, strict) |
|---|---|---|---|
| 0x00C33100 | `_Forward` -> `??3CCodaObjectBase@@SAXPAX@Z` | thin row: `#include` of the 0x00C3DDE0 source | RELOCATION_MATCH PASS / PASS |

- **Identity (verified):** 0x00C33100 is 5 bytes, `jmp 0x00C3C370` (`_CodaFree`). SDK 2.10 CODAApi.lib Release ApiGlobal.obj carries the COMDAT
  `??3CCodaObjectBase@@SAXPAX@Z` with the same 5 bytes and the relocation `_CodaFree` (evidence/SDKCMP.txt). All 32 retail call sites are
  EH unwind funclets (evidence/CALLERS_00c33100.txt, raw scan; every container is a landed `Unwind@` row): the cleanup of a `new` whose
  constructor throws. The VC7.1 object of row 0x00C3DDE0 (CAudioSystem::CreateListenerState, `new` of a CCodaObject class under /EHsc) emits
  the copy byte-equal and its funclet calls it. Basis `one-source:gamecoda-sdk`; in no PDB set.
- **Inferred, not proven:** that scalar `operator delete` (and not `operator delete[]`) is the one at 0x00C33100. Both SDK COMDATs are the
  same 5 bytes; the split rests on the two factories' funclets 0x01215020 / 0x01215040 calling 0x00C33100 from a scalar `new` (their objects
  reference `??3CCodaObjectBase`), and on 0x00C33110 (same bytes, 6 funclet call sites) being the other copy (F-NFB25-2).
- **Form:** an inline's out-of-line copy has no source of its own, so the row is a thin row of an emitting TU (precedents: NFB12 pkdtor,
  NFB16 pkctr1). The emitter chosen is 0x00C3DDE0; its catalog entry is '/O2 /Oy /W3 /EHsc', so the thin row takes the same flags
  (CATALOG_CHANGES). The row object therefore also carries that TU's other COMDATs, with the statuses the parent row has today (pk: 2 EQ,
  2 EQ_AMBIG for the parent and its funclet block, NOADDR for `??2CCodaObjectBase`, `??0CListenerState`, `??_GCListenerState`, the `$L` label).
  None is new to the tables.
- **Cut:** no reloc_bindings line targets or is witnessed by 0x00C33100, and it had no self_symbols line: one name after the run. The 32
  funclet rows need no source change. Measured on the emitter's HEAD object: with the run's self_symbols line alone, pk grades its
  `??3CCodaObjectBase` copy EQ at 00c33100 (NOADDR at HEAD), so **no table line is added** (evidence/DEPENDENT_PK.txt). Funclet parents that
  still spell the cleanup as the global `??3@YAXPAX@Z` or a row-local stand-in are unchanged (old debt, not touched: only the two objctor
  factories were checked).
- Ownership: not in UNMATCHED_ROWS.tsv, no acctB rows.txt, no T3 line.
- **Tables:** SELF_SYMBOLS 1 (a first line); relabel 1 (CCodaObjectBase / operator delete); TABLE_CHANGES none; DESCRIPTIVE_NAMES 1;
  EXPECTED_MOVES 1 (standin -> agree_descriptive; evidence/TRACKER_MOVES.txt shows exactly this).
- **Gates:** grades head / new / after ns + strict PASS; relsym 2 lines, both UNDEF symbols of the included 0x00C3DDE0 TU that HEAD has for
  that row (`??_GCListenerState`, `?g_lastError_0143bb48@@3JA`), 0 vftables unbound; pk 0 NEQ; witness: 0 table lines, nothing derived;
  purity genuine; passchk (HEAD test unchanged); land_check pre stops at the claim stage only; lcrest PASS.
