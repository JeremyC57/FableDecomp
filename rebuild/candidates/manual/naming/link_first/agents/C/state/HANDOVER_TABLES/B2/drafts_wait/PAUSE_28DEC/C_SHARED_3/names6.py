_B='std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, %s > >'
_T={'J':'std::pair<long, long>','C':'NUISystem::CList*','W':'std::pair<CWideString, long>','K':'NUISystem::CComponent*'}
_W='operator proven; element type by place in the object, compared with a compiled model in FableWin\'s source order, may be exchanged within the four types of the file; no reference, no name in a PDB; '
_I={'005b1546':('+','C','before std::__distance of this iterator 0x005B155A; held in all four source orders tried'),
'005b167f':('+','J','before 0x005B1690, a constructor that copies 4 and 8 bytes; held in all four source orders tried'),
'005b16e8':('+','W','before operator++ of the const iterator of map<long, long> 0x005B16FF; only in FableWin\'s order'),
'005b172e':('+','K','behind operator++ of the const iterator of map<long, long> 0x005B16FF; only in FableWin\'s order'),
'005b198d':('-','J','first of the four operator--; only in FableWin\'s order'),
'005b199e':('-','C','second of the four operator--; only in FableWin\'s order'),
'005b19af':('-','W','third of the four operator--; only in FableWin\'s order'),
'005b19c0':('-','K','fourth of the four operator--; only in FableWin\'s order')}
N={a:(_B%_T[t],'operator'+s*2,_W+w) for a,(s,t,w) in _I.items()}
N['007119c0']=('std::list<CAnimSet>','_M_insert_dispatch','STLport 4.6, in no PDB; CAnimateThing\'s constructor 0x0070E710 has the function in its object; _M_create_node 0x00711E30 calls it')
N['00711e30']=('std::list<CAnimateThing::CDelayedAnimation>','_M_create_node','STLport 4.6, in no PDB; CAnimateThing\'s constructor 0x0070E710 has the function in its object')
ADD={a:('best-evidence:place',N[a][2]) for a in _I}
ADD['007119c0']=('one-source:caller-binding',N['007119c0'][2]); ADD['00711e30']=('one-source:caller-binding',N['00711e30'][2])
GONE={}
