# IS_THING_ALIVE: one shared inline template, no strong copies

Compiled here: all 11 drafts match (0040dce0 MATCH, ten RELOCATION_MATCH). For the eight definers the own function has the same bytes and the same relocation names as at HEAD.
Call targets: 140 references of the ten other drafts, 0 BAD, 0 without home or binding.

## Name and form
- `template <class T> bool __fastcall IS_THING_ALIVE(const T& thing)`. Two instances: 0040dce0 <CThing*> (FableWin only: one PDB), 004cc340 <CIntelligentPointer<CThing> > (FableWin only: one PDB). Both rows carry these names already.
- Both homes are speed mode (21 and 36 bytes). The shared body is in engine/ThingAlive.h under FABLE_RETAIL_IS_THING_ALIVE.

## Header (header.patch: engine/ThingAlive.h, add-only, off by default)
- Five opt-ins FABLE_RETAIL_IS_THING_ALIVE_<x>_SPEED_OWNER, x = THING 0040dce0, CONSTTHING 00436380, CREATUREBASE 005c05c0, PLAYERCREATURE 0043dbd0, THINGPTR 004cc340.
- Why: VC7.1 takes the mode of a template instance at the end of the file, so in a size-mode row the shared template gives a copy with other bytes. An inline specialization between the pragmas gives the owner's bytes.
- The opt-in ends with optimize("", on). The row's own pragma must follow the include.

## Definers (all landed sources scanned; all 508 rows of the object index that hold one of the names compiled at HEAD)
- Strong, 0040dce0: 0047d9e3 0047e941 00788229 008e7040. Strong, 004cc340: 005c36c2 005c552c 00788229. No others: SR28's list is complete.
- Strong for a third instance, 00436380 <const CThing*>: 005b4eba. That row belongs to sheet GETDEF_CTHINGBASEDEF; the change is in for_GETDEF_CTHINGBASEDEF.txt.
- Pick-any but over ?IsAlive@@YA_NPBVCThing@@@Z, a made-up name without a definition: 00583a92 005be119. Cured here too.
- 24 more pick-any copies have other bytes than the home (compare.tsv, "open, optional"). They do not clash; the link is wrong only where it takes one of them.

## Callers
0040dce0: 82 landed callers, 121 sites. 004cc340: 84 landed callers, 166 sites. All use the right names; no caller needs an edit.

## Crossed names
- 007a91a0 is vector<CThingPhysical*>::_M_insert_overflow: its three landed callers say so (their names are in Ego_r and FableWin).
- 008258d0 is vector<const CThingPhysical*>::_M_insert_overflow: its caller 008266e0 (name in Ego_r and FableWin).
- Only the two homes change. 008258d0 now holds the name that 007a91a0 needs: land it first or in the same kit.
- 008258d0 is also a home row of HDR_OVERFLOW_1 (planned kit B_SH_DANGERSTATUS), which has no source for it. Take it out there, or land both homes there with these sources.
- Unlanded, no reference found: 007a92c0 and 00825fc0, the push_back of the two vectors (names in the PDB sets).

## Wrong spellings at sibling homes (seen, not worked on)
00932990 (004a88f0); 00658f41 0065935e 0065fbe1 0065ac83 0065c36e (004ab8f0); 0065c781 (0065d55f); 00933310 (0048c740). The home 004ab8f0 itself still has the stand-in name IsThingAlive_004ab8f0.

## Not done
Full gate, link step, row tests. Local class models of the rows stay, except CThing and CTCDPhysicalObstruction in 00788229; none is added.

STATUS: READY
