# B_SH_FPTARGETSORT: 23 rows, two std::sort families take their STLport names and one comparator each

Account B link-first kit (B6), strong copies, wave 2. Built at 144eb50e96. Gated at c3e6f4f488. No header edit.

**Problem.** Two landed sort families spell their comparator and element types in several ways, so callers and homes do not meet: std::sort over pair<C3DVector, long> with
CCompareTargetedPositionsForFirstPersonTargeting (player targeting), and std::sort over const CThing* with CCompare_FurthestFromInitPos2D (CTCStealth).

**Fix.**

| Family | Rows |
|---|---|
| player targeting: the comparator is a class in every row | 0x00808CF0 0x00808120 0x008097D0 0x00809E40 0x0080AC10 0x0080B1A0 0x0080B620 0x0080B900 |
| player targeting: row-local pair, comparator and free function replaced as well | 0x00808A30 0x008074A0 0x00808BD0 0x00808DB0 0x00809590 0x00809840 0x0080A3F0 |
| CTCStealth: predicate in the anonymous namespace over const CThing*, functions as STLport templates | 0x007483E0 0x00748760 0x00748880 0x00748C10 0x00748C90 0x00749170 0x00749530 0x00749740 |

The rows 0x008082C0, 0x00749050, 0x00749390 and 0x007496B0 of the two families are right at HEAD and are not edited.

**Names.**
- Both PDBs have CCompareTargetedPositionsForFirstPersonTargeting as a class in an anonymous namespace. CCompare_FurthestFromInitPos2D is one too: Ego_r.pdb, and FableWin.pdb has its operator()(const CThing*, const CThing*).
- The functions are STLport helpers; PDB builds use another library, so their spellings are STLport's. Landed 0x008082C0, 0x00809E40, 0x00749050, 0x007496B0 and 0x00747C70 already bind their neighbours in this form.
- The predicate has no member: 0x00748760's row-local model had one word in it, which the bytes do not need.
- These names hold an anonymous-namespace hash, which follows the build path. The table lines carry the hash of the compiled object.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x009B1CA0.

**Left.**
- 0x0080AC10 keeps its own strong stand-in of CVectorCompare_BestForTargeting::GetCompareValueForPoint (0x007F9660), as at HEAD.
- 0x00748C10, 0x00749170 and 0x00749530 still repeat the body of 0x007483E0, as at HEAD: their bytes need it in view. It is file-local, so it meets no other row's name in the link.
- Each family is one translation unit in retail; making them units is a later step.

**Moves.** EXPECTED_MOVES.tsv (23). They were measured with the tracker: the builder compares names with their
anonymous-namespace hash, which differs from file to file, and predicted only two.

## Landing
- Queue subject: `land: 23 rows give the std::sort families of player targeting and CTCStealth their STLport names and one comparator each, 23 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_FPTARGETSORT): comparators become classes of an anonymous namespace as in the PDBs, element types become std::pair<C3DVector, long> and const CThing*, functions become explicit STLport instantiations. Leaves unchanged, no header edit. Built at 144eb50e96.`
