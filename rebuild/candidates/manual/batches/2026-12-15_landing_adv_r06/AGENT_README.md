# Advisor work kit r06: the GameCODA EAX4Translation family, with 0x00C64420 and the Option S pair 0x00C645D0 + 0x00C67AE0 (2026-12-15)

RULINGS Q5 0x00C64420 (`CEAXListener::SetEAX4ContextPrimaryFXSlotID`), done as one kit:
- the caller 0x00C683C0 is ported onto `engine/CEAXListener.h` and respelt (RULINGS "kit 1");
- 0x00C67AE0's strong duplicate body of 0x00C645D0 becomes an Option S unit with its owner (RULINGS "kit 2", coordinator: Option S if same-object
  membership can be shown, which this kit shows);
- the new row 0x00C64420 lands on the SDK name.

The family's other members, which these rows call, are respelt with them (0x00C64630, 0x00C646E0, 0x00C67F60) so every address keeps one name.
Staged and gated, nothing landed. Gated on origin/FullDecomp bd6c9af535 by `land_check.sh` (`logs/land_check.log`). Last line of a passing run:
`ADV_R06_GATES_PASS`.

## Names (one source: the GameCODA 2.10 SDK)
Every new spelling is the decorated symbol in GameCODA 2.10 `CODAApi.lib` / `CODAApiDbg.lib`, member `EAX4Translation.obj`: private `int`
setters, by-value GUID, non-const record pointer. No PDB or RTTI covers this layer, so each address gets a `descriptive_names.tsv` line
`one-source:gamecoda-sdk` (as 0x00C60410 `DeleteChangesList` already has).

| Address | Was (landed, descriptive) | Now (SDK) | Row |
|---|---|---|---|
| 0x00C64420 | `?SetPrimaryFXSlotID@CEAXListener@@QAEJU_GUID@@@Z` (binder only) | `?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z` | new row, 426 B |
| 0x00C645D0 | `?SetDistanceFactor@CEAXListener@@QAEJM@Z` | `?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z` | Option S owner |
| 0x00C64630 | `?SetAirAbsorptionHF@CEAXListener@@QAEJM@Z` | `?SetEAX4ContextAirAbsorptionHF@CEAXListener@@AAEHM@Z` | in place, renamed file |
| 0x00C646E0 | `?SetHFReference@CEAXListener@@QAEJM@Z` | `?SetEAX4ContextHFReference@CEAXListener@@AAEHM@Z` | in place, renamed file |
| 0x00C67AE0 | `?SetAllParameters@CEAXListener@@QAEJPBU_EAXCONTEXTPROPERTIES@@@Z` | `?SetEAX4ContextAll@CEAXListener@@AAEHPAU_EAXCONTEXTPROPERTIES@@@Z` | Option S thin |
| 0x00C67F60 | `?CommitDeferredSettings@CEAXListener@@QAEJXZ` | `?CommitEAX3@CEAXListener@@AAEHXZ` | in place, renamed file |
| 0x00C683C0 | `?SetContextProperty@CEAXListener@@QAEJKPBXKPAPAU_CHANGES@@@Z` | `?EAX4Context@CEAXListener@@QAEHKPAXKPAPAU_CHANGES@@@Z` | in place, renamed file |

0x00C68F90, the FX-slot dispatcher, also commits through 0x00C67F60. Its call is respelt in place to `CommitEAX3` (bytes unchanged). The
pasted-model tests of 0x00C68F90 and 0x00C68510 have the same word respelt.

## Same-object evidence for the Option S pair (SDK_MEASURE.txt)
- **SDK object membership (measured here).** In GameCODA 2.10 `CODAApi.lib`, archive member `EAX4Translation.obj` defines both
  `SetEAX4ContextDistanceFactor` (96 B) and `SetEAX4ContextAll` (288 B). Both sizes equal retail's.
  - With relocations masked, the SDK's `SetEAX4ContextAll` differs from retail in 2 bytes only. So the SDK's own compile, with both bodies in
    one TU, already shows retail's ecx reuse after the distance setter.
  - The archive is not the exact build retail linked (its CommitEAX3 is 2025 B against at most 1120 B in retail), so it is used as membership
    evidence, not as a byte oracle.
- **Second source.** Codex pass 33 `rows/00c64420/compatibility/guarded/SDK_OWNERS.tsv` (read as data) records the same membership for the
  release and debug archives.
- **Why the unit matters (measured by pass 33, PROBES.md).** With 0x00C67AE0 alone in a TU, VC7.1 reloads ecx before
  `SetEAX4ContextAirAbsorptionHF`, giving 290 B. With the distance setter's body in the same TU, it does not, giving retail's 288 B. The earlier
  landed text got the same effect with a second strong copy of 0x00C645D0. This kit replaces that copy with the owner unit, so there is one
  strong definition and the thin row includes the owner (`OPTION_S.tsv`).

## Header (engine/CEAXListener.h)
- Inside the existing `FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT` opt-in:
  - the Platform SDK `extern "C" inline IsEqualGUID` (the SDK object carries `_IsEqualGUID`). Each pass 33 row had defined its own copy;
  - a test-only `friend struct CEAXListenerTestAccess` under `FABLE_TEST_CEAXLISTENER_ACCESS`, the repo's `FABLE_TEST_*_ACCESS` pattern
    (CTCBattleCharge.h, CTCMeleeTrap.h), so the tests reach the private setters without `#define private`.
- The descriptive `CommitDeferredSettings` declaration is hidden when the opt-in is on (one name per address).
- For every includer that does not define the opt-in, the preprocessed text is unchanged: the header equivalence check covers 31 includers, and
  only the 7 kit rows differ.

## Tests
Every family test now includes its row's own unit (no pasted model) plus the shared `rebuild/tests/00/c6/EAX4TranslationFixture.inc`, which holds
the eaxguids GUID values and zero-filled listener storage. The callees outside the unit are recording stubs. All 8 PASS under the lander's check
(vt.py).

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 9 / 9 RELOCATION_MATCH, test PASS (0x00C64420 new; 0x00C645D0, 0x00C64630, 0x00C646E0, 0x00C67AE0, 0x00C67F60, 0x00C683C0, 0x00C68F90, 0x00C68510 owners) |
| header equivalence | 31 includers, 7 differ, all kit rows |
| pk_all | 0 gained NEQ |
| vtgate2 | no vftable in these objects |
| real VC7.1 link | row link (Option S: the parent 0x00C645D0 object stands in) LNK2005 0; owner link 8 objects, LNK2005 gained 0 |
| tracker | 7 moves = EXPECTED_MOVES.tsv: all seven addresses agree_unverified -> agree_descriptive (one-source SDK names) |
| residual-binder census | 0 after RESIDUAL_OK.tsv (the `SetAllParameters` hits are CEAXBuffer::SetAllParameters 0x00C67C00 and the substring SetReverbAllParameters) |

## Left as they are (noted for the naming queue)
- 0x00C60AF0 (`CEAXListener::Reset`) still binds 0x00C60410 as `?ClearEvents@CEAXListener@@QAEXXZ`. The self of 0x00C60410 is already the SDK
  `DeleteChangesList`, so this is a pre-existing two-name address outside this family.
- 0x00C68F90 keeps the placeholder member name `SetEffectProperty_00c68f90`. The header's CCODAEAX_SOURCE_BINDERS block suggests the SDK
  name `EAX4FXSlot`; that is a separate respell.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r06. Independent of r01-r05.
