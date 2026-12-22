# B_SMALLREST_1: five single leftovers: vector<CBlendedEnvironmentTheme>::reserve with its two callers, and two functions that get their PDB names

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SMALLREST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 25369d56de. Gated at ee9d4be9b5.

**Problem.** 0x008884D0 and 0x008886E0 call their own copies of vector<CBlendedEnvironmentTheme>::reserve (201 bytes for retail's 230) and of `__destroy_aux` 0x006B67A0 (38 for 86), and emit a differing vector<float>::reserve. The home
0x00889CB0 stood on a row-local class. 0x005B406D defined its function in a made-up class, so its five callers found no body. 0x0049B8D0 defined and called stand-in spellings of CPersistContext::TransferVector<CCharString>,
the two binary vector serialisers and vector<CCharString>::erase.

**Change.** All leaves keep retail's bytes.

| Row | Change |
|---|---|
| 0x00889CB0 | the shared headers instead of the local vector and theme class; same name, same bytes |
| 0x008884D0 0x008886E0 | opt-ins only, no new text: `__destroy_aux` stays visible in its fastcall form with the theme's implicit destructor (as the 0x006B67A0 row), reserve allocates and copies through `_M_allocate_and_copy`, the backward copy is `__copy_backward` 0x008898C0 instead of the header's dispatch helper. 0x008884D0 also takes the declared element assignment 0x006B5DF0 that 0x008886E0 already has |
| 0x005B406D | CTCInventoryClothing of the shared header (define set of the landed caller 0x005B48A2, typed map), private, the thing by reference |
| 0x0049B8D0 | the shared template body FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY, as the landed 0x00F333B0; its copy in the landed 0x00F2D6E0 is IDENTICAL |

With `__destroy_aux` declared only, reserve is 238 bytes: the compiler then keeps two tag temporaries. The body must be visible.

**Names.** 0x005B406D: `?SetThingAsWearingSelectedClothes@CTCInventoryClothing@@AAEXAAVCThing@@@Z` is in Ego_r.pdb and FableWin.pdb; five landed callers and `engine/CTCInventoryClothing.h` spell it so.
0x0049B8D0: `??$TransferVector@VCCharString@@@CPersistContext@@...` is in Ego_r.pdb and FableWin.pdb. No other row changes its name.

**Copies.** `logs/ALLCOPIES.txt`: 25 copies of landed homes change against HEAD, 24 are IDENTICAL to the home (bytes, relocation names, selection). The other, vector<CCharString>::clear 0x00485FE8 in 0x0049B8D0, is not referenced and is IDENTICAL to
the copy the landed 0x00B33390 emits (`PK_DEBT.tsv`). `_M_fill_insert` 0x0088A180, which differs in both callers at HEAD (339 bytes for 322), is
the home's now. No header edit, no home changes its selection.

**EXPECTED_MOVES (5).**
- split_fixable to agree_pdb: 0x00433227, 0x00433273, 0x0049B8D0, 0x005B406D.
- split_unknown to agree_std: 0x0043336A.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged.

## Left

- 0x005A94BD (CTCInventoryTrade::OpenInventory). It should lose its own body of ConstructNormalShopList 0x005A04F7 and the seven shop strings. With the callee declared only the function is 1488 bytes for 1482 (frame 0x44 for 0x40), so retail
  compiled it with the body visible. The row stays as at HEAD (one T3 line).

## Landing

- Queue subject: land: B_SMALLREST_1, the blended theme vector's reserve and its two callers share one body, SetThingAsWearingSelectedClothes and TransferVector<CCharString> get their PDB names, 5 rows, 5 tracker moves
- Body: 5 rows, no header edit. No order with other kits: the moves are measured without B_SH_RETYPE_1, which names the object of 0x00433227 and moves none of these five addresses.
