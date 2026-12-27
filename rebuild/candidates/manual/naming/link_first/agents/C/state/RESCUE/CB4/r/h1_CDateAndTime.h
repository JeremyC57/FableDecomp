#ifndef FABLE_ENGINE_CDATEANDTIME_H
#define FABLE_ENGINE_CDATEANDTIME_H
// Original Ego_r TPI and frontend destructor: trivial28-byte element.
#ifdef FABLE_RETAIL_CDATEANDTIME_TOFILETIME
#ifndef FABLE_RETAIL_WIN32_FILETIME
#define FABLE_RETAIL_WIN32_FILETIME
#endif
#include "engine/Win32Types.h"
#endif
#if defined(FABLE_RETAIL_CDATEANDTIME_SYSTEMTIME) && !defined(FABLE_RETAIL_CDATEANDTIME_CTOR)
// Retail opt-in (wf19, row 0x0055D180 CTCPhotojournalCapture::TakeQuickScreenshot): Ego_r.pdb / FableWin.pdb
// ??0CDateAndTime@@QAE@ABU_SYSTEMTIME@@@Z (retail 0x009E9A30) and ?ToFileTime@CDateAndTime@@QBE?AU_FILETIME@@XZ (retail 0x009E9D40,
// hidden result). Declarations only; the caller completes _SYSTEMTIME / _FILETIME.
struct _SYSTEMTIME; struct _FILETIME;
class CDateAndTime {protected:long Year;unsigned long Month,Day,Hour,Minute,Second,Millisecond;
#ifdef FABLE_RETAIL_CDATEANDTIME_VALID
public: bool IsValid() const; // original PDB declaration; native 0x009E9C60
#endif
public: CDateAndTime(const _SYSTEMTIME& time); _FILETIME ToFileTime() const;
#ifdef FABLE_RETAIL_PHOTOJOURNAL_CAPTION_PASS29
 CCharString ToString() const;
#endif
};
#elif !defined(FABLE_RETAIL_CDATEANDTIME_CTOR)
#ifdef FABLE_RETAIL_CDATEANDTIME_LESS
// Retail opt-in (agentC24, row 0x0058F9BC CTCInventory::OpenPCPhotojournal): Ego_r.pdb / FableWin.pdb ??MCDateAndTime@@QBE_NABV0@@Z,
// out of line in retail (0x009E9B80; reloc_bindings.tsv), the key compare of the map<CDateAndTime, CWideString> operator[] body
// (FABLE_RETAIL_STLP_MAP). Declaration only; same layout.
class CDateAndTime {protected:long Year;unsigned long Month,Day,Hour,Minute,Second,Millisecond;
#ifdef FABLE_RETAIL_CDATEANDTIME_VALID
public: bool IsValid() const; // Codex pass 22: original PDB declaration; native 0x009E9C60
#endif
public: bool operator<(const CDateAndTime& other) const;   // 0x009E9B80
};
#elif defined(FABLE_RETAIL_CDATEANDTIME_VALID)
class CDateAndTime {protected:long Year;unsigned long Month,Day,Hour,Minute,Second,Millisecond;
public: bool IsValid() const; // original PDB declaration; native 0x009E9C60
};
#else
class CDateAndTime {protected:long Year;unsigned long Month,Day,Hour,Minute,Second,Millisecond;};
#endif
#else
// Retail opt-in (row 0x00A60D40): ??0CDateAndTime@@QAE@XZ is a real out-of-line ctor (0x009E9AB0) that retail calls.
// Also chunk 2013, row 0x00597DF7 CFrontEndManager::GetSavedGameNames: vector<CDateAndTime>::resize 0x0048623F and every empty save
// slot call it. Same layout; the copy stays the implicit one.
class CDateAndTime {protected:long Year;unsigned long Month,Day,Hour,Minute,Second,Millisecond;
#ifdef FABLE_RETAIL_CDATEANDTIME_VALID
public: bool IsValid() const; // original PDB declaration; native 0x009E9C60
#endif
public: CDateAndTime();
#ifdef FABLE_RETAIL_CDATEANDTIME_INITIALISE_FILETIME
// Opt-in (C_CWADFILE_1, row 0x0099A5A0): ?Initialise@CDateAndTime@@QAEXABU_FILETIME@@@Z (Ego_r.pdb, FableWin.pdb), out of line. Declaration only.
void Initialise(const struct _FILETIME& fileTime);   // 0x009E9CB0
#endif
#ifdef FABLE_RETAIL_CDATEANDTIME_FIELDS_CTOR
// Opt-in (row 0x00995770 CDataInputStream::ReadDateAndTime): Ego_r.pdb 0x00B3BAA0, FableWin.pdb 0x0308B7F0 ??0CDateAndTime@@QAE@JKKKKKK@Z, landed at 0x009E9A70. Declaration only.
CDateAndTime(long year, unsigned long month, unsigned long day, unsigned long hour, unsigned long minute, unsigned long second, unsigned long millisecond);
#endif
#ifdef FABLE_RETAIL_CDATEANDTIME_EQUALS
bool operator==(const CDateAndTime& other) const;   // 0x009E9AD0 (row 0x0071D3B0; declaration only)
#endif
#ifdef FABLE_RETAIL_WAD_ADD_FILE_PASS24
bool operator!=(const CDateAndTime& other) const;
#endif
#ifdef FABLE_RETAIL_CDATEANDTIME_TOFILETIME
// Nested opt-in (chunk 2013, row 0x00595CC1): Ego_r.pdb / FableWin.pdb ?ToFileTime@CDateAndTime@@QBE?AU_FILETIME@@XZ, out of line in
// retail (0x009E9D40; reloc_bindings.tsv, bound by the landed 0x0047EEE4; hidden result slot pushed at 0x00595DBA).
_FILETIME ToFileTime() const;   // 0x009E9D40
#endif
};
#endif
#endif
