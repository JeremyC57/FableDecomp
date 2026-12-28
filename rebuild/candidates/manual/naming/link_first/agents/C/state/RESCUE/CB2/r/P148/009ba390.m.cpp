// CStringParser::ReadLineAsString() -- returns the text from the cursor through the end of the line and its newline characters (the cursor moves past them), or an empty string when the cursor is at the end of the text
// Leaf: ReadLineAsString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BA390, 71 bytes (+9 int3 padding). Callees:
// CStringParser::SkipPastNewline @ 0x009B9D70 (long), CCharString::CCharString(const char*, long) @ 0x0099EBF0.
// Layout: retail CStringParser is 0x28 bytes, not the PDB's 0x30 (engine/CStringParser.h): the comment list is ONE word
// here (head pointer, 16-byte self-linked head node) where the PDB has 12 bytes, so ErrorCallback sits at +0x18 and
// CursorPos (InQuotes, StringPos, Line) at +0x1C. The header disagrees with the bytes, so the class is modelled locally
// with the PDB member names (CBase root with the vtable 0x0122D874).
// Shape: the result is returned through the hidden pointer; the start is String + StringPos taken before the skip; `this`
// stays in ecx across SkipPastNewline because the callee's body is in the same TU (callee register-usage knowledge).
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E

class CBase {
public:
    CBase();                                       // 0x0099A2D0
    virtual ~CBase();
};

class CCharStringData { public:
    char*         PData;                           // +0x0
    unsigned long Length;                          // +0x4
};
extern char g_emptyLiteral_0129aaf4[];             // 0x0129AAF4: ""

class CCharString {
public:
    CCharStringData* PStringData;
    CCharString();                                 // 0x0099E4B0
    CCharString(const CCharString& other);         // 0x0099EC30
    CCharString(const char* text, long length);    // 0x0099EBF0 (-1 = strlen)
    ~CCharString();                                // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    char* GetString() const { return PStringData == 0 ? g_emptyLiteral_0129aaf4 : PStringData->PData; }
};

struct CStringParserCommentList {                  // retail list<CStringParserCommentBoundaries>: the head pointer only
    struct SNode { SNode* Next; SNode* Prev; char* PStart; char* PEnd; };
    SNode* m_pHead;
    CStringParserCommentList() : m_pHead(0)
    {
        SNode* node = (SNode*)malloc(sizeof(SNode));
        node->Next = node;
        node->Prev = node;
        m_pHead = node;
    }
    CStringParserCommentList(const CStringParserCommentList& other);   // 0x00463871
};

struct CCursorPos {
    bool          InQuotes;                        // +0x0
    unsigned long StringPos;                       // +0x4
    unsigned long Line;                            // +0x8
};

class CParsedItem;
typedef void (*TStringParserErrorCallback)(CCharString* message);

class CStringParser : public CBase {               // vtable 0x0122D874
public:
    char*                      String;             // +0x04
    unsigned long              BaseLineOffset;     // +0x08
    CCharString                Filename;           // +0x0C
    CCharString                TempCharString;     // +0x10
    CStringParserCommentList   Comments;           // +0x14
    TStringParserErrorCallback ErrorCallback;      // +0x18
    CCursorPos                 CursorPos;          // +0x1C
    long SkipPastNewline();                        // 0x009B9D70
    CCharString ReadLineAsString();
};

// Same-TU body of CStringParser::SkipPastNewline @ 0x009B9D70 (retail's TU;

long CStringParser::SkipPastNewline()
{
    const char* pstring_start = GetStringPos() + String;
    const char* pstring_end = GetStringPos() + String;
    if (false) {} else for (; *pstring_end; ++pstring_end) {
        if (*pstring_end == '\n' || *pstring_end == '\r') {
            while (*pstring_end == '\n' || *pstring_end == '\r')
                ++pstring_end;
            break;
        }
    }
    long no_chars_skipped = pstring_end - pstring_start;
    MoveStringPos(no_chars_skipped);
    return no_chars_skipped;
}

CCharString CStringParser::ReadLineAsString()
{
    char* start = String + CursorPos.StringPos;
    if (SkipPastNewline())
        return CCharString(start, String + CursorPos.StringPos - start);
    return CCharString("", -1);
}