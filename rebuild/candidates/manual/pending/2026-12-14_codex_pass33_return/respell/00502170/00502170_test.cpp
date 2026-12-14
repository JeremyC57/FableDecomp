#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern "C" void* __cdecl malloc(unsigned int size);     // 0x00BFEA0E
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
extern "C" void* __cdecl memset(void* dest, int value, unsigned int bytes);
extern "C" int __cdecl strcmp(const char* a, const char* b);
extern "C" int __cdecl _stricmp(const char* a, const char* b);   // 0x00BFEBA8
#pragma intrinsic(memset, strcmp)

namespace std {
template <class _Tp> class allocator {
public:
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
};
template <class _Tp, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _STLP_alloc_proxy(const _Alloc& __a, _Tp __p) : _Alloc(__a), _M_data(__p) { }
    _Tp _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base(unsigned int __n, const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0)
    {
        _M_start = _M_end_of_storage.allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + __n;
    }
    _Tp* _M_start;                                        // +0x00
    _Tp* _M_finish;                                       // +0x04
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;    // +0x08
};
inline char* uninitialized_fill_n(char* __first, unsigned int __n, const char& __val)
{
    memset(__first, __val, __n);
    return __first + __n;
}
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    explicit vector(unsigned int __n) : _Vector_base<_Tp, _Alloc>(__n, _Alloc())
    {
        this->_M_finish = uninitialized_fill_n(this->_M_start, __n, _Tp());
    }

    typedef unsigned int size_type;
    ~vector() { if(this->_M_start) free(this->_M_start); }
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    _Tp* begin() { return this->_M_start; }
    _Tp& operator[](size_type n) { return *(begin() + n); }
    void resize(size_type n);
};
template <class _Tp, class _Alloc> class _List_base {
public:
    void* _M_node;
    ~_List_base();
};
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp,_Alloc> {};

} // namespace std

class CCharString;
class CWideString { public:
    void* PStringData;
    CWideString();
    CWideString(const CWideString&);
    ~CWideString();                                     // 0x0099B510
    const CWideString& operator=(const CWideString& other);   // 0x0099B7D0
    CCharString ToCharString() const;                   // 0x0099B2C0
};
class CCharString;
template<class T> class CBasicString {
protected:
    T* PData;
    unsigned long StringLength;
    unsigned long DataLength : 31;
    bool UseFastExtend : 1;
    static long __fastcall Compare(const T* a, const T* b);   // 0x00411570
public:
    const T* PeekData() const { return PData; }
    bool operator==(const T* text) const;               // 0x004115A0
};
// Row-local template bodies (the landed 0x00837E40 precedent): with them in the TU VC7.1 knows the out-of-line compare
// leaves the token alone and keeps its PStringData in esi across the compare chain.
template<class T> inline long __fastcall CBasicString<T>::Compare(const T* a, const T* b)
{
    while (*a || *b) {
        if (*a < *b) return -1;
        if (*a > *b) return 1;
        ++a; ++b;
    }
    return 0;
}
template<class T> inline bool CBasicString<T>::operator==(const T* text) const
{ return Compare(PData, text) == 0; }
class CCharStringData { public:
    CBasicString<char> Data;
    long NoRefs;
};
class CCharString { public:
    CCharStringData* PStringData;
    CCharString();                                      // 0x0099E4B0
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    CWideString ToWideString() const;                   // 0x0099E480
    const char* GetAsCharArray() const { return PStringData == 0 ? &NullChar : PStringData->Data.PeekData(); }
protected:static const char NullChar;public:                         // 0x0129AAF4
    bool operator==(const char* text) const { if (!PStringData) { if (strcmp(text, "") == 0) return true; return false; } return PStringData->Data == text; }
    bool EqualsCaseInsensitive(const CCharString& other) const { return _stricmp(GetAsCharArray(), other.GetAsCharArray()) == 0; }
};
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

namespace NResourceDirectoryNames { CWideString __fastcall GetLevelDir(); }   // 0x0041A060
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float fraction, bool a, bool b); }   // 0x009E9F40

