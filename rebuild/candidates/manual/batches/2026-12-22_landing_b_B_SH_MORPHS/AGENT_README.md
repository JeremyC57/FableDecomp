# B_SH_MORPHS: 21 rows, the CTCHeroMorph texture unit and the CCompositeBlendDesc copy constructor

Account B link-first kit (B6), strong copies, wave 2. Built at 209c97e642. Gated at 49b94083e8. Needs B_SH_TATTOO (landed). No header edit.

**Problem.** Six rows define the CCompositeBlendDesc copy constructor (0x005BA48A) strongly besides its home, with bodies that are not retail's, and seven more hold a differing pick-any copy. 0x0071DE80
(CTCHeroMorph::UpdateTextureMorphs) defines stand-ins of four landed functions of its own translation unit. The heap and sort helpers over pair<long, CTCHeroMorph::CTextureLayer> have stand-in names.

**Fix.**
- **Copy constructor.** 0x005BA48A and 0x006CABA0 (the constructor from type, index and two colours) become pick-any bodies of engine/CCompositeBlendDesc.h. 0x006CAC20, 0x006CACB0, 0x0070A490, 0x0071FCF0,
  0x0071FF00, 0x00720610, 0x00720CB0, 0x00720710, 0x00721960, 0x00721A50 and 0x00721E20 take the shared header, so their copies equal the home. Two other landed rows define it and are not edited: 0x00BECDE0 (equal) and 0x00BEEDA0 (different, see Home changes).
- **Unit.** 0x0071DE80 now holds the five functions of its translation unit on the shared headers. 0x0071C120, 0x0071CF70, 0x0071D3B0 and 0x0071DBD0 become Option S thin rows of it. They are ordinary functions of
  CTCHeroMorph or of its file's anonymous namespace. At HEAD 0x0071DE80 holds no strong copy of any other landed row, so no declaration kit is needed first.
- **Callers.** 0x0071C7C0 and 0x0071C9F0 call GetSubDef<CHeroMorphDef>, CParticleMorphs::GetAllMorphsOfType and list<CIntelligentPointer<CThing> >::push_back by their own names.
- **Texture loader.** 0x009FA340 CTexture::LoadFromBitmapFile takes its parameter types from both PDBs and uses engine/CTexture.h, because 0x0071D3B0 calls it by that name.

**Names.**
- CTCHeroMorph::UpdateTattoos (0x0071D3B0) and AddCompositeTexture (0x0071DBD0) are private const and take CVectorMap<long, CTextureLayer, ...>&: Ego_r.pdb and FableWin.pdb. The same two sets hold AddParticles
  (0x0071C7C0), AddMorph and AdjustMorphsOfLowerPriority, whose vector argument has its allocator.
- 0x0071FF00, 0x00720610, 0x00720710, 0x00720CB0 and 0x00721960 are STLport helpers; the element type comes from the vector member CTCHeroMorph's landed rows sort.
- 0x00721A50 is CVectorMap::Insert, not Add: it copies the pair, calls push_back and sets Dirty, which is the body Ego_r.pdb's Insert has in engine/CVectorMap.h. Its one-source line in descriptive_names.tsv goes.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). Copies of other landed homes: `logs/HOMECMP.txt`.

**Home changes.**
- Strong to pick-any: 0x005BA48A and 0x006CABA0. Their bodies are now the inline ones of engine/CCompositeBlendDesc.h, bytes unchanged. Every copy the rows of this kit emit equals its home.
- 0x0071C120, 0x0071CF70, 0x0071D3B0 and 0x0071DBD0 stay strong. As Option S thin rows they compile 0x0071DE80's file, so one source holds each body (OPTION_S.tsv). Both PDBs put all five functions in
  tc_hero_appearance.obj. Nothing is added to the owner for them: its file at HEAD already defined a stand-in of each of the four, and the stand-ins are now the real bodies. No unwind funclet belongs to any of the five.
- 0x00BECDE0 also defines the copy constructor. Its copy is equal and the row is not edited.
- 0x00BEEDA0 has a differing copy of it, 67 bytes against the 91 of the home, as at HEAD, and is not edited. Nothing in its object refers to that copy, and the home comes first in catalog order, so the link keeps the home's body (DIFFCOPY_OK.txt).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00721060 0x0077CB60 0x0077CCA0 0x0077CD50 0x0081D200.

**Table lines.** 0x0071DE80 calls two functions of its own file's anonymous namespace. The build wrote each name twice, once with the `?A0x` digits of the home row and once with those of 0x0071DE80's path. The table and its readers
compare such names without the digits, so TABLE_CHANGES.tsv keeps the first line of each pair:

| Home | Kept | Left out (same name, same home) |
|---|---|---|
| 0x0071C120 | `?AdjustMorphsOfLowerPriority@?A0xea5910e7@@...`, bound by 0x0071C120 | `?AdjustMorphsOfLowerPriority@?A0x2e7527ca@@...`, bound by 0x0071DE80 |
| 0x0071CF70 | `?AddMorph@?A0x9c9fe669@@...`, bound by 0x0071CF70 | `?AddMorph@?A0x2e7527ca@@...`, bound by 0x0071DE80 |

**Left.**
- 0x00BEEDA0 (std::__pop_heap over CEngineTextureDecal) was tried on the shared header and left out. It matched and its copy of 0x005BA48A was equal, but its `__cdecl` copy of `__uninitialized_copy`, which has no home and
  which the leaf reaches, changed from 114 to 147 bytes. Five variants were tried: the implicit copy instead of the copy-owner opt-in, the same without the cursor-copy opt-in
  (both still change that copy), without all three colour and copy opt-ins (the object is the same as HEAD's, so nothing is gained), and with either `__fastcall` opt-in for `__uninitialized_copy` (neither compiles).
- These called rows keep a wrong self; the kit binds the right name by a table line: 0x0081B160 0x006CA8B0 0x0071F570 0x00786580 0x0071F710 0x0071EDD0 0x0071F5E0 0x0071FAC0 0x007214A0.
- These callers of the renamed helpers keep a stand-in spelling: 0x007214A0 0x00721360 0x00721740 0x007218E0 0x00BEF350.

**Moves.** EXPECTED_MOVES.tsv (22).

## Landing
- Queue subject: `land: 21 rows give CTCHeroMorph's texture unit one source and CCompositeBlendDesc's copy constructor one body, 22 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_MORPHS): CCompositeBlendDesc's two constructors become pick-any and the differing copies in the edited rows go; 0x0071DE80 holds its translation unit, with four thin rows; the sort helpers over CTextureLayer take their STLport names. Leaves unchanged, no header edit. Built at 209c97e642.`
