# CXD_D13_BankFile_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240

Six PDB decisions for group CBankFile_Retail. All six passed decisions_check.py --pending against 255 ledger lines over eight addresses. No source or header edits. No moves claimed. No LEFT records in this group.

## Apply with the class owner

P1 batch P1:A:004 holds caller 00a5eea0 of EntrySetUpdate. The shared class CBankFile belongs to lane C. Coordinate the whole class on engine/CBankFile.h. MakeWritable already has a private definition there. Check for strong and pick-any copies when enabling the home. Update caller 009d1320 and the internal binding from 009cc4c0 to 009cc450 with the homes. GetUnusedSpace is const, and WriteBankWarning is protected.

## The WriteData name

The current WriteEntryData label would point at the wrong overload family. The distinct InternalWriteEntryData at 009cccd0 accepts a raw source buffer. The four arguments at 009cd330 are position, input stream by reference, size and padding. Both debug builds name this private method WriteData.

| Operation | Retail | FableWin |
|---|---|---|
| UpdateEntry caller | 009d1320 | 02f95040 |
| Call to WriteData | 009d15bb to 009cd330 | 02f95629 via 0181182f to 02f991c0 |
| MakeWritable | inlined prefix matching 009cbf90 | 02f991e1 via 017afe45 to 02f99350 |
| Input stream copy | 009964e0 | 02f99231 via 017ad1b8 to 030824f0 |
| Padding helper | 009ccb20 | 02f9923d via 017e225f to 02f99290 |

I followed the relative call and jump targets in FableWin.exe before looking up the destination in its PDB. The same check on GetUnusedSpace reaches GetTotalDataSize through 02f9899b and 0179af68. Ego_r public names confirm the signatures. The addresses in this table outside the six decisions are evidence only.

## Additional address references

- 009cbd90  `?WriteBankWarning@CBankFile@@IAEXABVCCharString@@@Z`  
  pdb. Ego_r 00b19ad0 and FableWin 02f98e90. Protected warning method. Retail forwards the string through the object at +ec and sets the flag at +f4.
- 009cc300  `?EntrySetUpdate@CBankFile@@QAE_NK_N@Z`  
  pdb. Ego_r 00b19ff0 and FableWin 02f92270. The method takes the index and replacement bool and returns the old update flag. Caller 00a5eea0 tests it on the same receiver as EntryExists.
