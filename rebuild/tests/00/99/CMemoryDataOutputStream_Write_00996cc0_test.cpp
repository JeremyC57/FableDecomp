#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "engine/CMemoryDataOutputStream.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() { if (PStringData) abort(); }
CDataStream::~CDataStream() {}
CDataOutputStream::~CDataOutputStream() {}
CMemoryDataOutputStream::CMemoryDataOutputStream() : CurrentPosition(0) {}
CMemoryDataOutputStream::~CMemoryDataOutputStream() {}
void CMemoryDataOutputStream::SetPosition(unsigned long position) {CurrentPosition = position;}
unsigned long CMemoryDataOutputStream::GetPosition() const {return CurrentPosition;}
unsigned long CMemoryDataOutputStream::GetLength() const {return Data.size();}
const void* CMemoryDataOutputStream::PeekData() const {return Data.GetAsCArray();}
void CMemoryDataOutputStream::Close() {}
template void std::vector<char>::resize(unsigned int, const char&);

int main() {
    unsigned char expected[96] = {0}, input[24];
    unsigned high = 0;
    CMemoryDataOutputStream out;
    for (unsigned step = 0; step < 300; ++step) {
        unsigned pos = (step * 29) % 65;
        int bytes = int(step % 22) - 2;
        unsigned taken = bytes > 0 ? bytes : 0;
        for (unsigned i = 0; i < taken; ++i) input[i] = (unsigned char)(step - i * 11);
        out.SetPosition(pos);
        out.CMemoryDataOutputStream::Write(input, bytes);
        if (taken) {
            memcpy(expected + pos, input, taken);
            if (pos + taken > high) high = pos + taken;
        }
        if (out.GetPosition() != pos + taken || out.GetLength() != high) return 1;
        if (high && memcmp(out.PeekData(), expected, high)) return 2;
    }
    out.SetPosition(0x7fffffff);
    out.CMemoryDataOutputStream::Write(input, 1);
    if (out.GetPosition() != 0x7fffffff || out.GetLength() != high) return 3;
    puts("00996cc0_TEST PASS");
    return 0;
}
