// Leaf: ??0CSoundEventSet@@QAE@JJJ@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

#ifndef FABLE_TEST_LINK_SUBJECT
CSoundEventSet::CSoundEventSet(long eventCount, long playbackCount, long poolSize)
    : m_events(eventCount),
      m_table48(eventCount * 2),
      m_table60(eventCount),
      m_table78(eventCount),
      m_table90(eventCount),
      m_tableA8(eventCount),
      m_tableC0(eventCount),
      m_viewD8(&m_table48),
      m_view108(&m_table60),
      m_view138(&m_table78),
      m_view168(&m_table90),
      m_view198(&m_tableA8),
      m_view1C8(&m_tableC0),
      m_playbacks(playbackCount),
      m_table210(playbackCount),
      m_view228(&m_table210),
      m_eventGroups(eventCount),
      m_330(0)
{
    Pool.Initialise(poolSize, 0);
}
#endif
