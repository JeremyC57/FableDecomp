# inclass.py <header> <unique substring of the Alloc declaration line> <MACRO> <Entity> <Outer> <addr> <ctor note>: wrap the nested entity-script
# Alloc declaration in an add-only opt-in that defines it in the class (AUTH30 R2 / nf88 in-class form; NESTED_ALLOC_FORM.md); the #else arm is the
# unchanged line.
import sys
h,sub,mac,ent,outer,addr,note=sys.argv[1:8]; ctor=sys.argv[8] if len(sys.argv)>8 else ''
L=open(h).read().split("\n"); idx=[int(sub[1:])-1] if sub.startswith("@") else [i for i,l in enumerate(L) if sub in l]; assert len(idx)==1,(idx,sub)
i=idx[0]; old=L[i]; ind=old[:len(old)-len(old.lstrip())]
new=[f'#ifdef {mac}',
 f'{ind}// Opt-in (agent BEH11, 2026-12-06, row 0x{addr}; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script',
 f'{ind}// Alloc inline, 581 of 581): ?Alloc@{ent}@{outer}@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z',
 f'{ind}// (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; {note}. The #else line is the',
 f'{ind}// unchanged default declaration. No layout change.',
 f'{ind}static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc({outer}& parent, CScriptDataBase* data, const CScriptThing& me) {{ return CCountedPointer<CEntityScriptBase>(new {ent}(parent, data, me)); }}',
 ]+([f'{ind}{ent}({outer}&, CScriptDataBase*, const CScriptThing&);   // 0x{ctor} (FableWin.pdb ??0{ent}@{outer}@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z: one PDB; the landed row\'s Leaf)'] if ctor else [])+['#else', old, '#endif']
L[i:i+1]=new; open(h,'w').write('\n'.join(L))
