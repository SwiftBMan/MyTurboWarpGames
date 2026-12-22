// Cut the Rope 2.6 (iOS) -[ HiddenElement ] decompiled by Ghidra

// ===== -[HiddenElement playPetalAnimation] @ 0xb6205 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::playPetalAnimation(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  int iVar4;
  ID IVar5;
  
  IVar3 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x3369c8);
  iVar4 = BaseElement::childsCount(IVar3,PTR_s_childsCount_00382608);
  puVar2 = PTR_s_playTimeline__00382318;
  puVar1 = PTR_s_getChild__003822bc;
  while (0 < (int)iVar4) {
    iVar4 = iVar4 - 1;
    IVar5 = BaseElement::getChild_(IVar3,puVar1,iVar4);
    IVar5 = BaseElement::getChild_(IVar5,puVar1,0);
    BaseElement::playTimeline_(IVar5,puVar2,0);
  }
  return;
}



// ===== -[HiddenElement createAnimation] @ 0xb6281 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::createAnimation(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  float fVar5;
  float fVar6;
  undefined1 auVar7 [28];
  undefined *puVar8;
  undefined *puVar9;
  ID IVar10;
  int iVar11;
  undefined4 *puVar12;
  float *pfVar13;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 in_stack_ffffffc8;
  
  IVar10 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar10 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar10,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
  puVar9 = PTR_s_addKeyFrame__00382310;
  puVar12 = (undefined4 *)(param_1 + *(int *)PTR_x_00320964);
  pfVar13 = (float *)(param_1 + *(int *)PTR_y_00320968);
  uVar15 = FPToFixed(CONCAT44(extraout_s3,*puVar12),0,0,3,0x20);
  uVar14 = FPToFixed(CONCAT44(extraout_s1,*pfVar13),0,0,3,0x20);
  uVar15 = FixedToFP(uVar15,0,0,0,0x20);
  uVar14 = FixedToFP(uVar14,0,0,0,0x20);
  auVar7._4_4_ = (int)uVar15;
  auVar7._0_4_ = 2;
  auVar7._8_4_ = (int)uVar14;
  auVar7._12_8_ = in_stack_ffffffc8;
  auVar7._20_8_ = 0;
  Timeline::addKeyFrame_(IVar10,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar7 << 0x40));
  puVar8 = PTR_DAT_00320914;
  fVar6 = 3.0;
  fVar5 = 3.0;
  if (*PTR_DAT_00320914 != '\0') {
    fVar5 = 6.0;
  }
  uVar14 = FPToFixed(CONCAT44(extraout_s1_00,*puVar12),0,0,3,0x20);
  uVar14 = FixedToFP(uVar14,0,0,0,0x20);
  uVar15 = FixedToFP(CONCAT44(extraout_s3_00,(int)(longlong)(*pfVar13 - fVar5)),0,0,0,0x20);
  KVar1.field3_0xc.field0.field0_0x0 = (float)(int)uVar14;
  KVar1.field2_0x8 = 3;
  KVar1.field3_0xc.field0.field1_0x4 = (float)(int)uVar15;
  KVar1.field3_0xc._8_8_ = in_stack_ffffffc8;
  KVar1.field0_0x0 = 0.5;
  KVar1.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar10,puVar9,KVar1);
  uVar15 = FPToFixed(CONCAT44(extraout_s1_01,*pfVar13),0,0,3,0x20);
  uVar14 = FPToFixed(CONCAT44(extraout_s3_01,*puVar12),0,0,3,0x20);
  uVar15 = FixedToFP(uVar15,0,0,0,0x20);
  uVar14 = FixedToFP(uVar14,0,0,0,0x20);
  KVar2.field3_0xc.field0.field0_0x0 = (float)(int)uVar14;
  KVar2.field2_0x8 = 2;
  KVar2.field3_0xc.field0.field1_0x4 = (float)(int)uVar15;
  KVar2.field3_0xc._8_8_ = in_stack_ffffffc8;
  KVar2.field0_0x0 = 0.5;
  KVar2.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar10,puVar9,KVar2);
  if (*puVar8 != '\0') {
    fVar6 = 6.0;
  }
  uVar14 = FPToFixed(CONCAT44(extraout_s1_02,*puVar12),0,0,3,0x20);
  uVar15 = FixedToFP(CONCAT44(extraout_s3_02,(int)(longlong)(*pfVar13 + fVar6)),0,0,0,0x20);
  uVar14 = FixedToFP(uVar14,0,0,0,0x20);
  KVar3.field3_0xc.field0.field0_0x0 = (float)(int)uVar14;
  KVar3.field2_0x8 = 3;
  KVar3.field3_0xc.field0.field1_0x4 = (float)(int)uVar15;
  KVar3.field3_0xc._8_8_ = in_stack_ffffffc8;
  KVar3.field0_0x0 = 0.5;
  KVar3.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar10,puVar9,KVar3);
  uVar14 = FPToFixed(CONCAT44(extraout_s1_03,*puVar12),0,0,3,0x20);
  uVar15 = FPToFixed(CONCAT44(extraout_s3_03,*pfVar13),0,0,3,0x20);
  uVar14 = FixedToFP(uVar14,0,0,0,0x20);
  uVar15 = FixedToFP(uVar15,0,0,0,0x20);
  KVar4.field3_0xc.field0.field0_0x0 = (float)(int)uVar14;
  KVar4.field2_0x8 = 2;
  KVar4.field3_0xc.field0.field1_0x4 = (float)(int)uVar15;
  KVar4.field3_0xc._8_8_ = in_stack_ffffffc8;
  KVar4.field0_0x0 = 0.5;
  KVar4.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar10,puVar9,KVar4);
  Timeline::setTimelineLoopType_(IVar10,PTR_s_setTimelineLoopType__00382574,1);
  iVar11 = BaseElement::addTimeline_(param_1,PTR_s_addTimeline__00382314,IVar10);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playTimeline__00382318,iVar11);
  return;
}



