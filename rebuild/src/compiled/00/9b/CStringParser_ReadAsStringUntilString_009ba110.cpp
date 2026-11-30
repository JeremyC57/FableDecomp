// CStringParser::ReadAsStringUntilString  (0x009ba110)
// Leaf: ?ReadAsStringUntilString@CStringParser@@QAE_NABVCCharString@@AAVCParsedItem@@@Z
// NF543 (2026-11-30; item 2, NF542 screen: a text definer of the new self, see the compiled census): the self ?ReadAsStringUntilString@CStringParser@@QAE_NPAVCCharString@@PAVCParsedItem@@@Z respelled to the Ego_r.pdb / FableWin.pdb
//   spelling ?ReadAsStringUntilString@CStringParser@@QAE_NABVCCharString@@AAVCParsedItem@@@Z (pointers -> references, the terminator const; R489-3: never null-tested); engine/CStringParser.h
//   declares it so. Old spelling bound by this row only (tracker rec).
//
// Scans the parser's buffer (starting at m_pos within m_buffer) for a
// matching terminator/substring using SkipUntilString (updates m_pos
// on success). If found, builds a temporary CCharString slice spanning the
// consumed bytes [oldPos, newPos), assigns it into item->value, marks
// item->type = 2 (string), and returns true. If not found, returns false.

class CCharString
{
public:
    CCharString() : data(0) {}
    CCharString(const char* text, long length);
    ~CCharString();
    const CCharString& operator=(const CCharString& rhs);

    void* data;
};

class CParsedItem
{ public:
    long type;         // +0x00
    long m_pad0;        // +0x04
    CCharString value; // +0x08 (embedded)
};

class CStringParser
{
public:
    bool SkipUntilString(const CCharString& s);       // 0x009B9A20 ?SkipUntilString@CStringParser@@QAE_NABVCCharString@@@Z (Ego_r / FableWin; self row Leaf)
    bool ReadAsStringUntilString(const CCharString& terminator, CParsedItem& item);

    long m_unk0;    // +0x00
    long m_pos;     // +0x04
    // ... unrelated fields between +0x08 and +0x20 not needed here.
    long m_pad[6];  // +0x08 .. +0x1f
    char* m_buffer; // +0x20
};

bool CStringParser::ReadAsStringUntilString(const CCharString& terminator, CParsedItem& item)
{
    char* scanStart = m_buffer + m_pos;

    if (SkipUntilString(terminator))
    {
        long matchLen = (m_pos + (long)m_buffer) - (long)scanStart;

        CCharString slice(scanStart, matchLen);
        item.value = slice;
        item.type = 2;
        return true;
    }
    return false;
}