# LF6_ATMOSOPT_1: LHA::CInitialiseAtmosOptions's constructor 0x00C087B0 defines the spelling its callers bind instead of a gap-scan stand-in other rows also define

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ATMOSOPT_1.tsv`, `logs/edits.patch`). Built at a83e437c12. Gated at a83e437c12: `KIT_LF6_ATMOSOPT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00C087B0 `??0CInitialiseAtmosOptions@LHA@@QAE@XZ` (was `?Init@T@@QAEPAU1@XZ`).

**Headers.** None changed. The row defines the constructor engine/LHA_CSystem.h declares under its existing opt-in FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR (GameMap +0x00 = 0).

**HOLDS.tsv** line 00c087b0 (MC4_SND_2 NAME_FIXES).
**Group 1 collision.** The row defined a gap-scan `Init` placeholder spelling shared with other rows; CSoundManagerLH::InitAtmos 0x00A3E850 and StopAllAtmos 0x00A3E920 bind ??0CInitialiseAtmosOptions@LHA@@QAE@XZ, which no row defined. Probe MATCH.
**Name basis.** No public-symbol set lists the constructor; FableWin TPI declares it on LHA::CInitialiseAtmosOptions, so the spelling is fixed by the class. DESCRIPTIVE.tsv adds the line (basis one-source:fablewin-tpi-ctor) and the oracle name is corrected (it read NHeroInformationScreens::CBase::CBase).
**Test.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 0); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C087B0 (`NHeroInformationScreens::CBase::CBase` -> `LHA::CInitialiseAtmosOptions::CInitialiseAtmosOptions`).

**Link items cleared (1).** group 1 collision (shared placeholder spelling) at 0x00C087B0; the constructor spelling its two landed callers bind is now defined.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00c087b0 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: LHA::CInitialiseAtmosOptions's constructor 0x00C087B0 defines the spelling its callers bind instead of a gap-scan stand-in other rows also define, 1 rows, 1 tracker moves (LF6 kit LF6_ATMOSOPT_1)`
- Body: `Link-first HOLDS: 0x00C087B0 defined a gap-scan placeholder shared with other rows while CSoundManagerLH::InitAtmos / StopAllAtmos bind LHA::CInitialiseAtmosOptions's default constructor, which no row defined. The row now defines that constructor on engine/LHA_CSystem.h (FableWin TPI; descriptive line). Built at a83e437c12: 1 moves expected (standin -> agree_descriptive).`
