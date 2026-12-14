# Eager inline emission on VC7.1 RTM 13.10.3077

No tested standard-object option or genuine earlier caller recovered the needed caller bytes with a selectable callee. Keep the event and head units pending coordinator review. These are compile-only comparisons. No new object is registered, exported or linked. No binary change or address-taking helper is involved.

## What the order controls show

order/MATRIX.tsv and order/IDENTITY.tsv isolate the effect of changing only the helper's inline or noinline declaration. At /O2 /Oy /W3 the following pairs have identical callee bytes, callee fields and COFF section ordering. Helper references to local switch labels are compared by section offset. All lengths are decimal.

| Helper | Declaration | COFF selection | First real caller | Second real caller |
| --- | --- | --- | --- | --- |
| CheckState 43 | ordinary, with or without noinline | 1 | IsPlayingVirtual 21 | GetMode 11 |
| CheckState 43 | inline, with or without noinline | 2 | IsPlayingVirtual 25 | GetMode 15 |
| GetMode 11 | ordinary, with or without noinline | 1 | Set3DPosition 22 | UpdateTrackedParameters 415 |
| GetMode 11 | inline, with or without noinline | 2 | Set3DPosition 28 | UpdateTrackedParameters 419 |

The first pair has sections 3, 5 and 7. In the second pair CheckState stays ordinary, and GetMode and the two callers occupy sections 7, 9 and 11. Set3DPosition here is the 00c212f0 virtual manager overload. The noinline attribute alone does not change either result. COFF section order describes the output, without showing the compiler's internal pass schedule. Holding the section order and exact callee body constant still leaves a reproducible caller difference. The /Ob1 controls agree. /Ob0 also changes unrelated expansions in the tracking method and produces 388 or 404 there. The 24 builds yield 72 pairwise member comparisons.

order/SEQUENCE.tsv covers 20 other real source arrangements. In later2_GVC and later16_GVc the CheckState definition follows both users. Its section still precedes both and their results still differ, 11/21 versus 15/25. In later12_CPTG and later11_CPTg GetMode follows both users. Its own 11 bytes and field agree in either case. Only the ordinary version yields 22 and 415. Uppercase letters denote ordinary definitions and lowercase means inline with a guarded noinline attribute. The initials C, G, V, P and T correspond to CheckState, GetMode, IsPlayingVirtual, Set3DPosition and UpdateTrackedParameters.

order/CALLERS.tsv records 100 source and flag probes including real GetActivePlayer, GetPlaybackPosition, ResumeAfterData and GetPositionFlag users, as well as existing in-class and header-inline controls from ../../eventunit63/standalone/caller-controls. Placing an earlier user ahead of another did not restore the required volatile-register lifetime. These comparative builds can contain more than one ordinary definition and are ineligible for a standalone gate.

## Compiler options

COMPILER_HELP.txt is the local compiler's own help and DIAGNOSTICS.tsv records the relevant option names and tool hashes. FLAGS.tsv includes the command options and warnings. RESULTS.tsv records the target sections for 54 compiled objects from 73 attempts. Nineteen failed controls have logs only. The four subjects exercise unused ordinary inline members of CSoundEvent, the two used inline helpers in the tracking path, CheckState with GetMode, and the actual header range body in CTCLook. The extra all-ordinary event baseline matches. Counts cover the subject methods, excluding unrelated header copies.

* The help lists /Ob for expansion, /Gy for per-function packaging and /Zc for forScope and wchar_t. /Zc:inline- and /Gy- produce D4002. They cannot establish the claimed controls on 3077. /Z7 and /Ob0, /Ob1 and /Ob2 do not fix the direct uses. The unused event members were still absent.
* The internal front-end names are diagnostics only. /d1BforceInst causes extra template instantiation requests and C4661 warnings. Its head builds fail with C2440 in a header instantiation. There is no evidence of eager emission of the unreferenced ordinary inline event methods. /d1BnoWorkList and /d1Binl leave the baseline caller results. /d1BnoImplicitInline changes the head helper to 54 and its caller to 633. The unprefixed spellings and deliberate unknown control fail with C1007.
* This scope uses normal compiler objects. Link-time code generation, exports, changed object metadata and linker overrides cannot establish ordinary per-object identity for the packet and were outside the request. No optimizer flag from this experiment is proposed for production.

Run agent33/eagerinline63.py, eagermethod63.py, eagerorder63.py, eagermatrix63.py and eageridentity63.py with ../venv/bin/python from pass33. See ../state-single/REGISTERS.tsv and ../head-life/paths/FIRST_USE.tsv for the post-call register evidence.
