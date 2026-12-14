# Five template alternate-name directives in the primary fixtures

**No fallback was used in any of the five proof63 links.** The original four referenced template spellings are defined directly by the corresponding production objects. In 0094ab00 both objects carry an unused directive. None of the six directives points a live call at its alternate. This check covers the named primary fixtures only. It does not release any independent same-class ownership hold or change any header, source selection, gate or link order.

## What the original images contain

Addresses below belong to the proof63 fixture images. A call field is the four-byte operand after an E8 opcode. The map and image timestamp, ordered link inputs, source hashes, original PASS transcript and image hash were checked against the existing receipts. All five original links reported the mixed .rdata LNK4078 warning.

| Row | Template | Test caller | Call field | Actual target | Map provider |
| --- | --- | --- | --- | --- | --- |
| 00509a20 | std::__copy | checkLayerCopies | 00404949 | 00402110 | 00509a20.obj |
| 007bb1f0 | CThingSearchTools::GetAllThings | testSearch | 00401fb0 | 00401100 | 007bb1f0.obj |
| 007c84f0 | std::find | main | 00401270 | 00401070 | 007c84f0.obj |
| 0094ab00 | CDefClassBase::GetSubDef for CTavernGameDef | none | none | none | none |
| 00a43ee0 | std::_Destroy | exercise | 00401275 | 00401010 | 00a43ee0.obj |

Each of the four test references has an undefined original template symbol in the fixture COFF table and a defined original symbol in the production COFF table. For all five pairs, neither object has a symbol or relocation for the alternate spelling and the corresponding link map has no alternate entry. FIELDS.tsv also covers two live production calls in 00509a20 and one in 007bb1f0. Four other 00509a20 references belong to unselected copies. Three non-code references belong to .debug$F. They are recorded separately and do not count as calls.

For all seven live calls, live.py uses the selected caller symbol and its actual offset in its COFF section to locate the operand. Each decoded REL32 destination in the fixture image is exactly the production address of the original template. This matters for the test objects where several functions share a .text section. LIVE.tsv checks the four selected bodies and all 13 of their own relocation fields before comparing the remaining bytes. RESULTS.tsv is the short verdict. DIRECTIVES.tsv preserves the complete case-sensitive spellings and .drectve payloads. SYMBOLS.tsv covers all ten objects. PROOF_INPUTS.tsv pins the proof files.

## Why 0094ab00 is different

The template declaration in engine/CDefClassBase.h and inline CTCTavernGame::GetDef in engine/CTCTavernGame.h line 141 are both present in the preprocessed fixture and production source. The inline member calls GetSubDef(def) for a pointer to const CTavernGameDef. Compiler 3077 writes the same alternate-name directive in both objects. Neither contains the requested template symbol or its alternate, nor any relocation against either. Neither name occurs in fixture.map. There is no linked fallback target to resolve.

The isolated control in CONTROL.tsv uses the existing FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE declaration-only switch. It removes this unused inline call and both directives disappear. The 236 production and 162 test sections compared outside .drectve and the excluded debug sections retain identical names, lengths and bytes. All relocation offsets, kinds and ordinary spellings agree. In five test references, compiler-local $SG numbers change but refer to the identical section and offset. LOCAL_LABELS.tsv preserves those five differences. The initial raw symbol comparison in control.log stopped at that distinction. The final comparison accepts only $SG numeric label changes after explicitly checking both coordinates. This control is diagnostic only and is not part of the original links.

## Origin and replay

All five original test sources recompiled under 3077 /Od /W3 with the original template directives. The active source and included-file checks found no hand-authored alternate-name directive or linker pragma. REBUILD.tsv lists the results, with the compiler include logs, active template lines and preprocessed pragmas in each numbered folder. The production preprocessor check for 0094ab00 is in its PRODUCTION.txt. The directives are compiler output for the template references. No user-supplied link option was added.

From pass33, run the scripts in this folder with ../venv/bin/python and PYTHONDONTWRITEBYTECODE=1. rebuild.py records the fixture controls, production.py records the additional 0094ab00 source check, and finalcontrol.py uses control.py for the declaration-only comparison. live.py rereads the original two objects, map and executable for each row and independently verifies the live references. The runtime verdicts come from the hash-verified proof63 logs. This inspection did not relink or replace those images.
