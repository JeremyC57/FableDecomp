# DEFDTOR_2: three def classes with map members, and the four tree destructors they call

## Names
- 00455d44 ??1CMaterialDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 0045704a ??1COpinionSourceDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 0045a133 ??1CUILocaleGraphicsDef@NUISystem@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 00451981 ??1?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAE@XZ. T: the Ego_r.pdb member types of the calling classes; the callee clear() is landed-bound under the same tree type; jump twin = ~map (RC1).
- 00451a44 ??1?$_Rb_tree@W4EOpinion@@U?$pair@$$CBW4EOpinion@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinion@@M@std@@@3@U?$less@W4EOpinion@@@3@V?$allocator@U?$pair@$$CBW4EOpinion@@M@std@@@3@@std@@QAE@XZ. T: the Ego_r.pdb member types of the calling classes; the callee clear() is landed-bound under the same tree type; jump twin = ~map (RC1).
- 0045185f ??1?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QAE@XZ. T: the Ego_r.pdb member types of the calling classes; the callee clear() is landed-bound under the same tree type; jump twin = ~map (RC1).
- 0045180f ??1?$_Rb_tree@W4EWorldMapNameGraphic@@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@U?$_Select1st@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@U?$less@W4EWorldMapNameGraphic@@@3@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@QAE@XZ. T: the Ego_r.pdb member types of the calling classes; the callee clear() is landed-bound under the same tree type; jump twin = ~map (RC1).

- 0045110c clear() of the same tree as 00451981 (map<EOpinionReactionType, bool>); spelling in rows.tsv. Landed callers 0045dd2c and 0045df5e bind it so (read). One source, as the landed 004511f3.

## Rows to edit (12; symbols and opt-ins: rows.tsv)
- 00455d44 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/00455d44.cpp): ~CMaterialDef: implicit destructor on the shared header (the map destructor 0x0045185F (+0x8C), then the five vectors are freed).
- 00455d28 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/00455d28.cpp): ??_G of the same class, slot 0 of vtable 0x012336dc.
- 0045704a (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045704a.cpp): ~COpinionSourceDef: implicit destructor on the new shared header engine/COpinionSourceDef.h (OpinionProduced (+0x6C) is freed, then the map destructors 0x00451981 (+0x50) and 0x00451A44 (+0x3C)).
- 0045702e (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045702e.cpp): ??_G of the same class, slot 0 of vtable 0x01233ff4.
- 0045a133 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045a133.cpp): ~CUILocaleGraphicsDef: implicit destructor on the shared header (HelpScreenGraphics (+0x48) is freed, then the map destructor 0x0045180F (+0x3C)).
- 0045a117 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045a117.cpp): ??_G of the same class, slot 0 of vtable 0x01235344.
- 00451981 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/00451981.cpp): ~_Rb_tree of map<EOpinionReactionType, bool>: explicit instantiation, the landed form of 0x004518E1; strong becomes pick-any.
- 00451a44 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/00451a44.cpp): ~_Rb_tree of map<EOpinion, float>: explicit instantiation, the landed form of 0x004518E1; strong becomes pick-any.
- 0045185f (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045185f.cpp): ~_Rb_tree of map<long, CBlendedParticleEffectSet>: explicit instantiation, the landed form of 0x004518E1; strong becomes pick-any.
- 0045180f (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045180f.cpp): ~_Rb_tree of map<EWorldMapNameGraphic, unsigned long>: explicit instantiation, the landed form of 0x004518E1; strong becomes pick-any.
- 0045110c (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/0045110c.cpp): the text of the landed 004511f3 with the other key and value type; strong becomes pick-any.
- 00456cff (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_2/src/00456cff.cpp): only the member: the made-up Member_dtor becomes the tree destructor. Its own name stays (??_GCOpinionReactionMaskDef is a separate question; its constructor row 00456ce1 is still on A's in-flight list, 2026-12-22 14:30).

## Settled: do not decide again
- Forms are landed ones: the destructor as 0x004E13DF and 0x00458111, the deleting destructor as 0x00456851, 0x0045896B and 0x004582BA. The size pragma stands behind the includes and is not trailing.
- Do not make the ??_G rows thin rows of the constructor rows: that route (gthin) is not approved, and most constructor rows model their vectors as structs without a destructor.
- The constructor rows are not edited. Their objects already emit a ??_G copy (definer index: 00455cd1, 00456ffe, 0045a0ee) that calls the base destructor instead of the class's own. If the pre-check compares those copies with the new home, the README lists them as copies that were there before this kit; a port of the constructor rows to the headers is a separate kit.
- The tests of these rows include stand-in names; write them against the new class as the landed pairs do (0x004E13DF, 0x00456851).
- Homes beyond the list: 00451a44, 0045185f, 0045180f carry generated or made-up names today ("T not determinable"). The three def classes determine T, so their names are settled here; claim them with this kit. The descriptive_names lines with basis generated:link-only go.
- 00451981: the reference match gave map<long, float>. Retail contradicts it: both callers destroy a map<EOpinionReactionType, bool> member, and the landed 0045dd2c and 0045df5e bind its clear 0045110c under that type.
- In the ??_G rows the map copy constructor is only declared (FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE), so the scaffold gives no copy body of it. If the row link reports that reference, use `delete new X;` with the class constructor instead only if the ??_G still appears; else stop and report.
- The clear() rows 004511f3 00450fac 00450f50 have landed under their tree names: the new destructors bind them without a table change. 0045110c is free and in this kit now (open name @CActiveFile_helper@4, gone with 00451981).

## Read or inferred
- Read: all rows, headers, disassembly of the seven homes, the member types, retail xrefs (each tree destructor: one jump and one or two calls).
- Inferred: that the implicit ~map expands to a call of ~_Rb_tree in size mode (landed so in ~CTCInventoryStats 0x005CD2FE).

STATUS: READY TO TRY (the four tree destructors first, then 00455d44; COpinionSet from its shared header in 0045704a)

## Check against the present HEAD (SR26)
- Header edits, both add-only: (1) NEW engine/COpinionSourceDef.h = hdr/COpinionSourceDef.h (a local class model in two files of one kit is refused now, so 0045704a and 0045702e share it); (2) engine/NUISystem_CUILocaleGraphicsDef.h: opt-in FABLE_RETAIL_CUILOCALEGRAPHICSDEF_IMPLICIT_DTOR around the one destructor line (text in the last lines of tables.tsv; the form of engine/CKrakenDef.h).
- CBlendedParticleEffectSet stays a local model in 0045185f only: no shared header defines it and nine landed rows do the same (REVIEW, not STOP).
- 00451981 also stands in SR25's list: it is built HERE. No other row, header or table line changed; the callee lines that go with the new texts are added to tables.tsv.
- Differing copies of 00451981 in 00678460 00679560 0067c570 00456ce1 do not block the link (A, 13:37) and are at HEAD already.
CHECKED AT 5af3fec296
