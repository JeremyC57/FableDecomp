# GetSubDef<CWeaponDef> 0x0042B1A6: who defines it and how to make it one pick-any function

State of 2026-12-23 (HEAD objects of the live tree, each compiled alone with its own flags). It closes no name of OPEN.tsv; the gain is the link.

Symbol: `??$GetSubDef@VCWeaponDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCWeaponDef@@@@@Z`, 162 bytes. 48 landed objects define it.

| Group | Count | Rows |
|---|---|---|
| Home, strong, equal to retail | 1 | 0042b1a6 |
| Pick-any, equal to retail, used | 38 | 0057aeb4 005a9cbe 005aaf28 005ad571 005c36c2 005c47d5 005c552c 005c66b2 005c6b26 005c71aa 005c7452 005c7913 005c7b10 005c7d0d 005c7f07 005c8176 005c8459 005c90fc 005c9a95 005cacb9 005cb2b0 005cb780 005d97f0 005da6e0 00735fd0 0076eb00 0076efa0 007bfe30 007c1000 007c2d10 00839100 00845ce0 00871430 008c64f0 008c6860 008d5300 008f3310 008f3630 |
| Strong, other bytes | 5 | see below |
| Pick-any, other bytes | 2 | see below |
| Strong, taken by B_TARGETSORT_1 (B4) | 2 | 008c0900 008f3100: 29 bytes at HEAD; after that kit the real body, 162 bytes, equal, still strong |

The rows with other bytes (all used by the row's own code):

| Row | Kind | Bytes | What it holds |
|---|---|---|---|
| 0041e6d3 | strong | 159 | a specialization in the row (line 222) under the row's flags, /GS |
| 005c770c | strong | 24 | short stand-in body |
| 006ea5f0 | strong | 25 | short stand-in body that calls a function that does not exist |
| 008c89d0 | strong | 29 | short stand-in body; row claimed by A |
| 008f3020 | strong | 29 | short stand-in body that calls a function that does not exist; row claimed by A |
| 005c3180 | pick-any | 26 | short stand-in template body that calls a function that does not exist |
| 005cbc36 | pick-any | 162 | same size, other bytes; the row's own template body, row built /O1 /Oy- |

The two pick-any rows were not run in the emulator.

## The cure

`#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY` before `engine/CDefClassBase_GetSubDef.h` (the twin in `engine/CDefinitionManager.h` serves rows with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY). It is landed and gives an equal pick-any copy. Tried on 008c0900 and 008f3100 only: both match, copy equal. For the other rows and for the home it has not been compiled. The header allows no optimize pragma above the include.

Ready texts with the opt-in: <plans>/src2/after_GETSUBDEF_WEAPON/008c0900.cpp and 008f3100.cpp. An older draft of 0041e6d3 is <plans>/src4/0041e6d3.cpp; its copy of this function has not been checked.

Declaring the function only is no cure for 008c0900: the row becomes 529 bytes against 513. Retail's compiler saw the body.

## Order

The home and all strong rows must turn in one kit: 0042b1a6 0041e6d3 005c770c 006ea5f0 008c89d0 008f3020 008c0900 008f3100. Gate step 6b (strongdef_check.py, selection change) stops when a row turns pick-any while any other landed row still defines the name strongly. The two pick-any rows 005c3180 and 005cbc36 belong in the same kit: step 6b compares their copies then, and they differ and are used.
