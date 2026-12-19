# STATE_LF2 — final at STOP (owner order 2026-12-19 08:00)
Producer LF2, link-first naming. Scope: HOLDS.tsv group 3 (84) + group 2 >= 0x00900000 (559). The earlier running log is in /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/STATE_LF2.history.md.
Env: source /tmp/claude-0/s/998039617953/scratchpad/p9_lf2.env. Kits go out to $FABLE_KITS_OUT=/tmp/claude-0/s/998039617953/scratchpad/codex_review/kits. Kit sources are in /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/kNN. To build a kit: reset $W=/tmp/claude-0/s/998039617953/scratchpad/wt_mc1
(git reset --hard, clean, fetch origin FullDecomp, checkout FETCH_HEAD), then `python3 -I -B /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/tools/mkkit.py kNN/spec.py $FABLE_KITS_OUT/<KIT>`,
then `bash kNN/post.sh`, then `bash /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/tools/gate.sh <KIT>` (log /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/gate/<KIT>.log), then `bash /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/tools/finish.sh <KIT>`.
After that, check FILES column 6 freshness and hand back.

## Done (GATES_PASS, handed back, committed and queued by main)
INPUTDX_1, QUESTCOUNTER_1, DSACCEL_1, CHARGING_1, CRATE_1, SCRIPTTHING_1. Their kits are in $FABLE_KITS_OUT/LF2_*. The source dirs k1-k5 are deleted; k6 to k9 are leftovers of CRATE/SCRIPTTHING, safe to delete.

## IN PROGRESS: LF2_SYSMGR_1 (src /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k10, kit $FABLE_KITS_OUT/LF2_SYSMGR_1, built at an older head)
- Rows:
  - 009a5a30: a5a30.cpp, RELOCATION_MATCH.
  - 009f4e20: f4e20b.cpp, the shared-header port of CInputManager::SetHasInputFocus, MATCH. It respells NotifyFocus: TABLE_CHANGES deletes NotifyFocus.
  - 00a5fa70: fa70.cpp, MATCH, plus a DESCRIPTIVE add (wchar mangling).
- Header opt-in: k10/hdr_im.h, CInputManager.h FABLE_RETAIL_CINPUTMANAGER_SETHASINPUTFOCUS.
- Gate history: gate 1 stopped at step 4 (HEADER_POLICY on 009f4e20; the old row used local CMouse/CKeyboard/CJoystick/CInputManager models). Fixed by f4e20b.cpp.
  Regate b1tg2ge4m was STOPPED by me at the STOP order. It never got a gate slot, so there are no results.
- Clears HOLDS 009a5a30 and 00a5fa70.
- Next: rebuild at a fresh head (mkkit + post.sh), gate, finish, hand back. No known blockers.

## PLANNED (kit sources ready, every row probed in sbx; none built or gated at the current head)
### LF2_WLCTOR_1 (src /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k11; a stale kit exists at $FABLE_KITS_OUT/LF2_WLCTOR_1, so rebuild it)
- 008bcb80: respell PAV->AAV to `??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z` (Ego_r 0x008F51B0 + FableWin 0x02A1EB60).
  Row bcb80b.cpp, a shared-header port, RELOCATION_MATCH.
- Caller 007a2640: a2640.cpp, `(*m_cbpPlayer.Get())` x4, RELOCATION_MATCH.
- k11/hdr.h: the VM_CTOR declaration becomes a reference.
### LF2_CPTRCTOR_1 (src /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k12)
- Six explicit instantiations of CCountedPointer<T>::CCountedPointer(T*), all RELOCATION_MATCH:
  | Row | T | Proof |
  |---|---|---|
  | 0065e1db | CVillageTaskPickCrops | FW 0x0216DA72 |
  | 0065e25a | CVillageTaskTorch | FW 0x0216DBDD |
  | 0065e29d | CVillageTaskHorn | Ego_r 0x0069F5CC + FW 0x0216DCCE |
  | 007374f0 | CCombatAbilityData | FW 0x02506DF0 |
  | 00b2e340 | CGraphicBankStateBlock | FW 0x02D8ED80 |
  | 00ba7cf0 | CEngineSimulationBase | FW 0x02E86190 (stays mine per coordinator; not CX1) |
- The three 0065e* rows keep `#pragma optimize("s",on)` plus an Inline-budget line. Without it the result is DIFFER(78v62).
- Coordinator ruling: no pilot slots needed. Fill the README `__GATE__` placeholder and report the LNK2005 count.
- Watch: wrong_bindings shows pick-any copies in the caller objects 0065b854 / 0065be6c (both also optimize "s": fine) and 007355f0 / 00b2d330 / 00b2c4e0 (/O2, no "s").
  If step 5 or 6b reports an NEQ copy for 007374f0 or 00b2e340, use route B: a strong specialization plus DECL_ONLY in the copy rows.
