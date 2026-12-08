# unsheathe (NFB7, PRIORITY nfb7) -- 0x005CC091 is ~CCreatureAction_UnsheatheItemFromInventory, the implicit destructor, on the shared header

No B address is touched (0x005CC091, 0x0048AFB0, 0x0048C5C0 are not in UNMATCHED_ROWS.tsv). FABLE_ROOT wt_BEH69 at 06cb20ecd1.

| address | old self | new self | role |
|---|---|---|---|
| 005cc091 | `??1CAggregate_005cc091@@QAE@XZ` | `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` | the destructor (Ego_r 0x0051C4F0 + FableWin 0x01D8BFA0; the header already names 0x005CC091) |

## Port
- Retail 0x005CC091 (33 bytes, unpadded: a size-optimised TU) stores **no vptr**: `push esi ; mov esi,ecx ; lea ecx,[esi+0xb0] ; call 0x0048AFB0 ;
  lea ecx,[esi+0xa8] ; call 0x00A01C10 ; mov ecx,esi ; pop esi ; jmp 0x00693EF0`. A user-declared destructor stores the vptr first (probe: 39 bytes,
  `mov [esi],??_7...`; GOTCHAS 73). Only the compiler-generated one matches: the sibling 0x0048C950 ~CCreatureAction_SheatheItemToInventory precedent.
- HEADERS/engine/CCreatureAction_UnsheatheItemFromInventory.h: new add-only opt-in `FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_IMPLICIT_DTOR` wraps the
  existing `virtual ~CCreatureAction_UnsheatheItemFromInventory();` line in `#ifndef` (default unchanged), as
  `FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR` does in the sibling header.
- Row: the landed includer 0x0069F0F0's define / include set, plus the opt-in and `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY` (retail calls the
  PFollowUpAction release 0x0048AFB0 = the landed `?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ`, FableWin.pdb 0x01AD7160 / 0x01798EE8,
  out of line; ~CCountedPointer is `{ ReleaseData(); }`). `DestroyOne` (destruction by name, ungraded) makes VC7.1 emit the implicit ??1, as 0x0048C950.
- Test: the HEAD test is kept (standalone behaviour model; pass pattern `005cc091_TEST PASS`).

## Gates (evidence/)
- GRADE (runwork): HEAD non-strict RELOCATION_MATCH (WARNs STANDIN_LEAF / RELOC_NAME `??1CMember_0048afb0` / SHARED_HEADER_AVAILABLE CCreatureActionBase),
  strict HEADER_POLICY; new: **RELOCATION_MATCH PASS strict + non-strict** (no warning). GRADE_after_* (sandbox root with this run's self, tables
  and relabel): the same PASS.
- RELSYM: 1 object, 0 problems.
- pk (pk_new_005cc091.tsv): one NEQ, the pick-any `??1?$CCountedPointer@VCCreatureActionBase@@@@QAE@XZ` (a 5-byte `jmp ReleaseData` v retail 0x0048C5C0's
  full release body), plus NOADDR `??1?$CIntelligentPointer@VCThing@@@@UAE@XZ` and the helper. This is exactly T3_PORT_QUEUE line 2904 (nf423). Rule
  2026-11-21: not leaf-bound, bound at HEAD (witness 0x00667450): **debt, queued** (DEBT.tsv / FLAGS.tsv). No link-order hazard: 73 landed objects
  define that symbol (CENSUS_unsheathe.txt, index 4), among them the 0x0048C5C0 and 0x0048C950 rows at lower addresses, so an address-ordered link
  keeps a lower copy. VC7.1 emits the member destructor COMDAT beside any out-of-line implicit destructor; no spelling of this row avoids it
  (RELEASEDATA_NOINLINE gives the same 5-byte `jmp`).
- CENSUS_unsheathe.txt: 209 landed sources, 0 CLFAIL. `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` (index 0) is defined by no landed
  object at HEAD (referenced by 0x005CA68E, 0x0062B8E0, 0x0062BB70, 0x006666A0, 0x00694430, 0x0069F0F0, 0x006A0150, 0x006DF860, 0x006DEEE0, 0x007A7BF0,
  0x008B96A0..0x008BAC40, 0x008CDD40): the new self collides with nothing. The old self and `??1CMember_0048afb0` are named only by the HEAD row.
- PPID_includers.txt: the 19 transitive includers of the header all `same`; positive control (the row) DIFF. HDRCHECK2: CHANGED; the header
  `#error`s without FABLE_RETAIL_CCREATUREACTIONBASE, so the single-macro variants are `cpp-err` alike (`same`); FABLE_RETAIL_CCREATUREACTIONBASE alone
  `same`. The includer proof covers every real configuration.
- PPCHECK 1 same; VTGATE2 / vtmi GATE2 OK (new + HEAD); PURITY genuine/genuine.
- TRACKER_unsheathe.txt (delete-only tables): 1 move (0x0048AFB0 split_fixable -> agree_pdb). 0x005CC091 stays split_fixable (tier T3 -> T1: its self is
  now the PDB spelling) until the NAME_FIXES binders 0x006DF970 / 0x008CD820 / 0x008CDA30 call the UAE spelling.
- PK_AFTER.txt: the 19 landed objects that define `?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ` (census index 3), recompiled from HEAD
  and pk'd under the HEAD tables and the after root: identical verdicts in every object (their ReleaseData copy NOADDR at both).
- land_check pre stops at the claim (coordinator's); lcrest **PASS** with `REL=nf423`. T3_PULL.tsv carries line 2904: the port it asks for is done,
  and its residue (the NEQ pick-any) is re-queued as DEBT D-NFB7-4 in the root DEBT.tsv. **Coordinator's call**: if the T3 line should stay instead,
  the row holds on it.

## Tables
- SELF_SYMBOLS.tsv / relabel.tsv: 005cc091.
- TABLE_CHANGES.tsv, **reloc_bindings lines deleted (1), none respelt or added**: `??1CMember_0048afb0@@QAE@XZ 0048afb0 005cc091`. The row now
  calls the landed 0x0048AFB0 row's Leaf `?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ`; no table line is needed for it (an earlier
  draft added one; with the delete alone the after-root grades PASS strict + non-strict with no RELOC_NAME warning and the tracker still moves 0x0048AFB0,
  so the add was dropped and that symbol is not newly bound).
- Kept: `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ 005cc091 008ba140` (now equal to the self).

## Not done here (root NAME_FIXES.tsv)
- `??1CBase_005cc091@@QAE@XZ 005cc091 006df970` (0x006DF970, ~CCreatureAction_UnsheatheToShowToSheatheTrophy's scalar deleting destructor) and
  `??1CCreatureAction_UnsheatheItemFromInventory@@QAE@XZ 005cc091 008cd820` (0x008CD820 / 0x008CDA30 BattleCharge FinishAction) bind other spellings of
  this address: their callers should call the UAE spelling.
- 0x0048AFB0 has a landed row with Leaf `?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ` but no self_symbols line.
