# Notes of ED7 on the six rows that ED6 now has (C_USED_12). Read at d59225f2ea; nothing was built by ED7.
| row | constructor's row | what stands in the texts |
|---|---|---|
| 00a628d0 | 00a62120 | not read by ED7 beyond the pairing |
| 007aff70 | 007aefd0 | 007aefd0: local CTCBoss declares `virtual ~CTCBoss()`, local CRetailVector / CDefPointer without destructors. 007aff70: std::vector<CIntelligentPointer<..> >, shared CDefPointer.h / CIntelligentPointer.h, PhaseStartPos at +0x24 (see its Layout note) |
| 009ac7c0 | 009ac4d0 | 009ac7c0: local STLport model and CRetailBank without a declared destructor |
| 008ac4d0 | 008ac3f0 | NCreatureMode_CModeScreamerSuperAttack.h has the switch FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERSUPERATTACK_IMPLICIT_DTOR |
| 007e0b20 | 007e08e0 | 007e08e0: local class declares `virtual ~CTCHeroSpecialMovement()` and uses SZeroWord_007e08e0; the shared CTCHeroSpecialMovement.h declares no destructor |
| 00b36ec0 | 00b36ce0 | 00b36ce0: local class declares the destructor, 0x220..0x267 is opaque; 00b36ec0 names those members (floats, bools, longs, no destructors) |

Two things met in C_CLEAN_1 that can come up here too:
- The builder reads ALL copies in the constructor's object. 0x006B42F0 held a differing vector::resize, so its thin row was stopped. Check the whole object first, not only the destructor.
- The functions must be checked in every landed holder: an emitter constructor in another row can hold a differing ??_G (0x00443E20 holds ??_GCSubtitleRenderer for speed, Fable.exe's is for size).
Tools: clean_probe.py (is the function in the constructor's object, equal?), clean_mkt.py (tests on the object), clean_varo.py (mistakes in the machine code), all in this folder.
