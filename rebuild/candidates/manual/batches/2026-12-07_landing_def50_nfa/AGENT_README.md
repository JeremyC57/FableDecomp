# runs/nfa (DEF50): 0x0045C91D respelt to GFSerialiseMapBinaryOut<long, unsigned long> and ported onto the shared template (NAME_FIXES def48 F48-3)

| row | was | now |
|---|---|---|
| 0x0045C91D | made-up `?WriteState_0045c91d@@YIXPAVCDataOutputStream@@PAUSTree@@@Z` on a row-local tree model | `??$GFSerialiseMapBinaryOut@JKU?$less@K@std@@@@YIXAAVCDataOutputStream@@ABV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@@Z` (FableWin.pdb, one PDB; Ego_r.pdb has other instances), already bound here by 0x005D8978 |

- Body: the landed shared-template form of 0x006DC350 (`GFSerialiseMapBinaryOut<CComboMultiplierData, long>`) on CDataOutputStream.h,
  fable_map.h and CPersistTraits.h, instantiated for <long, unsigned long>; first compile matched (61 bytes).
- Every leaf relocation is already bound (`?WriteSLONG@CDataOutputStream@@QAEXJ@Z` 0x00993EB0, STLport `_M_increment` 0x004292C0). No
  table line binds the old made-up spelling; no table change. relabel: 0x0045C91D -> _global::GFSerialiseMapBinaryOut (as 0x006DC350).
- Test unchanged (a self-contained replica).
- Gates: RELOCATION_MATCH PASS non-strict and strict (HEAD strict: HEADER_POLICY); relsym 0; ppcheck same; pk 0 new NEQ; vtgate2 OK;
  link 0 LNK2005; tracker 1 move (0x0045C91D split_fixable -> agree_pdb); witness reproduced.
- T3: `T3_PULL.tsv` is the exact nf303 line keyed 0x0045C91D ("port (census)": a stand-in binder through a made-up scope); the port binds no stand-in and the self is the PDB spelling, so the line is retired.
