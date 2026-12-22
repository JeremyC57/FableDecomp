# PERSISTPAIR_LONGLONG: 00755F40 is CPersistTraits<pair<long, long> >::TransferIn
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00755f40 public: void __thiscall CPersistTraits<struct std::pair<long, long>>::TransferIn(class CPersistContext &, class CStringParser &, struct std::pair<long, long> &). FableWin.pdb (one PDB, exact spelling); the only caller is TransferMap<pair<long, long>, CCharString> 00756D00 (both PDBs). The enum EReactionSpeechType in the present self has no source.
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 00755f40 (home): type names only: std::pair<long, long>, class CPersistTraits, references (draft in src/)
## Header edits
- none
## Settled, do not decide again
- The home becomes a member of an explicit specialization, so it stays a strong definition: the copy in 00756d00 is pick-any, rule 3 needs it equal or gone (declaration only).
## Read or inferred, other groups
- Both rows are binders in HDR_STRINGEQ (004115A0, right names there): no conflict.

STATUS: READY TO TRY (compile 1 row, compare 00756d00)
