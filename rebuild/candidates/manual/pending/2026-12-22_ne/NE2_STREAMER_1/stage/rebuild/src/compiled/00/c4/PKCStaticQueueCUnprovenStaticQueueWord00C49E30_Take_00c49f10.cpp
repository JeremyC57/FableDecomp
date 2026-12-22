// PKCStaticQueue<CCodaFrame*>::Pop() -- slot 0: an empty queue is traced (PKCStaticQueue.h line 67); take the oldest item and count it off.
// Leaf: ?Pop@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEPAVCCodaFrame@@XZ
// Flags: /EHsc
// Class: PKCStaticQueue<CCodaFrame*> of libpk/PKCStaticQueue.h, table 0x012B80C8; descriptive (no PDB covers libpk).
// Calls OldestIndex 0x00C49FE0.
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

template<class T> __declspec(noinline) int PKCStaticQueue<T>::OldestIndex()      // the row of this function is 0x00C49FE0
{
    int index = (int)(m_writeIndex - m_used);
    if (index < 0)
        index += m_capacity;
    return index;
}

template<class T> T PKCStaticQueue<T>::Pop()
{
    if (!m_used) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h" << "(" << 67L << ") : " << "Nothing in this queue - you should have checked first!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    int index = OldestIndex();
    --m_used;
    return m_pSlots[index];
}

template CCodaFrame* PKCStaticQueue<CCodaFrame*>::Pop();
