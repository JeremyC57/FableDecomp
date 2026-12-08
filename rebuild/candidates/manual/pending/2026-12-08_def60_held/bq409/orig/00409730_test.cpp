// Behaviour test for CUserProfileManager::VerifySignature @ 0x00409730: a profile ("FablePro") or save ("FableSav", version
// 0x2165) passes only when the CRC of the signed block matches, the file is padded to max(0x4000 / 0x4B000, block end) and
// every pad byte is ' ' (profile) or 0 (save). The body below is the row's, over in-memory stand-ins for the file classes.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static unsigned char g_file[0x50000];
static long g_file_length;
static bool g_exists;

class CWideString { public: const char* Text; CWideString(const char* text) : Text(text) {} };
enum FileAccessType { FILE_ACCESS_READ_WRITE = 2 };
class CAFile { public:
    static bool PathExists(const CWideString&) { return g_exists; }
    static bool IsPathFile(const CWideString&) { return g_exists; }
};
class CDiskFileWin32 { public:
    long Position;
    CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) : Position(0) {}
    long GetLength() const { return g_file_length; }
    void Read(void* dst, long size, void*) { memcpy(dst, g_file + Position, size); Position += size; }
};
class CFileDataInputStream { public:
    unsigned long StreamPos;
    CFileDataInputStream(CDiskFileWin32& file, unsigned long) : StreamPos(file.Position) {}   // continues from the file position
    void Read(void* dst, long size) { memcpy(dst, g_file + StreamPos, size); StreamPos += size; }
    unsigned long ReadULONG() { unsigned long v; Read(&v, 4); return v; }
    void SetPosition(unsigned long pos) { StreamPos = pos; }
    unsigned long GetPosition() const { return StreamPos; }
};
template<class T> class CArray { public:
    T* Data;
    explicit CArray(unsigned long size) : Data((T*)malloc(size ? size : 1)) {}
    ~CArray() { free(Data); }
    void resize(unsigned long size) { Data = (T*)realloc(Data, size); }
    T* GetAsCArray() { return Data; }
};
class CCRC { public:
    static unsigned long Calc(unsigned long crc, const void* data, unsigned long length) {
        const unsigned char* bytes = (const unsigned char*)data;
        for (unsigned long i = 0; i < length; ++i) {
            unsigned long x = (crc ^ bytes[i]) & 0xFF;
            for (int k = 0; k < 8; ++k) x = (x & 1) ? (x >> 1) ^ 0xEDB88320UL : x >> 1;
            crc = (crc >> 8) ^ x;
        }
        return crc;
    }
};
const bool GUseSaveGameSignatures = true;

static bool VerifySignature(const CWideString& path_name)
{
    if (!CAFile::PathExists(path_name) || !CAFile::IsPathFile(path_name))
        return false;
    CDiskFileWin32 file(path_name, FILE_ACCESS_READ_WRITE, 2);
    if (file.GetLength() < 16)
        return false;
    if (!GUseSaveGameSignatures)
        return true;
    else {
        char header[8];
        file.Read(header, 8, 0);
        bool binary_profile = memcmp(header, "FablePro", 8) == 0;
        bool binary_savegame = memcmp(header, "FableSav", 8) == 0;
        if (binary_profile || binary_savegame) {
            CFileDataInputStream file_is(file, 0x4000);
            unsigned long version = file_is.ReadULONG();
            if (binary_savegame && version != 0x2165)
                return false;
            unsigned long file_size = file_is.ReadULONG();
            unsigned long min_extra_size = 4;
            if (file_size + min_extra_size <= (unsigned long)file.GetLength()) {
                CArray<char> save_data(file_size);
                file_is.SetPosition(0);
                file_is.Read(save_data.GetAsCArray(), file_size);
                unsigned long saved_crc = file_is.ReadULONG();
                unsigned long actual_crc = CCRC::Calc(0, save_data.GetAsCArray(), file_size);
                if (actual_crc != saved_crc)
                    return false;
                unsigned long correct_size = binary_profile ? 0x4000 : 0x4B000;
                if (correct_size < file_is.GetPosition())
                    correct_size = file_is.GetPosition();
                if ((unsigned long)file.GetLength() != correct_size)
                    return false;
                char padding_char = binary_profile ? ' ' : 0;
                long remaining_bytes = correct_size - file_is.GetPosition();
                const long buffer_size = 0x4000;
                save_data.resize(buffer_size);
                while (remaining_bytes > 0) {
                    long read_size = remaining_bytes > buffer_size ? buffer_size : remaining_bytes;
                    char* data = save_data.GetAsCArray();
                    file_is.Read(data, read_size);
                    for (long c_char = 0; c_char < read_size; ++c_char) {
                        if (data[c_char] != padding_char)
                            return false;
                    }
                    remaining_bytes -= read_size;
                }
                return true;
            }
            return false;
        }
    }
    return false;
}

// Build a signed file: tag, version, block size (the block is tag..payload), CRC, then pad to the given total.
static void Build(const char* tag, unsigned long version, unsigned long payload, unsigned long total, unsigned char pad)
{
    memset(g_file, 0x5A, sizeof(g_file));
    memcpy(g_file, tag, 8);
    unsigned long block = 16 + payload;
    memcpy(g_file + 8, &version, 4);
    memcpy(g_file + 12, &block, 4);
    for (unsigned long i = 0; i < payload; ++i) g_file[16 + i] = (unsigned char)(i * 7 + 3);
    unsigned long crc = CCRC::Calc(0, g_file, block);
    memcpy(g_file + block, &crc, 4);
    memset(g_file + block + 4, pad, total - block - 4);
    g_file_length = (long)total;
    g_exists = true;
}

int main()
{
    CWideString path("x");
    int fails = 0;
#define CHECK(e, want) do { bool got = (e); if (got != (want)) { printf("FAIL line %d\n", __LINE__); ++fails; } } while (0)
    Build("FablePro", 1, 100, 0x4000, ' ');           CHECK(VerifySignature(path), true);
    Build("FableSav", 0x2165, 5000, 0x4B000, 0);       CHECK(VerifySignature(path), true);
    Build("FableSav", 0x2164, 5000, 0x4B000, 0);       CHECK(VerifySignature(path), false);   // save version
    Build("FablePro", 7, 100, 0x4000, 0);              CHECK(VerifySignature(path), false);   // profile pads with ' '
    Build("FablePro", 1, 100, 0x4000, ' '); g_file[0x3FFF] = 'x'; CHECK(VerifySignature(path), false);   // last pad byte
    Build("FablePro", 1, 100, 0x4000, ' '); g_file[20] ^= 1;       CHECK(VerifySignature(path), false);   // CRC
    Build("FablePro", 1, 100, 0x4000, ' '); g_file_length = 0x3FF0; CHECK(VerifySignature(path), false);  // size
    Build("FablePro", 1, 0x5000, 0x5000 + 20, ' ');    CHECK(VerifySignature(path), true);    // block past 0x4000
    Build("FableXXX", 1, 100, 0x4000, ' ');            CHECK(VerifySignature(path), false);   // tag
    Build("FablePro", 1, 100, 0x4000, ' '); g_file_length = 12;     CHECK(VerifySignature(path), false);  // short
    Build("FablePro", 1, 100, 0x4000, ' '); g_exists = false;       CHECK(VerifySignature(path), false);  // missing
    if (fails == 0)
        printf("00409730_TEST PASS\n");
    return fails;
}