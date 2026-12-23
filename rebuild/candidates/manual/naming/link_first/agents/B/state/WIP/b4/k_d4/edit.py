# four shared headers, one add-only opt-in (hd4 holds the edited text, made from HEAD's)
import difflib
OKDEL=('FABLE_STATIC_ASSERT(','class CUnknown : ','class CBaseFilter : ','class CBasePin : ','class CBaseOutputPin : ','struct IUnknown {')   # these lines only gain the macro FABLE_AM_NOVTABLE, empty without the opt-in
for c in ('CBaseVideoRenderer','CTextureRenderer','CBasePin','CBaseOutputPin'):
    p='/opt/fable_lane/p9_b4/w2/rebuild/include/engine/%s.h'%c; b=open(p,newline='',encoding='utf-8').read(); n=open('/opt/fable_lane/p9_b4/hd4/%s.h'%c,encoding='utf-8').read()
    nc=lambda t:[y.split('//')[0].rstrip() for y in t.split('\n')]; d=[l[2:] for l in difflib.ndiff(nc(b.replace('\r\n','\n')),nc(n)) if l[:1]=='-' and l[2:].strip()]; d=[l for l in d if not l.startswith(OKDEL)]; assert not d,d
    open(p,'w',newline='',encoding='utf-8').write(n.replace('\n','\r\n') if '\r\n' in b else n)
