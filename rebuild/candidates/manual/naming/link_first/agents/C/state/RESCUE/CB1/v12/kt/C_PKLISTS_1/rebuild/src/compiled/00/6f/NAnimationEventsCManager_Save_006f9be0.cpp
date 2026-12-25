// Naming wave 35c (queue land0411b 0x009E5090): CSymbolInfo is nested in CSymbolMap (FableWin.pdb `?FindFirstSymbolWithVal@CSymbolMap@@QBEPBVCSymbolInfo@1@J@Z`, class-keyed, const).
// NAnimationEvents::CManager::Save(const CWideString& fileName) -- when the event table is dirty, write it as text:
//   BEGIN_ANIMATION_EVENTS, then per animation "BEGIN_EVENTS: <EAnimType name>" (names from meshdata.h), one
//   "<event name> <time> START|STOP" line per event (STOP when the packed word's top bit is set) and END_EVENTS, then
//   END_ANIMATION_EVENTS; save the text to the file and clear the dirty flag
// Leaf: ?Save@CManager@NAnimationEvents@@QAEXABVCWideString@@@Z
// Naming (agentNFB12 2026-12-08, run nfb9b): ~CSymbolMap 0x006FD040 binds its self ??1CSymbolMap@@UAE@XZ (Ego_r.pdb + FableWin.pdb: virtual,
//   CSymbolMap : CBaseClassNonCopyable); was the stand-in ??1CSymbolMap@@QAE@XZ.
// Retail: Fable.exe @ 0x006F9BE0, 768 bytes, `ret 4`, 8-byte aligned frame, no EH frame.
// Callees: CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) 0x0099AD80 and its inlined dtor (vtable
//   0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300), CCharString() 0x0099E4B0 /
//   (const char*, long) 0x0099EBF0 / ~ 0x0099EAE0 / SaveToFile(CAFile&) 0x0099E5F0, CPersistContext(CCharString&)
//   0x009BAE10 / Transfer(CCharString&) 0x009BAB50, CSymbolMap() 0x009E5200 / ~ 0x006FD040 / load-from-header 0x009E5C90
//   / FindFirstSymbolWithVal(group, val) 0x009E50C0 / FindFirstSymbolWithVal(val) 0x009E5090, the __fastcall directory
//   getter 0x009A76A0 (name unknown), operator+ 0x0099BF30 (wide), 0x0099F690 / 0x0099F600 / 0x0099F570 (char),
//   CCharString::FormatDouble 0x009A08B0.
// Layout: the landed SaveBinary 0x006F92A0 model: event names CSymbolMap +0x08 (retail 0x24 bytes, as the landed
//   0x00AF1600; the PDB 0x2c is the debug view), ExtraAnimEvents +0x2c (12-byte entries), Dirty +0x3c (retail load).
//   The 0x24 CSymbolMap is what puts the save context below the animTypes temporary in the 0xa4 frame.
// Naming (NF129, 2026-11-20, q4213): 0x009BAB50 is CPersistContext::WriteString(const CCharString&) (Ego_r.pdb 0x00B0F550 + FableWin.pdb
//   0x02FEA160 ?WriteString@CPersistContext@@QAEXABVCCharString@@@Z; engine/CPersistContext.h); respelled in place in the local
//   CPersistContext model (was the stand-in Transfer_009bab50).
#pragma pack(push, 1)
#pragma pack(pop)
class CWideString { public:
    void* PStringData;
    ~CWideString();                                 // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b);   // 0x0099BF30
namespace NBankFileManager { CWideString __fastcall GetHeaderDir(); }   // 0x009A76A0 (Ego_r; naming wave 24, was GetDataDirectory)
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();                                       // 0x0099A300
};
enum FileAccessType { FILE_ACCESS_READ = 1, FILE_ACCESS_WRITE = 4 };
class CAFile : public CBaseClassNonCopyable { public:
};
class CDiskFileWin32 : public CAFile { public:                    // vtable 0x0122D06C, 0x1c bytes
    virtual void Open(const CWideString& pathname, FileAccessType access, unsigned long flags);   // slot 1
    virtual void Close();                           // 0x0099A920 (slot 2)
    long        AccessType;                         // +0x04
    long        Position;                           // +0x08
    long        Length;                             // +0x0c
    void*       WinFileHandle;                      // +0x10
    bool        Opened;                             // +0x14
    CWideString Pathname;                           // +0x18
    CDiskFileWin32(const CWideString& pathname, FileAccessType access, unsigned long flags);   // 0x0099AD80
    ~CDiskFileWin32() { Close(); }
};
class CCharString { public:
    void* PStringData;
    CCharString();                                     // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
    void SaveToFile(CAFile& file) const;               // 0x0099E5F0
};
// 0x009A08B0: Ego_r.pdb + FableWin.pdb ?GFFloatToCharString@@YI?AVCCharString@@NJ@Z (NF94, q11248; was the stand-in static CCharString::FormatDouble)
CCharString __fastcall GFFloatToCharString(double n, long precision);
CCharString __fastcall operator+(const CCharString& a, const CCharString& b);   // 0x0099F570
CCharString __fastcall operator+(const CCharString& a, const char* b);          // 0x0099F600
CCharString __fastcall operator+(const char* a, const CCharString& b);          // 0x0099F690
class CPersistContext { public:                               // retail 0x2c bytes, trivial destructor
    unsigned char _pad00[0x2c];
    CPersistContext(CCharString& output);              // 0x009BAE10
    void WriteString(const CCharString& string);// 0x009BAB50
};
class CSymbolMap { public:                                    // retail 0x24 bytes (as the landed 0x00af1600)
    class CSymbolInfo { public:
        CCharString GroupName;                             // +0x00
        CCharString EntryName;                             // +0x04
        long        Val;                                   // +0x08
    };
    CSymbolMap();                                      // 0x009E5200
    virtual ~CSymbolMap();                             // 0x006FD040 (Ego_r / FableWin: virtual, from CBaseClassNonCopyable)
    unsigned char _body[0x20];                         // +0x04 after the vptr (retail 0x24 in all)
    // Naming (NF439 gen, 2026-11-25): callee 0x009E5C90 binds its PDB spelling ?LoadFromFile@CSymbolMap@@QAE_NABVCWideString@@@Z (T1 target; was ?LoadFromHeaderFile@CSymbolMap@@QAEXABVCWideString@@@Z).
    bool LoadFromFile(CWideString const& fileName);
    const CSymbolInfo* FindFirstSymbolWithVal(const CCharString& group, long value) const;   // 0x009E50C0
    const CSymbolInfo* FindFirstSymbolWithVal(long value) const;       // 0x009E5090
};

