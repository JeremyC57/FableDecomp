import sys
S='/opt/fable_lane';K=S+'/p9_b4/'
def own(n): return {l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(K+'k_s%s/own.tsv'%n)}
KEPT=set('00567350 005657c0 00f26f00 0057f279 0057f338 006d3770 0076f740'.split())
def mk(n,groups,intro,extra,subj,body):
    o=own(n); allr=[a for g in groups for a in g[2]+g[3]+g[4]]; rows=[a for a in allr if a not in KEPT]; ref=open(K+'k10/'+{'13':'rowsS13.txt','12':'rows14.txt'}[n]).read().split(); assert sorted(rows)==sorted(ref),(set(rows)^set(ref))
    X=lambda a:'0x'+a.upper()+('*' if a in KEPT else '')
    t=''.join('| %s | %s | %s | %s | %s |\n'%(g[0],g[1],' '.join(X(a) for a in g[2]),' '.join(X(a) for a in g[3]),' '.join(X(a) for a in g[4]) or '-') for g in groups)
    ch=[a for a in rows if o[a][0]!=o[a][1]]
    s='''# B_STRONG_%s: %s

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_%s.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at __BASE__. Gated at __GATED__.

**Problem.** %s
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each edited STLport helper row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist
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

if sys.argv[1]=='13': mk('13',[
('ctxitem','CTCInventory::CContextSensitiveItem: static ContextSensitivePreferredItems (Ego_d); push_back in Ego_r and FableWin',L('005924d0 005924f4'),L('00593f39 00594782'),[]),
('housepos','std::pair<const CRegion*, C3DVector>: CTCHeroStats::HousePositions (Ego_r); vector instances in both',L('0057f658 0057f683'),L('00580a7b 00581132'),[]),
('activity','CTCHeroOnlineScoreboard::CActivity: element of ActivityInfo in both PDBs, 16 bytes',L('005657c0 00566430 00567350'),L('00568fc0 00569550'),L('00562ff0')),
('fadeinout','CFadeInFadeOutBase (28 bytes): CTCInventory.ContextSensitiveFadeTimes (Ego_r); resize and reserve of vector<CFadeInFadeOutBase> in both PDBs',L('00592d97 0059264a 005927ab 00592fd5 00593851'),L('00594880 00594a73'),[]),
('flares','CEngineOcclusionManager::COccluderFlareEntry (28 bytes): CEngineOcclusionManager::FlareTests (Ego_r)',L('00b8eed0 00b8e930'),L('00b8f370'),[]),
('marriage','CHeroMarriageInfo (24 bytes): CTCHeroStats::Marriages (Ego_r)',L('0057a3a2 0057f24e 0057f279 0057f2d1 0057f338'),L('00580928'),[]),
('entityscript','std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (16 bytes): element of CScriptBase::EntityScripts in both PDBs',L('00cba3e0 00cba420'),L('00cbc850'),L('00cb88b0')),
],('seven families of STLport vector helpers get their real element type, and their callers bind them',
'Fifteen helpers and one element copy constructor carry made-up names (`UninitCopy_...`, `SRecord1C`, private namespaces, a missing allocator argument) or are reached under one,\nand so are the vector members that call them.'),
("""**Rows with a different kind of edit.**
- 0x0057A3A2: the row was a free function on a stand-in struct. It is `CHeroMarriageInfo::CHeroMarriageInfo(const CHeroMarriageInfo&)` (the same spelling in the Ego_r and FableWin name sets), now emitted
  from the body in engine/CHeroMarriageInfo.h. It is compiled for size, as its callers are: the section alignment goes from 16 to 1, and the retail address is 2 mod 16
  (ruling R1c). Bytes are equal. respell_batch does not pass the address to leafeq.py, so the build used a copy of the tool that does (one argument, as gate step 7d has it).
- 0x00CB88B0: caller of the entity-script map; its row-local model is replaced by the shared headers.
- 0x00562FF0 (~CTCHeroOnlineScoreboard): the range destroy moves into `std` and `CActivity` becomes the nested class; the rest of its HEAD text is untouched.
- 0x00593F39 calls 0x00592260 (`allocator::allocate`, held by A, not touched) as a member of `allocator<CTCInventory::CContextSensitiveItem>`; only the binding line is added.

**0x00592D97 lands in its compiler-generated form.** The edited helpers emit a copy of this constructor, and its row was a strong definition on a local model. The four conditions of the owner decision of 2026-12-19:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list the copy constructor of CFadeInFadeOutBase as compiler-generated (compgen=1); its default constructor and destructor have compgen=0.
2. Retail bytes: 0x00592D97 copies every member once and does nothing else (the four colour bytes in the order of the inline CRGBColour copy).
3. Match: MATCH as at HEAD, 84 bytes, leaf equal. The copies its four callers emit are comdat_cmp IDENTICAL to it.
4. Name: `??0CFadeInFadeOutBase@@QAE@ABV0@@Z` is the row's own name at HEAD already; it does not change.
The instantiation in that row only makes the compiler emit the constructor. It is scaffolding, not retail.

**The flare vector gives the camera-tag names back.** Retail has two STLport vectors with 28-byte elements. The landed 0x00B8F370 was named `_M_insert_overflow` of the camera-tag vector, so the table
binds the camera-tag helper names to 0x00B8EED0 and 0x00B8E930. They are the flare vector's:
- 0x00B8F370 is called only from 0x00B8F625, in `_M_fill_insert` 0x00B8F4E0 of the flare vector, which resize 0x00B8F780 calls on FlareTests. 0x00B8F4E0 is landed and binds all three rows under the names used here.
- 0x00B8EED0 is called from 0x00B8F3CB, 0x00B8F438 (in 0x00B8F370), 0x00B8F581 and 0x00B8F5E9 (in 0x00B8F4E0).
- 0x00B8E930 is called from 0x00B8F41C (in 0x00B8F370), 0x00B8F5C9 (in 0x00B8F4E0) and 0x00B8EF4A. The last lies in the 18-byte wrapper 0x00B8EF40, which is not landed; no call, jump or address constant refers to it.
After this kit the camera-tag helper names are bound nowhere. B_CAMERATAG_1, a later kit, gives them to their owners 0x004CFA10 and 0x004CFA70; until then those two keep their HEAD names. No name has two addresses at any step.
0x00B8F370 is open in group 4 of LINK_BREAKING_OPEN; the two helpers (group 2) need it, because it is the row that binds them wrongly.

**Two table lines written after the build.** The delete lines of the old spellings `std::fill` for 0x0059264A and 0x0057F279. respell_batch kept them because the text of 0x00758220 names `std::fill`, and that thin row has
no census entry. In the symbol index of all landed objects only the kit's own 0x00594A73 and 0x00580928 use these spellings (RESIDUAL_OK.tsv).

**Homes that turn from strong to pick-any.** Every landed copy was compared before the build. `logs/emitters.txt` lists each landed
row outside the kit that emits a copy of a new self (from the symbol lists of the landed objects) with its comdat_cmp result: all IDENTICAL. 0x0058044A is the only one for the marriage homes 0x0057F24E and 0x0057F2D1.
0x00CBC850 emits a copy of both 0x00CBA3E0 and 0x00CBA420, so the three stay in one kit.

**Link order.** Three rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: 0x00593F39 calls 0x005924D0 and 0x005924F4, 0x00594880 calls 0x00592FD5 and 0x00593851, and 0x00CB88B0 binds 0x00CB9840 and
0x00F359F0 under wrong names. All other rows are listed.

**Left (families that were planned with these rows).** Landed callers emit a copy of the growth function that differs from the home, and the existing opt-ins for out-of-line helpers do not make it equal:
- EHeroAbility (homes 0x005F79BD 0x005F8220 0x005F9495 0x005F9633, caller 0x005F82FB). With the opt-ins the copies in 0x005F1B10 and 0x005F519F are 175 bytes, in 0x005F6E40 170, against 180 at 0x005F9495; the first two
  then hold an equal copy of 0x005F79BD, the third does not.
- CBodyPartMesh and its CVectorMap (homes 0x0086D870 0x0086E3B0 0x0086E4B0 0x0086E5C0). The opt-ins make 0x006755A0 equal. 0x0086BFB0 still differs at 0x0086E5C0 (348 bytes against 333), and 0x0086E880 and 0x0086EA80
  hold short stand-in bodies (42 and 35 bytes) of 0x0086E3B0 and 0x0086E4B0.
- CProng (0x006EFF60 and its vector) and the camera-tag vector follow in B_CAMERATAG_1.
- 0x00594D36 (`pair<long, CDefPointer<const CContextSensitiveItemDef> >`, with 0x00593800 and 0x0059382B) waits: its caller 0x00594E15 is held by A.
- 0x00CB8960 waits for the second header kit; it keeps its HEAD names, so 0x00CB9840 and 0x00F359F0 still have a second spelling, bound by that row.
""",'0x00B8EED0 and 0x00B8E930 have new test texts, on engine/CEngineOcclusionManager.h: the old ones linked the rows under their made-up names. 0x00592D97: the test text only declares the constructor now, so that it tests the row; before, it had a copy of its own. The cases are the same.','')
,'land: B_STRONG_13, seven families of STLport vector helpers on their real element types',
'30 rows. STLport vector helpers, two element copy constructors and the vector members that call them use the real element types, so homes and callers share one spelling.')
if sys.argv[1]=='12': mk('12',[
('input_package','CInputEventPackage: CInputManager.LoadedEventPackages (Ego_r); push_back and reserve in both PDBs',L('009f6c00 009f6c90 009f6e00'),L('009f6ed0 009f6fe0'),L('009f5c80 009f69b0')),
('pair_long','std::pair<CCharString, long>: reserve in Ego_r and FableWin; reached from CTCWife::OnSerialise 0x006D2BD0',L('006d3770 006d37b0'),L('006d4680 006d4750 006d4970'),L('006d2bd0')),
('weapontrail_points','std::pair<C3DVector, C3DVector>: signature of CTCWeaponTrail::GetLastWeaponTrailPoints 0x0076E4D0',L('0076f780 0076f7d0'),L('007700d0'),L('0076e4d0')),
('weapontrail_strings','std::pair<CCharString, CCharString>: CTCWeaponTrail.HelperNames (Ego_r)',L('0076f700 0076f740'),L('007704a0'),L('0076eb00')),
('soulswave','CHeroSoulsWaveDef (0x38 bytes): the copies store its vftable 0x012FB498; vector instances in the PDBs',L('00f26f00 00f27d50'),L('00f27bc0'),[]),
('pair_float (rest)','std::pair<CCharString, float>: signature of C3DAnimationStats::GetAllEvents 0x00A50BF0 (both PDBs)',L('00a55880'),[],L('00a50bf0')),
],('six more families of STLport vector helpers get their real element type, and their callers bind them',
'Nine STLport helpers carry made-up names (`UninitCopy_...`, `SElem`, private namespaces) or are reached under one, and so are the vector members that call them.\nExcept for soulswave, these are the rows that B_STRONG_10 had to leave out: a landed caller of each family emitted a copy of `_M_insert_overflow` (or of `__copy`) that differs from the home.'),
("""**This kit comes after B_STRONG_10.** It uses the name `_M_clear` of vector<pair<CCharString, long> > for 0x006D45C0; 0x00A55500, a row of B_STRONG_10, gives that name up.

**The callers that emitted a different copy.** Each now emits a copy that is comdat_cmp IDENTICAL to the home (`logs/copies.txt`, `logs/strongdef.log`).
- 0x006D2BD0, 0x0076E4D0: the two existing opt-ins for out-of-line `__uninitialized_copy` / `_fill_n`, as retail calls them. Nothing else changes.
- 0x0076EB00: the same, and `_M_clear` (0x007701C0) is declared only, for this one element type. Under this row's inline budget its body would be expanded into the `_M_insert_overflow` copy.
- 0x00A50BF0: the row had a whole local namespace `std` (about 40 lines). It now uses the shared stlport/fable_containers.h, stlport/fable_map.h and engine/C3DAnimationStats.h, with opt-ins that exist. No header edit.
- 0x00A55880: `pair` is a struct, the value is float and the iterator is the const one: the spelling its landed caller 0x00A50BF0 already binds.

**0x009F69B0 lands in its compiler-generated form.** The four conditions of the owner decision of 2026-12-19:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list the copy constructor of CInputEventPackage as compiler-generated (compgen=1); its three other constructors have compgen=0.
2. Retail bytes: 0x009F69B0 copies every member once, in member order (Events through its copy constructor 0x009F66A0, then TimeStamp, Checksum, MousePos, JoystickPos), and does nothing else.
3. Match: it grades as at HEAD, 79 bytes, leaf equal. The copies its callers emit are comdat_cmp IDENTICAL to it.
4. Name: `??0CInputEventPackage@@QAE@ABV0@@Z` is the row's own name at HEAD already; it does not change.
The instantiation in that row only makes the compiler emit the constructor. It is scaffolding, not retail.

**Other row edited by hand.** 0x009F5C80 (~CInputManager): the package range destroy is now `std::__destroy_aux`.

**One caller left under an old name.** 0x009F5D70 (CInputManager::LoadAllEventPackages) binds push_back 0x009F6FE0 as a member of a local `CInputEventPackageVector`. It did not match the old self either.
The row now has a proven name, so its status goes from split_unknown to split_fixable (EXPECTED_MOVES.tsv). The caller is not claimed for this kit.

**Not touched.** The selves of 0x009F66A0 (no allocator argument) and 0x007701C0 (a made-up destructor name) differ from the shared-header spelling under which these rows call them, as they did at HEAD.

**Link order.** Seven rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: 0x009F5C80 calls 0x009F6E00, 0x006D4970 calls 0x006D4750, 0x00F27D50 is the callee that 0x00F27BC0 names wrongly, and
0x006D2BD0, 0x0076E4D0, 0x0076EB00 and 0x00A50BF0 emit the copies described above. All other rows are listed.

**Still open.** composite_blend (0x006CB010, 0x0070A570) follows after the CTCHEROMORPH kit, which holds 0x005BA48A.
""",'0x009F69B0: the test text defines the destructor of its CInputEvent, which the object now refers to. The cases are the same.','')
,'land: B_STRONG_12, six more families of STLport vector helpers on their real element types',
'23 rows. STLport vector helpers, the vector members that call them and their outside callers use the real element types, so homes and callers share one spelling.')
