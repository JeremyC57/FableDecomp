# runs/standbase (agent BEH, round five, 2026-12-06): T3 nf314, the CModeStandBase in-place unit

land_scripted run dir, 23 rows, one unit (`standbase`). Lands before runs/modeunits.
- **Owner:** 0x00861E00 CModeStandBase::CModeStandBase, `??0CModeStandBase@@QAE@PAVCThing@@@Z` -> `??0CModeStandBase@@QAE@AAVCThing@@@Z`
  (Ego_r.pdb + FableWin.pdb). Its call to 0x0073EAC0 is unchanged (passes `&parent` to the row-local `CModeBase(CThing*)`).
- **Binders (22):** every landed object that binds the PAV spelling, from the round-four census (111 landed rows naming 0x00861E00 /
  0x0073EAC0 compiled at HEAD, each relocation resolved to its retail target). The 23rd binder nf314 counts is 0x00740340, which moves in
  runs/modeunits (its TABLE_CHANGES delete the PAV line, witness 0x00740340).
- **Edit:** rename inside each row-local CModeStandBase model (`CThing*` -> `CThing&`, the call passes `*x` / `x`); each row has a `// Naming` line.
- No table change in this run (the only PAV line is witnessed by 0x00740340); no catalog relabel; no descriptive line.
- The stand-in spellings `??0CBase_00861e00@@...` (11 rows outside both runs) and `??0CModeBase_00861e00@@...` (6) are other spellings; unchanged.

**The CModeBase half (0x0073EAC0, T3 nf298) is held** (round four's runs/basectors is withdrawn). nf298 asks for a port onto
engine/CTCCreatureModeManager.h. The owner port works: `$A/port/src/0073eac0.cpp` defines
`CTCCreatureModeManager::CModeBase::CModeBase(CThing&)` on the typed view (FABLE_RETAIL_CTCBASE, _CMODEBASE_CTOR, _DRAGONBASE_LIFETIME_PASS29,
the CAnimFilterOfGroup inline ctor), strict headers + strict leaf RELOCATION_MATCH PASS with no WARN (HEAD: HEADER_POLICY). Its 15 binders
were not ported this round (budget). Measured cost: each binder's row-local CModeBase model goes, the derived class then inherits the
header's virtual dtor and pure GetType, so its vftable COMDAT and implicit `??_G` / `??1` copies change and need pk_all EQ checks; 7 of the
15 binders also have a wrong own self (`??0CModeKnockedDown@@QAE@PAVCThing@@@Z`, CModeIntangible / CModeDragonFlying / CModeDragonStrafe /
CModeHoverBase `PAVCThing`), so porting them is a full respell unit each; 0x0073FDB0 (nf455, needs a CAnimFilterOf2Groups inline-ctor
opt-in) and 0x008D9220 / 0x008D92C0 (nf310, the EConversation enum port) carry their own T3 port lines. The owner cannot land alone: its
binders would bind a spelling no row defines.
