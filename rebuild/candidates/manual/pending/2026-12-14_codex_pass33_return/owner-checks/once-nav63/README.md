# Source-once ownership audit

All nine SOURCE_ONCE pairs in proof63/PRIMARY.tsv exercise their assigned implementation. There is no model-only row in this set. The original nine images passed, and the nine privately staged path variants passed with identical transcripts. Their optimized production objects were graded separately. The behavioral images execute the same authored source compiled at /Od, so these results make no claim that an /O2 object ran inside a source-once image.

## Contract and ownership

packet/pass33/README_CODEX.md gate 2 accepts a test that links alone and explicitly identifies the FABLE_TEST_LINK_SUBJECT include pattern. Every driver defines that guard before its sole direct inclusion of the row source. The packet also prefers testing the real object. In particular, the 00807c30 and 00807f20 row notes request the row's own implementation and no other tree object. These fixtures need the private predicate types of their translation unit. Their images contain one specialization each, with no other tree input, no alternate-name directives, no second independently written version of the subject and no separate production object. The integrated optimized ownership proofs remain separate.

For each original pair, stage.py verifies the source, test, executable and transcript hashes against PRIMARY.tsv and checks the single-object input list. actual.py resolves the exact complete selector, allowing only the project's anonymous-namespace path hash. It reads complete COFF symbols including storage class 3, assigns section-relative relocations to their enclosing method and checks the selected map provider against the executable. Every listed call is an actual E8 with a checked linked target. Each startup address is read directly from the mapped .CRT$XCU data. PROVIDERS.tsv, CALLS.tsv, CRT.tsv and OBSERVERS.tsv preserve the details. Offsets below name operand fields in the original test functions.

| Address | Verified route | What the test observes |
| --- | --- | --- |
| 00807c30 | main +652 to the three-filter std::__find_if | 8,064 ranges and 3,418 hits. The FOV overload forwards to the vector predicate. The selected result pointer is compared with the independent index. |
| 00807f20 | main +285 to the enemy-filter std::__find_if | 8,064 ranges, 3,974 hits and 15,720 enemy-service calls. The fixture answers hostility and checks argument identity. The search itself comes from the row. |
| 00856310 | main +349 to apply, then apply +a to the private segment routine | 2,916 cases. The reference calculation checks edited pairs and untouched trailing slots. |
| 00858e00 | main +197 and +4db to the private name helper | Prefix and legacy cases plus 4,096 generated inputs. Inline string services provide storage. The tested function creates the names. |
| 009a23e0 | main +330 to GFUpdateFontTextureCache | 144 uploads, 15,552 dirty tiles and 290,153,472 surface and guard bytes. Lock and Unlock use a CPU surface and record call order. |
| 00a04200 | main uses check and call, with call +1c targeting the private transform | 37,313 finite samples and one unordered input. The double-precision expression supplies expected output only. |
| 01223cb0 | Second of two startup entries, _$E4 | Its destination is the address returned by ObservePointCallFriendDistance. The string constructor observes zero, main observes five and the destructor observes five before the registered shutdown check reports PASS. |
| 01223f00 | Third of four startup entries, _$E7 | The small buffer at the constructor's this address is read by ObserveFontCache. Both linked caches, dimensions and all entries are checked. |
| 01223f60 | Fourth of four startup entries, _$E9 | The same checks observe the large buffer. Both images have exactly one copy of each of the four startup entries. |

The two font fixtures intentionally cover both buffers. Their common global declarations create one startup sequence per image. Keep the single production owner recorded under owner-checks/crt/CATALOG.tsv for combined integration. The local names _$E4, _$E7 and _$E9 are object-scoped selectors. The 01223cb0 _$E4 and the two font units' _$E4 have different roles.

PREPROCESS.tsv compares VC 3077 expansions of the searched template and explicit specialization request, the four private function definitions and the three sets of static declarations under production and both fixture modes. The only expansions needing path normalization are 00856310 and 00858e00. MACRO_PATHS.tsv verifies that each differing assertion filename resolves to the exact subject file. No predicate, branch or diagnostic expression was removed.

DEFINITIONS.tsv scans external fixture methods against both the live and staged self-symbol tables. There are no additional strong landed method hits. Across seven original drivers, 20 method names also occur in the self tables as selection-2 fixture or header copies. The proposed replay has the same overlap. These include real header inlines and test-only CCharString and CTexture services. Keep those fixtures out of production links. A selectable /Od service copy is not physical production ownership evidence. The two GFAssertFailed implementations are fixture helpers in separate images.

## Catalog-path proposal

None of the nine addresses is already in the local FullDecomp build catalog. Leave the packet's address-only includes unchanged in each paired scratch directory. verify_and_land.py writes the subject as address.cpp and the test beside it, and behaviour_of tries the test object alone first. Copying the original test text unchanged into rebuild/tests/xx/yy fails C1083 on every address. Each build/<address>/negative.log records that result.

PATHS.tsv lists the proposed sharded filenames, SHA-256 values and one include-line change per test. The alternative stage/rebuild/tests files directly include the corresponding stage/rebuild/src/compiled files via their relative paths. The production source bytes are unchanged. PROPOSED.ps1.txt is a conditional catalog fragment for the coordinator. It uses the filename convention of verify_and_land.make_base with descriptive display stems. It does not change a public symbol, settle catalog naming or authorize additional physical owners. The two search filenames use find_if, reflecting the verified specialization. The old 00807c30 label used remove_if. The gapscan stems are filenames for the three generated selectors only.

For these standalone drivers set the existing BehaviorTestSourceOnly property to true as shown in the fragment. FullDecomp build_candidates.ps1 checks this property at line 413835. The default two-object branch can compile another private instance or run an initializer a second time without an external symbol collision. A fallback triggered solely by link failure cannot rule this out.

The proposed path checks used VC 13.10.3077 /O2 /Oy /W3 /D_USE_ANSI_CPP for production and /Od /W3 for tests with only the VC71 standard headers and current merged include tree. The packet's earlier proof used /D_USE_ANSI_CPP on tests too. BODIES.tsv and FIELDS.tsv compare the two paths within each mode, including all 155 optimized fields and 163 test fields. All 318 field positions, relocation types and addends agree. Only 72 referenced anonymous path tokens change. All subject code spans match within each mode. The /Od spans cover up to the next COFF method in an ordinary shared text section, including any alignment padding. TEST_STATUS.tsv and BUILDS.tsv identify the exact results. Existing LNK4078 mixed .rdata warnings persisted in all nine successful links.

## Replay

Run from pass33. All generated files are private to this directory. The original packet, checked-out catalog, central proof and selected rows are unchanged.

    d=owner-checks/once-nav63
    export PYTHONPATH=.:$d
    ../venv/bin/python "$d/stage.py"
    ../venv/bin/python "$d/actual.py"
    ../venv/bin/python "$d/preprocess.py"
    ../venv/bin/python "$d/compare.py"
