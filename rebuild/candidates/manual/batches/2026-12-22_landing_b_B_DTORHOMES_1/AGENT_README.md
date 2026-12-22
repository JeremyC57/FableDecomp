# B_DTORHOMES_1: 25 homes, container destructors, _M_clear and four class destructors under their own names

Account B link-first kit (B6), link list first (LINK_OWN_NAMES.tsv; two more homes of the same sheet are in B_SH_SORT_SKELMORPH). Built at ccf96d83de. Gated at 1b6add0e54. No header edit, no caller edited.

**Problem.** These small destructors landed as `OnReadFinished` of a made-up class CActiveFile, or under similar stand-ins, often several rows under one symbol. Callers bind the real names or private stand-ins, so the link finds no body for them.

**Fix.** Each home becomes the function it is, on the shared headers. Callers are not edited: each binds the right name or a private stand-in that the alias table resolves, and no stand-in serves two addresses.

**Names.**

| Function | Rows |
|---|---|
| `std::_List_base<T>::~_List_base` | 0x00450DAB, 0x0065F1C8, 0x0065F22C, 0x006605FA, 0x00660628, 0x0066063F, 0x00660656 |
| `std::_Rb_tree<..>::~_Rb_tree` | 0x00451763, 0x004517A4, 0x004543AF |
| `std::vector<T>::~vector` | 0x0045322C, 0x00453483, 0x00461F3B, 0x004E34EC, 0x004E6DD2, 0x005B31AC |
| `std::vector<T>::_M_clear` (protected) | 0x0045D175, 0x00460C33, 0x00473023, 0x004E726B |
| `std::_Vector_base<T>::~_Vector_base` | 0x00472038 |
| ~CTextureMorphs, ~CSkeletalMorphs, ~CParticleMorphs | 0x004E787C, 0x004E78E4, 0x004E794C |
| ~CAMEvent | 0x00CB01B0 |

- A list or tree body has a 5-byte jump behind the container's constructor; the jump is ~list or ~map, the body the base destructor. In the same way the jump 0x00472033 is ~vector and 0x00472038 ~_Vector_base.
- Element types are the member types of the owning classes in Ego_r.pdb; each source names its evidence. FableWin.pdb has the ~vector spellings (one PDB).
- 0x00461F3B and 0x004E34EC are ~vector, not ~CAnimationSet or ~CVectorMap: those are the 5-byte jumps to them.
- 0x00CB01B0: DirectX SDK Summer 2004, wxutil.cpp. All eight callers bind the name. The row keeps its Vendor-proof line and stays strong. It has a row-local CAMEvent, as the landed 0x00CA6370: the class in engine/CBaseVideoRenderer.h is cut down and has no destructor.

**The three compiler-generated destructors.** 0x004E787C, 0x004E78E4 and 0x004E794C take the implicit form. The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^C(Texture|Skeletal|Particle)Morphs$'` prints `~CTextureMorphs void () [COMPGEN]`, `~CSkeletalMorphs void () [COMPGEN]` and `~CParticleMorphs void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: 14 bytes that free the storage of the one member, Morphs. The classes have no vtable, and no vtable pointer is stored.
3. Match: the three rows grade RELOCATION_MATCH on engine/CTCHeroMorph.h.
4. Name: `??1CTextureMorphs@@QAE@XZ`, `??1CSkeletalMorphs@@QAE@XZ` and `??1CParticleMorphs@@QAE@XZ`, the PDB spellings, which the callers 0x004E7822, 0x004E788A and 0x004E78F2 bind already.
Each has the emission helper of the landed 0x00458C66 (scaffolding, never called).

**Home changes.** Strong to pick-any, bytes unchanged: every row but 0x00CB01B0. 21 are instances of shared templates, three are the implicit destructors above.
Every landed row that defines one of these names was compiled and compared with its home (`logs/DEFINERS.tsv`, 15 pairs). 12 are identical. The other three are differing copies that nothing in their objects refers to, all at HEAD already (`DIFFCOPY_OK.txt`): 0x006768F0 for 0x004517A4, 0x006D1250 and 0x007676A0 for 0x005B31AC.

**Tests.** The tests of 0x00460C33, 0x00472038, 0x0065F1C8, 0x0065F22C, 0x006605FA, 0x0066063F and 0x00660656 called the stand-in names. They now run the shared destructor or _M_clear and check what is cleared and freed.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004518A0.

**Left.**
- 0x00594BE8, 0x00594C10, 0x005F9F14 and 0x005F9F37 (vector destructors and their _M_clear) go into a later kit with the rows that hold copies of them. 0x005BC080 and 0x005BC0A3 wait: 0x005B76D1 and 0x005B8743 call differing copies.
- Two callers of 0x00461F3B (0x0046CDFC, 0x0047367A) call it ~CAnimationSet, and one caller of 0x004E34EC (0x004E7578) calls it ~CVectorMap. No object defines these names; the alias table resolves them.
- Callees of these homes that keep a stand-in self; the kit binds the right names by table lines: 0x00450855, 0x00450EDF, 0x005B26E9, 0x004E1C5C, 0x0065FE38, 0x0065FE9A, 0x0065FECB and 0x0065FEFC.

**Moves.** EXPECTED_MOVES.tsv (16).

## Landing
- Queue subject: `land: 25 container and class destructors take their own names from the shared headers, 16 tracker moves`
- Body: `Link-first (account B, B6, kit B_DTORHOMES_1): homes that landed as OnReadFinished of a made-up class become std::_List_base, _Rb_tree, vector and _Vector_base destructors, vector::_M_clear, the three implicit morph destructors and ~CAMEvent. No caller edited, leaves unchanged, no header edit. Built at ccf96d83de.`
