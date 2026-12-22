# OPINIONDEED_DTORS: two member destructors of the opinion deed classes

## Names
- 00453483 ??1?$vector@VCOpinionDeedReactionDef@@V?$allocator@VCOpinionDeedReactionDef@@@std@@@std@@QAE@XZ. Sources: Ego_r.pdb COpinionDeedEffectsDef::Reaction; both PDBs hold the vector symbol.
- 00472038 ??1?$_Vector_base@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ. Sources: Ego_r.pdb COpinionDeedReactionDef::Attitudes; retail bytes of 0047200d and 00472033; the landed pair 004df54f / 004df554 gives the form.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00453483 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OPINIONDEED_DTORS/src/00453483.cpp): ~vector<COpinionDeedReactionDef>: explicit instantiation, the landed form of 0x004533E3; strong becomes pick-any.
- 00472038 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OPINIONDEED_DTORS/src/00472038.cpp): ~_Vector_base<EOpinionAttitudeType>: explicit instantiation, the landed form of 0x004DF554; strong becomes pick-any.

## Settled: do not decide again
- 00456dc0 stands in LISTBASE_1 (SR21, sub_C). Same kit or same edit: replace `sub_B(self + 0x54)` by `((std::vector<COpinionDeedReactionDef>*)(self + 0x54))->~vector();` through a typedef, with FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE, FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE and engine/COpinionDeedReactionDef.h; and sub_A (+0x64, 00414ea0) by ~vector<CCharString> in the same way.
- 00472038 can be built alone at any time: its only binder is 00472033 with its generated name.
- For A: 00472033 is ??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ (generated name ForwardCall_00472033 today). Form: the landed 0x004DF54F with FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY. Its caller 0047200d is ??_GCOpinionDeedReactionDef@@UAEPAXI@Z (both PDBs).
- The reference match gave 00472033 the element float; the member type contradicts it.

## Read or inferred
- Read: rows 00453483, 00472038, 00472033, 0047200d, 00456dc0; retail bytes 00472000 to 00472045; both headers.
- Inferred: nothing else.

STATUS: READY TO TRY (00472038 alone; 00453483 in one kit with LISTBASE_1)