#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS   // CExceptionBase(const char*), both PDBs (engine/CExceptionBase.h opt-in)
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR     // ??0CGenericException@@QAE@PBD@Z, text handed to the base (opt-in)
#include "engine/CGenericException.h"

class CBaseClass {
public:
    CBaseClass();                                       // 0x0099A2D0
    virtual ~CBaseClass();                              // 0x0099A2E0
};
class CBaseClassNonCopyable : public CBaseClass {
protected:
    CBaseClassNonCopyable();
    virtual ~CBaseClassNonCopyable();                   // 0x0099A300
};
enum FileAccessType { FILE_ACCESS_READ = 1 };
class CASuspendableProcess;
class CFileInformation;
#ifdef _MSC_VER
class __declspec(novtable) CAFile : public CBaseClassNonCopyable {
#else
class CAFile : public CBaseClassNonCopyable {
#endif
public:
    static void __fastcall CopyFileW(CAFile&,CAFile&);
    virtual void Open(const CWideString&,FileAccessType,unsigned long)=0;
    virtual void Close()=0;
    virtual void Read(void*,long,CASuspendableProcess*)=0;
    virtual void Write(const void*,long,CASuspendableProcess*)=0;
    virtual void SetPosition(long)=0;
    virtual void MovePosition(long)=0;
    virtual long GetPosition() const=0;
    virtual void SetLength(long)=0;
    virtual long GetLength() const=0;
    virtual bool IsOpen() const=0;
    virtual CWideString GetPathname() const=0;
    virtual bool IsIOFinished() const;
    virtual long GetAlignment() const;
    virtual CAFile* Clone() const=0;
    virtual CFileInformation GetFileInformation();
};
class CDiskFileWin32 : public CAFile { public:      // vtable 0x0122D06C, 0x1c bytes
    virtual void Open(const CWideString& pathname, FileAccessType access, unsigned long flags);
    virtual void Close();                               // 0x0099A920 (slot 2)
    virtual void Read(void* buffer, long length, CASuspendableProcess* process);   // 0x0099A960
    virtual void Write(const void*,long,CASuspendableProcess*);
    virtual void SetPosition(long);
    virtual void MovePosition(long);





    virtual long GetPosition() const;
    virtual long GetLength() const { return Length; }
    virtual void SetLength(long);
    virtual bool IsOpen() const;

    virtual CWideString GetPathname() const;
    virtual CFileInformation GetFileInformation();
    virtual CAFile* Clone() const;
    long        AccessType;                             // +0x04
    long        Position;                               // +0x08
    long        Length;                                 // +0x0c
    void*       WinFileHandle;                          // +0x10
    bool        Opened;                                 // +0x14
    CWideString Pathname;                               // +0x18
    CDiskFileWin32(const CWideString& pathname, FileAccessType access, unsigned long flags);   // 0x0099AD80
    virtual ~CDiskFileWin32();
};

enum EParsedItemType { PARSED_ITEM_NULL = 0, PARSED_ITEM_SYMBOL = 1, PARSED_ITEM_STRING = 2, PARSED_ITEM_INTEGER = 3, PARSED_ITEM_FLOAT = 4 };
class CParsedItem { public:
    EParsedItemType Type;
    long            Integer;
    CCharString     String;
};
class CStringParserCommentBoundaries;
struct CCommentListNode { CCommentListNode* Next; CCommentListNode* Prev; long Start; long End; };
class CStringParser : public CBaseClass { public:     // retail 0x28 bytes, vtable 0x0122D874
    const char*   String;                               // +0x04
    unsigned long BaseLineOffset;                       // +0x08
    CCharString   Filename;                             // +0x0c
    CCharString   TempCharString;                       // +0x10
    std::list<CStringParserCommentBoundaries> Comments; // +0x14
    void (__fastcall* ErrorCallback)(const CCharString&);   // +0x18
    long          CursorPos[3];                         // +0x1c
    CStringParser(const char* text, void (__fastcall* errorCallback)(const CCharString&) = 0, const CCharString& filename = CCharString(""), long baseLineOffset = 0);
    virtual ~CStringParser();
    void Init(const char* text, void (__fastcall* errorCallback)(const CCharString&), const CCharString& filename, long baseLineOffset);   // 0x009B9530
    bool NextItemExists();                              // 0x009BA4F0
    EParsedItemType PeekNextItemType();                 // 0x009BA900
    bool ReadNextItem(CParsedItem& item);               // 0x009BA080
    long ReadAsInteger();                               // 0x009BA540
    CCharString ReadAsString();                         // 0x009BA6F0
    CCharString ReadAsSymbol();                         // 0x009BA790
    CCharString ReadAsStringUntilString(const CCharString& end);   // 0x009BA330
};

class CWorldMap {
public:
    void CreateWorldLevelWad(const CWideString&,const CWideString&);
    static CWideString __fastcall GetThingFilenameFromLevelFilename(const CWideString&);
protected:
    void GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles);
};

