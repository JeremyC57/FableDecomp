# KITS4: kits for PART4.tsv (SR29)

First word of the note in PLAN4.tsv = priority of FACTPRIO.tsv (1 to 4). "Graded today" = single compile through the probe slot against today's
text, with the compare of every copy (old checker of pk_all). Every row of both kits is graded; no row waits for a trial. Sources written for this
list: <plans>/src4/ (rows at the text of 8c5b3bbce8; compared again at be5bcb38e3, none has moved). A home that is not in the
row list keeps its text. Lines (selves, respelt calls with target, sources, flags, tests, moves): K4_1_lines.tsv K4_2_lines.tsv K4_3_lines.tsv.
Builder-ready since 08:20 UTC: landed tests run with the new objects (alone and linked), whole-set check of every self whose name or kind changes,
expected tracker moves. Not run here: link checks and kit gates.

None of the rows is in A_INFLIGHT.txt. Tests: all pass. 25 landed tests held a stand-in spelling; their respelt texts are in src4t/ and pass too (the
route is in the lines table). 00a2d810's test keeps insert_unique as a member of its own map model.

## K4_1 CALLER STAND-INS: BUILDER-READY, CHANGED: 14 rows (00b97cb0 and 0075b8d0 are OUT, see below)

Closes 13 names: 00b3abc0 00b29470 00a5f8e0 00a62740 00a639e0 00b59f60 00b49ed0 00bdfc00 00a6b700 00b83520 00a2ccf0 00993c10 009e6600

Sheets: VECOVF_PTR TREE_INSHINT_MAPS

What it is: the home row and its name are right today; only a caller calls it under a stand-in name. No home changes. One caller gets a new self
of its own: 009e73f0 (pick-any before and after; no other landed row defines the new name).
Headers: no edit. All rows use macros that the shared headers have today.
Order: any; every group stands alone.
Table lines: 15 respelt calls; the old spellings leave reloc_bindings.tsv with their last binder. 14 names move, 3 stay split (009e73f0 00b83750
00be91e0: other rows still bind an older spelling). No descriptive line.
Whole-set check: OUT are
- 00b97cb0 (would close 00b96920): its new name is defined by landed 00b94540 too, with a used body that differs (318 v 218 bytes) and stands earlier
  in the catalog, so a link would keep the wrong one. Two rounds on 00b94540 (/d2inlT150): with an equal growth body the row itself is 648 v 664 bytes.
  00b96920 stays open; src4/00b97cb0.cpp matches and waits for 00b94540.
- 0075b8d0 (closes 0075b800): 12 landed rows define its new name with a used body that differs. Solved, but as its own kit: K4_3.
Copies: two unused differing ones stay as at HEAD (00a5f430: ??_G of 00a5f800; 00a6bfc0: constructor 00a6a330). No new one.
Risk: 009e7c70 still calls 009e73f0 under CArray<SSymbolPair>, a name nothing defines, as at HEAD.

Rows (14), in groups that do not depend on each other:

**K4_1.1** closes 00b3abc0 (2); method of sheet VECOVF_PTR
- 00b3a110 `<plans>/src4/00b3a110.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.2** closes 00b29470 (2); method of sheet VECOVF_PTR
- 00b262c0 `<plans>/src4/00b262c0.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.3** closes 00a5f8e0 (2); method of sheet VECOVF_PTR
- 00a5f430 `<plans>/src4/00a5f430.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00a5f8e0 (see Risks); member is std::vector<T*> from the shared header, growth declared only

**K4_1.4** closes 00a62740 (2); method of sheet VECOVF_PTR
- 00a623d0 `<plans>/src4/00a623d0.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.5** closes 00a639e0 (2); method of sheet VECOVF_PTR
- 00a636c0 `<plans>/src4/00a636c0.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.6** closes 00b59f60 (2); method of sheet VECOVF_PTR
- 00b59c70 `<plans>/src4/00b59c70.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.7** closes 00b49ed0 (2); method of sheet VECOVF_PTR
- 00b480e0 `<plans>/src4/00b480e0.cpp`: graded today RELOCATION_MATCH, no differing copy; member is std::vector<T*> from the shared header, growth declared only

**K4_1.8** closes 00bdfc00 (2); sheet VECOVF_PTR
- 00bdef40 `<plans>/src4/00bdef40.cpp`: graded today RELOCATION_MATCH, no differing copy
- 00bdedd0 `<plans>/src4/00bdedd0.cpp`: graded today RELOCATION_MATCH, no differing copy; placement new comes from the shared header only

**K4_1.9** closes 00a6b700 (2)
- 00a6bfc0 `<plans>/src4/00a6bfc0.cpp`: graded today RELOCATION_MATCH, no differing copy

