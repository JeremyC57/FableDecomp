# Unit wh3b_f570_1 = F570-1 (WH3B, workflow wfh3; HEAD = after the wfn1 landing; tracker base = own sandbox base)

One row, one unit. 0x00717D40 `NTCScriptedControl::CActionTalkToThing::CActionTalkToThing` keeps its self and its code bytes. Its
row-local `NTCScriptedControl::CSubtitledMessage` (an opaque 0x44-byte struct) is replaced by the PDB global class of
engine/CSubtitledMessage.h. A new add-only opt-in, FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR, declares the public default constructor and,
outside PASS30, the public destructor. The row's two calls now bind the PDB spellings of their targets:
- 0x004CDB70: `??0CSubtitledMessage@@QAE@XZ` (Ego_r.pdb 0x004EBB70, FableWin.pdb 0x01B6E2D0; two PDB sets);
- 0x004D1DB0: `??1CSubtitledMessage@@QAE@XZ` (Ego_r.pdb 0x004F0770, FableWin.pdb 0x01B71730; two PDB sets; not in egod_carved_names).

Both are the landed selfs. The stand-in `CSubtitledMessageArray::resize` (0x0071A5C0) keeps its NTCScriptedControl scope; only its
parameter type is respelled (`ABU...@2@` -> `ABV...@@`).

## Rows
- **0x00717D40** self `??0CActionTalkToThing@NTCScriptedControl@@QAE@AAUCThing@1@PBD1ABUCCharStringValue@1@22_N3@Z` (unchanged).
  rows.txt holds this row only. Source edits (rows/00717d40.cpp v orig/00717d40.cpp):
  - before the namespace: `#define` FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29, FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29,
    FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30 and FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR, then `#include "engine/CSubtitledMessage.h"`.
    This is NF570's screened macro set (drafts/00717d40h.cpp) plus the new opt-in. PASS30 makes the header self-contained (CVectorMap,
    ETextGroupSelectionMethod, fable_string) and already declares the destructor;
  - the row-local `struct CSubtitledMessage {...}` line becomes `using ::CSubtitledMessage;`;
  - two comment lines: the Callees line now names 0x004CDB70 as the default constructor (it said "copy construction") with the PDB
    spellings, plus a 2-line model note.
  The other row-local models (CSubtitledMessageArray, CCharStringValue, CActionTalkBase, CActionTalkToThing, CThing) are HEAD's,
  character for character. `// Leaf:` is unchanged and defined in the new object.
- Test: unchanged; nothing is in tests/. The HEAD test is a standalone model that embeds HEAD's row text. It links on its own (the
  self-contained link comes first in behaviour_of) and passes on both sides (vland behav PASS). DEBT line.
- SELF_SYMBOLS.tsv repeats the unchanged self line that self_symbols.tsv already has.

## Header (HEADERS/, HEADERS_wh3b_f570_1.diff against the current repo copy; add-only: 8 lines added, 0 removed)
- engine/CSubtitledMessage.h, after the PASS30 `~CSubtitledMessage();` block, inside the class:
  `#ifdef FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR`, a comment, `public:`, `CSubtitledMessage();`, then
  `#ifndef FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30` `~CSubtitledMessage();` `#endif` `#endif`. These are declarations only, so the
  layout does not change. The guard stops a double declaration with PASS30.
- The macro is new: a grep of rebuild/, tools/ and docs/ finds it only in the NF570 hand-back's FOLLOWUPS.tsv.
- Both arms are exercised (evidence/probe_ctor_dtor_arms.txt; the probe sources are in evidence/probe/; VC7.1 ccl.py):
  - without the overlay, PASS30 + the macro reproduces NF570's screen error (C2512 no default constructor);
  - with the overlay, both CTOR_DTOR without PASS30 (the `#ifndef` arm) and CTOR_DTOR with PASS30 compile with 0 errors. Each object
    references `U ??0CSubtitledMessage@@QAE@XZ` and `U ??1CSubtitledMessage@@QAE@XZ`.
  - The row itself uses the PASS30 arm; the `#ifndef` arm is for includers that do not define PASS30.
- No new header, so the RHP37-3 census does not apply.
- pin_asserts (evidence/pin_asserts.txt): pinned 0. The header has no FABLE_STATIC_ASSERT and no `__LINE__`.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed; mkpair payloads; overlay on the new side only):
  - non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS;
  - strict: HEAD HEADER_POLICY (SHARED_HEADER_AVAILABLE CSubtitledMessage), new RELOCATION_MATCH PASS. That is better, not just not
    worse: the strict debt is gone.
