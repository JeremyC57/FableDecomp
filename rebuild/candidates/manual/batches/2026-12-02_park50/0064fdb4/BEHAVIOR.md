# Rendering fixture

The VC7 test object leaves DrawAt undefined. Linking the fixture alone produces exactly that unresolved reference. The production object supplies it for all 318 cases. The fixture constructs the actual quest-bar type with six CEnginePrimitiveHandles. Controlled vtables provide graphic dimensions, target identity and the engine's persistent-primitive submission interface. The submission hook records the index, layer, colour and bounds of each sprite. The fixture also checks graphic query order, returned height and the actual inlined Clear's reference-count and handle effects.

The cases cover 288 combinations of the two optional icons, three scales, four progress values, three GUI opacity values and two target identities. Five early exits cover a missing, dead or suspended watched thing and a missing or dead hero. Twenty-five additional cases cover signed widths and the boundary for drawing the middle and fill. An independent floor function and direct expected geometry supply the numeric assertions.

The paired build sets FABLE_QUEST_BAR_LINK_POINTER_OWNER. Its native MAP selects both the production DrawAt object and the separately built raw-first comparison object, and the same 318 cases pass. The ordinary single-row fixture supplies that external dependency using the shared implementation for the stand-alone catalog check.
