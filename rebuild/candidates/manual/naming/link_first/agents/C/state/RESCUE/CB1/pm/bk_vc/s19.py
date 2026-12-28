import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s15.py').read().split('\nvs=[]')[0])
fr0=lambda s:s
def mk2(b,n,idx,abs_,forf,push,fo_,decl,na):
    s=at(b).replace(O,g(*n)); s=forf(s); s=abs_(s)
    if idx: s=ix(s)
    else:
        q=re.search(r'\n( +)(for \(|)(itr = face_indices)',s)
        s=s[:q.start()]+'\n        FABLE_RETAIL_ASSERT(face_indices.size() != 0);'*na+s[q.start():]
        s='#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "fable_assert.h"\n'+s.replace('face_indices.size() != 0','vertex.FaceList.Indices.size() != 0')
    if push: s=pb(s)
    s=FO[fo_](s)
    if 'NORMALISE_SQUARE_HELPER' in n: s='#define GFSQR_THERE\n'+s
    return cut(s) if decl else s
vs=[]
for bn,b in(('set',B),('lst',lst(B))):
  for nn,n in(('hy',('NORMALISE_SQUARE_HELPER','ISNONZERO_ORIGINAL_YXZ')),('nm',('NORMALISE_NAMED_SQUARED',)),('hd',('NORMALISE_SQUARE_HELPER',))):
    for idx,na in((1,0),(0,1),(0,2),(0,3),(0,4)):
      for push in(0,1):
        for f in('','U'):
          vs.append(('%s_%s_i%d%d_p%d_%s'%(bn,nn,idx,na,push,f),mk2(b,n,idx,fa,fr0,push,f,1,na)))
sweep(vs)
