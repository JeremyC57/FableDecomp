import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; rt=open(L+'r/k2.rt.md').read()
hdr=[('005C1140, 0x005C1153, 0x005C11FA','engine/CItem.h'),('005C135E, 0x005C1489','engine/NInventory_CTCInventoryBase.h and stlport/fable_containers.h'),('005F9A29','engine/CDefPointer.h'),('006D4B40','engine/CMemoryDataInputStream.h'),('00758E00, 0x00758FC0','engine/CWoundMorphs.h')]
g=[('0065E0F8','0065E117'),('0065E37E','0065E3A3'),('006892A0','0048A4D0'),('006A6AB0','00526050'),('00701AB0','00701AD0'),('00717EB0','00718020'),('00718860','00718020'),('007189C0','007189E0')]
t=f'''# C_R3PLAIN_2: 67 landed rows take the names of the PDBs and of STLport

Account C kit (builder CB4), built from the edits of reader R3 (sheet R3_PLAIN_2). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** The rows had stand-in names: `ListWrapper_00655eb4`, `CForwarder_005c1489`, `vfunc_61`, "copy of a string constructor". Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Nine rows go from a class of their own to the shared header**, with switches that exist already:

| Rows | Shared header |
|---|---|
'''
t+=''.join(f'| 0x{a} | {b} |\n' for a,b in hdr)
t+='''
2. **Five names differ from the reader's sheet.**
- 0x0066124B is `std::__copy_aux`, 0x00661287 is `std::copy`, both from a `set<long>` range to a `back_insert_iterator<vector<long> >`. 0x0066124B had the name `ConstructString`. It takes the `__false_type` tag in edx, and 0x00661287 is its only caller. The only caller of 0x00661287 is `CTCVillage::OnSerialise` 0x0065CE9B, whose member `PlayersCrimes` is `set<long>` in Ego_r.pdb.
- 0x00655EB4 is `list<SDamageValue>::push_back`: it calls `insert` at `end()`. The name at HEAD said "push front".
- 0x0059AA43 `_M_create_nodes` is protected, because 0x0059AC9F calls it so.
- 0x005C1489 is `std::__copy_backward_ptrs`; 0x005C2831 and 0x005C1489 call the same 0x005C135E under one name now.

3. **Eight constructors of `CIntelligentPointer<T>` use engine/CIntelligentPointer.h.** The class table of each object had a wrong function in slot 0; now it names the deleting destructor, as retail's table does. The objects emit that function as a pick-any copy, and the class table uses it. Each copy has the bytes and the callees of its landed home:

| Constructor | Home of the copy | Copy against home |
|---|---|---|
'''
t+=''.join(f'| 0x{a} | 0x{b} | equal, 28 bytes |\n' for a,b in g)
t+='''
4. **Three rows without a new name cure a copy.** Under the right names of this kit's homes, three landed units held a used copy that differs. Their own functions do not change:

| Row | Change | Home | Before, and now |
|---|---|---|---|
| 0x0059B4FE | `_M_destroy_nodes` declared `extern template` | 0x0059AA64 | the copy had a frame pointer (35 bytes; retail's body has none, 33 bytes); no copy now, the unit calls the home |
| 0x0065BE6C | `_M_create_node` and `insert` declared `extern template` | 0x0065F37A, 0x0065FD39 | both copies had a frame pointer (36 and 38 bytes; retail's bodies have none, 33 and 37 bytes); no copy now, the unit calls the homes |
| 0x007658B0 | engine/CCountedPointer.h in place of a class of its own | 0x00764400 | the copy called the deleter through a member pointer; it equals the home now |

5. **A data name.** 0x0073E1D0 names the empty string 0x0129AAF4 `CCharString::NullChar`, protected as in Ego_d.pdb.

**Rows (67)**

'''+rt+'''
A name with "no PDB" is a function of STLport 4.6. The PDB builds use another STL, so the PDBs cannot list it. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it. 0x00592CCD had a generated link-only name; its line goes, and the new one says what is known now.

**Own functions.** All 67 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Tests.** 0x005C1140 and 0x005F9A29 have new tests: each links the row's object with a recorder for the callee `__uninitialized_fill_n`. The two tests at HEAD could only call the row by its stand-in name, as a function of one argument; they checked that the callee gets the first argument and that the address of the tag object is not null. The new ones check both, and also that there is one call, that the count and the value reference arrive, that the tag is an object of its own, and that the callee's result comes back. They check no less. The other rows keep their landed tests.

**Not in this kit.** 0x005FB630, 0x005FB7E0, 0x0063D960, 0x0063DB30 and 0x0066E985 hold a second, strong body of a function whose home is another row. That is the state at HEAD and stays open work. 0x005DA7F0 `CTCWeapon::GetWeaponClass` stays out: under its name it meets a pick-any copy in 0x005DAA40, and nothing shows that retail has it inline (Ego_r.pdb and FableWin.pdb take both functions from tc_weapon.obj). 0x006A92B0 `CJoystick::CInitRumble::CInitRumble` follows in a later kit as a pick-any home. 0x006F9720 calls 0x006F9640 and 0x006F90D0 under names of its own; engine/NAnimationEvents_CManager.h does not declare the two private members. It did not bind them at HEAD either.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 67 rows take the PDB and STLport names of their functions (C_R3PLAIN_2)`
- Body: `Containers, sort helpers, quest and damage lists, camera and inventory functions had stand-in names, and callers used other names than the homes. They take the names of Ego_r.pdb and FableWin.pdb, or the STLport 4.6 name where the PDBs have no instance. Nine rows move to shared headers, eight smart-pointer constructors get retail's class table, and three units lose copies that differed. No shared header changes.`
'''
t=t.replace('its copies are cured (item 5)','its copies are cured (item 4)').replace('**Nine rows go from','**Ten rows go from').replace('Nine rows move to','Ten rows move to').replace('| 0x005C1140, 0x005C1153, 0x005C11FA |','| 0x0059310D | stlport/fable_containers.h |\n| 0x005C1140, 0x005C1153, 0x005C11FA |')
t=t.replace('| 0x0059310D | (caller) | own name unchanged; new callee names: none | |','| 0x0059310D | (caller) | own name and callee names unchanged; shared header (item 1) | |')
for a,b in g:
    t=t.replace(f'| 0x{a} | (caller) | own name unchanged; new callee names: none | |',f'| 0x{a} | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |')
    if a not in ('0065E0F8','0065E37E'): t=t.replace(f'| 0x{a} | 0x{b} | equal, 28 bytes |',f'| 0x{a} | 0x{b} | equal, 30 bytes |')
open(L+'r/k2.draft.md','w').write(t)
