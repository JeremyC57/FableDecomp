from b3 import *
wr('00783380',open('h783.txt',encoding='latin-1').read().replace('\r\n','\n'))
R('00783380',('SpawnCrowdMember(CThing* lookAt, CThing* spawnPoint, CThing* village) --','SpawnCrowdMember(const CThing& podium, const CThingMarker& marker, CThingVillage& village) --'),
('?SpawnCrowdMember@CTCBoastingCrowdControl@@QAE_NPAVCThing@@00@Z','?SpawnCrowdMember@CTCBoastingCrowdControl@@AAE_NABVCThing@@ABVCThingMarker@@AAVCThingVillage@@@Z'),
('class CTCBase\n{\nprotected:','class CThingMarker : public CThing { };\nclass CThingVillage : public CThing { };\nclass CTCBase\n{\nprotected:'),
('    bool SpawnCrowdMember(CThing* lookAt, CThing* spawnPoint, CThing* village);\n','private:\n    bool SpawnCrowdMember(const CThing& podium, const CThingMarker& marker, CThingVillage& village);   // private in both PDBs\n'),
('SpawnCrowdMember(CThing* lookAt, CThing* spawnPoint, CThing* village)\n{\n    if (village->HasTC(0x22)) {\n        CTCVillage* tcVillage = (CTCVillage*)village->GetTC(0x22);','SpawnCrowdMember(const CThing& podium, const CThingMarker& marker, CThingVillage& village)\n{\n    if (village.HasTC(0x22)) {\n        CTCVillage* tcVillage = (CTCVillage*)village.GetTC(0x22);'),
('                                                                  spawnPoint->GetPos(), 4, init);','                                                                  marker.GetPos(), 4, init);'),
('AutoPlaceNear(spawnPoint->GetPos(),','AutoPlaceNear(marker.GetPos(),'),('lookAt->GetPos()','podium.GetPos()'))
