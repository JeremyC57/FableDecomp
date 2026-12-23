# B_CHARLESS_1: CCharString::operator< 0x0042A990, the text order, gets its row

Account B link-first kit (B7). Written by hand in the form of B_SPEECH_1 (one new row, no changed row).
Built at 870ceacb32. Gated at the commit in `logs/GATED_AT.txt`.

## Row (new)
- 0x0042A990 `??MCCharString@@QBE_NABV0@@Z`, 39 bytes, `CCharString::operator<(const CCharString&) const`.

**Name.** FableWin.pdb, one PDB (0x018F25B0); Ego_r.pdb and the Ego_d names do not have it. The body agrees: equal data pointers give false, null data sorts first, else a tail jump to `CBasicString<char>::operator<` 0x00429950.
**Function.** It starts on a 16-byte boundary after the padding behind 0x0042A961 and ends before 0x0042A9B7. Nothing in Fable.exe calls or stores its address: retail expands the inline member at its uses (`std::less<CCharString>` 0x0042AAB3), and this is the compiler's own copy.
**Manifest.** The row adds its line to functions.tsv (`manifest=add`). The gap line in manifest-gaps.tsv stays, as for other landed rows.
**Source.** The body is the shared header's (`fable_string.h`, existing opt-in FABLE_RETAIL_CCHARSTRING_LESS_INLINE, no header edit), so the pick-any copies in other objects are the same body. A helper in an unnamed namespace takes the member's address and makes the compiler emit it, the form of 0x008C3510. The row is pick-any.

**Table.** TABLE_CHANGES.tsv moves `??MCCharString@@QBE_NABV0@@Z` from 0x009E6530 to 0x0042A990. 0x009E6530 is `CCharString::FastCompare`; the last rows that bound it as operator< are corrected in B_FASTCOMPARE_1.

**EXPECTED_MOVES (2).** 0x0042A990: new, agree_pdb. 0x009E6530: split_pdb_multi to agree_pdb, because FastCompare is the only name left there. Nothing gets worse.

## Copies
227 landed objects define the name, all as pick-any copies (read from the symbol tables of our objects). 198 are IDENTICAL to the home, 29 differ. The kit changes none of them. `DIFFCOPY_OK.txt` lists the 29 by size. Step 6b reads 222 of the 227 (193 identical, the same 29 that differ): it finds definers by text and does not see 0x004B2510, 0x004B3CE0, 0x004B4260, 0x009C4330 and 0x009C4440. I compared these five by hand; all are IDENTICAL. Every one of the differing copies is in its object at HEAD, with the bytes of HEAD's own copy (step 6b).
Catalog position: the new row stands last, so all 29 differing copies stand before the home (positions 36,829 to 56,197; `COPIES_TO_CURE.tsv` gives each one with its size, the reason of the difference and whether code refers to it). A linker keeps the first copy it meets: that is 0x0042D131 at position 418, which is identical to the home. A link that takes one of the 29 rows without the rows before it needs the name bound by address.
In two rows code refers to the differing copy: 0x00490BE0 (40 bytes) and 0x00CBFB7D (37 bytes), each from its own copies of `std::less` and `_M_find`. Account A agreed to both (`DIFFCOPY_REF.tsv`).

Both copies give the home's result. The operands come from our own objects:

| home 0x0042A990 | copy in 0x00490BE0 | copy in 0x00CBFB7D |
|---|---|---|
| | push ebp; mov ebp, esp | |
| mov eax, [esp+4] | mov eax, [ebp+8] | mov eax, [esp+4] |
| mov eax, [eax] | mov eax, [eax] | mov eax, [eax] |
| mov ecx, [ecx] | mov ecx, [ecx] | mov ecx, [ecx] |
| cmp eax, ecx; je FALSE | cmp eax, ecx; je FALSE | cmp eax, ecx; je FALSE |
| test ecx, ecx; jne A | test ecx, ecx; jne A | test ecx, ecx; jne A |
| mov al, 1; ret 4 | mov al, 1; jmp END | mov al, 1; jmp END |
| A: test eax, eax; jne B | A: test eax, eax; jne B | A: test eax, eax; jne B |
| FALSE: xor al, al; ret 4 | FALSE: xor al, al; jmp END | FALSE: xor al, al; jmp END |
| B: mov [esp+4], eax | B: push eax | B: push eax |
| jmp CBasicString::operator< | call CBasicString::operator< | call CBasicString::operator< |
| | END: pop ebp; ret 4 | END: ret 4 |

- Equal data pointers (equal strings share or are both null): `je` to false in all three.
- Null data of this string: true in all three (after the equal test, so the other is not null).
- Null data of the other string: false in all three.
- Text order: `ecx` is this string's data and the argument the other's, in all three; the home hands them on by a tail jump, the copies by a call whose result they return.

