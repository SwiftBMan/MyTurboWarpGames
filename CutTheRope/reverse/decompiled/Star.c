// Cut the Rope 2.6 (iOS) -[ Star ] decompiled by Ghidra

// ===== -[Star init] @ 0x6e34d =====

/* Function Stack Size: 0x8 bytes */

ID Star::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_Star_00388944;
  local_10 = param_1;
  IVar2 = BaseElement::init((ID)&local_10,PTR_s_init_00382150);
  puVar1 = PTR_passColorToChilds_00320a84;
  if (IVar2 != 0) {
    *(undefined4 *)(IVar2 + timedAnim) = 0;
    *(undefined1 *)(IVar2 + *(int *)puVar1) = 0;
  }
  return IVar2;
}



// ===== -[Star createAnimations] @ 0x6e39d =====

/* Function Stack Size: 0x8 bytes */

void Star::createAnimations(ID param_1,SEL param_2)

{
  uint uVar1;
  undefined1 uVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  KeyFrame KVar8;
  KeyFrame KVar9;
  KeyFrame KVar10;
  KeyFrame KVar11;
  KeyFrame KVar12;
  float fVar13;
  float fVar14;
  undefined1 auVar15 [28];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  undefined1 auVar18 [20];
  undefined1 auVar19 [20];
  undefined1 auVar20 [20];
  undefined1 auVar21 [20];
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *puVar26;
  undefined *op;
  ID IVar27;
  int iVar28;
  int iVar29;
  u_int32_t uVar30;
  int iVar31;
  int iVar32;
  float *pfVar33;
  undefined4 *puVar34;
  uint in_fpscr;
  uint uVar35;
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
  undefined8 uVar36;
  double dVar37;
  undefined8 uVar38;
  undefined4 in_stack_ffffffa4;
  undefined4 uVar39;
  undefined4 in_stack_ffffffa8;
  undefined4 uVar40;
  
  pfVar33 = (float *)(param_1 + timeout);
  uVar1 = in_fpscr & 0xfffffff | (uint)(*pfVar33 == 0.0) << 0x1e;
  uVar35 = uVar1 | (uint)(0.0 <= *pfVar33) << 0x1d;
  if ((bool)((byte)(uVar35 >> 0x1d) & 1) && !SUB41(uVar1 >> 0x1e,0)) {
    IVar27 = Image::createWithResID_
                       ((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xd7);
    iVar29 = timedAnim;
    puVar24 = PTR_parentAnchor_00320954;
    puVar22 = PTR_DAT_00320938;
    fVar13 = DAT_0006e62c;
    *(ID *)(param_1 + timedAnim) = IVar27;
    puVar23 = PTR_anchor_00320948;
    uVar2 = *puVar22;
    *(undefined1 *)(IVar27 + *(int *)puVar24) = uVar2;
    *(undefined1 *)(*(int *)(param_1 + iVar29) + *(int *)puVar23) = uVar2;
    _objc_msgSend(*(ID *)(param_1 + iVar29),PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc,0,
                  *pfVar33 / fVar13,0,0x31,0x55);
    _objc_msgSend(*(ID *)(param_1 + iVar29),PTR_s_playTimeline__00382318,0);
    iVar28 = *(int *)PTR_visible_003209d4;
    *(float *)(time + param_1) = *pfVar33;
    *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar28) = 0;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar29));
    puVar22 = PTR_s_allocAndAutorelease_003822a4;
    IVar27 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
    puVar23 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
    IVar27 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar27,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
    puVar24 = PTR_s_addKeyFrame__00382310;
    auVar16 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar18._16_4_ = 0;
    auVar18._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
    KVar3.field2_0x8 = SUB204(auVar18 << 0x20,0);
    KVar3.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar18 << 0x20,4);
    KVar3.field0_0x0 = 0.0;
    KVar3.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar27,PTR_s_addKeyFrame__00382310,KVar3);
    in_stack_ffffffa4 = *(undefined4 *)(PTR_DAT_00320990 + 8);
    in_stack_ffffffa8 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
    auVar17 = *(undefined1 (*) [16])PTR_DAT_00320990;
    auVar19._16_4_ = 0;
    auVar19._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
    KVar4.field2_0x8 = SUB204(auVar19 << 0x20,0);
    KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar19 << 0x20,4);
    KVar4.field0_0x0 = 0.5;
    KVar4.field1_0x4 = 4;
    uVar39 = in_stack_ffffffa4;
    uVar40 = in_stack_ffffffa8;
    Timeline::addKeyFrame_(IVar27,puVar24,KVar4);
    puVar25 = PTR_s_addTimeline_withID__0038292c;
    _objc_msgSend(*(ID *)(param_1 + iVar29),PTR_s_addTimeline_withID__0038292c,IVar27,1);
    IVar27 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar22);
    IVar27 = _objc_msgSend(IVar27,puVar23,2);
    KVar5.field3_0xc.field0.field1_0x4 = 1.0;
    KVar5._8_8_ = 0x3f80000000000000;
    KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar39;
    KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar40;
    KVar5.field0_0x0 = 0.0;
    KVar5.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar27,puVar24,KVar5);
    KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar39;
    KVar6._8_12_ = ZEXT812(0);
    KVar6.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar40;
    KVar6.field0_0x0 = 0.25;
    KVar6.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar27,puVar24,KVar6);
    auVar20._16_4_ = 0;
    auVar20._0_16_ = auVar16;
    KVar7.field2_0x8 = SUB204(auVar20 << 0x20,0);
    KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar20 << 0x20,4);
    KVar7.field0_0x0 = 0.0;
    KVar7.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar27,puVar24,KVar7);
    auVar21._16_4_ = 0;
    auVar21._0_16_ = auVar17;
    KVar8.field2_0x8 = SUB204(auVar21 << 0x20,0);
    KVar8.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar21 << 0x20,4);
    KVar8.field0_0x0 = 0.25;
    KVar8.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar27,puVar24,KVar8);
    BaseElement::addTimeline_withID_(param_1,puVar25,IVar27,1);
  }
  puVar22 = PTR_s_allocAndAutorelease_003822a4;
  iVar29 = *(int *)PTR_bb_00320b60;
  *(undefined4 *)(param_1 + iVar29) = 0x41b00000;
  iVar29 = iVar29 + param_1;
  *(undefined4 *)(iVar29 + 4) = 0x41a00000;
  *(undefined4 *)(iVar29 + 8) = 0x41f00000;
  *(undefined4 *)(iVar29 + 0xc) = 0x41f00000;
  IVar27 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar22);
  IVar27 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar27,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
  puVar23 = PTR_s_addKeyFrame__00382310;
  puVar34 = (undefined4 *)(param_1 + *(int *)PTR_x_00320964);
  pfVar33 = (float *)(param_1 + *(int *)PTR_y_00320968);
  uVar38 = FPToFixed(CONCAT44(extraout_s3,*puVar34),0,0,3,0x20);
  uVar36 = FPToFixed(CONCAT44(extraout_s1,*pfVar33),0,0,3,0x20);
  uVar38 = FixedToFP(uVar38,0,0,0,0x20);
  uVar36 = FixedToFP(uVar36,0,0,0,0x20);
  auVar15._4_4_ = (int)uVar38;
  auVar15._0_4_ = 2;
  auVar15._8_4_ = (int)uVar36;
  auVar15._12_4_ = in_stack_ffffffa4;
  auVar15._16_4_ = in_stack_ffffffa8;
  auVar15._20_8_ = 0;
  Timeline::addKeyFrame_(IVar27,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar15 << 0x40));
  puVar22 = PTR_DAT_00320914;
  fVar14 = 3.0;
  fVar13 = 3.0;
  if (*PTR_DAT_00320914 != '\0') {
    fVar13 = 6.0;
  }
  uVar36 = FPToFixed(CONCAT44(extraout_s1_00,*puVar34),0,0,3,0x20);
  uVar36 = FixedToFP(uVar36,0,0,0,0x20);
  uVar38 = FixedToFP(CONCAT44(extraout_s3_00,(int)(longlong)(*pfVar33 - fVar13)),0,0,0,0x20);
  KVar9.field3_0xc.field0.field0_0x0 = (float)(int)uVar36;
  KVar9.field2_0x8 = 3;
  KVar9.field3_0xc.field0.field1_0x4 = (float)(int)uVar38;
  KVar9.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffa4;
  KVar9.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffa8;
  KVar9.field0_0x0 = 0.5;
  KVar9.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar27,puVar23,KVar9);
  uVar38 = FPToFixed(CONCAT44(extraout_s1_01,*pfVar33),0,0,3,0x20);
  uVar36 = FPToFixed(CONCAT44(extraout_s3_01,*puVar34),0,0,3,0x20);
  uVar38 = FixedToFP(uVar38,0,0,0,0x20);
  uVar36 = FixedToFP(uVar36,0,0,0,0x20);
  KVar10.field3_0xc.field0.field0_0x0 = (float)(int)uVar36;
  KVar10.field2_0x8 = 2;
  KVar10.field3_0xc.field0.field1_0x4 = (float)(int)uVar38;
  KVar10.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffa4;
  KVar10.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffa8;
  KVar10.field0_0x0 = 0.5;
  KVar10.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar27,puVar23,KVar10);
  if (*puVar22 != '\0') {
    fVar14 = 6.0;
  }
  uVar36 = FPToFixed(CONCAT44(extraout_s1_02,*puVar34),0,0,3,0x20);
  uVar38 = FixedToFP(CONCAT44(extraout_s3_02,(int)(longlong)(*pfVar33 + fVar14)),0,0,0,0x20);
  uVar36 = FixedToFP(uVar36,0,0,0,0x20);
  KVar11.field3_0xc.field0.field0_0x0 = (float)(int)uVar36;
  KVar11.field2_0x8 = 3;
  KVar11.field3_0xc.field0.field1_0x4 = (float)(int)uVar38;
  KVar11.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffa4;
  KVar11.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffa8;
  KVar11.field0_0x0 = 0.5;
  KVar11.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar27,puVar23,KVar11);
  uVar36 = FPToFixed(CONCAT44(extraout_s1_03,*puVar34),0,0,3,0x20);
  uVar38 = FPToFixed(CONCAT44(extraout_s3_03,*pfVar33),0,0,3,0x20);
  uVar36 = FixedToFP(uVar36,0,0,0,0x20);
  uVar38 = FixedToFP(uVar38,0,0,0,0x20);
  KVar12.field3_0xc.field0.field0_0x0 = (float)(int)uVar36;
  KVar12.field2_0x8 = 2;
  KVar12.field3_0xc.field0.field1_0x4 = (float)(int)uVar38;
  KVar12.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffa4;
  KVar12.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffa8;
  KVar12.field0_0x0 = 0.5;
  KVar12.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar27,puVar23,KVar12);
  Timeline::setTimelineLoopType_(IVar27,PTR_s_setTimelineLoopType__00382574,1);
  BaseElement::addTimeline_withID_(param_1,PTR_s_addTimeline_withID__0038292c,IVar27,0);
  puVar23 = PTR_s_playTimeline__00382318;
  BaseElement::playTimeline_(param_1,PTR_s_playTimeline__00382318,0);
  uVar30 = _arc4random();
  dVar37 = (double)VectorUnsignedToFloat(uVar30 % 0x15,(byte)(uVar35 >> 0x16) & 3);
  FUN_00086af8(IVar27,(float)(dVar37 / 10.0));
  puVar25 = PTR_s_createWithResID__0038229c;
  IVar27 = Image::createWithResID_((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xd7);
  iVar29 = idle;
  *(ID *)(param_1 + idle) = IVar27;
  puVar26 = PTR_s_doRestoreCutTransparency_0038262c;
  Image::doRestoreCutTransparency(IVar27,PTR_s_doRestoreCutTransparency_0038262c);
  op = PTR_s_addAnimationDelay_Loop_First_Las_00382a14;
  _objc_msgSend(*(ID *)(param_1 + iVar29),PTR_s_addAnimationDelay_Loop_First_Las_00382a14,0x3d4ccccd
                ,1,1,0x12);
  _objc_msgSend(*(ID *)(param_1 + iVar29),puVar23,0);
  uVar2 = *PTR_DAT_00320938;
  iVar31 = *(int *)PTR_parentAnchor_00320954;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar31) = uVar2;
  iVar28 = *(int *)PTR_anchor_00320948;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar28) = uVar2;
  puVar22 = PTR_s_addChild__00382194;
  BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar29));
  IVar27 = Image::createWithResID_((ID)PTR_Animation_00388018,puVar25,0xd7);
  iVar29 = offIdle;
  *(ID *)(param_1 + offIdle) = IVar27;
  Image::doRestoreCutTransparency(IVar27,puVar26);
  _objc_msgSend(*(ID *)(param_1 + iVar29),op,0x3d4ccccd,1,0x13,0x24);
  _objc_msgSend(*(ID *)(param_1 + iVar29),puVar23,0);
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar31) = uVar2;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar28) = uVar2;
  _objc_msgSend(param_1,puVar22,*(undefined4 *)(param_1 + iVar29));
  iVar32 = *(int *)PTR_visible_003209d4;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar32) = 0;
  IVar27 = Image::createWithResID_((ID)PTR_Animation_00388018,puVar25,0xd7);
  iVar29 = lightDown;
  *(ID *)(param_1 + lightDown) = IVar27;
  Image::doRestoreCutTransparency(IVar27,puVar26);
  _objc_msgSend(*(ID *)(param_1 + iVar29),op,0x3d4ccccd,0,0x25,0x2a);
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar31) = uVar2;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar28) = uVar2;
  _objc_msgSend(param_1,puVar22,*(undefined4 *)(param_1 + iVar29));
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar32) = 0;
  puVar24 = PTR_s_getTimeline__00382284;
  IVar27 = _objc_msgSend(*(ID *)(param_1 + iVar29),PTR_s_getTimeline__00382284,0);
  puVar23 = PTR_s_setDelegate__00382240;
  _objc_msgSend(IVar27,PTR_s_setDelegate__00382240,param_1);
  IVar27 = Image::createWithResID_((ID)PTR_Animation_00388018,puVar25,0xd7);
  iVar29 = lightUp;
  *(ID *)(param_1 + lightUp) = IVar27;
  Image::doRestoreCutTransparency(IVar27,puVar26);
  _objc_msgSend(*(ID *)(param_1 + iVar29),op,0x3d4ccccd,0,0x2b,0x30);
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar31) = uVar2;
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar28) = uVar2;
  _objc_msgSend(param_1,puVar22,*(undefined4 *)(param_1 + iVar29));
  *(undefined1 *)(*(int *)(param_1 + iVar29) + iVar32) = 0;
  IVar27 = _objc_msgSend(*(ID *)(param_1 + iVar29),puVar24,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar27,puVar23,param_1);
  return;
}



