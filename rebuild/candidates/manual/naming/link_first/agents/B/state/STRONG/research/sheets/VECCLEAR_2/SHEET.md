# VECCLEAR_2: nineteen container destructors and _M_clear that landed as OnReadFinished (32 blocks; homes only)
(SR25, reading only: nothing compiled by me. HEAD 5af3fec296. Drafts in src/ are NOT compiled. No caller is edited: every caller binds either the right name or a private stand-in that A's alias table maps; checked, no stand-in is used for a second address or is another row's self.)

## Names (all by the STLport or PDB spelling, no descriptive line; exact symbols in rows.tsv)
- ~_Rb_tree (7 + 1 blocks): 004517a4 map<EHeroTrainableStatType, float> (CHeroAbilityStatWeight::StatWeights); 00451763 map<EHeroTrainableStatType, long> (CHeroAbilityStatPackage::StatThresholds). Ego_r.pdb member types; the 5-byte jumps 00453286 and 00453268 behind the map constructors are ~map (ruling RC1), so the body is the tree. SR23 found the same for 004517a4.
- ~vector: 005f9f14 CDefPointer<const CHeroAbilityDef>; 00461f3b pair<unsigned long, CAnimationEntry>; 004e34ec pair<long, CIntelligentPointer<CThing> >; 005b31ac CDefPointer<const CThingBaseDef>; 005bc080 vector<pair<long, long> >; 00594be8 pair<long, CDefPointer<const CContextSensitiveItemDef> >; 004e6dd2 pair<NHitLocations::CHitLocation, long>. FableWin.pdb has each spelling (one PDB); element type also from the callee and the Ego_r.pdb member.
- _M_clear, protected (IAE): 00473023 CEnvironmentThemeDef; 005f9f37 CDefPointer<const CHeroAbilityDef>; 005bc0a3 vector<pair<long, long> >; 00594c10 pair<long, CDefPointer<const CContextSensitiveItemDef> >; 0045d175 pair<unsigned long, CSoundPair>; 00460c33 CSoundBankEntry; 004e726b pair<EHeroMorphType, CParticleMorphs::CEntry>. Retail calls each only from operator= / _M_insert_overflow of that vector (A's NR4/PROPOSALS.tsv agrees: PROVEN).
- 004e787c ~CTextureMorphs, 004e78e4 ~CSkeletalMorphs, 004e794c ~CParticleMorphs: the callers bind these names already; FableWin.pdb has them.

## Rows to edit (19, homes only): replace each file by src/<address>.cpp
Order by blocks: 004517a4 (7), 005f9f14 (3), 00473023 00461f3b 004e34ec 005b31ac 005bc080 (2 each), the other twelve (1 each). Donors: 0045359e and 005fa0e7 (~vector), 005fa018 (_M_clear), 004518e1 (tree), 004dcfbb (14 bytes), 00458c66 (compiler-generated destructor).

## Settled: do not decide again
- 00461f3b and 004e34ec are ~vector, not ~CAnimationSet or ~CVectorMap: 5-byte jumps to them exist (00463bfa 00464be4 0046a12b; 004e407d 004e4d7e), and those are the wrapping destructors. That 0046cdfc, 0047367a and 004e7578 write the wrapper's name at the call is a stand-in: alias, leave.
- The three morph destructors take the implicit form. The four conditions: (1) both PDB type records say compiler-generated (tpi_flags.py on Ego_r.pdb and FableWin.pdb, run today); (2) 14 bytes, no vftable store; (3) for you to show; (4) PDB spelling. If the draft comes out as a jump to ~vector, put #pragma optimize("s", on) in front of the includes.
- The three morph rows and 004e726b use engine/CTCHeroMorph.h with the define block of the landed 0071fcf0. If a define is not needed, leave it out; do not write local models of these classes.
- If a 35-byte draft pushes the tag differently, move the pragma line above the includes (form of 005fa018).
- Callees with a stand-in self at HEAD: 00594697 (named in B_SH_RANGEHOMES_1), 005b26e9 and 004e1c5c (range homes, SR26), 00450edf (TREE_ERASE_2, SR23), 005bbdcc (??$__destroy_aux of vector<pair<long,long> >, self has a made-up record; nobody's list, blocks nothing). Order does not matter.
- Tests that declare the old names: kit_tests.py.

## Other sheets
- Replaces for these rows: HDR_SIZE_VECDTOR (005f9f14 005bc080 00594be8), DESTROY_PAIR_1 (004e6dd2). CTXDEF_PAIR (SR27) binds 00594c10 under the name used here.
- All 19 need the claim check: 005f9f14 005bc080 00594be8 00594c10 are claimed by B, the rest were "B (free)" in LINK_OWN_NAMES.

## Read or inferred
- Read: all sources, retail bytes, every direct call and jump of the homes, PDB name sets, type records. Inferred: that the drafts give the bytes (same forms as the donors); which wrapper each 5-byte jump is.

STATUS: READY TO TRY (compile the 19 drafts)
