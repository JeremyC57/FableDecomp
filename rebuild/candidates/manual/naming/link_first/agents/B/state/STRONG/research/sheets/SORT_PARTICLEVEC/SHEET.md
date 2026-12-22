# SORT_PARTICLEVEC: the std::sort chain of CParticleUpdateParameters::VectorParams (pair<unsigned long, C3DVector>)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0076aae0 ??$__linear_insert@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0U10@V?$CParticleUpdateCCompar. Compare type: landed heap rows of the chain (00769470 00769D50 0076A480 0076AF10 0076B530) and six landed callers of the sort say class CParticleUpdateParameters<K,K>::CParticleUpdateCCompareVector<K> (read).
- 0076aec0 ??$__insertion_sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector. Called by 0076C000 twice (read).
- 0076c000 ??$sort@PAU?$pair@KVC3DVector@@@std@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@0V?$CParticleUpdateCCompareVector@K@?$CPartic. NOT in the 586 list, claim it: name already bound by landed 00767DA0 0076C750 007C60A0 008E18D0 008E20F0 008E24F0 (read).
- 00769420 ??$__unguarded_linear_insert@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@U10@V?$CParticleUpda. NOT in the 586 list, claim it: self has `class pair` and CKeyPairCompareLess, both wrong for this chain; callers are 0076AAE0 and 00769C70 only (read).
- 00769c70 ??$__unguarded_insertion_sort_aux@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@00V?$CParticleU. NOT in the 586 list, claim it: same reason as 00769420.
- 00769ac0 ??$__unguarded_partition@PAU?$pair@KVC3DVector@@@std@@U12@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIPAU?$pair@KVC3DVector@@@0@PAU10@0U10@V?$CParticleUp. Only caller 0076BE30 (read).
- 0076be30 ??$__introsort_loop@PAU?$pair@KVC3DVector@@@std@@U12@HV?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@std@@YIXPAU?$pair@KVC3DVector@@@0@00HV?$CParticleUpdateCCompar. Called by 0076C000 and itself (read).
## Rows to edit (8; symbols, drafts and opt-ins: rows.tsv)
- 0076aae0 (home): explicit instantiation of the shared __linear_insert (draft in src/, form of landed 0077E960); strong -> pick-any
- 0076aec0 (home): explicit instantiation of the shared __insertion_sort (draft in src/, form of landed 0077ECB0); strong -> pick-any
- 0076c000 (home): explicit instantiation of the shared sort (draft in src/, form of landed 00A84160); strong -> pick-any
- 00769420 (home): explicit instantiation of the shared __unguarded_linear_insert (draft in src/, form of landed 0077E6A0); strong -> pick-any
- 00769c70 (home): explicit instantiation of the shared __unguarded_insertion_sort_aux (draft in src/, form of landed 004DFD60); strong -> pick-any
- 00769ac0 (home): NOT in the 586 list, claim it. Name only: `class pair` -> `struct pair`, compare type from engine/NParticleEngine_CParticleUpdateParameters.h instead of CKeyPairCompareLess; body unchanged
- 0076be30 (home): NOT in the 586 list, claim it. Name only: the local `struct CParticleUpdateCCompareVector` becomes a class (letter V as in every other row of the chain); best by using the shared header
- 00af59a0: respell only: sort is std::sort over std::pair<unsigned long, C3DVector> with the class compare type (today NParticleEngine::sort and a local C3DVector); if its local models make that a larger port, leave it out
## Settled, do not decide again
- 00768B30 (__copy_backward) is right and needs no compare type: nothing. The heap rows are right: nothing.
- C3DVector copies through its own constructor; that is what the landed 00769420 already uses.
## Read or inferred, other groups
- Read: retail calls and landed names. Inferred: the shared bodies give the bytes; the present bodies are the same STLport text, so the fallback for any row is: keep the body, change the three types.

STATUS: READY TO TRY (compile the 7 homes; 00AF59A0 optional)
