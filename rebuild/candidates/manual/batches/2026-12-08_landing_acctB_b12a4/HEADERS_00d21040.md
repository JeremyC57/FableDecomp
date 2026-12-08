# 00d21040 header opt-ins -- touches T1B1-area header (engine/CIsThingAlive.h, an NScript header)

`engine/CIsThingAlive.h` = current repo header + one add-only section `FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY`, byte-identical to the
00ee3140 overlay (one opt-in, two witnesses): `FABLE_FORCEINLINE CIsThingAlive(const CScriptThing&)` under `#pragma inline_depth(0)`.
Evidence here: retail leaf 0x00D21040 keeps the CIsThingAlive vtable 0x012C32F0 in ebp (0x00D21051), expands the predicate ctor and calls
the CScriptThing copy 0x004ABE90 inside it, while the by-value DestMarker copy is expanded. Pair with FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
and FABLE_RETAIL_CPREDICATEBASE_NOVTABLE (existing). pin_asserts: pinned 0. MERGE NOTE: 00ee3140 and 00cfbdf0 overlay the same header; 00cfbdf0 carries a different section (FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE): merge the sections, do not overwrite.
