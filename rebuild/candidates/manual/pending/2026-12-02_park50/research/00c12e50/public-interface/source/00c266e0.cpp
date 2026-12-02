// Leaf: ??0CPooledResource@@QAE@XZ
#define FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
#define FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST_INLINE
#include "libpk/CPooledResource.h"
CPooledResource::CPooledResource()
    : m_handle(0), m_id(0), m_offset(0), m_tail(0), m_state(0), m_flag(0)
{
}
