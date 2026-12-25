import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'; I=L+'T5/src/'; O=L+'C_R2PLAIN_1/'
def ed(r,*p):
    t=open(I+r+'.cpp').read()
    for a,b in p: assert t.count(a)>=1,(r,a[:60]); t=t.replace(a,b)
    open(O+'src/'+r+'.cpp','w').write(t)
ed('00c1f640',('call CMember_00c35170::CMember_00c35170','call CSingleItemTable::CSingleItemTable'),
 ('// (labelled CBaseIntelligentPointer; the landed relocation name CMember_00c35170 is kept, since a game-side\n// constructor 0x00A01B10 also emits that name).\n','// (CSingleItemTable, the table with room for one entry). All classes come from libpk/CItem.h (descriptive names).\n'))
ed('00c1f720',('// CVtable_012b3498::CVtable_012b3498(void*) -- EH-framed: vtable, argument kept at +0x4, CMember_00c35170 member at +0x8 default-constructed out of line\n',
 '// CKeyedItem::CKeyedItem(long key) -- EH-framed: class table 0x012B3498, the key kept at +0x4, the CSingleItemTable member at +0x8 default-constructed out of line\n// Leaf: ??0CKeyedItem@@QAE@J@Z\n// Naming: the class of libpk/CItem.h, whose table is 0x012B3498; CItemAction::CItemAction 0x00C1EE60 calls this constructor by the same name.\n//   Descriptive: no PDB covers libpk.\n'),
 ('CVtable_012b3498::`vftable','CKeyedItem::`vftable'),('call CMember_00c35170::CMember_00c35170','call CSingleItemTable::CSingleItemTable'),('// One of 8 bodies of this shape.\n',''))
ed('00c44eb0',('// The container root and the container destructors are out of line (0x00C452C0 / 0x00C45750).\n// The classes are named by address.\n','// The classes come from libpk/PKCTRRedblackTree.h and libpk/PKCFrallocStatic.h (descriptive names; no PDB covers libpk).\n'),
 ('call CPart8::CPart8','call PKCFrallocStatic<PKCTRRedblackNode>::PKCFrallocStatic'),('call CPart20::CPart20','call CVtable_012b7ca0::CVtable_012b7ca0'))
ed('00c44f80',('// Vendor naming V2 (plan phase 1, one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CNode_00c44f80@@QAE@XZ); 0x00C22A00 ??1CBankArray@@QAE@XZ (was ??1CFirst_00c44f80@@QAE@XZ)\n',''),
 ('call ~CLast ','call ~CPKArray '),(' The manifest label is propagated; the classes are named by\n// address.',' The classes come from libpk/PKCTRRedblackTree.h\n// (descriptive names; no PDB covers libpk).'))
ed('012126e0',('CVtable_012b3474::CVtable012b3474_CVtable012b3474_00c1f640','CHashedItem::CHashedItem'))
ed('01212700',('CVtable_012b3498::CVtable012b3498_CVtable012b3498_00c1f720','CKeyedItem::CKeyedItem'))
ed('01215392'); ed('012153cb')
rows=set(open(O+'rows.txt').read().split())|set('00c1f640 00c1f720 00c44eb0 00c44f80 012126e0 01212700 01215392 012153cb'.split())
open(O+'rows.txt','w').write('\n'.join(sorted(rows))+'\n'); print(len(rows))
n=open(O+'names.txt').read()
if '00c1f720=' not in n: open(O+'names.txt','a').write('00c1f720=??0CKeyedItem@@QAE@J@Z\n01212700=??0CKeyedItem@@QAE@J@Z\n')