#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CFileInformation.h"
class CWorld {
protected:
    void CopyFileInternal(const CWideString&,const CWideString&) const;
};
struct WorldCopy : CWorld { using CWorld::CopyFileInternal; };
static bool copying;
static unsigned nCopies;
static unsigned stackOrder[6],nOrder;
struct TextBlock {
    char* data;
    unsigned length, flags, refs;
    char text[100];
};
static TextBlock texts[150];
static unsigned textUsed;
static CCharStringData* makeText(const char* text, int n=-1) {
    if(!text || !*text)return 0;
    assert(textUsed<150);
    TextBlock& b=texts[textUsed++];
    if(n<0)n=(int)strlen(text);
    assert(n<100);memcpy(b.text,text,n);b.text[n]=0;
    b.length=n;b.flags=n+1;b.refs=1;b.data=b.text;
    return reinterpret_cast<CCharStringData*>(&b);
}
#ifdef _MSC_VER
__declspec(selectany)
#endif
const char CCharString::NullChar=0;
inline CCharString::CCharString() : PStringData(0) {}
inline CCharString::CCharString(const char* s,long n) : PStringData(makeText(s,n)) {}
inline CCharString::~CCharString() {}
inline const CCharString& CCharString::operator=(const CCharString& rhs) {PStringData=rhs.PStringData;return *this;}
inline CWideString CCharString::ToWideString() const {CWideString out;out.PStringData=(void*)GetAsCharArray();return out;}
inline CCharString CWideString::ToCharString() const {return CCharString((const char*)PStringData);}
inline CWideString::CWideString() : PStringData(0) {}
inline CWideString::~CWideString() {}
inline const CWideString& CWideString::operator=(const CWideString& rhs) {PStringData=rhs.PStringData;return *this;}
inline CCharString __fastcall operator+(const CCharString& l,const CCharString& r){
    char s[100];sprintf(s,"%s%s",l.GetAsCharArray(),r.GetAsCharArray());return CCharString(s);
}
namespace NResourceDirectoryNames {inline CWideString __fastcall GetLevelDir(){CWideString s;s.PStringData=(void*)"levels/";return s;}}
CWideString::CWideString(const CWideString& other):PStringData(other.PStringData) {}
bool GAllowDataGeneration;
bool g_WADBuildLevels;
static unsigned bankStep, records, blocks, opening, updating, thingCount, mapIndex;
static const char* expectedPath;
static bool emptyLevel;
unsigned long __cdecl GetDefaultBankBlockSize() { assert(bankStep==1); ++blocks; return 2048; }

