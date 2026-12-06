# runs/rsPT (agent BEH18, PRIORITY beh18): 0x00832840 CThingAICreature::OnCollision drops its last local class
- The local `class CTCPerceiveThing { GetPerceivedThing const; SetAsDirectlyAwareOfPerceivedThing; }` is gone. No header edit is needed:
  engine/CTCPerceiveThing.h already has the polymorphic `FABLE_RETAIL_CTCPERCEIVETHING` class (CTCBase at +0, RTTI) declaring
  GetPerceivedThing (0x007446A0) and the NF68 opt-in `FABLE_RETAIL_CTCPERCEIVETHING_SETASDIRECTLYAWARE` declaring
  ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ out of line (Ego_r 0x007574B0 + FableWin 0x0258BC70; retail 0x007449B0).
  BEH17's HEADER_REQUESTS line for CTCPerceiveThing.h is therefore withdrawn. The row defines those two macros and includes the header.
- Grade: RELOCATION_MATCH PASS, strict headers + strict leaf, 0 WARN lines (HEAD graded here gives WARN SHARED_HEADER_AVAILABLE, i.e. needed non-strict). Object identical to HEAD's (comdatcmp 16 / 16). pk_all
  EQ 3 NEQ 0 NOADDR 11; vtgate2 GATE2 OK. No name, table or tracker change (EXPECTED_MOVES empty).
- Follow-up: the row keeps HEAD's C-style downcast `(CTCPerceiveThing*)&GetTC(TCI_PERCEIVE_THING)`; the typed GetTC<T> needs
  CTCPerceiveThing::StatGetInterfaceType, which this class branch declares only under other opt-ins (_CTCTARGETINGAI_ATTACK / CTHINGGAMEOBJECT_ONHIT).
