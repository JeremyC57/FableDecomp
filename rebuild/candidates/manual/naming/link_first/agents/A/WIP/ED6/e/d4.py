import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
ed(S,'007fd580',('''template <class T> struct CRetailVector {               // STLport vector (12 bytes)
''','''namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public:   // STLport vector (12 bytes)
'''),('    CRetailVector() : _M_start(0)','    vector() : _M_start(0)'),('    ~CRetailVector() {','    ~vector() {'),
('''    T* end() const { return _M_finish; }
};
''','''    T* end() const { return _M_finish; }
};
}
'''),('CRetailVector<','std::vector<'),
('''struct CThingFilter_IsAffectedByObstructions {          // anonymous-namespace filter in the original
    unsigned char _empty;
    CThingFilter_IsAffectedByObstructions() : _empty(0) { }
};
''','''namespace {
class CThingFilter_IsAffectedByObstructions { public:
    unsigned char _empty;
    CThingFilter_IsAffectedByObstructions() : _empty(0) { }
};
}
'''),('''    CThing* FirstThingInArea(const C2DBoxI& area);      // stand-in callees of the stand-in body below
    CThing* NextThingInArea(const C2DBoxI& area, CThing* previous);
    template <class TFilter> bool Accepts(const TFilter& filter, CThing* thing);
''','''    CThing* FirstThingInArea(const C2DBoxI& area) const;      // stand-in callees of the stand-in body below
    CThing* NextThingInArea(const C2DBoxI& area, CThing* previous) const;
    template <class TFilter> bool Accepts(const TFilter& filter, CThing* thing) const;
'''),('TVector& things);   // 0x007FDB10','TVector& things) const;   // 0x007FDB10'),('const TFilter& filter, TVector& things)\n{','const TFilter& filter, TVector& things) const\n{'),
('GetAllThingsInRoughArea<CThingCreatureBase>(area,','GetAllThingsInRoughArea<CThingCreatureBase>(area,'))
