# Advisor work kit r22: the two navigation SaveToFile rows ported onto the shared headers (Codex Q3, 2026-12-15)

Codex's Q3 answer (`pending/2026-12-15_codex_answers/q3/`, read as text, nothing run from it) ports 0x00A77A10 and 0x00A77C30 onto the
shared navigation headers. It uses the switches those headers already have, so no header changes. The ports replace the row-local
CAFile / map / vector / CVectorMap / CSmallVector / class models that kit r12 left (HEADER_POLICY). Staged and gated here; nothing is
landed. Gated by `land_check.sh` on origin/FullDecomp 88ef04724c. A passing run ends with `ADV_R22_GATES_PASS` (`logs/land_check.log`).

## Rows (in-place owner replacements; no new rows, no renames, no table change)
| address | symbol | bytes | text |
|---|---|---|---|
| 0x00A77A10 | `?SaveToFile@CNavNavigableLeafNode@@MBEXAAVCAFile@@ABV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@_NABVC2DVector@@@Z` | 226 | Codex q3, plus a header comment |
| 0x00A77C30 | `?SaveToFile@CNavSwitchableLeafNode@@MBEXAAVCAFile@@ABV?$map@...` (same parameters) | 99 | Codex q3, plus a header comment |

- **Headers:** both use engine/CAFile.h, engine/CNavRegion.h, stlport/fable_map.h and engine/CNavNavigableLeafNode.h /
  CNavSwitchableLeafNode.h. The existing switches are:
  - FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23 (const begin / end);
  - FABLE_RETAIL_FLYER_RANDOM_PASS29 (size as a signed byte count, the Ego_r layout);
  - FABLE_RETAIL_STLP_TREE_CONSTFIND (inline tree walk).

  With the size accessor the leaf is 226 bytes. Codex measured end - begin at 241.
- **Tests:** the HEAD self-contained host-model tests are kept unchanged. Both rows pass them under the strict regrade.

## Gates (`logs/land_check.log`)
- Strict headers + strict leaf: 2 / 2 MATCH or RELOCATION_MATCH with test PASS, and no HDR_AS_HEAD entries. The strict header check
  passes on the ports themselves.
- Leaf equality against the HEAD objects:
  - 00a77a10: LEAFEQ PASS (226 bytes, 1 relocation);
  - 00a77c30: LEAFEQ PASS (99 bytes, 1 relocation).

  The binders are unchanged, so `reloc_bindings.tsv` is unchanged.
- pk_all: 0 NEQ.
- vtgate2: no vftables.
- Owner link (real VC7.1 link, the two new objects plus the 14 definers in OWNER_DEFINERS.txt): 0 LNK2005 symbols gained. Both the HEAD
  and the new link show the same five pre-existing lines (IsNeighbourOf, IsEveryUniqueIDOpen, ~CNavNavigableLeafNode: HEAD debt,
  untouched). Logs: `logs/LINK_owners_*_lnk2005.log`.
- Tracker: 0 moves, expected 0. Residual-binder census clean.

## Landing
Independent of r21, r23 and r24. Land it before r25, which is gated with r22 applied (r22's owner link compiles 0x00A7AF60, which r25 rewrites). `KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv`, kit r22.
