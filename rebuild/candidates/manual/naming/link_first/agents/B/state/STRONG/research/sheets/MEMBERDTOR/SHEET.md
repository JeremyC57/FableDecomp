# MEMBERDTOR: four member destructors of four classes (each part can be a kit of its own)

## Names
- 004dfa66 ??1?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@QAE@XZ. Sources: Ego_r.pdb member type at the called offset of the one calling class, and the landed name of the callee (__destroy_aux, _M_erase, clear).
- 004dfb47 ??1?$_List_base@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@XZ. Sources: Ego_r.pdb member type at the called offset of the one calling class, and the landed name of the callee (__destroy_aux, _M_erase, clear).
- 0058060d ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@@std@@QAEXXZ. Sources: Ego_r.pdb member type at the called offset of the one calling class, and the landed name of the callee (__destroy_aux, _M_erase, clear).
- 0066a1c0 ??1?$_List_base@V?$CCountedPointer@VCCreatureActionBase@@@@V?$allocator@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@std@@QAE@XZ. Sources: Ego_r.pdb member type at the called offset of the one calling class, and the landed name of the callee (__destroy_aux, _M_erase, clear).

## Rows to edit (9; symbols and opt-ins: rows.tsv)
- 004dfa66 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/004dfa66.cpp): ~vector<CMultiStaticMeshEntryDef>: explicit instantiation, the landed form of 0x004533E3; strong becomes pick-any.
- 004e3210 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/004e3210.cpp): the member call through std::vector<CMultiStaticMeshEntryDef>. Its own name stays here (the PDB name ??_GCMultiStaticMeshDef@@UAEPAXI@Z needs the class; separate).
- 004dfb47 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/004dfb47.cpp): ~_List_base<std::pair<CIntelligentPointer<CThing>, long>>: explicit instantiation with clear declared only, the landed form of 0x005931F5; strong becomes pick-any.
- 004dd641 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/004dd641.cpp): clear() of the same list: explicit instantiation, the landed form of 0x0065FE69; the made-up CRetailList class goes.
- 004e4045 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/004e4045.cpp): the member as std::list<pair<CIntelligentPointer<CThing>, long> > in place of CComponentTrapList. The self is right and stays.
- 0058060d (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/0058060d.cpp): clear() of the map<CCharString, CTCHeroStats::MirroredCriminalStatus> tree: explicit instantiation, frame of the landed 0x0057FEFB.
- 00580a64 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/00580a64.cpp): ~_Rb_tree of the same tree (jump twin 0x0058112D = ~map, RC1): explicit instantiation.
- 0066a1c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/0066a1c0.cpp): ~_List_base<CCountedPointer<CCreatureActionBase>>: explicit instantiation with clear declared only, the landed form of 0x004AB420; strong becomes pick-any.
- 00719cb0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/MEMBERDTOR/src/00719cb0.cpp): the member call through std::_List_base<CCountedPointer<CCreatureActionBase> >. Its own name and CActionFireProjectileWeapon_Destruct stay (class port is separate).

## Settled: do not decide again
- Parts: (1) 004dfa66 + 004e3210, (2) 004dfb47 + 004dd641 + 004e4045, (3) 0058060d + 00580a64 (+ 005814e5), (4) 0066a1c0 + 00719cb0. No row is shared between parts.
- Part 3, 005814e5: the row has its own local class CTCHeroStats, so the nested type cannot be named there without the shared header. Declare inside that local class, before the first member, `struct MirroredCriminalStatus;`, and give OutstandingCrimes the type std::map<CCharString, MirroredCriminalStatus> with FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY and stlport/fable_map.h (needs the header CCharString: FABLE_RETAIL_CCHARSTRING, fable_string.h instead of the local one). If that moves bytes, leave the row as it is: the binding ??1CCriminalStatusMap@@QAE@XZ | 00580a64 | 005814e5 stays valid and the two homes land without it.
- Part 2: 004e4045 keeps its row-local CTCBase and CDefPointer; do not add another local model.
- Part 2, 004dd641: retail calls ~CBaseIntelligentPointer 0x00A01C10 on the element directly. If the shared text calls a deleting destructor of the pair instead, do not copy the landed 0065e4d1 (its element goes through the virtual slot); keep the present loop as the body of a std::_List_base member and change only the class and the name.
- Library names in the ~_List_base and ~_Rb_tree form follow LISTDTOR and RC1; do not name these bodies ~list or ~map.

## Read or inferred
- Read: all rows, retail bytes of the homes, member types.
- Inferred: that the map and list members destroy through the declared-only base with no other code (landed so elsewhere).

## Check against the present HEAD (SR26)
- No row changed since, none is held. The four homes (004dfa66, 004dfb47, 0058060d, 0066a1c0) are what the link needs, with their own-name neighbours 004dd641 and 00580a64. 004e3210, 004e4045 and 00719cb0 bind private names: alias, leave; take them only if the first try holds. 005814e5: no edit.
- 004dfa66 and 0066a1c0 stand in the list of SR25 too; they are built here. Fits in one kit with STLHOMES_1.

STATUS: READY TO TRY (the six bodies first, then 004e4045, 004e3210, 00719cb0)
CHECKED AT 5af3fec296
