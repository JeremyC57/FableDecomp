// Test for 0x00C426C0 StreamReader::Open: takes the buffer and its size, goes to the start, and answers true.
#include <cstdio>
#include "/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk2/src/00c426c0.cpp"
void StreamReader::Close() { }
bool StreamReader::Read(void*, unsigned long) { return false; }

int main()
{
    int buf = 42;
    StreamReader r;
    r.m_position = 99;
    if (r.Open(&buf, 128) && r.m_pBuffer == reinterpret_cast<const unsigned char*>(&buf) && r.m_position == 0 && r.m_size == 128) {
        std::printf("SETSTREAMINPUT_OK\n");
        return 0;
    }
    std::printf("FAIL\n");
    return 1;
}
