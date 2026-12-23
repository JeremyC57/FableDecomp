import glob
G=lambda a: glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
rd=lambda a: open(G(a),newline='').read()
def wr(a,s): open(G(a),'w',newline='').write(s)
def ed(a,subs):
    s=rd(a)
    for x,y in subs:
        assert s.count(x)==1,(a,s.count(x),x[:80]); s=s.replace(x,y)
    wr(a,s)
h='rebuild/include/libpk/PKRASlaveObject.h'; s=open(h).read()
i=s.index('// PKRASlaveObject (libpk'); 
open(h,'w').write(s[:i]+'''// The two kinds of pending read of libpk's RA master object. When a read ends, the callback PKRASlaveCallback calls OnComplete, which
//   reports to the owner and deletes the slave.
//   PKRASlaveObject, 8 bytes: class table 0x012B93D4, two slots (no type descriptor); the constructor 0x00C62E20 and the destructor
//   0x00C62E10 store it. The next word, 0x012B93DC, is the table of PKRASlaveCallback.
//   PKRASlaveObject_Local, 0x1C bytes: class table 0x012B938C, two slots, then text. It reads into a buffer of its own and copies the part
//   that was asked for to its destination.
//   Names: libpk has no PDB; the classes are named after their file strings ".\\PKRASlaveObject.cpp" (0x00C62E60) and
//   ".\\PKRASlaveObject_Local.cpp" (0x00C62C70), the members are descriptive.
class PKRACMasterObject;                                     // ".\\PKRACMasterObject.cpp"
class PKRASlaveObject {
public:
    PKRASlaveObject(void* owner);                            // 0x00C62E20
    virtual ~PKRASlaveObject();                              // 0x00C62E10; slot 0 is the deleting destructor 0x00C62F30
    virtual void OnComplete(bool success, long flags);       // slot 1, 0x00C62E40
    PKRACMasterObject* m_pOwner;                             // +0x04
};
class PKRASlaveObject_Local : public PKRASlaveObject {
public:
    PKRASlaveObject_Local(void* owner, unsigned long count, unsigned long size, unsigned long offset, void* dest);   // 0x00C62C70
    virtual ~PKRASlaveObject_Local();                        // 0x00C62BB0; slot 0 is the deleting destructor 0x00C62DF0
    virtual void OnComplete(bool success, long flags);       // slot 1, 0x00C62C30
    void* GetBuffer();                                       // 0x00C62C20
    unsigned long  m_count;                                  // +0x08 bytes to read, the size of the buffer
    unsigned long  m_size;                                   // +0x0C bytes to copy
    unsigned long  m_offset;                                 // +0x10 first of them in the buffer
    unsigned char* m_pBuffer;                                // +0x14
    void*          m_pDest;                                  // +0x18
};

#endif
''')
N='// Name: libpk has no PDB; class and members are descriptive (libpk/PKRASlaveObject.h, after the file string ".\\PKRASlaveObject%s.cpp").\n'
wr('00c62e10','''// PKRASlaveObject::~PKRASlaveObject() -- nothing to release: the store of the class table 0x012B93D4 is all that is left
// Leaf: ??1PKRASlaveObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62E10, 7 bytes. Called by the deleting destructor 0x00C62F30 and by the derived destructor 0x00C62BB0.
'''+N%''+'''#include "libpk/PKRASlaveObject.h"

PKRASlaveObject::~PKRASlaveObject()
{
}
''')
wr('00c62f30','''// PKRASlaveObject::`scalar deleting destructor'(unsigned int flags) -- run ~PKRASlaveObject 0x00C62E10, free the object when bit 0 of the flags is set, return this
// Leaf: ??_GPKRASlaveObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62F30, 30 bytes, `ret 4`: slot 0 of the class table 0x012B93D4.
'''+N%''+'''// Option S thin row: VC7.1 emits the class table, and with it this function, in the unit of the constructor 0x00C62E20; no code of its own here.
#include "../src/compiled/00/c6/PKRASlaveObject_PKRASlaveObject_00c62e20.cpp"
''')
wr('00c62df0','''// PKRASlaveObject_Local::`scalar deleting destructor'(unsigned int flags) -- run ~PKRASlaveObject_Local 0x00C62BB0, free the object when bit 0 of the flags is set, return this
// Leaf: ??_GPKRASlaveObject_Local@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62DF0, 30 bytes, `ret 4`: slot 0 of the class table 0x012B938C.
'''+N%'_Local'+'''// Option S thin row: VC7.1 emits the class table, and with it this function, in the unit of the constructor 0x00C62C70; no code of its own here.
#include "../src/compiled/00/c6/CSBAgents_CSBAgents00c62c70ctor_00c62c70.cpp"
''')
wr('00c62c20','''// PKRASlaveObject_Local::GetBuffer() -- the buffer the reader fills (+0x14)
// Leaf: ?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62C20, 4 bytes. Its caller 0x00C4C8B0 hands the result to the reader's Load.
'''+N%'_Local'+'''#include "libpk/PKRASlaveObject.h"

void* PKRASlaveObject_Local::GetBuffer()
{
    return m_pBuffer;
}
''')
s=rd('00c62bb0'); i=s.index('struct CInventoryItemBase_00c62bb0'); s=s[:i]
s=s.replace('// CTCInventoryItem_00c62bb0::~CTCInventoryItem_00c62bb0() --','// PKRASlaveObject_Local::~PKRASlaveObject_Local() --')
a=s.index('// Retail: Fable'); s=s[:a]+'// Leaf: ??1PKRASlaveObject_Local@@UAE@XZ\n// Flags: /EHsc\n'+s[a:]
s=s.replace('The manifest\n// label (`OnDie`) is propagated garbage; the class is named by address.\n','The manifest\n// label (`OnDie`) is propagated garbage. The base destructor is ~PKRASlaveObject 0x00C62E10.\n'+N%'_Local')
wr('00c62bb0',s+'''#include "libpk/PKRASlaveObject.h"

PKRASlaveObject_Local::~PKRASlaveObject_Local()
{
    if (m_pBuffer) {
        ::operator delete(m_pBuffer);
        m_pBuffer = 0;
    }
}
''')
s=rd('00c62e40'); i=s.index('class PKRASlaveObject {'); j=s.index('};\n',i)+3; s=s[:i]+'#include "libpk/PKRASlaveObject.h"\n'+s[j:]
s=s.replace('''// Name: the landed PKRASlaveObject rows (0x00C62E20, 0x00C62E60) declare slot 1 as OnComplete; the first parameter is a
//   bool here because the derived override 0x00C62C30 tests it as a byte (`test al,al`) and both pass the whole word on
//   (the landed PassToSlave declares it `void* data`). Descriptive (libpk, no PDB).
''','''// Name: descriptive (libpk, no PDB). The first parameter is a bool because the derived override 0x00C62C30 tests it as a byte
//   (`test al,al`); both pass the whole word on.
'''); assert 'PassToSlave' not in s; wr('00c62e40',s)
s=rd('00c62c30'); i=s.index('class PKRASlaveObject {'); j=s.index('};\n',s.index('class CVtable_012b938c'))+3; s=s[:i]+'#include "libpk/PKRASlaveObject.h"\n'+s[j:]
s=s.replace('CVtable_012b938c::OnComplete','PKRASlaveObject_Local::OnComplete').replace('?OnComplete@CVtable_012b938c@@UAEX_NJ@Z','?OnComplete@PKRASlaveObject_Local@@UAEX_NJ@Z')
i=s.index('//   0x012B938C (word'); j=s.index('// Callees'); s=s[:i]+'//   0x012B938C (word at 0x012B9390). The class: constructor 0x00C62C70, destructor 0x00C62BB0, buffer access 0x00C62C20.\n'+s[j:]
i=s.index('// Name:'); j=s.index('// Shape:'); s=s[:i]+N%'_Local'+'//   The slot overrides PKRASlaveObject::OnComplete 0x00C62E40.\n'+s[j:]
assert 'CVtable_012b938c' not in s; wr('00c62c30',s)
s=rd('00c62c70'); i=s.index('struct PKRASlaveObject {'); j=s.index('CSBAgents_00c62c70::CSBAgents_00c62c70('); k=s.index('{\n',j)
s=s[:i]+'''#include "libpk/PKRASlaveObject.h"

PKRASlaveObject_Local::PKRASlaveObject_Local(void* owner, unsigned long count, unsigned long size, unsigned long offset, void* dest)
    : PKRASlaveObject(owner), m_count(count), m_size(size), m_offset(offset), m_pBuffer(0), m_pDest(dest)
'''+s[k:]
s=s.replace('// CSBAgents_00c62c70::CSBAgents(owner, count, a, b, c) -- EH-framed constructor of a local slave-object buffer (vtable 0x012B938C over the base built from the owner @ 0x00C62E20, whose inline empty destructor stores 0x012B93D4 (0x00C62E10 on unwind; state 0)): the count at +8, the two qualifiers at +0xc / +0x10,','// PKRASlaveObject_Local::PKRASlaveObject_Local(owner, count, size, offset, dest) -- EH-framed constructor of a slave object with a buffer (class table 0x012B938C over the base built from the owner @ 0x00C62E20; the base destructor 0x00C62E10 runs on unwind, state 0): the count at +8, size and offset at +0xc / +0x10,')
s=s.replace('// Retail: Fable','// Leaf: ??0PKRASlaveObject_Local@@QAE@PAXKKK0@Z\n// Flags: /EHsc\n// Retail: Fable',1).replace('// The classes are named by address.\n',N%'_Local'); assert 'CSBAgents_00c62c70::' not in s; wr('00c62c70',s)
ed('00c4c8b0',[('''struct CSBAgents_00c4c8b0 {                // the script-slave buffer, 0x1c bytes
    virtual void Destroy(int flags);       // deleting destructor
    unsigned char _body[0x18];
    CSBAgents_00c4c8b0(CMasterObject_00c4c8b0* owner, unsigned long count, void* a, void* b, void* c);   // 0x00C62C70
    void* GetBuffer();                     // 0x00C62C20
};
''','#include "libpk/PKRASlaveObject.h"     // the slave object with a buffer, 0x1c bytes\n'),
('void* buffer, CSBAgents_00c4c8b0* agents,','void* buffer, PKRASlaveObject_Local* slave,'),
('CSBAgents_00c4c8b0* agents = new CSBAgents_00c4c8b0(this, count * stride, (void*)d, b, c);','PKRASlaveObject_Local* slave = new PKRASlaveObject_Local(this, count * stride, d, (unsigned long)b, c);'),
('if (!agents) {','if (!slave) {'),('agents->GetBuffer(), agents,','slave->GetBuffer(), slave,'),('''        if (agents)
            agents->Destroy(1);
''','''        delete slave;
''')])
for a,o,c,p in (('01216480','_unattributed::unattributed_CTCInventoryItem00c62bb0_00c62bb0','PKRASlaveObject_Local::~PKRASlaveObject_Local',''),('01216492','CSBAgents::CSBAgents_CSBAgents00c62c70ctor_00c62c70','PKRASlaveObject_Local::PKRASlaveObject_Local',''),('0121649a','CSBAgents::CSBAgents_CSBAgents00c62c70ctor_00c62c70','PKRASlaveObject_Local::PKRASlaveObject_Local',''),('012164a2','CSBAgents::CSBAgents_CSBAgents00c62c70ctor_00c62c70','PKRASlaveObject_Local::PKRASlaveObject_Local','')): ed(a,[(' of '+o+' ',' of '+c+' ')])
