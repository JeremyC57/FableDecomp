#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_WAD
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#endif
#define FABLE_RETAIL_STLP_FILL_CHAR
#ifdef FABLE_TEST_WITH_WAD
#define FABLE_RETAIL_CAFILE_NOVTABLE
#endif
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PEEKENTRYUPDATEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILE_READENTRYDATA
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CWADBank.h"
#include "engine/CWADBankStateBlock.h"
#include "engine/CFileInformation.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CFileDataInputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CMemoryDataOutputStream.h"
#include "string.h"

inline CBankStateBlock::~CBankStateBlock() {}
inline CWADBankStateBlock::~CWADBankStateBlock() {}
#ifndef FABLE_TEST_WITH_WAD
inline void CWADBankStateBlock::GetDefault(CBankStateBlock& other) { if (&other!=this) abort(); }
inline unsigned long CWADBankStateBlock::CreateCRC() { return 0; }
inline void CWADBankStateBlock::Set(const CBankStateBlock* other) { if (other!=this) abort(); }
#endif
#ifndef FABLE_TEST_WITH_WAD
namespace std { template void vector<char>::_M_fill_insert(char*, unsigned, const char&); }
#endif
#include <stdio.h>
#include <string.h>

static unsigned long bank_storage[(sizeof(CWADBank) + 3) / 4];
static unsigned long entry_storage[(sizeof(CBankFileEntryUpdateData) + 3) / 4];
static CBankFileEntryUpdateData* entries[8];
static char disk_bytes[24], bank_bytes[24];
static unsigned long index_value;
static int disk_length, bank_length, disk_time, bank_time;
static int added, found, info_read, bank_read, disk_read, updates, seeks, closed;
static int errors, strings, wide_strings;
static int staged_length;
static unsigned char staged_info[sizeof(CFileInformation)];
static CFileDataInputStream* data_input;
static CMemoryDataInputStream* info_input;
static CMemoryDataOutputStream* info_output;
static const char* narrow(const CCharString& text) { return *reinterpret_cast<const char* const*>(&text); }
static void check(bool v) { if (!v) ++errors; }
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CAFile::~CAFile() {}
inline CDataStream::~CDataStream() {}
inline CDataOutputStream::~CDataOutputStream() {}
inline CDataInputStream::CDataInputStream() {}
inline void CDataInputStream::Close() {}
inline void CDataInputStream::SetPosition(unsigned long) {}
inline void CDataInputStream::ReadCompressed(void*,long) { ++errors; }
inline void CDataInputStream::ReadZlibCompressed(void*,long) { ++errors; }
inline CCharString CDataInputStream::ReadNullTerminatedString() { ++errors; return CCharString(""); }
inline CWideString CDataInputStream::ReadNullTerminatedWString() { ++errors; return CWideString(); }
inline void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { ++errors; }
inline bool CDataInputStream::NeedsBufferedRead(long) { ++errors; return false; }
inline void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { ++errors; }
inline void CMemoryDataInputStream::ReadCompressed(void*,long) { ++errors; }
inline CCharString CMemoryDataInputStream::ReadNullTerminatedString() { ++errors; return CCharString(""); }
inline CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { ++errors; return CWideString(); }
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const char* text,long len):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) { check(len==-1); ++strings; }
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) { ++strings; }
inline CCharString::~CCharString() { --strings; }
inline CWideString::CWideString():PStringData(0) { ++wide_strings; }
inline CWideString::CWideString(const CWideString& s):PStringData(s.PStringData) { ++wide_strings; }
inline CWideString::~CWideString() { --wide_strings; }
inline CCharString CWideString::ToCharString() const { return CCharString("wad-file"); }
inline CWideString __fastcall CAFile::ConvertPathToFullPath(const CWideString& name) { return name; }
inline bool CAFile::IsIOFinished() const { return true; }
inline long CAFile::GetAlignment() const { return 1; }
inline CFileInformation CAFile::GetFileInformation() { return CFileInformation(); }
inline CDiskFileWin32::CDiskFileWin32(const CWideString& name,FileAccessType type,unsigned long flags)
    : AccessType(type),Position(0),Length(disk_length),WinFileHandle(0),Opened(true),Pathname(name) { check(type==FILE_ACCESS_READ && flags==2); }
