import subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
t=open(L+'bak/k4.draft.md').read()
def R(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
R('| 0x00680DC0, 0x006813A0 |','| 0x00686200 | engine/CPersistContext_TransferableComponent.h |\n| 0x00680DC0, 0x006813A0 |')
R('The PDBs pass references, not pointers.','The PDBs pass references, not pointers. 0x00686200 `TransferIn` is private virtual in both PDBs (`EAEX`); the name at HEAD said public.')
R('\n**Rows (58)**','''
11. **0x00BF6F80 `CLandscapeBackgroundTreeNode::BuildDefaultSection` takes four `long`**, as in Ego_r.pdb 0x00A3E650 and FableWin.pdb 0x02DE1590 (`QAEXJJJJ`). The name at HEAD had four `unsigned short`. The landed caller 0x00BDC180 calls it with `long` already.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. These differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `list<T>::push_back(const T&)` 0x006567EC; `vector<T>::resize(n, const T&)` 0x007595F0, 0x0075C040 and 0x00B44170; `vector<T>::erase` with plain pointers 0x00AE6A20; `CVectorMap::LowerBound`, which returns STLport's plain pointer, 0x00CBA190 and 0x00CBA1F0.

**Rows (58)**''')
R('**Not in this kit.**','''**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Not in this kit.**''')
open(L+'r/k4.draft.md','w').write(t)
