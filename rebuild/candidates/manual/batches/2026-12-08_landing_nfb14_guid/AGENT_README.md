# Run guid (agent NFB14): 0x012B8FF4 is __uuidof(0)'s `__GUID_00000000_0000_0000_0000_000000000000`

**Serves:** account B's queue line acctB_b12b19, line 14471 (B's NAME_FIXES_00c5e4e0.tsv).

**Decision: the SDK name wins.** Before this run, 0x012B8FF4 had two names (tracker split_unknown):
- `?g_anyDeviceGuid@@3U_GUID@@B`: a descriptive style guess, bound by row 0x00C5DB40.
- `__GUID_00000000_0000_0000_0000_000000000000`: bound by B's row 0x00C5E4E0, CSalOutputKS::Create.

Neither name is in any PDB set. The evidence favours the second:
1. **The SDK object defines it** (evidence/SDK_GUID.txt, llvm-nm / llvm-objdump -r / llvm-readobj).
   - GameCODA 2.10 CODAApi.lib (also CODAApiDbg / OpenAL32*) member SalOutputKS.obj defines `__GUID_00000000_0000_0000_0000_000000000000`.
   - It is the name VC7.1 generates for `__uuidof(0)`: a pick-any (`Any`) COMDAT in .rdata.
   - The object references it from CSalOutputKS::Create (retail 0x00C5E4E0) and dsEnumDevices (retail 0x00C5E220).
2. **Retail places 0x012B8FF4 inside that object's .rdata run.**
   - That object's "DllGetClassObject" string is at 0x012B900C.
   - Its `__GUID_00000001...` is at 0x012B8DC0 (bound under that name).
   - Its other `__GUID_` data are at 0x012B90D8 to 0x012B9120.
3. **One address, one datum.**
   - A TU-local `const _GUID g_anyDeviceGuid` would be its own datum at its own address: retail has no ICF, data included.
   - 0x00C5DB40 reads exactly 0x012B8FF4, so it reads the same pick-any `__GUID_` datum as the SDK code.
   - With `&__uuidof(0)` the row emits that same COMDAT (selection Any, like the SDK object) and still grades RELOCATION_MATCH.

The name is one-source (SDK), so it takes a descriptive_names line (basis `one-source:gamecoda-sdk`), which replaces the `style` line.

## Row (1): 0x00C5DB40 CDSoundAccelerationQuery::FindDeviceInterface
- **Source:** `extern const _GUID g_anyDeviceGuid;` is removed, and `deviceGuid = &g_anyDeviceGuid;` becomes `deviceGuid = &__uuidof(0);`. The comments are updated; nothing else changes.
- **Self:** unchanged, `?FindDeviceInterface@CDSoundAccelerationQuery@@QAEXPBU_GUID@@@Z`.
- **Test:** tests/00c5db40_test.cpp renames its local stand-in to `nullGuid` (g++ has no `__uuidof`). It prints `00c5db40_TEST PASS`.

## reloc_bindings
- **Deleted (TABLE_CHANGES.tsv):** `?g_anyDeviceGuid@@3U_GUID@@B 012b8ff4 00c5db40`.
- **No add.** `__GUID_00000000_0000_0000_0000_000000000000 012b8ff4 00c5e4e0` already binds the pair. A second line for the same (symbol, target) would make apply_table refuse the table.
  - 0x00C5DB40's new reference resolves through that line (witness stage: other_witness / self).
- No other line names g_anyDeviceGuid, and no landed source or test keeps the name.

## descriptive_names
- DESCRIPTIVE_REMOVES.tsv: `012b8ff4 ?g_anyDeviceGuid@@3U_GUID@@B style`.
- DESCRIPTIVE_NAMES.tsv: `012b8ff4 __GUID_00000000_0000_0000_0000_000000000000 one-source:gamecoda-sdk`.

## Gates (evidence/)
- **Grades:** non-strict RELOCATION_MATCH, HEAD and new. Strict HEADER_POLICY, HEAD and new: unchanged and not caused by this run (DEBT.tsv D-NFB14-2).
  - engine/CDSoundAccelerationQuery.h exists (WARN SHARED_HEADER_AVAILABLE) but lacks this member, so the row keeps its local model.
- **Checks:** RELSYM 0 problems; pk shows no symbol verdicts either side; PPCHECK same / same; PURITY genuine / genuine; VTGATE2 / vtmi OK.
- **Tracker:** 0x012B8FF4 split_unknown -> standin. One name is left, the one-source descriptive line.
  - Simulated with x/guid_descriptive_names_after.tsv, which is the worktree table minus the style line plus the SDK line.
- **Witness stage:** 0 table lines. The pair `00c5db40 +135 dir32 __GUID_0...0 -> 012b8ff4` is other_witness / self.
- **land_check:** pre stops only at the claim; lcrest PASS. No T3 line, so there is no T3_PULL.

The same pattern sits at 0x012B8DC0: `?KSDATAFORMAT_SUBTYPE_PCM@@3UGUID@@B` (witness 0x00C56EC0) against `__GUID_00000001_...` (0x00C5E650). It is out of scope and is listed in FLAGS.tsv.

Note: B's row 0x00C5E4E0 (CSalOutputKS_Create_00c5e4e0.cpp, lines 12-13) still names `?g_anyDeviceGuid@@3U_GUID@@B` in a comment describing the old binding. It is B's row and is not edited here; the comment goes stale once this run lands. Checked against main on 2026-12-08: no other source, test, header or table line names g_anyDeviceGuid, and `__GUID_0...0 012b8ff4 00c5e4e0` is still in main's table.
