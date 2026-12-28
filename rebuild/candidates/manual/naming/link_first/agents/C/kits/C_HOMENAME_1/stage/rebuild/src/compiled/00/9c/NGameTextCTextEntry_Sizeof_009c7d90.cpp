// NGameText::CTextEntry::Sizeof() const -- size of the entry with everything it owns
// Leaf: ?Sizeof@CTextEntry@NGameText@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C7D90. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STRING_MEMTRACKING_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32
#define FABLE_RETAIL_CARRAY_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CBankFileAsyncData.h"
#include "stlport/fable_containers.h"
unsigned long NGameText::CTextEntry::Sizeof() const
{
    unsigned long size = sizeof(CTextEntry);
    size += SpeechBank.Sizeof() - sizeof(CCharString);
    size += Narrator.Sizeof() - sizeof(CCharString);
    size += SoundName.Sizeof() - sizeof(CCharString);
    size += Text.Sizeof() - sizeof(CWideString);
    size += Tags.Sizeof() - sizeof(CArray<CTextTag>);
    size += (PFileData.Data ? PFileData.Data->Sizeof() + sizeof(PFileData) : sizeof(PFileData)) - sizeof(PFileData);
    return size;
}
