"""E4_CALLS_2, part 11: own names of NParticleEngine::CParticleEmitterDatabase (Ego_r.pdb / FableWin.pdb); 0x00AE8810 is Save"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
from g1 import sub
R='00ae85b0 00ae85f0 00ae8980 00ae89e0 00ae8bf0 00ae8810'.split(); fresh(*R)
for a in R:
    t,n=rd(path(a)); m=re.compile(r'^struct CParticleEmitterDatabase \{(.*?)^\};\n',re.S|re.M).search(t); assert m,a
    t=t[:m.start()]+'namespace NParticleEngine {\nclass CParticleEmitterDatabase { public:'+m[1]+'};\n}\n'+t[m.end():]
    i=t.index('};\n}\n',m.start()); t=t[:i]+re.sub(r'(?<!NParticleEngine::)(?<![\w:~])CParticleEmitterDatabase::','NParticleEngine::CParticleEmitterDatabase::',t[i:]); wr(path(a),t,n)
sub('00ae85b0',(r'(GetEmitterTemplateHandleFromName\(const CCharString& name\))(;|$)',r'\1 const\2'))
sub('00ae85f0',(r'^(\s*)(void CreateSymbolMap\(\);)',r'protected:\n\1\2'))
sub('00ae89e0',(r'GetEmitterTemplate\(long handle, long index\)','GetEmitterTemplate(long handle, bool index)'),(r'GetEmitterTemplate\(CEmitterPointer& out, long index\)','GetEmitterTemplate(CEmitterPointer& out, bool index)'))
sub('00ae8810',(r'^(\s*)void GenerateHeaderFile\(const CCharString& filename, const NParticleEngine::CEmitterDatabaseSerialiseInfo& info\);',r'protected:\n\1void Save(CAFile& file, const CEmitterDatabaseSerialiseInfo& info);'),
 (r'::GenerateHeaderFile\(const CCharString& filename, const NParticleEngine::CEmitterDatabaseSerialiseInfo& info\)$','::Save(CAFile& file, const CEmitterDatabaseSerialiseInfo& info)'),
 (r'^    void SaveToFile\(const CCharString& filename\);  ','    void SaveToFile(CAFile& file) const;           '),(r'^class CCharString \{ public:',lambda m:'class CCharString;\nclass CAFile { public:\n    static CCharString __fastcall GetRelativeFilePath(const CCharString& path, const CCharString& relativeTo);   // 0x00998570\n};\n'+m[0]),
 (r'^CCharString __fastcall GetRelativePathName\(.*\n',''),(r'WriteString\(GetRelativePathName\(','WriteString(CAFile::GetRelativeFilePath('),(r'SaveToFile\(filename\)','SaveToFile(file)'))
