# B_SH_TATTOO: 23 rows, the tattoo vector helpers and GetSubDef<CTattooDef> get one body and their real names

Account B link-first kit (B6), strong copies, wave 2. Built at 77258ba318. Gated at 762b590914. Two header edits, declaration-only opt-ins that are off by default.

**Problem.** 0x005B1EFC (CDefClassBase::GetSubDef<CTattooDef>) is a strong home, and seven callers define it again with bodies that are not retail's. Eight vector helpers over CDefPointer<const CThingBaseDef> or
pair<long, CTCHeroMorph::CTextureLayer> have stand-in names, and their callers bind them under other stand-in names.

**Fix.**

| Group | Homes edited | Callers edited |
|---|---|---|
| GetSubDef<CTattooDef> | 0x005B1EFC (strong becomes pick-any) | 0x005D93B0 0x0071C2D0 0x0071C360 0x0071D3B0 0x0071D7C0 0x0071D940 0x0071DA70 |
| vector<CDefPointer<const CThingBaseDef> > | 0x005B31EC _M_clear, 0x005B3275 _M_insert_overflow, 0x005B3325 push_back, 0x00721600 clear, 0x00720810 erase, 0x005B149F std::__uninitialized_fill_n, 0x005B1479 std::__uninitialized_copy, 0x00721D30 back_insert_iterator::operator= | 0x005AD305 0x00766D70 0x0071DE20 |
| pair<long, CTCHeroMorph::CTextureLayer> | 0x00720270 std::__uninitialized_copy, 0x00720310 std::__uninitialized_fill_n | 0x00721060 _M_insert_overflow (own self unchanged) |

- The homes are explicit instantiations of the shared templates, or shared-header bodies kept by taking their address; the row-local models are gone. The callers use the shared headers.
- 0x0071DA70 keeps its stand-in body of GetDef<CThingBaseDef>(long) (0x0042AF3C), unchanged. With the shared body it still matches, but its copy would turn pick-any while eight other landed rows define that
  function strongly.
- 0x005AD305's copies of push_back, _M_insert_overflow and the storage member now equal their size-mode homes.

**Names.**
- 0x005B1EFC, 0x005B3325 (FableWin.pdb) and 0x005B1479 keep their selves. 0x0071DE20 CTCHeroMorph::GetTattooThings takes the vector with its allocator, as in Ego_r.pdb and FableWin.pdb.
- The STLport helpers and vector members are library spellings: the 4.6 headers give the form, and landed 0x0071D020, 0x0076B950 and 0x005AD305 bind _M_insert_overflow so. The element types come from the callers:
  CTCHeroMorph::Tattoos for the first family, and the landed name of 0x00721060 for the second.
- 0x0071DE20 calls 0x00721F70 by the std::__copy name that 0x00768210 also binds. The self of 0x00721F70 is not changed here (Left).

**Header opt-ins (new, declaration only).** CTCInventoryItem.h FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_TATTOOCARDDEF (used by 0x005D93B0) and CTattooDef.h FABLE_RETAIL_CTATTOODEF_COPYCUSTOMTATTOO (used by 0x0071C360).

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). 0x005D9AA0, 0x006D1250 and 0x0071DD50, the landed rows outside the kit
that emit GetSubDef<CTattooDef>, hold a copy IDENTICAL to the new home. Copies of other landed homes: `logs/HOMECMP.txt`.

**Tests.** The behaviour tests of 0x005B31EC, 0x005B3275 and 0x005B3325 declare the vector with its allocator and the two members as protected, as the rows do now; what they check is unchanged.

**One old spelling stays in a landed row (NOHOME_BOOK.tsv).** 0x00721F70 (Left) keeps a row-local back_insert_iterator::operator= under the name that was the self of 0x00721D30; the copy is inlined, unreferenced and equals
0x00721D30. 0x00736590 CTCCombat::UpdateUsableMeleeCombatAbilities had the old name of 0x00721600 for the clear() of another vector, so it is in the kit: it uses the shared vector over CMeleeCombatAbilityDef now, and its copies
of landed homes are identical to them. Its four callees 0x00737CF0, 0x00738C20, 0x00739BC0 and 0x008E7040 are bound by their right names; the selves of the last three change in the group MELEEABIL.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004B81D0 0x004B8210 0x004B8260 0x0050D600 0x0050D640 0x00513500 0x00527C70 0x00543870 0x005E1740 0x00640220 0x00640260 0x006A3180 0x006A3220 0x006E65F0 0x006EFDB0 0x006F40F0 0x006FB1C0 0x006FB200 0x00708B60 0x00708BA0 0x007183E0 0x00776BC0 0x0077E2E0 0x00786DE0 0x008181E0 0x0081A200 0x0086AB10 0x0086AB50 0x0088AC20 0x0098BFF0 0x009B7320 0x009C9CC0 0x009CA500 0x009CA530 0x009EE0A0 0x009EE100 0x00A6EDE0 0x00A6FF40 0x00AA8F00 0x00AD75F0 0x00B3E390 0x00CD4EA0.

**Left.**
- 0x00721F70 keeps its self. Landed 0x00768210 holds a differing copy of it, so the home can take its real name only once that row is equal. Account A had 0x00768210 in work.
- 0x005AD305 still holds 13 differing copies of other functions (sets, maps, operator new), as at HEAD.
- 0x0071D3B0 still defines 0x005BA48A and, under a stand-in name, 0x00721060; the CTCHeroMorph kit takes them.
- Nine rows hold a strong GetDef<CThingBaseDef>(long): 0x005B43A2 0x005B4EBA 0x005B5BE6 0x00659164 0x0071DA70 0x007744A0 0x00811470 0x008115A0 0x008ED1F0. They need a group of their own.

**Moves.** EXPECTED_MOVES.tsv (12).

## Landing
- Queue subject: `land: 23 rows give the tattoo vector helpers their real names and GetSubDef<CTattooDef> one body, 12 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_TATTOO): GetSubDef<CTattooDef> 0x005B1EFC becomes pick-any and its seven strong copies go; ten STLport helpers become explicit instantiations of the shared templates, and their callers bind them. Leaves unchanged; two new declaration-only header opt-ins, off by default. 0x00721F70 stays open (README, Left). Built at 77258ba318.`
