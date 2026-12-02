// CBankFileAsync::OpenFileReadWrite(const CWideString&, unsigned long, unsigned long) -- the base open, then the async flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5200, oracle length 36 bytes.
// Leaf: ?OpenFileReadWrite@CBankFileAsync@@UAEXABVCWideString@@KK@Z
// Callees: CBankFile::OpenFileReadWrite(const CWideString&, ulong, ulong) @ 0x009D1160 (qualified base call).
//
// Retail bytes:  mov eax,[esp+0Ch] ; mov edx,[esp+4] ; push esi ; mov esi,ecx ; mov ecx,[esp+0Ch] ; push eax ; push ecx ; push edx ;
//                mov ecx,esi ; call CBankFile::OpenFileReadWrite ; mov byte ptr [esi+149h],1 ; pop esi ; ret 0Ch
// The wide-string twin of OpenReadWrite @ 0x009D51D0 (RTTI name ?OpenFileReadWrite@CBankFileAsync@@UAEXABVCWideString@@KK@Z).
// Port (wfr3 C02, 2026-12-01): moved off the row-local CBankFile_Retail / CBankFileAsync models onto engine/CBankFile.h and
// engine/CBankFileAsync.h (as the landed sibling 0x009D5820), so the base call binds the 0x009D1160 self-row symbol
// ?OpenFileReadWrite@CBankFile@@UAEXABVCWideString@@KK@Z (Ego_r.pdb). DisableAsync is the retail +0x149 flag.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "fable_threaded_file.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileAsync.h"

void CBankFileAsync::OpenFileReadWrite(const CWideString& filename, unsigned long flags, unsigned long alignment)
{
    CBankFile::OpenFileReadWrite(filename, flags, alignment);
    DisableAsync = true;
}
