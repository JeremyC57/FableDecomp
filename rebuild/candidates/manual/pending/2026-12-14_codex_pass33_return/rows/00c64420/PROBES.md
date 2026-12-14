**Current selection**. See the [tested production unit](../../owner-checks/eax63/README.md) for the two older members, test results and required integration. This supersedes the independent caller hold below. Keep the assigned primary separate.

# Listener primary FX slot

Pass 33 recorded TCC_FAIL. The new /Od /W3 fixture includes only the public headers and exercises the private setter in its optimized object through a test-only friend declared exclusively around the fixture include. All 1,440 complete listener images pass. The production file emits no sibling definitions.

## Why the labels change

The GameCODA 2.10 release and debug EAX4Translation.obj names distinguish the private int setters, by-value GUID and non-const property pointer from the older public long declarations. The dispatcher is EAX4Context. EAXListener.obj and the CEAXBuffer constructor corroborate DeleteChangesList. The adjacent CommitEAX3 takes no argument. BINDERS.tsv lists old and new spellings and witnesses. The primary header already supports the authentic declarations. No header change here. GUIDS.tsv hashes the six 16-byte objects checked against the prior eaxguids.obj evidence.

## Caller and link checks

EAX_FIELDS.tsv records all 70 fields in the eight functions including the jump table and its selector destinations. They reproduce 2,643 bytes. EAX_LINKS.tsv independently checks the selected object, full linked instruction bytes, each call and data target in both object orders. The FABLE_TEST_EAX_FAMILY path passes 2,889 cases each way with the real dispatcher, all setters, list removal and commit. The test supplies change notifications, buffer callback and allocator. The separate 00C60930 destructor port replaces its ClearEvents call, matches 98 bytes and 7 fields including the unwind push, and passes 33 cases. Its two one-slot vtables end where the next separately addressed table begins. Both weak vector-deleting names fall back to the exact scalar implementations. See respell/00c60930/VTABLE.tsv.

## Hold for coordinator review

The landed 00C67AE0 had a second strong definition of 00C645D0. In the caller, VC7.1 reuses ECX after that setter. Declaration only and selectable inline both insert a two-byte reload before AirAbsorptionHF, producing 290 bytes. The isolated 290-byte draft passes 750 cases but cannot replace HEAD. The 288-byte caller plus exact 96-byte setter is in trials/held-eax/00c67ae0. Its own 750 cases and both integrated links pass with the standalone 00C645D0 object excluded. This is an Option S proposal under EXTRA_RULES R3.3. Do not land the group as a normal row or combine both strong definitions. The main assignment remains under caller review pending an ownership decision.

Another 120 compiler and declaration controls failed to retain the
288-byte caller together with a selectable setter. The 290-byte build
has an extra register reload. The 96-byte strong setter preserves the
original caller, so keep the grouped control for R3.3 review.

## Combined header recheck

See respell/00c67ae0/compatibility/option-s in the package root for the combined production build. Both individual tests passed against the same object, 750 caller cases and 4,500 setter cases. Both orders of the family regression passed with all 140 physical operands confirmed. Keep the standalone strong-definition gate under review.

A second combined-header build in respell/00c67ae0/compatibility/one-strong gives the 96-byte setter strong ownership and emits the 288-byte caller as a selectable inline body. This preserves both original field lists. The merged family passes 2,889 cases per order with 70 checked fields in each executable. Both individual tests pass on the same object. See INTERNAL.tsv for the discarded private reference and INPUTS.tsv for suppliers. The original inline spelling is unproven. This remains a separate grouped control and leaves the independent caller hold open.

## Direct private call and SDK ownership follow-up

The prior test implemented the real GetEAX4FXSlot service at 00C66330 as a test bridge. It was selectable but could be displaced by the actual getter. The revised standalone test uses ListenerFixture, friended only around the test include with private access preserved. The production source, object and shared headers remain unchanged. The full-source fixture scan finds zero overlapping services. Both orders pass 1,440 listener image cases each. compatibility/guarded/ACCESS.tsv checks both direct call targets in linked memory. An earlier explicit template-static registration was discarded under reference elimination. It is excluded.

The new family test compiles without the friend via /DFABLE_TEST_EAX_FAMILY and calls the public dispatcher directly. CodaFree is now a selectable observer with a null smoke call. It and both controlled services have selection 2. The original compatibility/eax* results predate these fixture changes. The current links are in compatibility/guarded. Both production orders pass 2,889 cases each. SELECTIONS.tsv and PHYSICAL_FIELDS.tsv check the six standalone fields, 70 family fields and every selected method including both calls to the assigned setter. The family uses the exact 00C67AE0 and 00C645D0 Option S pair from respell/00c67ae0/compatibility/option-s and excludes the standalone candidates.

SDK_OWNERS.tsv records member hashes, symbol spelling and COFF selection in both GameCODA 2.10 archives. Seven listener methods share EAX4Translation.obj, including both members of the held pair. DeleteChangesList is in EAXListener.obj. Release entries are no-duplicates, selection 1. Debug entries are ordinary strong definitions. Neither establishes an original inline setter or caller. The single-strong alternative remains experimental. Keep the cross-row caller review open pending an R3.3 unit decision.