**K4_1.10** closes 00b83520 (2)
- 00b83750 `<plans>/src4/00b83750.cpp`: graded today RELOCATION_MATCH, no differing copy; the made-up body CCache::TreeFind is gone, find of the shared _Rb_tree is called

**K4_1.11** closes 00a2ccf0 (2); sheet TREE_INSHINT_MAPS
- 00a2d810 `<plans>/src4/00a2d810.cpp`: graded today RELOCATION_MATCH, no differing copy

**K4_1.12** closes 00993c10 (2)
- 00be91e0 `<plans>/src4/00be91e0.cpp`: graded today RELOCATION_MATCH, no differing copy; calls the protected member of the base CDataInputStream; row-local base class

**K4_1.13** closes 009e6600 (2)
- 009e73f0 `<plans>/src4/009e73f0.cpp`: graded today RELOCATION_MATCH, no differing copy; new self: iterators are pair*, not const pair*, as in the siblings 005e2c20 006fc950 009b5310

## K4_2 HOMES WITH THEIR CALLERS: BUILDER-READY, every row graded MATCH or RELOCATION_MATCH

Closes 14 names: 00a0e3d0 00a0e460 00a0eb40 00a4a2a0 00a70ee0 00a85810 00cbbb70 00cbb3b0 00c32160 00c32220 00af0a60 00af0fa0 007dc500 007dc580
00cbb3b0 (priority 1) is not a name of PART4.tsv; it closes here with 00cbbb70. Partly: 00725f10 (caller 00726be0 is cured here, caller 0092e950 stays open).

Sheets: UNINIT_1 DEQUE2D DESTROY_PAIR_2 HEAP_SCRIPT PKCTR PKCTR_FINDKEY HDR_OVERFLOW_2

