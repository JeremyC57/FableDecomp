V=[
('005079c0','starts at region 0','for (unsigned long i = 1; i < count; ++i)','for (unsigned long i = 0; i < count; ++i)'),('005079c0','region 0 loaded from text','if (index > 0) {','if (index >= 0) {'),('005079c0','unknown block not skipped','        else\n            SkipPastText(parser, "END_REGION");\n',''),
('005079c0','other marker','ReadUntilPastText(parser, "END_REGION")','ReadUntilPastText(parser, "END")'),('005079c0','state before the name','            Regions[i].Name = name;\n            Regions[i].TransferGameState(context);','            Regions[i].TransferGameState(context);\n            Regions[i].Name = name;'),
('005079c0','defaults off','CPersistContext regionContext(regionParser, 0, true, 0, 0, 0);','CPersistContext regionContext(regionParser, 0, false, 0, 0, 0);'),('005079c0','block loaded from the outer context','TransferGameState(regionContext)','TransferGameState(context)'),('005079c0','count written as 1','unsigned long count = 0;','unsigned long count = 1;'),
('005079c0','saves when loading','    case MODE_LOAD_BINARY:\n','    case MODE_CLEAR:\n'),
]