#include "engine/CDateAndTime.h"
template<class T> class CArray;
template<class T> class CCountedPointer { T* pointer; };
class CBankStateBlock;
class CBankFileDataTypeCount;
class CDataOutputStream;
class CBankFile : public CBaseClassNonCopyable {
    unsigned char storage[0x110-sizeof(CBaseClassNonCopyable)];
public:
    virtual ~CBankFile() {}
    virtual bool OpenReadOnly(const CCharString&,unsigned long) { assert(false); return false; }
    virtual void OpenReadWrite(const CCharString&,unsigned long,unsigned long) { assert(false); }
    virtual bool OpenFileReadOnly(const CWideString&,unsigned long) { assert(false); return false; }
    virtual void OpenFileReadWrite(const CWideString&,unsigned long,unsigned long) { assert(false); }
    virtual void Close() { assert(false); }
    virtual void AddEntryMultipleFiles(const CCharString&,unsigned long,const CArray<CCharString>&,const CCountedPointer<CBankStateBlock>) { assert(false); }
    virtual void Update() { assert(false); }
protected:
    virtual unsigned long GetDataFormatVersion()=0;
    virtual unsigned long AdjustUpdateEntries() { assert(false);return 0; }
    virtual void NotifyBankSize(unsigned long,const CArray<CBankFileDataTypeCount>&) { assert(false); }
    virtual void NotifyBankOpened() { assert(false); }
    virtual void NotifyEntryAdded(unsigned long,unsigned long,const CArray<char>&) { assert(false); }
    virtual void NotifyEntryUpdated(unsigned long,unsigned long,const CArray<char>&) { assert(false); }
    virtual void NotifyEntryRemoved(unsigned long) { assert(false); }
    virtual void NotifyPostEntriesLoaded() { assert(false); }
    virtual void PrepareDataForInclusion(unsigned long,const CArray<CCharString>&,unsigned long,const CCountedPointer<CBankStateBlock>,CDataOutputStream&,CDataOutputStream&) { assert(false); }
    virtual bool IsDiskFile(unsigned long,unsigned long) { assert(false); return false; }
    virtual CDateAndTime GetLastModifiedTime(const CCharString&) { assert(false);return CDateAndTime(); }
    virtual CCharString GetEnumerationType(unsigned long) const { assert(false);return CCharString(); }
public:
    void BeginUpdateEntries();
    void EndUpdateEntries();
};
void CBankFile::BeginUpdateEntries() { assert(bankStep==2);bankStep=3; }
void CBankFile::EndUpdateEntries() { assert(bankStep==3 && records==mapIndex*2);bankStep=4; }
class CBankFileAsync : public CBankFile {
    unsigned char data[0x54];
public:
    CBankFileAsync();
    virtual ~CBankFileAsync();
    virtual bool OpenReadOnly(const CCharString&,unsigned long) { assert(false); return false; }
    virtual void OpenReadWrite(const CCharString&,unsigned long,unsigned long) { assert(false); }
    virtual bool OpenFileReadOnly(const CWideString&,unsigned long) { assert(false); return false; }
    virtual void OpenFileReadWrite(const CWideString&,unsigned long,unsigned long);
    virtual void Close();
};
CBankFileAsync::CBankFileAsync() { assert(bankStep==0 && opening==1);bankStep=1; }
CBankFileAsync::~CBankFileAsync() { assert(bankStep==5);bankStep=6; }
void CBankFileAsync::OpenFileReadWrite(const CWideString& file,unsigned long flags,unsigned long size) {
    assert(bankStep==1 && blocks==1 && !strcmp((const char*)file.PStringData,"world.wad") && flags==0 && size==2048);bankStep=2;
}
void CBankFileAsync::Close() { assert(bankStep==4);bankStep=5; }
class CWADBank : public CBankFileAsync {
protected:
    virtual unsigned long GetDataFormatVersion();
public:
    void AddFile(const CWideString&);
};
unsigned long CWADBank::GetDataFormatVersion() { assert(false);return 0; }
void CWADBank::AddFile(const CWideString& name) {
    assert(bankStep==3 && updating==records/2+1);
    const char* v=(const char*)name.PStringData;
    if(records%2==1)assert(v && !strcmp(v,"level.thing"));
    else if(records/2+1==mapIndex)assert(v && !strcmp(v,emptyLevel ? "" : expectedPath));
    else assert(!v);
    ++records;
}
CWideString __fastcall CWorldMap::GetThingFilenameFromLevelFilename(const CWideString& file) {
    assert(records==2*thingCount+1 && bankStep==3);
    const char* v=(const char*)file.PStringData;
    if(++thingCount==mapIndex)assert(v && !strcmp(v,emptyLevel ? "" : expectedPath));
    else assert(!v);
    CWideString out;out.PStringData=(void*)"level.thing";return out;
}
static unsigned logs;
namespace NProgressDisplay {inline void __fastcall DisplayProgress(const CCharString& text,float f,bool a,bool b) {
    assert(f==-1 && !a && !b);
    if(!strcmp(text.GetAsCharArray(),"Opening WAD bank")) {assert(bankStep==0); ++opening;}
    else if(!strcmp(text.GetAsCharArray(),"Updating WAD bank entries")) {assert(bankStep==3); ++updating;}
    else {assert(!strcmp(text.GetAsCharArray(),"Getting level files from world map"));++logs;}
}}




