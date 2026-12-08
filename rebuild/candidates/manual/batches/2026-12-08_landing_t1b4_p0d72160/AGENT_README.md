# T1B4 run p0d72160 (land_scripted): the CHTG_Audience ctor 0x00D72160 respelt to its PDB name on engine/CQ_HangingTreeGoodScript.h

Answers `PRIORITY beh70` / `beh3` (landing_t1b1_b1 AGENT_NAME_FIXES.tsv). Batch `b2` (0x00D720E0 CHTG_Audience::Alloc) lands AFTER this run.

| row | self before -> after | change |
|---|---|---|
| 0x00D72160 | made-up `??0CHTG_Audience@@QAE@PAUCQ_HangingTreeGoodScript@@PAUCQ_SunnyvaleMasterData@@ABVCScriptThing@@@Z` -> `??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` (Ego_r.pdb 0x00D8F9E0 + FableWin.pdb 0x03792790) | class port: local root / base / quest models replaced by engine/CEntityScriptBase.h + engine/CQ_HangingTreeGoodScript.h (new opt-in, the CHTG_Executioner 0x00D73220 / 0x00D731A0 form): `CEntityScriptBase(*parent.Game, me), ParentClass(&parent)`, three default CScriptThing members, `PMasterData = (CQ_SunnyvaleMasterData*)data` in the body. First compile EQ 126/126. Test: HEAD's model test with the PDB signature (same pass pattern). |

| 0x00D728D0 | `??_GCHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` (unchanged) | thin row: `#include "../src/compiled/00/d7/CHTGAudience_CHTGAudience_00d72160.cpp"` (BEH68 uCT / uDC 0x00EE9480 form). Was a local nested-class model whose TU emitter was an empty-body strong copy of the PDB ctor: under the respelt self that copy is NEQ at 0x00D72160 (evidence/pk_HEADobj_after_00d728d0.tsv). Compile EQ 30/30. HEAD test. |
| 0x00D728F0 | `??1CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UAE@XZ` (unchanged) | thin row, same include. Its HEAD TU defined the PDB ctor on a local model: NEQ at 0x00D72160 after the respell (pk_HEADobj_after_00d728f0.tsv). Compile EQ 185/185. HEAD test. |

The thin rows grade on a symlink shadow root (tools/mkshadow.py, BEH68's) holding the ported 0x00D72160 source and the overlay header.
No catalog relabel (manifest already `NScript::CQ_HangingTreeGoodScript::CHTG_Audience::CHTG_Audience`). No `// Flags:` (/O2 /Oy /W3).
**R57-1 (Option S):** after the run the three rows of this compiland each define the PDB ctor strongly (the thin rows through the include),
all from one source, so every copy is EQ; at HEAD 0x00D728D0 and 0x00D728F0 already defined it strongly (with different bodies: the NEQ above).
The LNK2005 set is one retail compiland's rows, as R57-1 accepts (the pick-any ctor form of uCT would be the alternative: coordinator's call).

## Header (HEADERS/, add-only; evidence/HDRCHECK2.txt: default=same and =same for every existing macro; (cpp-err) is the standalone
## preprocess of a header that needs its prerequisites first, identical in HEAD and overlay)
- engine/CQ_HangingTreeGoodScript.h: new `FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS`: the in-class one-line CHTG_Audience declaration
  is wrapped (`class CHTG_Audience;` forward under the macro, the original line otherwise), and the full nested class is defined below
  (in-class Alloc 0x00D720E0, ctor declaration 0x00D72160, GetParentScript / private Main / Init virtuals, Ego_r members +0x14..+0x34).
  Both static asserts are FABLE_STATIC_ASSERT_AT-pinned. Worktree header equals the main repo's.

## Table (TABLE_CHANGES.tsv): 1 delete, 1 add (a respell of the vtable line)
- delete `??_7CHTG_Audience@@6B@ 012d292c 00d72160` -> add `??_7CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@6B@ 012d292c 00d72160`.
  **For account B:** a new row naming `??_7CHTG_Audience@@6B@` no longer binds.
- SELF_SYMBOLS.tsv: 0x00D72160's self respelt. DESCRIPTIVE_NAMES.tsv: delete the stale `style` line for the made-up spelling (line 981).
- No other line names 0x00D72160 as target or witness.

## Gates (evidence/)
- Grades vland --recheck-landed: HEAD ns RELOCATION_MATCH PASS (WARN SHARED_HEADER_AVAILABLE x2), HEAD strict HEADER_POLICY; new ns + strict
  RELOCATION_MATCH PASS, no WARN, no RELOC_IDENTITY.
- relsym: 3 objects, 0 problems, 0 vftables unbound. pk_all v HEAD (pk_new_*): no NEW NEQ. pk_all with the after-run addresses
  (evidence/PK_after_addrs.tsv: the respelt ctor -> 0x00D72160, the nested vtable -> 0x012D292C) on the new objects (pk_after_*): 0x00D72160 4 EQ / 5 NOADDR,
  0x00D728D0 5 EQ / 4 NOADDR, 0x00D728F0 4 EQ / 5 NOADDR, 0 NEQ. The same on the HEAD objects (pk_HEADobj_after_*): 0x00D728D0 1 NEQ and 0x00D728F0
  1 NEQ (their ctor copies; the reason for the thin rows), 0x00D72200 Main unchanged (its one NEQ, ~CIsThingAlive, is HEAD's). No other landed row
  defines `CHTG_Audience::CHTG_Audience(` (grep of rebuild/src/compiled); Main 0x00D72200 / Init 0x00D721F0 do not.
- ppcheck: same for the 3 rows and 3 tests. Tracker: exactly the 2 moves of EXPECTED_MOVES.tsv (0x00D72160 agree_descriptive -> agree_pdb,
  vtable 0x012D292C agree_std -> agree_pdb).
- land_check pre stops at the claim line (expected); lcrest PASS. Not in UNMATCHED_ROWS.tsv; no T3 line names it.
