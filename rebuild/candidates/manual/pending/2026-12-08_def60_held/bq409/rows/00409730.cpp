// 00409730 CUserProfileManager::VerifySignature -- statements, scopes and local names from FableWin.pdb / FableWin 0x018847A0
// Flags: /GS
// Leaf: ?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z
// Inferred: `const bool GUseSaveGameSignatures = true;` -- the statement and the name are FableWin's (0x01884838, FableWin.pdb + Ego_d
//   ?GUseSaveGameSignatures@@3_NA); that the release build saw a true constant is inferred (Ego_r has no such symbol, retail never reads it).
//   Required by the bytes: without it the best form is 1152 v 1078 (the in-loop return expands ~CDiskFileWin32 instead of joining 0x00409B34).
// DEF60 bq409 (B's question): retail 0x004098E7 calls CArray<char>(unsigned) 0x00411910 (FableWin 0x01884954 calls ??0?$CArray@D@@QAE@I@Z),
//   so the constructor is called out of line, declared only (no 19-byte wrapper copy in this object any more).
// FableWin tests GUseSaveGameSignatures after the length check (0x01884838 `movzx eax,byte ptr [?GUseSaveGameSignatures@@3_NA]`,
// `if (!GUseSaveGameSignatures) return true; else { ... }`: the dead `jmp 0x01884BF3` after the return is the else). It is a writable
// global only in the debug builds (FableWin.pdb ?GUseSaveGameSignatures@@3_NA, Ego_d PUB32); Ego_r.pdb has no such symbol and retail
// never reads it, so the release build saw a true constant. Spelling the statement (VC7.1 folds it) is what puts the shared
// `return false` block (0x00409B34) after the loop with ~CDiskFileWin32 called, not expanded, at the in-loop return.
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY        // no header-implicit ~CAFile copy (NEQ to the folded 0x0099A300); retail calls 0x0099A300
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE   // DEF60 bq409: retail calls CArray<char>(unsigned) 0x00411910 out of line (FableWin twin calls ??0?$CArray@D@@QAE@I@Z)
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CFileDataInputStream.h"
#include "engine/CArray.h"
#include "engine/CCRC.h"
#include "fable_user_profile.h"
#include <string.h>
#pragma intrinsic(memcmp)

const bool GUseSaveGameSignatures = true;           // FableWin.pdb / Ego_d ?GUseSaveGameSignatures@@3_NA (debug global; constant in release)

bool CUserProfileManager::VerifySignature(const CWideString& path_name)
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