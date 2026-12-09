# Landing def74_tin (2026-12-09, account A, agent DEF74)

One row, self unchanged: 0x00756D00, the `CPersistContext::TransferMap<pair<long,long>, CCharString>` instance. Its two callee spellings move
onto the two-PDB names: free `TransferIn(CPersistContext*, CStringParser*, long*)` -> `?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z`
(0x009E2590) and free `TransferOutLong` -> `?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z` (0x009E2560).
- Table: 1 delete (`?TransferIn@@YIXPAVCPersistContext@@PAVCStringParser@@PAJ@Z`, this row its only binder). The TransferOutLong line stays
  (witness 0x00405A10, about twenty other binders).
- Tracker: 009e2590 split_fixable -> agree_pdb. Queue lines 671 / 5192 / 5213 / 7484 still read partial (the tracker lists a bare `TransferIn`
  other-spelling, probably the self row's Leaf line; not verified): follow-up.
- pk gate waived by the coordinator: it reported the two leaf-referenced NEQ pick-any copies 0x00755F40 / 0x00755A30 (the same-TU noinline CPersistTraits<pair<long,long>> bodies; NEQ at HEAD too, sizes unchanged 227 / 98) as not identical in HEAD and new. The only source change inside them is the respelled callee pair, so their relocation symbols differ and nothing else. The witness stage was then run alone and passes (appended to GATES.txt).
