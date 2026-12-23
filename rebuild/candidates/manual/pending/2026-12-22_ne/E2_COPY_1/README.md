# E2_COPY_1: 30 rows no longer define a differing copy of another landed function

Account A kit (editor ED2). Edits from the research list RS4, group COPY (`name_risk/research/RS4`), each read again and applied to today's text. 30 rows; no header, flag, table line or function name changes. Home changes: none.
Built with `respell_batch.py prep / build --model` at 4deffa4e53.

## 1. What changes, and why

**Problem.** Each row's object held its own body for a function that is landed elsewhere, and that body does not do what the landed function does. The row's own function uses it. A linker keeps one body per name, so the wrong one could end up in the game, or the link stops (three strong ones).

- 23 rows, `CCountedPointer<T>::DeleteData`. The row only knows the name of T, so `delete` freed the memory without T's destructor (8 bytes; for `NCameraModes::CSubComponentBase`, 0x00850000, another 11-byte form). They now set the landed switch `FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY`.
- 5 rows, 6 stand-in bodies written into the row: 0x005FD9C0 (two), 0x006C8730, 0x006D6870, 0x00787E12, 0x007E2F00. The bodies and the helper names that only they used are deleted; the declaration in the row stays.
- 2 rows, a body from a shared container header: 0x006DFA50 (`FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26`), 0x00887380 (`FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY`). Both switches are landed.

| Row | Function that is only declared now | Landed row | Copy, bytes | Retail, bytes | Copy was |
|---|---|---|---|---|---|
| 0x00403D20 | `void CCountedPointer<CAProgressDisplay>::DeleteData(void *)` | 0x00403600 | 8 | 11 | pick-any |
| 0x0040F1B0 | `void CCountedPointer<CUserProfileManager>::DeleteData(void *)` | 0x0040D830 | 8 | 11 | pick-any |
| 0x00413590 | `void CCountedPointer<CCodeSectionManager>::DeleteData(void *)` | 0x00413300 | 8 | 11 | pick-any |
| 0x004195AF | `void CCountedPointer<CPlayerGui>::DeleteData(void *)` | 0x00419091 | 8 | 11 | pick-any |
| 0x0041C030 | `void CCountedPointer<CTexture>::DeleteData(void *)` | 0x0041BD80 | 8 | 23 | pick-any |
| 0x0042FD04 | `void CCountedPointer<CIEngine>::DeleteData(void *)` | 0x0042F887 | 8 | 11 | pick-any |
| 0x0042FD6F | `void CCountedPointer<CASoundBank>::DeleteData(void *)` | 0x0042F8A4 | 8 | 11 | pick-any |
| 0x00450142 | `void CCountedPointer<CGameDefinitionManager>::DeleteData(void *)` | 0x0044EAFD | 8 | 11 | pick-any |
| 0x005FD9C0 | `void std::vector<CWideString, std::allocator<CWideString>>::_M_insert_overflow(CWideString *, CWideString const &, std::__false_type const &, unsigned int, bool)` | 0x00412330 | 43 | 280 | pick-any |
| 0x005FD9C0 | `void std::vector<CHeroLogBook::CHeroLogBookEntry::ECategory, std::allocator<CHeroLogBook::CHeroLogBookEntry::ECategory>>::_M_insert_overflow(CHeroLogBook::CHeroLogBoo...` | 0x00618200 | 43 | 227 | pick-any |
| 0x00668D90 | `void CCountedPointer<CCreatureActionBase>::DeleteData(void *)` | 0x00668610 | 8 | 11 | pick-any |
| 0x00695880 | `void CCountedPointer<CCreatureActionBase>::DeleteData(void *)` | 0x00668610 | 8 | 11 | pick-any |
| 0x006C8730 | `void std::vector<std::pair<long, COpinionDeed *>, std::allocator<std::pair<long, COpinionDeed *>>>::_M_insert_overflow(std::pair<long, COpinionDeed *> *, std::...` | 0x006C80E0 | 39 | 259 | pick-any |
| 0x006D6870 | `float CHeroAbilityStatWeight::GetParameter(CTCHeroExperience const &) const` | 0x00851BD0 | 24 | 237 | strong |
| 0x006DFA50 | `void std::list<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature>>>::push_back(CIntelligentPointer<CThingAICreature> const &)` | 0x006604EB | 59 | 26 | pick-any |
| 0x0075FA30 | `void CCountedPointer<CCardinalSpline>::DeleteData(void *)` | 0x0075F830 | 8 | 33 | pick-any |
| 0x007642C0 | `void CCountedPointer<NShape::CShape>::DeleteData(void *)` | 0x00763A10 | 8 | 11 | pick-any |
| 0x007864C0 | `void CCountedPointer<C3DSkeletalMorphParameter>::DeleteData(void *)` | 0x00786A30 | 8 | 11 | pick-any |
| 0x00787E12 | `void CTCLook::LookAtPos(C3DVector const &, long)` | 0x00753E90 | 28 | 447 | strong |
| 0x007E2F00 | `void C3DVector::Rotate(C3DVector const &, float)` | 0x00A13C60 | 18 | 120 | strong |
| 0x007F3F60 | `void CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData(void *)` | 0x007F3F00 | 8 | 23 | pick-any |
| 0x007F4780 | `void CCountedPointer<NBBBMaths::CLinearSpline>::DeleteData(void *)` | 0x007F3FB0 | 8 | 49 | pick-any |
| 0x00834E40 | `void CCountedPointer<CAIBrain>::DeleteData(void *)` | 0x00834A10 | 8 | 11 | pick-any |
| 0x00873250 | `void CCountedPointer<NCameraModes::CSubComponentBase>::DeleteData(void *)` | 0x00850000 | 11 | 12 | pick-any |
| 0x008732D0 | `void CCountedPointer<NCameraModes::CSubComponentBase>::DeleteData(void *)` | 0x00850000 | 11 | 12 | pick-any |
| 0x0087B770 | `void CCountedPointer<NCameraModes::CSubComponentBase>::DeleteData(void *)` | 0x00850000 | 11 | 12 | pick-any |
| 0x00887380 | `void std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight, std::allocator<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CT...` | 0x00889440 | 87 | 87 | pick-any |
| 0x008AB380 | `void CCountedPointer<NCreatureMode::CModeSitFloor>::DeleteData(void *)` | 0x008AA810 | 8 | 11 | pick-any |
| 0x008EBE90 | `void CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>::DeleteData(void *)` | 0x008EBDD0 | 8 | 26 | pick-any |
| 0x00938070 | `void CCountedPointer<NCreatureMode::CModeSitBase>::DeleteData(void *)` | 0x00938060 | 8 | 11 | pick-any |
| 0x0094B3A0 | `void CCountedPointer<NCreatureMode::CModeSitBase>::DeleteData(void *)` | 0x00938060 | 8 | 11 | pick-any |

