# PRIMITIVEHANDLE_LOCAL_2: double Delete, and two-slot copies of the handle's vftable

COMPILED = seen in an object made with one.py from the draft. READ = seen in sources or retail bytes. Per row: rows.tsv.

## 1. Double Delete (header.patch, then double_delete.patch)
- 00839940. Clash: FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22 (the pointee deletes itself; the leaf needs it for CDefPointer) with the default
  CIVCountedPointer::Release, which deletes too. Cure: new opt-in FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_SELFDELETING_POINTEE in engine/CIVCountedPointer.h, the twin of
  the existing CDefPointer one. The existing _RELEASE_MEMBER does not fit by its text: its zero store is inside the null test, retail's 01229fc0 stores on every path.
  COMPILED: leaf RELOCATION_MATCH; _$E2 (hit_pos) equals retail 01229fc0 and _$E5 (hit_dir) equals 0122a010, 76 bytes each, relocations resolved; the
  initializers _$E1 and _$E4 equal 0121f590 and 0121f5c0. The only target not checked is their call of _atexit.
- 009c8890 NGameText::CDataBank::GetPGroupEntry: a second case, _RELEASE_DELETES with _CIVCOUNTEDPOINTER. Only its copy of ~CIVCountedPointer<const CGroupEntry> and of
  Release deletes twice (38 bytes); the leaf expands neither. Cure without a header edit: _RELEASE_MEMBER. COMPILED: leaf RELOCATION_MATCH, copies 27 bytes.
- Search: 369 landed rows see a self-deleting pointee (their own define or a header's), 235 of them with a CIVCountedPointer Release that deletes. All 369
  compiled one by one and every function scanned for two Delete calls in a row: these two rows only. Ten further rows have two slot-1 calls in a row in a leaf
  that matches retail (00b63800 00b63c00 00b640e0 00b64550 00b64fa0 00b70a90 00b7c510 00b7fa20 and, compiled without their catalog flags, 00b6fa40 00b70230).
  36 of the 369 were compiled without their catalog flags; the pattern does not depend on them (INFERRED).

## 2. Extra virtual (extra_virtual.patch), 13 rows
- 9 rows lose the line `virtual void v001();`. 4 size units (004dc9d2 004dd728 004de44d 004e160c) take the shared header with the opt-ins of landed 005b7049 instead.
- COMPILED: all 13 leaves RELOCATION_MATCH. In the four shared-header rows and in 004c5690 0079d110 00b1ffc0 00bdfd80 the copies of the destructor and of ??_G
  equal the homes. In 00442350 00485d30 00b32e90 00bbcf70 00bbdcb0 they stay different: their leaves expand a form with one release, the home has two.
- Tests: 6 of the 13 define a class of that name (column in rows.tsv); none includes or links the row, no edit. No thin rows.

## 3. The two earlier sheets, compiled too
- PRIMITIVEHANDLE_LOCAL: all 23 drafts of src/ and all 19 of equal/ RELOCATION_MATCH. In equal/ both copies equal the homes. In src/ the ??_G copy is 28 to 31 bytes.
  equal/00b3aae0.cpp got a `// Leaf:` line; without it the grader picks ??_G.
- PRIMITIVEHANDLE_DTOR: all 12 drafts RELOCATION_MATCH (00652fa4 with /O1 /GS, its thin rows 00645292 0064546f 00643cda too). 004e35d4 and 004e4108 emit no copy
  of ~CEnginePrimitiveHandle or ??_G, so 0041c4a0 can stay strong for them. 00b012e0 and 00b1dfd0 keep a 30-byte ??_G copy.

## STATUS
Drafts compiled, not gated. Claims needed: the rows marked NEEDED in rows.tsv, and engine/CIVCountedPointer.h for header.patch.
CHECKED AT 11b723c571e283829eec86ac9782dfb4a99f7f02
