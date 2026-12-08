# BEH64 run nWA (batch form, R56-2): new tier-1 0x00744160 ?Alloc@CModeWalkInAllDirections@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (lands AFTER uHN and uHS)
- 51 bytes /O2: operator new(0x44), null test, the inline user-declared ctor (FableWin ??0CModeWalkInAllDirections@NCreatureMode@@QAE@AAVCThing@@@Z; retail's
  out-of-line copy 0x00743DB0 has no row) expanded: call 0x008EAC40 (uHN's PDB self), vptr 0x012687AC, CAnimFilterNoGroup Filter vptr 0x0122FFDC at +0x40.
- Model: CModeHoverBase / CModeWalkInAllDirections declared in the row on the typed CModeBase view (uHN's CModeHoverBase plus its out-of-line dtor 0x00743D40);
  Filter from engine/CAnimFilterNoGroup.h (FABLE_RETAIL_CANIMFILTER). No header changed.
- TABLE_CHANGES (1): add ??_7CModeWalkInAllDirections@NCreatureMode@@6B@ -> 0x012687AC, witness the Alloc (R58-3 census in evidence/CENSUS_vftables.txt: no landed
  object names or emits it).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN (logs/vland_strict.log). relocsym2 OK (operator new, the base ctor, the two vftables);
  objcheck9 bad 0 of 1.
- pk_all (--row-length 51; worktree PK_post.tsv and main HEAD bindings logs/pk_main.txt): EQ 2 / NEQ 0 / NOADDR 7 (??_GCAnimFilterBase EQ_AMBIG, EQ at 0x00834CD0).
- vtgate2 with uHN + uHS applied (logs/vtgate2.txt): ??_7CModeWalkInAllDirections@NCreatureMode@@6B@ 16 / 16 OK (slot 0 ??_G bytes EQ 0x007441A0). Two BAD notes,
  both shared-header pick-any copies: ??_ECAnimFilterBase (symeq-identical to HEAD's 0x0073FC10 copy, 2bac4ed7ec7e) and ??_ECAnimFilterNoGroup
  (??_GCAnimFilterNoGroup symeq-identical to landed 0x00830F20's copy, 2bac4ed7ec7e). Without uHS, slots 12 / 14 are BAD (their targets' made-up selves).
- Combined sim uHN + uHS + nHN + nWA (work/uHov): tracker moves = uHN's 3 + uHS's 4; 0 rows miss a pair.
- Its ??_G copy calls ??1CModeHoverBase@NCreatureMode@@UAE@XZ (0x00743D40, landed self QAE: NAME_FIXES) and is unbound (0x007441A0's self is made-up: NAME_FIXES).
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
