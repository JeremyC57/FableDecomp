# C_USED_10: the Ogg Vorbis decoder transforms as Fable.exe does

7 rows change their source, all proven by the builder on 849c72c042. Their own functions were equal before and still are. What was wrong are helper functions in their objects, and the rows call them. In libvorbis these helpers are static in their file, so no link can put the right function in their place: a game built from our code would have decoded every Ogg Vorbis sound wrongly. No header changes and no compiler flag changes.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x00C9C620 `mdct_backward` (the decoder), 0x00C9C870 `mdct_forward` | `mdct_butterfly_32` multiplies x[14] and x[15]; Fable.exe 0x00C9C000 only copies them | the two lines of the vendor's mdct.c; the helper is equal to Fable.exe |
| 0x00C93E30 `_vp_tonemask` (encoder) | `seed_curve` multiplies by 0.1; Fable.exe 0x00C92CA0 by 0.1f (the constant at 0x01238B48 is 3FB99999A0000000). Just below a multiple of 10 another curve is taken | `.1f`, as in the vendor's psy.c |
| 0x00C93080 `max_seeds` | the same `seed_curve` in its object, not used by the row | `.1f`; shown by the constant only, no test runs it |
| 0x00C92E20 `seed_loop` | `seed_curve` has the constants of Fable.exe in 4 bytes and not in 8: the same values | `P_LEVEL_0` is `30.`, as in the vendor's psy.c; the helper is equal |
| 0x008E8FF0 `GetStrafingAnimationName` (for a CThing) | its local body of 0x008E8E50 adds the squares of the speed in another order, so the last bit can differ | the body of engine/NCreatureMode_CModeStrafe.h; equal |
| 0x008E8E50 `GetStrafingAnimationName` (for two vectors) | right, but strong in two objects | thin row of 0x008E8FF0 |

## Names and evidence

- **The butterfly:** the vendor's source (libvorbis 1.0.1, lib/mdct.c) and Fable.exe 0x00C9C019 agree: two plain stores, no multiplication. The landed rows 0x00C9C000 and 0x00C9C400 have had the right text for some time.
- **The two overloads** are functions 1 and 2 of creature_mode_strafe.obj in Ego_r.pdb, in Fable.exe's order. At the head two different units defined 0x008E8E50; now it is one unit. In the link of the kit's objects, counted without the thin row, the line for 0x008E8E50 is gone: 5 lines at the head, 4 now (logs/ownlink_unit.log). What is left stood there before this kit: `_vp_tonemask`, `mdct_backward` and `mdct_forward` are each defined in two of the libvorbis objects, and the closing LNK1169.
- **Where `seed_curve` is compared:** in the object of 0x00C92E20 it is byte for byte Fable.exe's. In the objects of 0x00C93E30 and 0x00C93080 the compiler gives it another calling convention and the name `_seed_curve`, so logs/copies.txt cannot compare it and does not list it. There the constant shows the change (logs/constants.txt): 3FB999999999999A before, 3FB99999A0000000 now, as in Fable.exe. For 0x00C93E30 the test shows it too.
- **Still different, as before this kit:** `seed_loop` in the objects of 0x00C93E30 and 0x00C93080, and `max_seeds` in that of 0x00C93E30 (logs/copies.txt), because they pass their arguments in the other convention. `seed_chase` in 0x00C93E30 has the other convention too. Their text is the vendor's.

## All rows of the vendor libraries

I looked through every row of libvorbis, libogg, zlib, LZO and the DirectShow base classes for more helpers of this kind: 772 rows with an object, and 96 library stubs or thin rows without one.

- **C libraries, by text and by bytes:** the rows of this kit are the only ones where a helper that is used does something else. All other differences from the vendor's text are debug code or other #if branches, libpk's own file reader in vorbisfile.c, and macros written out.
- **Same work, other bytes:** `swd_accept` and `swd_findbest` in 0x00C07610 and `_2class` in 0x00CA1310 have another calling convention than Fable.exe.
- **Open, harmless:** three stand-in callers are not the vendor's text: `find_match` in 0x00C071B0 and in 0x00C07420, and `mdct_backward` in 0x00C9C500. Nothing calls them; they are there so that the compiler picks Fable.exe's registers.
- **DirectShow base classes:** by bytes, all 187 used copies that have an address in Fable.exe are equal. The comparison by text is not read to the end.

## Tests

- **0x00C9C620, 0x00C9C870:** the tests now run the row's own object as well. Its transform has to equal the mathematical definition for n = 64, 128, 256, 512, 1024 and 2048. At n = 4096 the vendor's own text in the test misses the limit too, so the test stops before.
- **0x00C93E30:** the test now runs the row's own object too, with one loudness for each of the eight curves and two cases at the boundary (40 with a maximum of 0.0000001 and of 0.00001). Its model had the same wrong constant and is corrected.
- **All three fail on the head's objects** (logs/tests_head.txt).
- **Wrong variants:** 20 changes in the four sources (five of them in 0x008E8FF0), one at a time; the tests notice all 20 (logs/variants.txt).
- **0x008E8E50:** its test runs the row's object, which holds both overloads now. So it also runs the one for a CThing 0x008E8FF0, with models of `CThing::PeekPlayer` and `CPlayer::GetCurrentMode`: five directions, the idle name in player mode 0x19, and who asks for the player.
- **0x008E8FF0, 0x00C93080, 0x00C92E20:** unchanged.

## Checks

```
build: 7 rows proven, 0 renames, 7 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 7 row objects, 4 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_10: 7 owner objects: new rc=145 LNK2005/LNK1169 lines=4; HEAD rc=145 LNK2005/LNK1169 lines=5; gained 0
CALLTARGETS C_USED_10: 38 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 8 / 8 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_10 7 rows, 0 not PASS
PKGATE C_USED_10 PASS
KIT_C_USED_10_PRECHECK_PASS
```

- home_change.py --report: no row changes from strong to pick-any or back.
- logs/copies.txt has every function of the objects that changed or is not equal to its home.
- Stage hash 6d5e40e4c07703dcbda24531be8b897dc55ce1af (11 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, no Ogg file was decoded with them, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the Ogg Vorbis decoder transforms as Fable.exe does`
- Body: `Two rows of libvorbis carried a wrong helper of the MDCT, the transform that turns the stored data into sound: two values were multiplied that Fable.exe only copies. Their own functions matched, so nothing showed it, and a game built from our code would have played Ogg Vorbis sound wrongly. A rounding constant in the encoder is corrected too, and the strafe animation name has one definition instead of two. The tests run the rows' objects and fail on the old ones.`
