# CTCHEROMORPH
(Same rows as SR13's group MORPHS, builder B6; SR13/LOCATIONS.tsv has the header lines.)

## Names
- 005ba48a CCompositeBlendDesc copy constructor: right (Ego_r + FableWin). Strong -> pick-any.
- 0071d3b0 CTCHeroMorph::UpdateTattoos and 0071dbd0 ::AddCompositeTexture, both private const, taking CVectorMap<long, CTextureLayer, ...>&: Ego_r + FableWin; landed selves have a local map type.
- 0071f930 GetSubDef<CHeroMorphDef> (both PDBs) and 00721060 vector<pair<long, CTextureLayer> >::_M_insert_overflow (STLport): names right, no edit.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv; claim the rows marked there)
- Kit A, the copy constructor: 005ba48a (SR2 homes/), 006cac20 (SR2 homes/), 0071fcf0, 00beeda0, 0070a490 and 00721a50 (SR7), 006cacb0 and 00721e20 (drafts/). Every landed copy must equal the 91 bytes; 00becde0 already does. 0071d3b0 and 0071dbd0 also hold a 95-byte copy: B follows in the SAME kit.
- Kit B, the unit: owner 0071de80 (SR13's recipe: five bodies, all equal retail); thin rows 0071d3b0, 0071dbd0, 0071cf70, 0071c120 (drafts/).
- Kit C, may follow: 0071c7c0, 0071c9f0, 0071ff00, 00720610, 00720cb0 (SR7).
- 006caba0 CCompositeBlendDesc(type, index, colours): strong -> pick-any (drafts/), because the unit holds a pick-any copy; land it with B.

## Settled: do not decide again
- 005b1efc GetSubDef<CTattooDef>: the unit holds a pick-any copy (162 bytes, equal), and the home is strong. It must turn pick-any first (drafts/005b1efc.cpp; claim it), best in the kit of the group `tattoo` (SR16's), whose recipe 0071da70 also holds a pick-any copy of it (162 bytes).
  - 0071d940 stands in the way: its own noinline specialization is strong and 182 bytes. No recipe. To try: drop that local body and take the shared FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY one, as 0071da70's recipe does.
  - 0071d3b0's 182-byte copy goes when it turns thin. 005ad305 and 0071d7c0 are equal. NOT compared: 005d93b0 005d9aa0 006d1250 0071c2d0 0071c360 0071dd50; compare them in that kit.
- FableTextureLayerRecord (SR7 ruling 2): do not ship it; leave the two copies in 00721a50 declared only.
- 00beeda0 is also in HDR_BLENDDESC (declaration only for 005bb346): make both edits at once.
- FABLE_RETAIL_CSUBDEF_CLASS_BASE is read by no header: leave the line out.
- Wrong selves of called rows (0081b160 006ca8b0 0071f570 00786580 0071f710 0071edd0 0071f5e0 0071fac0 009fa340) are not edited: the kit binds the right name by a table line. Same for the binders 007214a0 00720710 00721960 00721360 00721740 007218e0 00bef350.

## Read or inferred
- Read: objects of SR2, SR7, SR13, HEAD objects, retail bytes, OLD_COPIES.tsv. Inferred: the four drafts 006cacb0, 00721e20, 006caba0 and 005b1efc.

STATUS: WAITS (for 005b1efc to turn pick-any, with 0071d940 made equal); then READY TO TRY (drafts 006cacb0, 00721e20, 006caba0)

NOTE from main, 2026-12-22 06:10: 00721060 is NOT "no edit". SR13 measured its copies of the two TEXTURELAYER homes: 60 v 151 and 56 v 144 bytes. Sheet TEXTURELAYER makes 00721060 declaration-only for both helpers; that kit edits the row, before or together with this one.
