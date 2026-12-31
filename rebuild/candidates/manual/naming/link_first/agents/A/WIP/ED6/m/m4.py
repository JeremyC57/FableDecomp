"""m4.py : comparator rows 00495890 004959e0 004977d0 -> w/lm"""
exec(open(__import__('os').environ['S']+'/keep/ED6/m/m1.py').read().split('VEC=')[0])
INC='#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"\n'
for a in ('00495890','004959e0','004977d0'):
    t=rd(a); t=cut(t,'namespace NGameComponentHelpers {\nclass CCase','\n};\n}\n',INC); assert 'class CCaseIns' not in t; wr(a,t)
t=rd('00495890'); i=t.index('#include <stddef.h>'); h=t[:i].replace("// Shape: the empty std::less needs a user ctor (else `less<CWideString>()` zero-stores its byte before the sort call).\n","")
h=h.replace("begin(begin","begin")
wr('00495890',h+'''#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_LEVELDIR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "fable_resource_directories.h"
#include "engine/CAFile.h"
#include "engine/CTexture.h"
#include "engine/CGameComponent.h"
#include "engine/CFrontendGameComponent.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

void CFrontendGameComponent::GetWorldNames()
{
    WorldToLoad = (const unsigned short*)L"";
    WorldNames.clear();
    CWideString pattern = NResourceDirectoryNames::GetLevelDir() + (const unsigned short*)L"*.wld";
    CAFile::CFileScanInfo handle;
    unsigned short file_name[262];
    if (CAFile::StartFileScan(pattern, handle, file_name)) {
        do {
            CWideString path(file_name);
            CWideString name;
            CAFile::SplitPath(path, 0, 0, &name, 0);
            WorldNames.push_back(name);
        } while (CAFile::ScanNextFile(pattern, handle, file_name));
    }
    std::sort(WorldNames.begin(), WorldNames.end(), NGameComponentHelpers::CCaseInsensitiveStringCompare());
    WorldNamesOffset = 0;
}
''')
