# scalar_readers (homes 0040efb0, 0040f8a0, 0040fe60, 00452335): four kits, in this order: U, D, F, L

The kit letter of each row is in the note column of rows.tsv.

## Names (all read in the PDB name lists)
- 0040efb0 CPersistTraits<float>::TransferBinaryIn(CMemoryDataInputStream&, float&): Ego_r.pdb 0040C4C0, FableWin.pdb 01894BC0.
- 0040f8a0 <unsigned long>: FableWin.pdb 01898450; right already, pick-any already.
- 0040fe60 <long>: FableWin.pdb 018981E0. 00452335 <CDefIndex>: FableWin.pdb 019CE5AF. (One-PDB names count as proven.)
- 00464d23 GFSerialiseVectorBinaryIn<float>: Ego_r.pdb 0045F732, FableWin.pdb 019C4616; landed binders 00464cbf, 00569fe0 spell it so.
- 004522f4 CPersistContext::Transfer<CDefIndex>(CDefIndex&), 004e8997 ::TransferVector<CDefIndex>(vector&): DESCRIPTIVE (the one-argument forms are in no PDB); landed one-argument siblings 00431020, 00464841 have the same bodies; caller 00469ab3 binds the first already.

## The one fact behind all of it
A template copy takes the optimize setting at the END of the file, an explicit specialisation the setting where it is DEFINED. Size-mode rows whose pragmas stand before the includes emit size-mode copies (99 bytes) of the speed-mode homes (109 float / 129 long). Cure, graded in 0045dadb and its sisters: FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES, and the two optimize pragmas AFTER the last include.

## KIT U (unsigned long): 004312b4, 0046461d, 004648a1
Recipes graded; own strong copies go; home not edited. Optional: 00632b90 (draft). Its copy differs at equal size at HEAD already; leave it out if one try does not help.

## KIT D (CDefIndex): 00452335, 004e89f7 (graded); 004522f4, 005cc1e8, 004e8997 (drafts)
The three drafts change names only: 00452335 gets a new self, so its binders 004522f4 and 005cc1e8 must follow in the same kit; 004e8997 binds 004e89f7 under a stand-in. 004522c6 004569a7 004de36b bind 004522f4, and 004e8987 binds 004e8997, under row-local names: they already mismatch, separate follow-up.

## KIT F (float): 0040efb0, 0045dadb 0045f360 00464d23 004e6801 004e6a9c 004ecdac 00830fe0 (graded); 004616d6 0046190a 00466889 004e50c0 004e9642 (drafts)
The home goes strong -> pick-any by explicit instantiation (allowed), so every landed copy must equal it: the five draft rows are the ones that do not. 00464d23 binds 00442770 as resize<float>; its self is resize<unsigned int> (same body): keep one reloc_bindings line, do not rename 00442770.

## KIT L (long): 0040fe60, 0045c95a 00520670 00521620 (graded); drafts for
- size-mode copies: 00469381 00472896 004e5a76, and from row-local models 00463d18 00466aa7 0046fa94 004e52f0 004e5673 004e62ca 004e7a9f 004e9393
- equal but STRONG copies (LONG_BINARY_BODY): 00632830 008008b0 00b22670
- 006dcfa0: differs at equal size; READ_ISVALIDPOSITION added (cause inferred, not proven: other rows without it are equal)
L comes after F (004e50c0 and 004e9642 carry both copies). If step 6b stops F because the long copy of those two stands next to the strong 0040fe60, land F and L as one kit.
Binders to respell with L: 00463732 0046c3b9 006dba50 (name of 0040fe60 only). 006dba50 also holds its own copy of 0040fe60 under the stand-in name: once respelled it is a second copy that must equal the home, so comdat_cmp it after the build. 006c9e40 belongs to SR9's deed group and emits its own copy: deed lands with or after L.

## If a draft does not match
- Shared-header rows: leave the pragmas where they are and bracket only `#include "engine/CPersistTraits.h"` with `#pragma optimize("", on)` before and the row's two pragmas after it.
- Map ports with an enum key: the enum reader must be declared only where retail calls it (no BINARYIN_BODY), visible where the landed row had its body (0046fa94, 004e9393).
- One row that cannot be made equal blocks its whole kit (rule 3): say which and stop; do not leave a differing copy.

## Waits
- 004fde80, 005079c0: need the second header kit (friend class CWorldMap in CPersistContext.h, CRegion::TransferGameState). They only bind 0040f8a0; no other kit here depends on them.

STATUS: READY (kit U: 004312b4 0046461d 004648a1); READY TO TRY (D, F, L: the drafts marked TO TRY must be compiled); WAITS for the second header kit (004fde80, 005079c0)

## Added 2026-12-22 by B4, after kit U (B_BINARYIN_1, gated and at A)

**Kit U is done, with 7 rows:** 004312b4 0046461d 004648a1 (as planned) and 0045c95a 00520670 00521620 00632b90. Take U out of the plan. The last four are also L or optional rows here; only their UNSIGNED LONG reader is finished.
Why they came in: with 0040f8a0 pick-any, gate step 6b looks at every landed definer of it. 0045c95a, 00520670 and 00521620 held strong copies and 00632b90 a differing one, so U could not land without them. Expect the same for F and L:
list all definers first (the `defs` index in sr/loc), not only the binders.

**For kit L, home 0040fe60:**
- 0045c95a, 00520670, 00521620: do NOT copy recipes/ over the landed text. The recipes were written before U. Start from the text U lands and change only the `<long>` line.
  - 0045c95a: `<long>` is a strong copy of 99 bytes between the size pragmas (retail 129). The `<unsigned long>` line above it shows the form that works: `template<> inline`, placed before the pragmas.
  - 00520670, 00521620: `<long>` is strong and equal to the home (129). For `<unsigned long>` the word `inline` was enough: pick-any, leaf unchanged. Both lines stay inside `#pragma auto_inline(off)`; declared only, the leaf changes.
- 00632b90 has no `<long>` reader; nothing is left to do there. FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION made its differing copy equal in one try. That supports the same opt-in for 006dcfa0, whose copy also differs at equal size. Not tried on 006dcfa0.
- Seven landed definers outside this plan graded again at 5dcbdeff51: 0043151d 00524290 00524ec0 00762620 00b079b0 00b0d360 00b1a870. All pick-any, 129 bytes, equal to the home. They need no edit, but step 6b will read them.
- Four more objects hold an inlined `<long>` reader of a row-local class, with pointer arguments, so under another symbol: 006782b0 007b5370 004671ca 00479369. No table line binds these symbols to 0040fe60. They do not block L.
- Table lines that bind another spelling to 0040fe60 at 5dcbdeff51: 0046c3b9, 006dba50, 00463732, as the sheet says.
- The home and every definer above must turn together: while 0040fe60 is strong, a pick-any copy beside it is what step 6b stops on; once it is pick-any, one strong or differing copy stops it.

**0040f8a0, still open:** 004fde80 and 005079c0 call it with pointer arguments (see Waits).
