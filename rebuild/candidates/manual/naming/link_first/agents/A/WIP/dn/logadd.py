import datetime,sys
f='docs/journal/2026-11/COORDINATION_LOG.md'; b=open(f,'rb').read(); nl=b'\r\n' if b'\r\n' in b[-2000:] else b'\n'
t=datetime.datetime.utcnow().strftime('%Y-%m-%d %H:%M'); body=open(sys.argv[2]).read().strip()
s=f'\n## {t} UTC A: {sys.argv[1]} (A->C)\n\n{body}\n'
open(f,'ab').write((b'' if b.endswith(b'\n') else nl)+s.encode().replace(b'\n',nl))
