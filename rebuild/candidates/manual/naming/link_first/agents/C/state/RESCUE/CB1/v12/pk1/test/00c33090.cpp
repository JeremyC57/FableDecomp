// Behaviour test for 0x00c33090 CForwardingAudioFile::GetUnitSize: the wrapped file's read unit: forwards to the file object's GetUnitSize (+4, slot 2)
// Self-contained: a recording file object stands in for the wrapped outside file.
#include <stdio.h>

class CUnprovenFileObject_012b4f60 {
public:
    int last; bool result; unsigned long size, count, unit; long unused; void *a, *b, *c, *d;
    CUnprovenFileObject_012b4f60() : last(-1), result(false), size(0), count(0), unit(0), unused(0), a(0), b(0), c(0), d(0) { }
    virtual bool GetSize(unsigned long* s) { last = 0; *s = size; return result; }
    virtual bool Read(unsigned long n, long u, void* pa, void* pb, void* pc, void* pd) { last = 1; count = n; unused = u; a = pa; b = pb; c = pc; d = pd; return result; }
    virtual unsigned long GetUnitSize() { last = 2; return unit; }
    virtual void Close() { last = 3; }
    virtual ~CUnprovenFileObject_012b4f60() { }
};

class CForwardingAudioFile {
public:
    explicit CForwardingAudioFile(CUnprovenFileObject_012b4f60* file) : m_pFile(file), m_pOwner(0) { }
    virtual ~CForwardingAudioFile() { }
    virtual unsigned long GetUnitSize();
    CUnprovenFileObject_012b4f60* m_pFile;
    void* m_pOwner;
};

unsigned long CForwardingAudioFile::GetUnitSize()
{
    return m_pFile->GetUnitSize();
}

int main()
{
    int ok = 1;
    CUnprovenFileObject_012b4f60 file;
    CForwardingAudioFile h(&file);
    file.unit = 2048;
    if (h.GetUnitSize() != 2048 || file.last != 2) ok = 0;
    if (!ok) { printf("00c33090_TEST FAIL\n"); return 1; }
    printf("00c33090_TEST PASS\n");
    return 0;
}