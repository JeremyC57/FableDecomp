# K6_WAD THE LEVEL LIST OF THE WORLD FILE (00501d30): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, but **lands after account C's kit C_CTABLES group BANK** (plan C5): 00502170 writes the table of CWADBank, and slot 16 of it is right only when 009cc9f0 has its PDB name, which C's kit gives.

00501d30 is `CWorldMap::GetLevelFilesFromWorldFile`; its own name is right. Its only caller 00502170 (CWorldMap::CreateWorldLevelWad) had a noinline stand-in body with a made-up vector type. With the right callee declared only, the caller has 404 bytes instead of 383, because the compiler must assume that the address of the level list escapes. With the real body in view it matches. So the body moves into a new shared header that both rows include.

Headers:
- new: engine/CWorldMap_GetLevelFilesFromWorldFile.h (ORIG_OPEN/newh_K6/engine/): the landed body on the shared classes, `inline`, 1,087 bytes, never expanded.
- no landed header changes.

Basis: the text of 00502170 is the one of the pass-33 return (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/respell/00502170), which was not applied because of three differing copies. They are gone (the checks below). Its made-up `GetDefaultBankBlockSize` is `CAFile::GetSafeSectorSize` again, as at HEAD.

To claim: 00501d30 and 0050b450 (no claim now), 00502170 (released by B 2026-12-23; the release line says that account C has findings on the released rows, so tell C).

**Also not before K6_HOMES:** 00502170 newly emits a pick-any copy of 00414e30 (the text constructor of CStringParser, equal), whose home is a strong definition at HEAD (LNK2005). K6_HOMES makes it pick-any.

Closes by OPEN.tsv: 00501d30 (1).

## Rows (3)

- 00501d30 `<plans>/src_K6_WAD/00501d30.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 0129aaf4: `?NullChar@CCharString@@2DB` becomes `?NullChar@CCharString@@1DB`
  - call 004046b0: `??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ` becomes `??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ`
  - call 0099a300: `??1CBaseClassNonCopyable@@MAE@XZ` becomes `??1CAFile@@UAE@XZ`
  - flags: (catalog) becomes `/Gr /O2 /Oy /W3`
  - strong becomes pick-any: an inline member of the shared header, written out through a helper in an anonymous namespace. The only other copy is the one in 00502170, of the same text and settings.
- 00502170 `<plans>/src_K6_WAD/00502170.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 00501d30: `?GetLevelFilesFromWorldFile@CWorldMap@@QAEXABVCWideString@@AAU?$vector@VCWideString@@@@@Z` becomes `?GetLevelFilesFromWorldFile@CWorldMap@@IAEXABVCWideString@@AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z`
  - call 009d5200: `?OpenFileReadWrite@CBankFileAsync@@QAEXABVCWideString@@KK@Z` becomes `?OpenFileReadWrite@CBankFileAsync@@UAEXABVCWideString@@KK@Z`
  - flags: (catalog) becomes `/Gr /O2 /Oy /W3`
- 0050b450 `<plans>/src_K6_WAD/0050b450.cpp`: MATCH; test PASS (new text SR24/bk/newtests/0050b450_test.cpp); self becomes `?GetDataFormatVersion@CWADBank@@MAEKXZ`
  - slot 8 of the CWADBank table; the old own name was a made-up free function. No caller binds the old name. The new one is the PDB name (evidence in the lines table).

Lines table: `<plans>/K6_WAD_lines.tsv` (3 self, 2 flags, 3 source, 3 test, 5 call, 3 kind, 5 binding, 3 stays_open, 3 move).

## Names that stay open after this kit

- 004046b0: stays: 00402510 binds ??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCSt 00756d00 binds ??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCSt 007ae3d0 binds ??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCSt 0088b0c0 binds ??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCSt
- 0099a300: stays: 00719120 binds ??1CActionBase@CTCScriptedControl@@UAE@XZ 0071a430 binds ??1CActionBase@CTCScriptedControl@@UAE@XZ 00905440 binds ??1CActionBase@CTCScriptedControl@@UAE@XZ 00719120 binds ??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ
- 0129aaf4: stays: 00830150 binds ?CUnprovenGlobal_0129aaf4@@3QBDB 008e72d0 binds ?CUnprovenGlobal_0129aaf4@@3QBDB 005dcf70 binds ?Empty@NErase005dcf70@@3QBDB 00a63db0 binds ?EmptyString@@3PADA

## Checks

- Table 012442dc in 00502170: 20 slots. Slot 8 is right with this kit, slot 16 (009cc9f0) with C's kit; all others are right now. At HEAD the row wrote a table with 2 slots.
- vtpre therefore still shows one STOP for 00502170, slot 16 alone, until C's kit has landed.
- Copies: every copy of a function with a home is equal to it, used or not, in both rows (ln.py, and cpall.py with the own names of the last build).
- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- Newly emitted copies against the kind of each home (nk, 28 homes looked at): one strong home, 00414e30 (see above); every other home is a template instantiation, an inline function with an emit helper or a compiler-made function, all pick-any.
- clash6b.py (B6): 1 STOP, the copy of 00414e30 in 00502170 (cured by K6_HOMES). Old debt, as at HEAD: 00501d30 holds a copy of 00414e30 too (same cure); 00502170 holds one of `??0CWADBank` 0050b420, whose definition is strong.
