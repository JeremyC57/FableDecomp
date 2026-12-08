# Landing nfb11_shape (2026-12-08): account B's acctB_b12b11 requests, AddNewShape with its binders and LEGACY_SHAPE_TYPE

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`, item 0), run shape. Claim tag `NFB11shape` (NFB11 still running).
- 5 rows, all RELOCATION_MATCH (strict and non-strict). None is in UNMATCHED_ROWS; no B row edited.
  - 0x00762580 `?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z` (Ego_r 0x00773620 + FableWin 0x025D7FD0): local
    CShapePointer / CShapeVector model -> engine/CTCShapeManager.h and the shared STLport vector.
  - Binders 0x00762D80 EditUpdateDelete, 0x00762F50 EditUpdateSplit, 0x00762FD0 EditUpdateSnapPointToPos: call AddNewShape / GetInstantiationFromEnum /
    the STLport erase by their PDB / STLport spellings.
  - 0x0121EE70 (`_$E1`): defines `` `anonymous namespace'::LEGACY_SHAPE_TYPE `` (0x013BAD94) from CLOSED_STRING_NAME (0x013BAD8C); names from the
    dynamic-initializer / atexit names in Ego_r and FableWin. The CStatic_0099ec30 stand-in goes.
- Headers (add-only, three new opt-ins):
  - engine/CTCShapeManager.h FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE and engine/NShape_CClosedShapeBase.h FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES:
    declarations only. ppid (logs/ppid.txt): 35 includers, 0 differ.
  - stlport/fable_containers.h FABLE_RETAIL_STLP_VECTOR_INSERT_NOINLINE (`__declspec(noinline)` on the in-class insert body, mirror of the existing
    ..._VECTOR_ERASE_NOINLINE): no other TU defines the macro, so the block preprocesses away for its 3,989 includers; the agent's hdrcheck2 shows
    default=same for all three headers (AGENT_README.md). Measured: retail's register use across the insert / _M_insert_overflow calls needs both
    bodies visible but out of line.
- reloc_bindings: TABLE_CHANGES.tsv (4 deletes of stand-in spellings, 3 adds: the STLport erase and the two anonymous-namespace CCharStrings, whose
  `?A0x` hash is the build path's), HAND_TABLE_CHANGES.tsv (4 rewitness lines 0x00762D80 -> 0x00762E10: the unported 0x00762E10 / 0x00762AB0 still use
  those stand-in spellings, H-NFB11-1 / D-NFB11-1), and one derived witness add whose symbol is its target's self (0x007658B0 insert); the other
  derived add (0x007624E0) is skipped because that target has no self.
- T3: `nf374 0x00762580` (stand-in class in binder 0x00762D80) is resolved and removed (T3_PULL.tsv).
- Tracker: exactly the 3 expected moves (0x007656D0 / 0x007658B0 split_unknown -> agree_std, 0x013BAD94 split_unknown -> agree_unverified).
  pk, witness and hand stages PASS.
- Held: 0x00762E10 EditUpdateDisplacement and 0x00762AB0 InitialiseFrom (AGENT_HELD.tsv).
