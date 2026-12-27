"""edit_misc.py"""
exec(open(__import__('os').environ['KEEP']+'/VARS_1/edit_engine.py').read().split('ENV=')[0])
ed('00a62c90',("""#include <string.h>

extern unsigned long PackedBitMasks[33];   // 0x013979E8, mask for each bit count

""","""#define FABLE_RETAIL_CPACKEDUINTARRAY_CALCULATEBIAS
#define FABLE_RETAIL_CPACKEDUINTARRAY_PACKARRAY
#include "engine/CPackedUIntArray.h"

"""),("""struct CPackedUIntArray {
    unsigned long* PackedInts;              // +0x00
    unsigned long  Size;                    // +0x04
    unsigned char  Bits;                    // +0x08
    unsigned long  Bias;                    // +0x0c
    private:
    void PackArray(const void* data, unsigned long bits, long stride, unsigned long words);
    public:
};

""",""),("PackedBitMasks[bits]","BitMasks[bits]"),("""        if (bytes == 4)
            value = *(const unsigned long*)p;
        else if (bytes > 0)
            memcpy(&value, p, bytes);
""","""        ReadNBytes(value, p, bytes);
"""),("PackedBitMasks[33] @ 0x013979E8 (named as in the landed CountBits 0x00A62B70)","CPackedUIntArray::BitMasks @ 0x013979E8 (Ego_r.pdb, FableWin.pdb ?BitMasks@CPackedUIntArray@@0PAKA)"))
ed('00401fe0',("""class CCharStringData { public:
    const char*   Text;                     // +0x00
    unsigned long Length;                   // +0x04
};
class CCharString {
public:
    CCharStringData* PStringData;           // +0x00
    ~CCharString();                         // 0x0099EAE0
    const char* GetString() const { return PStringData == 0 ? "" : PStringData->Text; }
};
class CWideString {
public:
    CCharString ToCharString() const;   // 0x0099B2C0 (Ego_r.pdb ?ToCharString@CWideString@@QBE?AVCCharString@@XZ)
private:
public:
    void* PStringData;
};

extern CWideString g_RegistryKeyLocation;  // 0x013BCA28
""","""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CSystemRegistry.h"        // GAME_REG_KEY 0x013BCA28 (Ego_d.pdb ?GAME_REG_KEY@CSystemRegistry@@2VCWideString@@B)

"""),("((CWideString*)&g_RegistryKeyLocation)->ToCharString().GetString()","CSystemRegistry::GAME_REG_KEY.ToCharString().GetAsCharArray()"),
('"" 0x0129AAF4,','CCharString::NullChar 0x0129AAF4,'),('on the global 0x013BCA28','on CSystemRegistry::GAME_REG_KEY 0x013BCA28'),('// Leaf: DoEULAThings\n','// Leaf: ?DoEULAThings@EULA@@YIHXZ\n'))