namespace NAnimationEvents {

class CEvent { public:                                     // 8 bytes
    unsigned long Packed;                           // index (30 bits), flags in bits 30 and 31
    float         Time;
};
struct CEventList {
    CEvent* Data;
    long    Count;
    CEvent* begin() const { return Data; }
    CEvent* end() const { return Data + Count; }
};
struct CAnimEvents {                                // 12 bytes
    unsigned long AnimID;
    CEventList    Events;
};

class CManager {
public:
    virtual void v00();
    unsigned char       _pad04[4];
    CSymbolMap          EventNames;                 // +0x08 (0x24 bytes, ends at +0x2c)
    CAnimEvents*        ExtraAnimEvents_start;      // +0x2c
    CAnimEvents*        ExtraAnimEvents_finish;     // +0x30
    CAnimEvents*        ExtraAnimEvents_end;        // +0x34
    unsigned char       _pad38[4];
    bool                Dirty;                      // +0x3c
    void Save(const CWideString& fileName);
};

void CManager::Save(const CWideString& fileName)
{
    if (!Dirty)
        return;
    {
        CDiskFileWin32 file(fileName, FILE_ACCESS_WRITE, 2);
        CCharString text;
        CPersistContext context(text);
        {
            CCharString line("BEGIN_ANIMATION_EVENTS\r\n\r\n");
            context.WriteString(line);
        }
        CSymbolMap animTypes;
        animTypes.LoadFromFile(NBankFileManager::GetHeaderDir() + (const unsigned short*)L"meshdata.h");
        for (CAnimEvents* it = ExtraAnimEvents_start; it != ExtraAnimEvents_finish; ++it) {
            unsigned long animID = it->AnimID;
            const CSymbolMap::CSymbolInfo* info = animTypes.FindFirstSymbolWithVal("EAnimType2", animID);
            context.WriteString("BEGIN_EVENTS: " + info->EntryName + "\r\n");
            for (CEvent* e = it->Events.begin(); e != it->Events.end(); ++e) {
                const CSymbolMap::CSymbolInfo* name = EventNames.FindFirstSymbolWithVal(e->Packed & 0x3fffffff);
                if (e->Packed & 0x80000000)
                    context.WriteString(name->EntryName + " " + GFFloatToCharString(e->Time, 6) + " STOP\r\n");
                else
                    context.WriteString(name->EntryName + " " + GFFloatToCharString(e->Time, 6) + " START\r\n");
            }
            {
                CCharString line("END_EVENTS\r\n\r\n");
                context.WriteString(line);
            }
        }
        {
            CCharString line("END_ANIMATION_EVENTS\r\n");
            context.WriteString(line);
        }
        text.SaveToFile(file);
        Dirty = false;
    }
}

}