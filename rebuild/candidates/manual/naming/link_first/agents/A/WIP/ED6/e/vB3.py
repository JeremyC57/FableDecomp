CP='engine/CIVCountedPointer.h'; CT='    CIVCountedPointer(const CIVCountedPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }\n#endif\n#if defined(FABLE_RETAIL_CIVCOUNTEDPOINTER_COUNTED_COPY)'
SR='engine/CSubtitleRenderer.h'; HL='        bool        Split;                                   // +0x10\n'; H=lambda s: HL+'        CEmbeddedHighlight(const CEmbeddedHighlight& o) : '+s+' { }\n'
DE='engine/CDisplayEngine.h'; AL='return (unsigned char)(ScreenFadeOutInfo.GetFadeInOutAlpha() * 255.0f);'
RD='        --Info->RefCount;\n'; Z='            Info->DeleteFunc(Info->Data);\n            delete Info;\n'
V=[
('0043f450','no reference counted',CT,CT.replace(' if (Object) Object->AddRef();',''),CP),
('0043f450','two references counted',CT,CT.replace('Object->AddRef(); }','{ Object->AddRef(); Object->AddRef(); } }'),CP),
('0043f450','pointer not copied',CT,CT.replace('Object(other.Object)','Object(0)'),CP),
('004364c0','scaled by 256',AL,AL.replace('255.0f','256.0f'),DE),
('004364c0','rounded',AL,AL.replace('255.0f)','255.0f + 0.5f)'),DE),
('004364c0','inverted',AL,AL.replace('(ScreenFadeOutInfo','(255.0f - ScreenFadeOutInfo'),DE),
('00493617','split flag not copied',HL,H('Text(o.Text), CharIndex(o.CharIndex), Offset(o.Offset)'),SR),
('00493617','index not copied',HL,H('Text(o.Text), Offset(o.Offset), Split(o.Split)'),SR),
('00493617','text of the wrong object',HL,H('Text(Text), CharIndex(o.CharIndex), Offset(o.Offset), Split(o.Split)'),SR),
('00493617','offset swapped',HL,H('Text(o.Text), CharIndex(o.CharIndex), Offset(o.Offset.Y, o.Offset.X), Split(o.Split)'),SR),
('0064a3ed','lowest id','if(ploop_element->ID>highest_id)','if(ploop_element->ID<highest_id)'),
('0064a3ed','id not advanced','highest_id+1;','highest_id;'),
('0064a3ed','other scale','*=0.7f','*=0.75f'),
('0064a3ed','reference of the parameter kept',RD,''),
('0064a3ed','script id always kept','if(pactive_quest)pelement','if(!CQuestManager::Get().GetPActiveQuest())pelement'),
('00655eea','reference not given back',RD,''),
('00655eea','released one too early','Info->RefCount == 0','Info->RefCount <= 1'),
('00655eea','count block kept',Z,Z.replace('            delete Info;\n','')),
('00655eea','object not destroyed',Z,Z.replace('            Info->DeleteFunc(Info->Data);\n','')),
('00655eea','pointer left in the node','    Data = 0;\n',''),
('00655eea','returns the node before','return iterator((_Node*)__next_node);','return iterator((_Node*)__prev_node);'),
('00655eea','node not freed','        this->_M_node.deallocate(__n, 1);\n',''),
]