// ===== -[Star update:] @ 0x6eaed =====

/* Function Stack Size: 0xc bytes */

void Star::update_(ID param_1,SEL param_2,float param_3)

{
  SEL in_r2;
  float fVar1;
  float extraout_s0;
  ID local_18;
  undefined *local_14;
  
  fVar1 = *(float *)(timeout + param_1);
  if (0.0 < fVar1) {
    fVar1 = *(float *)(time + param_1);
    if (0.0 < fVar1) {
      fVar1 = (float)FUN_0008297c((float *)(time + param_1),0,0x3f800000);
    }
  }
  if (*(char *)(param_1 + isLitByLightBulbChanged) != '\0') {
    *(undefined1 *)(param_1 + isLitByLightBulbChanged) = 0;
    changeState(param_1,PTR_s_changeState_003833c0);
    fVar1 = extraout_s0;
  }
  local_14 = PTR_Star_00388944;
  local_18 = param_1;
  GameObject::update_((GameObject *)&local_18,(ID)PTR_s_update__0038240c,in_r2,fVar1);
  return;
}



// ===== -[Star draw] @ 0x6eb89 =====

/* Function Stack Size: 0x8 bytes */

void Star::draw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID local_18;
  undefined *local_14;
  
  puVar1 = PTR_s_draw_003821dc;
  _objc_msgSend(*(ID *)(param_1 + timedAnim),PTR_s_draw_003821dc);
  local_14 = PTR_Star_00388944;
  local_18 = param_1;
  GameObject::draw((ID)&local_18,puVar1);
  return;
}



