// Cut the Rope 2.6 (iOS) -[ BoxGap ] decompiled by Ghidra

// ===== -[BoxGap initWithPosX:Y:angle:radius:activeTime:] @ 0xddf41 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[BoxGap makeActiveWithMouse:candyPoint:] @ 0xde771 =====

/* Function Stack Size: 0x10 bytes */

void BoxGap::makeActiveWithMouse_candyPoint_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  BaseElement::addChild_(param_1,PTR_s_addChild__00382194,param_3);
  puVar1 = PTR_s_getChild__003822bc;
  *(ID *)(param_1 + gapMouse) = param_3;
  IVar3 = _objc_msgSend(param_3,puVar1,0);
  iVar5 = candyPoint;
  *(undefined1 *)(IVar3 + *(int *)PTR_visible_003209d4) = 0;
  puVar1 = PTR_x_00320964;
  *(ID *)(param_1 + iVar5) = param_4;
  puVar2 = PTR_rotation_003209c0;
  iVar4 = *(int *)PTR_y_00320968;
  *(undefined4 *)(*(int *)puVar1 + param_3) = *(undefined4 *)(param_1 + *(int *)puVar1);
  iVar6 = *(int *)puVar2;
  *(undefined4 *)(iVar4 + param_3) = *(undefined4 *)(param_1 + iVar4);
  puVar2 = PTR_s_getTimeline__00382284;
  uVar8 = *(undefined4 *)(mouseRotation + param_1);
  *(undefined4 *)(param_3 + iVar6) = uVar8;
  IVar3 = _objc_msgSend(param_3,puVar2,uVar8,0);
  puVar1 = PTR_s_setDelegate__00382240;
  _objc_msgSend(IVar3,PTR_s_setDelegate__00382240,param_1);
  IVar3 = _objc_msgSend(param_3,puVar2,1);
  _objc_msgSend(IVar3,puVar1,param_1);
  IVar3 = _objc_msgSend(param_3,puVar2,4);
  _objc_msgSend(IVar3,puVar1,param_1);
  IVar3 = _objc_msgSend(param_3,puVar2,5);
  _objc_msgSend(IVar3,puVar1,param_1);
  _objc_msgSend(param_3,PTR_s_addTimeline_withID__0038292c,
                *(undefined4 *)(param_1 + mouseBounceTimeline),6);
  iVar5 = *(int *)(param_1 + iVar5);
  if (iVar5 != 0) {
    iVar4 = *(int *)PTR_prevPos_00320b44;
    uVar7 = *(undefined4 *)(param_1 + mouseAppearCandyPos);
    iVar6 = *(int *)PTR_pos_00320bdc;
    uVar8 = *(undefined4 *)(mouseAppearCandyPos + param_1 + 4);
    *(undefined4 *)(iVar5 + iVar4) = uVar7;
    *(undefined4 *)(iVar4 + iVar5 + 4) = uVar8;
    *(undefined4 *)(iVar5 + iVar6) = uVar7;
    *(undefined4 *)(iVar5 + iVar6 + 4) = uVar8;
  }
  _objc_msgSend(param_3,PTR_s_playTimeline__00382318,(uint)(iVar5 != 0));
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5f);
  return;
}



// ===== -[BoxGap makeInactive] @ 0xde949 =====

/* Function Stack Size: 0x8 bytes */

void BoxGap::makeInactive(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  undefined4 uVar3;
  
  iVar1 = gapMouse;
  IVar2 = *(ID *)(param_1 + gapMouse);
  if (*(int *)(param_1 + candyPoint) == 0) {
    IVar2 = _objc_msgSend(IVar2,PTR_s_getChild__003822bc,0);
    *(undefined1 *)(IVar2 + *(int *)PTR_visible_003209d4) = 0;
    IVar2 = *(ID *)(param_1 + iVar1);
    uVar3 = 4;
  }
  else {
    uVar3 = 5;
  }
  _objc_msgSend(IVar2,PTR_s_playTimeline__00382318,uVar3);
  *(undefined4 *)(param_1 + elapsedTime) = 0;
  *(undefined1 *)(param_1 + isActive) = 0;
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_removeTimeline__00382b74,6);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + delegate),PTR_s_gapBecameInactive_00384424);
  return;
}



