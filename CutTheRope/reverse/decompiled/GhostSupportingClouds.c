// Cut the Rope 2.6 (iOS) -[ GhostSupportingClouds ] decompiled by Ghidra

// ===== -[GhostSupportingClouds initWithPosition:SupportedElement:] @ 0x99e01 =====

/* Function Stack Size: 0x14 bytes */

ID __thiscall
GhostSupportingClouds::initWithPosition_SupportedElement_
          (GhostSupportingClouds *this,ID param_1,SEL param_2,Vector param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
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
  undefined1 auVar16 [28];
  undefined1 auVar17 [20];
  undefined1 auVar18 [20];
  undefined1 auVar19 [20];
  undefined1 auVar20 [20];
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *op;
  undefined *puVar26;
  undefined *puVar27;
  undefined *puVar28;
  undefined *puVar29;
  undefined *puVar30;
  ID IVar31;
  ID IVar32;
  ID IVar33;
  int iVar34;
  ID IVar35;
  undefined4 uVar36;
  int iVar37;
  float *pfVar38;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined8 uVar39;
  undefined4 extraout_s3;
  undefined8 uVar40;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined4 extraout_s3_04;
  undefined4 extraout_s5;
  double dVar41;
  double dVar42;
  uint in_stack_00000000;
  undefined8 in_stack_ffffff90;
  GhostSupportingClouds *local_28;
  undefined *local_24;
  
  local_24 = PTR_GhostSupportingClouds_00388a60;
  local_28 = this;
  IVar31 = BaseElement::init((ID)&local_28,PTR_s_init_00382150);
  puVar21 = PTR_s_createWithResID_Quad__00382348;
  if (IVar31 == 0) {
    return 0;
  }
  IVar32 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xaf,1);
  IVar33 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar21,0xaf,0);
  if (in_stack_00000000 == 2) {
    bVar1 = *PTR_DAT_00320914;
    bVar2 = *PTR_DAT_00320944;
    if ((bVar2 & bVar1) == 0) {
      dVar41 = 20.0;
      if (bVar2 != 0 || bVar1 != 0) {
        dVar41 = DAT_0009a278;
      }
    }
    else {
      dVar41 = DAT_0009a280;
    }
    iVar34 = *(int *)PTR_x_00320964;
    *(float *)(IVar32 + iVar34) = (float)((double)(float)param_2 + dVar41);
    uVar36 = DAT_0009a294;
    dVar41 = DAT_0009a280;
    if ((bVar2 & bVar1) != 0) {
      uVar39 = FloatVectorAdd(CONCAT44(param_4,param_4),CONCAT44(extraout_s5,DAT_0009a290),2);
      *(int *)(*(int *)PTR_y_00320968 + IVar32) = (int)uVar39;
      goto LAB_00099fdc;
    }
    dVar41 = 20.0;
    dVar42 = DAT_0009a278;
LAB_00099ff4:
    if (bVar1 != 0 || bVar2 != 0) {
      dVar41 = dVar42;
    }
    *(float *)(*(int *)PTR_y_00320968 + IVar32) = (float)((double)(float)param_4 + dVar41);
    *(float *)(iVar34 + IVar33) = (float)((double)(float)param_2 - dVar41);
  }
  else {
    if (1 < in_stack_00000000) {
      FUN_0006462c(&cf_UnnownSupportedElement,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GhostSupportingClouds.m"
                   ,0x37,"-[GhostSupportingClouds initWithPosition:SupportedElement:]");
      goto LAB_0009a044;
    }
    bVar1 = *PTR_DAT_00320914;
    bVar2 = *PTR_DAT_00320944;
    if ((bVar2 & bVar1) == 0) {
      dVar41 = 10.0;
      if (bVar2 != 0 || bVar1 != 0) {
        dVar41 = 20.0;
      }
    }
    else {
      dVar41 = DAT_0009a278;
    }
    iVar34 = *(int *)PTR_x_00320964;
    *(float *)(IVar32 + iVar34) = (float)((double)(float)param_2 + dVar41);
    uVar36 = DAT_0009a28c;
    dVar41 = DAT_0009a278;
    if ((bVar2 & bVar1) == 0) {
      dVar41 = 10.0;
      dVar42 = 20.0;
      goto LAB_00099ff4;
    }
    uVar39 = FloatVectorAdd(CONCAT44(param_4,param_4),CONCAT44(extraout_s5,DAT_0009a288),2);
    *(int *)(*(int *)PTR_y_00320968 + IVar32) = (int)uVar39;
LAB_00099fdc:
    uVar39 = FloatVectorAdd(CONCAT44(param_2,param_2),CONCAT44(extraout_s5,uVar36),2);
    *(int *)(iVar34 + IVar33) = (int)uVar39;
  }
  *(float *)(*(int *)PTR_y_00320968 + IVar33) = (float)((double)(float)param_4 + dVar41);
