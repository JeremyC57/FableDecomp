B="the PDB builds use another STL, so no PDB lists STLport's inner helpers; "
A="the PDBs list no instance of this template; "
C='one-source:caller-binding'
D={
'0065602f':(C,B+"node of 0x2C bytes = two links and the 0x24-byte NPlayerGui::CStatBar::CChangeText; called only by the list's insert 0x00656239"),
'00656239':(C,A+"links the node made by 0x0065602F; called only by push_back 0x006567EC"),
'006567ec':(C,A+"insert at end() through 0x00656239; called only by NPlayerGui::CStatBar::AddChangeText 0x0064DAE0"),
"006e8400":("best-evidence:only caller + landed caller spelling","a member of CCombatManager in no PDB; the only caller, the member 0x006EABB0 of CCombatManager, passes its own object and one creature; the body finishes the current action of the creature once it is free to do so, as 0x0093D140 does on PBrain->Creature"),
}
