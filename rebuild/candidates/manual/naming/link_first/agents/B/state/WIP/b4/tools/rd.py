import sys
S='/opt/fable_lane';K=S+'/p9_b4/'
def own(n): return {l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(K+'k_s%s/own.tsv'%n)}
KEPT=set('006cac20 009ca190 006d3770 0076f740 005f7c13 005657c0 00567350 0086d530 0086d8c0'.split())
def mk(n,groups,intro,extra,subj,body):
    o=own(n); allr=[a for g in groups for a in g[2]+g[3]+g[4]]; rows=[a for a in allr if a not in KEPT]; ref=open(K+'k10/rows%s.txt'%n).read().split(); assert sorted(rows)==sorted(ref),(set(rows)^set(ref))
    X=lambda a:'0x'+a.upper()+('*' if a in KEPT else '')
    t=''.join('| %s | %s | %s | %s | %s |\n'%(g[0],g[1],' '.join(X(a) for a in g[2]),' '.join(X(a) for a in g[3]),' '.join(X(a) for a in g[4]) or '-') for g in groups)
    ch=[a for a in rows if o[a][0]!=o[a][1]]
    s='''# B_STRONG_%s: %s

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_%s.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at __BASE__. Gated at __GATED__.

**Problem.** %s
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each edited STLport row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist
(FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL and the like). No header edit. Homes and callers then agree on one spelling, and
every home is a pick-any COMDAT, as a template instance is in the retail build.

**Rows (%d).** T is the element type. "Homes" are the helpers whose binding was wrong, "vector members" the callers that are homes themselves, "callers" the rows edited only
so that they use the right callee name. A star marks a home that is bound, not edited: it has the right name and is pick-any at HEAD already, and every copy of it in this kit is comdat_cmp IDENTICAL to it.

| Group | T and its evidence | Homes | Vector members | Callers |
|---|---|---|---|---|
%s
**Self changes: %d of %d rows.** SELF_SYMBOLS.tsv has the list. The element types come from both PDBs (member types and the vector instances they hold) and from the callers, as the table
says. The STLport internals (`__uninitialized_copy`, `_M_insert_overflow` and so on) are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared
header emits, which 0x004C2C50-style landed rows already use. So there is no DESCRIPTIVE line. Several bodies have byte twins with another element type; only the callers separate them.

%s
**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits.

**Tests.** `logs/kit_tests.log`. %s
**Moves.** EXPECTED_MOVES.tsv.
%s
## Landing

- Queue subject: %s
- Body: %s
'''%(n,intro[0],n,intro[1],len(rows),t,len(ch),len(rows),extra[0],extra[1],extra[2],subj,body)
    s=s.replace('which 0x004C2C50-style landed rows already use','as in the rows landed before')
    open(K+'k_s%s/README.md'%n,'w').write(s)