### LF2_WEATHERMASK_1 (src /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k13)
- 00b50c80: respell J->K to `?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z` (Ego_r 0x009F21E0 + FW 0x02D39AF0). b50c80b.cpp, MATCH.
- Binder 00bb6b50: bb6b50b.cpp, RELOCATION_MATCH. The stand-in body is removed, and the mask is passed as a temporary. A named local gives DIFFER(136v136).
- Header opt-ins:
  - k13/hdr_wm.h: CWeatherMask.h FABLE_RETAIL_CWEATHERMASK_CTOR, assert AT(17).
  - k13/hdr_ewr.h: CEngineWeatherRenderer.h FABLE_RETAIL_CENGINEWEATHERRENDERER_ADDWEATHERMASK.
### LF2_GAMEMAP_1 (src /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k16)
- 00a3f900: respell `?GetFlagsAt@CGameMapInterface@@UAEJMM@Z` to `?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z`. RELOCATION_MATCH.
  DESCRIPTIVE replace, basis one-source:fablewin-tpi-base-override.
- Clears HOLDS 00a3f900 and the U_vslot unresolved.
Gate order: SYSMGR, WLCTOR, CPTRCTOR, WEATHERMASK, GAMEMAP. Run reserved.py on each kit first (`--kit`).

## Holds (for the fable run)
- 009107b0 GetPBestThing, through binder 00942d40 (stand-in body). Six attempts, sources in /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k14:
  1. Declaration-only template: frame 0x1c vs 0x18.
  2. vA: temporary CCharString.
  3. vB: filter/compare temporaries. Frame OK; residue at 0x011A: the C3DVector copy interleaves loads/stores where retail does load-all, and the &marker push lands between.
  4. vC: all temporaries.
  5. vB + LIBPK_IMPLICIT_COPY.
  6. vB + ORIGINAL_COPY_FORMAL.
  Closest: vB, with 7 non-call lines differing.
- 009d2a40, through 00ac85d0: declaration only gives DIFFER(183v165) (IPA-like). One attempt only, not a formal hold. Source in /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/k15.

## NAME_FIXES (respellings proven; all carried inside the kits above, none pending outside)
- 009f4e20: NotifyFocus -> `CInputManager::SetHasInputFocus` (k10).
- 008bcb80: PAV -> AAV ctor (k11).
- 00b50c80: AddWeatherMask J -> K (k13).
- 00a3f900: GetFlagsAt -> GetAtmosphereIndexAt (k16).
- 00ba7cf0: `??0CCountedPointer_00ba7cf0@@QAE@PAUCObject@@@Z` -> `??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z`. The other five CPTRCTOR rows are similar (k12).

## Only-in-head / survey notes
- Group 2 >= 0x900000 has 659 wrong-binding lines: 508 pickany (pilot-bound) and 142 strong.
  - About 130 of the strong lines are same-TU TU-mate stand-ins (they need Option S / same-TU work).
  - 12 are cross-TU:
    - 00b50c80: fixed (k13).
    - 009107b0: held.
    - 009d2a40: IPA-like.
    - 0091a670 / 0090e090 / 00a5e900: targets are folded or stand-in selves.
    - 00a5d4d0 / 00cde280: stand-in targets.
    - 004fe630 LoadFromFile and 00a90fc0 / 00a91390: need full ports of legacy rows.
  Extracts: /tmp/claude-0/s/998039617953/scratchpad/p9_lf2/g2.tsv, g2_by.tsv, g2_wb.tsv, g3.tsv.
- Group 3 (84): mostly anonymous-namespace or C-static targets called from other row objects. Pilot-bound / same-TU.
- HOLDS triage:
  - 0084fea0 / 00c5c360 / 00544c10: cosmetic, not link-breaking.
  - 00c087b0 / 0084fd10 / 0084fbf0: plan5-reserved.
  - 00c0f440: CX1.
  - 009a6610 / 009a64b0: link-breaking, but they need a full shared-header port of the 297-line local CSystemManager model. The Initialise self is also misspelled:
    the PDB has `?Initialise@CSystemManager@@QAE?AW4ESystemCode@@PBVCSystemManagerInit@@@Z` (pointer param), which is unresolved from GFMain.
  - 0048bc40 / 004c7930: inline_comdat (pilot-bound).
- The strict regrade (step 4) rejects any owner row with a local class model where engine/<Class>.h exists. Port every owner before gating.
- sbx (/tmp/claude-0/s/998039617953/scratchpad/p9_lf2/sbx/rebuild/include is a real copy) has my header edits: CInputManager.h, CCreatureAction_BuildUpWillLightningSpell.h (backup k11/hdr.sbx.bak), CWeatherMask.h, CEngineWeatherRenderer.h.
  The kit hdr_*.h files are the source of truth.
- Pilot slots used: 3-6 (0x00660848, 0x00658301, 0x00F06370, 0x00D9D8F0).
- No RETAIL BUG found.
- wt_p2 shows a modified pipeline5/p5cfg.py. It is NOT mine (I treated wt_p2 as read-only).
