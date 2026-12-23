T2='Ego_r.pdb and FableWin.pdb'
T=[('005bf03c','NInventory::CItem','GetItemThings',T2+' (0x006225D9 / 0x0236006F)',None),
('005bf2c6','NInventory::CCategory','GetAllItemsInCategory',T2+' (0x006225FD / 0x02363D71)',None),
('00c19680','CObjectMap','GetScope','picks the bank of the key, else the default bank of the owner; the parameter is LHA::CET::Bank','style'),
('00c196a0','CObjectMap','Find','finds a named entry by the name, hash or id of the key; class as the landed helper 0x00C19680 spells it','style'),
('00c131c0','CSoundEventManager','PlaySoundList','plays every sound of a sound list; the entry type is the class that CObjectMap::Find 0x00C196A0 returns','style:libpk event set'),
('00c13310','CSoundEventManager','PlaySoundList','converts the event play options and calls the first overload 0x00C131C0; the entry type is the class that CObjectMap::Find 0x00C196A0 returns','style:libpk event set'),
('00c133d0','CSoundEventManager','PlayEvent','slot 16 of the class table 0x012B2748 (word 0x012B2788), counted in Fable.exe; the landed neighbours 0x00C12E50 (slot 14), 0x00C12D50 (slot 15) and 0x00C11AC0 (slot 17) fix the count; LHA::CEngine::PlayEvent(const CET&, const CEventPlayOptions&) has slot 16 in the type records of Ego_r.pdb and FableWin.pdb','one-source:PDB record of LHA::CEngine (virtual table order)'),
('00c2ecd0','_global','IsSubEventName','tests the _SUBn suffix of a sub-event name; both callers bound this spelling','style')]
WHY={'00c133d0':'slot 16 of the class table 0x012B2748 (word 0x012B2788), counted in Fable.exe; the landed neighbours 0x00C12E50 (slot 14), 0x00C12D50 (slot 15) and 0x00C11AC0 (slot 17) fix the count; LHA::CEngine::PlayEvent(const CET&, const CEventPlayOptions&) has slot 16 in the type records of Ego_r.pdb and FableWin.pdb',
'00c19680':"libpk has no PDB name; picks the set of the key's bank, else the default set of the map's owner; the parameter is the CBank* member of LHA::CET (both PDBs)",
'00c196a0':"libpk has no PDB name; finds a named entry by the key's name, hash or id; class as the landed helper 00C19680 spells it, without the old address suffix",
'00c2ecd0':'libpk has no PDB name; tests the _SUBn suffix of a sub-event name; both callers 00C2E8D0 / 00C2E960 already bound this spelling'}
