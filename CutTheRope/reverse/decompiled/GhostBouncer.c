// Cut the Rope 2.6 (iOS) -[ GhostBouncer ] decompiled by Ghidra

// ===== -[GhostBouncer initWithPosX:Y:Width:AndAngle:] @ 0x9ac41 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[GhostBouncer playTimeline:] @ 0x9be51 =====

/* Function Stack Size: 0xc bytes */

void GhostBouncer::playTimeline_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  int iVar4;
  undefined8 uVar5;
  ID local_1c;
  undefined *local_18;
  
  puVar1 = PTR_s_getCurrentTimelineIndex_00382b4c;
  iVar2 = BaseElement::getCurrentTimelineIndex(param_1,PTR_s_getCurrentTimelineIndex_00382b4c);
  if (iVar2 != 0xb) {
    if (((param_3 != 0xb) &&
        (iVar2 = BaseElement::getCurrentTimelineIndex(param_1,puVar1), iVar2 == 10)) &&
       (IVar3 = BaseElement::getCurrentTimeline(param_1,PTR_s_getCurrentTimeline_003829e4),
       *(int *)(IVar3 + *(int *)PTR_state_00320cbc) != 0)) {
      iVar4 = *(int *)PTR_color_003209b4;
      uVar5 = *(undefined8 *)(PTR_DAT_0032098c + 8);
      *(undefined8 *)(iVar4 + param_1) = *(undefined8 *)PTR_DAT_0032098c;
      ((undefined8 *)(iVar4 + param_1))[1] = uVar5;
    }
    local_18 = PTR_GhostBouncer_00388a68;
    local_1c = param_1;
    BaseElement::playTimeline_((ID)&local_1c,PTR_s_playTimeline__00382318,param_3);
  }
  return;
}



// ===== -[GhostBouncer draw] @ 0x9bef5 =====

/* Function Stack Size: 0x8 bytes */

void GhostBouncer::draw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID local_18;
  undefined *local_14;
  
  IVar2 = backCloud(param_1,PTR_s_backCloud_00383940);
  puVar1 = PTR_s_draw_003821dc;
  draw(IVar2,PTR_s_draw_003821dc);
  IVar2 = backCloud2(param_1,PTR_s_backCloud2_00383938);
  draw(IVar2,puVar1);
  local_14 = PTR_GhostBouncer_00388a68;
  local_18 = param_1;
  GameObject::draw((ID)&local_18,puVar1);
  return;
}



// ===== -[GhostBouncer dealloc] @ 0x9bf55 =====

/* Function Stack Size: 0x8 bytes */

void GhostBouncer::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setBackCloud_(param_1,PTR_s_setBackCloud__0038393c,0);
  setBackCloud2_(param_1,PTR_s_setBackCloud2__00383934,0);
  local_10 = PTR_GhostBouncer_00388a68;
  local_14 = param_1;
  GameObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[GhostBouncer backCloud] @ 0x9bfad =====

/* Function Stack Size: 0x8 bytes */

ID GhostBouncer::backCloud(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _backCloud);
}



// ===== -[GhostBouncer setBackCloud:] @ 0x9bfbd =====

/* Function Stack Size: 0xc bytes */

void GhostBouncer::setBackCloud_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_backCloud);
  return;
}



// ===== -[GhostBouncer backCloud2] @ 0x9bfcd =====

/* Function Stack Size: 0x8 bytes */

ID GhostBouncer::backCloud2(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _backCloud2);
}



// ===== -[GhostBouncer setBackCloud2:] @ 0x9bfdd =====

/* Function Stack Size: 0xc bytes */

void GhostBouncer::setBackCloud2_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_backCloud2);
  return;
}



