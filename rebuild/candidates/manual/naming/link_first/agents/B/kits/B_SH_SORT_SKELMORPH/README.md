# B_SH_SORT_SKELMORPH: 24 rows, the skeletal morph sort, the blurred attitudes vector and four container destructors on the shared STLport templates

Account B link-first kit (B6), strong copies, wave 2. Built at 5c504d3c33. Gated at b323cd7185. No header edit.

**Problem.** Fifteen rows hold an STLport instance, or an implicit copy constructor, as a strong body over a row-local model, most of them under a stand-in name (`T::OnKill`, `OnReadFinished`, `SetupStream`). Their callers bind those stand-ins, so the link
cannot join them with the copies other files hold.

**Fix.**
- **Skeletal morph sort.** 0x0086C620 (`__linear_insert`), 0x0086C830 (`__insertion_sort`), 0x0086DD80 (`sort`) and 0x0086DE90 (CVectorMap::Sort) are the shared templates over pair<long, CRandomAppearanceMorph::CSkeletalMorph>. 0x0086BB60 already
  binds `sort` by this name.
- **Blurred attitudes.** 0x0067C6D0, 0x0067C720, 0x0067C7E0, 0x0067C8B0, 0x0067C9F0, 0x0067CA70 and 0x0067CB20 use stlport/fable_containers.h and engine/CBlurredAttitudesDef.h. 0x0046EE98 is the header's
  copy constructor of CParentDefClassBase, and 0x006250B0 uses engine/NUISystem_CUIStateDef.h, so its copy of 0x0046EE98 equals the home. It holds the real vtable of the class now, so 0x00625150 (slot 20, GetSizeofClass) gets its PDB name.
- **Container destructors.** 0x004DFB47 and 0x004DD641 are ~_List_base and clear of CTCDExplosiveTrail::ComponentTraps, 0x0066A1C0 is ~_List_base of the action list in CActionFireProjectileWeapon, 0x00580A64 and 0x0058060D are ~_Rb_tree and clear of
  CTCHeroStats::OutstandingCrimes, and 0x004DFA66 is ~vector of CMultiStaticMeshDef's entries. Their callers 0x004E4045, 0x00719CB0, 0x005814E5 and 0x004E3210 hold the real member type and bind them by name.

**Names.**
- CBlurredAttitudesDef, CParentDefClassBase and NUISystem::CUIStateDef copy constructors, CUIStateDef::GetSizeofClass: Ego_r.pdb and FableWin.pdb. The landed callers of 0x006250B0 already use its name with the namespace.
- 0x0086DE90: FableWin.pdb `?Sort@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@..`. The same PDB has `sort` and `_Insertion_sort` over this element in random_appearance_morph.obj, in the debug library's spelling.
- The others are STLport 4.6 template instances. Their element types are the members' types in Ego_r.pdb. A list or tree destructor is a jump to its `_Base` part, so the 23- and 25-byte bodies are ~_List_base; the jumps stand behind the list constructors.

**Home changes.** Strong to pick-any, bytes unchanged: 0x0046EE98, 0x004DD641, 0x004DFA66, 0x004DFB47, 0x0058060D, 0x00580A64, 0x0066A1C0, 0x0067C6D0, 0x0067C9F0, 0x0067CA70, 0x0067CB20, 0x0086C620, 0x0086C830, 0x0086DD80 and 0x0086DE90. Thirteen are
instances of shared templates; 0x0046EE98 and 0x0067C6D0 are implicit copy constructors.
Every landed row that defines one of the fifteen names was compiled and compared with its home (`logs/DEFINERS.tsv`, 34 pairs). Outside the kit only 0x0066A1C0 has such copies, in 0x006661B0 and 0x00716790. All are identical.

**Scaffolding.** 0x0046EE98 copies a CLightningDef in an anonymous-namespace helper, as the landed 0x0045896B does, because CParentDefClassBase is abstract. 0x006250B0, 0x0067C6D0, 0x0067C9F0, 0x0067CA70 and 0x0067CB20 destroy a local object in such a helper:
VC7.1 then expands the destructor in the deleting-destructor copy that the vtable pulls in, as the homes 0x00625160 and 0x0067C520 have it.

**Vtable (VT_ACCEPT.tsv, one line).** 0x006250B0 now emits the real vtable 0x0125871C of NUISystem::CUIStateDef. All 25 slots read OK, slot 20 because 0x00625150 has its PDB name in this kit. vtgate2 still reports RETAIL_LONGER and RTTI_SLOTS for the
table, because the next dword (0x01258780 = 0x00720050) could be a code address. It is the start of the UTF-16 string "Prerequisites", which code references by its own address, so the table ends after slot 24 (0x004303E0). The recorded verdict
(`logs/vt_006250b0.expected`) holds no slot line. The same case was accepted for 0x00447A40 ("Assigned to Xbox pad", pass 33 g44) and in NE3_FIX_1 ("userst.ini").

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None is gained. 0x0067C720, 0x0067C7E0 and 0x0067C8B0 keep the 102-byte copy of 0x00431F10 that they hold at HEAD, and 0x005814E5 keeps its copy of 0x0041C500.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00457E3A 0x004584C7 0x004CFA10 0x00521620 0x0052BBE0 0x00534760 0x00543810 0x00566430 0x005790C3 0x0057F24E 0x0057F658 0x005924D0 0x00593851 0x005B1479 0x005C2929 0x005E16F0 0x005F9F14 0x005F9F37 0x00623700 0x00675820 0x006A3130 0x006B7B70 0x006CAC20 0x006E1D80 0x006E1F80 0x006E65A0 0x006EFE10 0x006EFEC0 0x006F10F0 0x006F14A0 0x00708B60 0x00720270 0x00737190 0x0076F700 0x0076F780 0x00786DA0 0x0086E710 0x008AC140 0x009B2620 0x009F6C00 0x00B8EED0 0x00BDBB70 0x00CBA3E0.

**Left.**
- 0x0067CC50 (`_M_fill_insert` of the blurred attitudes vector) matches on the shared headers, but it would gain a referenced differing copy of 0x00431F10 (102 bytes against 77). It keeps its local model and stand-in callee names.
- 0x0086CC50, 0x0086BB60 and 0x0086D740 wait for 0x0086BFB0, whose copy of 0x0086CC50 differs (226 bytes against 213).
- 0x00471F97 keeps a self that spells the allocator of its vector as a struct; the kit binds the right name by a table line.
- 0x0086E090 keeps a stand-in spelling of 0x0086DD80, 0x0067C980 those of 0x00431F90 and 0x00471E44, 0x00471F60 that of 0x00471F97, and 0x004EBDF1 that of 0x0046EE98.
- 0x00630350 keeps the spelling of the vtable 0x0125871C without the namespace.

**Moves.** EXPECTED_MOVES.tsv (21).

## Landing
- Queue subject: `land: 24 rows take the skeletal morph sort, the blurred attitudes vector and four container destructors from the shared headers, 21 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_SORT_SKELMORPH): fifteen strong bodies over row-local models become instances of the shared STLport and engine templates under their PDB or STLport names, and their callers hold the real member types. Leaves unchanged; no header edit. Built at 5c504d3c33.`