- **objects** (objcmp/00717d40.txt; work objects, ccl.py /O2 /Oy /W3):
  - graded symbol equal; leaf raw-equal and masked-equal, 267 / 267;
  - .drectve EQUAL (drectve.txt);
  - the symbol table differs in exactly 4 lines (llvm-nm). Three undefined symbols are respelled (??0 / ??1 CSubtitledMessage, resize).
    One defined pick-any is respelled: `??_GCSubtitledMessage@NTCScriptedControl@@QAEPAXI@Z` -> `??_GCSubtitledMessage@@QAEPAXI@Z`;
  - this is not a rename-only row under R521-1, because a defined symbol changes name, so every gate ran.
- **pk** (pk/head.tsv, new.tsv; repo pk_all --leaf=??0CActionTalkToThing@ --tsv): `# leaf` names the self on both sides, source_a=yes.
  - Every copy on both sides is NOADDR, leafref n, reach n (6 / 6). The one gained copy, `??_GCSubtitledMessage@@QAEPAXI@Z`, may land
    (R524-1), and no `--addrs` is needed.
  - Four landed objects already emit that copy (0071a430, 00717bc0, 00717c50, 00717aa0; census/old_spellings.txt). No `// Leaf:` line
    names it.
- **vftables** (callee/differential.txt): one `??_7`, `??_7CActionTalkToThing@NTCScriptedControl@@6B@`, on both sides. Its seven slot
  symbols are identical HEAD v new (witness501s obj_vftables, `vftables EQ`). No slot pair changes, so no slot table line moves.
- **layout** (layout/spec_wh3b.tsv, LAYMOVE_wh3b.tsv; committed laymove.py r3, --new-inc = overlay): 8 / 8 SAME_OFFSET, all numeric:
  - NTCScriptedControl::CSubtitledMessage v CSubtitledMessage: sizeof 68 = 68 (0x44), an equal-sizeof pair with a raw-equal leaf
    (RHP37-1);
  - CSubtitledMessageArray 12; CActionTalkBase 144 with Messages at 48; CActionTalkToThing 160 with AddedDuringCutscene at 144 and
    QuestionButton1 / 3 at 148 / 156.
- **definer link** (link/; expectation in link/EXPECT_link.txt, written before the run): set = HEAD objects of 0x004CDB70,
  0x004D1DB0, 0x0071A430 and 0x00717AA0, plus 0x00717D40 HEAD v new.
  - Duplicates 0 -> 0, added 0, as stated.
  - Control (+ a planted second copy of the new object): added exactly 1, the self, as stated.
  - Unresolved (unique mangled names, link/unresolved_counts.txt) 108 -> 106, as stated. The two NTCScriptedControl ctor / dtor go;
    the respelled resize stays unresolved.
  - The first tally of the counts used a wrong regex (it read the first word of each message, so 6 = 6). It was recounted from the
    same link logs by mangled name, with no relink.
- **callee pairs** (callee/; witness501s grade_src = reloc_identity.check, data references included):
  - both sides RELOCATION_MATCH, 267 bytes, built_sha1 equal, the same 13 offsets;
  - differential: exactly +0x97 (004cdb70), +0xA3 (0071a5c0), +0xAC and +0xE3 (004d1db0) respelled;
  - absolute (pairs.txt): SELF_EQ for 004cdb70, 004d1db0 and 00bfea14. SELF_NE for 00717950, 012659c8, 0099ec30, 004cebb0, 0071a5c0,
    0071a160 and 013b8790. Those are all unchanged from HEAD, pre-existing stand-ins, and not this item's (DEBT).
- **name_gate** (ng/): FAIL(15) -> FAIL(12). Fixed: 004cdb70 and 004d1db0 (now OK) and SHARED_HEADER_AVAILABLE. The 12 left are all
  in HEAD.