## 2. Evidence (EXTRA_RULES R4b and "strong local copies" rule 1)

- **Retail calls the landed row.** For each of the 31 copies the reference in the row's own function was read in Fable.exe: it goes to the address in the third column, and that row is landed under the same name.
- **Own function.** All 30 equal to HEAD's object and to retail (LEAFEQ.tsv; strict leaf 30 of 30 MATCH or RELOCATION_MATCH, `logs/strict_leaf.log`).
- **Rest of the object.** Compared section by section (`decl_check.rest_equal`): only the listed copy is gone, and inline helpers that only it used (0x006D6870 one, 0x006DFA50 ten, 0x00887380 fourteen). Nothing else changes. The only names an object newly asks for are the 31 of the table.
- **Why the copies differed** (RS4 CAUSES.tsv): `delete` of a class that is only declared; stand-in bodies; other inlining of the shared header body.

## 3. Checks

- Behaviour tests: 30 rows, 0 not PASS (`logs/kit_tests.log`). No test was changed.
- Pre-check: KIT_E2_COPY_1_PRECHECK_PASS, 0 moves.
- New-self scan: 0 clashes. Call targets: 116 references, 0 bad. Pick-any copies (gate step 5): 0 gained, 0 changed. Class tables: 1 object, OK. Orphaned names: 0.

## 4. Not done, and left open

- The full gate and a whole link were not run by me. `ship.sh` dry was not run (it works in the main checkout).
- Copies of the same functions that behave differently still stand in rows outside the kit: 0x00413300 in 0x009BCF70 0x009BCFC0 0x009BD020; 0x00412330 in 0x005FDAD0 0x0071CE80; 0x00668610 in 0x00664490 0x008E72D0 0x00917BB0 0x0093AFC0 0x00969AE0 0x0097DCB0; 0x00786A30 in 0x00786700; 0x00834A10 in 0x008320C0. They are in later kits or belong to others (0x008E72D0 account B, 0x0093AFC0 ED3).
- 0x006D6870 keeps two other stand-in bodies (`Find` and `CAttackHistoryCombo::IsComboSuccess`) with their two helper names `FindRef_...`, as at HEAD; RS4 lists no edit for them.
- 0x0064F93F, 0x0064FA77, 0x0064FADF of the group are held: the constructor that holds the copy is itself another build form than its landed row.

## Landing
- Queue subject: `land: 30 rows stop defining a differing copy of another landed function (E2_COPY_1)`
- Body: `Name-risk work, list RS4 group COPY. Each object held a body for a landed function that behaves differently, mostly CCountedPointer<T>::DeleteData that freed T without its destructor, and the row used it. The rows only declare these 31 functions now. Own functions and the rest of every object are unchanged; each reference was read in Fable.exe and goes to the landed row.`
