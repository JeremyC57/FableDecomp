sed -i 's/nymph->GetShotTrapType()/nymph->GetNymphDef().ShotTrapType/; s/CTCTRAPBASE CWORLDMAP/CTCTRAPBASE CWORLDMAP CWORLDMAP_HEIGHTZ/' $D/gen5.py