- **table** (table/derive.txt; TABLE_CHANGES.tsv; apply_table_dry.txt): 14 lines are witnessed by 00717d40. 11 reproduce (6 leaf, 5
  slot) and 3 do not:
  - `??0CSubtitledMessage@NTCScriptedControl@@QAE@XZ` 004cdb70: delete. The new pair is already tabled under witness 0071a630 (NF517
    duplicate);
  - `??1CSubtitledMessage@NTCScriptedControl@@QAE@XZ` 004d1db0: delete. The new pair is already tabled under witness 00717aa0;
  - `?resize@...ABUCSubtitledMessage@2@@Z` 0071a5c0: replace with `...ABVCSubtitledMessage@@@Z`. The new pair is in no line; it keeps
    the same target and witness.
  - apply_table --dry: delete 2, replace 1, misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES.tsv: none (dry {} 21 -> 21).
- **old-spelling census** (census/old_spellings.txt):
  - In the table, the four old spellings are bound only by 0x00717D40, and nothing in self_symbols has them.
  - Objects: the 15 other landed rows naming both CSubtitledMessage and NTCScriptedControl were compiled from their HEAD sources with
    catalog flags. None emits an old spelling. After the unit, no landed object emits any of them, so dropping the lines loses nothing.
- **includers** (includers/, equiv/):
  - The hclosure of engine/CSubtitledMessage.h is 4 rows: 004cdc40, 004ce550, 004cebb0 and 004d2880. Every one is an opt-in definer:
    PASS29 x4, SUBTITLED_MESSAGE_PASS29 x3 and PASS30 x2 (004cebb0, 004d2880).
  - equiv real: 0 / 4 differ. Token tree: 4 / 4 flag; all open the header in their source.
  - objeq, all 4 rather than a sample, HEAD v overlay (census_cc.py, catalog flags /Gr, the same on both sides; includers/objeq_all.txt):
    4 / 4 SYMS_EQUAL SECTIONS_EQUAL.
  - The new macro has no definer besides 0x00717D40.
- **hash-keyed lists** (hashlists.txt): 0 lines for 00717d40, case-blind, in datum_witnesses, einit_anchors and einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv; t3_grep.txt over the row, its 9 leaf targets and its 7 slot targets): 5 lines.
  - nf302 515 0x004CDB70: close. The unit answers it; 004cdb70 goes n 2 -> 1, agree_pdb.
  - nf302 516 0x004D1DB0: pull_and_restore. Its 00717d40 part is answered, but it also names 0x004D26F0's CSpeechFrame_dtor stub.
  - nf314 1385 0x00717950: pull_and_restore (unaffected).
  - nf294 296 0x0099ec30: pull_and_restore (unaffected).
  - nf311 1209 0x0099B720: pull_and_restore. It names slot target 007132c0 in column 4 only (unaffected).
  - 0x00717D40 is in no column 2 / 3.
- **tracker** (tracker/; EXPECT.txt written first; trkdiff.txt):
  - The own sandbox base at the current HEAD differs from lwh2/post_trk at 29 addresses (the wfn1 landing). None of this unit's
    addresses is among them (base_v_lwh2.txt).
  - agree_pdb 32,762 -> 32,764, split_fixable 3,696 -> 3,694.
  - Three addresses change:
    - 004cdb70 split_fixable -> agree_pdb, n 2 -> 1, pdb_sets egor,fablewin;
    - 004d1db0 split_fixable -> agree_pdb, n 2 -> 1, pdb_sets egor,fablewin;
    - 0071a5c0 split_unknown -> split_unknown, n 2 -> 2 (its stand-in spelling narrows to the global parameter type).
  - This is exactly as EXPECT.txt stated. 0 NEW_SPLIT. EXPECTED_MOVES.tsv = the two moves.

## HOLDS this unit discharges
- None. No HOLDS line names 0x00717D40, 0x004CDB70 or 0x004D1DB0 (grep of naming/ and oracles/).

## Locks / landing
- Lock 00717d40 (WH3B) was taken with the marker absent and is released at hand-back (LOCKS.txt).
- orig/ (source + test) is cmp-equal to the repo at hand-back; so is the header base.
- land_check pre (evidence/land_check_pre_rundir.txt): screen OK; it stops only at the open `wfh3` claim.
- Lands: rows/00717d40.cpp, HEADERS_wh3b_f570_1.diff, TABLE_CHANGES.tsv (2 delete, 1 replace). T3: close nf302 515; restore 516,
  1385, 296 and 1209.
- Follow-up (not this item): the CSubtitledMessageArray / GetMessagesFromTextName / operator= / resize stand-ins of 0x00717D40 are the
  vector-instance port (CArray<CSubtitledMessage>, T3 nf302); 0x0071A5C0 stays split_unknown until then.
