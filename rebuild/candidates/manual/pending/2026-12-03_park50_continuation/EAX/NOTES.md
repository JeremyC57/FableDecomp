# park50 EAX: 0x00C51F50 CCodaEAX::SetEAX4Buffer (porter P50EAX, 2026-12-03)

HEAD FullDecomp 8dad523896 (tables 01:07:02Z), no LANDING_IN_PROGRESS during any grade. Locks P50EAX: 00c51f50, 00c51f00, 00c68510,
00c597e0 (released at hand-back). Verdict: **held** on two rulings (RULINGS_NEEDED R-P50EAX-1: the 0x00C51A20 RELOC_NAME; R-P50EAX-2: the 0x00C51F00 emission harness). The unit is held whole: each co-row alone opens a split. Everything else is shown below.

Housekeeping: at the start I ran `git log --oneline -3` and `git status --short` (read only) before reading the digest's "never run git"
rule. Nothing was written; it is not repeated.

## What Codex delivered, and what holds up
- `eax/final/replay/source.cpp` (= `selected/s.cpp` = `sources/00c51f50.cpp`): the SDK-shaped body. Re-graded here: RELOCATION_MATCH PASS,
  2288 bytes. The length is right: code to the `ret 14h` at 0x00C527CA, a 3-byte pad, the 28-entry jump table ending at 0x00C52840.
- Its "masked differences 0" / "LOCAL_VERIFIED" do not mean our gates: at HEAD the row grades strict RELOC_IDENTITY, and name_gate
  FAIL (6): no DESCRIPTIVE line for the self, **two new splits** (0x00C51F00 and 0x00C68510, each with one landed spelling today), and
  3 RELOC_NAME warnings.
- Its test defined `CCodaEAX::Create()` (a header class member) to reach the private method, built GNU scaffolding, and stubbed
  `~CCodaObjectBase`, `~CEAXBuffer` and `CodaFree`. Rewritten (below).
- `headers.patch` / `selected-source-and-headers.patch` are not used. The row needs no header change: both opt-ins
  (FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY, FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30) are already at HEAD. The patch also
  deletes `SetEffectProperty_00c68f90` from CEAXListener.h (not add-only; landed 0x00C52840 calls it).
- Names: I re-read the GameCODA 2.10 SDK libs myself (llvm-nm, CODAApi.lib and CODAApiDbg.lib; release disassembly of CodaEAX.obj and
  SalBaseVoice.obj). All four spellings this unit uses are defined in both libs. No PDB set has any CODA name, so each is a DESCRIPTIVE
  one-source:gamecoda-sdk line. Codex's whole EAX_NAME_FIXES list was checked the same way (EAX_NAME_FIXES_CHECK.tsv): 94 in both
  libs, 5 in neither (F-P50EAX-4). That file shows only that each SYMBOL exists in the SDK. Whether it belongs at Codex's ADDRESS was re-verified only for the four adopted here (body shape against the SDK release object and the retail call graph).

## Retail read against the object
- The object has exactly three calls out: `SetEAX4Source` at +0x6c (ALLPARAMETERS) and +0x2c9 (ROLLOFFFACTOR), and the inlined
  `SetEAX4Source` at the common tail (+0xe0 `EAX4Source`, +0xf5 `ProcessChanges`). The SDK release SetEAX4Buffer also calls
  SetEAX4Source out of line. That is VC7.1 /O2 auto-inlining a same-TU function once. The header's inline models it, and the row
  object then carries a pick-any out-of-line `SetEAX4Source` copy, which pk reads **EQ at 0x00C51F00**.
- That copy is why 0x00C51F00 must become the same symbol. A strong owner beside the pick-any would be a NoDuplicates/Any pair.

## The unit (UNITS/EAX4): close both splits without a new one
1. **0x00C51F00** becomes the emission of the header inline. It is a function-template explicit instantiation that names the private
   member (an explicit instantiation skips access checks) and returns its address. That makes VC7.1 emit the same pick-any copy.
   - Probe 1 used a class template with a static data member. name_gate flagged LOCAL_CLASS on the harness struct.
   - Probe 2 used the function template. That cleared the flag.
   - The result is raw EQUAL to the HEAD leaf (76 bytes).
2. **0x00C68510**: self respell to the SDK declaration `int CEAXBuffer::EAX4Source(unsigned long, void*, unsigned long, _CHANGES**)`, which
   the header already has under SOURCE_PROPERTY. The body is unchanged and the 1184 bytes are raw EQUAL.
3. **0x00C597E0** (the other binder of 0x00C51F00): ported off its row-local CCodaVoice / CEAXManager / `g_pEAXManager` models onto
   CSalBaseVoice.h + CCodaContext.h + CCodaEAX.h.
   - The SDK virtual order (CSalVoice.h, PASS22 branch) puts IsSoftware at slot 4 (+0x10) and EAXSet at slot 15 (+0x3c). That is what
     retail does: the vtables put 0x00C597E0 at +0x3c, and the body calls +0x10.
   - `[0x0143BB70]` is `CODA.m_EAX` (CODA 0x0143BB58 + 0x18, `GetEAX()`). The voice's EAX source is `m_pEAXSource` +0x50.
   - The friend `CSalBaseVoice` comes from FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30, at HEAD.
   - The first compile failed: GetEAX needs FABLE_RETAIL_PASS22_CCODA3D_CREATE (the header comment says so). Added. The second compile matched.
   - The bytes are equal except the DIR32 addend (+0x21: 0 v 0x18). The SDK 2.10 release EAXSet body is only `return -9`: the native
     build differs. The name is the SDK slot's.
