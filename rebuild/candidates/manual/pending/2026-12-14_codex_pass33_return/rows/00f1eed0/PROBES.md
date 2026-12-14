# PlayWave

The original difference was at +10EA, part of the address calculation at
00F1FFB8. Ordinary vector indexing made VC7.1 put the vector base first.
Reversing the source operands had no effect. Using an explicit displacement
as a second induction variable selected the right operands. Making the
displacement unsigned still changed the conditional jump at +113C. The
selected source keeps the displacement signed and increments it by
sizeof(CArenaCreatureDef). It still gets the vector from the current round
and wave on every visit. No pointer into that vector is kept over a script
call. The inferred inline helper CreatureAtOffset is local to this unit and
has no proposed retail address. It selects a whole element, with the ordinary
named HUDType member. An inline helper taking the vector and a version taking
the first element both reproduced the same body. Named pointer locals in
the outer function differed in 124 bytes.

The body ends after 9262 bytes. The 3077 check had zero non-field differences.
FIELD_PROOF.tsv lists all 321 leaf fields plus 41 fields in 24 mapped copies.
The separate branch report counts 292 leaf relocations under its own filter.
SCRIPT_TABLES.tsv records all 113 slots across the four emitted tables. The
15 CScriptThing owner ports are shared with 00E0CA50.

Apply the IsActiveThreadTerminating, CTimer destructor and GetFanfareMusic
ports together. The fanfare owner at 00F14270 now agrees with the frozen
00F0FB70 caller and both PDBs. The protected NullString correction covers the 00E39140 owner and the other users listed in null33.list. The PDB data name is protected, as the shared header now declares under its opt-in. NullCoord has the vector base at 0143E8E0. The other two offsets are components. Ego_r 00CF07F0 and FableWin 0364F420 give the method name exactly as called by 00F0FB70.

The linked test runs the 3077 production object. In each of the standalone build and both script link orders it runs 49,051 cases including all termination polls. Both thread owner orders run 512 complete waves each. The 512 scenarios cover the eight rounds, delayed and short waves, existing enemies, alternating and wrapped spawns, the special fourth round, one and multiple large spawn markers, missing markers, extra enemies, level unload, HUD allocation and removal, the one-gift behavior even above 500 points, control and handle retries, end-round dialogue, gold and the final round. Actor references and timer release are checked on interruption as well as completion.

LINK_SELECTIONS.tsv lists 150 selected bodies across the five links. All non-field bytes agree with the checked objects, and each of the 113 table slots points to its named function in each executable. REBOUND.tsv and OPERANDS.tsv give the full native comparison. Both real script link orders exercise the new music owner and include the timer and script owner set. Thread links also use 00CB7940. The owner changes must travel with this row. The shared caller groups have separate status and no global landing is asserted here.