static unsigned seed,opens,closes,reads,skips,joined;
inline void CDiskFileWin32::Open(const CWideString& name,FileAccessType a,unsigned long flags) {
    if(copying) {
        assert(flags==2 && nOrder<2);
        assert(!strcmp((const char*)name.PStringData,nOrder?"dest":"src"));
        assert(int(a)==(nOrder?4:1));stackOrder[nOrder++]=a;
    } else assert(!strcmp((const char*)name.PStringData,"WorldFile") && a==FILE_ACCESS_READ && flags==2);
    AccessType=a;Position=0;Length=9+(seed%14);WinFileHandle=0;Opened=true;
    Pathname=name;++opens;
}
inline void CDiskFileWin32::Close(){assert(Opened);Opened=false;++closes;if(copying){assert(nOrder<6);stackOrder[nOrder++]=10+AccessType;}}
inline void CDiskFileWin32::Read(void* dst,long length,CASuspendableProcess* process) {
    assert(!process && length==Length && Position==0);
    for(long i=0;i<=length;++i)assert(!((char*)dst)[i]);
    memset(dst,'x',length);Position=length;Length-=seed%5;++reads;
}
inline void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*) {}
inline void CDiskFileWin32::SetPosition(long n){Position=n;}
inline void CDiskFileWin32::MovePosition(long n){Position+=n;}
inline long CDiskFileWin32::GetPosition() const{return Position;}
inline void CDiskFileWin32::SetLength(long n){Length=n;}
inline bool CDiskFileWin32::IsOpen() const{return Opened;}
inline CWideString CDiskFileWin32::GetPathname() const{return Pathname;}
inline CAFile* CDiskFileWin32::Clone() const{return 0;}
inline CFileInformation CDiskFileWin32::GetFileInformation(){return CFileInformation();}
inline bool CAFile::IsIOFinished() const{return true;}
inline long CAFile::GetAlignment() const{return 1;}
inline CFileInformation CAFile::GetFileInformation(){return CFileInformation();}
inline void __fastcall CAFile::CopyFileW(CAFile& source,CAFile& dest){
    if(copying) {
        assert(nOrder==2 && source.IsOpen() && dest.IsOpen() && &source!=&dest);
        assert(!strcmp((const char*)source.GetPathname().PStringData,"src"));
        assert(!strcmp((const char*)dest.GetPathname().PStringData,"dest"));
        stackOrder[nOrder++]=8;++nCopies;
    }
}
struct Token {EParsedItemType type; const char* text; int number;};
static Token tokens[48];
static unsigned tokenCount,index;
static void add(EParsedItemType t,const char* s,int v=0) {assert(tokenCount<48);tokens[tokenCount].type=t;tokens[tokenCount].text=s;tokens[tokenCount++].number=v;}
inline bool CStringParser::NextItemExists(){unsigned n=9+(seed%14)-(seed%5);for(unsigned i=0;i<n;++i)assert(String[i]==120);assert(String[n]==0 && !ErrorCallback && BaseLineOffset==0 && !*Filename.GetAsCharArray());return index<tokenCount;}
inline EParsedItemType CStringParser::PeekNextItemType(){assert(index<tokenCount);return tokens[index].type;}
inline bool CStringParser::ReadNextItem(CParsedItem& out){assert(index<tokenCount);out.Type=tokens[index++].type;++skips;return true;}
inline long CStringParser::ReadAsInteger(){assert(PeekNextItemType()==PARSED_ITEM_INTEGER);return tokens[index++].number;}
inline CCharString CStringParser::ReadAsString(){assert(PeekNextItemType()==PARSED_ITEM_STRING);return CCharString(tokens[index++].text);}
inline CCharString CStringParser::ReadAsSymbol(){assert(PeekNextItemType()==PARSED_ITEM_SYMBOL);return CCharString(tokens[index++].text);}
inline CCharString CStringParser::ReadAsStringUntilString(const CCharString& delimiter){
    assert(!strcmp(delimiter.GetAsCharArray(), "\""));++joined;
    return ReadAsString();
}

