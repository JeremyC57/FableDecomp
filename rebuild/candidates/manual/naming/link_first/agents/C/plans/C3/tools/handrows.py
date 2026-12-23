"""handrows.py: written edits per row, for the overlay tmp/hov: (old, new) pairs, each old once in the text; `wants` = entries (their used spelling must become the standing name)."""
D2='#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY'
def first_define(name): return ('@FIRST@','#define %s\n'%name)
R={}
for a in ('00402510','00409730','004473a0','004fbde0','006f92a0'): R[a]=([('@LINE@'+D2,'')],(119,))
R['00bb5040']=([first_define('FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR')],(125,))
R['00b9a4a0']=([first_define('FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS')],(126,127))
R['00bade40']=([first_define('FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS')],(126,))
R['00bc6930']=([first_define('FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS')],(126,))
R['00bca6b0']=([first_define('FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS'),first_define('FABLE_RETAIL_CENGINESUBPRIMITIVESPRITETRAIL_IMPLICIT_DTOR')],(126,128))
R['00b103f0']=([first_define('FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR'),first_define('FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR')],(129,))
R['00b4ac10']=([],(124,))
R['00ab6e40']=([],(334,))
R['009ce5e0']=([first_define('FABLE_RETAIL_CBANKFILE_CRUNTIMEDATA_CTOR')],(507,521,527))
def apply(a,t):
    import re
    for o,n in R[a][0]:
        if o=='@FIRST@':
            m=re.search(r'^[ \t]*#',t,re.M); t=t[:m.start()]+n+t[m.start():]
        elif o=='@READER@':   # the row's own reader struct goes: the header's CDataInputStream has the same inline readers
            m=re.search(r'^struct CDataInputStreamReader\s*:\s*CDataInputStream\s*\{.*?^\};[^\n]*\n',t,re.M|re.S); t=t[:m.start()]+t[m.end():]; t=re.sub(r'^#define FABLE_CDATAINPUTSTREAM_FRIEND[^\n]*\n','',t,flags=re.M); t=re.sub(r'ReadValue\(\((\w[\w ]*)\*\)0\)',r'ReadType<\1>()',t)
        elif o=='@WS307@':   # local stand-in of the string (copy constructor 0x0099EC30) -> the shared header's CCharString
            m=re.search(r'^namespace N_0099ec30 \{.*?^\}; \} using N_0099ec30::CWideString;\n',t,re.M|re.S); t=t[:m.start()]+'#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'+t[m.end():]; t=re.sub(r'\bCWideString\b','CCharString',t)
            t=t.replace('typedef unsigned int size_t_;\ninline void* operator new(size_t_, void* p) { return p; }\n','#include <new>\n')
        elif o=='@BODY@':
            L=t.split('\n'); i=0
            while i<len(L) and (not L[i].strip() or L[i].lstrip().startswith('//')): i+=1
            t='\n'.join(L[:i])+'\n'+n
        elif o.startswith('@LINE@'):
            t,k=re.subn(r'^%s\b[^\n]*\n'%re.escape(o[6:]),'',t,flags=re.M); assert k==1,(a,o,k)
        else:
            assert t.count(o)==1,(a,o[:60],t.count(o)); t=t.replace(o,n)
    if a=='00995770': t=re.sub(r'= ReadValue\(','= self->ReadValue(',t)
    return t
def body(new):
    """the row's code (everything behind the leading comment block) is replaced"""
    return ('@BODY@',new)
