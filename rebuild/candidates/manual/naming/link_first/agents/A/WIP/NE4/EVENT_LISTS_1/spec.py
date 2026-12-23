"""spec.py : the three lists of the atmospheres and the base list of the channels"""
BK='?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@'
#  list, middle class (C++), its mangled name, item, table, middle table, IsEqual IsLess IsKeyEqual IsKeyLess, TransferAllFrom, FindByKey, constructor destructor ??_G, middle destructor ??_G
LISTS=[('CSoundAtmosList','PKCTRUnkeyedList<CSoundAtmos>','?$PKCTRUnkeyedList@VCSoundAtmos@@@@','CSoundAtmos','012B29B0','012B2920','00c15710 00c15730 00c15740 00c157f0'.split(),'00c156a0','','00c15900 00c15950 00c159f0'.split(),'00c15440','00c158a0'),
 ('CSoundAtmosBankChannelList','PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>',BK,'CSoundAtmosChannel','012B28D8','012B2968','00c155d0 00c155f0 00c15620 00c15640'.split(),'','00c155b0','00c159a0 00c154f0 00c15660'.split(),'00c15170','00c158e0'),
 ('CSoundAtmosChannelList','PKCTRUnkeyedList<CSoundAtmosChannel>','?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@','CSoundAtmosChannel','012B46B8','012B4670','00c2ce30 00c2ce50 00c2ce60 00c2cf10'.split(),'','',[],'','00c2cfc0')]
BASE=[('00c151a0','00c152b0'),('00c151b0','00c152c0'),('00c151c0','00c152d0'),('00c15200','00c15310'),('00c15150','00c15160'),('00c15270','00c15380')]      # PKCTRList<CSoundAtmosChannel>: the text of the same member of PKCTRList<CSoundAtmos>