inline void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long) { ++errors; }
inline void CDiskFileWin32::Close() { check(Position==0); ++closed; Opened=false; }
inline void CDiskFileWin32::Read(void* out,long n,CASuspendableProcess* wait) {
    check(n==disk_length && Position==0 && wait==0); ++disk_read;
    if(n>=0 && n<=24) memcpy(out,disk_bytes,n);
    Position+=n;
}
inline void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*) { ++errors; }
#ifdef FABLE_TEST_WITH_WAD
#pragma comment(lib,"kernel32.lib")
inline CCharString::operator const char*() const { return narrow(*this); }
#else
inline void CDiskFileWin32::SetPosition(long p) { check(p==0); Position=p; ++seeks; }
#endif
inline void CDiskFileWin32::MovePosition(long) { ++errors; }
inline long CDiskFileWin32::GetPosition() const { return Position; }
inline void CDiskFileWin32::SetLength(long) { ++errors; }
inline bool CDiskFileWin32::IsOpen() const { return Opened; }
inline CWideString CDiskFileWin32::GetPathname() const { return Pathname; }
inline CAFile* CDiskFileWin32::Clone() const { ++errors; return 0; }
#ifndef FABLE_TEST_WITH_WAD
inline CDateAndTime::CDateAndTime():Year(0),Month(0),Day(0),Hour(0),Minute(0),Second(0),Millisecond(0) {}
inline bool CDateAndTime::operator!=(const CDateAndTime& other) const {
    return Year!=other.Year || Month!=other.Month || Day!=other.Day ||
           Hour!=other.Hour || Minute!=other.Minute || Second!=other.Second ||
           Millisecond!=other.Millisecond;
}
#endif
inline CFileInformation CDiskFileWin32::GetFileInformation() {
    CFileInformation info;
    *reinterpret_cast<long*>(&info.LastWriteTime)=disk_time;
    info.ReadOnly=(disk_time&1)!=0;
    return info;
}
inline unsigned long CBankFile::FindIndexBySymbol(const CCharString& name) const {
    check(static_cast<const void*>(this)==bank_storage && strcmp(narrow(name),"wad-file")==0);
    ++found; return index_value;
}
inline void CBankFile::AddEntry(const CCharString& name,unsigned long type,const CCharString& filename,CCountedPointer<CBankStateBlock> state) {
    check(static_cast<const void*>(this)==bank_storage && type==0 && strcmp(narrow(name),"wad-file")==0 && narrow(filename)[0]==0);
    check(state.Data && state.Info && state.Info->RefCount==2 && state.Info->Data==state.Data);
    if (state.Data) {
        state.Data->GetDefault(*state.Data);
        check(state.Data->CreateCRC()==0);
        typedef void (__fastcall* SetState)(CBankStateBlock*,void*,const CBankStateBlock*);
        SetState set=reinterpret_cast<SetState>((*reinterpret_cast<void***>(state.Data))[3]);
        unsigned char* marker=reinterpret_cast<unsigned char*>(state.Data)+4;
        *marker=0x39;
        set(state.Data,0,state.Data);
        check(*marker==0x39);
    }
    ++added; index_value=5;
}
inline unsigned long CBankFile::GetEntryDataSize(unsigned long i) const { check(i==index_value); return bank_length; }
inline void CBankFileEntryUpdateData::ReadInfo(unsigned long offset,void* buf,unsigned long size) const {
    check(static_cast<const void*>(this)==entry_storage && offset==0 && size==sizeof(CFileInformation)); ++info_read;
    CFileInformation& info=*static_cast<CFileInformation*>(buf);
    *reinterpret_cast<long*>(&info.LastWriteTime)=bank_time;
}
inline void CBankFile::ReadEntryData(unsigned long i,unsigned long off,void* buf,unsigned long n) {
    check(i==index_value && off==0 && n==static_cast<unsigned long>(bank_length)); ++bank_read;
    if(n<=24) memcpy(buf,bank_bytes,n);
}
inline CFileDataInputStream::CFileDataInputStream(CAFile& f,unsigned long buf):File(&f),Buffer(0),BufferSize(buf) {
    check(f.GetLength()==disk_length && f.GetPosition()==0 && buf==0x4000); data_input=this;
}
inline CFileDataInputStream::~CFileDataInputStream() { check(data_input==this); data_input=0; }
inline void CFileDataInputStream::Close() {}
inline void CFileDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { ++errors; }
inline bool CFileDataInputStream::NeedsBufferedRead(long) { ++errors; return false; }
inline void CFileDataInputStream::InternalReadUnbuffered(unsigned char*,long) { ++errors; }
inline CMemoryDataOutputStream::CMemoryDataOutputStream():CurrentPosition(0) { staged_length=0; info_output=this; }
inline CMemoryDataOutputStream::~CMemoryDataOutputStream() { check(info_output==this); info_output=0; }
inline void CMemoryDataOutputStream::SetPosition(unsigned long p) { CurrentPosition=p; }
inline unsigned long CMemoryDataOutputStream::GetPosition() const { return CurrentPosition; }
inline void CMemoryDataOutputStream::Close() {}
inline void CMemoryDataOutputStream::Write(const void* data,long n) {
    check(this==info_output && n==sizeof(CFileInformation) && staged_length==0);
    if(n==sizeof(CFileInformation)) memcpy(staged_info,data,n);
    staged_length=n;
}
inline unsigned long CMemoryDataOutputStream::GetLength() const { return staged_length; }
inline CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& out):StreamSource(staged_info) {
    check(&out==info_output && staged_length==sizeof(CFileInformation)); info_input=this;
}
inline void CBankFile::UpdateEntry(unsigned long i,CDataInputStream& data,unsigned long n,CDataInputStream& info,unsigned long sz,bool final_flag) {
    check(i==index_value && &data==data_input && &info==info_input && n==static_cast<unsigned long>(disk_length));
    check(sz==sizeof(CFileInformation) && !final_flag);
    const CFileInformation* rec=reinterpret_cast<const CFileInformation*>(staged_info);
    check(*reinterpret_cast<const long*>(&rec->LastWriteTime)==disk_time && rec->ReadOnly==((disk_time&1)!=0));
    ++updates;
}
// Check the in-memory stream fixtures independently before testing the bank.
static void CheckStreams() {
    CWideString path;
    CWideString full=CAFile::ConvertPathToFullPath(path);
    CDiskFileWin32 file(full,FILE_ACCESS_READ,2);
    CFileDataInputStream data(file,0x4000);
    CFileInformation info=file.GetFileInformation();
    check(!(file.CAFile::GetFileInformation().CreationTime!=info.CreationTime));
    CMemoryDataOutputStream out;
    check(!(info.CreationTime!=info.LastWriteTime));
    out.Write(&info,sizeof(info));
    CMemoryDataInputStream in(out);
    check(out.GetLength()==sizeof(info));
#ifdef FABLE_TEST_WITH_WAD
    CCharString symbol=path.ToCharString();
    CCharString copy(symbol);
    check(strcmp(static_cast<const char*>(copy),"wad-file")==0);
#endif
    CBankFile* bank=reinterpret_cast<CBankFile*>(bank_storage);
    unsigned long i=bank->FindIndexBySymbol(path.ToCharString());
    check(i==0 && bank->GetEntryDataSize(i)==0);
    bank->ReadEntryData(i,0,disk_bytes,0);
    bank->UpdateEntry(i,data,0,in,sizeof(info),false);
    reinterpret_cast<CBankFileEntryUpdateData*>(entry_storage)->ReadInfo(0,&info,sizeof(info));
    CCountedPointer<CWADBankStateBlock> state(new CWADBankStateBlock);
    bank->AddEntry(path.ToCharString(),0,"",state);
    check(added==1 && found==1 && info_read==1 && updates==1);
}
int main() {
    CheckStreams();
    check(closed==1 && !data_input && !info_output && !strings && !wide_strings);
    int cases=0;
    entries[2]=entries[5]=reinterpret_cast<CBankFileEntryUpdateData*>(entry_storage);
    *reinterpret_cast<CBankFileEntryUpdateData***>(reinterpret_cast<char*>(bank_storage)+0x2c)=entries;
    *reinterpret_cast<CBankFileEntryUpdateData***>(reinterpret_cast<char*>(bank_storage)+0x30)=entries+8;
    for(int present=0;present<2;++present) for(int dn=0;dn<9;++dn) for(int bn=0;bn<9;++bn)
    for(int t=0;t<4;++t) for(int u=0;u<4;++u) for(int difference=0;difference<3;++difference) {
        disk_length=dn; bank_length=bn; disk_time=t; bank_time=u; index_value=present?2:0;
        for(int k=0;k<24;++k) bank_bytes[k]=disk_bytes[k]=char('a'+k);
        if(dn && difference) disk_bytes[difference==1?0:dn-1]='X';
        added=found=info_read=bank_read=disk_read=updates=seeks=closed=0;
        { CWideString path; reinterpret_cast<CWADBank*>(bank_storage)->AddFile(path); }
        const int compare=present && dn==bn && t!=u;
        const int change=!present || dn!=bn || (compare && dn && difference);
        check(added==!present && found==1+!present && info_read==(present && dn==bn));
        check(bank_read==compare && disk_read==compare && updates==change && closed==1);
        check(strings==0 && wide_strings==0 && !data_input && !info_output);
#ifndef FABLE_TEST_WITH_WAD
        check(seeks==compare);
#endif
        ++cases;
    }
    if(errors) { printf("00a3a410_TEST FAIL %d of %d\n",errors,cases); return 1; }
    printf("00a3a410_TEST PASS %d cases\n",cases); return 0;
}
