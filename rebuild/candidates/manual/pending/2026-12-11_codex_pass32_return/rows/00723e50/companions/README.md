# Standard-physics translation unit

The grouped unit reproduces eight complete retail neighbors. Their procedure addresses, vtable slots, lengths, relocation counts and byte hashes appear in REBOUND.tsv. OPERANDS.tsv binds the original COFF fields. verify.py recompiles the group, checks the retained object, independently applies each proposed single-owner source patch, and checks the complete patched owner against both the original compiled owner and retail.

| Retail | Slot | Source correction |
|---|---:|---|
| 00723980 | 32 | ResetRHSet calls SetRHSet(rhset) at slot 75, then copies rhset into OldRHSet. FableWin 02526CD3 uses its corresponding slot displacement 013Ch. Retail uses 012Ch. The old stand-alone source placed SetFacingAnglesFromRHSet at that displacement. The shared hierarchy assigns it slot 74 at 0128h. |
| 00723C20 | 69 | The interpolating GetFacingVector overload is a const virtual member. Ego_r 0073AB10 and FableWin 02526DD0 both name `?GetFacingVector@CTCPhysicsStandard@@UBE?AVC3DVector@@M@Z`. The registered self spelling uses QAE. The original expression is OldRHSet.GetForward() + (RHSet.GetForward() - OldRHSet.GetForward()) * interpolate. FableWin records the local fw, then copies it to the hidden result. |

The two isolated source patches replace local class layouts with the shared declarations. CTCPhysicsStandard.patch adds the original member signatures behind one opt-in. The standard-physics vtable at 01265F84 and the FableWin private records in stream 56 provide the dispatch and spelling controls. The original member and local names are in PDB_FORMALS.txt. There are no direct operand records for the old 00723C20 self spelling in the packet registry.

All eight neighbors match in the grouped object. The primary still has seven relocations and the same 310-byte section as the selected single-function object. It has 23 differences after binding its data fields, all within the opening instruction schedule. VC7.1's two supported debug-information formats tested through the local compiler, /Z7 and /Zd, retain that schedule. The /Oa, /Ow, and SSE code generation controls also retain the opening order or change the underlying instructions. Both installed VC7.1 compiler revisions produce the same 310-byte bound primary.
