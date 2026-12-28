from sw import *
P={'reset':'template<> void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent*);',
'index':'namespace std { template<> NUISystem::CUIState& map<unsigned long, NUISystem::CUIState>::operator[](const unsigned long&); }',
'mfind':'namespace std { typedef _Rb_tree<CCharString,pair<const CCharString,long>,_Select1st<pair<const CCharString,long> >,less<CCharString>,allocator<pair<const CCharString,long> > > TT1; template<> template<> _Rb_tree_node<pair<const CCharString,long> >* TT1::_M_find(const CCharString&) const; }',
'ovf':'namespace std { template<> void vector<CTCInventoryMap::CUIMiniMapMarker>::_M_insert_overflow(CTCInventoryMap::CUIMiniMapMarker*, const CTCInventoryMap::CUIMiniMapMarker&, const __false_type&, size_t, bool); }'}
def put(ks,s=src): i=s.index('using namespace NUISystem;'); return s[:i]+''.join(P[k]+'\n' for k in ks)+s[i:]
if __name__=='__main__':
    for k in P: t('d_'+k,put([k]),0)
    t('d_all',put(P))
