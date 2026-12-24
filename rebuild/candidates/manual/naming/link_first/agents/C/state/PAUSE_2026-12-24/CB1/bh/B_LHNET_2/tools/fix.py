exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
V='std::vector<std::basic_string<char> >'
oracle([('00567fc0','std::list<CTCHeroOnlineScoreboard::CClanMember>::push_back'),('0090aec0','LHNetworkLib::LSocketServer::LSocketServer'),('00569e30',V+'::_M_insert_overflow'),('0056a2d0',V+'::push_back'),('008f8210','LHNetworkLib::LSocket::IsReadable')])
P='Ego_r.pdb and FableWin.pdb name the member (README)'
catalog([('00569e30','std::vector<basic_string>',V,'the STLport class of the shared header (README)'),('0056a2d0','std::vector<basic_string>',V,'the STLport class of the shared header (README)'),
('0083ea50','LHHttp2','LHNetworkLib::LHHttp2',P),('008f8210','LSocket','LHNetworkLib::LSocket',P),('0090aec0','LSocketServer','LHNetworkLib::LSocketServer',P),
('00567fc0','std::list<CClanMember>','std::list<CTCHeroOnlineScoreboard::CClanMember>','the STLport class of the shared header (README)')])
wr('CATALOG_EDITS.tsv',rd('CATALOG_EDITS.tsv')+open('LANEROOT/p9_b6/k67/CATALOG_EDITS.tsv').read().split('\n',1)[1])
descriptive(delete=['0090aec0'])
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k67/HAND.tsv').read().split('\n')[1:] if l],{})
logs('k67/OUTDIFF.txt')
selfleaf(['00569c50'])
diffcopy('k67')