// ===== -[Star timelineFinished:] @ 0x6ebcd =====

/* Function Stack Size: 0xc bytes */

void Star::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  int iVar3;
  
  iVar3 = lightUp;
  op = PTR_s_getTimeline__00382284;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + lightUp),PTR_s_getTimeline__00382284,0);
  iVar1 = lightDown;
  if ((IVar2 == param_3) ||
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + lightDown),op,0), iVar3 = iVar1, IVar2 == param_3)) {
    *(undefined1 *)(*(int *)(param_1 + iVar3) + *(int *)PTR_visible_003209d4) = 0;
    return;
  }
  return;
}



// ===== -[Star timeline:reachedKeyFrame:withIndex:] @ 0x6ec3d =====

/* Function Stack Size: 0x14 bytes */

void Star::timeline_reachedKeyFrame_withIndex_
               (ID param_1,SEL param_2,ID param_3,KeyFrame *param_4,int param_5)

{
  ID IVar1;
  ID IVar2;
  
  IVar2 = _objc_msgSend(*(ID *)(param_1 + lightDown),PTR_s_getTimeline__00382284,0);
  IVar1 = IVar2;
  if (IVar2 == param_3) {
    IVar1 = param_5;
  }
  if (IVar2 == param_3 && IVar1 == 3) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setState_withEffect__003829fc,1,0);
    return;
  }
  return;
}



