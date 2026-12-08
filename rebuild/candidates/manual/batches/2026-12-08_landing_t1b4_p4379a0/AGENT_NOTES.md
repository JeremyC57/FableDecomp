# Agent T1B4 notes (2026-12-08)

## Count
9 rows graded: 7 matched (all RELOCATION_MATCH + test PASS, strict headers + strict leaf), 2 held.
- run p4379a0: 0x004379A0 respelt `?Run@T@@QAEXXZ` -> `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ` (lcrest PASS).
- batch b1: 0x0062B8E0 CWorld::EAControlledCreatureUnsheatheMeleeWeapon (/GS). LANDS AFTER p4379a0.
- run p0d72160: 0x00D72160 ctor ported to `??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z`;
  0x00D728D0 (??_G) and 0x00D728F0 (??1) made thin `#include` rows of the ctor row (R57-1 Option S; ruling R-T1B4-1). lcrest PASS.
- batch b2: 0x00D720E0 CHTG_Audience::Alloc (in-class form). LANDS AFTER p0d72160.
- batch b3: 0x00D32630 CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher (656 B). Independent. 5 NEQ COMDAT copies (4 shared with landed 0x00D321C0; ReleaseData 0x007E70E0 new): see b3 README.
- held: 0x0062CBB0, 0x0062D190 (two new spellings each; HELD.tsv, sources in held/).

## Landing order
p4379a0 -> b1; p0d72160 -> b2; b3 any time.

## New header macros (add-only, hdrcheck2 =same for every existing macro)
- engine/CPlayerGui.h: FABLE_RETAIL_CPLAYERGUI_ONEVENTUNSHEATHEWEAPON_DECL (run p4379a0).
- engine/NPlayerGui_CDrawTargetInfo.h: FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_UNSHEATHE_DECL (run p4379a0; outside the grant, HEADER_REQUESTS.tsv).
- engine/CQ_HangingTreeGoodScript.h: FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS (run p0d72160; full nested CHTG_Audience).

## Recipes
- Quick compare: `OVL=<overlay> bash $A/t2/cmp.sh <src> <leaf> <addr> <len> [flags]` (EQ or diff; o.txt / r.txt in $A/scratch).
  For a shadow root call `FABLE_ROOT=$A/shadow FABLE_HDR_OVERLAY=... python3 $A/t2/clc.py` directly (env.sh resets W).
- Strict batch grade: `OVL=<overlay> bash $A/t2/grade.sh $A/batches/bN bN` (needs addrs.txt, rows.tsv, src/<addr>.cpp + _test.cpp, and the
  same two files in $A/src); then `python3 -B $A/t2/relsym.py $A/batches/bN $A/lvw_bN`.
- Runs: DEF59 toolkit in $A/tools (mkrun.sh, grade_run2.sh, lcall.sh, lcrest.py); thin rows grade on the symlink shadow
  ($A/tools/mkshadow.py -> $A/shadow).
- 0x00D32630: when the MovieBase dtor is expanded at exit pads but called (0x006E7B80) at the normal end, wrap a closing
  `{ #pragma inline_depth(0) return; #pragma inline_depth() }` (landed 0x00D73F40 / 0x00D33280 device): 638 -> EQ 656.

## Not attempted
The other 20 larger rows. 0x0062A180 surveyed: 1492 B, /GS, 36 callees; six CWorld-TU anonymous-namespace action ctors
(0x0062DAD0 / DBC0 / DCA0 / DD80 / DE60 / DF40) and their dtors (0x00628F10..0x00628FB0) are unbound in reloc_bindings, plus 0x00581D8E.
