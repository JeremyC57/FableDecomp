
- The four Alloc rows' objects emit their class vftable (an inline constructor). The vtgate2 change is improvement-only, so it takes 4 VT_ACCEPT
  lines. Read against the kit's tables, the HEAD object has slot 3 BAD (the old PAU spelling) and the respelt object has slot 3 OK. Every other line
  equals the HEAD verdict: slots 1 and 2 are the HEAD placeholders v01 / v02, unchanged. Both verdicts are in `logs/vt_<addr>.expected` /
  `logs/vt_<addr>.head.txt`. Gate run 1 stopped there on 0x00695480 before the lines existed.
- Tests: all 19 behaviour tests are standalone models (own classes and bodies), so none is staged.

## Not built (T3_ADD.tsv, 1 line)
- **0x00B06060** CPSCSingleSprite::WriteBinary: the row ends with the qualified base call CPSCSplineBase::WriteBinary 0x00B21630 through the
  stand-in `?WriteBinary@CPSCSplineBase@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z`. A const override cannot make that non-const pointer
  call, and 0x00B21630 is itself split (self UAEXAAV, PDB UBEXAAV; binder 0x00B1AFF0). Fix 0x00B21630 and its binders first.

## Tables
- self_symbols: 19 replaced in place. Step 3c unchanged. reloc_bindings: none. descriptive_names: none.

## Gates (`logs/land_check.log`, run GATE_RUN)
GATE_DETAIL