// ===== -[Star setState:withEffect:] @ 0x6ec8d =====

/* Function Stack Size: 0x10 bytes */

void Star::setState_withEffect_(ID param_1,SEL param_2,int param_3,bool param_4)

{
  undefined *puVar1;
  u_int32_t uVar2;
  undefined *puVar3;
  int iVar4;
  SEL pcVar5;
  ID IVar6;
  undefined8 uVar7;
  
  if (param_3 == 0) {
    iVar4 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + idle) + iVar4) = 1;
    puVar1 = PTR_color_003209b4;
    puVar3 = PTR_DAT_0032098c;
    *(undefined1 *)(*(int *)(param_1 + offIdle) + iVar4) = 0;
    iVar4 = *(int *)puVar1;
    uVar7 = *(undefined8 *)(puVar3 + 8);
    *(undefined8 *)(iVar4 + param_1) = *(undefined8 *)puVar3;
    ((undefined8 *)(iVar4 + param_1))[1] = uVar7;
    if (param_4 != 1) goto LAB_0006edbe;
    playEffect_(param_1,PTR_s_playEffect__003833c4,*(ID *)(param_1 + lightUp));
    puVar3 = PTR_CTRSoundMgr_00387f70;
    uVar2 = _arc4random();
    IVar6 = uVar2 & 1 | 0x60;
    pcVar5 = PTR_s_playSound__00382698;
  }
  else {
    if (param_3 != 1) goto LAB_0006edbe;
    iVar4 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + idle) + iVar4) = 0;
    puVar1 = PTR_color_003209b4;
    puVar3 = PTR_DAT_00320990;
    *(undefined1 *)(*(int *)(param_1 + offIdle) + iVar4) = 1;
    iVar4 = *(int *)puVar1;
    uVar7 = *(undefined8 *)(puVar3 + 8);
    *(undefined8 *)(iVar4 + param_1) = *(undefined8 *)puVar3;
    ((undefined8 *)(iVar4 + param_1))[1] = uVar7;
    if (param_4 != 1) goto LAB_0006edbe;
    IVar6 = *(ID *)(param_1 + lightDown);
    puVar3 = (undefined *)param_1;
    pcVar5 = PTR_s_playEffect__003833c4;
  }
  playEffect_((ID)puVar3,pcVar5,IVar6);
