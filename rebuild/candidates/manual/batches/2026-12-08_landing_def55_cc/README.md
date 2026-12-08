# Landing DEF55 (2026-12-08): the CComponent thunks onto the shared header, 0x00592BCE's tree unit, and 0x004292C0

Three runs land (6 rows), with 2 tracker moves.

| record | rows | kind |
|---|---|---|
| this (cc) | 0x00535AB0 / 0x00535AC0, the two CComponent adjustor thunks (`??_ECComponent@NUISystem@@W3AEPAXI@Z` / `WBI@`), move off their row-local CComponent model onto engine/NUISystem_CComponent.h. Each source is now the landed 0x005334A0 ctor TU. Strict grade HEADER_POLICY → RELOCATION_MATCH PASS; leaves unchanged | port x2 |
| `..._me` | 0x00592BCE: the made-up `?BuildTreeArray@@` self becomes the STLport `_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::_M_erase`. 0x00593235: the made-up `?OnKill@@` becomes the STLport `clear` spelling the table already binds there. 0x00625ED0's row-local CRbTree becomes the shared `std::map<long,NUISystem::CComponent*>` (an explicit `/Os` specialisation, as 0x00628000 uses), and its self moves from a non-virtual made-up spelling to `?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z` (Ego_r + FableWin). The made-up `?_M_erase@CRbTree@@` table line is deleted and the STLport `_M_erase` line added | respell x3 + port |
| `..._mi` | 0x004292C0: the made-up self becomes `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z`, already bound there; ported onto stlport/fable_map.h | respell |

The STLport names are in no PDB set, so each has a descriptive_names line (3; basis in DESCRIPTIVE_NAMES.tsv). They were added after the
tracker's base dump.

## Rulings
1. **Q55-1 (coordinator): yes, the same parity as Q52-1.** me edits 0x00625ED0's row-local model, but the row stays HEADER_POLICY under
   strict on the same 7 classes as HEAD. me lands as a unit: without 0x00625ED0 the CRbTree line cannot be deleted.
2. **NF532-4, waived (gate practice, 2026-12-06): cc's gained pick-any copies.**
   - Each thunk object now emits the 0x005334A0 TU's copies: STLport list / tree members, the CCountedPointer dtors, `??0CDeletion` and the
     base `??_GCActionParam`. 13 of them are NEQ at their bound addresses.
   - All 13 are symeq-identical, relocations included, to the landed 0x005334A0 object's copies: one shape per symbol
     (`coordinator/NF532_4_AND_ME_GATE.txt`). The base `??_G` copy is the RETAIL_DISCARDED shape 47f4026e5097; lines `bb 00535ab0` /
     `bb 00535ac0` stand.
   - The rename and witness stages then ran alone: 2 / 2, control 1 / 1.

## Coordinator checks
- No header change, no `// Flags:` change, no T3 line. No row file changed since the agent's worktree.
- land_check:
  - pre PASS; land 2 / 3 / 1, 0 held; multi-target 21 → 21.
  - pk OK on me and mi; cc per ruling 2.
  - Witness OK on all three.
- me's new `_M_erase` binding, object gate: the other landed definers 0x005F519F, 0x00628000 and 0x00627BE0, compiled at the landed state,
  are EQ at 0x00592BCE (`_M_erase`) and at 0x00593235 (`clear`).
- Derived lines: all `??_E`; none applied.
- Tracker: exactly 2 moves.
  - 0x00592BCE split_unknown → agree_descriptive.
  - 0x00625ED0 agree_unverified → agree_pdb.
  - 0x00593235 and 0x004292C0 stay split_unknown until their remaining binders are respelt (queued).
- agree_pdb is now 34,127.

## Open (`PRIORITY def56`)
- 0x00593AC7's made-up `helper13` binding of 0x00593235.
- 0x004292C0's 20 made-up binders.
- D55-1: the thunk TUs' out-of-line `??0CComponent` (2 LNK2005, the same as HEAD).
- The DEF55 held list: 0x0054DF50, the CTCFishing.h port, the four Q50-1 opt-out re-ports, the 53 flattened sources, F49-5, the C-pragma
  probe, and the DEF51 / DEF50 scope-4 list.