4. Table: SetVoiceProperty and SetSourceProperty_00c68510 deleted (census: no other landed emitter); EAX4Source and SetEAX4Source added;
   QueueCommit K rewitnessed to 0x00C52980 (still emitted). `apply_table --dry`: misses 0, multi-target 21 -> 21.
5. Tracker (H, U, U+NEW sandboxes; expectations written first): exactly the expected moves, 0 new or wider splits.

## The one item left
`?ProcessChanges@CCodaEAX` at 0x00C51A20 is bound by the NEW row and by 0x00C51F00. The catalog label there is `CEAXManager::QueueCommit`,
so both grade strict RELOC_IDENTITY and name_gate FAIL (1).
- The spelling is already landed at that address (0x00C52840, ruling R-WM4EAX-1) and queued (land1120nf165), and the split stays 3 -> 3.
- Relabelling 0x00C51A20 alone is known to break landed 0x00C51EB0 (wfm4 round-3 probe). The real fix is the 0x00C51A20 cluster port
  (F-P50EAX-1), which cascades into 0x00C52980's row-local models and the 0x00C4F600 naming decision.
- No ruling covers it:
  - R-WM4EAX-1 covered a co-row whose warning was pre-existing.
  - RN-WM4STAM-2 needs a subset of HEAD's warnings. On co-row 0x00C51F00 the warning is new: HEAD bound QueueCommit K, which agreed with the label (strict HEADER_POLICY at HEAD).
  - R-WFM4-4 (b) fails.

  Hence R-P50EAX-1. The 0x00C51F00 harness form has no precedent either (R-P50EAX-2, with the Option S alternative).

## Tests (R-WFM4-1)
- **0x00C51F50:** links the row object. The test sees only the declaration, so its self-contained link fails and the lane links the
  row's /O2 object.
  - Explicit-instantiation access to the private member; CCodaEAX and CEAXBuffer live in raw storage; EAX4Source and ProcessChanges
    are instrumented stubs.
  - The scenarios are Codex's.
  - Mutations m1, m3, m4 and m2b FAIL. m2 is an equivalent mutant: a dead store, byte-identical object.
- **0x00C51F00:** the same pattern, 4 scenarios. A header-overlay mutation, `ProcessChanges(lpChanges, 0)`, FAILs.
- **0x00C597E0:** links the row object.
  - A fake vtable whose slot 4 is a thiscall member; explicit-instantiation access to `m_pEAXSource` / `CODA.m_EAX`; a stub SetEAX4Source; a layout check of +0x50.
  - The `-9 -> -8` mutation FAILs.
- **0x00C68510:** the HEAD test with the method renamed (F-P50EAX-3).

## Not shown (would be needed for `ready`, besides the ruling)
- A definer link with a planted control. I did a source census instead: `SetEAX4Source` has no strong definer; it is two Any copies.
- laymove: no modelled layout changed. 0x00C597E0's +0x50 / +0x10 are proven by the raw bytes and the test's layout check.

## Round 2 (porter P50LAND as P50EAX, 2026-12-03, after COORDINATOR_RULING.md)
- R-P50EAX-1: checked the six PDB name files for CCodaEAX / CEAXManager / QueueCommit / ProcessChanges: 0 hits each
  (UNITS/EAX4/evidence/pdb_grep_c51a20.txt). Neither spelling at 0x00C51A20 is PDB-proven, so no relabel; the RELOC_NAME stays as
  DEBT F-P50EAX-1 (split_unknown 3 -> 3, re-measured in the H / U / U+NEW tracker records at today's HEAD).
- R-P50EAX-2: 0x00C51F00's harness rewritten from the function template to the EXTRA_RULES class-template form (anonymous namespace,
  Fidelity line, never called), named CSetEAX4SourceReference; LOCAL_OK.tsv added. Re-proved: leaf 76 raw EQUAL to HEAD, helper in
  ?A0x62e5d35c, pk NOADDR n/n, name_gate FAIL (1) (only the R-P50EAX-1 RELOC_NAME) with --local-ok, test PASS.
- Records fixed for landing: RESULTS.tsv ACCEPT (was HELD); DESCRIPTIVE.tsv got header lines (apply_records reads [1:]); the 00c597e0
  REMOVE line was dropped (apply_records would delete the replacement too); relabel.tsv has no header (relabel_tab asserts on it).
- Landing-faithful grade: unmodified recheck.py in a shadow with the rows but the OLD catalog (what land_scripted sees before
  land_all relabels): all three RM PASS with their Leaf symbols. Strict in a shadow with relabel + table.
- Definer link with planted control (EXPECT.txt first): +0 for the unit and NEW, +1 exactly for the control copy of 00c68510.
- laymove: m_pEAXVoice 80 = m_pEAXSource 80; CCodaContext.m_EAX 24 (0x18).
