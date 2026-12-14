# FullDecomp dry run for the four proposed Option S units

All four registrations coexist in the current local FullDecomp catalog. The aggregate repository checker still exits 1 for inherited problems. Exactly four additional lines pass the object definition check. The 319 existing unit results are unchanged. No existing owner gains or loses an external member. This is a conditional integration plan. It leaves the Pass 33 standalone gate 5 decision with the coordinator and grants no exception.

BASE.tsv pins FullDecomp 18d41e3e6f08507faa15ff4c6613b5a710e245a0, the matching local origin/FullDecomp tracking ref, catalog hashes before and after, and the checker and naming tool hashes. This used the checked-out files with no network fetch or live edits.

## Minimal replacement list

CATALOG.patch is a dry-run patch for rebuild/build_candidates.ps1, tested with git apply on a private byte copy. The catalog retains its UTF-8 BOM, CRLF endings, all 58,505 existing addresses and every existing Source, TestSource, compiler, flags and pass pattern. Nine entries bring the total to 58,514. CATALOG.tsv maps every touched address to its original and replacement block ranges. LINES.tsv gives all four substitutions and 63 inserted lines with one-based positions. Append before the existing close on line 413688, which moves to 413751.

| Owner | Thin members | Add source and test | Replace source and test |
| --- | ---: | --- | --- |
| 00752b00 | 1 | 00752b00 | 00751fc0 |
| 007bb1f0 | 1 | 007bb1f0 | 007badd0 |
| 00a64ef0 | 5 | 00a64680, 00a64ef0 | 00a646e0, 00a64740, 00a64910, 00a64e70 |
| 00c213c0 | 25 | 00c20720, 00c21010, 00c212f0, 00c21310, 00c213c0 | 21 existing CSoundEvent rows listed individually in FILES.tsv |

The old Module for 00c21a20 is CThemeDisplay_00c21a20 at line 199595. The old Module for 00c207a0, 00c20f20 and 00c20f40 is CUnprovenStateObject_00C20720 at lines 358022, 358029 and 358036. Use CSoundEvent in those four entries to agree with the proposed unit's registered leaves. Preserve the prior filenames, including the old descriptive strings. Evidence for these logical names and their external caller changes belongs to ../eventunit63. This patch contains no new symbol, oracle or header decision. The agreed header overlay from ../eventunit63/AFTER_MERGE.json and the four unit-level naming and binding plans are separate prerequisites for any future application.

FILES.tsv provides the exact old and proposed hashes, lengths, locations and actions for the 72 complete files in stage/. There are nine new sources, nine new tests, 27 source replacements and 27 test replacements. Use each owner once in a physical link. Replace each former standalone member definition with its thin file, retaining that member's catalog and test identity. Omit the older separate member objects from combined production links. No old files outside these 72 destinations are deleted or retargeted here.

## Membership and inherited holds

The catalog and compiled source includes define the membership used by naming_status.owner_source, naming_status.includers_of and s_unit_check. The 27 old rows each resolved to their own source with no direct or transitive includers. All 36 staged resolutions, full leaves, row hashes and reverse include lists agree with the intended unit manifests and ../sound-order-author63/protocol. MEMBERSHIP.tsv records the comparison. Every address, source and test path in scope is unique in the resulting catalog, including case-insensitive path comparisons.

SCAN.tsv records a second direct scan of 120,193 code files across rebuild/src, tests, include, runtime, modern, sdk and integration. It matched quoted and bracketed C++ include basenames regardless of directory or slash convention, including the address-only aliases. There were no hits on the live paths, recorded in LEGACY_INCLUDES.tsv and EXTERNAL_INCLUDES.tsv. The check excludes archived candidate batches and dynamically constructed macro paths. None of the 36 addresses occurs in the row or thunk columns of datum_witnesses.tsv, einit_anchors.tsv or einit_thunks.tsv. HASH_HITS.tsv is empty. INCLUDES.tsv shows 32 active production members, two active fixture includes and two guarded-out head fixture includes.

baseline.log and merged.log are full-catalog s_unit_check outputs. Only the four real owner objects were provided under --objdir. All four additions passed with DEF checked, and the delta is preserved in DELTA.log. The following pre-existing issues occur in both runs.

- 008feb97 and 008ff271 are themselves thin despite serving as owners for 008fd2ca and 008fd56a respectively.
- 00981410 has the explicit methods in the order 0097ec00, 0097e890, 0097e270, 0097e2d0. The checker requires retail address order.
- 00b761d0 and 00b751f0 have inline members and no supplied prior objects. They remain UNCHK. The summary reports 523 implicit members with no definitions verified under the limited object directory in both runs.

## Test destinations and controls

The proposal directories keep their test inputs alongside production. The actual catalog resolves TestSource under rebuild/tests at original line 413762. Stage the 36 tests from stage/rebuild/tests. TEST_EDITS.tsv contains the only two content edits. Line 13 of the 007badd0 and 007bb1f0 drivers now uses the declaration view through the include below.

    #include "../src/compiled/00/7b/CTCTrespasser_FrameUpdate_007bb1f0.cpp"

The catalog adds rebuild/tests to INCLUDE at original line 413730. The prior basename alone fails with C1083 in both tests at their catalog locations, as shown in drivers/*-uncorrected.log. The address-only include in the two CTCLook tests is compiled out by their unconditional FABLE_TEST_LINK_SUBJECT at line 1. No head edit is required.

All 36 tests compiled separately under VC 13.10.3077 /Od /W3 with the catalog test flags, including no production-only _USE_ANSI_CPP define. The include roots were the VC71 headers, the event unit's three private header replacements, the merged Pass 33 headers and the private rebuild/tests path. TEST_COMPILE.tsv preserves file and object hashes. No test defines one of the 36 registered bodies. Each expected pass pattern occurs in its own compiled fixture.

TEST_CODE.tsv compares recorded function and vtable section bytes, names, selection and relocation positions. All 36 agree. DIFFERENCES.tsv and TEST_LITERALS.tsv explain the four test objects with changed operand names. Of 110 distinct altered symbol pairs, 60 point to identical string data under different compiler serials. The remaining 50 point to the corresponding old and new absolute fixture paths from assertions in the two trespasser drivers. These checks cover object contents and compilation. The physical production checks remain in ../crossunit63 and ../sound-order-author63/protocol. No repeat link or runtime result is claimed here.

## Replay

From the pass33 working directory, the following commands stage only the private files and temporarily overlay the FullDecomp catalog using read-only links. registry.py applies the patch to a private catalog, compares the exact resulting bytes and removes its temporary mirror.

    d=owner-checks/units-nav63
    export PYTHONPATH=.:$d
    ../venv/bin/python "$d/fixtures.py"
    ../venv/bin/python "$d/registry.py"
    ../venv/bin/python "$d/includes.py"
    ../venv/bin/python "$d/testpaths.py"
    ../venv/bin/python "$d/compare.py"

The first two uncorrected compiles in testpaths.py deliberately fail and are asserted to do so. The 36 positive results are in TEST_COMPILE.tsv.
