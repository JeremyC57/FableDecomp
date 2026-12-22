#ifndef FABLE_ENGINE_CCONTEXTSENSITIVEPRIORITYCOMPARE_H
#define FABLE_ENGINE_CCONTEXTSENSITIVEPRIORITYCOMPARE_H
// The empty comparator (Ego_r.pdb: 1 byte, no members) of CTCInventory::UpdateContextSensitiveItems' std::sort: the item with the
// higher priority sorts first. operator() is out of line in retail (0x005928A8, `ret 8`):
//   ??RCContextSensitivePriorityCompare@@QBE_NABU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@0@Z (Ego_r.pdb)
// Include stlport/fable_containers.h and engine/CDefPointer.h before this header.
class CContextSensitiveItemDef;
class CContextSensitivePriorityCompare {
public:
    bool operator()(const std::pair<long, CDefPointer<const CContextSensitiveItemDef> >& left,
                    const std::pair<long, CDefPointer<const CContextSensitiveItemDef> >& right) const;   // 0x005928A8
};
#endif // FABLE_ENGINE_CCONTEXTSENSITIVEPRIORITYCOMPARE_H
