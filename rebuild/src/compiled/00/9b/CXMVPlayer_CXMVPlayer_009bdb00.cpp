// CXMVPlayer::CXMVPlayer(bool, unsigned long) -- no file and no subtitles; neither argument is used
// Leaf: ??0CXMVPlayer@@QAE@_NK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BDB00, 49 bytes, `ret 8`; class table 0x0129B3BC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, malloc 0x00BFEA0E (the empty node of the list, 0x24 bytes).
// Unit: the destructor 0x009BDB40 stands in this file and the deleting destructor 0x009BE1B0 comes with the class table; both rows include it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLE_STRUCT
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR
#define FABLE_RETAIL_CXMVPLAYER_CLASS
#include "engine/CXMVPlayer.h"

// 0x009BDB00
CXMVPlayer::CXMVPlayer(bool allow_skipping, unsigned long flags)
{
}

// 0x009BDB40
CXMVPlayer::~CXMVPlayer()
{
}
