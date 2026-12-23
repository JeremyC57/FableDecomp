"""edit.py : ROW_FAULTS_1 (tree root): five rows whose string or exception type differs from retail's, and 0x005DA680 without the export order"""
import re
R='rebuild/src/compiled/'; I='rebuild/include/engine/'
def edit(p,*L):
    t=open(p,encoding='utf-8',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for a,b in L: assert t.count(a)==1,(p,t.count(a),a[:90]); t=t.replace(a,b)
    open(p,'w',encoding='utf-8',newline='').write(t.replace('\n','\r\n') if crlf else t)
# 1. two texts of the save-game description
edit(R+'00/47/CTCInGameMenu_ConstructSaveGameFileDescription_0047eee4.cpp',
 ('when the save (and its "." companion file, if present) verify, "<profile name label>:<profile name>\\n','when the save (and its ".hs" companion file, if present) verify, "<profile name label>: <profile name>\\n'),
 ('false) + L".";','false) + L".hs";            // 0x01236A74'),
 ('GetTextBySymbol("TEXT_GUI_MENU_PROFILE_NAME") + L":";','GetTextBySymbol("TEXT_GUI_MENU_PROFILE_NAME") + L": ";   // 0x01236A50'),
 ('GetTextBySymbol("TEXT_GUI_MENU_REGION") + L":";','GetTextBySymbol("TEXT_GUI_MENU_REGION") + L": ";'),('<region label>:<region display name>','<region label>: <region display name>'))
# 2. the picture component of a save slot
edit(R+'00/48/CTCInGameMenu_OpenInGameMenuPC_004804de.cpp',('CreateComponent("PC_RING_PIC_DRAW_FROM_VIEWPORT", false)','CreateComponent("PC_RING_PIC_SAVE_VIEWPORT", false)'))
# 3. the registered message of WaitDispatchingMessages
edit(R+'00/cb/global_WaitDispatchingMessages_00cb09a0.cpp',('TEXT("AXWaitDispatchingMessages")','TEXT("AMUnblock")'),('(2) the wide literal L"AXWaitDispatchingMessages" at 0x012BFA68','(2) the wide literal L"AMUnblock" at 0x012BFA68'))
# 4. the buffered stream: shared classes, the line end, the PDB spelling of the constructor
h=I+'CBufferedFileDataOutputStream.h'
edit(h,('class CBufferedFileDataOutputStream : public CDataOutputStream {\npublic:\n','''class CBufferedFileDataOutputStream : public CDataOutputStream {
public:
#ifdef FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR
    // Opt-in (kit NE3_ROW_FAULTS_1, row 0x009944A0): Ego_r.pdb / FableWin.pdb ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z and
    // ??1CBufferedFileDataOutputStream@@UAE@XZ. Declarations only.
    CBufferedFileDataOutputStream(CAFile& file, long bufferSize);         // 0x009944A0
    virtual ~CBufferedFileDataOutputStream();                             // 0x009947A0
#endif
'''))
p=R+'00/99/CBufferedFileDataOutputStream_CBufferedFileDataOutputStream_009944a0.cpp'; t=open(p).read()
i=t.index('void* __cdecl operator new[]')
open(p,'w').write('''// CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize) -- the stream base with its line end, the file, a fresh buffer, positions from the file's own position
// Leaf: ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009944A0, length 90 bytes (+ int3 padding).
// Identity: Ego_r.pdb / FableWin.pdb ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z (lib_data_stream.obj); it stores table 0x0129A710.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CCharString::CCharString(const char*, long) 0x0099EBF0 for NewLine at
//   +0x04 (the text at 0x012397F8 is CR LF, length -1), operator new[] 0x00BFEB22, CAFile::GetPosition (virtual slot 7, +0x1c) on the file.
// Vtables: 0x0129A6E0 CDataOutputStream (base, stored before NewLine is built), 0x0129A710 CBufferedFileDataOutputStream.
// Shape: the body assigns in declaration order; File and BufferSize are stored before the allocation call, the two zeros come from one
//   register, FileSize from the virtual call and FilePos from it (one call, one register). The constructors of both bases (0x00993AF0,
//   0x00993E00) are expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATASTREAM_CTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR
#include "engine/CBufferedFileDataOutputStream.h"
#include "engine/CAFile.h"
void* __cdecl operator new[](unsigned int size);   // MSVCR71 import thunk 0x00BFEB22 (the lane <new> lacks it)

FABLE_FORCEINLINE CDataStream::CDataStream()
{
}

FABLE_FORCEINLINE CDataOutputStream::CDataOutputStream()
    : NewLine("\\r\\n")
{
}

CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize)
{
    File = &file;
    BufferSize = bufferSize;
    Buffer = new unsigned char[bufferSize];
    BufferDataSize = 0;
    DataStartFilePtr = 0;
    FileSize = file.GetPosition();
    FilePos = FileSize;
}
''')
# 5. CDiskFileWin32::Open throws the class CBBBFileException
edit(I+'CAFile.h',('#ifdef FABLE_RETAIL_CAFILE_CREATEDIRECTORY\n','''#ifdef FABLE_RETAIL_CAFILE_DISKFILE_OPEN
    // Opt-in (kit NE3_ROW_FAULTS_1, row 0x0099A6A0 CDiskFileWin32::Open): Ego_r.pdb / FableWin.pdb ?ConvertPathToFullPath@CAFile@@SI_NABVCWideString@@AAV2@@Z
    // (path in ecx, the full path in edx) and ?ValidatePathnameIsOnWriteableDrive@CAFile@@SIXABVCWideString@@@Z. Declarations only.
    static bool __fastcall ConvertPathToFullPath(const CWideString& path,CWideString& fullPath);         // 0x00999140
    static void __fastcall ValidatePathnameIsOnWriteableDrive(const CWideString& path);                  // 0x00999970
#endif
#ifdef FABLE_RETAIL_CAFILE_CREATEDIRECTORY
'''))
p=R+'00/99/CDiskFileWin32_Open_0099a6a0.cpp'; t=open(p).read()
def r(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:80]); t=t.replace(a,b)
i=t.index('#include "fable_compiler.h"'); j=t.index('void CDiskFileWin32::Open(')
t=t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DISKFILE_OPEN
#define FABLE_RETAIL_CAFILE_CREATEDIRECTORY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "engine/CDiskFileWin32.h"
#include "engine/CBBBFileException.h"
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* name, unsigned long access, unsigned long share, void* security, unsigned long disposition, unsigned long attributes, void* templateFile);   // 0x0143FE2C
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void* file, unsigned long* high);                                   // 0x0143FDF0
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* file, long distance, long* distanceHigh, unsigned long method);   // 0x0143FDE8
CCharString __fastcall GFIntToCharString(long value);                                  // 0x0099F830
CCharString __fastcall GFGetLastWindowsError();                                        // 0x00A5ED60
FABLE_FORCEINLINE CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type) : CExceptionBase(static_cast<const char*>(message)), Type(type) { }

