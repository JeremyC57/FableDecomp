# runs/ie5 (DEF40 scope 2, F38-3 / F39-2 second half): 0x0057832D's primary vftable without the made-up `v00` -- READY (narrow, R40-4)

- The row-local narrow model kept its one primary slot as the made-up `virtual void v00()` (undefined `?v00@CTCInventoryExperience@@UAEXXZ`,
  relsym's one problem at HEAD; vtmi slot 0 BAD). Both the row-local CTCInventoryBase and the class now declare their virtual destructors
  (`~CTCInventoryExperience` out of line at 0x0057846F, Ego_r + FableWin `??1CTCInventoryExperience@@UAE@XZ`), so slot 0 is
  `??_ECTCInventoryExperience@@UAEPAXI@Z` (vtmi slot 0 OK, evidence/VTMI_NEW.txt; HEAD evidence/VTMI_HEAD.txt BAD).
- **F39-2 resolved:** the TU's `#pragma optimize("y", off)` is dropped. The ctor keeps retail's frame without it (same 88 instructions,
  RELOCATION_MATCH), and the `??_GCTCInventoryExperience@@UAEPAXI@Z` COMDAT the vftable pulls in is frameless and instruction-for-instruction
  retail 0x0057A28B (`push esi ; mov esi,ecx ; call ??1 ; test byte [esp+8],1 ; je ; push esi ; call ??3 ; pop ecx ; mov eax,esi ; pop esi ;
  ret 4`; probe x/p1). DEF39's probe kept the pragma, which framed it. pk reads the copy NOADDR until 0x0057A28B's self becomes the ??_G
  spelling (HELD, R40-3), then EQ.
- Narrow (R37-2 / R39-1 form): strict headers fail exactly as at HEAD (the same two SHARED_HEADER_AVAILABLE warnings, CEnginePrimitiveHandle /
  CTCInventoryExperience); strict leaf RELOCATION_MATCH PASS; no new failure. The rest of the primary table stays one slot (vtmi RETAIL_LONGER,
  as HEAD): the full port needs 12 of retail's 91 slot owners respelt first (x/vt_exp.txt: 0x00578797, 0x0057A253, 0x0056E60A, 0x0056E62D stand-in;
  0x00686900, 0x00686910, 0x005BC4C0, 0x005BE119, 0x005BC6B3 split; 0x00574647, 0x0057469F, 0x0057A233 non-virtual QAE spellings; 0x005BFB96 by runs/cp).
- No header change, no table change (no table line binds `v00`; the derived `??_E` slot line is never applied).
- Test: unchanged.
- Gates: relsym 1 object, 0 problems (HEAD 1); pk_all no NEQ (gains the NOADDR ??_G); ppcheck same; land_check pre (evidence).
- **EXPECTED_MOVES (trkrun):** see EXPECTED_MOVES.tsv.
