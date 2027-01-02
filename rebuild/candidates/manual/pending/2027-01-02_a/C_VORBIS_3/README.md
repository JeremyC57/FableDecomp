# C_VORBIS_3: the last double function of libvorbis goes: 0x00C94EE0 is a thin row of its unit

One row: `_ilog` 0x00C94EE0 becomes a thin row of 0x00C95580, lib/sharedbook.c. The builder proves it on 5b0968652a.

- **The fault:** `_ilog` was strong in both files. Both copies are equal to Fable.exe, so nothing behaved wrongly, but a plain link stops at it. The thin row and its unit are one object.
- **The flags:** the row gets the whole line of its unit, `/O2 /Oy /W3 /TC /MD /Gr /Ob1`, through CATALOG_EDITS.tsv.
- **Why a kit of its own:** the unit has /MD, so its object asks for MSVCRT. The other objects of C_VORBIS_2 ask for LIBC, and the gate links all changed objects together. The link of step 7b with this one object is clean (logs/ownlink_unit.log).
- In the object every function that has an address is equal to it (logs/copies.txt).

## Test

- The test now runs the row's own object. It passes with the head's object too, because the function in it was equal already. Both changes of one instruction that the tool can make are rejected (logs/changes.tsv). The unit's other three names that the test never calls end it if they are reached.

## Checks

```
build: 1 rows proven, 0 renames, 1 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 1 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_VORBIS_3: 1 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_VORBIS_3: 0 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 1 / 1 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_VORBIS_3 1 rows, 0 not PASS
PKGATE C_VORBIS_3 PASS
KIT_C_VORBIS_3_PRECHECK_PASS
```

- home_change.py --report: 1 row measured, it does not change from strong to pick-any or back. The output is in logs/home_report.log.
- Stage hash 62b9ba6e6d9a9ade3709254aa0378d5d2bc681ac (2 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: _ilog of libvorbis stands in one unit, sharedbook.c`
- Body: `0x00C94EE0 becomes a thin row of 0x00C95580 and takes its flags, /MD included. With C_VORBIS_2 no function of libvorbis is defined in two units any more.`
