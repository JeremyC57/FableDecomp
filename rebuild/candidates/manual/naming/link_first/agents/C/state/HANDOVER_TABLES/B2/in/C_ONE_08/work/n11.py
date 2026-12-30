from hx import *
# head comments of the texts: no stand-in name of the old texts stays in them. C(row, (old, new)..): regex on the stage text's comment lines, each must hit
def C(a,*subs):
    if a in LEFT: return
    p=ST+src(a); t=text(p)
    h,b=t,''
    for o,n in subs: h,k=re.subn(o,lambda m:n,h,flags=re.S); assert k,(a,o)
    put(a,h+b)
CT=(r'// Retail CCategory \(sizeof 0x2C\).*?retail offsets\.\n','// Layout: engine/CCategory.h (retail sizeof 0x2C).\n')
C('005bc7a6',CT); C('005bf97d',CT)
C('005bfa44',(r'; was\n//   \?GetAllNonEmpty.*?Categories at \+0x20\.\n','. Categories at +0x20.\n'))
C('005bf4ed',(r'// Respell \(agent DEF38.*?is the same\)\.\n',''))
C('0062e2b0',(r'// Name: clear_0062e2b0[^\n]*\n',''),(r'//   insufficient naming evidence.*?move other symbols\.\n',''),(r'CRetailList_CountedPointer::clear\(\)','std::_List_base<CCountedPointer<CCombatActionBase::CStrikeEvent> >::clear()'))
C('0065fefc',(r"CRetailList_CValue_0065d5cc::clear\(\) -- destroy every node's CValue_0065d5cc value","std::_List_base<CCountedPointer<CVillageTaskSecuritySweep> >::clear() -- release every node's value"),(r'CValue_0065d5cc::~CValue_0065d5cc','CCountedPointer<CVillageTaskSecuritySweep>::ReleaseData'),
 (r'for CValue_0065d5cc values','for counted pointers'),(r' The manifest label is propagated\.',''),(r' \(was the CValue_0065d5cc.*?NF180 0x0065FE9A\)\.','.'))
C('006bfb10',(r'// Layout: engine/CTCBuyableHouse.h keeps.*?0x006BFB5B\)\.\n','// Layout: the shared engine/CTCBuyableHouse.h, CTCVillageMember.h and CTCVillage.h.\n'),(r"\(STLport list: its\n// sentinel node pointer;.*?\n// used\)",'(STLport list, one word)'))
C('006c6010',(r'CDeedOwner_006c6010::ClearDeed\(\)','CTCHeroOpinionDeedLog::PlayerPutWeaponAway()'),(r'; the manifest labels\n// "Remove[^)]*\)','; the first is RemoveDeedStillSearchingForWitnesses)'),(r' The chunk label is propagated.*?named by address\.',''))
C('00789900',(r'CTCBribable_00789900::GetBribeAmount\(\)','CTCMoneyReceiver::GetAmountOfMoneyWanted()'),(r' Named by what it does\.',''))
C('0078bfc0',(r'; PDef retail \+0x68.*?descriptive name\)\.','; PDef +0x68. The def\'s chance per\n// level (the data pointer of a vector<float> at +0x138) has a descriptive name here.'),(r'`mov eax,1` / `xor eax,eax` is a full\n// register \(long\) result\.','`mov eax,1` / `xor eax,eax` is the\n// comparison returned as it is.'))
C('00842b60',(r'unless the chest is already open','unless the action has been performed already'),(r'CCreatureAction_OpenChest::IsChestOpen @ 0x006925A0 \(thiscall, bool; the manifest label of that address is propagated\)','CCreatureActionBase::HasPerformedAction @ 0x006925A0'))
C('005e1e60',(r'CRetailVector_pairDefPointer::erase\(iterator\) -- SGI vector erase of one 8-byte \{key, CDefPointer\} element','std::vector<std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > >::erase(iterator) -- erase of one 8-byte element'),(r'release its def','release its component'),(r'CDefPointeeBase vslot 1 Destroy through','virtual slot 1 of the component through'),(r'; the vector is named by its element shape[^\n]*',' (0x00720810 is the 4-byte-element twin).'))
C('005e1310',(r'std::_Push_heap\(','std::__push_heap('),(r' \(catalog `_Push_heap`\)',''))
C('00618ca0',(r'CRegionExitMarkerVector::push_back\(const SRegionExitMarker& x\)','std::vector<CTCInventoryMap::CUIMiniMapMarker>::push_back(const CTCInventoryMap::CUIMiniMapMarker& x)'),(r' The element type is not\n// identified; it is named after that caller\.',''))
for a in('006327a0','00632af0'): C(a,(r'TransferMapBinary<','TransferMap<'))
for a in('00675820','0086e740','0086e710'): C(a,(r'CElement12_00675230::CElement12_00675230\(const CElement12_00675230&\)','the copy constructor 0x00675230'),(r'//   Was the stand-in label: ([^\n]*)\n',''))
C('006a3830',(r'SThingEntry','std::pair<long, CIntelligentPointer<CThing> >'),(r' \(landed as CopyBackward_PairLongThing\)',''))
C('006a3b90',(r'SThingEntry','std::pair<long, CIntelligentPointer<CThing> >'))
for a in('0086d980','0086d9d0'): C(a,(r'CKeyValuePair','std::pair'))
C('008e7040',(r'IsMetBy 0x00851B50','IsValid 0x00851B50'))
