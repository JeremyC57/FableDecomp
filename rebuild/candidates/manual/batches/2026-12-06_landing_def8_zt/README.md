# Landing DEF8 (2026-12-06): five runs, 11 rows, and the rulings on DEF8's questions

| record | rows | R522-7 |
|---|---|---|
| `..._def8_zt` | 0x007EA290 `?IsZTargetable@CTCTargeted@@QBE_NXZ` | port onto existing opt-ins |
| `..._def8_useobj` | 0x006290E0 `??1CCreatureAction_UseObject@@UAE@XZ` (+ relabel) | port onto existing opt-ins |
| `..._def8_hrdummy` | 0x0062E9B0 ctor (Option S owner, exe RTTI hash `?A0x13af75c9`), thin 0x0062F380 Clone, 0x0062EAE0 Initialise, 0x0062EB00 `??_G`; `??_7` table `replace` | class declared in the row's anonymous namespace (no engine header exists) |
| `..._def8_sheathe2` | 0x0069EF80 `??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z` | port onto existing opt-ins |
| `..._def8_sheathe1` | 0x0069FFD0 ctor + binders 0x006DD980 / 0x007ECE60 / 0x007EDCD0 (rename stage: objects equal under the map) + table `delete` | owner port; binders renames |

The coordinator re-ran land_check pre on all five at HEAD 000d368a5e (PASS), landed them, and ran post: pk 0 NEQ on every object, rename stage
OK on the three binders, tracker over the round exactly the 7 expected moves (agree_pdb 33,412; 0x0062E9B0 stays agree_descriptive with its
corrected line). Descriptive lines: 0x0062E9B0's old caller-binding line is replaced, and the four anonymous-namespace PDB spellings are listed with basis `pdb`,
the tracker's convention for `?A0x` names (they are proven names, not guesses). Slot reader: 14 derived add lines; one applied
(`?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ` -> 0x0069F4F0), one already bound (Clone), 10 would give a landed stand-in a
second name: queued `PRIORITY def11` (six CCombatActionBase virtuals proven by the hrdummy vftable, 0x006A08F0's `??_G`), and the rest came
from 0x006DD980's row-local SheatheTrophy model, which carries a made-up `v00` (pre-existing; queued as a port).
The disk filled during the post stages (scratch); every land step had finished; the post stages were re-run after freeing space and passed.

## Rulings on RULINGS_NEEDED.tsv
1. **0x005CC091 unit (T3 nf423 + route4-identity):** granted to the def lane as its own T3 port: a run that ports the unit onto the shared
   headers may close those lines. Until then it stays held.
2. **0x004303F0:** the `??_GCParentDefClassBase@@UAEPAXI@Z` respell rides the same T3 route4-identity port; settle 0x009FC550's two class
   spellings (CMemoryBlockOverlay / CResource: one address, one name) in that run.
3. **Ruling 9 for a rename-only binder:** accepted as not worse when the rename stage proves HEAD and new objects equal under the map (the
   emitted `??_7` is HEAD's). The unbound SheatheTrophy slot and its `v00` are debt (queued `PRIORITY def11` 0x006DD980 port).
