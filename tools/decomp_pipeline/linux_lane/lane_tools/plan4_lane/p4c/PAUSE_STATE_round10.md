# Agent C PAUSE_STATE (PLAN5 round 10, 2026-12-17)

## State
Kits handed to main in round 10 (left in kits/<KIT>/; committed ones marked):
- P5C_NCM_1 (committed 3c2dd64e06): 5 moves.
- P5C_TCB_1 (committed 0a17bb382a): 5 moves.
- P5C_TCB_2 (committed 8164952489): 2 moves.
- P5C_HS_1 (committed ed24cc3096; gated at 8629f2786c): 15 rows, 12 moves.
  - 11 CTCHeroStats B6b selves, plus C7 0057ac29 HasMarriageInState (private ABE per Ego_r and FableWin).
  - Binders 00897b70 / 00897bd0 / 00897c30 declare it private, with friend CGameScriptInterface.
Worktree $S/wt_p4c10 has been removed.

## Next units
Coordinator ruling (after HS_1): do the CHeroStatsDef vector opt-in for 0057aad9 / 0057ab6a if it fits a kit of >= 5 moves with other CTCHeroStats rows; otherwise go to CUserProfileManager.
1. class:CTCHeroStats, the rest:
   - 0057aad9 / 0057ab6a: add an opt-in to engine/CHeroStatsDef.h typing RenownLevelCosts (+0xac) and RenownLevelMaxBoastingCrowd (+0xc4) as std::vector<long>.
   - 0057adb8: needs the GetSubDef<CHeroDef> template.
   - 0057b3e2: PeekTC.
   - 0057adf7 / 0057cb4b: type HousePositions (+0x160, vector<pair<const CRegion*,C3DVector>>).
   - B3 0057b26f / 0057c999, B6d 0057a5be, B6a 0057a6b8 / 0057ae53 / 0057bb8d / 0057bc6e.
   - Note: a kit needs >= 5 moves, so bundle these.
2. The brief order after that: CUserProfileManager, CBankFile, CThing, CPlayerGui, CTCVillage, ...
3. Then the 0x00BFD290 / 0x008E0780 riders, then the data records (_$E2 D1, C3/C1/D3).
4. LEFT from earlier units: NCreatureMode ??_G (needs ctor ports); CThingCreatureBase binder ports (00661ec0 / 00661ff0, B2-B5); X8b 00669640.

## Lessons (round 10)
- Port helper: hs/port.py ADDR BODY [defines] [inc:hdr] [noperso] [late]. It keeps the row's leading // comments and writes the macro prologue.
  - Use `late` (pragma after the includes) for rows using STL iterators. Otherwise pk_all fails with a NEQ pick-any copy (_M_incr vs home 0x0041C7A0).
  - PERSONALITY conflicts with APPLYBONUSITEMEFFECTS and HUD_STAMINA_PASS30 (GetFatness is declared twice), so use noperso for the def rows.
- Reading a def through CDefPointer operator-> adds `add eax,0DCh`. Use the raw pointer (CGAMEDEFINITIONMANAGER_HEROSTATSDEF) where retail reads in place. Use DEFPOINTERS + HUD_STAMINA_PASS30 GetPHeroStatsDef() for counted copies.
- A self respell is only agree_pdb once EVERY caller's spelling matches. Look at the tracker check / FINDINGS ("predicted no move"), then grep for callers.
- Assign-line targets taken from a binder can carry the wrong access (QBE vs ABE). Always check egor_pdb_names / fablewin_pdb_names.
- Set S explicitly in background commands ($S was empty once and the run had to be stopped).
