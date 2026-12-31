new(S,'00d408b0',com('00d408b0')+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n'+P2%((c,)*5)+'''// Parent flag meaning remains inferred/unknown; only its native offset is asserted.
struct NativeParent {unsigned char UnrecoveredPrefix[0x4c];bool ScriptFlag;};
'''+ENT%('CQ_GuildTrainingScript','','CSpeedFriend','CQ_GuildTrainingScript','CSpeedFriend','NativeParent')+'''void NScript::CQ_GuildTrainingScript::CSpeedFriend::Main()
{
    { NScript::CIsThingConscious conscious(Me); SetPredicate(conscious); }
    Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase resource;
    if (resource.IsValid()) resource.Release();
    while (!Game->StartScriptingEntity(Me, resource, (EScriptAIPriority)4)) { Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
    if (IsActiveThreadTerminating()) return;
    Game->SetIsPushableByHero(Me, false);
    do { Game->NewScriptFrame(); } while (!IsActiveThreadTerminating());
}
''')
