# runs/pca -- 0x008B7F80 CCreatureAction_PlayCombatAnimation ctor respell + every wrong binder (T3 nf297 entry 3; agent BEH7 on BEH6's run, wt_BEH7 698a071f5a)

Rows (rows.txt): the owner 0x008B7F80 (BEH6's row, unchanged) and the three binders nf297 left as T3: 0x009091D0, 0x009092C0, 0x009093F0.
After the run 0x008B7F80 has ONE spelling, `??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z` (Ego_r.pdb
0x008F0D10 + FableWin.pdb), and the tracker moves it split_fixable -> agree_pdb (EXPECTED_MOVES.tsv; the only move).

- **Owner 0x008B7F80**: BEH6's respell (see BEH6 text below the line; unchanged source).
- **Callers** (`tools/callers.py 008b7f80`, retail E8 sites): 0x009091D0, 0x009092C0, 0x009093F0, 0x00909520, 0x009352C0, 0x00974AA0 (4 sites),
  0x00975BB0, and 0x00986A30 inside the unlanded BackAwayUpdate 0x00986830. 0x00909520 / 0x009352C0 / 0x00974AA0 / 0x00975BB0 already bind the PDB
  spelling (BEH6); this run ports the other three.
- **0x009091D0 WillEnflame::OnCreate**: Ego_r.pdb types CCombatSequenceBase::Target (+0x20) `CThingCreatureBase*` like Creature, FableWin.pdb's
  GetCreature / GetTarget return `CThingCreatureBase&`; the row-local model now says so (member type and inline accessor return types only, no
  layout change) and passes `true` (bool). The 0x008BB450 CastWillEnflameSpell call keeps the pointer spelling its landed self defines (`&GetCreature()`;
  that self is a separate respell, NAME_FIXES).
- **0x009092C0 / 0x009093F0 WillPhysicalShield(NonMelee)::OnCreate**: the row-local `struct CRetailString : CCharString` adapter (it only restored
  `CCharString(const char*, long = -1)`) is gone; `FABLE_RETAIL_CCHARSTRING` gives fable_string.h's own declaration, so both the 0x008B7F80 call and the
  0x008BB6F0 CastPhysicalShieldSpell call bind their Ego_r + FableWin spellings. That also completes **T3 nf293 entry 26** (0x008BB6F0: "binder
  0x009092C0 passes the stand-in CRetailString"): T3_PULL.tsv lists both queue lines.
- Selves of the binders unchanged (0x009092C0's self is `?OnCreate@CCombatSequence_WillPhysicalShield@@QAEXXZ`; both PDBs make it virtual UAE: NAME_FIXES, a
  vfptr change, not done here).

## Gates (evidence/)
| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict | 4 RELOCATION_MATCH PASS, 34 WARN | 4 RELOCATION_MATCH PASS, 31 WARN (CRetailString RELOC_NAME x2, CSoundPair gone) |
| vland strict | HEADER_POLICY x4 (row-local models) | HEADER_POLICY x4, 23 WARN v 24: not worse |
| leafcmp.txt | - | raw bytes EQUAL 97/97, 231/231, 290/290, 290/290; relocation offsets SAME; .drectve EQUAL; only the renamed callee spellings differ |
| pk_all --leaf (pk_head / pk_new) | 0 NEQ | 0 NEQ (one NOADDR fewer per PhysicalShield row: the CRetailString ctor copy) |
| table (TABLE_CHANGES.tsv) | - | 3 `delete` (the stand-in lines, witnesses 0x009091D0 / 0x009092C0); the PDB lines already exist (witness 0x00974AA0 / 0x008E0060) |
| tracker dry run (symlink shadow) | 008b7f80 split_fixable | agree_pdb (expected); 008bb6f0 split_fixable narrowed (CRetailString variant gone); no other record changed |
| land_check pre | - | screen OK; holds FAIL: 008b7f80 / 009091d0 T3 nf297, 009092c0 T3 nf293 = exactly the lines this run completes (T3_PULL.tsv). Stale checked by hand: orig/ and head/payload.json (src + test) equal repo HEAD |

---
BEH6's original text:

- Self `??0CCreatureAction_PlayCombatAnimation@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N@Z` (stand-in) ->
  `??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z` (Ego_r.pdb 0x008F0D10 + FableWin.pdb): owner and target are
  both `CThingCreatureBase&` (the `0` back-reference).
- The base call passes the target as the `CThing&` of 0x00857F30's PDB spelling `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`
  (Ego_r 0x00838C40 + FableWin; table line already present, witness 0x00906380: a duplicate pair, no table change). That needs the real
  CThingCreatureBase -> CThing conversion (nf297's blocker: the old model forward-declared both), so engine/CThing.h + engine/CThingCreatureBase.h come in
  with the retail macro set of the landed 0x00986060 (CTHING / CTHINGPHYSICAL / CTHINGGAMEOBJECT / CTHINGCREATUREBASE), and engine/CSoundPair.h /
  fable_string.h replace the local CSoundPair / CCharString. The action classes stay row-local (v00 model, as HEAD and the sibling 0x008B7FF0); a port onto the retail branch of
  engine/CCreatureAction_PlayCombatAnimation.h was not probed (DEBT: port_onto_header, vftable 0x0127A604 to be checked then).
- Callers (E8 scan, every landed one opened): 0x00909520 / 0x009352C0 (row-local) and 0x00974AA0 / 0x00975BB0 (the header) already declare the PDB
  reference spelling; 0x009092C0 / 0x009093F0 (CRetailString) and 0x009091D0 (pointer + long) are the nf297 T3 remainder.
- Old-spelling census: no landed source declares the 4-argument pointer ctor with a bool (0x0095B680 / 0x0092AFE0 / 0x008B7FF0 are the 3-argument
  0x008B7FF0; 0x009091D0 is the `J` variant, T3); the old self spelling has no table line. The tracker record narrows 4 -> 3 spellings (stays
  split_fixable: the CRetailString variant of 0x009092C0 and the J variant of 0x009091D0 remain, nf297 "Left (T3)").
- Holds: T3_PORT_QUEUE nf297 (line 359) names 0x008B7F80; this run is its "done-partial" remainder for the self (T3_PULL.tsv). land_check pre FAIL at holds.
- Unblocks BackAwayUpdate 0x00986830 (not authored here; see NOTES).
