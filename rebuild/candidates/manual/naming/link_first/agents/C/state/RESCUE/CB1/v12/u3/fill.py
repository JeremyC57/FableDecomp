import os
L=os.environ['L']; p=L+'/v12/u3/readme3.tpl'; s=open(p).read()
R={'COPIES':'No used copy differs from its home in any of the 98 objects.',
'OUTSIDE':'98 objects read, 0 clashes. Two pairs stand in the list as they are at HEAD: the pick-any copy of 0x00428B10 (CCountedPointer<CComponent>::DeleteData) in the object of 0x0054A5D0, and that of 0x00547B90 (CMovie::FreeTextures) in the object of 0x005483C0. The homes are strong functions, before the kit and after it, under the same names; comdat_cmp.py finds the same size, bytes and relocations, only the selection differs. No row of the kit gains a further copy of either. No outside copy differs.',
'SELX':'93 of 98 rows are unchanged. Five deleting destructors go from strong to pick-any: 0x0041C760 (CSprite), 0x00540DD0 (CEditBox), 0x00548550 (CMovie), 0x00550C30 (CMesh) and 0x0055C4A0 (CHoverable). They get their real names `??_G...`, and the compiler writes a deleting destructor beside the table, so the language makes it pick-any; no line in HOME_CHANGE.tsv is needed.',
'LOCALS':'0 new (local_models.py). The local copies of the UI and HUD classes in the rows go away.',
'MOVES':'EXPECTED_MOVES.tsv has 76 moves. 73 names go to agree_pdb (61 from split_fixable, eight from agree_unverified, three from split_unknown, one from rtti_conflict) and one, an STLport list constructor at 0x00655B69, to agree_std. 0x013B8AB0 (CEditBox::IsAnEditBoxActive) goes from standin to split_fixable, because 0x00689DF0 still reads it under the old name (see Names of data). 0x013B8ADC loses its own name, since it is the second float of 0x013B8AD8 (CMouseCursor::GPosition).',
'NONAMEX':'none.',
'SIGS':"seven names have another signature in a PDB. 0x0053FE50 `?AddCharacter@CEditBox@NUISystem@@UAEXG@Z` differs only by `G` for the PDB's `_W`, the settled rule for wide characters in this repository. The other six are the adjustor thunks `??_E...@@WBI@AEPAXI@Z` (0x0041C6F0, 0x0052D710, 0x00540D60, 0x0054DA60, 0x00550C20, 0x00555130): the PDBs hold the same thunk with the adjustor of their own layout (`WCA@`, 0x20); Fable.exe subtracts 0x18, and the name states the number that is subtracted.",
'LEFTX':'Empty.',
'UNUSED':"Three unused copies differ from their homes, as at HEAD: in 0x00544C10 CAction's constructor (0x0042BE50), and in 0x005541E0 `clear` and the destructor of map<unsigned long, unsigned long>'s tree (0x00430046, 0x004301F3). Nothing in the objects refers to them."}
for k,v in R.items(): assert '@@%s@@'%k in s,k; s=s.replace('@@%s@@'%k,v)
s=s.replace("**Signature check** (pdb_sig_check.py): seven","**Signature check** (pdb_sig_check.py): seven")
open(p,'w').write(s)
