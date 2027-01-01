"""w12/d9.py : the statics of tc_inventory_experience.obj"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
NM={'g_pUndoYesNoDialog':'pyes_no','g_pUndoMousePointer':'pmouse','g_UndoStat':'StatToUndo','g_UndoAbility':'AbilToUndo'}
for a in '0056e866 0056e974 00570009 005701da 00576c4f 00576ed1'.split():
    t=get(a)
    if a=='0056e974': t=t.replace('?g_pUndoYesNoDialog@@3PAVCYesNo@NUISystem@@A','?g_pUndoYesNoDialog@@3PAVCComponent@NUISystem@@A').replace('extern NUISystem::CYesNo* g_pUndoYesNoDialog;','extern NUISystem::CComponent* g_pUndoYesNoDialog;')
    for o,n in NM.items(): t=re.sub(r'(?<=[^\w?])%s\b|(?<=\?)%s(?=@)'%(o,o),n,t)
    i=t.index('\n#'); t=t[:i]+'''
// Names (C_ONE_12D): 0x013B8AFC StatToUndo, 0x013B8B00 pmouse, 0x013B8B04 pyes_no, 0x013B8B08 AbilToUndo are variables of tc_inventory_experience.obj
//   in Ego_r, Ego_d and FableWin; the PDBs record pmouse and pyes_no as file-local. Here they are external: the users are files of their own.'''+t[i:]
    assert not re.search('g_pUndo|g_Undo',t); out(a,t)
