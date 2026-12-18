# Kit P2_HP_3: CScriptBase::IsActiveThreadTerminating loses its seven stand-in binder spellings through header ports, 7 rows, 1 tracker move

Producer P2 (PLAN6, lane C units), queue unit batch:P2:R2:007 (order 72), owner directive 2026-12-18 "header ports, tool first, then
hand ports" (EXTRA_RULES). Built at 28296d528c with `respell_batch.py prep` / `build --headers`.

**Tool first.** `hport.py plan` / `run` on unit 72 (tools at ad51060b2b) made 19 decisions and ported one record unattended. That record
is kit HP_R2U72P2P2_1 (0x00CBE2FF IsDistanceBetweenThingsUnder, 1 move), gated separately. For 0x00CB7940 the tool ported 6 of the 7
binders, and the record stayed split: 0x00D00FD0 came back `header_include: class_not_defined_under_prelude`. This kit keeps the
tool's six (brebind, unchanged) and ports the seventh by hand.

**0x00CB7940 CScriptBase::IsActiveThreadTerminating()** (binders 0x00D00FD0, 0x00DA2490, 0x00E37CF0, 0x00ED57E0, 0x00ED7C70, 0x00EDBC30, 0x00EFAFC0).
- Each binder includes engine/CScriptBase.h under FABLE_RETAIL_NSCRIPT. It calls
  `reinterpret_cast<CScriptBase*>(this)->CScriptBase::IsActiveThreadTerminating()` in place of the local script-class (or
  `CScriptBase_Retail`) stand-in member. Four of them were spelled `QAEEXZ` (an unsigned char return) and three `QAE_NXZ`.
- 0x00D00FD0 CQ_BanditCampScript::WatchForCostume (hand): the row already defines FABLE_RETAIL_NSCRIPT just before its
  engine/CGameScriptInterface.h include. brebind refused to place its include there (the refusal does not say more). The hand
  port puts the CScriptBase.h include after the row's own define and include, drops the local declaration, and qualifies the nine calls.
- The header already declares the member (no header edit).

**Header census.** No header changes. The rows' new includes are their own edits, all proven (objeq_rename, with lmap's `$L` renames).
The tracker check matches (1 move).

**Addresses taken.** 00cb7940 (binders 00d00fd0, 00da2490, 00e37cf0, 00ed57e0, 00ed7c70, 00edbc30, 00efafc0) (lane C / P2).

**Moves (1).** 00cb7940: split_fixable -> agree_pdb.

**Left in the unit (measured, not staged).**
- 0x00CB7E50 CScriptBase::AddSpawnedFunction: 3 of 10 binders port, and the rest fail to compile on engine/CScriptBase.h.
- 0x00B80940 (2 binders, compile errors).
- 0x00B87870: binder 0x00B88ED0 calls a non-public member of CEngineScreenEffectDisplacementRenderer.
- 5 records with STL-template binder targets.
- 6 records whose binder rows are reserved for other producers.
- 1 data record and 2 with name evidence too thin (refused by plan).

## Landing
- Queue subject: `land: P2_HP_3, CScriptBase::IsActiveThreadTerminating loses its seven stand-in binder spellings through header ports, 7 rows, 1 tracker move (PLAN6 kit P2_HP_3)`
- Body: `Seven NScript binder rows include engine/CScriptBase.h and call the PDB member in place of their local script-class or CScriptBase_Retail stand-ins. Tool first: hport ported six binders, and the seventh (0x00D00FD0, include placed under the row's own FABLE_RETAIL_NSCRIPT define) is a hand port. No shared header changes. Built at 28296d528c: 1 move to agree_pdb.`
