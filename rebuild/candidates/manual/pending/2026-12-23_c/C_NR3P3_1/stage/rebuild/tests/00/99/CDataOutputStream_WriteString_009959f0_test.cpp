// Behaviour test for 0x009959F0 CDataOutputStream::WriteString(const CCharString&), linked with the row's object (the test only declares the function):
// one virtual Write with the text's own characters and its length, no prefix and no end mark; a text without data writes CCharString::NullChar, length 0.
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
    r.Clear(); r.WriteString(hero);  CHECK(r.Calls == 1 && r.Is(0, text, 4));
    r.Clear(); r.WriteString(null);  CHECK(r.Calls == 1 && r.Is(0, CCharString::Empty(), 0));
    r.Clear(); r.WriteString(blank); CHECK(r.Calls == 1 && r.Is(0, text + 1, 0));
    r.Clear(); r.WriteString(big);   CHECK(r.Calls == 1 && r.Is(0, other + 1, (long)0x80000001ul));
    CHECK(r.Others == 0 && r.NewLine.PStringData == &line && full.StringLength == 4 && full.NoRefs == 1 && strcmp(text, "Hero") == 0);
    printf("009959f0_TEST PASS\n");
    return 0;
}
