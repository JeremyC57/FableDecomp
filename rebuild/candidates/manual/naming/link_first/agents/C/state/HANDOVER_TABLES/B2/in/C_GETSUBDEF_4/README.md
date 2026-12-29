# C_GETSUBDEF_4: three lookup homes become pick-any, 17 rows lose their own copy of a definition lookup

Account C kit, made on C's second machine. 20 rows, 20 tests that run the row's own function, no shared header changes. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **It lands last,** after C_NCURE_6, C_NCURE_8, C_NCURE_17, C_NENGINE_1 (with C_NENGINE_2), C_NHARD_17 and C_NR402_1 (order of 29 December, 07:48). All strong copies of a lookup have to turn pick-any in one step, else the link fails (LNK2005). Seven rows of those kits still hold pick-any copies with other bytes: 005b3c95 00706290 007066a0 00706370 00706880 00706950 005b3d7a. On today's head step 6b names them, and nothing else (section 4).
- **15 texts stand on the texts of other kits.** 12 rows: the prepared text of C_NCURE_17 (of 29 December, 09:09), which also adds switches to five shared headers. 0x005E4430 (C_NHARD_17) and 0x005B43A2 (C_NR402_1): HEAD's text, because those kits are not prepared here. 0x00706B50: the prepared text of C_NENGINE_1. Local classes in these texts belong to those kits. When they have landed, the changes of this kit go on their final texts and every check runs once more.
- **Three homes change their selection, strong to pick-any:** 0x0057FF92 `GetSubDef<CAppearanceModifierDef>`, 0x005935C4 `GetSubDef<CHeroSuitDef>`, 0x006AE320 `GetSubDef<CGoldDef>`. They are instances of a member template; FableWin.pdb has the lines of all three in a header, lib_definition_manager.inl 59-69. home_change.py calls them `template` and asks for no line, so HOME_CHANGE.tsv has its header line only.
- **Unused copies that differ from their home:** 37 at HEAD, 8 now, in 0x00868E50 and 0x00869020; each has the same bytes as in HEAD's object. None is new.

The three tests of the owner: *matches retail:* own functions and every used copy have the bytes of Fable.exe. *Behaves as retail:* every row has a test that runs its own function. *Clean portable C++:* the texts of the lookups written out in the rows are gone, the rows take them from the shared headers; no asm, no volatile, no flag, no new header switch.

## 1. The rows

| Row | What | Change |
|---|---|---|
| 0x0057FF92 0x005935C4 0x006AE320 | the three lookups | explicit instantiation of the shared template (engine/CDefClassBase_GetSubDef.h) with the shared classes; six local classes gone |
| 0x005850FD | `CTCInventory::GetStyleCardsListUIComponent` | its strong text of 0x0057FF92 gone, the shared template in its place |
| 0x00646DBD | `NPlayerGui::CAutoPickupBar::DrawStatBarOnLeft` | its strong text of 0x0042B040 gone, the shared body in its place; five local classes gone, the members have their PDB names |
| 0x005B43A2 0x005B4A95 0x005B4EBA 0x005B5BE6 | `CTCInventoryClothing`: AddClothingToThing, GetCurrentTotalArmorValue, CalculateArmorValues, OnItemHighlighted | strong texts of 0x0057FF92 (0x005935C4 too, except in 0x005B4A95) gone, the shared template |
| 0x00706040 0x00706B50 0x00846100 0x00846410 0x00868E50 0x00869020 | worn clothing and armour | strong texts of 0x0057FF92 (0x0042B040 too in 0x00706B50 0x00846100 0x00846410) gone, the shared size bodies |
| 0x005E4430 | `CTCQuestCompletionUI::Activate` | a 15-byte stand-in for 0x0042B040 and the local definition and string classes gone, shared headers; the head comment gave 778 bytes, it has 775 |
| 0x008946E0 0x00894820 0x00894950 0x008DA0F0 | three `CGameScriptInterface` functions, `CModeScorpionKingTailPlunge::Spike` | strong text of 0x0042B040 gone, the shared size body |

