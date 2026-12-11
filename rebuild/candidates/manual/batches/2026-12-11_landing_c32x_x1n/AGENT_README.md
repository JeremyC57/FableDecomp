# C32X run x1n: new row 0x0054E6F0 NUISystem::CViewport::Draw (Codex pass 32, held by OWN:0041a7e0)

Leaf `?Draw@CViewport@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z` (Ego_r + FableWin). Source: Codex's,
unchanged. All three of Codex's header patches to engine/CEnginePrimitive2DViewport.h are already in the base header (each new_text checked).

## Test port
Codex's test used linker symbol aliases, which are banned in a row test. The port (`tests/0054e6f0_test.cpp`)
makes these changes:
- It defines FABLE_TEST_LINK_SUBJECT on the row's own define / include set, plus FABLE_RETAIL_CUISCREENUNITCONVERTER_SETISUSINGRELATIVECOORDS
  (declaration only), and links the row object.
- It calls Draw directly as a qualified, non-virtual call (`view->NUISystem::CViewport::Draw(...)`), instead of through an aliased extern "C" entry.
- It defines the CUIScreenUnitConverter statics as plain definitions.
- It adds host models of SetIsUsingRelativeCoords 0x004299A8 (stores the flag, called per case) and CManager::GetInstance 0x0041E5F2
  (returns the fixture manager). This replaces the aliases of GPUniqueInstance and the CManager constructor.

Codex's 4,096 scenarios and their checks are unchanged. PASS.

## Gates
| | plain | strict | test |
|---|---|---|---|
| 0x0054E6F0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS (links-row) |

- pk: 7 EQ / 18 NOADDR, no NEQ. Purity genuine / genuine. No banned text. objcheck9: 0 bad. No warnings.
- **Link:** at HEAD, 1 duplicate (the constructor against the HEAD owner's selection-1 copy, evidence/LINK_0054e6f0.txt). With x1's new
  owner object: 0 duplicates (evidence/LINK_with_x1.txt).

## Landing files
- TABLE_CHANGES / CATALOG_CHANGES / BOUNDS / NAME_FIXES / DESCRIPTIVE_CHANGES: none.
- **DEBT:** R-HOSTMODEL (the test's models and fixtures).

## Tracker
No move: 0x0054E6F0 is already agree_pdb. Base a851b52337; the address is untouched by the runs landed since then.

## T3
T3_PORT_QUEUE: no line (my UNITS line OWN:0041a7e0).

## Landing order
After x1.
