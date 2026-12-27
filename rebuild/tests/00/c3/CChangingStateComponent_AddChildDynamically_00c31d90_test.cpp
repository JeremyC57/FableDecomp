// Behaviour test for 00c31d90: PKCAutoFile::~PKCAutoFile -- closes the held file once; does nothing without a file; neither clears the pointer nor deletes the file
#include <cstdio>
#include "../src/compiled/00/c3/CChangingStateComponent_AddChildDynamically_00c31d90.cpp"   // the row's own code

static int g_closed = 0, g_other = 0, g_deleted = 0;
CAudioFile::~CAudioFile() { ++g_deleted; }
class CTestFile : public CAudioFile {
public:
    virtual bool GetSize(unsigned long*) { ++g_other; return false; }
    virtual bool Read(unsigned long, long, void*, void*, void*, void*) { ++g_other; return false; }
    virtual unsigned long GetUnitSize() { ++g_other; return 0; }
    virtual void Close() { ++g_closed; }
};
PKCAutoFile::PKCAutoFile(CAudioFile* file) : m_pFile(file) { }

int main()
{
    CTestFile file;
    bool ok;
    { PKCAutoFile none(0); }
    ok = g_closed == 0;
    { PKCAutoFile holder(&file); ok = ok && g_closed == 0; }
    ok = ok && g_closed == 1;
    PKCAutoFile kept(&file);
    kept.PKCAutoFile::~PKCAutoFile();
    ok = ok && g_closed == 2 && kept.m_pFile == &file && g_other == 0 && g_deleted == 0;
    kept.m_pFile = 0;   // kept is destroyed again at the end of main
    if (!ok) { std::printf("00c31d90_TEST FAIL\n"); return 1; }
    std::printf("00c31d90_TEST PASS\n");
    return 0;
}
