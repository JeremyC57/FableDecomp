// Behaviour test for CBufferedFileDataOutputStream::Write (0x00994870); runs the row's own code over a file of its own (slot 4 writes, slot 5 seeks) and a
// buffer of 8 bytes: small blocks stay in the buffer, a full or left buffer is flushed first, a block over the buffer's size goes to the file.
#include "../src/compiled/00/99/CBufferedFileDataOutputStream_Write_00994870.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
static unsigned char g_data[256]; static long g_at, g_flushes, g_others, g_seeks, g_process;
struct SFile {
    virtual long Slot0() { return ++g_others; } virtual long Slot1() { return ++g_others; } virtual long Slot2() { return ++g_others; } virtual long Slot3() { return ++g_others; }
    virtual void Slot4(const void* from, long size, void* process) { std::memcpy(g_data + g_at, from, size); g_at += size; if (process) ++g_process; }
    virtual void Slot5(long at) { g_at = at; ++g_seeks; }
};
void CBufferedFileDataOutputStream::Flush()                 // what the row of 0x00994520 does
{
    ++g_flushes;
    if (BufferDataSize > 0) { File->SetPosition(DataStartFilePtr); File->Write(Buffer, BufferDataSize, 0); File->SetPosition(FileSize); BufferDataSize = 0; }
    DataStartFilePtr = FilePos;
}
#define CHECK(x) if (!(x)) { std::printf("00994870 FAIL: %s\n", #x); return 1; }
#define WRITE(t, n) s.CBufferedFileDataOutputStream::Write(t, n)
int main()
{
    static long object[9]; static unsigned char buffer[12]; SFile file; CBufferedFileDataOutputStream& s = reinterpret_cast<CBufferedFileDataOutputStream&>(object);
    s.File = reinterpret_cast<CAFile*>(&file); s.Buffer = buffer; s.BufferSize = 8;
    WRITE("abcd", 4); WRITE("efgh", 4);
    CHECK(g_flushes == 0 && s.BufferDataSize == 8 && s.FilePos == 8 && s.FileSize == 8 && g_seeks == 0 && std::memcmp(buffer, "abcdefgh\0", 9) == 0);
    WRITE("ij", 2);                                         // no room: flushed first
    CHECK(g_flushes == 1 && s.DataStartFilePtr == 8 && s.BufferDataSize == 2 && s.FilePos == 10 && s.FileSize == 10);
    WRITE("0123456789", 10);                                // over the buffer's size: flushed, then to the file at the position
    CHECK(g_flushes == 2 && s.FilePos == 20 && s.FileSize == 20 && g_at == 20 && s.BufferDataSize == 0 && std::memcmp(g_data, "abcdefghij0123456789", 21) == 0);
    s.FilePos = 2; WRITE("XYZXYZXYZ", 9);                   // the same inside the file: its size stays and the file is left at its end
    CHECK(g_flushes == 3 && s.FilePos == 11 && s.FileSize == 20 && g_at == 20 && std::memcmp(g_data, "abXYZXYZXYZ123456789", 21) == 0);
    s.FilePos = s.DataStartFilePtr = 4; s.BufferDataSize = 0; WRITE("mnop", 4); s.FilePos = 5; WRITE("Q", 1);   // overwrite in the buffer: its size stays
    CHECK(g_flushes == 3 && s.BufferDataSize == 4 && s.FilePos == 6 && s.FileSize == 20 && std::memcmp(buffer, "mQop", 4) == 0);
    s.FilePos = 3; WRITE("R", 1);                           // before the buffer's start: flushed first
    CHECK(g_flushes == 4 && s.DataStartFilePtr == 3 && s.BufferDataSize == 1 && buffer[0] == 'R' && s.FilePos == 4 && std::memcmp(g_data + 4, "mQop", 4) == 0);
    s.FilePos = 6; WRITE("S", 1);                           // a gap behind the buffered bytes: flushed first
    CHECK(g_flushes == 5 && s.DataStartFilePtr == 6 && s.BufferDataSize == 1 && buffer[0] == 'S' && g_data[3] == 'R');
    s.FilePos = s.DataStartFilePtr = 0; s.BufferDataSize = 0; WRITE("12345678", 8);                              // exactly the buffer's size: buffered
    CHECK(g_flushes == 5 && s.BufferDataSize == 8 && g_others == 0 && g_process == 0);
    std::printf("00994870_TEST PASS\n");
    return 0;
}
