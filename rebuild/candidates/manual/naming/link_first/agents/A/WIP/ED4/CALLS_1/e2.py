import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
ed('008d75d0',('#include "engine/CTCCarrying.h" ','#define FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON\n#include "engine/CTCCarrying.h" '))
ed('00658f41',('    long GetKindQuery();                        // 0x00661FF0\n',''),('villager.GetPItem()->GetKindQuery() == 1','reinterpret_cast<const CThingCreatureBase*>(villager.GetPItem())->GetSex() == SEX_MALE'),
 ('class CThingAICreature {\npublic:','enum ESex { SEX_NONE = 0, SEX_MALE = 1, SEX_FEMALE = 2 };\n#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX_DECL\n#include "engine/CThingCreatureBase.h"\nclass CThingAICreature {\npublic:'),
 ('whose creature-type query (0x00661FF0) is 1','whose GetSex() (0x00661FF0) is SEX_MALE'),('the creature query 0x00661FF0 (manifest "CPixelShader::CountReferences" is a propagated\n//          label; returns a long, 1 = the counted kind)','CThingCreatureBase::GetSex 0x00661FF0'))
ed('008330d0',('    ESex GetSex() const;                                // 0x00661FF0 (CThingCreatureBase)\n',''),('''class CThingCreatureBase : public CThingGameObject
{
public:
''','''class CThingCreatureBase : public CThingGameObject
{
public:
    ESex GetSex() const;                                // 0x00661FF0
'''))
