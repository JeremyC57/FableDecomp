# C_USED_4B: CActionUseDef::Transfer uses the shared persist headers

One row, 0x006773F0, and the second switch of engine/CPersistContext.h. It belongs to C_USED_4 and had to wait until that kit made the home 0x00452045 pick-any. No compiler flag changes, no name changes.

## What changes

- **0x006773F0** had its own model of `CPersistContext` and `CPersistTraits`. It calls `Transfer(value)` of the shared header now, like the nine rows of C_USED_4. The function is equal to Fable.exe (232 bytes).
- **The header:** `FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE_ETUTORIALCATEGORY`, off by default, adds `Transfer<ETutorialCategory>` to the size-code copies, as Fable.exe has it at 0x00452045. It only works together with `FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE`, and the enum has to be declared before. Only this row sets it.
- **Header proof** (logs/header_reach.txt): 1,029 landed rows reach the header, through 1,096 files at any depth. Preprocessed with the header of the head and the new one, 0 differ; with a class planted in the header 938 differ.

## The two copies that differ

The object holds copies of `Transfer<bool>` (home 0x0043314A, sha1 e4f91e33) and `Transfer<ETutorialCategory>` (home 0x00452045, sha1 da12ee12). They leave out the store of 0 into the traits object, as in C_USED_4. Nothing in the object refers to them. They stand in DIFFCOPY_OK.txt with the decision of account A of 2027-01-02.

- logs/emu/006773f0.txt: 735 runs for each copy beside its home, 0 different, blocks 5 of 5 and 5 of 5. Mistakes found 24 of 25 and 23 of 24; the one not found in each is the address handed to the reader as its `this`, which the reader overwrites at once.
- The run was repeated after C_USED_4 had landed, with the same output.

Cures tried for 0x006773f0 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 232 to 251 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the older switches without the size code: the own function does not come out (the one-argument form has no body there); (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x006773f0 0x00452045: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 232 to 251 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 61 bytes and not the store; (3) the older switches without the size code: the own function does not come out (the one-argument form has no body there); (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.

## Test

The test is new and runs the row's own object; the one before ran a model. It does not link without the object. Of 139 planted mistakes, one instruction at a time, 134 are rejected (logs/variants.txt). The five others are the address handed to the reader as its `this`, in the function itself (+6c, +a3, +dc) and in the two copies.

## Checks

```
build: 1 rows proven, 0 renames, 1 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 1 row objects, 6 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_4B: 1 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_USED_4B: 16 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 1 / 1 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_4B 1 rows, 0 not PASS
PKGATE C_USED_4B PASS
KIT_C_USED_4B_PRECHECK_PASS
```

- home_change.py --report, both directions: 1 row measured, unchanged. logs/home_change.txt.
- harmless_copy.py and strongdef_check.py by hand before the build: both copies accepted, 0 clashes. So the case that stopped the row in C_USED_4 does not arise any more. logs/prebuild.txt.
- Stage hash e3020d27a27b3152c1987d2f9fecdb5547a9d7e0 (3 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the action use definition persists through the shared headers`
- Body: `CActionUseDef::Transfer had its own model of the persist context; it uses the shared headers now, like the nine definition classes before it. Two unused copies leave out one store of a value that nothing reads; they are accepted on measurements. Its test runs the row's own object instead of a model.`