What it is: the home itself has a stand-in self, or a helper between home and caller has one; home, helpers and callers are respelt together.
OUT: 0092e950 (caller of 00725f10): 309 v 308 bytes after about ten variants in SR6, 323 v 308 with the callee declared only.
Headers: no edit. All rows use macros that the shared headers have today; libpk/PKCTRArray.h has both searches already.
Order: 00c32160 before 00c322e0 00c32470 00c32cd0, and 00c32220 before 00c324b0 (the thin rows include the owner's file). The rest: any.
Table lines: 14 rows get a new self; the old callee spellings leave reloc_bindings.tsv with their last binder. Two lines in descriptive_names.tsv
(00c32160, 00c32220), text in sheets/PKCTR/tables.tsv and sheets/PKCTR_FINDKEY/tables.tsv. 19 names move, 8 stay split (listed as stays_open).
00c322e0 names 0x0143BB2C g_pfnAssertHook, as libpk/*.h and 86 landed bindings do (HEAD: g_pfnErrorReport). Alias table: 00af0fa0 has two right names (vector of
CCountedPointer<CGuiVarTransferBase> and of CCountedPointer<CParticleSystem>), handled like 00af0710: the self stays, the other name is the alias.
Risks:
- 00c32160 and 00c32220 are strong. The five funclets 012141e0 012141e8 (they include 00c322e0) and 012142a2 012142aa 012142b2 (they include
  00c32cd0) need no edit but must be graded again: both funclet blocks in the new objects equal retail (26 bytes at 012141e0, 34 at 012142a2)
  and their tests pass.
- 00a0f040 keeps one used copy that differs: copy_backward 00a0ef90 (178 bytes), the same text and name as at HEAD. Two rounds with the full STLport
  chain for it gave 663 v 663 with another stack frame, so it stays. The kit changes neither name nor kind of 00a0ef90:
  the row binds it under the spelling that is its self at HEAD, and 00a0ef90 is no row of the kit.
- 00aef1f0 keeps one unused differing copy, as at HEAD: ~list<CStringParserCommentBoundaries> (004046b0).
- Whole-set check: every landed definer of a changed self is equal: 007db5c0 (007dc500 007dc580), 00a4ac60 (00a4a2a0), 00a6d670 (00a70ee0),
  00a7af60 (00a85810), 00af0fa0 (00af0a60). Kind: 00cbba60 and 00af0a60 go from strong to pick-any, every other self keeps its kind. The old name
  ?Uninit_copy@@ of 00af0a60 stays the self of 008b2580 00b82cc0 00b95f60.
- Used differing copies, HEAD object against new object: only 00a0f040 has one (00a0ef90), and its bytes do not change.
- Selves that do not change keep differing copies elsewhere, as at HEAD: 007db2e0 (of 007dc9a0), 00a7af60 (of 00a85cc0).
- 00af0a60 00aeef40 00af0fa0 stand in K3_3 and the names of groups 2 to 6 in K3_7 to K3_11 (SR30): asked in SHARED.md to drop them, no answer yet.
Not here: 00cbc850 (B_SCRIPTMAP_1 has it).

Rows (26), in groups that do not depend on each other:

**K4_2.1** closes 007dc500 (2) 007dc580 (2); sheet UNINIT_1
- 007dc500 `<plans>/src4/007dc500.cpp`: graded today RELOCATION_MATCH, no differing copy; new self
- 007dc580 `<plans>/src4/007dc580.cpp`: graded today RELOCATION_MATCH, no differing copy; new self
- 007dc9a0 `<plans>/src4/007dc9a0.cpp`: graded today RELOCATION_MATCH, no differing copy; growth of vector<vector<CCard*> > from the shared header

**K4_2.2** closes 00a0e3d0 (2) 00a0e460 (2) 00a0eb40 (2); sheet DEQUE2D; the bodies of the callee chain must stay visible (noinline): a plain declaration costs 2 bytes per call
- 00a0e680 `<plans>/src4/00a0e680.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00a0e3d0 (see Risks); new self
- 00a0e790 `<plans>/src4/00a0e790.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00a0e460 (see Risks); new self
- 00a0eb40 `<plans>/src4/00a0eb40.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00a0e790 (see Risks); new self
- 00a0f040 `<plans>/src4/00a0f040.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00a0ef90; 00a0eb40 (see Risks); its call of copy has the full chain visible

**K4_2.3** closes 00a4a2a0 (2)
- 00a4a2a0 `<plans>/src4/00a4a2a0.cpp`: graded today RELOCATION_MATCH, no differing copy; new self; the caller 00a4ac60 uses the name already

**K4_2.4** closes 00a70ee0 (2); sheet DESTROY_PAIR_2; 00a6d550 needs no edit
- 00a70ee0 `<plans>/src4/00a70ee0.cpp`: graded today RELOCATION_MATCH, no differing copy; new self
- 00a72dd0 `<plans>/src4/00a72dd0.cpp`: graded today RELOCATION_MATCH, no differing copy; its copy of the home is now equal

**K4_2.5** closes 00a85810 (2)
- 00a85810 `<plans>/src4/00a85810.cpp`: graded today RELOCATION_MATCH, no differing copy; new self
- 00a85cc0 `<plans>/src4/00a85cc0.cpp`: graded today RELOCATION_MATCH, no differing copy; on engine/CNavQuadTree.h and the shared vector instead of local stand-in bodies; Flags line /Gr, as 00a851e0 has it

**K4_2.6** closes 00cbbb70 (2) 00cbb3b0 (1); sheet HEAP_SCRIPT
- 00cbcfc0 `<plans>/src4/00cbcfc0.cpp`: graded today RELOCATION_MATCH, no differing copy; new self std::__partial_sort
- 00cbc470 `<plans>/src4/00cbc470.cpp`: graded today RELOCATION_MATCH, no differing copy; new self std::sort_heap
- 00cbba60 `<plans>/src4/00cbba60.cpp`: graded today RELOCATION_MATCH, no differing copy; new self std::__pop_heap

**K4_2.7** closes 00c32160 (2); sheet PKCTR; Flags line /EHsc in all four
- 00c32160 `<plans>/src4/00c32160.cpp`: graded today MATCH, no differing copy; owner, new self, descriptive
- 00c322e0 `<plans>/src4/00c322e0.cpp`: graded today RELOCATION_MATCH, no differing copy; thin row
- 00c32470 `<plans>/src4/00c32470.cpp`: graded today RELOCATION_MATCH, no differing copy; thin row
- 00c32cd0 `<plans>/src4/00c32cd0.cpp`: graded today RELOCATION_MATCH, no differing copy; thin row

**K4_2.8** closes 00c32220 (2); sheet PKCTR_FINDKEY
- 00c32220 `<plans>/src4/00c32220.cpp`: graded today MATCH, no differing copy; owner, new self, descriptive
- 00c324b0 `<plans>/src4/00c324b0.cpp`: graded today RELOCATION_MATCH, no differing copy; thin row

**K4_2.9** closes 00af0a60 (2) 00af0fa0 (2); sheet HDR_OVERFLOW_2
- 00af0a60 `<plans>/src4/00af0a60.cpp`: graded today MATCH, no differing copy; new self
- 00aeef40 `<plans>/src4/00aeef40.cpp`: graded today RELOCATION_MATCH, no differing copy; real vector member
- 00aef1f0 `<plans>/src4/00aef1f0.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 004046b0 (see Risks); its growth copy is now equal
- 00aefaa0 `<plans>/src4/00aefaa0.cpp`: graded today RELOCATION_MATCH, no differing copy; its growth copy is now equal

**K4_2.10** closes nothing alone; cures one caller of 00725f10 (2), which stays open for 0092e950
- 00726be0 `<plans>/src4/00726be0.cpp`: graded today RELOCATION_MATCH, no differing copy; calls 00725f10 and 006afd40 (CTCPhysicsBase::GetThingSearchTools) by their PDB names

## K4_3 VECTOR<C3DVECTOR> ASSIGNMENT: BUILDER-READY, every row graded RELOCATION_MATCH; needs claims

Closes 1 name: 0075b800

Sheets: RANGE_1

What it is: the caller 0075b8d0 (vector<C3DVector>::operator=) needs its real class to call the protected _M_allocate_and_copy (0075b800). That gives it
the name under which 15 landed rows emit a used copy. Three are equal (007634e0 00b122c0 00b22670); the other twelve differed because the body of
_M_allocate_and_copy was expanded in them. They come in, with one edit each:
- eleven rows: `#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL` and `#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26` before the first
  directive (as 00b122c0 has them); where the row did not have it, `#include "rebuild_abi.h"` as first include.
- 00a58130 00b13530 00b22100 take the flag /Gr as well (row 0066e370 and the helpers of 0075bb00 are fastcall). Their growth copy becomes equal
  (HEAD 257 bytes, home 270).
- 00b13530 00b22100 also take FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD, FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE and
  FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE (as landed 00b22670). Their fill-insert copy becomes equal (HEAD 308 bytes, home 311) under the
  protected name of 0075bb00 (IAEX), the self that kit B_VECHOME_1 gives that home: build K4_3 after it.
- 00b22310 00b22530 declare vector<unsigned long>::operator= (0045bc09, size mode) in front of the first use: no copy is left (HEAD 243 bytes, home 184).
- 00b21e90 (/d2inlS84): FABLE_RETAIL_STLP_VECTOR_C becomes FABLE_RETAIL_STLP_VECTOR_ASSIGN, the assignment is declared only and no copy is left.
Headers: no edit.
Order: all in one go (or the twelve before 0075b8d0).
Table lines: 2 respelt calls (0075b800, 006efdb0); one new line for 006efdb0 under its STLport name, because its self is a stand-in. 0075b800 moves.
Copies: every copy of 0075b8d0 in the kit and outside it is now equal. HEAD object against new object, byte by byte (chg.py): the used differing copies
that remain are unchanged, four of them, all USED inside the object:
  00b21e90: 0066e370 growth (303 bytes, used) 0075bb00 fill insert (460, used) 0075c040 resize (125, used); not equal there because of /d2inlS84
  00b22b40: 00464931 vector<unsigned long>::resize (87, used)
Unused differing copies, unchanged as well: 00c25860 in 00a58130, 0075f060 in 00b13530 and 00b149d0, 0046496f in 00b22b40. No used differing copy changes
size or bytes and none is new.
Tests: all 13 landed tests pass unchanged.
OUT: nothing.

Rows (13):

**K4_3.1** closes 0075b800 (2); sheet RANGE_1
- 0075b8d0 `<plans>/src4/0075b8d0.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b800 (see Risks); new self
- 00a58130 `<plans>/src4/00a58130.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 00c25860 (see Risks); two opt-ins
- 00b13530 `<plans>/src4/00b13530.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075f060; 006f0810; 0075b8d0 (see Risks); two opt-ins
- 00b149d0 `<plans>/src4/00b149d0.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075f060; 0075b8d0 (see Risks); two opt-ins
- 00b20fd0 `<plans>/src4/00b20fd0.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0 (see Risks); two opt-ins
- 00b21090 `<plans>/src4/00b21090.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0 (see Risks); two opt-ins
- 00b21160 `<plans>/src4/00b21160.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0 (see Risks); two opt-ins
- 00b211b0 `<plans>/src4/00b211b0.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 006f0810; 0075b8d0 (see Risks); two opt-ins
- 00b21e90 `<plans>/src4/00b21e90.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0; 0066e370; 0075c040 (see Risks); assignment declared only
- 00b22100 `<plans>/src4/00b22100.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0 (see Risks); two opt-ins
- 00b22310 `<plans>/src4/00b22310.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 006f0810; 0075b8d0 (see Risks); two opt-ins
- 00b22530 `<plans>/src4/00b22530.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0075b8d0; 00b20b60 (see Risks); two opt-ins
- 00b22b40 `<plans>/src4/00b22b40.cpp`: graded today RELOCATION_MATCH, copies that differ from the bound address: 0046496f; 00464931; 0075b8d0 (see Risks); two opt-ins

## Later

Of the list, 91 of the 120 names stand in kits of SR24, SR28, SR30 or in open builder kits (class W in PLAN4.tsv; matching
trial texts of mine are named in the note). Names of the list with no matching source anywhere that I know: 00f37ad0 00a82ac0 00a82000 00ad04a0
00ad62e0 00ad6360 (SR30's kits).
