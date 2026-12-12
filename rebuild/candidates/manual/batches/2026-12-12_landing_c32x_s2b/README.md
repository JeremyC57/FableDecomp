# Landing c32x_s2b (2026-12-12): Codex pass 32 row 0x00C425E0 DecodeXboxAdpcm (descriptive), test ported, one R-EHSTATIC debt line

Agent C32X (slice S2, run s2b); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of the in-place run s2bi (batch 2026-12-12_landing_c32x_s2bi: 0x00C5EFA0 / 0x00C5EFB0 respelled to
`??0` / `??1CImaAdpcmCodec@@QAE@XZ`), committed together. Codex's source; the test is the agent's port and links the row object.
Agent README: AGENT_README.md.

| address | row | grade (strict + plain, /EHsc) | test |
|---|---|---|---|
| 0x00C425E0 | `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` (descriptive, `style`) | RELOCATION_MATCH | PASS, 216 decoder cases, 60 exception cleanups |

## Names
The leaf is in no PDB name set, FSE, EgoCore or the strings: one descriptive_names line, basis `style` (the agent's
`best-evidence:behaviour` was changed by the coordinator to a form descriptive_check.py accepts). Its landed caller 0x00C34630 already
spells it. MANIFEST_RELABEL replaces the manifest's `Hero_ProcessExperienceBlockParry`, which is wrong for this body; one address, one name.

## Gates
- vland --land 1 win of 1, strict headers + strict leaf, own `// Flags: /EHsc`. Table: 5 adds (codec ctor / dtor, Convert,
  CreateImaAdpcmFormat, Initialize; witness 00c425e0); multi-target 20 -> 20. objcheck9: 1 `leaf:` line = the descriptive leaf (expected).
- Flags: the first chain run stopped on a normalizer gap in c32book.py (catalog `/O2 /Oy /W3 /EHsc` is BASE_FLAGS + extra,
  verify_and_land.py:740; the source carries `/EHsc`). Fixed in this commit (strip a leading BASE prefix); flags bad 0; manifest bad [].
- Tracker: exactly the 1 expected move (0x00C425E0 agree_unverified -> agree_descriptive), 0 new splits (base taken after s2bi).
- Length: the catalog interval is 224 B including 7 INT3; the function is 217 B and grades on those.

## Debt (DEBT.tsv): R-EHSTATIC, coordinator ruling 2026-12-12
The gained check holds `__ehhandler$?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` (static, 10 B, reachable) and reads it NOADDR: pk_all resolves TU-local
names only through the leaf's relocation pairs, and those give none for EH statics. By the letter of R524-1 a reachable gained copy that is
not EQ fails. Ruling: a compiler-generated TU-local EH static (`__ehhandler$`, `__unwindfunclet$` / `$L` funclet) reading NOADDR is exempt from
R524-1 when pk_all `--addrs` with the retail operand addresses reads it EQ; it lands with a debt line. Coordinator's evidence (the agent's
ehcheck file was a traceback, FABLE_EXE unset, and was replaced):
- Retail (evidence/RETAIL_EH_BINDING.txt): the leaf prologue `push 0x012152D8` at 0x00C425E2; the funclet 0x012152D0 is
  `lea ecx,[ebp-30h]; jmp 0x00C5EFB0` (the codec destructor, respelled by s2bi).
- pk_all on the landed object with those addresses (evidence/PK_00c425e0_ehcheck.tsv): `$L470` EQ at 0x012152D0, `__ehhandler$` EQ at
  0x012152D8 (relocations masked; the binding above gives the addresses). Without them (PK_00c425e0_plain.txt): both NOADDR.
- Both are storage class 3: no LNK2005, no table address. Landed /EHsc rows (e.g. 0x00C56860) give the same NOADDR line.

## Follow-up
0x012152D0 (Unwind@012152d0, a Codex row) is this row's unwind funclet; it can be built now that this row's landed path exists (S2U).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
