# Revisited NullString binder 00EEC410

The VC7.1 13.10.3077 build reproduces the 629-byte primary and all 24 operand identities. All 6 emitted vtable entries match the corresponding native slots. The archived object emitted 6 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The shared string equality now matches 88 bytes, together with its 40-byte Compare. The emitted six predicate slots match. CIsThingConscious currently expands only 25 bytes of its 84-byte standalone destructor. Its 45-byte deleting destructor does match.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.

The original FableWin Main at 03ADE690 calls GetHero and constructs CIsThingConscious at 03ADE6CA, then calls its destructor at 03ADE6F5. This row now uses the original reference-valued Game, its generated TRetVoid failure return and the CScriptThing::IsAlive/GetDefName methods on the returned handle. The recovered source matches the same 629 bytes and all 24 original operand identities. The old static IsThingAlive surrogate has been removed. Its replacement emits the exact 28-byte virtual IsAlive. The 45-byte CIsThingConscious deleting copy and all six predicate slots still pass. The independent ordinary CIsThingConscious destructor remains 25 against 84. AUTHENTIC_GRADES.tsv and AUTHENTIC_RELOCATIONS.tsv give the combined-tree grades.

The optimized owner now runs in four native programs under MS LINK and LLD, with chest and the genuine Clone owner first in turn. Each program passed 765 cases covering dead and missing targets, item transfer, tutorial and control frames, cancellation and balanced handle/predicate references. Chest first uses the 45-byte scalar and expands the 25-byte complete body inside its callers. Clone first selects the 84-byte complete and its 30-byte scalar. CHEST_PHYSICAL_LINKS.tsv names the linked objects, and chest-physical contains the fixtures, maps and run logs.
