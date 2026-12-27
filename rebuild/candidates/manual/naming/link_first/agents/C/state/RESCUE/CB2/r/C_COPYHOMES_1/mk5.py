exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOMES_1/mk4.py').read().split("W('005e3c60'")[0])
W('005dd440',head('005dd440')+P+AS+D+"""#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSFER_IN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "rebuild_abi.h"   // at global scope: the DECL opt-in includes it inside namespace std
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
void CAnimationSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULONG();
    Anims.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        Anims[i].first = stream.ReadULONG();
        Anims[i].second.TransferBinaryIn(stream);
    }
    DefaultFlags = stream.ReadSLONG();
    DefaultTransitionTime = stream.ReadSLONG();
    DefaultDelay = stream.ReadSLONG();
    DefaultGroup.TransferBinaryIn(stream);
}
""")
