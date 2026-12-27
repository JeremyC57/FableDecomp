// CScreenMessage::GetText() const -- the message text to display: a copy of Text with a leading "(HC)" marker stripped, cut to the number of characters revealed so far
// Leaf: ?GetText@CScreenMessage@NPlayerGui@@QBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004380A0, length 269 bytes (`ret 4`: the CWideString result by hidden pointer).
// Callees: CWideString copy ctor @ 0x0099B720, CCharString(const char*, long) @ 0x0099EBF0 ("(HC)" @ 0x0123172C),
// CWideString::ToCharString @ 0x0099B2C0, strncmp (MSVCR71 import thunk 0x00BFEAF8), ~CCharString @ 0x0099EAE0,
// CWideString::GetLength @ 0x0099B220, CCharString::GetSubString(unsigned long, unsigned long) @ 0x0099EC70,
// CCharString::ToWideString @ 0x0099E480, CWideString::operator= @ 0x0099B7D0, ~CWideString @ 0x0099B510,
// CWideString::SetLength @ 0x0099BC50. The empty string is 0x0129AAF4.
// Layout: Ego_r.pdb CScreenMessage: Text +0 (CWideString), FramesToShowFor +4, NumberOfCharactersShowing +8, LinesInText +0xc
// (as the landed CScreenMessage::Update 0x00438770).
// Shape: the prefix test is an inline CCharString member on the converted temporary (the prefix's text and length read with
// ONE null test, null case first, the temporary's text through a null-first accessor) returning `strncmp(..) ? false :
// true` (`neg ; sbb bl,bl ; inc bl`); the prefix literal lives in its own block so its destructor runs right after the
// temporary's; the strip is one chained expression (GetLength evaluated first, right to left); the clamp reads the count
// before the length call; the result is a copy of the local (no NRVO).
#include <string.h>


class CWideString;
class CCharStringData { public:
    const char*   Chars;                             // +0
    unsigned long Length;                            // +4
};
class CCharString {
protected:
    static const char NullChar;                        // 0x0129AAF4
public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length);      // 0x0099EBF0
    ~CCharString();                                  // 0x0099EAE0
    CCharString GetSubString(unsigned long start, unsigned long count) const;   // 0x0099EC70
    CWideString ToWideString() const;                // 0x0099E480
    const char* GetCharPtr() const { return PStringData == 0 ? &NullChar : PStringData->Chars; }
    bool BeginsWith(const CCharString& prefix) const
    {
        const char*   prefixText;
        unsigned long prefixLength;
        if (prefix.PStringData == 0) {
            prefixLength = 0;
            prefixText = &NullChar;
        }
        else {
            prefixLength = prefix.PStringData->Length;
            prefixText = prefix.PStringData->Chars;
        }
        return strncmp(GetCharPtr(), prefixText, prefixLength) ? false : true;
    }
};

class CWideString {
public:
    CCharString ToCharString() const;   // 0x0099B2C0 (Ego_r.pdb ?ToCharString@CWideString@@QBE?AVCCharString@@XZ)
private: public:
    void* m_pData;
    CWideString(const CWideString& other);           // 0x0099B720
    ~CWideString();                                  // 0x0099B510
    const CWideString& operator=(const CWideString& other);   // 0x0099B7D0
    long GetLength() const;                          // 0x0099B220
    void SetLength(long length);                     // 0x0099BC50
};

// Naming (N3 S1_NST1): Ego_r + FableWin nest CScreenMessage in namespace NPlayerGui (player_gui.obj; engine/CPlayerGui.h forward declares
// NPlayerGui::CScreenMessage); the row keeps its local layout model.
namespace NPlayerGui {
class CScreenMessage {
public:
    CWideString GetText() const;
private:
    CWideString Text;                                // +0x00
    long        FramesToShowFor;                     // +0x04
    long        NumberOfCharactersShowing;           // +0x08
    long        LinesInText;                         // +0x0C
};
}

// ?GetText@CScreenMessage@NPlayerGui@@QBE?AVCWideString@@XZ
CWideString NPlayerGui::CScreenMessage::GetText() const
{
    CWideString text(Text);
    bool hasPrefix;
    {
        CCharString prefix("(HC)", -1);
        hasPrefix = ((CWideString*)&text)->ToCharString().BeginsWith(prefix);
    }
    if (hasPrefix)
        text = ((CWideString*)&Text)->ToCharString().GetSubString(4, Text.GetLength()).ToWideString();
    if (NumberOfCharactersShowing < text.GetLength())
        text.SetLength(NumberOfCharactersShowing);
    return text;
}