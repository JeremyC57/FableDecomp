import re,subprocess
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_2/'
b=open(R+'v/b1.cpp').read(); b=b[b.index('CWideString::CWideString() :'):]
i=b.index('void CWideString::UnassignString()'); b=b[:i]+b[b.index('CWideStringData* CWideString::AllocStringData('):]
b=b.replace('__forceinline void CWideString::SetString','FABLE_FORCEINLINE void CWideString::SetString').replace('CWideString::CWideString() : PStringData(0) { ++NoStrings; }','CWideString::CWideString() : PStringData(0)\n{\n    ++NoStrings;\n}').replace('CWideString::~CWideString() { UnassignString(); --NoStrings; }','CWideString::~CWideString()\n{\n    UnassignString();\n    --NoStrings;\n}')
b=b.replace('{\n    CWideString ret_str;\n    wchar_t* data','{   // `prev` is the start of the text not yet copied, `res` the next hit\n    CWideString ret_str;\n    wchar_t* data')
H='''// CWideString::CWideString() -- the empty wide string: no data, one more living string counted
// Leaf: ??0CWideString@@QAE@XZ
// Flags: /Gr
// Inline-budget: __forceinline on SetString(const wchar_t*, long) -- the constructor 0x0099B6B0, operator= 0x0099B800 and 0x0099B860, operator+= 0x0099B940 and 0x0099B9A0, operator+ 0x0099BFF0 and Replace 0x0099C1E0 expand it and call AllocStringData 0x0099B3C0 (0x0099B70B, 0x0099BA59). Plain C++ keeps the call of SetString. No /d2inlS or /d2inlT value nor a pair of both gives 0x0099B6B0: SetString is called, or UnassignString is, or AllocStringData is expanded too.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099AED0, 15 bytes. No callees.
// This is the file of lib_wide_string.cpp: 20 rows, the functions in the order of the source lines of FableWin.pdb. The other 19 rows include it.
//   0x01223DA0 and 0x0122A550, start and end of NullString (line 18)
//   0x0099AED0 constructor (lines 33-39)           0x0099B510 destructor (43-46)                  0x0099B6B0 constructor from a text (51-55)
//   0x0099B720 copy constructor (60-64)            0x0099C1E0 Replace (108-130)                   0x0099B7D0 0x0099B800 0x0099B860 operator= (134-158)
//   0x0099B8D0 0x0099B940 0x0099B9A0 operator+= (204-264)    0x0099B560 MakeOwnCopyOfData (517-529)    0x0099B4D0 UnassignString (556-578, body in fable_string.h)
//   0x0099B3C0 AllocStringData (598-615)           0x0099BE70 0x0099BF30 0x0099BFF0 0x0099C120 operator+ (819-866)
// /Gr: operator+=(wchar_t) calls std::uninitialized_fill_n 0x005123A0 with its arguments in ecx and edx; the library header names no calling convention for it.
// Layout: CWideString is one pointer to a CWideStringData, a basic_string<unsigned short> and the number of its owners at +0xC. NoStrings 0x013BCA20 counts the living strings.
'''
D='''#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_SETSTRING_DECL
#define FABLE_RETAIL_CWIDESTRING_ASSIGNCHAR
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#define FABLE_RETAIL_CWIDESTRING_FILL_PASS32
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990, a row of its own

'''
host='0099aed0'; open(R+'e/%s.cpp'%host,'w').write(H+D+'CWideString CWideString::NullString(L"");      // line 18, 0x013BCA24; the compiler writes 0x01223DA0 and 0x0122A550 for it\n\n'+b)
ls=subprocess.run(['git','ls-files','rebuild/src/compiled/00/99'],cwd=W,capture_output=True,text=True).stdout.split()
inc=[f for f in ls if f.endswith('_%s.cpp'%host)][0].replace('rebuild/','../')
T={
'01223da0':('dynamic initializer for CWideString::NullString -- make the empty string and register its destructor for the end of the program','_$E1',27,'18','CWideString(const wchar_t*) 0x0099B6B0, atexit 0x004012BC','The compiler writes the function for the definition of NullString 0x013BCA24.'),
'0122a550':('dynamic atexit destructor for CWideString::NullString -- the text is given up and one string less is counted','_$E2',78,'18','free 0x00BFEA14, operator delete 0x00BFE9BC','The compiler writes the function for the definition of NullString 0x013BCA24. The destructor 0x0099B510 is expanded.'),
'0099b3c0':('CWideString::AllocStringData(const wchar_t* text, long length) -- a new text block with one owner; length -1 means up to the zero','?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z',121,'598-615','operator new 0x00BFEA1A, basic_string::_M_range_initialize 0x0099C670','The PDBs have a second AllocStringData, for a length alone (584-594), 0x0099B380 in Fable.exe.'),
'0099b4d0':('CWideString::UnassignString() -- give up the text; the last owner deletes the block','?UnassignString@CWideString@@IAEXXZ',62,'556-578','free 0x00BFEA14, operator delete 0x00BFE9BC','The body stands in fable_string.h, because files of the string classes expand it; this is a pick-any copy.'),
'0099b510':('CWideString::~CWideString() -- give up the text and count one string less','??1CWideString@@QAE@XZ',68,'43-46','free 0x00BFEA14, operator delete 0x00BFE9BC',''),
'0099b560':('CWideString::MakeOwnCopyOfData() -- copy the text when other strings share it','?MakeOwnCopyOfData@CWideString@@IAEXXZ',128,'517-529','operator new 0x00BFEA1A, basic_string::_M_range_initialize 0x0099C670, UnassignString 0x0099B4D0','AllocStringData is expanded.'),
'0099b6b0':('CWideString::CWideString(const wchar_t* text) -- a string with a copy of the text; no data for a null or empty text','??0CWideString@@QAE@PBG@Z',104,'51-55','AllocStringData 0x0099B3C0, free 0x00BFEA14, operator delete 0x00BFE9BC','SetString is expanded.'),
'0099b720':('CWideString::CWideString(const CWideString& other) -- a string that shares the text of the other','??0CWideString@@QAE@ABV0@@Z',66,'60-64','UnassignString 0x0099B4D0','SetString(const CWideString&) is expanded.'),
'0099b7d0':('CWideString::operator=(const CWideString& other) -- share the text of the other string','??4CWideString@@QAEABV0@ABV0@@Z',47,'134-138','UnassignString 0x0099B4D0','SetString(const CWideString&) is expanded.'),
'0099b800':('CWideString::operator=(const wchar_t* text) -- take a copy of the text; no data for a null or empty text','??4CWideString@@QAEABV0@PBG@Z',92,'142-146','AllocStringData 0x0099B3C0, free 0x00BFEA14, operator delete 0x00BFE9BC','SetString is expanded.'),
'0099b860':('CWideString::operator=(wchar_t c) -- become the text of this one character; no data for 0','??4CWideString@@QAEABV0@G@Z',107,'150-158','AllocStringData 0x0099B3C0, free 0x00BFEA14, operator delete 0x00BFE9BC','SetString is expanded.'),
'0099b8d0':('CWideString::operator+=(const CWideString& other) -- append the text of the other string, or share it when this one is empty','??YCWideString@@QAEABV0@ABV0@@Z',104,'204-224','MakeOwnCopyOfData 0x0099B560, basic_string::_M_append 0x0099C7E0',''),
'0099b940':('CWideString::operator+=(const wchar_t* text) -- append the text','??YCWideString@@QAEABV0@PBG@Z',95,'228-244','MakeOwnCopyOfData 0x0099B560, basic_string::_M_append 0x0099C7E0, AllocStringData 0x0099B3C0',''),
'0099b9a0':('CWideString::operator+=(wchar_t c) -- append one character','??YCWideString@@QAEABV0@G@Z',203,'248-264','MakeOwnCopyOfData 0x0099B560, basic_string::reserve 0x0099C990, std::uninitialized_fill_n 0x005123A0, _M_throw_length_error 0x0099C550, AllocStringData 0x0099B3C0',''),
'0099be70':('operator+(const CWideString& left, const CWideString& right) -- a new string with both texts','??H@YI?AVCWideString@@ABV0@0@Z',177,'819-826','operator+= 0x0099B8D0, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC','The constructors and the destructor are expanded.'),
'0099bf30':('operator+(const CWideString& left, const wchar_t* right) -- a new string with both texts','??H@YI?AVCWideString@@ABV0@PBG@Z',177,'830-836','operator+= 0x0099B940, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC','The constructors and the destructor are expanded.'),
'0099bff0':('operator+(const wchar_t* left, const CWideString& right) -- a new string with both texts','??H@YI?AVCWideString@@PBGABV0@@Z',134,'840-846','CWideString(const wchar_t*) 0x0099B6B0, operator+= 0x0099B8D0, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC','The copy constructor and the destructor are expanded.'),
'0099c120':('operator+(const CWideString& left, wchar_t right) -- a new string with the text and the character','??H@YI?AVCWideString@@ABV0@G@Z',177,'860-866','operator+= 0x0099B9A0, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC','The constructors and the destructor are expanded.'),
'0099c1e0':('CWideString::Replace(const CWideString& What, const CWideString& With) -- every place that has the text of What gets the text of With','?Replace@CWideString@@QAEXABV1@0@Z',609,'108-130','wcsstr 0x00BFED94, wcslen 0x00BFEB2E, CWideString(const wchar_t*) 0x0099B6B0, operator+= 0x0099B8D0, MakeOwnCopyOfData 0x0099B560, basic_string::_M_append 0x0099C7E0, AllocStringData 0x0099B3C0, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC',''),
}
for a,(d,n,sz,ln,cal,x) in T.items():
    open(R+'e/%s.cpp'%a,'w').write('// %s\n// Leaf: %s\n// Flags: /Gr\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp %s.\n// Callees: %s.\n%s// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.\n#include "%s"\n'%(d,n,a.upper(),sz,ln,cal,('// %s\n'%x if x else ''),inc))
A=sorted([host]+list(T)); open(R+'in.txt','w').write('\n'.join(A)+'\n'); open(R+'all.txt','w').write('\n'.join(A)+'\n'); print(len(A),inc)
