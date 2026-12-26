"""bcfix2.py: wording of the bc README after readme_tabs.py and bcfix.py (idempotent)"""
import os
p=os.environ['L']+'/k/C_BANK_CLASS_1.README.md'; t=open(p).read(); n=0
for a,b in (('`??_7?$PKCTRItemAdapter@VCStreamSoundBank@@@@6B@`','`PKCTRItemAdapter<CStreamSoundBank>`'),('`CSystem@LHA`','`LHA::CSystem`'),('`CBank@LHA`','`LHA::CBank`'),
 ('| `PKSerialiseCWriter` | 0x012B1AA0 | 2 | not on the list | 2 | 0x00C09110 0x00C09860 |','| `PKSerialiseCWriter` | 0x012B1AA0 | 2 | not on the list | 2 | 0x00C08D20 0x00C09110 0x00C09860 0x00C09AD0 0x00C09AE0 |'),
 ('It writes the one name into the headers, takes the typedef and the switch out and removes libpk/CScriptHost.h; it changes no name and no byte.','It writes the one name into the headers, takes the typedef out and removes libpk/CScriptHost.h; it changes no name and no byte. FABLE_RETAIL_BANK_CLASS stays in libpk/CStreamSoundBank.h as an ordinary opt-in for the class.'),
 ('Account A agreed to this (log, 2026-12-26 14:15 UTC).','Account A agreed to this (log, 2026-12-26 14:15 and 16:29 UTC).')):
    c=t.count(a); n+=c; t=t.replace(a,b); print(c,a[:60])
open(p,'w').write(t)
