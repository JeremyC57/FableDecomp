V=[('00675e20','two members swapped','    persist.Transfer(Short);\n    persist.Transfer(FlashOnHit);\n','    persist.Transfer(FlashOnHit);\n    persist.Transfer(Short);\n'),
('00675e20','spread left out','    persist.Transfer(RadiusSpread);\n',''),
('00675e20','group read twice','    persist.Transfer(CreatureGroup);\n','    persist.Transfer(CreatureGroup);\n    persist.Transfer(CreatureGroup);\n'),
('00675e20','CDefString without its key check','template<> inline void CPersistContext::Transfer<CDefString>(CDefString& value) {\n    CheckCRC("");\n','template<> inline void CPersistContext::Transfer<CDefString>(CDefString& value) {\n'),
('00675e20','voices instead of modifiers','persist.TransferVector(InitialAppearanceModifiers);','persist.TransferVector(InitialActions);'),
('00675e20','other key for the wounds','template<> inline void CPersistContext::Transfer<CWoundMorphs>(CWoundMorphs& value) {\n    CheckCRC("");','template<> inline void CPersistContext::Transfer<CWoundMorphs>(CWoundMorphs& value) {\n    CheckCRC("W");')]