'''+t[j:]
r('FILE_EXCEPTION_BAD_FILENAME','CBBBFileException::BAD_PARAMETERS'); r('FILE_EXCEPTION_CANNOT_OPEN','CBBBFileException::FILE_NOT_FOUND'); r('case FILE_ACCESS_READ_WRITE_OPEN_ALWAYS:','case FILE_ACCESS_READ_WRITE_CREATE:')
r('the generated\n//   engine/CDiskFileWin32.h flattens Pathname to its data pointer, so the typed local model of the landed 0x0099ADC0 is used.','the class and\n//   its exception come from engine/CDiskFileWin32.h, engine/CAFile.h and engine/CBBBFileException.h.')
r('(CBBBFileException, 4-byte object: the Read 0x0099A960 model)','(class CBBBFileException : CExceptionBase, 4-byte object)')
open(p,'w').write(t)
# 6. CTCWeapon::IncrementNumThingsKilled without the export order, on the shared classes
p=R+'00/5d/CTCWeapon_IncrementNumThingsKilled_005da680.cpp'
open(p,'w').write('''// CTCWeapon::IncrementNumThingsKilled(CThing* thing) -- counts a kill of this weapon when the thing is alive and carries type flag 8
// Leaf: ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA680, length 29 bytes. Leaf function.
// Identity: Ego_r.pdb / FableWin.pdb ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z; called by CThingGameObject::OnHit 0x00839940.
// Members: CThing::Dead (IsDead(), bit 0 of +0x91), CThing::ThingTypeFlags (GetTypeFlags(), +0x6C), CTCWeapon::NumThingsKilled +0x1C.
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING
#include "engine/CTCWeapon.h"
#include "engine/CThing.h"

void CTCWeapon::IncrementNumThingsKilled(CThing* thing)
{
    if (thing == 0) return;
    if (thing->IsDead()) return;
    if (!(thing->GetTypeFlags() & 0x8)) return;
    ++NumThingsKilled;
}
''')
