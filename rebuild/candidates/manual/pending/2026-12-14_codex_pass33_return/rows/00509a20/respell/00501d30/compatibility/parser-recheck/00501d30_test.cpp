#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include <string.h>
#include "fable_string.h"
#include "engine/CGenericException.h"
#include "engine/CWorldMap.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CStringParser.h"
#include "engine/NProgressDisplay.h"
namespace NResourceDirectoryNames { CWideString FABLE_FASTCALL GetLevelDir(); }

#include "engine/CFileInformation.h"
static unsigned closed, reads, progress, dirs, count, pos;
static char bytes[128];
static const char* items[40];
static int wideCount;
static char names[16][96];
static unsigned long arena[8000];
static unsigned used;
static void* space(unsigned n) {
    void* p=arena+used;
    used+=(n+3)/4;
    assert(used<8000);
    memset(p,0,n);
    return p;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CAFile::~CAFile() {}
inline bool CAFile::IsIOFinished() const{return true;}
inline long CAFile::GetAlignment() const{return 1;}
inline CFileInformation CAFile::GetFileInformation(){abort();}
inline CWideString::CWideString():PStringData(0){}
inline CWideString::CWideString(const CWideString& text):PStringData(text.PStringData){}
inline CWideString::~CWideString(){}
inline const CWideString& CWideString::operator=(const CWideString& rhs){PStringData=rhs.PStringData;return *this;}

inline CDiskFileWin32::CDiskFileWin32(const CWideString&,FileAccessType a,unsigned long f)
    :AccessType(a), Position(0), Length(strlen(bytes)), Opened(true) { assert(f==2 && a==FILE_ACCESS_READ); }
inline void CDiskFileWin32::Read(void* dest,long len,CASuspendableProcess* p)
{
    assert(!p && len==Length);
    memcpy(dest,bytes,len);
    ++reads;
}
inline void CDiskFileWin32::Close() { ++closed; }
inline void CDiskFileWin32::Open(const CWideString&, FileAccessType,unsigned long){abort();}
inline void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CDiskFileWin32::SetPosition(long){abort();}
inline void CDiskFileWin32::MovePosition(long){abort();}
inline long CDiskFileWin32::GetPosition()const{return Position;}
inline void CDiskFileWin32::SetLength(long){abort();}
inline bool CDiskFileWin32::IsOpen()const{return Opened;}
inline CWideString CDiskFileWin32::GetPathname()const{abort();}
inline CFileInformation CDiskFileWin32::GetFileInformation(){abort();}

inline CAFile* CDiskFileWin32::Clone()const { abort(); return 0; }
const char CCharString::NullChar=0;
inline CCharString::CCharString() { PStringData=0; }
inline CCharString::CCharString(const char* str,long n)
{
    if (n<0) n=strlen(str);
    char* copy=static_cast<char*>(space(n+1));
    memcpy(copy,str,n);
    PStringData=static_cast<CCharStringData*>(space(sizeof(CCharStringData)));
    memcpy(PStringData,&copy,4);
    memcpy(reinterpret_cast<char*>(PStringData)+4,&n,4);
}
inline CCharString::~CCharString() {}
inline const CCharString& CCharString::operator=(const CCharString& rhs) { PStringData=rhs.PStringData; return *this; }
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b)
{
    char path[128];
    strcpy(path,a.GetAsCharArray());
    strcat(path,b.GetAsCharArray());
    return CCharString(path,-1);
}
inline CWideString FABLE_FASTCALL NResourceDirectoryNames::GetLevelDir() { ++dirs; return CWideString(); }
inline CCharString CWideString::ToCharString() const { return CCharString("Levels/",-1); }
inline CWideString CCharString::ToWideString() const
{
    CWideString wide;
    assert(wideCount<16);
    char* value=names[wideCount++];
    strcpy(value,GetAsCharArray());
    memcpy(&wide,&value,4);
    return wide;
}
static const char* name(const CWideString& w)
{
    const char* text=0;
    memcpy(&text,&w,4);
    return text?text:"";
}
inline void FABLE_FASTCALL NProgressDisplay::DisplayProgress(const CCharString& msg,float f,bool a,bool b)
{
    assert(!strcmp(msg.GetAsCharArray(),"Getting level files from world map") && f==-1 && !a && !b);
    ++progress;
}
inline void CStringParser::Init(const char* data,void (__fastcall* cb)(const CCharString&),const CCharString& filename,long offset)
{
    assert(!strcmp(data,bytes) && !cb && !*filename.GetAsCharArray() && !offset);
    pos=0;
}
inline bool CStringParser::NextItemExists() { return pos<count; }
inline EParsedItemType CStringParser::PeekNextItemType()
{
    assert(pos<count);
    return *items[pos]=='#'?PARSED_ITEM_INTEGER:PARSED_ITEM_STRING;
}
inline bool CStringParser::ReadNextItem(CParsedItem&) { assert(*items[pos++]=='#'); return true; }
inline long CStringParser::ReadAsInteger() { assert(pos<count); return atol(items[pos++]); }
inline CCharString CStringParser::ReadAsString() { assert(pos<count); return CCharString(items[pos++],-1); }
inline CCharString CStringParser::ReadAsSymbol() { return ReadAsString(); }
inline CCharString CStringParser::ReadAsStringUntilString(const CCharString& delimiter)
{
    assert(!strcmp(delimiter.GetAsCharArray(),"\""));
    return ReadAsString();
}
namespace std {
template<> inline void vector<CWideString>::resize(size_type size) {
    assert(size>this->size());
    while (this->size()<size) push_back(CWideString());
}
}
struct Access : CWorldMap { using CWorldMap::GetLevelFilesFromWorldFile; };
static unsigned long unusedMap[128];
static void add(const char* s) { assert(count<40);items[count++]=s; }
static void run(unsigned mask,bool malformed)
{
    used=closed=reads=progress=dirs=pos=count=wideCount=0;
    memset(bytes,'x',mask%127);
    bytes[mask%127]=0;
    const unsigned i=mask%6;
    const unsigned j=mask/6%6;
    char first[4],second[4];
    sprintf(first,"%u",i);
    sprintf(second,"%u",j);
    if(mask&1) add("#");
    if(mask&2) add("Ignored");
    if(mask&4) add("EndMap");
    if(mask&8) {add("LoadedOnPlayerProximity");add(mask&16?"true":"FALSE");}
    add("NewMap"); add(first);
    add("LevelName"); add(malformed?"=":"\""); add("Oak"); add("EndMap");
    add("NewMap"); add(second);
    add("LevelName"); add("\""); add("Vale"); add("EndMap");
    std::vector<CWideString> files;
    if (mask&32) files.resize(8);
    CWideString world;
    bool caught=false;
    try { reinterpret_cast<Access*>(unusedMap)->GetLevelFilesFromWorldFile(world,files); }
    catch(const CGenericException&) { caught=true; }
    assert(caught==malformed && reads==1);
    if(malformed) {assert(progress==1 && dirs==0);return;}
    assert(closed==1 && progress==2 && dirs==2 && pos==count);
    const unsigned maxIndex=i>j?i:j;
    assert(files.size()==((mask&32)?8u:maxIndex?maxIndex+1:0));
    for(unsigned k=0;k<files.size();++k)
        assert(!strcmp(name(files[k]),k && k==j?"Levels/Vale":k && k==i?"Levels/Oak":""));
}
inline CStringParser::CStringParser(const char* s,void (__fastcall* cb)(const CCharString&),const CCharString& file,long line)
{
    Init(s,cb,file,line);
}
static void fixtureCheck()
{
    CWideString path;
    CDiskFileWin32 file(path,FILE_ACCESS_READ,2);
    assert(file.IsOpen() && file.GetLength()==0);
    char c=0;
    file.Read(&c,0,0);
    CParsedItem skipped;
    CStringParser parser(bytes);
    add("#");
    add("3");
    add("\"");
    add("Tree");
    assert(parser.NextItemExists() && parser.PeekNextItemType()==PARSED_ITEM_INTEGER);
    assert(parser.ReadNextItem(skipped) && parser.ReadAsInteger()==3);
    CCharString symbol=parser.ReadAsSymbol();
    CCharString level;
    level=NResourceDirectoryNames::GetLevelDir().ToCharString()+parser.ReadAsStringUntilString(symbol);
    path=level.ToWideString();
    assert(!strcmp(name(path),"Levels/Tree"));
    NProgressDisplay::DisplayProgress("Getting level files from world map",-1.0f,false,false);
    assert(progress==1 && dirs==1 && !parser.NextItemExists());
}
int main()
{
    fixtureCheck();
    for(unsigned i=0;i<1152;++i)run(i,false);
    run(63,true);
    puts("00501d30_TEST PASS 1152 map updates and malformed quotation");
    return 0;
}
