# B_DELDTOR_1: nine rows, four deleting destructors and the reaction match sphere under their own names

Account B link-first kit (B6), the first part of sheet OWNNAMES_DELDTOR_1; the other 18 rows go to B_DELDTOR_2 and B_DELDTOR_3. Built at 005da98596. Gated at 108d28cdad. The builder takes no new file, so its clone held the new header as a throwaway commit; FILES.tsv adds it. Header opt-ins, off by default, and one new shared header.

**Problem.** Three deleting destructors carry the name of the root class whose class table they store, so several bodies share one symbol. The rows of CReactionMatch_Sphere use local classes, and ~CReactionMatch_Sphere stands under CSystemRegistry.

**Fix.**
- **Hit locations.** 0x0067F570 is the deleting destructor of NHitLocations::CPhysicalPrimitiveBase. Those of the three derived classes follow in B_DELDTOR_3.
- **Combat ability data.** 0x0044C3EE is a constructor of the shared CCombatAbilityData.
- **Particle environment.** 0x00415D10 and 0x00419300 are the deleting destructors of NParticleEngine::CAEnvironmentInteraction and CParticleEnvironmentInteraction. CMainGameComponent::InitParticleEngine 0x004174F1 builds the second from the new shared header.
- **Reaction match.** 0x0067C330 and 0x0067C350 are the deleting destructor and the destructor of CReactionMatch_Sphere. Its constructor 0x0067C2F0 fills the base table 0x0125B6D0 with the right slots. 0x00678760 takes the header's inline ~CReactionMatch, so its copies equal 0x0067C350 and 0x00677520.

**Names.** Each table row is the only reference to the function in the exe, and no code calls it.

| Row | Only reference | Destructor it runs | Name in |
|---|---|---|---|
| 0x0067F570 | slot 0 of 0x0125B97C | its own, expanded | FableWin.pdb; Ego_d.pdb (??_E) |
| 0x00415D10 | slot 0 of 0x0122ED10 | its own, expanded | FableWin.pdb; Ego_r.pdb (??_E) |
| 0x00419300 | slot 0 of 0x0122ED8C | the base's, expanded | Ego_d.pdb; FableWin.pdb (??_E) |
| 0x0067C330 | slot 0 of 0x0125B7C4 | calls 0x0067C350 | Ego_r.pdb; FableWin.pdb (??_E) |

All four are units of their own. None is an Option S row.
0x0067C350: FableWin.pdb. 0x0044C3EE: Ego_r.pdb and FableWin.pdb; its callers bind the name already.

**The compiler-generated destructor 0x0067C350.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^CReactionMatch_Sphere$'` prints `~CReactionMatch_Sphere void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: 27 bytes that free the values of Centre and store the table of the base CReactionMatch, whose empty destructor is inline. The class's own table 0x0125B7C4 is not stored.
3. Match: the row grades RELOCATION_MATCH on engine/CReactionMatch_Sphere.h.
4. Name: `??1CReactionMatch_Sphere@@UAE@XZ`, the PDB spelling.
The destructor of CParticleEnvironmentInteraction is [COMPGEN] in all three PDBs too. It has no body of its own in retail; 0x00419300 expands it.

**Header changes.** All opt-ins are off by default.

| Header | Opt-in | Text |
|---|---|---|
| engine/CAEnvironmentInteraction.h | FABLE_RETAIL_CAENVIRONMENTINTERACTION_INLINE_DTOR | the empty destructor is inline |
| engine/CReactionMatch_Sphere.h | FABLE_RETAIL_CREACTIONMATCH_SPHERE_CTOR_NOINLINE | keeps the constructor out of line in a unit that builds one |

New: engine/CParticleEnvironmentInteraction.h, from the FableWin.pdb type record.
12 landed rows include one of the two edited headers, directly or through another header. Outside this kit none defines an opt-in, so each sees the text it saw before; the size asserts are pinned to their old line numbers for that (FABLE_STATIC_ASSERT_AT).

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x0067C2F0, 0x0067C330, 0x0067C350, inline or implicit members of a shared header class. The four deleting destructors are pick-any, as every `??_G`.
Every landed row that defines one of the new names was compiled and compared with its home (`logs/DEFINERS.tsv`, 15 pairs). All are identical.

**Tests.** Unchanged. All nine pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** Two lines in PK_DEBT.tsv: 0x0067C2F0 and 0x0067C330 each emit a 19-byte copy of the implicit `??0COpinionSet@@QAE@ABV0@@Z`, identical to the copy in 0x00678760 at HEAD and unreached. They count because the name is still bound to 0x00477428 for 0x0045702E (below).

**The copy of the opinion set.** COpinionSet has one member, a vector<float>, and its copy constructor is implicit. The landed 0x00678760 expands it and calls the copy constructor of vector<float>, 0x00477428. 0x0067C2F0 and 0x0067C330 now do the same through FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY, so all copies of 0x0067C2F0 are equal. 0x0067C350 only calls the destructor explicitly and emits no constructor. The binding of `??0COpinionSet@@QAE@ABV0@@Z` to 0x00477428 stays for 0x0045702E, whose scaffold uses that spelling. 0x00477428 itself still stands under its vector<void*> name, which the alias table resolves.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00BE8D90 0x00BF8C60.

**Left.**
- 18 rows of the sheet are not in this kit. 0x00BDFD80, 0x00DAC4F0, 0x00DAC650 and 0x00DB2A70 go to B_DELDTOR_2. The other 14 wait as B_DELDTOR_3 until their class-table verdicts are settled, among them 0x0067F710, 0x0067F770 and 0x0067F7B0. ??_7CPhysicalPrimitiveBase@@6B@ (0x0125B97C) stays in the table for them.
- 0x0044C47B, 0x00452B4D and 0x00453DE0 call 0x0044C3EE under private stand-ins, which the alias table resolves.
- 0x00453DE0 emits the table of CCombatAbilityBlockingData with a made-up slot 0. The repair is the shared header there too.
- 0x00739760, the copy constructor of CCombatAbilityBlockingData, moves to B_DELDTOR_2. On the shared classes it holds the retail 5-byte ~set<EWeaponClass> of 0x0045358B, which reloc_bindings.tsv wrongly puts at 0x00451B07 (~_Rb_tree); that kit corrects the table.

**Moves.** EXPECTED_MOVES.tsv (8).

## Landing
- Queue subject: `land: nine rows, four deleting destructors and the reaction match sphere take their own names, 8 tracker moves`
- Body: `Link-first (account B, B6, kit B_DELDTOR_1): deleting destructors that carried a root class's name become the PDB functions they are (hit location, particle environment and reaction match classes), and a combat ability constructor takes its PDB name. Leaves unchanged; two new header opt-ins, off by default, and one new header. Built at 005da98596.`