LAB_0009a044:
  iVar34 = *(int *)PTR_anchor_00320948;
  uVar36 = *(undefined4 *)PTR_DAT_00320938;
  *(char *)(IVar32 + iVar34) = (char)uVar36;
  puVar29 = PTR_s_doRestoreCutTransparency_0038262c;
  Image::doRestoreCutTransparency(IVar32,PTR_s_doRestoreCutTransparency_0038262c);
  puVar25 = PTR_s_addChild__00382194;
  BaseElement::addChild_(IVar31,PTR_s_addChild__00382194,IVar32);
  op = PTR_s_allocAndAutorelease_003822a4;
  IVar35 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  puVar26 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar35 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar35,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
  puVar24 = PTR_timelineLoopType_00320a58;
  *(undefined4 *)(IVar35 + *(int *)PTR_timelineLoopType_00320a58) = 1;
  puVar27 = PTR_s_addKeyFrame__00382310;
  KVar3.field3_0xc.field0.field1_0x4 = 1.1;
  KVar3._8_8_ = 0x3f8ccccd00000001;
  KVar3.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar3.field0_0x0 = 0.0;
  KVar3.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar35,PTR_s_addKeyFrame__00382310,KVar3);
  KVar4.field3_0xc.field0.field1_0x4 = 0.9;
  KVar4._8_8_ = 0x3f66666600000000;
  KVar4.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar4.field0_0x0 = 1.2;
  KVar4.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar35,puVar27,KVar4);
  KVar5.field3_0xc.field0.field1_0x4 = 1.1;
  KVar5._8_8_ = 0x3f8ccccd00000000;
  KVar5.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar5.field0_0x0 = 1.2;
  KVar5.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar35,puVar27,KVar5);
  puVar23 = PTR_y_00320968;
  puVar22 = PTR_DAT_00320944;
  puVar21 = PTR_DAT_00320914;
  iVar37 = *(int *)PTR_x_00320964;
  pfVar38 = (float *)(IVar32 + iVar37);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar13 = 2.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar13 = 4.0;
    }
  }
  else {
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1,(int)(longlong)(*pfVar38 + fVar13)),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3,
                              (int)(longlong)(*(float *)(*(int *)PTR_y_00320968 + IVar32) + fVar13))
                     ,0,0,0,0x20);
  auVar15._4_4_ = (int)uVar39;
  auVar15._0_4_ = 1;
  auVar15._8_4_ = (int)uVar40;
  auVar15._12_8_ = in_stack_ffffff90;
  auVar15._20_8_ = 0;
  Timeline::addKeyFrame_(IVar35,puVar27,(KeyFrame)(auVar15 << 0x40));
  if ((*puVar22 & *puVar21) == 0) {
    fVar13 = 2.0;
    if (*puVar22 != 0 || *puVar21 != 0) {
      fVar13 = 4.0;
    }
    fVar14 = *pfVar38 - fVar13;
  }
  else {
    fVar14 = *pfVar38 + -8.0;
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1_00,(int)(longlong)fVar14),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3_00,
                              (int)(longlong)(*(float *)(*(int *)puVar23 + IVar32) - fVar13)),0,0,0,
                     0x20);
  auVar17._4_4_ = (int)uVar40;
  auVar17._0_4_ = (int)uVar39;
  auVar17._8_8_ = in_stack_ffffff90;
  auVar17._16_4_ = 0;
  KVar6.field2_0x8 = SUB204(auVar17 << 0x20,0);
  KVar6.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar17 << 0x20,4);
  KVar6.field0_0x0 = 1.2;
  KVar6.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar35,puVar27,KVar6);
  if ((*puVar22 & *puVar21) == 0) {
    fVar13 = 2.0;
    if (*puVar22 != 0 || *puVar21 != 0) {
      fVar13 = 4.0;
    }
  }
  else {
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1_01,(int)(longlong)(*pfVar38 + fVar13)),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3_01,
                              (int)(longlong)(*(float *)(*(int *)puVar23 + IVar32) + fVar13)),0,0,0,
                     0x20);
  auVar18._4_4_ = (int)uVar40;
  auVar18._0_4_ = (int)uVar39;
  auVar18._8_8_ = in_stack_ffffff90;
  auVar18._16_4_ = 0;
  KVar7.field2_0x8 = SUB204(auVar18 << 0x20,0);
  KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar18 << 0x20,4);
  KVar7.field0_0x0 = 1.2;
  KVar7.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar35,puVar27,KVar7);
  puVar30 = PTR_s_addTimeline_withID__0038292c;
  BaseElement::addTimeline_withID_(IVar32,PTR_s_addTimeline_withID__0038292c,IVar35,1);
  puVar28 = PTR_s_playTimeline__00382318;
  BaseElement::playTimeline_(IVar32,PTR_s_playTimeline__00382318,1);
  *(char *)(IVar33 + iVar34) = (char)uVar36;
  Image::doRestoreCutTransparency(IVar33,puVar29);
  BaseElement::addChild_(IVar31,puVar25,IVar33);
  IVar32 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar32 = Timeline::initWithMaxKeyFramesOnTrack_(IVar32,puVar26,3);
  *(undefined4 *)(IVar32 + *(int *)puVar24) = 1;
  KVar8.field3_0xc.field0.field1_0x4 = 1.1;
  KVar8._8_8_ = 0x3f8ccccd00000001;
  KVar8.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar8.field0_0x0 = 0.0;
  KVar8.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar32,puVar27,KVar8);
  KVar9.field3_0xc.field0.field1_0x4 = 0.9;
  KVar9._8_8_ = 0x3f66666600000000;
  KVar9.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar9.field0_0x0 = 1.2;
  KVar9.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar32,puVar27,KVar9);
  KVar10.field3_0xc.field0.field1_0x4 = 1.1;
  KVar10._8_8_ = 0x3f8ccccd00000000;
  KVar10.field3_0xc._8_8_ = in_stack_ffffff90;
  KVar10.field0_0x0 = 1.2;
  KVar10.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar32,puVar27,KVar10);
  pfVar38 = (float *)(IVar33 + iVar37);
  if ((*puVar22 & *puVar21) == 0) {
    fVar13 = 2.0;
    if (*puVar22 != 0 || *puVar21 != 0) {
      fVar13 = 4.0;
    }
    fVar14 = *pfVar38 - fVar13;
  }
  else {
    fVar14 = *pfVar38 + -8.0;
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1_02,(int)(longlong)fVar14),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3_02,
                              (int)(longlong)(*(float *)(*(int *)puVar23 + IVar33) + fVar13)),0,0,0,
                     0x20);
  auVar16._4_4_ = (int)uVar39;
  auVar16._0_4_ = 1;
  auVar16._8_4_ = (int)uVar40;
  auVar16._12_8_ = in_stack_ffffff90;
  auVar16._20_8_ = 0;
  Timeline::addKeyFrame_(IVar32,puVar27,(KeyFrame)(auVar16 << 0x40));
  if ((*puVar22 & *puVar21) == 0) {
    fVar13 = 2.0;
    if (*puVar22 != 0 || *puVar21 != 0) {
      fVar13 = 4.0;
    }
  }
  else {
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1_03,(int)(longlong)(*pfVar38 + fVar13)),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3_03,
                              (int)(longlong)(*(float *)(*(int *)puVar23 + IVar33) - fVar13)),0,0,0,
                     0x20);
  auVar19._4_4_ = (int)uVar40;
  auVar19._0_4_ = (int)uVar39;
  auVar19._8_8_ = in_stack_ffffff90;
  auVar19._16_4_ = 0;
  KVar11.field2_0x8 = SUB204(auVar19 << 0x20,0);
  KVar11.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar19 << 0x20,4);
  KVar11.field0_0x0 = 1.2;
  KVar11.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar32,puVar27,KVar11);
  if ((*puVar22 & *puVar21) == 0) {
    fVar13 = 2.0;
    if (*puVar22 != 0 || *puVar21 != 0) {
      fVar13 = 4.0;
    }
    fVar14 = *pfVar38 - fVar13;
  }
  else {
    fVar14 = *pfVar38 + -8.0;
    fVar13 = 8.0;
  }
  uVar39 = FixedToFP(CONCAT44(extraout_s1_04,(int)(longlong)fVar14),0,0,0,0x20);
  uVar40 = FixedToFP(CONCAT44(extraout_s3_04,
                              (int)(longlong)(*(float *)(*(int *)puVar23 + IVar33) + fVar13)),0,0,0,
                     0x20);
  auVar20._4_4_ = (int)uVar40;
  auVar20._0_4_ = (int)uVar39;
  auVar20._8_8_ = in_stack_ffffff90;
  auVar20._16_4_ = 0;
  KVar12.field2_0x8 = SUB204(auVar20 << 0x20,0);
  KVar12.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar20 << 0x20,4);
  KVar12.field0_0x0 = 1.2;
  KVar12.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar32,puVar27,KVar12);
  BaseElement::addTimeline_withID_(IVar33,puVar30,IVar32,0);
  BaseElement::playTimeline_(IVar33,puVar28,0);
  return IVar31;
}



