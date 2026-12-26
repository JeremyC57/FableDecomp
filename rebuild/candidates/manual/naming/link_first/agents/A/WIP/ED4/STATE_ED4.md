# ED4 state (2026-12-26)
- E4_VARS_1 landed 974c7c2a27.
- E4_CALLS_1: 69 rows, 7 headers, claimed (0041cfb2 left out). Keep folder CALLS_1 (edits.patch, mkreadme.py). Last build running: tools/build.sh E4_CALLS_1 CALLS_1; then post2.sh, ownlink.sh, fill @CHECKS@ in mkreadme.py, hand-over to main (overrides SHIP_DIFFCOPY_OK for 00816ac0, SHIP_LOCALMODEL_OK for CDrawMorality, CScreenMessage).
- E4_VARS_2: 59 rows, 2 headers, claim asked. Edits null.py a.py b.py c.py hdr.py in VARS_2; all 59 byte-equal in the trial tree lanes/ED4/w2 (tools/try2.sh, w2get.sh).
- Left for later: 0x01375550 ConstantFPS (006d8580 0057cb7e 0075aec0), 0x013CAA28 (009a60d0), 0x013B8A80 (006aa2e0), 0x0126DEAC (007ed2c0), 0x01396F9C (00bb8090), 0x0143B8E0 (00b32660), names in anonymous namespaces (0121f780 0121f7a0 0121f7c0 0076e4d0 004cdb10 004ce550).