def swap8(a,b): return [('typedef std::pair<unsigned long, %s> SEntry8;'%a,'typedef std::pair<unsigned long, %s> SEntry8;'%b),('SEntry8, CKeyPairCompareLess<unsigned long, %s> >('%a,'SEntry8, CKeyPairCompareLess<unsigned long, %s> >('%b),('SEntry8 __val, CKeyPairCompareLess<unsigned long, %s> __comp);'%a,'SEntry8 __val, CKeyPairCompareLess<unsigned long, %s> __comp);'%b)]
R['009b46b0']=(swap8('long','unsigned long'),(372,)); R['009b5920']=(swap8('unsigned long','long'),(380,))
TF='''enum EThreadedFilePriority;
class CThreadedFileManager { public: %s };
class CThreadedFile { public: %s
private:
    static CThreadedFileManager Manager;    // 0x013BC870 (Ego_d.pdb ?Manager@CThreadedFile@@0VCThreadedFileManager@@A)
};
%s
'''
R['0098f0e0']=([body(TF%('void SetObjectPriority(unsigned long uid, EThreadedFilePriority priority);','void SetObjectPriority(unsigned long uid, EThreadedFilePriority priority);','void CThreadedFile::SetObjectPriority(unsigned long uid, EThreadedFilePriority priority)\n{\n    Manager.SetObjectPriority(uid, priority);\n}'))],(48,49),'own')
R['0098f370']=([body(TF%('void WaitForObjectToFinish(unsigned long uid);','void WaitForObjectToFinish(unsigned long uid);','void CThreadedFile::WaitForObjectToFinish(unsigned long uid)\n{\n    Manager.WaitForObjectToFinish(uid);\n}'))],(50,51),'own')
R['009a0ea0']=([first_define('FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR'),('float __fastcall CStreamingFontBank_GetFontMaxHeight(CStreamingFontBank* bank)','float CStreamingFontBank::GetFontMaxHeight() const'),('bank->m_maxHeight','FontHeight'),('@FIRST@','#define FABLE_RETAIL_CFONTBANK\n#define FABLE_RETAIL_CFONTBANK_BASE\n#define FABLE_RETAIL_CSTREAMINGFONTBANK\n')],(332,),'own')
R['009baa10']=([('    void Init(CCharString *name, CDefinitionManager *defMgr);','    void Init(CCharString& name, const CDefinitionManager* defMgr);'),('    CDefinitionManager *defMgr;   // +0x00','    const CDefinitionManager *defMgr;   // +0x00'),('void CPersistContext::Init(CCharString *name, CDefinitionManager *defMgr)','void CPersistContext::Init(CCharString& name, const CDefinitionManager* defMgr)'),('self->name = name;','self->name = &name;')],(419,),'own')
RD_='@READER@'
R['00994c80']=([first_define('FABLE_RETAIL_CDATAINPUTSTREAM'),(RD_,''),('CDataInputStreamReader::','CDataInputStream::')],(66,),'own')
R['009950f0']=([first_define('FABLE_RETAIL_CDATAINPUTSTREAM'),(RD_,''),('CDataInputStreamReader::','CDataInputStream::')],(70,),'own')
R['00995770']=([first_define('FABLE_RETAIL_CDATAINPUTSTREAM'),first_define('FABLE_RETAIL_CDATAINPUTSTREAM_READDATEANDTIME'),(RD_,''),('CDataInputStreamReader::','CDataInputStream::')],(73,),'own')
R['009b1b00']=(swap8('long','unsigned long'),(372,)); R['009b1aa0']=([('typedef std::pair<unsigned long,unsigned long> Element;','typedef std::pair<unsigned long,long> Element;'),('typedef CKeyPairCompareLess<unsigned long,unsigned long> Compare;','typedef CKeyPairCompareLess<unsigned long,long> Compare;')],(380,))
R['00996970']=([body('''class CDataOutputStream;
class CDataInputStream { public:
    void CopyTo(CDataOutputStream& out, unsigned long length);      // 0x009964E0
};
class CDataOutputStream { public:
    void CopyFrom(CDataInputStream& in, unsigned long length);
};
void CDataOutputStream::CopyFrom(CDataInputStream& in, unsigned long length)
{
    in.CopyTo(*this, length);
}
''')],(77,78),'own')
R['009cbf60']=([body('''class CDataStream { public:
    virtual ~CDataStream();
    virtual void SetPosition(unsigned long position);
};
''')],(492,),'own'); del R['009cbf60']
for a in ('004b82d0','006f0560','0086aaf0','00a6ed60'): R[a]=([('@WS307@','')],(307,))
for a in ('00712000','007e7280'): R[a]=([('inline CTCScriptedControl::CActionBase::~CActionBase() { }\n','')],(120,),'own')   # companion of the header edit: the row defined the declaration that goes

# ~_List_base (lower address) / ~list (higher address) pairs of one unit (EXTRA_RULES LF21, corrected 2026-12-23): explicit instantiation over the shared header, the landed 0x004B8940 / 0x004B96F0 form
_LB='#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n'
_CP='#include "engine/CCountedPointer.h"\n'
for lo,hi,pre,t,i in (('009ab750','009ac2b0','namespace NBankFileManager { class CRetailBank; }\n'+_CP,'CCountedPointer<NBankFileManager::CRetailBank>',350),
 ('009be150','009be190','struct CSubTitle;\n','CSubTitle',425),
 ('009c6ec0','009c7020','#include "engine/CFileInstaller.h"\n','CCountedPointer<const CFileInstaller::CFileInfo>',451),
 ('009c7580','009c7760','#include "engine/CFileInstaller.h"\n','CFileInstaller::CActiveFile',458),
 ('009d7fa0','009d80e0','class CBankFileAsyncData;\n'+_CP,'CCountedPointer<CBankFileAsyncData>',559)):
    for a,c,i2 in ((lo,'_List_base',i),(hi,'list',i+1)): R[a]=([body(_LB+pre+'#include "stlport/fable_containers.h"\ntemplate std::%s<%s, std::allocator<%s > >::~%s();\n'%(c,t,t,c))],(i2,),'own')
