# Independent replay of the 38 archived companions

All 38 production units compiled, linked with their own archived driver, and ran with exit code zero and the corresponding address-specific TEST PASS marker. All 38 images selected the intended owner. The rebuild agrees with every selected production function and table. These are direct fixture links. They check each pair in isolation and do not replace the archived multi-owner tests or establish unique names from folded bytes.

## Inputs and tools

BASE.tsv identifies the intermediate Pass33-companion-inputs.zip by SHA-256. The replay used the 1,346 entries read by the scripts. They include all selected source and driver files, their guides, the selection, earlier source headings and evidence used for supplemental target lookup, and the merged header inputs. The entries came from local checkpoint 6b027fd22bafd84bec5966a7fac7a39a2e469d7ce321df08b6251789c73b4a0f with two replacements, hdr/PATCHES.json and hdr/HEADERS.tsv. The new input ZIP carries a fresh SHA256SUMS. It is a focused replay source, separate from the full delivery archive. The change to the mission source does not affect this selection. Its unchanged leaf heading is the only part of the earlier 00d109f0 primary read by the address search. SCRIPT_SELECTION.tsv matched scriptchoices63.choices() exactly. INPUTS.tsv lists 76 selected sources and tests with verified digests and the 38 guide references present in the archive.

The ZIP supplies the source pairs and header delta. The packet header baseline, VC 3077 compiler, SDK, runtime libraries and runners are external dependencies. Starting with a copy of packet/include, rebuild.py checked the initial LF digests, applied all 591 ordered replacements using unique old text or creation of an empty file, and checked the final LF digests and edit counts of 317 headers. HEADERS.tsv records the results. The resulting 3,360-file include tree and VC71 include directory were the only configured include paths. No shared merged headers or prior objects were build inputs. All 3,360 reconstructed files matched the live merged include tree byte for byte before compilation. The changed headers were engine/CScriptThing.h and engine/CQ_BanditCampBossBattleScript.h.

COMPILE.tsv records the individual options and output digests. Production used /O2 /Oy /W3 with /Og- and /d2vol9 in the specified order for the ten sources requesting them. Fixtures used /Od /W3. The initial replay passed /D_USE_ANSI_CPP to both. The stock fixture replay below corrects this difference. The link used the two fresh objects, bufferoverflowu.lib, /incremental:no and a map. TEST.tsv records image hashes and output. Local build artifacts are disposable under include/ and pairs/ and should be left out of any redistributed checkpoint.

## Checks and discrepancies

* LEAVES.tsv, FIELDS.tsv and FUNCTIONS.tsv compare 12,225 primary bytes and 592 relocation sites to the retail image and selected local object references. All 874 production functions agree with the reference bytes, relocation labels after anonymous namespace normalization, kinds, addends and selection. The canonical comparison includes vtables. DISCREPANCIES.tsv is empty.
* PHYSICAL.tsv and TARGETS.tsv check each executable against the corresponding retail primary after resolving all 592 mapped destinations. LIVE_HELPERS.tsv verifies all 567 retained helper instances against their newly compiled COFF code and 3,388 relocation destinations. The other 269 helper instances were discarded. TABLES.tsv and SLOTS.tsv verify 2,402 slots in 208 retained production tables against their actual linked providers. Three tables were discarded. Production and fixture destinations are distinguished by the provider column. This tests linked identity and preserved behavior within each fixture.
* FIXTURES.tsv records the initial comparison against adjacent local objects. The full guard folder lacked two matching test object paths. FIXTURE_CHECK.tsv uses the separate stock references for those tests. Of the 38 corrected comparisons, 26 agree directly. The remaining twelve have identical code and table bytes. FIXTURE_FIELDS.tsv accounts for 1,710 changed string labels with identical content and 46 changed source path literals caused by compiling the two Race fixtures from their own directories. No differences remain unclassified.
* HELPERS.tsv preserves the frozen registry result. Among 836 helper instances, 292 are EQ, 540 NOADDR, three NEQ and one EQ_AMBIG with two candidate rows. All 29 marked reachable by that checker are EQ. Its reach flag is different from retention in a fixture link. PROVIDERS.tsv records the latter. NOADDR.tsv checks supplemental named candidates from the archived selection, source headings and related evidence tables against retail after relocation. 266 of 540 have compatible candidates and 274 lack a named target in this limited search. All 540 agree with their prior selected code. A matching candidate alone does not prove a unique retail address or independently validate the function extent.
* RESOLUTION.tsv tests each of the three 5-byte Sunnyvale level-base destructors from 00e241b0, 00eb5750 and 00eb5d50. The old binding at 00cbd510 names the 148-byte target as the forwarder itself. Each new copy matches all six tails at 00cdd100 through 00cdd150 at 16-byte intervals and targets the CScriptBase destructor at 00cbd510 via +1. See the archived respell/00cbd510/UNIT.tsv and FORWARDERS.tsv. All three copies are discarded. The matching addresses remain non-unique.
* In 00eb6200 the retained 30-byte CBaseClass scalar destructor matches 004371f0 with fields at +4 and +11 hex naming the destructor and delete. The alternative self-symbol record 0099a470 has length 31 and fails. RELOC.tsv preserves the other two warnings from the older labels for 00d032f0. Its +13a allocator proxy constructor is the 11-byte 004502eb copy also emitted by 00450c72. Its +251 and +279 calls use the 14-byte 0045151c vector-base destructor with the free field at +8. Both retained copies and their peer objects match those addresses. The public versus base interpretation remains inferred as described in owner-checks/bandit-vector63/DECISION.md.