LAB_0006edbe:
  *(undefined1 *)(param_1 + *(int *)PTR_passColorToChilds_00320a84) = 0;
  return;
}



// ===== -[Star playEffect:] @ 0x6edd5 =====

/* Function Stack Size: 0xc bytes */

void Star::playEffect_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  
  puVar1 = PTR_s_playTimeline__00382318;
  *(undefined1 *)(param_3 + *(int *)PTR_visible_003209d4) = 1;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_3,puVar1,0);
  return;
}



// ===== -[Star clearAllEffects] @ 0x6edfd =====

/* Function Stack Size: 0x8 bytes */

void Star::clearAllEffects(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  
  iVar1 = lightUp;
  op = PTR_s_getCurrentTimeline_003829e4;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + lightUp),PTR_s_getCurrentTimeline_003829e4);
  if (IVar2 != 0) {
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_stopCurrentTimeline_00382ae0);
    *(undefined1 *)(*(int *)(param_1 + iVar1) + *(int *)PTR_visible_003209d4) = 0;
  }
  iVar1 = lightDown;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + lightDown),op);
  if (IVar2 == 0) {
    return;
  }
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_stopCurrentTimeline_00382ae0);
  *(undefined1 *)(*(int *)(param_1 + iVar1) + *(int *)PTR_visible_003209d4) = 0;
  return;
}



