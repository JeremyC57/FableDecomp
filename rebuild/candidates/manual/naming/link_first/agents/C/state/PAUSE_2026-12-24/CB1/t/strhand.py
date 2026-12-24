import re,sys
sys.argv=['x']; exec(open(__import__('os').environ['L']+'/t/strtype.py').read().split('done={}')[0]+'done={}\n'+open(__import__('os').environ['L']+'/t/strtype.py').read().split('done={}\n')[1].split('def inc(')[0])
def rep(t,*prs):
    for o,n in prs:
        assert t.count(o)>=1,(o,t[:300]); t=t.replace(o,n)
    return t
def ed(a,*prs): put(a,rep(head(a),*prs),'hand')
B=C+I; BW=Wd+C+I
def cut(t,s,e):
    i=t.index(s); j=t.index(e,i)+len(e); return t[:i]+t[j:]
t=head('00403510'); t=rep(t,('class CWideString { public: ~CWideString(); };\n',''),
 ('    dtorB(&self->m_30);\n    dtorB(&self->m_2c);\n','    self->m_30.~CCharString();\n    self->m_2c.~CCharString();\n'))
t=re.sub(r'^extern "C" void __fastcall dtorB\(MemberB\* p\);.*\n','',t,flags=re.M)
t=re.sub(r'^struct Member[AB] \{ char pad\[4\]; \};.*\n','',t,flags=re.M)
t=re.sub(r'\bMemberA ( *m_)',r'CWideString \1',t); t=re.sub(r'\bMemberB ( *m_)',r'CCharString \1',t)
t=re.sub(r'reinterpret_cast<CWideString\*>\(&self->(m_\w+)\)->CWideString::~CWideString\(\)',r'self->\1.~CWideString()',t)
i=t.index('struct Host {'); j=t.rfind('\n\n',0,i)+2; t=t[:j]+BW+'\n'+t[j:]; put('00403510',t,'hand')
ed('00414ef0',('struct Ring { int dummy; };\nextern void __fastcall Ring_dtor(Ring* r);\n',B),('struct RingVec { Ring* first; Ring* last; };','struct RingVec { CCharString* first; CCharString* last; };'),('    Ring* p','    CCharString* p'),('    Ring* e','    CCharString* e'),('Ring_dtor(p);','p->~CCharString();'))
ed('00455c1d',('struct CSubObj { ~CSubObj(); };\n',''),('    CSubObj sub;','    CCharString sub;'),('this->sub.~CSubObj();','this->sub.~CCharString();'),('#pragma optimize("s",on)\n',B+'#pragma optimize("s",on)\n'))
ed('0045ce22',('struct MemberA48 {\n    void dtorA48();\n};\n',''),('class CResource {\n',B+'class CResource {\n'),('    MemberA48 mA;  ','    CCharString mA;'),('extern "C" void __fastcall MemberA48_dtor(MemberA48* self);   // 0x99eae0\n',''),('    MemberA48_dtor(&self->mA);','    self->mA.~CCharString();'))
t=head('004b8110'); t=cut(t,'class CWideString { public:','};\n\n'); t=cut(t,'struct StrRefB {','};\n'); t=rep(t,('    StrRefB  m0c;','    CCharString  m0c;'),('\nstruct SymPair_Dest_val {',BW+'\nstruct SymPair_Dest_val {')); put('004b8110',t,'hand')
t=head('00566530'); t=cut(t,'class CWideString { public:','};\n\n'); t=cut(t,'struct CSymOther {','};\n\n'); t=rep(t,('    CSymOther   sec_x;','    CCharString sec_x;'),('p->sec_x.~CSymOther();','p->sec_x.~CCharString();'),('// Flattened pair layout',BW+'\n// Flattened pair layout')); put('00566530',t,'hand')
t=head('0056c820'); t=cut(t,'class CWideString { public:','};\n\n'); t=cut(t,'struct StrA {','};\n\n'); t=rep(t,('    StrA   first;','    CCharString   first;'),('StrA leaf (dtor','CCharString leaf (dtor'),('[StrA, 0x99eae0]','[CCharString, 0x99eae0]'),('struct SymPair {',BW+'\nstruct SymPair {')); put('0056c820',t,'hand')
ed('005e0de0',('struct CInstanceCountedBase {\n    virtual ~CInstanceCountedBase();                // 0x0099EAE0\n};\n',B),('    CInstanceCountedBase            m_base;         // +0x00','    CCharString                     m_base;         // +0x00 (~CCharString 0x0099EAE0)'),('run the instance-counted base destructor','run ~CCharString on the string at +0'),
 ('member release = a non-polymorphic class with the base object as its FIRST MEMBER','member release = a non-polymorphic class with the string as its FIRST MEMBER'),('local model -- a base object at +0 whose destructor is out of line','local model -- a CCharString at +0'))
ed('00927be0',('struct SymPair;\n',B+'struct SymPair {\n    char pad[0xc];\n    CCharString m_0c;   // +0xc\n};\n'),('// engine dtor called on the member at +0xc   (retail 0x0099eae0)\nvoid __fastcall memb0c_dtor(void* self);\n','// ~CCharString on the member at +0xc         (retail 0x0099eae0)\n'),('    memb0c_dtor(base + 0xc);','    p->m_0c.~CCharString();'))
ed('00b59760',('struct Loc { int v; };\n',B),('virtual void GetSub(Loc *out); // slot 9 = 0x24','virtual CCharString GetSub(); // slot 9 = 0x24'),('extern "C" void FABLE_FASTCALL FableConsume_b59760(Loc *p);\n',''),('    Loc local;\n    GetSub(&local);\n    FableConsume_b59760(&local);\n','    GetSub();   // the returned string is destroyed at once\n'))
t=head('00cd4600'); t=cut(t,'class CCharString { public:','};\n\n'); t=cut(t,'// CCharString::~CCharString (retail 0x0099eae0). Modeled','CCharStringDtor(CCharString* self);\n\n')
t=re.sub(r'CCharStringDtor\(&self->(m\d)\);',r'self->\1.~CCharString();',t); t=rep(t,('// pair<CCharString, CSymbolMap::CSymbolInfo> layout',B+'\n// pair<CCharString, CSymbolMap::CSymbolInfo> layout')); put('00cd4600',t,'hand')
t=head('004404b0'); t=cut(t,'class CMacro { public:','stride matches +0x4 spacing)\n\n'); t=cut(t,'// Single element destructor at 0x0055b060','CMacro_dtor(CMacro* self);\n')
t=re.sub(r'CMacro_dtor\(&self->(m_\w)\);',r'self->\1.~CWideString();',t); t=re.sub(r'    CMacro (m_\w;)',r'    CWideString \1',t)
i=t.index('// A struct with four CMacro members'); j=t.index('struct Host {'); t=t[:i]+'// Four CWideString members: the element destructor retail calls is ~CWideString 0x0099B510.\n\n'+Wd+I+'\n'+t[j:]; t=t.replace('0x0055b060','0x0099b510').replace('0x55b060','0x99b510'); put('004404b0',t,'hand')
ed('004b7630',('class CLandscapeBackgroundPatch { public:\n',Wd+I+'class CLandscapeBackgroundPatch { public:\n'),('    void* vftable;','    CWideString m_string;'),('void __fastcall CLandscapeBackgroundPatch_dtor_0099b510(CLandscapeBackgroundPatch* self);\n',''),('    CLandscapeBackgroundPatch_dtor_0099b510(self);','    self->m_string.~CWideString();'))
print(done.keys())