// ===== -[HiddenElement showBlueStar] @ 0xb6495 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::showBlueStar(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  
  if (*(int *)(param_1 + blueStarState) == 1) {
    *(undefined4 *)(param_1 + blueStarState) = 0;
    puVar1 = PTR_s_getChildWithName__00382258;
    IVar3 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x32dd18);
    puVar2 = PTR_s_playTimeline__00382318;
    BaseElement::playTimeline_(IVar3,PTR_s_playTimeline__00382318,0);
    IVar3 = BaseElement::getChildWithName_(param_1,puVar1,0x3369a8);
    BaseElement::playTimeline_(IVar3,puVar2,0);
    IVar3 = BaseElement::getChildWithName_(param_1,puVar1,0x3369b8);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar3,puVar2,0);
    return;
  }
  return;
}



// ===== -[HiddenElement genericHideBlueStar:] @ 0xb651d =====

/* Function Stack Size: 0xc bytes */

void HiddenElement::genericHideBlueStar_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID IVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  puVar1 = PTR_s_getChildWithName__00382258;
  IVar3 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x32dd18);
  BaseElement::playTimeline_(IVar3,PTR_s_playTimeline__00382318,param_3);
  IVar3 = BaseElement::getChildWithName_(param_1,puVar1,0x3369a8);
  puVar2 = PTR_s_getCurrentTimeline_003829e4;
  IVar4 = BaseElement::getCurrentTimeline(IVar3,PTR_s_getCurrentTimeline_003829e4);
  if (IVar4 != 0) {
    BaseElement::stopCurrentTimeline(IVar3,PTR_s_stopCurrentTimeline_00382ae0);
  }
  iVar6 = *(int *)PTR_color_003209b4;
  uVar7 = *(undefined8 *)PTR_DAT_00320990;
  uVar8 = *(undefined8 *)(PTR_DAT_00320990 + 8);
  puVar5 = (undefined8 *)(IVar3 + iVar6);
  *puVar5 = uVar7;
  puVar5[1] = uVar8;
  IVar3 = BaseElement::getChildWithName_(param_1,puVar1,0x3369b8);
  IVar4 = BaseElement::getCurrentTimeline(IVar3,puVar2);
  if (IVar4 != 0) {
    BaseElement::stopCurrentTimeline(IVar3,PTR_s_stopCurrentTimeline_00382ae0);
  }
  puVar5 = (undefined8 *)(IVar3 + iVar6);
  *puVar5 = uVar7;
  puVar5[1] = uVar8;
  return;
}



// ===== -[HiddenElement hideBlueStar] @ 0xb6611 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::hideBlueStar(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = blueStarState;
  if (*(int *)(param_1 + blueStarState) == 0) {
    genericHideBlueStar_(param_1,PTR_s_genericHideBlueStar__00383c4c,2);
    IVar2 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x3369b8);
    BaseElement::playTimeline_(IVar2,PTR_s_playTimeline__00382318,2);
    *(undefined4 *)(param_1 + iVar1) = 1;
    return;
  }
  return;
}



// ===== -[HiddenElement collectBlueStar] @ 0xb6675 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::collectBlueStar(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = blueStarState;
  if (*(int *)(param_1 + blueStarState) == 2) {
    return;
  }
  genericHideBlueStar_(param_1,PTR_s_genericHideBlueStar__00383c4c,1);
  playPetalAnimation(param_1,PTR_s_playPetalAnimation_00383c50);
  IVar2 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x3369b8);
  BaseElement::playTimeline_(IVar2,PTR_s_playTimeline__00382318,1);
  *(undefined4 *)(param_1 + iVar1) = 2;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x53);
  return;
}



// ===== -[HiddenElement timelineFinished:] @ 0xb6709 =====

/* Function Stack Size: 0xc bytes */

void HiddenElement::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  ID IVar2;
  
  IVar1 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x32dd18);
  if (*(ID *)(param_3 + *(int *)PTR_element_00320974) != IVar1) {
    return;
  }
  IVar2 = BaseElement::getTimeline_(IVar1,PTR_s_getTimeline__00382284,0);
  if (IVar2 == param_3) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_playTimeline__00382318,3);
    return;
  }
  return;
}



// ===== -[HiddenElement draw] @ 0xb6775 =====

/* Function Stack Size: 0x8 bytes */

void HiddenElement::draw(ID param_1,SEL param_2)

{
  if (*(int *)(param_1 + blueStarState) == 1) {
    return;
  }
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



