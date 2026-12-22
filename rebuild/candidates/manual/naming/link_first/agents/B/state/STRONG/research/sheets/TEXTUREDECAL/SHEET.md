# TEXTUREDECAL: std::vector<CEngineTextureDecal>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0070aa50 (speed): `std::__uninitialized_copy<CEngineTextureDecal>`; name right at HEAD
Sources: (1) _M_insert_overflow 0070b240 is the only caller; the class is in engine/CEngineTextureDecal.h (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (2 rows; details in rows.tsv, spellings old -> new per row there)
- 0070b240: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 0070b350
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 0070b240 -> 005bb346: caller says `??0CCompositeBlendDescVector@@QAE@ABU0@@Z`, self is `??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z`
- 0070b240 -> 0070b1c0: caller says `?_M_clear@?$vector@VCEngineTextureDecal@@@@QAEXXZ`, self is `?_M_clear@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXXZ`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Held, or also named in another sheet
- 0070aa50; also in sheets CTCHEROMORPH:binder HDR_BLENDDESC:definer
- 0070b240; also in sheets HDR_BLENDDESC:binder
## Order / land together
- HDR_BLENDDESC respells the callee 005bb346 in 0070b240: the port here contains that edit, so HDR_BLENDDESC must drop its line for 0070b240, or land first and this sheet replaces the file.
## Settled: do not decide again
- The home has the right name and 87 bytes with the element copy inlined.
- The port also settles the callee names 005bb346 (vector<CCompositeBlendDesc> copy constructor) and 0070b1c0 (_M_clear), whose selfs are right.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
