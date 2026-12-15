# Advisor work kit r07: CNavQuadTree::BlockedNode as the private static, plus the run's FINDINGS (2026-12-15)

RULINGS Q5 BlockedNode 0x013D2D2C (part of kit N1 of the 0x00A7A8D0 nav family): the table line `?BlockedNode@CNavQuadTree@@2V...` (public)
becomes `?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A` (private). Members of CNavQuadTree use the static directly; everything else
goes through the PDB accessor `CNavQuadTree::GetBlockedNode()`. There is no friend and no `#define private`. Staged and gated, nothing landed.
Gated on origin/FullDecomp e4ae7b8894 by `land_check.sh` (`logs/land_check.log`). Last line of a passing run: `ADV_R07_GATES_PASS`.
`FINDINGS.tsv` records the items this run did not finish (see the end).

## Name evidence: three PDB sets, so no one-PDB note
- **Ego_r and FableWin type records** (read here; `evidence/msf_stm.py`, output in `evidence/STMEMBER.txt`): `LF_STMEMBER BlockedNode`, attr
  0x0001 = **private**. It sits in the field list owned by `CNavQuadTree` (Ego_r 0x32b20, FableWin 0x358b4), and its type is
  `CNavBlockedQuadTreeNode`. llvm-pdbutil cannot open these PDBs ("Too many directory blocks"), so `msf_stm.py` reads the MSF 7.0 directory
  through the superblock's page list.
- **Ego_d PUB32** spells it `@0` (`ghidra_out/egod_carved_names.tsv`).
- Nothing supports `@2`.

## What changes
- `engine/CNavQuadTree.h`, retail branch:
  - `BlockedNode` is private unconditionally (was public unless `..._BLOCKED_NODE_ACCESS_PASS32`);
  - `GetBlockedNode()` (FableWin `?GetBlockedNode@CNavQuadTree@@SIPAVCNavBlockedQuadTreeNode@@XZ`, inline) is unconditional. The old
    `FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE` opt-in is still accepted and is now a no-op.
- 0x0122AAD0 (the atexit destructor, header user): `CNavQuadTree::GetBlockedNode()->CNavBlockedQuadTreeNode::~CNavBlockedQuadTreeNode();`.
  The qualified call keeps the static's own destructor non-virtual, as a call on the named object was. The unqualified
  `GetBlockedNode()->~...()` dispatches through the vftable and reads DIFFER (15 v 20 B); the qualified form is RELOCATION_MATCH.
- Ten rows with their own CNavQuadTree models (pre-existing local models; `HDR_AS_HEAD.txt`):
  - the model's static is private with the accessor;
  - non-member uses (`CNavQuadTreeNode` members, CNavigatorBase / CNavigatorManager::GetNextNeighbour, the for_each functor) call
    `GetBlockedNode()`;
  - the members ClearNodes 0x00A792E0 and the initializer 0x012243D0 keep direct access.
  Rows: 0x00A15140, 0x00A472F0, 0x00A75C20, 0x00A75CA0, 0x00A75CE0, 0x00A75D20, 0x00A75D60, 0x00A76060, 0x00A792E0, 0x00A7CB50, 0x012243D0.
- 0x00A472F0 and 0x00A7CB50 get full `// Leaf:` lines (the strict leaf check needs the graded symbol). 0x00A76340's comment is respelt
  `@2 -> @0`.
- Two tests that take the address of the static from non-member code (0x00A79B30, 0x00A76770) call `GetBlockedNode()`.
- Table: one `replace @2 -> @0` (target 0x013D2D2C, witness 0x012243D0); `RENAMED.tsv` feeds the census.
- Owners: every landed source that compiles the header's retail branch (41 includers) plus the changed rows, 52 in all. The header equivalence
  check covers 45 includers, and 41 differ, all of them owners.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 53 / 53 MATCH or RELOCATION_MATCH, test PASS (12 local-model rows with plain headers as at HEAD: HDR_AS_HEAD.txt) |
| header equivalence | 45 includers, 41 differ, all owners |
| pk_all | 0 gained NEQ (14 NEQ copies the HEAD objects also have) |
| vtgate2 | 7 objects with a vftable, 7 OK |
| real VC7.1 link | 52 owner objects, LNK2005 gained 0 (HEAD and new both have the same 5 pre-existing lines) |
| tracker | 2 moves = EXPECTED_MOVES.tsv: 0x013D2D2C agree_unverified -> agree_pdb, 0x012243D0 standin -> agree_std |
| residual-binder census | 0 after RESIDUAL_OK.tsv (the remaining text hits are members or comments, all compiled through the private header static) |

## Not touched
0x00A7A0A0 has no landed source; 0x00A78680 does not include the header. Both are left alone, as RULINGS says. 0x0122AAD0's self is a propagated STL label; it is listed in
FINDINGS.tsv as a NAME_FIXES candidate, not respelt.

## FINDINGS.tsv (this run's unfinished items)
Covered there: the 10 nav slot respells, N2, N3, 7a with its 0x00C203A0 class respell (drafts in `drafts/`, not gated), 7b, 7c, item 8, and the
naming-queue notes (0x00C27BC0's two self lines, 0x00C60410's second name, 0x00C68F90's placeholder name, 0x0122AAD0's label).

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r07. Independent of r01-r06. `drafts/` is not part of the
landing.
