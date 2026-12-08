# B12B run-11 landing, 2026-12-08 (Account B): 0x00762620, 0x00C72200, 0x009BBCC0

All three RELOCATION_MATCH + test PASS under strict headers. The 30 includers of the three changed shape headers regrade PASS
(7 MATCH, 23 RELOCATION_MATCH).

**0x00762620 NShape::CShape::StatOnSerialise.** Rebuilt from scratch on the shared headers, because the old draft hung cl.exe.
Retail's TU has every callee body visible but called. That is reproduced by:
- FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE;
- FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY;
- FABLE_RETAIL_CBASICSTRING_COMPARE_BODY;
- the CTrack constructor body in the row.

That body is a strong same-TU duplicate of the landed 0x00761F40 (EQ), booked as **R3 debt** (EXTRA_RULES 2026-11-27 step 3).
Pick-any:
- the _M_insert_overflow copy (270 B) is EQ, using the 0x007634E0 configuration;
- ??_G at 0x00765080 is EQ;
- 22 table-bound and 6 hand-checked copies are EQ.

Add-only header opt-ins:
- engine/CTCShapeManager.h FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE (AddNewShape 0x00762580);
- engine/NShape_CBasicShape.h FABLE_RETAIL_NSHAPE_CBASICSHAPE_CTOR_BODY;
- engine/NShape_CClosedShapeBase.h FABLE_RETAIL_NSHAPE_CSHAPE_GETBOUNDS.

The asserts in two of those headers moved to FABLE_STATIC_ASSERT_AT (pin_asserts).
NAME_FIXES_00762620.tsv, queued as acctB_b12b11:
- 0x00762580 AddNewShape takes a CCountedPointer<NShape::CShape> (Ego_r + FableWin).
- 0x013BAD94 is `anonymous namespace'::LEGACY_SHAPE_TYPE, not the g_CStatic_0099ec30 stand-in.

**0x00C72200 CAudioSource::UpdateGain.** Named by the landed caller 0x00C72E00 binding (not the catalog label UpdateGainState).
It matched with:
- one `return changed` for both paths;
- the decay case calling the float exp overload ?exp@@YAMM@Z out of line;
- the release case using the inline double exp.

The <math.h> COMDATs are byte-identical to retail 0x00C595E0 / 0x00C59600 / 0x00A3AFA0. There is no shared CAudioSource header, so
CAudioSource and CFadeParams are row-local, as in every landed audio-source row. The CFadeParams member names AttackTime / HoldTime /
DecayTime / SustainLevel (+4..+0x10) are descriptive, taken from their use.

**0x009BBCC0 CPersistContext::TransferSubComponentLoadText.** Built on the configuration of the matched sibling 0x009BC120.
The frame order was fixed by the non-'.' exit being `break`; FableWin 0x02FEC385 jumps to the after-loop test.
- **R3 debt:** CPersistContext(CStringParser&, ...) 0x009BADD0 and CleanOutLine 0x009BB0D0 are strong same-TU definitions (EQ), as in
  0x009BC120.
- The ~list copy reads NEQ against its folded binding 0x004046B0. It is EQ at its real address 0x00404710 (`E9` to 0x004046B0), as
  the landed 0x009BBA40 notes.
- CPersistContext_TransferableSubComponentGenericType (Ego_r TPI class, size 4) has no shared header, so the row declares its 3-slot
  interface locally, using the PDB spellings (SetDefaulValsApplied, typo included). A shared header would be a new file; it is
  flagged for whoever owns the CPersistContext headers.

Parked from the same run:
- **0x00C461E0** CAmbientCube::InterpolateLevel (pending/2026-12-08_b_authoring/00c461e0). Retail int-copies X twice, which only /Op
  produces. The best result is /Op v3 DIFFER(162v163).
- NAME_FIXES proposal (descriptive, not a two-source proof): the landed caller 0x00C36430 binds it as ?Init@CAmbientCube@@QAEXJPAX@Z.
