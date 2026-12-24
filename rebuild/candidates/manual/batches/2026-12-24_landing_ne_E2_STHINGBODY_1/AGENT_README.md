# E2_STHINGBODY_1: 80 script rows take GetPThing and IsAlive of CScriptThing from the shared header

80 rows, one shared header. Built by editor ED2 with `respell_batch.py`; read and finished by account A. No name, flag or byte of a row's own function changes.

**Problem.** Each of these rows wrote the bodies of `?GetPThing@CScriptThing@@UBEPAVCThing@@XZ` (0x004AAA60) or `?IsAlive@CScriptThing@@UBE_NXZ` (0x004AB130) out by itself, in four different spellings. Where such a copy is used, its bytes could differ from the landed function.

**Change.** `engine/CScriptThing.h` gets two opt-ins, off by default, each with the text of the landed function: `FABLE_RETAIL_CSCRIPTTHING_INLINE_GETPTHING` (41 rows) and `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` (39 rows). The rows set the switch and drop their own text. No layout change; without the switches the header reads as before. Some rows also get a `// Leaf:` line with the name they are landed under.

**Evidence.** Both names stand in Ego_r.pdb and FableWin.pdb. The text is that of the landed rows 0x004AAA60 and 0x004AB130.

**Checks.** Every row compiled at HEAD and with the kit: own function equal. Pre-check with LAND_PRE=1 passed (`logs/precheck.log`), strict check and behaviour tests clean (`logs/strict_leaf.log`, `logs/kit_tests.log`), owner link of the 80 objects: 0 double definitions, 0 gained names. The full gate runs at landing.

**Next.** C_RESLOT_3 and C_STHINGDTOR_1 of account C build on this header text.

## Landing

- Queue subject: land: 80 script rows take GetPThing and IsAlive of CScriptThing from the shared header (E2_STHINGBODY_1)
- Body: 80 rows wrote the bodies of 0x004AAA60 GetPThing or 0x004AB130 IsAlive out by themselves in four spellings. engine/CScriptThing.h has the landed text of both now, behind two opt-ins that are off by default, and the rows use it. No name, flag or byte of a row's own function changes.