**Copies that differ from their home and are used** (uc_count.py): 24 at HEAD, 0 now.

**Names:** a raw search of the three PDB files for the whole decorated name finds all 20 leaf names and 0x0042B040 in each: Ego_d.pdb 2 hits, Ego_r.pdb 1, FableWin.pdb 2, the same counts for every name (the number of the unnamed namespace in 0x00868E50 left open). No descriptive name.

## 2. Which function stands at 0x005850FD and at 0x00646DBD

- **0x005850FD, 1,678 bytes, is `CTCInventory::GetStyleCardsListUIComponent(long, long, long, NUISystem::CComponent*)`** (Ego_d.pdb 2 hits, Ego_r.pdb 1, FableWin.pdb 2). One reference in Fable.exe: the 5-byte jump 0x0058A724, `ConstructStyleCardsScreen`, which `NUISystem::CManager::Action` 0x0041E6D3 calls at 0x00421DA6. The function looks up UI_MENU_ENTRY_HAIRCUTS, UI_MENU_ENTRY_FACIAL_HAIR and UI_MENU_ENTRY_TATTOOS. It calls the real 0x0057FF92 twice (+0x152, +0x630).
- **0x00646DBD, 381 bytes, is `NPlayerGui::CAutoPickupBar::DrawStatBarOnLeft`** (Ego_d.pdb 2 hits, Ego_r.pdb 1, FableWin.pdb 2). One reference: slot 0 of the class table 0x0125A768. The RTTI of that table says `.?AVCAutoPickupBar@NPlayerGui@@`, and the class's constructor 0x006543FF stores the table (the instruction at 0x00654414). It calls the real 0x0042B040 once (0x00646ED7).
- 0x0057FF92 has 48 callers, 0x0042B040 has 47. Neither lookup stands a second time at one of the two addresses.

## 3. Tests

20 of 20 pass. 18 link the row's object and do not link without it. 0x00868E50 and 0x00869020 include the source of the row, because their functions work with an unnamed namespace whose symbols change with the path of the file; for the error control the same cases also ran on the row's object. Two tests are new (0x005E4430 0x00706B50: the old ones held a copy of the logic), 0x005B5BE6 has the test of C_NCURE_17, 17 were changed by this kit:

- Before every call of the row's function 1 KB of the stack is filled with 0x5A. 0x005850FD: the loss of the start value of the handle at +0x623 is noticed now.
- Eleven tests of C_NCURE_17, on its text of 08:28: every case runs three times, with definitions that others hold too (counts 5 and 3) and with definitions that only the function holds, which it has to end through the right place of their table. Beside every searched component stand others with the kinds next to it. A float that differs in its last bits shows. A member called on an unknown object is a fault. Trees also have left branches. 22 new cases, twelve of them for 0x005B4EBA, whose expected texts come from a second writing of the function in another language, which also gives the eight old ones.
- 0x005B43A2: also an item that has no modifier of its own, and the menu with a worn piece. The three lookups: also a definition that three others hold.

**Error control.** Each place of the row's own function was made wrong once in the linked test program, 2,696 errors: every conditional jump turned round (496); the displacement of every memory operand changed by 4, those of the stack pointer, addresses and padding left out (1,329); every number of add, sub, push, cmp, mov, shr, shl, sar, imul, test, or changed by 4 and of and by 2, those of the stack pointer and addresses left out (343); every instruction that writes memory (push and call left out) replaced by NOPs, an fstp by fstp st(0) (528). 2,461 were noticed. The other 235 cannot show; the reason per place:

(a) a null written into a handle whose reference is given back; it is not read again. (b) the end of the component map: only used for a component whose presence bit is set and whose entry is missing; the map and the bits agree. (c) the call that ends an object whose last reference is given back; it is never the last one here. (d) the address of a result that nobody reads. (e) the address of an allocator without members. (f) the changed test differs only for a value that is no number. (g) only compared with 0, and the changed number is not 0 either.

