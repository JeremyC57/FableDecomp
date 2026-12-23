// 005dcf70 NErase005dcf70::Manager::RemoveMatching (catalog CParticleMorphs_FindAndSortByName does not fit: body erases CRC+CDefString-matching entries)
// Flags: /O2 /Oy /W3
// Leaf: ?RemoveMatching@Manager@NErase005dcf70@@QAEXABVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQ_CHARSTRING
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "engine/CCRC.h"   // CCRC::Calc 0x004014A0
#include "fable_string.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
namespace NErase005dcf70 {
typedef CEntryPair Entry;
// Layout: target5dcfc0 key+28; Entry stride20, crc+0, interned index+12, resource+16.
// 5e18f1 copies the interned index raw. The entry is std::pair<unsigned long, CAnimationEntry> (its __copy 0x005E18B0).
struct Manager {Entry *first,*last,*end;char gap[16];CDefString key;FABLE_FORCEINLINE Entry* Begin()const{return first;}void RemoveMatching(const CCharString&);};
FABLE_FORCEINLINE CCharString NameOf(const CDefString& def){CCharString result=def.GetString();return result;}   // retail copies the string once more (0x0099EC30)
void Manager::RemoveMatching(const CCharString& name)
{
 unsigned long crc=name.GetCRC();
 for(Entry* p=Begin();p!=last;){
  bool found=p->first==crc&&p->second.GroupName==NameOf(key);
  if(found){
   Entry* next=p+1;Entry* dest=p;p=next;
   if(next!=last)std::__copy(next,last,dest,std::random_access_iterator_tag(),(int*)0);
   Entry* tail=--last;tail->second.Components.Release();
  }else ++p;
 }
}
}
