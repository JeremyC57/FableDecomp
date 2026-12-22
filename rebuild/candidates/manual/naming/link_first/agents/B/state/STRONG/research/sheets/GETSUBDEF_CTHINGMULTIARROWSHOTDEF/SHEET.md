# GETSUBDEF_CTHINGMULTIARROWSHOTDEF

## Name
- 007be7ea CDefClassBase::GetSubDef<CThingMultiArrowShotDef>: right at HEAD (Ego_r + FableWin). It is strong and becomes pick-any.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 007be7ea: SR8's recipe. The explicit specialization becomes `inline`, an address helper keeps it emitted; bytes and name do not change.
- 007bd2a7: SR8's recipe plus `#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE` (header kit B_STRONG_HDR_1, "Recipe changes"). The self gains namespace NThingShot and becomes virtual (UBE): Ego_r + FableWin. No landed row binds the old self.
- 007bdd77: SR8's recipe plus the same define. Its own strong GetSubDef copy goes; no call is respelt.

## Settled: do not decide again
- 007bcf7f, 007c1000, 007c22f0 hold IDENTICAL pick-any copies: no edit.
- All three edited rows land together. If the callers landed alone, they would add pick-any copies beside a strong home.
- The old binding of 007be7ea from 007bd2a7 goes (no user left).

## Read or inferred
- Read: recipe objects, HEAD objects, retail bytes, PDB lists. Not measured: the two callers with the extra define (the header kit's README says it is needed after the header change).

STATUS: READY