- 0x0057FF92, 40 errors, 7 not noticed: +5c (c), the function has just taken its own; +5f (a); +7a a null that the next store overwrites; +93 (c), the out handle has just taken its own.
- 0x005850FD, 311 errors, 27 not noticed: +ae category 4 does the same as every other category above 3; +b1 as +ae; +108 +126 +1a8 +201 +21b +27b +39f +686 (a); +5c9 +5cc +5ce +5d7 +5da +5dc +5e5 +5e8 +5ea +5f3 +5f6 +5f8 gives the memory of the four lists back; the test does not ask for that.
- 0x005935C4, 40 errors, 7 not noticed: +5c (c), the function has just taken its own; +5f (a); +7a a null that the next store overwrites; +93 (c), the out handle has just taken its own.
- 0x005B43A2, 219 errors, 12 not noticed: +34 (b); +62 (e); +117 +22b +296 (c), the item is held by the first handle; +16a +16e +174 gives the memory of the kept parts back; the test does not ask for that; +2bd this way out is only taken when the item is no suit, and then the handle of the suit is empty; +2c0 as +2bd.
- 0x005B4A95, 224 errors, 16 not noticed: +1a +34 +47 +5e +75 (d); +b4 (b); +c4 (e); +168 +355 (c), the function has just taken its own; +16b +1d1 +358 +3be (a); +1e6 the place beside holds the iterator, which stands at the same head after the loop.
- 0x005B4EBA, 783 errors, 68 not noticed: +f written again at +956 before anything reads it; +66 +7d +94 +ab +c2 +659 +670 +687 +69e +6b5 +782 +8f9 (d); +a7 the place beside holds the number of the item, 4 in the test, which is also the part that is put in here; +194 +1be +1e8 adds the mark of the third text, which is set there already; +202 +39f (g); +246 +256 +3c9 +3dc +401 also asks for the mark of the third text, which is always cleared before; +25e +3ab +3be +3d1 +3e4 +3f6 +409 also clears the mark of the second text, which is clear there already; +43d the place holds the part 5, whose bit 1 is 0; the loss of the start value is noticed; +48a +7b6 +92e +a97 +b7c +cc6 (a); +4bd every part from 1 to 5 sets the number itself; +63a +70f +9e0 (b); +6c8 +6d4 (e); +786 the insertion goes by the position and does not use the address of the list; +79b +913 (c), the list holds one; +8fd as +786; +94d the place holds 0 already, from +7b6 or +92e; +9e7 reached only with the entry of the shop, whose kind fits both limits; +a94 +b79 (c), the function has just taken its own; +a9b the place holds the number 0.0 already; +a9f the place beside holds the empty handle of the suit, also 0; with a suit no armour has that entry; +d13 the list of items is never empty, and its address is not 4.
- 0x005B5BE6, 51 errors, 0 not noticed.
- 0x005E4430, 155 errors, 6 not noticed: +83 a null that +88 overwrites; +9d (c), the screen has just taken its own; +1cd (g); +1e4 the sum is not used; +2eb +2f1 writes the same null; +2f1 +2eb writes the same null.
- 0x00646DBD, 93 errors, 7 not noticed: +82 +d8 (f); +a0 reached only if the list is empty after a step that takes nothing out of it; +105 the place holds the address of the bar, whose bit 1 is 0; the loss of the start value is noticed; +122 as +105.
- 0x006AE320, 33 errors, 6 not noticed: +64 (c), the function has just taken its own; +67 (a); +87 a null that the next store overwrites; +a3 (c), the out handle has just taken its own.
- 0x00706040, 100 errors, 8 not noticed: +31 the step is 12, so both limits end the loop after the third kind; +c7 +174 (c), the function has just taken its own; +d1 +17e (a); +1e0 read again only in a third turn, and there are at most two kinds below the highest.
- 0x00706B50, 52 errors, 6 not noticed: +9d the back link of the local list is only read by the insertion at its end, which reads the one of the head; +dc a null that +f4 overwrites; +121 the head of the local list is freed right after; +124 as +121.
- 0x00846100, 83 errors, 4 not noticed: +17 a creature without the component of kind 70 makes Fable.exe read a pointer that was never set; the test leaves that out; +34 +ba +271 (b).
- 0x00846410, 74 errors, 3 not noticed: +34 (b); +4b a null that +69 overwrites.
- 0x00868E50, 77 errors, 9 not noticed: +37 (b); +4e a null that +68 overwrites; +12c +140 +15b (c), the map holds one; +133 (a); +1ab the head of the local list is freed right after; +1b1 as +1ab.
- 0x00869020, 198 errors, 29 not noticed: +d the size of the new map, written again before anything reads it; +33 the first piece that goes into the map overwrites it; +45 as +33; +82 +87 +89 +8e +93 reached only with an empty map, whose root is null; +b8 +c4 (c), the map holds one; +11c the loop at +232 compares begin and end itself; +11f +125 as +11c; +136 the start value 4 is a number of 6e-45, lost in the first addition; +1c2 (b); +1f1 +26c +2e6 +301 (f); +271 (g); +38b +392 +399 +39c empties the map, whose head is freed right after.
- 0x008946E0, 38 errors, 3 not noticed: +f8 the class table that already stands there; +10c +10f (c), the returned copy has just taken one.
- 0x00894820, 36 errors, 3 not noticed: +d1 the class table that already stands there; +e1 +e4 (c), the returned copy has just taken one.
- 0x00894950, 39 errors, 3 not noticed: +f3 the class table that already stands there; +103 +106 (c), the returned copy has just taken one.
- 0x008DA0F0, 50 errors, 11 not noticed: +5f +63 +7a +80 +84 +88 +8c +90 +94 a member of the CThingAICreatureInit object, which the function builds and never uses; +138 (b); +15d read only after the search has written it.

