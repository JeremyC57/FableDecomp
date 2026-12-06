# Agent DEF14 (2026-12-06): the def lane after DEF13 (worktree $S/w23/wt_DEF14, HEAD 1a7e028c2c)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/tvb | 0x0067D6B0 TransferVectorOfSubComponents<CBlurredAttitudesDef> PORT + 0x0067C520 owner R1 form + 0x0067C4D0 thin (comment) + HEADERS CBlurredAttitudesDef.h (add-only IMPLICIT_CTOR) + TABLE_CHANGES delete | READY with RULINGS 1 (the def13_ctl ruling-1 ??4CDefClassBase copy): RM PASS strict x3, census 0 new variant, relsym 0, vtgate2 OK x3, hdrcheck2 =same, includers 4/0, s_unit OK, tracker = EXPECTED (1; measured with all six run rows), lcrest PASS |
| runs/feG | 0x00431E40 ??_GCFrontEndDef Option S thin row of 0x00433080 + HEADERS CFrontEndDef.h (unused CTOR_DECL block removed) | READY: RM PASS strict, the ??0CFrontEndDef NEQ copy gone, census 0 new variant, vtgate2 OK, includers 8/0 (hdrcheck2 CTOR_DECL=DIFF: the removed macro), s_unit OK, no move, lcrest PASS |
| runs/ormG | 0x0067C3B0 ?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ respell (T3 nf324 port) + 0x0067C570 ??_GCOpinionReactionManagerDef respell, thin of 0x00679560 | READY with RULINGS 2-3: MATCH + RM PASS strict, census 0 new variant, vtgate2 OK (with 0067c3b0 landed first), s_unit OK, tracker = EXPECTED (2), lcrest PASS (nf324 released for the check) |
| batches/b1 | 0x0062AA70 / 0x0062AB00 CWorld::EAControlledCreatureStop/StartSneaking (new rows; bind ?IsAbleToSneak@CTCStealth@@QBE_NXZ) | MATCHED (RM PASS strict x2, bytes 0 diffs, pk 0, vtgate2 OK, relsym 0) pending HEADER_REQUESTS 1-2 (two CCreatureAction_*Sneaking.h ctor opt-ins, outside the DEF set) |
| batches/b2 | 0x00404C70 NUISystem::CIME::ProcessWinMessage (new row) | READY: RM PASS strict, bytes 0 diffs, pk 0, vtgate2 OK, relsym 0, no header change |

9 rows (6 run rows, 3 new). Not run: HELD.tsv (0x0062CBB0, 0x0062A180, 0x013B8A98 / 0x013B8AAC, rest of the R1 list). T3: ormG's 0x0067C3B0 is the nf324 line's
own port (land_check pre holds it until released; lcrest with the release PASS); feG's 0x00431E40 is the binder named in the nf311 0x00414EA0 line (column 4
only, land_check does not hold it) and this run is that port for it. No other run row is in T3_PORT_QUEUE.tsv. I ran no git command and wrote only under $A.

**Landing order:** tvb (HEADERS/ first, TABLE_CHANGES delete, then 0067c520 before 0067c4d0, 0067d6b0) -> feG (HEADERS/ first) -> ormG (relabel.tsv +
CATALOG.tsv; 0067c3b0 before 0067c570; release T3 nf324) -> b2 (new row) -> b1 (after the header grant; HEADERS/ first). Independent otherwise. After tvb +
ormG + feG every `PRIORITY def15` line closes except 0x0067D6B0's own second spelling (the 0x00679740 binder, NAME_FIXES 1 / HELD follow-up).

## Findings / recipes
- **The R1 implicit ctor decides inlining in callers' COMDATs.** With CBlurredAttitudesDef's declared ctor, the resize(n) COMDAT of a TU that does not define the
  ctor calls ??0 out of line (84 B); retail's 0x0067D610 (151 B) inlines the implicit ctor. The add-only `#ifndef FABLE_RETAIL_<CLASS>_IMPLICIT_CTOR` around the
  declaration (assert pinned at its old line) is the R1 form; the owner 0x0067C520 then drops its `{}` definition with an object symeq-identical symbol for symbol.
- **0x0067D6B0 was the header's listed instance:** CPersistContext.h's FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS body matches it at /O2
  with the owner's define set (no `#pragma optimize("s")`, no /d2inlS flag).
- **CIME::ProcessWinMessage reads gIME.IsInitialised in place** (retail inlines Get()): the row declares `extern NUISystem::CIME gIME;` (the bound
  ?gIME@@3VCIME@NUISystem@@A) and the static member reads the private field. The brief's "SDK names with descriptive lines" for the ImeUi callees is stale:
  both are landed C++ rows under Ego_r + FableWin names, so no DESCRIPTIVE_NAMES line.
- **Sneaking handlers:** the LearnExpression 0x0062A9C0 form with IS_THING_ALIVE (FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30) and PeekTC<const CTCStealth>
  (FABLE_RETAIL_CTCSTEALTH_STATTYPE; the const LowerBound 0x004365B0); StartSneaking adds the inline IsSneaking (FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE). First try.
- gen/ = DEF13's set retargeted (agentDEF14, wt_DEF14, DEF14 claim). land_check pre on ormG: lcrest.py honours REL=<T3 tag> to release a T3 line the run ports.
- Tracker (trk/r3: all six run rows + reloc_bindings less the tvb TABLE_CHANGES line) v base: exactly 0x0067D610 split_fixable -> agree_pdb, 0x0067C3B0 / 0x0067C570 rtti_identified -> agree_pdb. b1 / b2 vland logs carry no WARN / RELOC_IDENTITY / HEADER_POLICY line.