L=lambda s:s.split()
mk('10',[
('gametext_group','NGameText::CDataBankGroupEntry: CDataBank.GroupEntryBuffer (Ego_r); reserve in FableWin',L('009ca530 009cac00'),L('009cb5c0 009cb790'),L('009c8660')),
('gametext_tag','NGameText::CTextTag: CTextEntry.Tags (Ego_r); resize in Ego_r and FableWin',L('009c9cc0 009ca190'),L('009cad20'),[]),
('pair_float','std::pair<CCharString, float>: CFillEvents.Events (Ego_r) and the signature of C3DAnimationStats::GetAllEvents 0x00A50BF0; reserve in both',L('006fb1c0 006fb200'),L('006fc130 006fc520 00a55500'),L('006fcc80')),
('skeletal_morph','CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph: CMorphSet.SkeletalMorphs (Ego_r)',L('0086ab10 0086ab50'),L('0086d370 0086d7d0'),L('0086b900')),
('genericvar','CGenericVar: vftable 0x0129C3E4 stored by the copies; push_back and reserve of vector<CGenericVar> in both',L('009ee0a0 009ee100'),L('009efa50'),[]),
],('five families of STLport vector helpers get their real element type, and their callers bind them',
'Ten STLport helpers (`__uninitialized_copy`, `__uninitialized_fill_n`, `__destroy_aux`) carry made-up names (`UninitCopy_SPair...`, `SElem`, private namespaces) or\nare reached under one, and so are the vector members that call them.'),
('''**Rows that keep their text, with small edits.**
- 0x009C8660: the group range destroy is now `std::__destroy_aux`. The text-entry range keeps its HEAD name (0x009CABC0 is not in this kit).
- 0x0086B900: the local vector gets its allocator argument and the protected member.
- 0x006FCC80: a made-up body of `_M_insert_overflow` (a stand-in that would have taken the home's name) is removed; the shared header supplies the real one.

**Row count.** The kit was built with 39 rows first (the plan's 41, plus 0x009EE0A0 and 0x009EE100, less four homes that need no edit). Step 6b, run alone, found clashes in five families and at 0x00A55880, so
those 18 rows wait for later kits: composite_blend, input_package, pair_long, both weapontrail families, and 0x00A55880.

**What agrees from outside the kit.** Four landed rows already bind four of these rows under the new spellings: 0x009C87C0 (0x009CAC00), 0x009CAF60 (0x009CAD20),
0x009EFDF0 (0x009EFA50) and 0x00A50BF0 (0x00A55500). For genericvar, A's LF22_TINST_X1 lists the spellings it expects at 0x009EFA50 (`logs/HAND.tsv` there); they are the ones used here.

**Not touched.** 0x00A55880 keeps its HEAD name for 0x006FC130, so that table line stays. The element copy constructor and `_M_clear` of the pair_float vector (0x006FBE60) are called under the shared-header spelling.
''','No test text changes.',''),
'land: B_STRONG_10, five families of STLport vector helpers on their real element types',
'21 rows. Ten STLport vector helpers and the vector members that call them become explicit instantiations of the shared templates on their real element types, so homes and callers share one spelling.')
mk('11',[
('ability','EHeroAbility: CTCInventoryAbilities::ReceivedAbilityOrder and AssignedAbilities (both PDBs)',L('005f79bd 005f7c13 005f8220'),L('005f9495 005f9633'),L('005f82fb')),
('ctxitem','CTCInventory::CContextSensitiveItem: static ContextSensitivePreferredItems (Ego_d); push_back in Ego_r and FableWin',L('005924d0 005924f4'),L('00593f39 00594782'),[]),
('housepos','std::pair<const CRegion*, C3DVector>: CTCHeroStats::HousePositions (Ego_r); vector instances in both',L('0057f658 0057f683'),L('00580a7b 00581132'),[]),
('activity','CTCHeroOnlineScoreboard::CActivity: element of ActivityInfo in both PDBs, 16 bytes',L('005657c0 00566430 00567350'),L('00568fc0 00569550'),L('00562ff0')),
('bodypartmesh','CRandomAppearanceMorph::CBodyPartMesh (24 bytes) and CVectorMap<unsigned long, CTextureMorph> (0x0086D530, 0x0086E4B0): both PDBs',L('0086d530 0086d870 0086d8c0'),L('0086e3b0 0086e4b0 0086e5c0'),[]),
],('five families of STLport vector helpers get their real element type, and their callers bind them',
'Thirteen STLport helpers carry made-up names (`UninitCopy_...`, private namespaces, a missing allocator or template argument) or are reached under one, and so are the vector\nmembers that call them.'),
('''**Rows with a different kind of edit.**
- 0x005F82FB: the made-up `CForwarder_005f82fb::Forward` is STLport's `__copy_backward_ptrs<EHeroAbility*, EHeroAbility*>`. Its one callee is `__copy_backward` 0x005F7C13, called with (first, last, result, a
  one-byte tag, 0); the text is that of the landed 0x0048563D. The function has no direct caller in the image. `__copy_backward` is only declared there: with this function's frame-pointer
  setting the compiler would emit a copy that differs from the home.
- 0x00562FF0 (~CTCHeroOnlineScoreboard): the range destroy moves into `std` and `CActivity` becomes the nested class; the rest of its HEAD text is untouched.

**What agrees from outside the kit.** Seven landed rows bind seven of these homes already under the new spellings: 0x005F8EC0, 0x005F9BCD, 0x005F9DF8, 0x00569D90, 0x0086E1C0, 0x0086E880, 0x0086EA80.

**Not touched.** 0x00592260 (`allocator::allocate`, held by A): 0x00593F39 now calls it as a member of `allocator<CTCInventory::CContextSensitiveItem>`; only the binding line is added.

**Left (7 rows).** The camera-tag family (0x004CFA10, 0x004CFA70, 0x004D1360, 0x004D18E0) waits for its own kit: the landed 0x00B8F370 holds its names for the 28-byte COccluderFlareEntry, so the table binds them to
0x00B8EED0 and 0x00B8E930. All seven rows have to move together. The family of 0x00594D36 (`pair<long, CDefPointer<const CContextSensitiveItemDef> >`: 0x00593800, 0x0059382B, 0x00594D36) waits: its caller 0x00594E15 is held by A.
''','0x005F8220 has a new test text: the old one linked the row under its made-up name. The cases are the same.','')
,'land: B_STRONG_11, five families of STLport vector helpers on their real element types',
'21 rows. Thirteen STLport vector helpers and the vector members that call them become explicit instantiations of the shared templates on their real element types, so homes and callers share one spelling.')
