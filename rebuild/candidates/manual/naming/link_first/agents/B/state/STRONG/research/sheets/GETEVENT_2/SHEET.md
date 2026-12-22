# GETEVENT_2: the four CTCEntityEvents::GetEvent instances left after the pilot (OPEN_1 findings 16-19), for kit B_GETEVENT_2
Problem: 008d4a90 008d4b50 008d4c10 008d4e30 define members of a made-up class CTCEntityEventsMethods, with `struct` filters under a hash of their own; the three callers bind made-up names. No object defines what another one calls.

## Names (rows.tsv has the full strings)
- 008d4a90 GetEvent<CEventHitBy, CFilter_Bind4<..HitWithFlourish..>>: Ego_r 0090b790, FableWin 02b07520.
- 008d4b50 the same with HitWithDecapitate: Ego_r 0090b850, FableWin 02b07700.
- 008d4c10 GetEvent<CEventHitBySpecialAbility, ..HitWithDecapitate..>: Ego_r 0090b910, FableWin 02b078a0.
- 008d4e30 GetEvent<CEventHitThing, CFilter_Bind3<..HitThingWithFlourish..>>: Ego_r 0090bb30, FableWin 02b07e30.
- Callers: 008d1330 (Ego_r 009083b0, FableWin 02b01530), 008d1440 (009084d0, 02b01670), 008d17b0 (00908880, 02b01a60). One object in both PDBs: game_script_thing.obj.
- The PDB hash is ?A0x70a0c557. Our objects give their own; write the hash the kit's object gives (BUILD_NOTES), the trial link blanks it.

## Rows to edit: three Option S units
- U1: owner 008d4a90, thin 008d1330. U2: owner 008d4b50, thin 008d4c10 008d1440. U3: owner 008d4e30, thin 008d17b0. Seven rows, all already claimed by B.
- Two new header opt-ins, src/header.txt (CEventHitBySpecialAbility, CEventHitThing).
- tables.tsv: four self lines, 008d1440's self, four reloc_bindings lines that go away.

## Settled: do not decide again
- Not part of the pilot's unit 008d48f0: joining it would regrade its four rows, and each caller uses only its own instances.
- The filters stay in the unit's anonymous namespace, as in retail; no shared header for them.
- Retail reads both script frames BEFORE the component test in all three callers (008d135c, 008d146d, 008d17dc), unlike the pilot's draft order. The drafts follow retail.
- 008d1440: retail gives both event pointers one frame word ([esp+20h]), hence two scopes.

## If a caller differs
- 008d1440: join the two calls with `||`, one scope each way.
- Frames: a named `script` local instead of the second GetPActiveQuest().
- 008d4a90: IsFlourish must be the virtual (slot 5, `call [edx+14h]`); it needs CEVENTBASE_VSLOTS3 beside CANONICAL_BASE. If the two macros clash, that is the place.

## Read or inferred
- Read: PDB names, all call sites (xrefs), disassembly of the three callers, pilot source, header text. Include and macro structure of the drafts was traced; nothing was compiled.
- Inferred: that shared and pilot filter operators inline the same way in these instances.

STATUS: READY TO TRY (compile the three owners; claims are in place)
