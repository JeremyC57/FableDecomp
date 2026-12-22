# tattoo (SR9:tattoo and SR1:tattoo in one kit; also makes 005b1efc pick-any for CTCHEROMORPH)
T below = CDefPointer<const CThingBaseDef>. BUILD_NOTES says one builder takes SR1's and SR9's rows.
## Names
- 005b3325 vector<T>::push_back: FableWin.pdb 0x01E4DEF0 (one PDB, read). Self right.
- 005b3275 vector<T>::_M_insert_overflow, IAE (protected): STLport 4.6 _vector.h and the landed spelling in 0071d020 0076b950 005ad305 (read). Self changes.
- 005b149f std::__uninitialized_fill_n (self changes), 005b1479 std::__uninitialized_copy (self stays): STLport (read).
- 00721600 vector<T>::clear, 00720810 vector<T>::erase(iterator): sr/SR9/NAME_FIXES.tsv, STLport plus the CTCHeroMorph::Tattoos callers.
- 005b1efc CDefClassBase::GetSubDef<CTattooDef>: Ego_r + FableWin (read). Self right; strong -> pick-any.
- 0071de20 CTCHeroMorph::GetTattooThings: Ego_r and FableWin have the vector with its allocator (read). Self changes.
- 00721f70 std::__copy<const T*, back_insert_iterator<vector<T, allocator<T> > >, int>: STLport, and 00768210 binds that spelling already (read). Self changes.
## Part 1: 005b1efc, before everything else (tattoo makes this change; CTCHEROMORPH waits for it)
Reason: the recipe 0071da70 holds a pick-any copy (162 bytes, equal to the retail size), and the home is strong, so step 6b stops the kit. Rule 3 wants every copy equal in the SAME kit:
1. 005b1efc: SR17's draft /opt/fable_lane/sr/sheets/CTCHEROMORPH/drafts/005b1efc.cpp (never compiled).
2. Equal, no edit: 005ad305 (HEAD object, 162, pick-any), 0071d7c0 and 0071da70 (recipe objects, 162, pick-any) (read).
3. Expected equal, compare with the new home: 005d9aa0 006d1250 0071dd50 (shared header with the _CTATTOODEF_SIZE_BODY opt-in; no object at hand).
4. Strong and different, must change: 0071d940 and 0071d3b0 (own copy of the true body in speed mode, 182 bytes); 005d93b0 0071c2d0 0071c360 (called stand-ins with a WRONG body: once the home is pick-any, the linker takes one of these for the game). A declaration alone will probably not do for these three: their comments say the visible body keeps the out pointer from escaping; the real shared body is visible too.
rows.tsv has the port for each: landed twins 005d9430 (for 005d93b0) and 0071dd50 (for 0071c2d0).
- Header additions: CTCInventoryItem.h GetTattooCardDef() const; CTattooDef.h CopyCustomTattooToUserDir() const. Both declarations only.
## Part 2: the vector family
- Recipes that match: 005b3275 0071d7c0 (sr/SR1/recipes/), 005b149f 005b1479 (sr/SR1/recipes/home/), 0071da70 (sr/SR9/recipes/). Both callers use the landed opt-in FABLE_RETAIL_CTCHEROMORPH_TATTOO_CHANGE_MEMBERS.
- 005b3325: `protected:` before _M_insert_overflow in the local std::vector and `public:` after it.
- To try: 005ad305 00766d70 00721d30 00721f70 0071de20 00768210 00721600 00720810 (rows.tsv).
- 00721f70, 0071de20 and 00768210 go together: both callers hold a called copy of 00721f70 that differs from the home (0071de20 calls a declared push_back, 00768210 a declared operator=; read in the sources).
- 005ad305 calls its own push_back (55 v 56) and _M_insert_overflow (178 v 176); it must become equal, else the gate stops on the new self of 005b3275.
- 007688b0 and 0076b950 hold unreached 41-byte copies of 005b149f (home 36): pre-existing, list them. 0076b950 calls a 45-byte copy of 005b1479 (home 38): HEAD debt under an unchanged name, list it.
## Size of the kit
- If it must be split: kit 1 = 005b1efc and the five rows of point 4; kit 2 = part 2. Kit 1 stands alone and frees CTCHEROMORPH; kit 2 needs kit 1.
- 0071d3b0 becomes a thin row in CTCHEROMORPH kit B; until then it needs the small edit here. If both kits land together, skip it here.
- Claimed: 005b1efc 0071d940 0071d3b0 0071da70 0071d7c0. No claim line yet: 005d93b0 0071c2d0 0071c360 005d9aa0 006d1250 0071dd50 0071de20 00768210. Claim before the build.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (KEEP: another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile 005b1efc first, then 0071d940 0071d3b0 0071c2d0 005d93b0 0071c360; then 005ad305 00721f70 0071de20 00768210 00766d70 00721d30 005b3325; the five recipe rows match)
