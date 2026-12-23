# writes the 26 sources (k10/src) and tests (k10/tst) of B_VECCLEAR_3 from the matched drafts in x/v3
import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def PP(a): i=cat.index("Address = '%s'"%a); return re.search(r"PassPattern = '([^']*)'",cat[i:])[1]
D='class %s;'
P='template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };\n'
# type, clear, assign, caller sentence, size, sentence on the caller, forward declarations, complete stand-in, notes on the copy
E={
'deg':('CDegradableInfo','004545ca','00454467',28,'CDegradableDef::operator= 0x00454434 calls it for Degradations (Ego_r.pdb)',D%'CDegradableInfo','class CDegradableInfo { public: unsigned long Words[7]; };'),
'tex':('CTextureReplacementDef::CEntry','00456389','00456263',8,'CTextureReplacementDef::Copy 0x00456244 calls it for Entries (Ego_r.pdb)','class CTextureReplacementDef { public: class CEntry; };',None),
'rgb':('CRGBColour','0045bbb7','0045baaa',4,'def copies call it for their colour vectors (0x0046CE2D five times, 0x0045A159, 0x0082CAC0, 0x0082CD00)',D%'CRGBColour','class CRGBColour { public: unsigned long Words[1]; };'),
'rev':('CReverbEnvironmentEntry','0046117a','00461017',84,'CSoundDef::operator= 0x00460A61 calls it for ReverbEnvironmentEntries (Ego_r.pdb)',D%'CReverbEnvironmentEntry','class CReverbEnvironmentEntry { public: unsigned long Words[21]; };'),
'rea':('std::pair<EReactionSpeechType, long>','0046324a','00463169',8,'CSimVoice::operator= 0x0046313E calls it for the map Voices (Ego_r.pdb)','enum EReactionSpeechType { };',None),
'opi':('COpinionDeedReactionDef','00471df4','00471cc5',80,'COpinionDeedEffectsDef::operator= 0x00471A77 calls it for Reaction (Ego_r.pdb)',D%'COpinionDeedReactionDef',None),
'emb':('CSubtitleRenderer::CEmbeddedHighlight','004940e3','004941f2',20,'the element is that of CSubtitleRenderer::EmbeddedHighlights (Ego_r.pdb)','class CSubtitleRenderer { public: class CEmbeddedHighlight; };',None),
'exp':('CExplosionRing','004e3088','004e2f56',16,'CExplosionDef::operator= 0x004E2ECF calls it for ExplosionRings (Ego_r.pdb)',D%'CExplosionRing','class CExplosionRing { public: unsigned long Words[4]; };'),
'eng':('CEngineGraphic','004e60ca','004e5f70',14,'CReplaceableMeshDef::Copy 0x004E5F51 calls it for Meshes.Vector (Ego_r.pdb)',D%'CEngineGraphic','class CEngineGraphic { public: unsigned short Words[7]; };'),
'tmo':('std::pair<EHeroMorphType, CTextureMorphEntry>','004e70c1','004e6f74',24,'CHeroMorphDef::operator= 0x004E6F0B calls it at +0x28, TextureMorphs (Ego_r.pdb), whose element of 24 bytes is copied as a word and five words','enum EHeroMorphType { };\nclass CTextureMorphEntry { public: unsigned long Words[5]; };','-'),
'smo':('std::pair<unsigned long, CSkeletalMorphs::CEntry>','004e740f','004e72c8',12,'CHeroMorphDef::operator= 0x004E6F0B calls it at +0x38, SkeletalMorphs (Ego_r.pdb), whose element of 12 bytes is copied as a word and two words','class CSkeletalMorphs { public: class CEntry { public: unsigned long Words[2]; }; };','-'),
'pmo':('std::pair<EHeroMorphType, CParticleMorphs::CEntry>',None,'004e711e',40,'CHeroMorphDef::operator= 0x004E6F0B calls it at +0x48 and +0x58, ParticleMorphs and IdleParticleMorphs (Ego_r.pdb); the element has 40 bytes','enum EHeroMorphType { };\nclass CParticleMorphs { public: class CEntry { public: unsigned long Words[9]; }; };','-'),
'att':('std::pair<EAttackHistoryType, EDamageAttribute>','004f962f','004f9508',8,'the element is that of CAttackHistoryCombo::AttackCombo (Ego_r.pdb)','enum EAttackHistoryType { };\nenum EDamageAttribute { };',None)}
LEN={'deg':287,'rgb':229,'rev':287,'opi':303,'exp':241,'eng':280,'tmo':331,'smo':325,'pmo':333}
ALC={'deg':'0x00454586','rgb':'0x0045BBC5','rev':'0x00461136','opi':'0x0047204B','exp':'0x004E3047','eng':'0x004E6088','tmo':'0x004E70CF','smo':'0x004E741D','pmo':'0x004E7279'}
RD={'opi':'__destroy_aux<COpinionDeedReactionDef*> 0x00450AEA','emb':'__destroy_aux<CSubtitleRenderer::CEmbeddedHighlight*> (bound at 0x004940AC)'}
def V(t): return 'std::vector<%s%s>'%(t,' ' if t.endswith('>') else '')
def dr(a): t=open(B+'x/v3/%s.cpp'%a).read(); l,r=t.split('\n',1); return l+'\n',r.rstrip('\n')+'\n'
def X(a): return '0x'+a.upper()
def put(k,a,s): open(B+'k10/%s/%s.cpp'%(k,a),'w').write(s)
VEC='''template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
%s};
'''
for k,(t,c,s,n,why,fwd,full) in E.items():
    v=V(t); pair=t.startswith('std::pair')
    if c:
        lf,body=dr(c); d=RD.get(k)
        callers={'opi':'called by operator= 0x00471CC5 and _M_insert_overflow 0x0047978D of this vector; '+why,'emb':'its only caller is _M_insert_overflow 0x004941F2 of this vector; '+why}.get(k,'its only caller is operator= %s of this vector; %s'%(X(s),why))
        h='// %s::_M_clear() -- STLport 4.6 _vector.h: %s\n'%(v,'destroy the elements, then free the block' if d else 'the element needs no destructor, so only the block is freed')
        h+=lf+'// Retail: Fable.exe (TLC, VC7.1) @ %s, %d bytes, thiscall; size TU\n// Identity: %s.\n// Callees: %sfree 0x00BFEA14.\n'%(X(c),35 if d else 14,callers,d+', ' if d else '')
        put('src',c,h+body)
        # test
        g='// Behaviour test for %s %s::_M_clear(): %sthe block is freed once, and an empty vector frees nothing.\n'%(X(c),v,'the elements are destroyed as one range (first, last), then ' if d else '')
        g+="// Links with the row's object: the member is declared only; %sfree is the hooked stub below.\n#include <stdio.h>\n\n"%('the range destroy and ' if d else '')
        g+='static int g_hook = 0;                       // the run-time library frees blocks of its own before main\nstatic int g_frees = 0;\nstatic void* g_freed = 0;\nextern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }\n\n'
        g+=fwd+'\nnamespace std {\n'+('struct __false_type { };\n' if d else '')+(P if pair else '')+VEC%'protected:\n    void _M_clear();\n'
        if d: g+='template <class _ForwardIterator> void __fastcall __destroy_aux(_ForwardIterator, _ForwardIterator, const __false_type&);\n'
        g+='}\ntypedef %s Element;\n'%t
        if d: g+='\nstatic int g_ranges = 0;\nstatic void* g_first = 0;\nstatic void* g_last = 0;\nnamespace std {\ntemplate <> void __fastcall __destroy_aux<Element*>(Element* first, Element* last, const __false_type&) { ++g_ranges; g_first = first; g_last = last; if (g_frees) g_ranges = 99; }\n}\n'
        g+='\nclass CTestVector : public std::vector<Element> {\npublic:\n    void Clear() { _M_clear(); }\n};\n\nint main()\n{\n    static char block[64];\n    CTestVector v;\n    g_hook = 1;\n'
        g+='    v._M_start = (Element*)block;\n    v._M_finish = (Element*)(block + 48);\n    v._M_end_of_storage = (Element*)(block + 64);\n    v.Clear();\n'
        if d: g+='    if (g_ranges != 1 || g_first != block || g_last != block + 48) { printf("FAIL range %d\\n", g_ranges); return 1; }   // before the free\n'
        g+='    if (g_frees != 1 || g_freed != block) { printf("FAIL free %d\\n", g_frees); return 1; }\n\n    g_frees = 0;\n'+('    g_ranges = 0;\n' if d else '')
        g+='    v._M_start = 0;                          // no block\n    v._M_finish = 0;\n    v.Clear();\n    if (g_frees != 0) { printf("FAIL empty %d\\n", g_frees); return 1; }\n'
        if d: g+='    if (g_ranges != 1 || g_first != 0 || g_last != 0) { printf("FAIL empty range %d\\n", g_ranges); return 1; }\n'
        put('tst',c,g+'    g_hook = 0;\n    printf("%s\\n");\n    return 0;\n}\n'%PP(c))
    if s and full:
        pass
    if k in LEN:
        a=s; lf,body=dr(a)
        cl={'pmo':'0x004E726B'}.get(k) or X(c)
        el={'rgb':'_Construct<CRGBColour, CRGBColour> 0x0045BB8F, ','opi':'the element\'s operator= 0x00471E17 and copy constructor 0x00471F60, __destroy_aux 0x00450AEA, '}.get(k,'')
        was={'rgb':'a vector template of its own','pmo':'Assign of a made-up class Vector<Record40_004e711e>'}.get(k,'the operator= of a made-up class')
        h='// %s::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and %s\n'%(v,'construct the tail or destroy the surplus' if k=='opi' else 'construct the tail; returns *this')
        h+=lf+'// Retail: Fable.exe (TLC, VC7.1) @ %s, %d bytes, thiscall, `ret 4`; size TU\n// Identity: %s.\n// Callees: %s_M_allocate_and_copy %s and _M_clear %s, both out of line.\n'%(X(a),LEN[k],why,el,ALC[k],cl)
        h+='// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was %s.\n'%was
        put('src',a,h+body)
        if k=='opi': continue
        T={'tmo':t,'smo':t,'pmo':t}.get(k,t); u='unsigned short' if k=='eng' else 'unsigned long'; w=n//(2 if k=='eng' else 4)
        g='''// Behaviour test for %s %s::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.
// Links with the row's object: operator= is declared only; _M_allocate_and_copy%s and _M_clear are counting stubs.
#include <stdio.h>
#include <string.h>

%s
namespace std {
%s%s%s}
typedef %s Element;
typedef char ElementSize[sizeof(Element) == %d ? 1 : -1];

static int g_allocated = 0, g_cleared = 0;
static Element g_block[3];
namespace std {
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    memcpy(g_block, first, sizeof(g_block));
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
'''%(X(a),v,', _Construct' if k=='rgb' else '',full if full!='-' else fwd,P if pair else '',VEC%'''    vector& operator=(const vector&);
protected:
    template <class _ForwardIter> _Tp* _M_allocate_and_copy(unsigned int, _ForwardIter, _ForwardIter);
    void _M_clear();
''','template <class _T1, class _T2> void __fastcall _Construct(_T1*, const _T2&);\n' if k=='rgb' else '',t,n)
        if k=='rgb': g+='static int g_constructed = 0;\ntemplate <> void __fastcall _Construct<CRGBColour, CRGBColour>(CRGBColour* p, const CRGBColour& value) { ++g_constructed; *p = value; }\n'
        g+='''}

static void Fill(Element* p, int n, int seed)
{
    unsigned char* b = (unsigned char*)p;
    for (unsigned int i = 0; i < n * sizeof(Element); ++i) b[i] = (unsigned char)(seed + i * 5);
}
static bool Same(const std::vector<Element>& v, const Element* from, int n)
{
    return v._M_finish - v._M_start == n && memcmp(v._M_start, from, n * sizeof(Element)) == 0;
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\\n", __LINE__); return 1; }

int main()
{
    static Element data[4], other[5], old[2];
    std::vector<Element> source, target;
    Fill(data, 4, 11);
    source._M_start = data; source._M_finish = data + 3; source._M_end_of_storage = data + 4;

    Fill(old, 2, 90);                                    // grow: two elements, room for two
    target._M_start = old; target._M_finish = old + 2; target._M_end_of_storage = old + 2;
    CHECK(&(target = source) == &target);
    CHECK(g_allocated == 1 && g_cleared == 1 && target._M_start == g_block && target._M_end_of_storage == g_block + 3 && Same(target, data, 3));

    target = target;                                     // self assignment
    CHECK(g_allocated == 1 && g_cleared == 1 && Same(target, data, 3));

    Fill(other, 5, 40);                                  // shrink: five elements, three remain
    Element fourth = other[3];
    target._M_start = other; target._M_finish = other + 5; target._M_end_of_storage = other + 5;
    target = source;
    CHECK(target._M_start == other && target._M_end_of_storage == other + 5 && Same(target, data, 3) && memcmp(&other[3], &fourth, sizeof(Element)) == 0);

    Fill(other, 5, 40);                                  // fill in place: one element, room for five
    target._M_finish = other + 1;
    target = source;
    CHECK(target._M_start == other && Same(target, data, 3) && memcmp(&other[3], &fourth, sizeof(Element)) == 0);
    CHECK(g_allocated == 1 && g_cleared == 1);
'''
        if k=='rgb': g+='    CHECK(std::g_constructed == 2);\n'
        put('tst',a,g+'\n    printf("%s\\n");\n    return 0;\n}\n'%PP(a))