## Stock fixture flags

FullDecomp rebuild/build_candidates.ps1 lines 413822–413829 apply /D_USE_ANSI_CPP to the production units here and compile the tests with /Od /W3 alone. The supplemental build uses these stock fixture options and keeps the tested original pairs intact. SAME_PATH.tsv records paircheck63.allsec comparisons with the same source paths and a separate /Fo destination. All 38 test objects changed. DIRECTIVES.tsv shows the only difference in each one was the .drectve section gaining /DEFAULTLIB:"libcp" before LIBC and OLDNAMES. All 3,398 remaining non-debug sections and 13,310 normalized symbol records agree. This separates the flag effect from private data layout differences due to compiling in another directory.

The independent stock builds in stock/ used the same source filenames in separate directories. STOCK_DELTA.tsv isolates the path effect. 13 fixtures moved symbols within .bss, including 6 with a change in total .bss size. Machine code, initialized data and relocation names still matched the same-path stock build. STOCK_FIXTURES.tsv records comparison to the initial test objects and every fresh link and run. All 38 stock builds returned zero with their address-specific PASS markers and byte-identical run logs. STOCK_LINKS.tsv confirms unchanged production owners and all 12,225 primary bytes after resolving 592 fields, 567 retained helpers with 3,388 fields and 2,402 table slots. The stock/ and stock_samepath/ directories are disposable build outputs.

## Comparison across the mission header change

REPLAY_INPUTS.tsv lists the intermediate archive entries and hashes. The matching earlier mission source remains available at owner-checks/bandit-movie/mission/selected/00d109f0.cpp. In the address search only its unchanged Leaf line was read. The new mission is graded separately under its own selection.

MERGE_REPLAY.tsv compares the 152 new compilations to their matching products from the previous merge. All sections, relocations and symbols match under the same normalizations as proof63/PAIRCHECK.tsv. COFF_REPLAY.tsv also compares the entire files after omitting only the four-byte COFF timestamp. All 152 compiled files and 38 copied production objects passed this stricter check. IMAGE_REPLAY.tsv compares 76 new linked images with the preceding run. Each entire file agrees after omitting the four-byte PE file-header timestamp. Map symbols, providers, linker logs and runtime output also agree. The stock linker emitted the same LNK4078 section-attribute warning for .rdata as before.

## Replay

From pass33 with the current delivery archive and original lane inputs, in a fresh working copy, run these steps. The listed scripts consume the full checkpoint. For the refreshed replay the archive variable instead pointed to the intermediate input ZIP. The linker ran the same per-pair commands from Wine command files, each in its separate directory. The linker flags, filenames, object order, maps, libraries and test runners stayed the same. The workspace preserves the preceding run in trials/companion-original-author63. The comparison scripts additionally read the pre-existing verification references and retail executable.

```sh
export PYTHONPATH=.
g=owner-checks/companion-movie63
../venv/bin/python "$g/rebuild.py" build
../venv/bin/python "$g/rebuild.py" link
../venv/bin/python "$g/audit_companions.py"
../venv/bin/python "$g/fixture_delta.py"
../venv/bin/python "$g/physical.py"
../venv/bin/python "$g/live_helpers.py"
../venv/bin/python "$g/tables.py"
../venv/bin/python "$g/resolve_noaddr.py"
../venv/bin/python "$g/stock_samepath.py"
../venv/bin/python "$g/stock_fixtures.py"
../venv/bin/python "$g/stock_finish.py"
```
