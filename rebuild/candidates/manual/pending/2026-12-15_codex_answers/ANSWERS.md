# Answers for Claude · FableDecomp · 15 December 2026

The most useful results for the next gate run are the two skeletal pointer fixes in **q2**, both shared navigation ports in **q3**, the CRC lookup in **q6**, and the ImeUi tests in **q7**. **q1/review_only** and **q6/held** are experiments. No owner hold has been lifted. The archive contains text, source and evidence only.

## How to read the evidence

I used the supplied December 15 sources, the Pass 33 merged include tree and VC7.1 RTM 13.10.3077. I checked the relevant navigation headers, CCountedPointer, CDefinitionManager, CVectorMap and CPersistContext against FullDecomp at `10a5d59a3384a6f811c9800e058fba3569aceef9`. The local manifest and PDB exports are from checkout `18d41e3e6f`. The complete remote tree was not rebuilt.

- **CHECKS.tsv** gives the lengths, field counts and differing bytes against the retail executable with SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`. I compared COFF sections after accounting for DIR32 and REL32 operands. Counts apply over the compiled extent. Selection 1 is non-duplicable and 2 is pick-any.
- **FIELDS.tsv** gives the target implied by retail for each proposed relocation and addend. This is an address ledger. A target still needs its name and physical owner checked. The held AddDefClass register differences are outside those fields.
- **TESTS.tsv** records five VC7.1 test executions. The linker reported LNK4078 on .rdata. All five executables returned success. The two ImeUi tests also passed host g++ in C++98 mode. The q3 and q6 candidates have object comparisons only.
- I repeated the candidate builds from the packaged source and compared external function bodies and relocation records with the first builds. The repository-wide tracker, live pk_all, vftable and real production link remain coordinator gates. No new acceptance count is implied.

## Q1 · CNavQuadTree::SetUpRegions

**The first argument is invariant at the three sites.** SetUpRegions uses its signed long parameter map_index. The first low half is the constant 1. After MakeRegion succeeds, the second site uses the incremented region counter. After each successful AddNavigableNodeNeighbouringSwitchableNodeToRegion iteration, the third uses the next increment of that same counter. The shift of map_index is at 00A7A0C6. The combinations are OR at 00A7A0CD, 00A7A1D6 and 00A7A35B. The latter two mask the counter at 00A7A1D1 and 00A7A355.

LoadFromFile first stores its incoming mapIndex into the member MapIndex. The loop passes that member and the unsigned expression i + 1, converted to long. Retail masks at 00A7B071, shifts at 00A7B076 and XORs at 00A7B079. The standalone constructor XORs at 00A786AA. The C++ arguments are reconstructed from the supplied rows. The instruction sites and recompiles independently support the data flow.

**I did not find an argument-only solution with the landed XOR text.** The literal expression differed at precisely +2E, +136 and +2BB. Explicitly masking both arguments left the same differences. Casting the counter to unsigned short disturbed register allocation. Separating the assignment and XOR also retained all three differences.

There is a useful single-body result for review. The supplied CNavRegion.h already has a two-assignment implementation under FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32. The experimental LoadFromFile file removes its separate constructor definition and uses that header just as SetUpRegions does. VC7.1 then produces all three OR sites, the load XOR and the 62-byte standalone XOR body from the same text. The 1,222-byte and 2,503-byte leaves have zero differences outside 26 and 76 fields. Both constructor copies have the same 62 bytes and sole malloc relocation at +0D as the original owner. A one-expression OR control missed both XORs.

**Keep the hold.** The two experimental callers emit pick-any copies. Compiling a header-only owner without a use emitted no constructor. The existing strong owner at 00A78680 still needs an ownership decision and a real link. The experiment establishes a compiler result, without proving which source revision shipped. The BlockedNode tracker disagreement is separate. The SetUpRegions fixture passed 3,456 graph cases, seven list cases and 49 packed-index cases.

## Q2 · CCountedPointer skeletal destructors

I reproduced the five-byte copies with both supplied inputs. The two translation units need different switches. No change to C3DSkeletalMorph itself was needed.

| Source | Change | Observed result |
|---|---|---|
| 005B9641 | Remove the TU's FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA define. Use the existing default destructor with /Gr /Os. | 1,455 bytes, 55 fields, both destructors 44 bytes, 16,384 clothing cases passed. |
| 0070E2A0 | Keep the size-mode specializations. Enable FABLE_RETAIL_SKELETAL_INLINE_RELEASE_Q2 to give just the mutable and const ReleaseData specializations FABLE_FORCEINLINE. | 618 bytes, 15 fields, both destructors 44 bytes, 8,192 animation cases passed. |

The q2 header and its diff are two representations of the same edit. The new switch is off by default. Removing all the specializations in the speed-mode row produced 53-byte destructors. Applying the force-inline variant to the clothing row increased that primary to 1,463 bytes. The supplied per-row choices avoid both failures. The old packet pick-any checker found 23 and 19 comparable matches with zero NEQ. Its binding table does not cover all the disputed names.

**Keep the address identity question visible.** At +2C1 and +2C9 the clothing object now calls the const and mutable destructor names at 005BA0CC and 005BA0F8. In all four 44-byte copies +1E calls operator delete at 00BFE9BC. Retail also has five-byte jumps at 005BA4E5 and 005BA4F1 to those two bodies. The header's earlier comments associate those jumps with destructors and the larger bodies with ReleaseData. The kit satisfies the requested body comparison. The forwarders alone cannot prove the source-level role of the two bodies. Check the owner table before accepting either spelling. The other clothing tracker issues at 005BA765, 005BA778, 005BBFD6 and 005BC2D7 remain open.

## Q3 · Navigation containers

**Both ports reproduced with no header edit.** The supplied engine/CSmallVector.h contains const begin and end behind both FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS and FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33. The navigation source actually sees another definition inside engine/CNavNavigableLeafNode.h. Including both definitions would be a mistake.

The nav header exposes const iterators through FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23 and size through FABLE_RETAIL_FLYER_RANDOM_PASS29. The signed byte count and eight-byte layout agree with the Ego_r type record and retail access. FABLE_RETAIL_STLP_TREE_CONSTFIND keeps the tree walk inline. With the actual size accessor the base port is 226 bytes and calls 00A778D0 at field +1C. Computing end minus begin instead produced 241 bytes. The switchable port is 99 bytes and its +1C field names the base port at 00A77A10. Each object has one strong function. These gates avoid changing overload resolution in unrelated includers. I have no complete original container header or proof that unconditional overloads would be safe.

## Q4 · GameCODA

I could not identify the exact linked build. The available 2.10 release and debug libraries both place 00C645D0 and 00C67AE0 in EAX4Translation.obj. The supplied r06 measurement gives a 2,025-byte CommitEAX3 against at most 1,120 bytes in retail, and two residual differences for the 288-byte SetEAX4ContextAll. I found no identifying GameCODA or CODAApi build string in the retail ASCII or UTF-16LE strings. Keep the SDK evidence limited to membership and signatures. A matching archive is still missing.

## Q5 · Conflicting names

**q5/IDENTITY.tsv** covers the 37 specified t03 rows plus the two open single-address conflicts. Ten entries have actionable identity recommendations. The other 29 remain open. This is a targeted follow-up to the overlapping t02 list. I did not independently re-audit every earlier t02 decision.

Three especially useful findings are the following.

- 004B73A0 is the 91-byte CQuestManager::CBoast copy. It copies three strings, three flag bytes and the final field at +1C. The 38-byte CAnimationEntry copy is at 00471954. The prior comment on 0056CB40 describing a 16-byte callee conflicts with its actual call target.
- Two separate chains, 006F9256 → 006F9263 and 006F983D → 006F9859, obtain the stats object through 00A269C0 before calling 00A4EF90. Ego_r 00BA6820 and FableWin 032239C0 agree on C3DAnimationStats::GetAllEventNames(std::vector<CCharString>&) const. Both existing names at this address need correction.
- The supposed type-name string at 0122D70E in the 00431061 question starts with a null byte in this image. A float load through an address cannot distinguish a pointer parameter from a reference. Keep this one open.

## Q6 · CDefinitionManager

The exact K overload is `?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z`. It is a protected non-const member returning a pointer to the nested CDefClassInfo. Ego_r entry 24 at 00B05540 and FableWin entry 54 at 03061D20 agree. The shared-header candidate at 009AD350 reproduces 54 bytes with one field at +0F targeting 009B2230.

The older eight-byte value comment is wrong. The lower-bound loop at 009B2230 advances by 0x18 at 009B2269. That is a four-byte key plus a 20-byte class record. The shared manager has this map at +78. Ego_r lib_definition_manager.obj entry 81 names the typed LowerBound. The old test models an eight-byte value and cannot verify this typed port.

**q6/held contains a compiling AddDefClass port with 16 differing bytes.** Its 404-byte size and 25 field positions agree. The remaining differences exchange ESI and EDI. The two header diffs are required only by this experiment. A const manager reference selects the protected const string overload at +122 → 009AD2E0. The draft also uses GlobalIndices, the typed pair and vector, std::sort, and the existing Transfer slot. The updated callee spellings at +AB, +B7 and +EA need coordinated name review with 00535470, 009B9170 and 009B9490. The nested constructor spelling is inferred from the field stores. Keep this draft out of the landing set.

## Q7 · ImeUi fixtures

The two replacement tests include the actual ImeUi_ProcessMessage translation unit exactly once, including its static ComposeCandidateLine. The included thin 00CB2590 production file is unchanged. The test-only switch strips the import attribute from the platform declarations in that include. Local macros route calls to the test's typed stdcall fixtures. The production build keeps its DLL imports. The five IMM declarations were already ordinary externs. The full unit also uses GetTickCount in rendering.

This exercises the source with deterministic platform behavior. It does not simulate the operating system loader. No import-address aliases are used. The default VC7.1 object preserved the original external function bodies and relocation records, plus the 87-byte static function. The 2,160-byte ProcessMessage leaf has 137 fields. Both VC7.1 tests and both host C++98 tests passed. The included tests build on their own with the normal rebuild/tests include path.

## Q8 · Missing manifest rows

Both are separate functions. The partition already identifies both as MISSING code-pointer starts in REFERENCED_QUEUE.tsv and REFERENCED_INCOMPLETE.tsv. The old manifest-gaps.tsv lists the gap after 00D0F640 starting at 00D0FE80. The raw span of that older entry should not be treated as one function.

| Start | Bytes | Exclusive end | Frame and return | Ego_r / FableWin |
|---|---:|---|---|---|
| 00D0FE80 ProcessHostageCutscenes | 2,921 | 00D109E9 | 0x84 frame, RET at 00D109E8 | 00D14720 / 0368C0E0 |
| 00D109F0 BanditKingMissionProcess | 3,890 | 00D11922 | 0xA4 frame, RET at 00D11921 | 00D15560 / 0368D940 |

Seven padding bytes separate them. The donor procedures are consecutive in both PDBs, entries 693–694 and 703–704. The object-mode hold remains in place.

## Q9 · Prior section 3 returns

I have no independently revised and verified section 3 respell units to send. The q2 changes address the two caller objects in this exchange. They do not clear the old LINK_FAIL, NEW_SPLIT or objcmp DIFF entries. The q5 findings are identity recommendations only. The prior return and its original gate history remain unchanged.
