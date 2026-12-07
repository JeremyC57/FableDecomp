// NAnimationEvents::CManager::SaveBinary(const CWideString& fileName) -- serialise every animation's extra event list (animation id, event count, then each event's index, two flag bits and time) into a memory stream and write it to a new disk file
// Leaf: ?SaveBinary@CManager@NAnimationEvents@@AAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F92A0, length 390 bytes (padded to 400), `ret 4`.
// Ego_r.pdb 0x0071E920 / FableWin.pdb 0x023F9650: `?SaveBinary@CManager@NAnimationEvents@@AAEXABVCWideString@@@Z`.
// Port (agent BEH54, 2026-12-07): onto the shared headers. The row-local CMemoryDataOutputStream (non-virtual made-up
//   ??1CMemoryDataOutputStream@@QAE@XZ), CDataOutputStream, CDiskFileWin32, CWideString and CManager models are gone; the stream is the
//   polymorphic retail class (engine/CMemoryDataOutputStream.h), destroyed in place through the PDB ??1CMemoryDataOutputStream@@UAE@XZ
//   (0x00996B30, Ego_r + FableWin). Source shape from FableWin's debug body 0x023F9650: an index loop over AnimToExtraEventsMap
//   (CVectorMap = CArray of pair<unsigned long, CSmallVector<CEvent,32> >: size() / operator[]), CSmallVector size() / operator[],
//   WriteSLONG / WriteULONG / WriteEBOOL / WriteFloat, then CDiskFileWin32(name, FILE_ACCESS_CREATE, 2).Write(PeekData(), GetLength(), 0).
// Callees: CMemoryDataOutputStream ctor 0x00996AF0 / dtor 0x00996B30, CDataOutputStream::WriteSLONG 0x00993EB0, WriteULONG 0x00993EA0,
//   WriteEBOOL 0x00993E30, WriteFloat 0x00993EE0, CMemoryDataOutputStream::GetLength 0x00994B40 / PeekData 0x00995E70,
//   CDiskFileWin32 ctor 0x0099AD80 / Write 0x0099AA90 and the inlined ~CDiskFileWin32 (vtable 0x0122D06C, Close 0x0099A920,
//   ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300).
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataOutputStream.h"

void NAnimationEvents::CManager::SaveBinary(const CWideString& fileName)
{
    CMemoryDataOutputStream stream;
    stream.WriteSLONG(AnimToExtraEventsMap.size());
    for (unsigned long i = 0; i < AnimToExtraEventsMap.size(); ++i) {
        stream.WriteSLONG(AnimToExtraEventsMap[i].first);
        const CSmallVector<CEvent, 32>& events = AnimToExtraEventsMap[i].second;
        stream.WriteSLONG(events.size());
        for (long j = 0; j < events.size(); ++j) {
            stream.WriteULONG(events[j].Index);
            stream.WriteEBOOL(events[j].ExternallyImported == 1);
            stream.WriteEBOOL(events[j].StopEvent == 1);
            stream.WriteFloat(events[j].Time);
        }
    }
    CDiskFileWin32 file(fileName, FILE_ACCESS_CREATE, 2);
    file.Write(stream.PeekData(), stream.GetLength(), 0);
}
