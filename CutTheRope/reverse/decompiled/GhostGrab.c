// Cut the Rope 2.6 (iOS) -[ GhostGrab ] decompiled by Ghidra

// ===== -[GhostGrab initWithPositionX:PositionY:] @ 0x985f1 =====

/* Function Stack Size: 0x10 bytes */

ID GhostGrab::initWithPositionX_PositionY_(ID param_1,SEL param_2,float param_3,float param_4)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  KeyFrame KVar8;
  KeyFrame KVar9;
  KeyFrame KVar10;
  KeyFrame KVar11;
  KeyFrame KVar12;
  KeyFrame KVar13;
  KeyFrame KVar14;
  KeyFrame KVar15;
  KeyFrame KVar16;
  KeyFrame KVar17;
  KeyFrame KVar18;
  KeyFrame KVar19;
  KeyFrame KVar20;
  KeyFrame KVar21;
  KeyFrame KVar22;
  KeyFrame KVar23;
  KeyFrame KVar24;
  KeyFrame KVar25;
  KeyFrame KVar26;
  KeyFrame KVar27;
  KeyFrame KVar28;
  KeyFrame KVar29;
  KeyFrame KVar30;
  float fVar31;
  float fVar32;
  undefined1 auVar33 [28];
  undefined1 auVar34 [28];
  undefined1 auVar35 [28];
  undefined *puVar36;
  undefined *puVar37;
  undefined *puVar38;
  undefined *puVar39;
  undefined *puVar40;
  undefined *op;
  undefined *puVar41;
  undefined *puVar42;
  undefined *puVar43;
  undefined *puVar44;
  undefined *puVar45;
  undefined *puVar46;
  ID IVar47;
  int iVar48;
  ID IVar49;
  undefined4 uVar50;
  ID IVar51;
  int iVar52;
  float *pfVar53;
  float in_r2;
  float *pfVar54;
  int iVar55;
  float in_r3;
  float *pfVar56;
  float *pfVar57;
  undefined4 extraout_s1;
  undefined8 uVar58;
  undefined8 uVar59;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  undefined4 extraout_s1_07;
  undefined4 extraout_s1_08;
  undefined4 extraout_s1_09;
  undefined4 extraout_s1_10;
  undefined4 extraout_s1_11;
  undefined4 extraout_s1_12;
  undefined4 extraout_s1_13;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined4 extraout_s3_04;
  undefined4 extraout_s3_05;
  undefined4 extraout_s3_06;
  undefined4 extraout_s3_07;
  undefined4 extraout_s3_08;
  undefined4 extraout_s3_09;
  undefined4 extraout_s3_10;
  undefined4 extraout_s3_11;
  undefined4 extraout_s3_12;
  undefined4 extraout_s3_13;
  double dVar60;
  undefined8 in_stack_ffffff74;
  ID local_30;
  undefined *local_2c;
  
  local_2c = PTR_GhostGrab_00388a54;
  local_30 = param_1;
  IVar47 = Grab::init((ID)&local_30,PTR_s_init_00382150);
  puVar39 = PTR_y_00320968;
  if (IVar47 != 0) {
    iVar48 = *(int *)PTR_x_00320964;
    iVar52 = *(int *)PTR_y_00320968;
    pfVar57 = (float *)(IVar47 + iVar48);
    pfVar53 = (float *)(iVar52 + IVar47);
    *pfVar57 = in_r2;
    *pfVar53 = in_r3;
    puVar44 = PTR_s_createWithResID_Quad__00382348;
    IVar49 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xaf,3);
    puVar37 = PTR_DAT_00320944;
    puVar36 = PTR_DAT_00320914;
    bVar1 = *PTR_DAT_00320944;
    bVar2 = *PTR_DAT_00320914;
    if ((bVar1 & bVar2) == 0) {
      dVar60 = 20.0;
      if (bVar1 != 0 || bVar2 != 0) {
        dVar60 = DAT_00098a00;
      }
    }
    else {
      dVar60 = DAT_000989f8;
    }
    pfVar56 = (float *)(iVar48 + IVar49);
    *pfVar56 = (float)((double)*pfVar57 - dVar60);
    puVar38 = PTR_anchor_00320948;
    if ((bVar1 & bVar2) == 0) {
      fVar31 = 2.0;
      if (bVar2 != 0 || bVar1 != 0) {
        fVar31 = 4.0;
      }
    }
    else {
      fVar31 = 8.0;
    }
    pfVar54 = (float *)(iVar52 + IVar49);
    uVar50 = *(undefined4 *)PTR_DAT_00320938;
    *pfVar54 = *pfVar53 + fVar31;
    iVar55 = *(int *)puVar38;
    uVar3 = (undefined1)uVar50;
    *(undefined1 *)(IVar49 + iVar55) = uVar3;
    puVar45 = PTR_s_doRestoreCutTransparency_0038262c;
    Image::doRestoreCutTransparency(IVar49,PTR_s_doRestoreCutTransparency_0038262c);
    puVar40 = PTR_s_addChild__00382194;
    BaseElement::addChild_(IVar47,PTR_s_addChild__00382194,IVar49);
    op = PTR_s_allocAndAutorelease_003822a4;
    IVar51 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
    puVar41 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
    IVar51 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar51,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
    puVar38 = PTR_timelineLoopType_00320a58;
    *(undefined4 *)(IVar51 + *(int *)PTR_timelineLoopType_00320a58) = 1;
    puVar42 = PTR_s_addKeyFrame__00382310;
    KVar4.field3_0xc.field0.field1_0x4 = 0.43;
    KVar4._8_8_ = 0x3edc28f600000001;
    KVar4.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar4.field0_0x0 = 0.0;
    KVar4.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,PTR_s_addKeyFrame__00382310,KVar4);
    KVar5.field3_0xc.field0.field1_0x4 = 0.465;
    KVar5._8_8_ = 0x3eee147b00000002;
    KVar5.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar5.field0_0x0 = 0.65;
    KVar5.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar5);
    KVar6.field3_0xc.field0.field1_0x4 = 0.5;
    KVar6._8_8_ = 0x3f00000000000003;
    KVar6.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar6.field0_0x0 = 0.65;
    KVar6.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar6);
    KVar7.field3_0xc.field0.field1_0x4 = 0.465;
    KVar7._8_8_ = 0x3eee147b00000002;
    KVar7.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar7.field0_0x0 = 0.65;
    KVar7.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar7);
    KVar8.field3_0xc.field0.field1_0x4 = 0.43;
    KVar8._8_8_ = 0x3edc28f600000003;
    KVar8.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar8.field0_0x0 = 0.65;
    KVar8.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar8);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
      fVar32 = *pfVar56 - fVar31;
    }
    else {
      fVar32 = *pfVar56 + -4.0;
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1,(int)(longlong)fVar32),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    auVar33._4_4_ = (int)uVar58;
    auVar33._0_4_ = 1;
    auVar33._8_4_ = (int)uVar59;
    auVar33._12_8_ = in_stack_ffffff74;
    auVar33._20_8_ = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,(KeyFrame)(auVar33 << 0x40));
    uVar58 = FixedToFP(CONCAT44(extraout_s1_00,(int)(longlong)(*pfVar56 + 0.0)),0,0,0,0x20);
    uVar59 = FPToFixed(CONCAT44(extraout_s3_00,*pfVar54),0,0,3,0x20);
    uVar59 = FixedToFP(uVar59,0,0,0,0x20);
    KVar9.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar9.field2_0x8 = 2;
    KVar9.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar9.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar9.field0_0x0 = 0.65;
    KVar9.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar9);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
    }
    else {
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_01,(int)(longlong)(*pfVar56 + fVar31)),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_01,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) - fVar31)),0,0,
                       0,0x20);
    KVar10.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar10.field2_0x8 = 3;
    KVar10.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar10.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar10.field0_0x0 = 0.65;
    KVar10.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar10);
    uVar59 = FPToFixed(CONCAT44(extraout_s3_02,*pfVar56),0,0,3,0x20);
    uVar58 = FixedToFP(CONCAT44(extraout_s1_02,(int)(longlong)(*pfVar54 + 0.0)),0,0,0,0x20);
    uVar59 = FixedToFP(uVar59,0,0,0,0x20);
    KVar11.field3_0xc.field0.field0_0x0 = (float)(int)uVar59;
    KVar11.field2_0x8 = 2;
    KVar11.field3_0xc.field0.field1_0x4 = (float)(int)uVar58;
    KVar11.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar11.field0_0x0 = 0.65;
    KVar11.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar11);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
      fVar32 = *pfVar56 - fVar31;
    }
    else {
      fVar32 = *pfVar56 + -4.0;
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_03,(int)(longlong)fVar32),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_03,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    KVar12.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar12.field2_0x8 = 3;
    KVar12.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar12.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar12.field0_0x0 = 0.65;
    KVar12.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar12);
    puVar46 = PTR_s_addTimeline_withID__0038292c;
    BaseElement::addTimeline_withID_(IVar49,PTR_s_addTimeline_withID__0038292c,IVar51,0);
    puVar43 = PTR_s_playTimeline__00382318;
    BaseElement::playTimeline_(IVar49,PTR_s_playTimeline__00382318,0);
    IVar49 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar44,0xaf,2);
    bVar1 = *puVar37;
    bVar2 = *puVar36;
    if ((bVar1 & bVar2) == 0) {
      dVar60 = 18.0;
      if (bVar1 != 0 || bVar2 != 0) {
        dVar60 = DAT_00098a10;
      }
    }
    else {
      dVar60 = DAT_00098a08;
    }
    pfVar56 = (float *)(iVar48 + IVar49);
    *pfVar56 = (float)((double)*pfVar57 + dVar60);
    if ((bVar1 & bVar2) == 0) {
      dVar60 = 8.0;
      if (bVar2 != 0 || bVar1 != 0) {
        dVar60 = 16.0;
      }
    }
    else {
      dVar60 = DAT_00098a18;
    }
    pfVar54 = (float *)(iVar52 + IVar49);
    *pfVar54 = (float)((double)*pfVar53 + dVar60);
    *(undefined1 *)(IVar49 + iVar55) = uVar3;
    Image::doRestoreCutTransparency(IVar49,puVar45);
    BaseElement::addChild_(IVar47,puVar40,IVar49);
    IVar51 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
    IVar51 = Timeline::initWithMaxKeyFramesOnTrack_(IVar51,puVar41,5);
    *(undefined4 *)(IVar51 + *(int *)puVar38) = 1;
    KVar13.field3_0xc.field0.field1_0x4 = 0.9;
    KVar13._8_8_ = 0x3f66666600000001;
    KVar13.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar13.field0_0x0 = 0.0;
    KVar13.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar13);
    KVar14.field3_0xc.field0.field1_0x4 = 0.8;
    KVar14._8_8_ = 0x3f4ccccd00000002;
    KVar14.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar14.field0_0x0 = 0.45;
    KVar14.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar14);
    KVar15.field3_0xc.field0.field1_0x4 = 0.7;
    KVar15._8_8_ = 0x3f33333300000003;
    KVar15.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar15.field0_0x0 = 0.45;
    KVar15.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar15);
    KVar16.field3_0xc.field0.field1_0x4 = 0.8;
    KVar16._8_8_ = 0x3f4ccccd00000002;
    KVar16.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar16.field0_0x0 = 0.45;
    KVar16.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar16);
    KVar17.field3_0xc.field0.field1_0x4 = 0.9;
    KVar17._8_8_ = 0x3f66666600000003;
    KVar17.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar17.field0_0x0 = 0.45;
    KVar17.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar17);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
    }
    else {
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_04,(int)(longlong)(*pfVar56 + fVar31)),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_04,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    auVar34._4_4_ = (int)uVar58;
    auVar34._0_4_ = 1;
    auVar34._8_4_ = (int)uVar59;
    auVar34._12_8_ = in_stack_ffffff74;
    auVar34._20_8_ = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,(KeyFrame)(auVar34 << 0x40));
    uVar58 = FPToFixed(CONCAT44(extraout_s1_05,*pfVar54),0,0,3,0x20);
    uVar59 = FPToFixed(CONCAT44(extraout_s3_05,*pfVar56),0,0,3,0x20);
    uVar58 = FixedToFP(uVar58,0,0,0,0x20);
    uVar59 = FixedToFP(uVar59,0,0,0,0x20);
    KVar18.field3_0xc.field0.field0_0x0 = (float)(int)uVar59;
    KVar18.field2_0x8 = 2;
    KVar18.field3_0xc.field0.field1_0x4 = (float)(int)uVar58;
    KVar18.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar18.field0_0x0 = 0.45;
    KVar18.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar18);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
      fVar32 = *pfVar56 - fVar31;
    }
    else {
      fVar32 = *pfVar56 + -4.0;
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_06,(int)(longlong)fVar32),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_06,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) - fVar31)),0,0,
                       0,0x20);
    KVar19.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar19.field2_0x8 = 3;
    KVar19.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar19.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar19.field0_0x0 = 0.45;
    KVar19.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar19);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_07,(int)(longlong)(*pfVar56 + 0.0)),0,0,0,0x20);
    uVar58 = FixedToFP(CONCAT44(extraout_s1_07,(int)(longlong)(*pfVar54 + 0.0)),0,0,0,0x20);
    KVar20.field3_0xc.field0.field0_0x0 = (float)(int)uVar59;
    KVar20.field2_0x8 = 2;
    KVar20.field3_0xc.field0.field1_0x4 = (float)(int)uVar58;
    KVar20.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar20.field0_0x0 = 0.45;
    KVar20.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar20);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
    }
    else {
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_08,(int)(longlong)(*pfVar56 + fVar31)),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_08,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    KVar21.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar21.field2_0x8 = 3;
    KVar21.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar21.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar21.field0_0x0 = 0.45;
    KVar21.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar21);
    BaseElement::addTimeline_withID_(IVar49,puVar46,IVar51,0);
    BaseElement::playTimeline_(IVar49,puVar43,0);
    IVar49 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar44,0xaf,0);
    bVar1 = *puVar37;
    bVar2 = *puVar36;
    if ((bVar1 & bVar2) == 0) {
      fVar31 = 5.0;
      if (bVar1 != 0 || bVar2 != 0) {
        fVar31 = 10.0;
      }
    }
    else {
      fVar31 = 20.0;
    }
    pfVar56 = (float *)(iVar48 + IVar49);
    *pfVar56 = *pfVar57 - fVar31;
    if ((bVar1 & bVar2) == 0) {
      dVar60 = 15.0;
      if (bVar2 != 0 || bVar1 != 0) {
        dVar60 = 30.0;
      }
    }
    else {
      dVar60 = DAT_00099198;
    }
    pfVar57 = (float *)(iVar52 + IVar49);
    *pfVar57 = (float)((double)*pfVar53 + dVar60);
    *(undefined1 *)(IVar49 + iVar55) = uVar3;
    Image::doRestoreCutTransparency(IVar49,puVar45);
    BaseElement::addChild_(IVar47,puVar40,IVar49);
    IVar51 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
    IVar51 = Timeline::initWithMaxKeyFramesOnTrack_(IVar51,puVar41,5);
    *(undefined4 *)(IVar51 + *(int *)puVar38) = 1;
    KVar22.field3_0xc.field0.field1_0x4 = 1.1;
    KVar22._8_8_ = 0x3f8ccccd00000001;
    KVar22.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar22.field0_0x0 = 0.0;
    KVar22.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar22);
    KVar23.field3_0xc.field0.field1_0x4 = 1.0;
    KVar23._8_8_ = 0x3f80000000000002;
    KVar23.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar23.field0_0x0 = 0.5;
    KVar23.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar23);
    KVar24.field3_0xc.field0.field1_0x4 = 0.9;
    KVar24._8_8_ = 0x3f66666600000003;
    KVar24.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar24.field0_0x0 = 0.5;
    KVar24.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar24);
    KVar25.field3_0xc.field0.field1_0x4 = 1.0;
    KVar25._8_8_ = 0x3f80000000000002;
    KVar25.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar25.field0_0x0 = 0.5;
    KVar25.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar25);
    KVar26.field3_0xc.field0.field1_0x4 = 1.1;
    KVar26._8_8_ = 0x3f8ccccd00000003;
    KVar26.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar26.field0_0x0 = 0.5;
    KVar26.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar26);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
      fVar32 = *pfVar56 - fVar31;
    }
    else {
      fVar32 = *pfVar56 + -4.0;
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_09,(int)(longlong)fVar32),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_09,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    auVar35._4_4_ = (int)uVar58;
    auVar35._0_4_ = 1;
    auVar35._8_4_ = (int)uVar59;
    auVar35._12_8_ = in_stack_ffffff74;
    auVar35._20_8_ = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,(KeyFrame)(auVar35 << 0x40));
    uVar58 = FixedToFP(CONCAT44(extraout_s1_10,(int)(longlong)(*pfVar56 + 0.0)),0,0,0,0x20);
    uVar59 = FPToFixed(CONCAT44(extraout_s3_10,*pfVar57),0,0,3,0x20);
    uVar59 = FixedToFP(uVar59,0,0,0,0x20);
    KVar27.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar27.field2_0x8 = 2;
    KVar27.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar27.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar27.field0_0x0 = 0.5;
    KVar27.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar27);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
    }
    else {
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_11,(int)(longlong)(*pfVar56 + fVar31)),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_11,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) - fVar31)),0,0,
                       0,0x20);
    KVar28.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar28.field2_0x8 = 3;
    KVar28.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar28.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar28.field0_0x0 = 0.5;
    KVar28.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar28);
    uVar59 = FPToFixed(CONCAT44(extraout_s3_12,*pfVar56),0,0,3,0x20);
    uVar58 = FixedToFP(CONCAT44(extraout_s1_12,(int)(longlong)(*pfVar57 + 0.0)),0,0,0,0x20);
    uVar59 = FixedToFP(uVar59,0,0,0,0x20);
    KVar29.field3_0xc.field0.field0_0x0 = (float)(int)uVar59;
    KVar29.field2_0x8 = 2;
    KVar29.field3_0xc.field0.field1_0x4 = (float)(int)uVar58;
    KVar29.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar29.field0_0x0 = 0.5;
    KVar29.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar29);
    if ((*puVar37 & *puVar36) == 0) {
      fVar31 = 1.0;
      if (*puVar37 != 0 || *puVar36 != 0) {
        fVar31 = 2.0;
      }
      fVar32 = *pfVar56 - fVar31;
    }
    else {
      fVar32 = *pfVar56 + -4.0;
      fVar31 = 4.0;
    }
    uVar58 = FixedToFP(CONCAT44(extraout_s1_13,(int)(longlong)fVar32),0,0,0,0x20);
    uVar59 = FixedToFP(CONCAT44(extraout_s3_13,
                                (int)(longlong)(*(float *)(*(int *)puVar39 + IVar49) + fVar31)),0,0,
                       0,0x20);
    KVar30.field3_0xc.field0.field0_0x0 = (float)(int)uVar58;
    KVar30.field2_0x8 = 3;
    KVar30.field3_0xc.field0.field1_0x4 = (float)(int)uVar59;
    KVar30.field3_0xc._8_8_ = in_stack_ffffff74;
    KVar30.field0_0x0 = 0.5;
    KVar30.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar51,puVar42,KVar30);
    BaseElement::addTimeline_withID_(IVar49,puVar46,IVar51,0);
    BaseElement::playTimeline_(IVar49,puVar43,0);
  }
  return IVar47;
}



