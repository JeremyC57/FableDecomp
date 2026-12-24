import os,glob,re
os.chdir(os.environ['W'])
def P(a):
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(f)==1,(a,f); return f[0]
S='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'; N='#include <new>\n'
def w(a,t): open(P(a),'w').write(t)
def rd(a): return open(P(a)).read().replace('\r\n','\n')
def sub(a,*prs):
    t=rd(a)
    for o,n in prs: assert t.count(o)==1,(a,o,t.count(o)); t=t.replace(o,n)
    w(a,t)
CC='// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30. The key is a CCharString: CWideString is copied by 0x0099B720.\n'
w('00518b60','''// Placement copy of a std::pair<const CCharString, std::vector<long> >: the key's copy constructor, then the vector's
// Retail: Fable.exe @ 0x00518B60, __fastcall (destination in ecx, source in edx), null test on the destination.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30; std::vector<long>'s @ 0x00514160.
'''+S+N+'''#include "stlport/fable_containers.h"
template<> std::vector<long>::vector(const std::vector<long>&);   // 0x00514160, out of line in retail

struct PairT {
    CCharString       first;   // +0
    std::vector<long> second;  // +4
};

void __fastcall Cons_val_pair(PairT* self, PairT* src)
{
    new (self) PairT(*src);
}
''')
w('0047b630','''// std::__uninitialized_fill_n(CHeroLogBook::CQuestObjectiveDesc* first, unsigned int n, const CHeroLogBook::CQuestObjectiveDesc& x, const __false_type&)
//   -- copy-construct n quest objectives (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_fill_n@PAVCQuestObjectiveDesc@CHeroLogBook@@IV12@@std@@YIPAVCQuestObjectiveDesc@CHeroLogBook@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x0047B630, 56 bytes, __fastcall, `ret 8`.
// Name: its only caller, vector<CQuestObjectiveDesc>::_M_insert_overflow 0x0047C030 (landed; call at 0x0047C0D8), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (TextDescription +0x04).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroLogBook.h"

template CHeroLogBook::CQuestObjectiveDesc* __fastcall std::__uninitialized_fill_n(CHeroLogBook::CQuestObjectiveDesc*, unsigned int,
    const CHeroLogBook::CQuestObjectiveDesc&, const std::__false_type&);
''')
w('008cfe00','''// CGameScriptThing::GetDataString() const -- a copy of DataString (+0x24)
// Leaf: ?GetDataString@CGameScriptThing@@UBE?AVCCharString@@XZ
// Retail: Fable.exe @ 0x008CFE00, 22 bytes, `ret 4` (hidden return buffer). Slot 3 of the class table 0x012852CC (RTTI .?AVCGameScriptThing@@).
// Name: Ego_r.pdb 0x00906E30 + FableWin.pdb 0x02AFEDD0. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameScriptThing.h"

CCharString CGameScriptThing::GetDataString() const
{
    return DataString;
}
''')
for a,st,fn,par in (('00511f10','Pair','_Cons_val','Pair* dest, Pair* src'),('00a2a330','PairKV','_Cons_val','PairKV* dest, PairKV* src'),('00a537d0','PairKF','Cons_val','PairKF* dest, PairKF* src'),('006fb1a0','PairWF','_Cons_val','PairWF* dest, void* src')):
    w(a,'''// Placement copy of a std::pair<const CCharString, float>: the key's copy constructor, then the float
// Retail: Fable.exe @ 0x%s, 25 bytes, __fastcall (destination in ecx, source in edx), null test on the destination.
'''%a.upper()+CC+S+N+'''struct %s {
    CCharString first;                   // +0
    float       second;                  // +4
};

void __fastcall %s(%s)
{
    new (dest) %s(*%s);
}
'''%(st,fn,par,st,'static_cast<const PairWF*>(src)' if a=='006fb1a0' else 'src'))
sub('005e0f40',('''// CCharString copy-ctor: this in ecx, const CCharString& src pushed (thiscall, callee-cleans).
// Modeled as a member so VC7.1 emits a real thiscall (this in ecx, one stack arg, no edx).
class CCharString { public:
    char* buf;
    void CopyCtor(const CCharString& src); // extern; body elsewhere
};
''','// The key is copied by CCharString::CCharString(const CCharString&) @ 0x0099EC30.\n#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include <new>\n'),
 ('''    RefCounted*      second; // +4
};''','''    RefCounted*      second; // +4
    Pair(const Pair& src) : first(src.first), second(src.second) { if (second) second->refcount++; }
};'''),('''    if (self)
    {
        self->first.CopyCtor(src->first);
        RefCounted* rc = src->second;
        self->second = rc;
        if (rc)
            rc->refcount++;
    }
''','    new (self) Pair(*src);\n'))
w('006951a0','''// std::pair<const long, CCharString>::pair(const std::pair<long, CCharString>&) -- STLport's converting copy (stl/_pair.h): the number, then the string
// Leaf: ??$?0JVCCharString@@@?$pair@$$CBJVCCharString@@@std@@QAE@ABU?$pair@JVCCharString@@@1@@Z
// Retail: Fable.exe @ 0x006951A0, 29 bytes, `ret 4`.
// Name: its only caller, CCreatureActionBase::UpdateActionAnimation 0x00694890 (landed; call at 0x00694AB1), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

template std::pair<const long, CCharString>::pair(const std::pair<long, CCharString>&);
''')
w('007ac8f0','''// std::__uninitialized_copy(const CCharString* first, const CCharString* last, CCharString* result, const __false_type&) -- copy-construct a range of strings
//   (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_copy@PBVCCharString@@PAV1@@std@@YIPAVCCharString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x007AC8F0, 46 bytes, __fastcall, `ret 8`.
// Name: best evidence, not proven (nothing in the image refers to it): the library function by its shape, the element by its copy constructor
//   0x0099EC30 = CCharString. Its twin 0x0044B120 holds the instantiation with a non-const source, so this one has the const source of a vector copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"

template CCharString* __fastcall std::__uninitialized_copy(const CCharString*, const CCharString*, CCharString*, const std::__false_type&);
''')
sub('00aa7c70',('struct CRetailString : CCharString { CRetailString(const CCharString& s); }; // native copy0x0099EC30\n',''),('CRetailString comment(','CCharString comment('))
sub('0099ac90',('''struct CStringFileArgument : CCharString {
    CStringFileArgument(const char* text, long length) : CCharString(text, length) { }
    CStringFileArgument(const CStringFileArgument&);   // 0x0099EC30 native copy
};
''',''),('CBBBFileException(CStringFileArgument text,','CBBBFileException(CCharString text,'))
t=rd('0099ac90').replace('CStringFileArgument message(','CCharString message('); assert 'CStringFileArg' not in t; w('0099ac90',t)
sub('00cbc940',('#include "fable_compiler.h"\n','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include "fable_compiler.h"\n'),('struct CCharString {void*p;CCharString();CCharString(const char*);CCharString(const CCharString&);~CCharString();}; ',''))
w('006e68a0','''// std::__uninitialized_copy(const CScriptConversation::CConversationLine* first, const CConversationLine* last, CConversationLine* result, const __false_type&)
//   -- copy-construct a range of conversation lines (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_copy@PBVCConversationLine@CScriptConversation@@PAV12@@std@@YIPAVCConversationLine@CScriptConversation@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x006E68A0, 66 bytes, __fastcall, `ret 8`.
// Name: its caller, the copy constructor of vector<CConversationLine> 0x006E6A30 (landed), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (LineToSay +0x08).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptConversation.h"

template CScriptConversation::CConversationLine* __fastcall std::__uninitialized_copy(const CScriptConversation::CConversationLine*,
    const CScriptConversation::CConversationLine*, CScriptConversation::CConversationLine*, const std::__false_type&);
''')
w('009cb910',"""// CBankCreatorException::CBankCreatorException(const CCharString& error_text) -- an exception with an error text and no entry symbol
// Leaf: ??0CBankCreatorException@@QAE@ABVCCharString@@@Z
// Retail: Fable.exe @ 0x009CB910, 27 bytes, `ret 4`: the default constructor on EntrySymbol +0, the copy constructor on ErrorText +4.
// Name: FableWin.pdb 0x02F72920; both PDBs give the class (8 bytes: EntrySymbol, ErrorText) and this constructor. It stands between the
//   two-string constructor 0x009CB8F0 and GetText 0x009CB930, both landed. The earlier label AddCombinationBlend was wrong.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKCREATOREXCEPTION_TEXT_CTOR
#include "engine/CBankCreatorException.h"

CBankCreatorException::CBankCreatorException(const CCharString& error_text) : ErrorText(error_text)
{
}
""")

p='rebuild/include/engine/CBankCreatorException.h'; b=open(p,'rb').read(); crlf=b'\r\n' in b; t=b.decode().replace('\r\n','\n')
o='    CBankCreatorException(const CBankCreatorException& other);\n'; assert t.count(o)==1
t=t.replace(o,"""#ifdef FABLE_RETAIL_CBANKCREATOREXCEPTION_TEXT_CTOR
    // Opt-in (row 0x009CB910): FableWin.pdb ??0CBankCreatorException@@QAE@ABVCCharString@@@Z, the error text alone. Declaration only.
    CBankCreatorException(const CCharString& error_text);
#endif
"""+o)
open(p,'wb').write((t.replace('\n','\r\n') if crlf else t).encode())