// ===== -[BoxGap canCatchCandy:] @ 0xdea09 =====

/* Function Stack Size: 0xc bytes */

bool BoxGap::canCatchCandy_(ID param_1,SEL param_2,ID param_3)

{
  float fVar1;
  
  fVar1 = (float)FUN_0007b54c(*(undefined4 *)(param_1 + *(int *)PTR_x_00320964),
                              *(undefined4 *)(param_1 + *(int *)PTR_y_00320968),
                              *(undefined4 *)(param_3 + *(int *)PTR_pos_00320bdc),
                              *(undefined4 *)(param_3 + *(int *)PTR_pos_00320bdc + 4));
  return (uint)(fVar1 < *(float *)(radius + param_1));
}



// ===== -[BoxGap catchCandy:] @ 0xdea79 =====

/* Function Stack Size: 0xc bytes */

void BoxGap::catchCandy_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  puVar2 = PTR_disableGravity_00320bd4;
  *(ID *)(param_1 + candyPoint) = param_3;
  puVar1 = PTR_prevPos_00320b44;
  *(undefined1 *)(param_3 + *(int *)puVar2) = 1;
  puVar2 = PTR_posDelta_00320be0;
  iVar5 = *(int *)puVar1;
  iVar4 = *(int *)PTR_pos_00320bdc;
  uVar6 = *(undefined4 *)(mouseAppearCandyPos + param_1 + 0x1c);
  uVar3 = *(undefined4 *)(mouseAppearCandyPos + param_1 + 0x18);
  *(undefined4 *)(param_3 + iVar5) = uVar3;
  *(undefined4 *)(iVar5 + param_3 + 4) = uVar6;
  *(undefined4 *)(param_3 + iVar4) = uVar3;
  *(undefined4 *)(param_3 + iVar4 + 4) = uVar6;
  iVar4 = gapMouse;
  iVar5 = *(int *)puVar2;
  *(undefined4 *)(param_3 + iVar5) = 0;
  *(undefined4 *)(iVar5 + param_3 + 4) = 0;
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_setDrawQuad__0038269c,0x18);
  puVar1 = PTR_s_playTimeline__00382318;
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_playTimeline__00382318,6);
  _objc_msgSend(*(ID *)(param_1 + candyMover),puVar1,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5d);
  return;
}



// ===== -[BoxGap releaseCandy] @ 0xdeb69 =====

/* Function Stack Size: 0x8 bytes */

void BoxGap::releaseCandy(ID param_1,SEL param_2)

{
  int iVar1;
  
  iVar1 = candyPoint;
  *(undefined1 *)(*(int *)(param_1 + candyPoint) + *(int *)PTR_disableGravity_00320bd4) = 0;
  *(undefined4 *)(param_1 + iVar1) = 0;
  makeInactive(param_1,PTR_s_makeInactive_00384428);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5e);
  return;
}



// ===== -[BoxGap isHoldingCandy] @ 0xdebc9 =====

/* Function Stack Size: 0x8 bytes */

bool BoxGap::isHoldingCandy(ID param_1,SEL param_2)

{
  return (uint)(*(int *)(param_1 + candyPoint) != 0);
}



// ===== -[BoxGap timelineFinished:] @ 0xdebe1 =====

/* Function Stack Size: 0xc bytes */