// ===== -[GhostGrab drawBack] @ 0x991a1 =====

/* Function Stack Size: 0x8 bytes */

void GhostGrab::drawBack(ID param_1,SEL param_2)

{
  return;
}



// ===== -[GhostGrab draw] @ 0x991a5 =====

/* Function Stack Size: 0x8 bytes */

void GhostGrab::draw(ID param_1,SEL param_2)

{
  undefined *op;
  undefined8 *puVar1;
  ID IVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined8 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined8 uVar11;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  if (*(char *)(param_1 + *(int *)PTR_visible_003209d4) == '\0') {
    return;
  }
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  iVar4 = *(int *)PTR_back_00320b6c;
  iVar9 = *(int *)PTR_color_003209b4;
  puVar7 = (undefined8 *)(param_1 + iVar9);
  uVar11 = puVar7[1];
  puVar1 = (undefined8 *)(*(int *)(param_1 + iVar4) + iVar9);
  *puVar1 = *puVar7;
  puVar1[1] = uVar11;
  _glBlendFunc(1,0x303);
  op = PTR_s_draw_003821dc;
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_draw_003821dc);
  _glBlendFunc(0x302,0x303);
  _glDisable(0xde1);
  if ((*(float *)(*(int *)PTR_radius_00320ba4 + param_1) != -1.0) ||
     (*(char *)(param_1 + *(int *)PTR_hideRadius_00320b80) != '\0')) {
    IVar2 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar2 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
    uVar11 = FloatVectorMult(CONCAT44(extraout_s3,
                                      *(undefined4 *)(*(int *)PTR_radiusAlpha_00320f98 + param_1)),
                             CONCAT44(extraout_s1,*(undefined4 *)((int)puVar7 + 0xc)),2,0x20);
    uVar10 = (undefined4)uVar11;
    if (IVar2 == 6) {
      local_24 = 0x3ecccccd;
      local_28 = 0x3f333333;
      puVar8 = &local_24;
      local_2c = 0x3f800000;
      puVar3 = &local_28;
      local_30 = uVar10;
      puVar6 = &local_2c;
      puVar5 = &local_30;
    }
    else {
      local_38 = 0x3f000000;
      local_34 = 0x3e4ccccd;
      puVar8 = &local_34;
      puVar3 = &local_38;
      puVar6 = &local_3c;
      puVar5 = &local_40;
      local_40 = uVar10;
      local_3c = 0x3f666666;
    }
    FUN_0006b0e8(uVar10,param_1,*(undefined4 *)(param_1 + *(int *)PTR_vertexCount_00320f9c),*puVar8,
                 *puVar3,*puVar6,*puVar5);
  }
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _glDisable(0xde1);
  _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_rope_00320ba8),op);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _glBlendFunc(1,0x303);
  uVar11 = puVar7[1];
  iVar4 = *(int *)PTR_front_00320f94;
  puVar1 = (undefined8 *)(*(int *)(param_1 + iVar4) + iVar9);
  *puVar1 = *puVar7;
  puVar1[1] = uVar11;
  _objc_msgSend(*(ID *)(param_1 + iVar4),op);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



