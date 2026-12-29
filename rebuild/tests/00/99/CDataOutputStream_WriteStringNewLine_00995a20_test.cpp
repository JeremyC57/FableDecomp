// Behaviour test for 0x00995A20 CDataOutputStream::WriteStringNewLine(const CCharString&), linked with the row's object (the test only declares the
// function): the text's characters, then those of the stream's own new-line text (+0x04), each with one virtual Write; a text without data writes
// CCharString::NullChar with length 0.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
class CCharStringData { public: char* PData; unsigned long StringLength; unsigned long DataLength; long NoRefs; };
class CCharString { public:
    CCharStringData* PStringData;
    static const char* Empty() { return &NullChar; }
protected:
    static const char NullChar;                                 // the row reads this byte's address, 0x0129AAF4 in retail
};
const char CCharString::NullChar = 0;
class CDataOutputStream { public:
    virtual ~CDataOutputStream() { }
    virtual void SetPosition(unsigned long position) = 0;       // slot 1
    virtual unsigned long GetPosition() const = 0;              // slot 2
    virtual void Close() = 0;                                   // slot 3
    virtual void Write(const void* data, long length) = 0;      // slot 4
    CCharString NewLine;                                        // +0x04
    void WriteString(const CCharString& text);
    void WriteStringNewLine(const CCharString& text);
    void WritePresizedString(const CCharString& text);
};
class CRecorder : public CDataOutputStream { public:
    int Calls, Others; const void* Data[8]; long Length[8]; unsigned long Value[8];
    void Clear() { Calls = Others = 0; }
    virtual void SetPosition(unsigned long) { ++Others; }
    virtual unsigned long GetPosition() const { return 0; }
    virtual void Close() { ++Others; }
    virtual void Write(const void* data, long length)
    {
        if (Calls < 8) { Data[Calls] = data; Length[Calls] = length; Value[Calls] = 0; if (length == 4) memcpy(&Value[Calls], data, 4); }
        ++Calls;
    }
    bool Is(int i, const void* data, long length) const { return Data[i] == data && Length[i] == length; }
};
int main()
{
    static char text[] = "Hero", other[] = "\r\n?"; CRecorder r;
    CCharStringData full = { text, 4, 32, 1 }, line = { other, 2, 32, 1 }, none = { text + 1, 0, 32, 1 }, huge = { other + 1, 0x80000001ul, 32, 1 };
    CCharString hero, newLine, null, blank, big; hero.PStringData = &full; newLine.PStringData = &line; null.PStringData = 0; blank.PStringData = &none; big.PStringData = &huge;
    r.NewLine = newLine;
    r.Clear(); r.WriteStringNewLine(hero);  CHECK(r.Calls == 2 && r.Is(0, text, 4) && r.Is(1, other, 2));
    r.Clear(); r.WriteStringNewLine(null);  CHECK(r.Calls == 2 && r.Is(0, CCharString::Empty(), 0) && r.Is(1, other, 2));
    r.Clear(); r.WriteStringNewLine(blank); CHECK(r.Calls == 2 && r.Is(0, text + 1, 0) && r.Is(1, other, 2));
    r.NewLine = null;
    r.Clear(); r.WriteStringNewLine(big);   CHECK(r.Calls == 2 && r.Is(0, other + 1, (long)0x80000001ul) && r.Is(1, CCharString::Empty(), 0));
    r.NewLine = newLine;
    CHECK(r.Others == 0 && r.NewLine.PStringData == &line && full.StringLength == 4 && full.NoRefs == 1 && strcmp(text, "Hero") == 0);
    printf("00995a20_TEST PASS\n");
    return 0;
}
