# run sbuf (agent DEF68, 2026-12-09): 0x00C26240 is CStreamBuffer::GetData, not CAnimFilterOfGroup::operator() (PRIORITY beh60 line 0x00C26240)

HAND_TABLE_CHANGES is empty. One libpk header gains an add-only opt-in (libpk/CStreamBuffer.h: not one of the sound headers of NFB20's set, but a libpk
header all the same; say if it should not be touched and the row can use a row-local model instead, at the cost of strict).

| row | old self | new self |
|---|---|---|
| 0x00C26240 | `?Call@CAnimFilterOfGroup@@QAEHPAVCAnimationEntry@@@Z` (propagated catalog label) | `?GetData@CStreamBuffer@@QAEJPAUCSoundEventManager@@@Z` |

## Identity (what I read / ran)
- Bytes (catalog, 29): `mov eax,[esi+4] ; mov ecx,[esp+8] ; push eax ; add ecx,360h ; call 0x00C28380 ; add eax,[esi+8] ; ret 4`.
- The landed caller 0x00C271F0 (CPhysicalPlayer::Play) calls it as `buffer->GetData(manager)` on the event's CStreamBuffer and its table line already
  binds `?GetData@CStreamBuffer@@QAEJPAUCSoundEventManager@@@Z 00c26240`: the row now takes that spelling (one address, one name).
- The sibling 0x00C26260 `CStreamBuffer::GetPoolData` (landed, same header) is the same body without the `+ [this+8]`; 0x00C28380's landed binding is
  `?GetPointerFromHandle@PKCHandleBasedMemoryPool@@QAEPAXJ@Z` (witness 00c26090); the manager's pool is at +0x360 (libpk/CSoundEventManager.h).
- Name: DESCRIPTIVE (libpk has no PDB). No `CStreamBuffer` in egor_pdb_names / fablewin_pdb_names / egod_carved_names or refs/fse_api_manifest.json (grep).
  DESCRIPTIVE_NAMES.tsv: 1 line, basis `style`, same form as the 0x00C26260 line. The member name `m_dataSize` (+0x08) is the one the landed rows
  0x00C262E0 / 0x00C26090 use for that offset; inference: here it acts as a data offset.

## Header (add-only)
libpk/CStreamBuffer.h: opt-in `FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA` (names +0x08 `long m_dataSize`, shrinks the opaque tail to 0x20, declares
GetData). The size assert is pinned as `FABLE_STATIC_ASSERT_AT(14, ...)` so the added lines do not rename it. ppid (logs/ppid.txt): 4 includers same,
0 DIFF; control: the run row DIFF.

## Tables
- SELF_SYMBOLS 1 line; relabel.tsv 1 line (`CStreamBuffer GetData`, was `CAnimFilterOfGroup::operator()`).
- TABLE_CHANGES: 1 delete, `?Compute@SubObjectAt360@@QAEHH@Z 00c28380` witness 00c26240. No add (the GetPointerFromHandle pair is bound).
- tests/00c26240_test.cpp: rewritten to model the real function (pool pointer + offset). It keeps the catalog pass string `FILTEROFGROUP_OP_OK`
  (a test's `// Pass:` must equal the catalog PassPattern); a neutral pass string would need a catalog PassPattern change, not done.

## Gates
- HEAD: non-strict RELOCATION_MATCH PASS, strict HEADER_POLICY. New and after: RELOCATION_MATCH PASS, strict and non-strict (a cosmetic STANDIN_LEAF
  warning from the catalog name remains until relabel.tsv is applied).
- relsym 0 problems; pk: no pick-any or callee line of note, 0 NEQ; postsim 0 holds; purity genuine; passchk 0 bad; ppcheck 2 same; vtgate2 OK;
  witness 0 rows with a missing pair; land_check rest PASS; pre stops at the claim stage as designed.

## Tracker (main, fresh before, with the descriptive line): exactly EXPECTED_MOVES.tsv
00c26240 split_unknown -> agree_descriptive; 00c28380 split_unknown -> agree_unverified.
