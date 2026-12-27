TITLE='the vector\'s fill insert is public, NROWS rows'
SUBJECT='std::vector::_M_fill_insert gets the access letter of STLport 4.6 in its seven homes, and its callers call it so (NROWS rows)'
BODY='Three switches of stlport/fable_containers.h made _M_fill_insert a protected member. STLport 4.6 has it as a public one (stl/_vector.h line 370), and Fable.exe was built with STLport. The seven homes with the protected spelling (IAE) take the public one (QAE), and so do their callers. Two functions of the weapon trail, 0x00BCD660 and 0x00BCDEE0, stand on the shared vector now instead of classes of their own.'
PROBLEM='`std::vector<T>::_M_fill_insert` had two spellings. Most homes have the public one, seven had the protected one, because three switches of stlport/fable_containers.h put `protected:` in front of the member. No PDB has the name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb come from builds with another library. STLport 4.6 itself has the member public, at line 370 of stl/_vector.h; the `protected:` part of the class ends before it. So a row under one switch and a row without it could not call the same function by one name. 0x00BCD660 (CEngineInternalPrimitiveWeaponTrail::Update) and 0x00BCDEE0 (the resize of its two tracks) wrote their classes out by hand.'
WHAT={}
ITEMS=['''**The header.** In stlport/fable_containers.h the declaration of `_M_fill_insert` stands once, public, without the `#if` over FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE, FABLE_RETAIL_GROUP_REMAP_PASS29 and FABLE_RETAIL_CHUNK_READER_PASS29. The switches do the rest of their work as before. No other line changes.''',
'''**What the header changes in other rows.** The 57 landed files that set one of the three switches were compiled with the header of HEAD and with the new one. 41 objects are the same. In 16 the only difference is the letter in the name of `_M_fill_insert`; no byte and no other name changes. Ten of the 16 are rows of this kit. The six others are 0x00A90D60, 0x007B00C0, 0x007B9EC0, 0x00B1A870, 0x00B22670 and 0x0067F220; their texts do not change, their objects call the public name through the header, and the binding tables follow.''',
'''**The seven homes**, IAE to QAE: 0x0067EF00, 0x0075BB00, 0x007AFE20, 0x007B9B40, 0x009D3A20, 0x00A97F70, 0x00F281E0. Their bytes stay. The two of them that have a line in descriptive_names.tsv (0x009D3A20, 0x00A97F70) keep it with the new spelling, without the sentence that called the member protected after the PDBs.''',
'''**The callers with a class of their own** that said `protected:` too: 0x0075C040, 0x009D4010, 0x007B5210, 0x0081D9F0, 0x00B83FC0, 0x00B98170. One word goes in each. In 0x00B13530, 0x00B22100 and 0x00A985A0 only a comment is mended.''',
'''**0x00BCD660, CEngineInternalPrimitiveWeaponTrail::Update,** stands on a new shared header, engine/CEngineInternalPrimitiveWeaponTrail.h, made from the class records of Ego_r.pdb and FableWin.pdb, on engine/CEnginePrimitiveWeaponTrail.h, and on the shared vector and list.''',
'''**0x00BCDEE0, the one-argument resize of the two tracks,** wrote the vector out by hand and had a stand-in for the two-argument resize with 73 bytes, for 98 in Fable.exe. It uses the shared vector now. Its copy of the two-argument resize equals the home 0x00BCDE70 and its copy of the fill insert equals the home 0x00BCDCA0 (comdat_cmp.py: IDENTICAL, 98 and 308 bytes). Both homes stay as they are at HEAD.''',
'''**/Gr for 0x00BCD660 and 0x00BCDEE0** (CATALOG_EDITS.tsv): the homes of the helpers they call take their arguments in ecx and edx in Fable.exe, as for 0x0075BB00, which has the flag at HEAD. An example is the call at 0x00BCDD93 in 0x00BCDCA0, which gives `std::fill` 0x00BCD8F0 its two pointers in ecx and edx.''']
TESTS='Seven tests change. Those of 0x00BCD660 and 0x00BCDEE0 are written anew and link the row\'s object; the old ones were models. Eleven controls were run on these two, each with one error in the function, and the tests failed on every one of them. In the tests of 0x0075BB00, 0x0075C040, 0x0081D9F0, 0x00B83FC0 and 0x00B98170 only the word `protected` goes. The other eleven rows keep their tests.'
COMMENTS='The comments that called the member protected are mended in the texts of the kit; they name the line of STLport 4.6 now.'
TOP='''**On top: what needs reading**

- **The access is STLport\'s, not a PDB\'s**: no PDB can have the name (see "The header" below).
- **Six rows outside the kit change the name they call** without a change in their texts: 0x00A90D60, 0x007B00C0, 0x007B9EC0, 0x00B1A870, 0x00B22670, 0x0067F220.
- **/Gr is new for 0x00BCD660 and 0x00BCDEE0.**

'''
OPEN='''- 0x00BCD8F0 is `std::fill` for `CArray<C3DVector>`: its caller 0x00BCDCA0 has that name already. It should take the name and the shared template instead of its local class CElement12_0075b8d0.
- 0x00442770 is called from 0x00BCD660 as `std::vector<float>::resize`, while its own row is named as the one for `unsigned int`. It is not decided which of the two is right, or whether the linker folded two equal functions.
'''
FROM=', from the shared addresses that had more than one name'
SLOTLINE=''
