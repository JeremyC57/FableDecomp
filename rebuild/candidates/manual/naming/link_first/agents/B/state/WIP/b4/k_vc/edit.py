# three shared headers, add-only opt-ins (hvc holds the edited text, made from HEAD's)
import difflib,re
for c in ('CAbilityTrackDef','CAbilityTrackLevelDef','CAppearanceModifierScalingDef'):
    p='/opt/fable_lane/p9_b4/w2/rebuild/include/engine/%s.h'%c; b=open(p,newline='',encoding='utf-8').read(); n=open('/opt/fable_lane/p9_b4/hvc/engine/%s.h'%c,encoding='utf-8').read()
    h=b.replace('\r\n','\n'); d=[l for l in difflib.ndiff(h.split('\n'),n.split('\n')) if l[:1]=='-' and 'FABLE_STATIC_ASSERT(' not in l]; assert not d,d
    open(p,'w',newline='',encoding='utf-8').write(n.replace('\n','\r\n') if '\r\n' in b else n)
