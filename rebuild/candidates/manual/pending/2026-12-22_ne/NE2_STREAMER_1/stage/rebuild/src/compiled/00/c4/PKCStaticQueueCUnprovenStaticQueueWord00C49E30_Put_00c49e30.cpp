// PKCStaticQueue<CCodaFrame*>::Push(item) -- slot 1: a full queue is traced (PKCStaticQueue.h line 57); store the item at the write index, step the index around the capacity, return the new count.
// Leaf: ?Push@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEJPBQAVCCodaFrame@@@Z
// Flags: /EHsc
// Class: PKCStaticQueue<CCodaFrame*> of libpk/PKCStaticQueue.h, table 0x012B80C8; descriptive (no PDB covers libpk).
// The same body for a file request is the landed 0x00C1AEC0.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;            // 0x0143BB2C
extern char* _afxPchNil;                         // 0x0139C900
class CString {                                  // libpk's string: one word
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                                  // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);  // 0x00C0DF00
};
struct CDebugBreak { CDebugBreak(); };           // 0x00C16750

template<class T> long PKCStaticQueue<T>::Push(const T* item)
{
    if (m_used >= m_capacity) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h" << "(" << 57L << ") : " << "This queue is full!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    m_pSlots[m_writeIndex] = *item;
    m_writeIndex = (m_writeIndex + 1) % m_capacity;
    return ++m_used;
}

template long PKCStaticQueue<CCodaFrame*>::Push(CCodaFrame* const*);