// ===== -[Star setIsLitByLightBulb:] @ 0x6ee8d =====

/* Function Stack Size: 0xc bytes */

void Star::setIsLitByLightBulb_(ID param_1,SEL param_2,bool param_3)

{
  int iVar1;
  
  iVar1 = _isLitByLightBulb;
  if (*(byte *)(param_1 + _isLitByLightBulb) == param_3) {
    return;
  }
  clearAllEffects(param_1,PTR_s_clearAllEffects_003833c8);
  *(undefined1 *)(param_1 + isLitByLightBulbChanged) = 1;
  *(char *)(param_1 + iVar1) = (char)param_3;
  return;
}



// ===== -[Star changeState] @ 0x6eed1 =====

/* Function Stack Size: 0x8 bytes */

void Star::changeState(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined **ppuVar3;
  
  if (*(char *)(param_1 + _isLitByLightBulb) == '\0') {
    ppuVar3 = &PTR_s_playEffect__003833c4;
    uVar2 = *(undefined4 *)(param_1 + lightDown);
    puVar1 = PTR_s_playEffect__003833c4;
  }
  else {
    uVar2 = 0;
    ppuVar3 = (undefined **)0x1;
    puVar1 = PTR_s_setState_withEffect__003829fc;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,puVar1,uVar2,ppuVar3);
  return;
}



// ===== -[Star minScale] @ 0x6ef15 =====

/* Function Stack Size: 0x8 bytes */

float Star::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Star maxScale] @ 0x6ef1d =====

/* Function Stack Size: 0x8 bytes */

float Star::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Star collisionRadius] @ 0x6ef25 =====

/* Function Stack Size: 0x8 bytes */

float Star::collisionRadius(ID param_1,SEL param_2)

{
  float fVar1;
  
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar1 = 15.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar1 = 30.0;
    }
  }
  else {
    fVar1 = DAT_0006ef60;
  }
  return fVar1;
}



// ===== -[Star bindPoint] @ 0x6ef65 =====

/* Function Stack Size: 0x8 bytes */

Vector Star::bindPoint(ID param_1,SEL param_2)

{
  Vector in_d0;
  Vector extraout_d0;
  
  if (param_2 == (SEL)0x0) {
    *(undefined4 *)param_1 = 0;
    *(undefined4 *)(param_1 + 4) = 0;
    return in_d0;
  }
  _objc_msgSend_stret((undefined *)param_1,(ID)param_2,PTR_s_position_003827e8);
  return extraout_d0;
}



// ===== -[Star setBindPoint:] @ 0x6ef85 =====

/* Function Stack Size: 0x10 bytes */

void Star::setBindPoint_(ID param_1,SEL param_2,Vector param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_3.field0_0x0,param_1,PTR_s_setPosition__003827c8);
  return;
}



// ===== -[Star willBind] @ 0x6ef95 =====

/* Function Stack Size: 0x8 bytes */

void Star::willBind(ID param_1,SEL param_2)

{
  ID IVar1;
  
  IVar1 = BaseElement::getCurrentTimeline(param_1,PTR_s_getCurrentTimeline_003829e4);
  if (IVar1 != 0) {
    BaseElement::stopCurrentTimeline(param_1,PTR_s_stopCurrentTimeline_00382ae0);
  }
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Star isDrawnByTransporter] @ 0x6efd5 =====

/* Function Stack Size: 0x8 bytes */

bool Star::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Star isLitByLightBulb] @ 0x6efe5 =====

/* Function Stack Size: 0x8 bytes */

bool Star::isLitByLightBulb(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + _isLitByLightBulb);
}



// ===== -[Star positionOnTransporter] @ 0x6eff5 =====

/* Function Stack Size: 0x8 bytes */

float Star::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Star setPositionOnTransporter:] @ 0x6f005 =====

/* Function Stack Size: 0xc bytes */

void Star::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



