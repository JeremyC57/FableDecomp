#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// CReplaceSerialise::ConvertPreviousUnknownVersionUp -- upgrade a height-map cell to version 3.
// Retail: 0x00825e00,263 bytes,static fastcall with hidden value return.
// Leaf: ?ConvertPreviousUnknownVersionUp@?$CReplaceSerialise@VCOldFileFormatHeightMapCell3@@VCOldFileFormatHeightMapCell2@@@@SI?AV?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@PAX@Z
#define FABLE_RETAIL_HEIGHTMAP_CELL3_UPGRADE_PASS32
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#include "engine/CFileFormatBrush.h"
template<class T,class Old>
CCountedPointer<T> FABLE_FASTCALL CReplaceSerialise<T,Old>::ConvertPreviousUnknownVersionUp(void* old_void)
{
 CCountedPointer<T> new_thing(new T);
 CCountedPointer<Old> old_thing;
 Old* p_old_thing=(Old*)old_void;
 if(p_old_thing->SerialiseVersionNumber!=Old::GetClassVersionNumber()){
  old_thing=Old::ConvertPreviousUnknownVersionUp(old_void);
  p_old_thing=old_thing.get();
 }
 new_thing->ConvertFromOld(p_old_thing);
 return new_thing;
}
template<> CCountedPointer<COldFileFormatHeightMapCell2> FABLE_FASTCALL
CReplaceSerialise<COldFileFormatHeightMapCell2,COldFileFormatHeightMapCell1>::ConvertPreviousUnknownVersionUp(void*);
template CCountedPointer<COldFileFormatHeightMapCell3> FABLE_FASTCALL
CReplaceSerialise<COldFileFormatHeightMapCell3,COldFileFormatHeightMapCell2>::ConvertPreviousUnknownVersionUp(void*);