namespace std {
template<> inline vector<CWideString>::vector(unsigned int n) : _Vector_base<CWideString,allocator<CWideString> >(n,allocator<CWideString>()) {
    for(unsigned i=0;i<n;++i)_M_start[i].PStringData=0;
    _M_finish=_M_start+n;
}

}
struct WorldAccess : CWorldMap { using CWorldMap::GetLevelFilesFromWorldFile; };
static void fixtures() {
    seed=1;tokenCount=0;textUsed=0;
    CCharString left("a"),right;right=left;CWideString w=right.ToWideString();CWideString z;z=w;
    assert(!strcmp((z.ToCharString()+left).GetAsCharArray(),"aa"));NResourceDirectoryNames::GetLevelDir();
    NProgressDisplay::DisplayProgress(CCharString("Getting level files from world map"),-1,false,false);
    CWideString path;path.PStringData=(void*)"WorldFile";
    CDiskFileWin32 file(path,FILE_ACCESS_READ,2);char raw[30]={0};file.Read(raw,file.Length,0);raw[file.Length]=0;
    CAFile::CopyFileW(file,file);
    struct DiskPublic {
        static void destroy(CDiskFileWin32* f){delete f;}
    };
    CDiskFileWin32* ownedFile=new CDiskFileWin32(path,FILE_ACCESS_READ,2);
    unsigned priorClose=closes;DiskPublic::destroy(ownedFile);assert(closes==priorClose+1);
    CBaseClass* ownedParser=new CStringParser(raw);delete ownedParser;
    CStringParser parser(raw);parser.CStringParser::Init(raw,0,CCharString(""),0);
    struct WarmBase : CBaseClassNonCopyable {};
    WarmBase baseShim; CBaseClass virtualShim;
    assert(file.CDiskFileWin32::GetPosition()>=0 && file.CDiskFileWin32::IsOpen());
    file.CDiskFileWin32::SetPosition(0);file.CDiskFileWin32::MovePosition(1);assert(file.CDiskFileWin32::GetPosition()==1);
    file.CDiskFileWin32::SetLength(file.Length);file.CDiskFileWin32::Write(raw,0,0);
    assert(file.CAFile::IsIOFinished() && file.CAFile::GetAlignment()==1 && !file.CDiskFileWin32::Clone());
    assert(!strcmp((const char*)file.CDiskFileWin32::GetPathname().PStringData,"WorldFile"));
    file.CAFile::GetFileInformation();file.CDiskFileWin32::GetFileInformation();file.CDiskFileWin32::Close();file.CDiskFileWin32::Open(path,FILE_ACCESS_READ,2);
assert(!parser.NextItemExists());add(PARSED_ITEM_INTEGER,"",3);
    assert(parser.PeekNextItemType()==PARSED_ITEM_INTEGER && parser.ReadAsInteger()==3);
    add(PARSED_ITEM_STRING,"s");assert(!strcmp(parser.ReadAsString().GetAsCharArray(),"s"));
    add(PARSED_ITEM_SYMBOL,".");assert(!strcmp(parser.ReadAsSymbol().GetAsCharArray(),"."));
    add(PARSED_ITEM_STRING,"x");assert(!strcmp(parser.ReadAsStringUntilString(CCharString("\"")).GetAsCharArray(),"x"));
    CParsedItem item;add(PARSED_ITEM_NULL,"");assert(parser.ReadNextItem(item));
    std::vector<CWideString> v(0);v.resize(2);assert(v.size()==2);
}
int main(int argc,char**) {
    fixtures();unsigned successes=0;
    for(seed=0;seed<8192;++seed) {
        textUsed=opens=closes=reads=logs=skips=joined=tokenCount=index=0;
        unsigned map=seed%7,starting=(seed/7)%8;
        const char* name=(seed&64)?"A.lev":"B.lev";
        unsigned wantedSkipped=0;
        if(seed&1){add(PARSED_ITEM_FLOAT,"");++wantedSkipped;} if(seed&2)add(PARSED_ITEM_STRING,"");
        if(seed&4)add(PARSED_ITEM_STRING,"SomethingElse");
        if(seed&8){add(PARSED_ITEM_STRING,"LoadedOnPlayerProximity");add(PARSED_ITEM_STRING,(seed&16)?"tRuE":"False");}
        add(PARSED_ITEM_STRING,"NewMap");add(PARSED_ITEM_INTEGER,"",map);
        if(seed&32){add(PARSED_ITEM_STRING,"LevelName");add(PARSED_ITEM_SYMBOL,"\"");add(PARSED_ITEM_STRING,name);}
        add(PARSED_ITEM_STRING,"EndMap");
        if(seed&128){add(PARSED_ITEM_SYMBOL,";");++wantedSkipped;}
        std::vector<CWideString> out(starting);for(unsigned i=0;i<starting;++i)out[i].PStringData=(void*)"initial";
        CWideString file;file.PStringData=(void*)"WorldFile";WorldAccess m;m.GetLevelFilesFromWorldFile(file,out);
        unsigned newSize=map && starting<=map?map+1:starting;
        assert(index==tokenCount && opens==1 && closes==1 && reads==1 && logs==1 && skips==wantedSkipped);
        assert(joined==((seed&32)?1:0) && out.size()==newSize);
        for(unsigned j=0;j<newSize;++j){
            const char* v=(const char*)out[j].PStringData;
            if(map && j==map){assert(v);if(seed&32){assert(!strncmp(v,"levels/",7) && !strcmp(v+7,name));}else assert(!*v);}
            else if(j<starting)assert(v && !strcmp(v,"initial"));else assert(!v);
        }
        copying=true;nOrder=nCopies=0;CWideString from,to;from.PStringData=(void*)"src";to.PStringData=(void*)"dest";
        WorldCopy c;c.CopyFileInternal(from,to);
        assert(nOrder==5 && nCopies==1 && stackOrder[0]==1 && stackOrder[1]==4 && stackOrder[2]==8 && stackOrder[3]==14 && stackOrder[4]==11);
        copying=false;
        bankStep=records=blocks=opening=updating=thingCount=index=logs=0;
        GAllowDataGeneration=(seed&256)!=0;
        g_WADBuildLevels=(seed&512)!=0;
        CWideString destination;destination.PStringData=(void*)"world.wad";
        expectedPath=(seed&64)?"levels/A.lev":"levels/B.lev";
        emptyLevel=(seed&32)==0;mapIndex=map;
        m.CreateWorldLevelWad(file,destination);
        if(GAllowDataGeneration && g_WADBuildLevels){
            assert(bankStep==6 && blocks==1 && opening==1 && updating==map && records==2*map && thingCount==map && index==tokenCount && logs==1);
        }else{
            assert(!bankStep && !blocks && !opening && !updating && !records && !thingCount && !index && !logs);
        }
        ++successes;
    }
    printf("%u real world-file parse runs with zero map, resize, read lengths, token skip and path checks\n",successes);
    if(argc>1){
        seed=textUsed=tokenCount=index=0;add(PARSED_ITEM_STRING,"LevelName");add(PARSED_ITEM_SYMBOL,"!");
        CWideString file;file.PStringData=(void*)"WorldFile";std::vector<CWideString> out(0);WorldAccess m;
        bool caught=false;try{m.GetLevelFilesFromWorldFile(file,out);}catch(const CGenericException&){caught=true;}
        assert(caught && index==2);puts("invalid quote caught CGenericException");
    }
    puts("00502170_TEST PASS 8192 WAD switches, sparse level pairs, progress, close and teardown cases");puts("0049dd50_TEST PASS");puts("00501d30_TEST PASS");return 0;
}