void BoxGap::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  u_int32_t uVar3;
  undefined4 uVar4;
  undefined **ppuVar5;
  undefined *puVar6;
  
  iVar1 = gapMouse;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + gapMouse),PTR_s_getCurrentTimelineIndex_00382b4c);
  puVar6 = PTR_s_playTimeline__00382318;
  switch(IVar2) {
  case 0:
    *(undefined4 *)(param_1 + elapsedTime) = 0;
    *(undefined1 *)(param_1 + isActive) = 1;
    uVar3 = _arc4random();
    puVar6 = PTR_s_playTimeline__00382318;
    if ((uVar3 & 1) != 0) {
      _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_playTimeline__00382318,2);
      IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_getChild__003822bc,0);
      *(undefined1 *)(IVar2 + *(int *)PTR_visible_003209d4) = 1;
      _objc_msgSend(IVar2,puVar6,0);
    }
    break;
  case 1:
    *(undefined4 *)(param_1 + elapsedTime) = 0;
    _objc_msgSend(*(ID *)(param_1 + iVar1),puVar6,3);
    *(undefined1 *)(param_1 + isActive) = 1;
    break;
  default:
    FUN_0006462c(&cf_Unknownmouseanimation,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/BoxGap.m",0x103
                 ,"-[BoxGap timelineFinished:]");
    return;
  case 4:
  case 5:
    BaseElement::removeChild_(param_1,PTR_s_removeChild__00382294,*(ID *)(param_1 + iVar1));
    ppuVar5 = &PTR_s_gapEndedDissapear_00384430;
    goto LAB_000ded3c;
  case 6:
    uVar4 = *(undefined4 *)(param_1 + iVar1);
    goto LAB_0028762c;
  }
  ppuVar5 = &PTR_s_gapBecameActive_0038442c;
LAB_000ded3c:
  uVar4 = *(undefined4 *)(param_1 + delegate);
  puVar6 = *ppuVar5;
LAB_0028762c:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar4,puVar6);
  return;
}



// ===== -[BoxGap timeline:reachedKeyFrame:withIndex:] @ 0xded69 =====

/* Function Stack Size: 0x14 bytes */

void BoxGap::timeline_reachedKeyFrame_withIndex_
               (ID param_1,SEL param_2,ID param_3,KeyFrame *param_4,int param_5)

{
  ID IVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  IVar1 = _objc_msgSend(*(ID *)(param_1 + gapMouse),PTR_s_getCurrentTimelineIndex_00382b4c);
  if (IVar1 == 1) {
    iVar4 = *(int *)(param_1 + candyPoint);
    iVar5 = *(int *)PTR_prevPos_00320b44;
    uVar6 = *(undefined4 *)(mouseAppearCandyPos + param_1 + param_5 * 8);
    iVar2 = *(int *)PTR_pos_00320bdc;
    uVar3 = *(undefined4 *)(mouseAppearCandyPos + param_1 + param_5 * 8 + 4);
    *(undefined4 *)(iVar4 + iVar5) = uVar6;
    *(undefined4 *)(iVar5 + iVar4 + 4) = uVar3;
    *(undefined4 *)(iVar4 + iVar2) = uVar6;
    *(undefined4 *)(iVar2 + iVar4 + 4) = uVar3;
    return;
  }
  if (IVar1 == 5) {
    if (param_5 == 3) {
      return;
    }
    iVar4 = *(int *)(param_1 + candyPoint);
    iVar5 = *(int *)PTR_prevPos_00320b44;
    uVar6 = *(undefined4 *)(mouseDisappearCandyPos + param_1 + param_5 * 8);
    iVar2 = *(int *)PTR_pos_00320bdc;
    uVar3 = *(undefined4 *)(mouseDisappearCandyPos + param_1 + param_5 * 8 + 4);
    *(undefined4 *)(iVar4 + iVar5) = uVar6;
    *(undefined4 *)(iVar5 + iVar4 + 4) = uVar3;
    *(undefined4 *)(iVar4 + iVar2) = uVar6;
    *(undefined4 *)(iVar2 + iVar4 + 4) = uVar3;
  }
  return;
}



// ===== -[BoxGap update:] @ 0xdee45 =====

/* Function Stack Size: 0xc bytes */