## 4. Evidence, on trial objects

- Own functions against Fable.exe: exe.py 20 of 20 equal, retail.sh 20 of 20 equal, all targets proven (logs/exe.txt, logs/retail.tsv). Names of an unnamed namespace were given to exe.py as the trial objects spell them, with the address.
- Step 6: every row OK. Call targets: 249 functions compared, 4 other than at HEAD, no other address in any of them: `list<long>`'s clear 0x0042A168 under its STLport name in 0x00706B50 0x00868E50 0x00869020, where one table line has a second name for it with equal bytes, and in 0x00869020 a name of an unnamed namespace, which holds the path of the file. New local classes: 0. Rows outside the kit that include a source or test of it: 0.
- Step 6b (strongdef_check.py on the trial objects, today's head): 130 clashes. Every one names one of the seven rows that wait for their own kits: 21 each for 0x005B3C95 0x00706290 0x00706370 0x007066A0 0x00706880 0x00706950, 4 for 0x005B3D7A. No strong copy of a lookup is left outside the kit. 736 copies outside have the same bytes. 0x00607330 (C_NCURE_6) holds a pick-any copy of 0x0042B040 with other bytes that nothing in it uses; it stands at HEAD and is no clash.
- Early check clash_t.py: two pairs, `_List_base<long>`'s constructor 0x0042AB58 in 0x005B43A2 and `list<long>::remove` 0x0084ACE0 in 0x00846100. HEAD has both with the same selections; one early check of this builder's own build line lets through only such pairs (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list. Step 6b lists both as debt of HEAD, not as clashes.
- Name tracker on the kit's sources: one address moves, 0x005794C3 (`list<long>::_M_insert_dispatch`) from split_unknown to agree_std, because 0x00706B50 calls it by its own name now (text of C_NENGINE_1).
- Not run: the build and what needs it. A trial with the final texts of the other kits, which are not finished.

## Landing
- Queue subject: `land: three definition lookups are pick-any as in the header, 17 rows use the shared bodies (C_GETSUBDEF_4)`
- Body: `GetSubDef<CAppearanceModifierDef>, GetSubDef<CHeroSuitDef> and GetSubDef<CGoldDef> are instances of the shared template. 17 rows no longer hold their own copy of these or of GetDef<CThingObjectDef>. No own function changes a byte.`
