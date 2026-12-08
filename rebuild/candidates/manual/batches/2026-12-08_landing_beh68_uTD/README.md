# Landing BEH68 (2026-12-08): ToggleTimeDisplay's OnPersist, the three script ctor units, ~CModeBase pick-any, the CModeHoverBase header

Four records land 16 rows in this order: uTD, uCT, uMB, uHB. There are 2 tracker moves (agree_pdb 34,145 → 34,147).

| record | rows | kind |
|---|---|---|
| this (uTD) | 0x00EED030: made-up `?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@...` → `?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z`, a row port (PDB; vftable 0x012F57A0 slot 4; standin → agree_pdb; catalog relabelled from `_unattributed`). 0x00EED060, the ToggleTimeDisplay Alloc pulled from BEH67 uNM, is re-landed. | port + re-land |
| `..._uCT` | The three ctor DEBT rows 0x00EECEF0 / 0x00EEAEC0 / 0x00EE94A0 move to the uDC pick-any form; their `??_G` rows 0x00EED090 / 0x00EEB760 / 0x00EE9F30 become thin includes of them. Link census: LNK2005 6 → 0. Each ctor row's placement-new emitter is marked `Fidelity: scaffolding` (agent DEBT.tsv). | 6 re-ports |
| `..._uMB` | 0x00739E20 `??1CModeBase@CTCCreatureModeManager@@UAE@XZ` moves to the pick-any form (RN67-3), with an inline_depth(0) emitter marked `Fidelity: scaffolding`. | re-port |
| `..._uHB` | A new shared header, engine/NCreatureMode_CModeHoverBase.h (RN67-4): PDB layout, no user destructor, sizeof 0x40. 0x00744040 / 0x00744160 / 0x008EAC40 are ported onto it. 0x008EC050 becomes a thin row, respelt from the made-up free `?CModeHoverBase_scalar_deleting_destructor@@...` to `??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z` (agree_unverified → agree_pdb). 0x00744130 / 0x007441A0 are regraded. 0x00743D40 becomes a thin row of the 0x00744040 unit (RN68-2). | header + 7 |

The agent's per-run records are `AGENT_README.md` in each folder. Its root hand-back files are here, as `AGENT_*`.

## Rulings (coordinator)
1. **RN68-1: accept.** T3 nf303's 0x00739E20 line asks for the binder respells of the made-up `?CModeX_Destruct@@YIXPAX@Z` lines. uMB only
   re-ports the body, so the line was set aside for pre and land and then restored byte-identically (`t3_restore.py`; uMB
   `coordinator/T3_aside.json`). This is the same practice as RN66-3, and the line stays open.
2. **RN68-2: accept, and RN67-1's scaffolding is closed.**
   - 0x00743D40 is now a thin row of the 0x00744040 unit. That object emits the implicit ~CModeHoverBase pick-any, where `??_GCModeHoverNormal`
     calls it, so it is the real emitter.
   - This replaces BEH67's scaffolding emitter, at the cost of one Option S owner-pair LNK2005 (`??0CModeHoverNormal`, 0x00743D40 v 0x00744040;
     the RN66-4 form).
   - The `PRIORITY beh68` RN67-1 DEBT line is answered.
3. **RN68-3: moot.** The claim line the agent saw, 1832, was already superseded by its own restated line 1890, which names no addresses; the
   newest line wins. The BEH67 / DEF57 queue and header claims are now closed as done.
4. **pk_all pick-any (uMB, uHB):** `??_GCAnimFilterBase@@UAEPAXI@Z` gives NEQ at 0x0041CCE4 / 0x00429A45 and EQ at 0x00834CD0. This is the
   RN67-2 case.
   - symeq gives the copy in all three new objects as 2bac4ed7ec7e, the hash of the copies HEAD's objects already emit
     (`uHB/coordinator/SYMEQ_AnimFilterBase_G.txt`).
   - 0x008EC050's `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` is EQ at both of its candidates, so it is harmless.
   - The witness stage was then run alone for uMB / uHB and passed.
5. **Derived slot lines:**
   - The agent's 4 uTD lines (CGlobal_ToggleTimeDisplayScript RegisterMain / Main / Init / OnPersist) are applied
     (`DERIVED_TABLE_CHANGES_applied.tsv`). Each is its target's own self Leaf and a PDB spelling; there are 0 tracker moves after them, and
     multi-target lines stay at 21.
   - The derive step's uMB (1) and uHB (5) lines are all `??_E` and are not applied (`DERIVED_TABLE_CHANGES_held.tsv`).
6. **uTD link census caveat:** the agent's unique unresolved-set diff ran with LINK set and is unverified. Instead, every relocation of both
   uTD objects resolves to a landed or bound target (agent `wsweep.txt` 0 missing, `relocs.txt`), and the landing's witness and pk pass.
   The agent proposed renaming 0x00EED030's file (`global_...` → the class name). That is not done here and is queued.

## Table changes
- reloc_bindings: none deleted or respelt. Only the 4 derived adds above, all to existing selves. Nothing changes for account B except the
  new header (claimed; add-only).

## Coordinator checks
- land_check, run with `session_kit/run_template.sh` and a t3_restore hook:
  - pre: 4 / 4 PASS;
  - lander: 2 + 6 + 1 + 7 landed, 0 held, multi-target 21 → 21;
  - tracker: exactly the 2 expected moves;
  - pk / witness: uTD and uCT PASS; uMB and uHB as in ruling 4.
- New header: engine/NCreatureMode_CModeHoverBase.h had no landed includer before this landing, so no includer proof was needed.

## Open (queued as `PRIORITY beh69`)
- 0x00742290's made-up self and binder;
- the 8 nB1 script Allocs (0x00EE90A0 +7);
- the new row 0x00743DB0;
- 0x008E3720;
- the header requests engine/CGlobal_ToggleTimeDisplayScript.h and engine/CExpression_PickpocketScript.h (AGENT_HEADER_REQUESTS.tsv);
- the 0x00EED030 file rename;
- the 4 new scaffolding emitters (DEBT);
- the about 21 rows that still model CModeHoverBase locally;
- the older beh66..beh60 lines.
