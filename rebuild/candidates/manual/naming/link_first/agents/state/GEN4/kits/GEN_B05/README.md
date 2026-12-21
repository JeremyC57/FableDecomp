# GEN_B05: 24 generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling

GEN3 batch of the generated-names tool, the pattern of GEN_PILOT_2 (landed 01082ec962) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence", the 2026-12-21 amendment, rulings 35870614a5 Q1-Q4 and "a callee can fix T"). Rows re-classified at HEAD after the last census refresh (87823cd6ef, census refresh 39), before the build; stems from the main-reviewed body-hash table. Built with `gen_kit2.py` (GEN2 / GEN3 scratch tool) over `respell_batch.py prep / build` at 2299a9b225.

**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling. GEN2 step 1 compared every body (masked, catalog size, callees checked) with every Ego_r / FableWin function and every named retail row: rows whose body is a known template member X<T>::m with T not determinable take the member as stem and basis `generated:link-only:template=X::m` (several keys: all listed, `*` = descriptive-only); rows where a caller, binder, typed member, same-instance run or a callee whose landed source names the instance fixes T went to the agent list; deleting destructors are held.

**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv, keyed on (family, masked-body hash, size): behavioural stems for bodies with no template match, the member name for template-member bodies. Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.

**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object (GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).

**Rows (24).** Shapes: c_cdecl 1, c_fastcall 1, free_fastcall 1, member:T 21.

- 0x00616870 `_Forward` -> `_ForwardCall_00616870` (c_cdecl; family `ForwardCall`)
- 0x00618F80 `?f@@YIPAHPAXHH@Z` -> `?resize_00618f80@@YIPAHPAXHH@Z` (free_fastcall; family `resize`)
- 0x008EBE80 `?Init@T@@QAEPAU1@H@Z` -> `?Construct_008ebe80@T@@QAEPAU1@H@Z` (member:T; family `Construct`)
- 0x00925390 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenRiseUp_ReturnFalse_00925390@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenRiseUp_ReturnFalse`)
- 0x009253A0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenRiseUp_ReturnTrue_009253a0@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenRiseUp_ReturnTrue`)
- 0x00925420 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenReturnToWater_ReturnFalse_00925420@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenReturnToWater_ReturnFalse`)
- 0x009254A0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenLowPoseInto_ReturnFalse_009254a0@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenLowPoseInto_ReturnFalse`)
- 0x00925540 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenLowChargeLoop_ReturnFalse_00925540@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenLowChargeLoop_ReturnFalse`)
- 0x009255C0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenLowAttackInto_ReturnFalse_009255c0@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenLowAttackInto_ReturnFalse`)
- 0x00925660 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenLowAttackLoop_ReturnFalse_00925660@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenLowAttackLoop_ReturnFalse`)
- 0x009256E0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenLowAttackOutOf_ReturnFalse_009256e0@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenLowAttackOutOf_ReturnFalse`)
- 0x00925760 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenHighAttackInto_ReturnFalse_00925760@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenHighAttackInto_ReturnFalse`)
- 0x00925800 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenHighAttackLoop_ReturnFalse_00925800@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenHighAttackLoop_ReturnFalse`)
- 0x00925880 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenHighAttackOutOf_ReturnFalse_00925880@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenHighAttackOutOf_ReturnFalse`)
- 0x00925900 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenRoarInto_ReturnFalse_00925900@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenRoarInto_ReturnFalse`)
- 0x00925990 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenRoarLoop_ReturnFalse_00925990@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenRoarLoop_ReturnFalse`)
- 0x00925A10 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_KrakenRoarOutOf_ReturnFalse_00925a10@T@@QAE_NXZ` (member:T; family `CCreatureAction_KrakenRoarOutOf_ReturnFalse`)
- 0x0094B330 `@Is_94b330@8` -> `@CallPredicate_0094b330@8` (c_fastcall; family `CallPredicate`)
- 0x00970310 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_SummonerCharge_ReturnTrue_00970310@T@@QAE_NXZ` (member:T; family `CCreatureAction_SummonerCharge_ReturnTrue`)
- 0x009703B0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_SummonerChargeSuccess_ReturnTrue_009703b0@T@@QAE_NXZ` (member:T; family `CCreatureAction_SummonerChargeSuccess_ReturnTrue`)
- 0x009703C0 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_SummonerChargeSuccess_ReturnFalse_009703c0@T@@QAE_NXZ` (member:T; family `CCreatureAction_SummonerChargeSuccess_ReturnFalse`)
- 0x00970410 `?Get@T@@QAE_NXZ` -> `?CCreatureAction_SummonerChargeSuccess_ReturnTrue_00970410@T@@QAE_NXZ` (member:T; family `CCreatureAction_SummonerChargeSuccess_ReturnTrue`)
- 0x009FD130 `?Set@T@@QAEXD@Z` -> `?SetCharMember_009fd130@T@@QAEXD@Z` (member:T; family `SetCharMember`)
- 0x00A8DEE0 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00a8dee0@T@@QAEXH@Z` (member:T; family `DoNothing`)

**Families.** `?Get@T@@QAE_NXZ` x18; `?Init@T@@QAEPAU1@H@Z` x1; `?Hook@T@@QAEXH@Z` x1; `?Set@T@@QAEXD@Z` x1; `?f@@YIPAHPAXHH@Z` x1; `@Is_94b330@8` x1; `_Forward` x1. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (template rows: `generated:link-only:template=...`) (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.

**Moves.** EXPECTED_MOVES.tsv: 24 rows -> generated_linkonly (predicted, and checked with the tracker on the worktree with the kit's lines applied).



**Left.** 0 (LEFT.tsv).

## Landing
- Queue subject: `land: 24 generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (CCreatureAction_KrakenHighAttackInto_ReturnFalse, CCreatureAction_KrakenHighAttackLoop_ReturnFalse, CCreatureAction_KrakenHighAttackOutOf_ReturnFalse, CCreatureAction_KrakenLowAttackInto_ReturnFalse, ), 24 rows, 24 tracker moves to generated_linkonly (GEN kit GEN_B05)`
- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at 2299a9b225.`
