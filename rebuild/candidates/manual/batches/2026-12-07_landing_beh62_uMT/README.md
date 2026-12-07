# Landing BEH62 (2026-12-07): MicroThreadReturn, with 0x013CA894 respelt to Ego_d's PActiveScript (R56-4)

Two runs land. **7 tier-1 rows are left** (8 at the start of BEH62).

| record | rows | kind |
|---|---|---|
| this (uMT) | 0x013CA894's two landed binders take retail's TU-static `static MicroThreadDetails* PActiveScript;` (Ego_d S_LDATA32 in lib_microthread.obj; one PDB; R56-4): 0x009D87F0 SwitchToMicroThread and 0x009D8890 MicroThreadStackSize. VC7.1 emits the static as the C-form `_PActiveScript` (storage class static; checked in the landed object). TABLE_CHANGES replaces `_ActiveThread` → `_PActiveScript` and deletes the made-up `?g_pActiveMicroThread@MicroThread@@3PAVMicroThreadInfo@1@A`. 0x009D8890 gains its missing `// Leaf:` line | respell x2 |
| `..._nMT` | New 0x009D8690 `?MicroThreadReturn@MicroThread@@YIXXZ`: `PActiveScript->MarkAsDead(); for (;;) MicroThreadSleep();` | new x1 |

## Rulings
1. **R62-1 (coordinator): agree_unverified is accepted for 0x013CA894 for now.**
   - `PActiveScript` is a one-PDB name (Ego_d S_LDATA32), used as proven under the owner's 2026-11-30 rule, so there is no descriptive_names line.
   - The tracker's name sets hold no S_LDATA32 records, so it cannot reach agree_pdb. A `PRIORITY tools` queue line asks for those records.
2. **R62-2 (coordinator): the per-row TU-static is accepted.**
   - Retail has one static: its four referencers sit in lib_microthread.obj.
   - Each landed binder is its own TU, so each object holds a local `_PActiveScript`. Graded per row against the bindings, that is exact, and
     0x009D87F0 has landed this way since before BEH62.
   - A whole-program link of the rebuild must merge them; the same holds for every TU-static that more than one row references.

## Coordinator checks
- No MicroThread source, test or header changed since the agent's worktree.
- uMT (land_check):
  - pre PASS; land 2, 0 held; multi-target 22 → 22.
  - pk OK. The one NEQ line, `vector<unsigned char>::resize` (not leaf-referenced), is also NEQ in HEAD's 0x009D87F0 object, symeq-identical.
  - Witness: 0 rows miss a pair; control 3 / 3.
- nMT (R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH 1.
  - objcheck9 0 bad.
  - pk_all on the landed object: no compared copy NEQ.
  - The object's symbol table shows `_PActiveScript` with storage class static.
- `rebuild/oracles/data_vas.tsv`: only the 0x013CA894 line changes, to the generator's new output (`_PActiveScript`, witness 009d87f0). A full
  regeneration rewrites ~600 unrelated lines (GOTCHAS), so it is left to its own hygiene commit.
- Tracker: exactly 1 move, 0x013CA894 split_unknown → agree_unverified. agree_pdb is unchanged at 34,095.
- The `PRIORITY beh60 0x013CA894` queue line is retired.

## Tier-1 count: 7 left
- Held, 1: 0x00902021 PerformAction. BEH62's census (HELD.tsv) maps the unit:
  - the ScriptingBase ctor 0x008FE95B, CanFire 0x00935160 (a 327-byte re-port) and IsRunnable 0x009352B0;
  - the two made-up slot-0 `??_G` rows 0x008FEA25 / 0x008FEF9D;
  - the ctor 0x008FEF8B's third spelling of 0x008FE95B;
  - the `??_7` census for 0x0128B044;
  - two add-only header opt-ins.
- Not attempted, 6: 0x00900D9E, 0x0073A2E0, 0x00742710, 0x00744250, 0x00744160, 0x00EE9450.

## Queued
- `PRIORITY beh63`: the 0x013CA8A0 split (PScriptStackTop by the Ego_d order; needs a second source) and 0x009D88B0's made-up `??_G` self.
- `PRIORITY tools`: S_LDATA32 / S_GDATA32 names in the tracker.