void __thiscall BoxGap::update_(BoxGap *this,ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 extraout_s1;
  undefined8 uVar6;
  BoxGap *local_20;
  undefined *local_1c;
  
  puVar1 = PTR_s_update__0038240c;
  local_1c = PTR_BoxGap_00388b9c;
  local_20 = this;
  GameObject::update_((GameObject *)&local_20,(ID)PTR_s_update__0038240c,param_2,param_3);
  iVar2 = candyMover;
  _objc_msgSend(*(ID *)(this + candyMover),puVar1,param_2);
  puVar1 = PTR_s_getTimeline__00382284;
  if (this[isActive] != (BoxGap)0x0) {
    uVar6 = FloatVectorAdd(CONCAT44(extraout_s1,*(undefined4 *)(this + elapsedTime)),
                           CONCAT44(param_2,param_2),2);
    *(int *)(this + elapsedTime) = (int)uVar6;
    IVar3 = _objc_msgSend(*(ID *)(this + iVar2),puVar1,(int)uVar6,0);
    if ((*(int *)(IVar3 + *(int *)PTR_state_00320cbc) != 0) &&
       (IVar3 = *(ID *)(this + candyPoint), IVar3 != 0)) {
      uVar5 = *(undefined4 *)(*(int *)(this + iVar2) + *(int *)PTR_y_00320968);
      uVar4 = *(undefined4 *)(*(int *)(this + iVar2) + *(int *)PTR_x_00320964);
      _objc_msgSend(IVar3,PTR_s_setPrevPos__00382bb0,uVar4,uVar5);
      _objc_msgSend(IVar3,PTR_s_setPos__00382bac,uVar4,uVar5);
    }
  }
  if ((*(float *)(this + activeTime) <= *(float *)(this + elapsedTime)) &&
     (IVar3 = _objc_msgSend(*(ID *)(this + gapMouse),PTR_s_getTimeline__00382284,6),
     *(int *)(IVar3 + *(int *)PTR_state_00320cbc) == 0)) {
    makeInactive((ID)this,PTR_s_makeInactive_00384428);
  }
  return;
}



// ===== -[BoxGap onTouchDownX:Y:] @ 0xdefc9 =====

/* Function Stack Size: 0x10 bytes */

bool BoxGap::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  float fVar1;
  ID IVar2;
  
  fVar1 = (float)FUN_0007b54c(*(undefined4 *)(param_1 + *(int *)PTR_x_00320964),
                              *(undefined4 *)(param_1 + *(int *)PTR_y_00320968));
  if ((fVar1 < *(float *)(radius + param_1)) &&
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + gapMouse),PTR_s_getCurrentTimelineIndex_00382b4c),
     IVar2 != 6)) {
    return 1;
  }
  return 0;
}



// ===== -[BoxGap dealloc] @ 0xdf041 =====

/* Function Stack Size: 0x8 bytes */

void BoxGap::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  ID local_18;
  undefined *local_14;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + mouseBounceTimeline),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + candyMover),op);
  local_14 = PTR_BoxGap_00388b9c;
  local_18 = param_1;
  GameObject::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[BoxGap delegate] @ 0xdf0a5 =====

/* Function Stack Size: 0x8 bytes */

ID BoxGap::delegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + delegate);
}



// ===== -[BoxGap setDelegate:] @ 0xdf0b5 =====

/* Function Stack Size: 0xc bytes */

void BoxGap::setDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + delegate) = param_3;
  return;
}



// ===== -[BoxGap candyPoint] @ 0xdf0c5 =====

/* Function Stack Size: 0x8 bytes */

ID BoxGap::candyPoint(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + candyPoint);
}



// ===== -[BoxGap setCandyPoint:] @ 0xdf0d5 =====

/* Function Stack Size: 0xc bytes */

void BoxGap::setCandyPoint_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + candyPoint) = param_3;
  return;
}



// ===== -[BoxGap isActive] @ 0xdf0e5 =====

/* Function Stack Size: 0x8 bytes */

bool BoxGap::isActive(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isActive);
}