Trials to remove the two copies (`operator<` declared only in the shared header):
- 0x00490BE0: the row matches, the copy goes, none of its other functions changes. The one-line change follows in B_FINDSYMBOL_1.
- 0x00CBFB7D: the row matches and the copy goes, but its copy of `insert_unique`, 254 bytes and equal to the home 0x004AC380, becomes 155 bytes, and the object calls it. With the string header in speed mode the copy equals the home, but the row has 74,834 bytes, retail 74,778. The row stays as it is.

**Homes.** No home changes between strong and pick-any. The home is new.

**Test.** `00/42/CCharString_operator_0042a990_test.cpp` calls the shared header's body (the text that the row emits, same opt-in) through a member pointer: equal pointers, null data on each side, less, greater and equal texts.

**Step 3b.** `RESIDUAL_OK.tsv` has the symbol: sources that name `CCharString::operator<` name the inline member, and that name stays right; only its address changes.

**Left.** The 29 differing copies; 27 of them are not referred to. Ten landed files still give the member the address 0x009E6530 in a comment: 0x006B97E0 0x009E6910 0x009E66F0 0x00A2F740 0x00A6F070 0x00A70FF0 0x00A717A0 0x00A73DB0 0x00A747B0 0x00CBA8E0.

## Lines to remove at booking

File `rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv`, five lines, word for word (tab-separated):

```
acctB_b13b1	0x009E6530	pick-any debt (not leaf-bound, bound at HEAD)	the header inline CCharString::operator< (??MCCharString@@QBE_NABV0@@Z) emitted by row 0x00A2F740 C3DMeshStats::InitialiseFromFileData compares differently from the landed owner 0x009E6530 (pk_all NEQ, leaf=n reach=n); align the header body with the landed row
B_STRONG_14	0x009E6530	pick-any debt (copy)	unreferenced pick-any NEQ copy ??MCCharString@@QBE_NABV0@@Z gained by row 0x009F03B0 (only its own .debug$F / associative sections refer to it), comdat_cmp IDENTICAL to landed 0x009A80B0's copy; booked by respell_batch --pk-debt (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt
B_TREE_BOUNDS_1	0x009E6530	pick-any debt (copy)	unreferenced pick-any NEQ copy ??MCCharString@@QBE_NABV0@@Z gained by row 0x009D2BA0 (only its own .debug$F / associative sections refer to it), comdat_cmp IDENTICAL to landed 0x0042D131's copy; booked by respell_batch --pk-debt (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt
B_TREE_BOUNDS_1	0x009E6530	pick-any debt (copy)	unreferenced pick-any NEQ copy ??MCCharString@@QBE_NABV0@@Z gained by row 0x00A2AC30 (only its own .debug$F / associative sections refer to it), comdat_cmp IDENTICAL to landed 0x0042D131's copy; booked by respell_batch --pk-debt (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt
B_TREE_BOUNDS_1	0x009E6530	pick-any debt (copy)	unreferenced pick-any NEQ copy ??MCCharString@@QBE_NABV0@@Z changed by row 0x00CD39B1 (only its own .debug$F / associative sections refer to it), comdat_cmp IDENTICAL to landed 0x0042D131's copy; booked by hand, HEAD had a 37-byte copy (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt
```

Reason, the same for each: the line books a copy of `??MCCharString@@QBE_NABV0@@Z` as debt because it differs from 0x009E6530. That address is FastCompare; the name's home is 0x0042A990 now, and comdat_cmp calls the copy IDENTICAL to the one in the new row's object. Nothing is left to port.
- line 1: the copy in 0x00A2F740 (39 bytes), IDENTICAL.
- line 2: the copy in 0x009F03B0 (39 bytes), IDENTICAL.
- line 3: the copy in 0x009D2BA0 (39 bytes since B_TREE_BOUNDS_1), IDENTICAL.
- line 4: the copy in 0x00A2AC30 (39 bytes since B_TREE_BOUNDS_1), IDENTICAL.
- line 5: the copy in 0x00CD39B1 (39 bytes since B_TREE_BOUNDS_1; 37 bytes before it), IDENTICAL.

The line `nf382 0x009E6530 unit` stays: it is a unit line, not a debt.

## Landing

- Queue subject: land: B_CHARLESS_1, CCharString::operator< 0x0042A990 (the text order) gets its row, and its table line leaves FastCompare 0x009E6530
- Body: One new row, no changed row, no header edit. After B_FASTCOMPARE_1 (the last rows that bound 0x009E6530 as operator<) and B_TREE_BOUNDS_1 (three of the lines to remove), and before B_FINDSYMBOL_1 (its row 0x00490BE0 calls this operator<).
