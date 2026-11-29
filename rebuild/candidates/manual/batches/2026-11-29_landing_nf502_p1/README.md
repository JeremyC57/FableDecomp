# NF502 p1 landing (2026-11-29): the scope route pilot, 8 rows

The hand-back is in `pending/2026-11-29_nf502_handback/`: NOTES.md, SCOPE.md, ANCHOR.md, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, tools/
(`scope502.py`, `gen502.py`, `anchor502.py`), tracker/ (the anchor and chain-rule patches, landed in their own commits). The rulings are
R502-1..7 in BRIEF_NF_BATCH.md.

## Landed (land_scripted, 9 accepted, 1 held by the coordinator)
Route scope (R499-5): the row's local class model moves into the namespace its PDB spelling names, with no access edit and no caller
(the compiled census found only the self). The choice of namespace over outer class is written in each row (R502-3).

| Address | New self |
|---|---|
| 0x006E1B40 | `?GetCurrentOrientation@CParticleEmitter@NParticleEngine@@QBE?AVCRightHandedSet@@XZ` |
| 0x009C7EF0 | `?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z` |
| 0x00CEF550 | `?CheckBarrowFieldsGuards@CGameflowScript@NScript@@QAEXXZ` |
| 0x00CEFCC0 | `?Tutorial_CombatMultiplier@CGameflowAssistanceScript@NScript@@QAEXXZ` |
| 0x00E1F3A0 | `?EscortTrader@CQR_EscortTraderScript@NScript@@QAEXXZ` |
| 0x00EE71A0 | `?HilightGuildTeleporter@CV_TrophyDealerScript@NScript@@QAEXXZ` |
| 0x00EFF1C0 | `?AddQuestsToGuild@CTonyTestScriptsScript@NScript@@QAEXXZ` |
| 0x00EFF930 | `?ShowTargetedThingsHealth@CShowTargetedThingHealthScript@NScript@@QAEXXZ` |

**Held: 0x00AC85D0** `CollapseSegments` (R502-2). Its pk shows one NEQ copy, at 0x009D2A40 (`??0CByteArray@@QAE@KABEABUSAllocator@@@Z`),
and that copy is leaf-referenced on HEAD and new alike. The ruling lets a strict-debt row count as "not worse" only when its NEQ copy is
not leaf-reached, so the HEAD source was restored. The hold is in `pending/2026-11-29_research/HOLDS.tsv`.

## Gates
**NF502's:** vland HEAD = new; objgate ALL_EQ under exactly the renames, `.drectve` equal, COMDAT set unchanged; name_gate NO_WORSE
(R499-3b); pk 0 new NEQ; `??_7` / `??_G` definer sets HEAD = new with a planted control (0x00EFF930 defines `??_7CScriptThing@@6B@` on
both sides); the callee check, differential; the old-spelling census (self only) and a new-name census.

**The coordinator's, on the landed tree:**
- rows.txt = ACCEPT, and every `orig/` copy equals HEAD before the landing.
- vland `--recheck-landed`: 2 MATCH, 7 RELOCATION_MATCH, all PASS (before the hold).
- defcheck: the absolute callee check (every call bound at an agree_pdb address equals that address's self). None bad. The rows'
  data references are unchanged from HEAD: objgate shows only the self renamed.
- r449d strict: 2 PASS -> PASS (0x009C7EF0, 0x00E1F3A0) and 6 HEADER_POLICY -> HEADER_POLICY with the same warning set. Those 6 are booked
  in DEBT_BY_CLASS.tsv as `strict_header_policy` (R502-2).
- **Catalog:** 8 Module relabels to the PDB scope (RHP6-7), in build_candidates.ps1, the manifest and auto-re-candidates. File names
  are unchanged.
- **Tracker** against the pre-landing status, with the hold applied: exactly 8 split_fixable -> agree_pdb, 0 other changes.
