# runs/ic (DEF56): the last 6 of 0x004292C0's made-up binders call it by its bound STLport spelling (PRIORITY def56)

As run ib (same opt-in, same cast-only call), on the six larger rows. The two lines are placed after each row's leading comment block,
before any include (so the define precedes every inclusion of stlport/fable_map.h).

| row | made-up callee spelling deleted | other change |
|---|---|---|
| 0x0045DE67 COpinionReactionMaskDef::Transfer | `?Increment@SRbGlobal@@SAPAUSReactionNode@@PAU2@@Z` | the row-local `SRbGlobal` struct goes |
| 0x0045F178 COpinionSourceDef::Transfer | `?RbIncrement@@YAPAUSRbNode@@PAU1@@Z` | - |
| 0x00463334 CPersistContext::TransferMap | `?_M_increment@@YAPAUSMapNode@@PAU1@@Z` | (already included fable_map.h; the define now precedes it) |
| 0x0065A1FD CTCVillage::IsHeroMurderer | `?_M_increment@_Rb_global@@SAPAUSRbNode@@PAU2@@Z` | the row-local global `_Rb_global` goes; its row-local empty `std::bitset` stand-in and `std::pair` clashed with the shared STLport ones, so it takes the shared `bitset<274>` with `FABLE_RETAIL_STLP_BITSET_TEST_DECL` (test() declared only: the call to 0x00410DE0 stays) and drops `_pad24[0x20]` (m_interfaces stays +0x44) |
| 0x0065CE56 CTCVillage::RemoveApologiseableCrimes | `_RbIncrement` | - |
| 0x005B406D CTCInventoryClothing::SetThingAsWearingSelectedClothes | `?_M_increment@@YAPAUSNode@@PAU1@@Z` | - |

- 0x005B406D is named in T3 nf307's reason text (binder of 0x00706640), not in the address column: land_check's t3_mentions does not hold
  it, and this run does not touch the RemoveAllAppearanceModifiers call nf307 is about.
- Tests unchanged (all six PASS against the new objects). TABLE_CHANGES: 6 deletes. No add (spelling already bound; witness stage: no missing pair).
- No T3 hold. No header change. No `// Flags:` change (0x0045F178 keeps `/GS`, 0x00463334 its empty line; catalog CompilerFlags unchanged).

## Gates (evidence/)
- Grades: non-strict RELOCATION_MATCH PASS HEAD and new, 6 / 6. Strict HEADER_POLICY HEAD and new for all 6, the same SHARED_HEADER_AVAILABLE
  classes; the only WARN change is the RELOC_NAME warning for the made-up callee going.
- relsym 6 objects, 0 problems. ppcheck 6 same. vtgate2 / vtmi GATE2 OK HEAD and new.
- pk_all v HEAD: the same symbols and verdicts per object, no gained copy. NEQ: 0x00463334 `??8?$CBasicString@D@@QBE_NPBD@Z` (0x004115A0) and
  `?find@?$map@VCCharString@@J...` (0x0042BEF2); 0x005B406D `?HasTC@CThing@@...` (0x004118C0) and `?LowerBound@?$CVectorMap@...` (0x0040F020).
  All four are HEAD's: symeq-identical, relocations included, to the landed HEAD object of the same row (NEQ_HEAD_PARITY.txt); none new.
  PK_MAIN.txt: identical against the main repo's bindings.
- Tracker: ic alone 0 moves; ib + ic (TRACKER_trkrun_ib_ic.txt): 0x004292C0 split_unknown -> agree_descriptive (all 20 made-up binder lines
  gone). Witness (ib + ic): reproduced 14 / 14 table lines, no missing pair in 20 rows, no derived add or slot line.
- land_check pre: screen OK, stops at the claim line; lcrest PASS.
