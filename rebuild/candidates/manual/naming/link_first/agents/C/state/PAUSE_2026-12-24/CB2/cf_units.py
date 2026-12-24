import glob,re,os
g=lambda a: glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def head(a,drop):
    out=[]; skip=False
    for i,l in enumerate(open(g(a)).read().split('\n')):
        if not l.startswith('//'): break
        if re.match(r'//(   |  )',l) or l=='//':
            if skip or l=='//': continue
        else: skip=bool(re.match(r'// (%s)'%drop,l)) and i>0
        if not skip: out.append(l)
    return out
D='Plan phase|Shape|TU|Layout|Option S|Fidelity|Copies|Naming wave|NE\\d|Name|NF\\d|Header|Model|Slot'
def unit(a,macros,hdr,body,rows,what):
    h=head(a,D)
    h+=['// One unit per class: the functions of %s that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the'%what,
        '//   class of the shared header. '+rows]
    open(g(a),'w').write('\n'.join(h)+'\n'+''.join('#define %s\n'%m for m in macros)+'#include "engine/%s"\n\n'%hdr+body)
def thin(a,u,strong):
    h=head(a,D)
    if strong: h+=['// Option S thin row: the unit 0x%s defines this function in retail\'s source order; it is included below with no code of its own.'%u.upper()]
    else: h+=['// Option S thin row: the unit 0x%s stores the class table and emits this function as a pick-any COMDAT with retail\'s bytes; it is included'%u.upper(),'//   below with no code of its own.']
    open(g(a),'w').write('\n'.join(h)+'\n#include "../%s"\n'%g(u)[len('rebuild/'):])
def cls(c,base,tag,extra=''):
    return '''%(c)s::%(c)s()
    : %(b)s("%(t)s")
{
%(e)s}

%(c)s::~%(c)s()
{
}

CChunkedFileChunk* %(c)s::CreateNewInstance() const
{
    return InitNewInstance(new %(c)s);
}
'''%dict(c=c,b=base,t=tag,e=extra)
C='FABLE_RETAIL_CCHUNKEDFILECHUNK'; P='FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK'
def fam(ctor,dtor,cni,gd,c,base,tag,extra=''):
    R='0x%s (destructor), 0x%s (CreateNewInstance) and 0x%s (deleting destructor) are thin rows of it.'%(dtor.upper(),cni.upper(),gd.upper())
    unit(ctor,[C]+([P] if base.endswith('SuperChunk') else [])+['FABLE_RETAIL_'+c.upper()]+(['FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_GETCHUNKINFO'] if tag=='TRIS' else []),c+'.h',cls(c,base,tag,extra),R,c)
    thin(dtor,ctor,1); thin(cni,ctor,1); thin(gd,ctor,0)
fam('00abc470','00abc4a0','00abc500','00abecb0','C3DMeshFileSmoothingGroupsChunk','CChunkedFileChunk','SMTH')
fam('00abc560','00abc590','00abc5f0','00abecf0','C3DMeshFileUniqueVerticesChunk','CChunkedFileChunk','UNIV')
fam('00abc650','00abc680','00abc6e0','00abedd0','C3DMeshFileGroupChunk','CChunkedFileSuperChunk','VGRP','    BoneIndex = -1;\n')
fam('00abc860','00abc890','00abc8e0','00abee50','C3DMeshFileTrianglesChunk','CChunkedFileSuperChunk','TRIS')
c='C3DAnimFileBoneMaskChunk'
b=cls(c,'CChunkedFileChunk','AMSK'); i=b.index('%s::~'%c); j=b.index('CChunkedFileChunk* ',i); b=b[:i]+b[j:]
unit('00ab0700',[C,'FABLE_RETAIL_C3DANIMFILEBONEMASKCHUNK'],c+'.h',b,'0x00AB0730 (CreateNewInstance) and 0x00AB0B50 (deleting destructor) are thin rows of it.',c)
thin('00ab0730','00ab0700',1); thin('00ab0b50','00ab0700',0)
