# Escort predicate composition

This is a comparison against existing owners. There are no proposed identity changes. No selection in respell or rows depends on the new object.

The four methods belong to NScript::CPredicate_And<CIsThingAlive,CIsThingAlive>. PDB.tsv records exact terminated mangled strings in each PDB, with raw file offsets. PRIOR.tsv compares all four existing source units recompiled in baseline/ with the new ../escort-live/00e24760.obj. The methods are selectable in both forms and agree in size, masked digest, and all relocation names, kinds, addends and target addresses. The frozen self-symbol list lacks all four. 00e86e60 already has an incoming binding to the constructor at 00e24760 with this spelling. The table address is also used by 00ef5b50, the 33-byte complete pair destructor, whose name is bound at 00ef5b80. This 33-byte method is EQ in the new stock report and discarded from the physical images.

| Address | Bytes | Fields | Evidence |
|---|---:|---:|---|
| 00e24760 | 61 | 5 | Main +5f. Copies two CScriptThing handles through 004abe90 at +1c and +33 |
| 00e23f00 | 38 | 0 | 012e1b70 slot 0, short-circuit evaluation |
| 00e247a0 | 74 | 6 | Slot 1, allocates then copies the two handles through 004abe90 at +29 and +3c |
| 00e245a0 | 53 | 5 | Slot 2, destroys members through 00e241b0 at +0d and +15 |

DIRECT.tsv, COUPLED.tsv and NATIVE.tsv compare 166 builds. The direct copy of the whole pair in Clone can leave a short path via a copy constructor. Constructing the pair from its existing two predicates with forced expansion of the original pair constructor gives all four bodies. NATIVE n00 is the declaration-only version of both the actor and Alive destructor, with a private call to its own constructor only. It emits the 30-byte 00cdf160 deleting sibling. The n62 alternative has that sibling right but emits a 25-byte 00e241b0. The n70 alternative has the full 84-byte owner and its 30-byte sibling. No alternative met both names and lengths. The apparent stock NOADDR of the deleting sibling is resolved by table slot 2 in ../escort-live/SLOTS.tsv.

Reproduce via agent33/pred_conjunction63.py, pred_couple63.py, pred_attach63.py, pred_escort_live63.py and pred_scripts_evidence63.py from pass33 with ../venv/bin/python. The helper for constructor retention has no production use.
