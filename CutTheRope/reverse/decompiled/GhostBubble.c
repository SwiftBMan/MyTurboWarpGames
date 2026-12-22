// Cut the Rope 2.6 (iOS) -[ GhostBubble ] decompiled by Ghidra

// ===== -[GhostBubble addSupportingCloudsTimelines] @ 0x9bff1 =====

/* Function Stack Size: 0x8 bytes */

void GhostBubble::addSupportingCloudsTimelines(ID param_1,SEL param_2)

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
  KeyFrame KVar31;
  KeyFrame KVar32;
  KeyFrame KVar33;
  KeyFrame KVar34;
  KeyFrame KVar35;
  KeyFrame KVar36;
  KeyFrame KVar37;
  KeyFrame KVar38;
  KeyFrame KVar39;
  KeyFrame KVar40;
  KeyFrame KVar41;
  KeyFrame KVar42;
  KeyFrame KVar43;
  KeyFrame KVar44;
  KeyFrame KVar45;
  KeyFrame KVar46;
  KeyFrame KVar47;
  KeyFrame KVar48;
  KeyFrame KVar49;
  KeyFrame KVar50;
  KeyFrame KVar51;
  float fVar52;
  undefined1 auVar53 [28];
  undefined1 auVar54 [28];
  undefined1 auVar55 [28];
  undefined1 auVar56 [28];
  undefined1 auVar57 [28];
  undefined *puVar58;
  undefined *puVar59;
  undefined *puVar60;
  undefined *puVar61;
  undefined *puVar62;
  undefined *op;
  undefined *puVar63;
  undefined *puVar64;
  undefined *puVar65;
  undefined *puVar66;
  undefined *puVar67;
  undefined *puVar68;
  ID IVar69;
  float *pfVar70;
  ID IVar71;
  float *pfVar72;
  float *pfVar73;
  int iVar74;
  int iVar75;
  float *pfVar76;
  int iVar77;
  float fVar78;
  float fVar79;
  undefined4 extraout_s1;
  undefined8 uVar80;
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
  undefined4 extraout_s1_14;
  undefined4 extraout_s1_15;
  undefined4 extraout_s1_16;
  undefined4 extraout_s1_17;
  undefined4 extraout_s1_18;
  undefined4 extraout_s1_19;
  undefined4 extraout_s1_20;
  undefined8 uVar81;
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
  undefined4 extraout_s3_14;
  undefined4 uVar82;
  undefined8 unaff_d9;
  undefined4 uVar83;
  double dVar84;
  double dVar85;
  undefined8 in_stack_ffffff5c;
  
  puVar66 = PTR_s_createWithResID_Quad__00382348;
  IVar69 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xaf,4);
  setBackCloud_(param_1,PTR_s_setBackCloud__0038393c,IVar69);
  puVar65 = PTR_s_backCloud_00383940;
  puVar59 = PTR_DAT_00320944;
  puVar58 = PTR_DAT_00320914;
  iVar75 = *(int *)PTR_x_00320964;
  pfVar73 = (float *)(param_1 + iVar75);
  fVar78 = *pfVar73;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    dVar85 = 28.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      dVar85 = DAT_0009c0f8;
    }
  }
  else {
    dVar85 = DAT_0009c0f0;
  }
  IVar69 = backCloud(param_1,PTR_s_backCloud_00383940);
  puVar60 = PTR_y_00320968;
  iVar77 = *(int *)PTR_y_00320968;
  *(float *)(IVar69 + iVar75) = (float)((double)fVar78 + dVar85);
  pfVar70 = (float *)(param_1 + iVar77);
  fVar79 = *pfVar70;
  if ((*puVar59 & *puVar58) == 0) {
    dVar84 = 8.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      dVar84 = 16.0;
    }
  }
  else {
    dVar84 = DAT_0009c100;
  }
  IVar69 = backCloud(param_1,puVar65);
  *(float *)(IVar69 + iVar77) = (float)((double)fVar79 + dVar84);
  IVar69 = backCloud(param_1,puVar65);
  iVar74 = *(int *)PTR_anchor_00320948;
  uVar3 = (undefined1)*(undefined4 *)PTR_DAT_00320938;
  *(undefined1 *)(IVar69 + iVar74) = uVar3;
  IVar69 = backCloud(param_1,puVar65);
  puVar62 = PTR_s_addChild__00382194;
  BaseElement::addChild_(param_1,PTR_s_addChild__00382194,IVar69);
  op = PTR_s_allocAndAutorelease_003822a4;
  IVar69 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  puVar63 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar69 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar69,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
  puVar61 = PTR_timelineLoopType_00320a58;
  *(undefined4 *)(IVar69 + *(int *)PTR_timelineLoopType_00320a58) = 1;
  puVar64 = PTR_s_addKeyFrame__00382310;
  KVar4.field3_0xc.field0.field1_0x4 = 0.8;
  KVar4._8_8_ = 0x3f4ccccd00000001;
  KVar4.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar4.field0_0x0 = 0.0;
  KVar4.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,PTR_s_addKeyFrame__00382310,KVar4);
  KVar5.field3_0xc.field0.field1_0x4 = 0.78;
  KVar5._8_8_ = 0x3f47ae1400000002;
  KVar5.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar5.field0_0x0 = 0.48;
  KVar5.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar5);
  KVar6.field3_0xc.field0.field1_0x4 = 0.76;
  KVar6._8_8_ = 0x3f428f5c00000003;
  KVar6.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar6.field0_0x0 = 0.48;
  KVar6.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar6);
  KVar7.field3_0xc.field0.field1_0x4 = 0.78;
  KVar7._8_8_ = 0x3f47ae1400000002;
  KVar7.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar7.field0_0x0 = 0.48;
  KVar7.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar7);
  KVar8.field3_0xc.field0.field1_0x4 = 0.8;
  KVar8._8_8_ = 0x3f4ccccd00000003;
  KVar8.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar8.field0_0x0 = 0.48;
  KVar8.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar8);
  IVar71 = backCloud(param_1,puVar65);
  fVar52 = 4.0;
  fVar79 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar79 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar79 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar79);
  IVar71 = backCloud(param_1,puVar65);
  fVar79 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar79 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar79 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar79)),0,0
                     ,0,0x20);
  auVar53._4_4_ = (int)uVar81;
  auVar53._0_4_ = 1;
  auVar53._8_4_ = (int)uVar80;
  auVar53._12_8_ = in_stack_ffffff5c;
  auVar53._20_8_ = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,(KeyFrame)(auVar53 << 0x40));
  IVar71 = backCloud(param_1,puVar65);
  uVar82 = *(undefined4 *)(IVar71 + iVar75);
  IVar71 = backCloud(param_1,puVar65);
  uVar80 = FPToFixed(CONCAT44((int)((ulonglong)((double)fVar78 + dVar85) >> 0x20),uVar82),0,0,3,0x20
                    );
  uVar80 = FixedToFP(uVar80,0,0,0,0x20);
  uVar81 = FPToFixed(CONCAT44(extraout_s3,*(undefined4 *)(IVar71 + iVar77)),0,0,3,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar9.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar9.field2_0x8 = 2;
  KVar9.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar9.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar9.field0_0x0 = 0.48;
  KVar9.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar9);
  IVar71 = backCloud(param_1,puVar65);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) - fVar78);
  IVar71 = backCloud(param_1,puVar65);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_00,(int)(longlong)(*(float *)(IVar71 + iVar77) - fVar78)),
                     0,0,0,0x20);
  KVar10.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar10.field2_0x8 = 3;
  KVar10.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar10.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar10.field0_0x0 = 0.48;
  KVar10.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar10);
  IVar71 = backCloud(param_1,puVar65);
  fVar78 = *(float *)(IVar71 + iVar75);
  IVar71 = backCloud(param_1,puVar65);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_01,(int)(longlong)(fVar78 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_00,(int)(longlong)(*(float *)(IVar71 + iVar77) + 0.0)),0,0
                     ,0,0x20);
  KVar11.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar11.field2_0x8 = 2;
  KVar11.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar11.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar11.field0_0x0 = 0.48;
  KVar11.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar11);
  IVar71 = backCloud(param_1,puVar65);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar78);
  IVar71 = backCloud(param_1,puVar65);
  if (((*puVar59 & *puVar58) == 0) && (fVar52 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar52 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_02,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar52)),
                     0,0,0,0x20);
  KVar12.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar12.field2_0x8 = 3;
  KVar12.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar12.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar12.field0_0x0 = 0.48;
  KVar12.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar12);
  IVar71 = backCloud(param_1,puVar65);
  puVar68 = PTR_s_addTimeline_withID__0038292c;
  BaseElement::addTimeline_withID_(IVar71,PTR_s_addTimeline_withID__0038292c,IVar69,0);
  IVar69 = backCloud(param_1,puVar65);
  puVar65 = PTR_s_playTimeline__00382318;
  BaseElement::playTimeline_(IVar69,PTR_s_playTimeline__00382318,0);
  IVar69 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xaf,3);
  setBackCloud2_(param_1,PTR_s_setBackCloud2__00383934,IVar69);
  puVar67 = PTR_s_backCloud2_00383938;
  fVar78 = *pfVar73;
  if ((*puVar59 & *puVar58) == 0) {
    dVar85 = 22.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      dVar85 = DAT_0009c618;
    }
  }
  else {
    dVar85 = DAT_0009c610;
  }
  IVar69 = backCloud2(param_1,PTR_s_backCloud2_00383938);
  *(float *)(IVar69 + iVar75) = (float)((double)fVar78 + dVar85);
  fVar78 = *pfVar70;
  if ((*puVar59 & *puVar58) == 0) {
    dVar85 = 16.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      dVar85 = DAT_0009c628;
    }
  }
  else {
    dVar85 = DAT_0009c620;
  }
  IVar69 = backCloud2(param_1,puVar67);
  *(float *)(IVar69 + iVar77) = (float)((double)fVar78 + dVar85);
  IVar69 = backCloud2(param_1,puVar67);
  *(undefined1 *)(IVar69 + iVar74) = uVar3;
  IVar69 = backCloud2(param_1,puVar67);
  BaseElement::addChild_(param_1,puVar62,IVar69);
  IVar69 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar69 = Timeline::initWithMaxKeyFramesOnTrack_(IVar69,puVar63,5);
  *(undefined4 *)(IVar69 + *(int *)puVar61) = 1;
  KVar13.field3_0xc.field0.field1_0x4 = 0.93;
  KVar13._8_8_ = 0x3f6e147b00000001;
  KVar13.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar13.field0_0x0 = 0.0;
  KVar13.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar13);
  KVar14.field3_0xc.field0.field1_0x4 = 0.965;
  KVar14._8_8_ = 0x3f770a3d00000002;
  KVar14.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar14.field0_0x0 = 0.4;
  KVar14.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar14);
  KVar15.field3_0xc.field0.field1_0x4 = 1.0;
  KVar15._8_8_ = 0x3f80000000000003;
  KVar15.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar15.field0_0x0 = 0.4;
  KVar15.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar15);
  KVar16.field3_0xc.field0.field1_0x4 = 0.965;
  KVar16._8_8_ = 0x3f770a3d00000002;
  KVar16.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar16.field0_0x0 = 0.4;
  KVar16.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar16);
  KVar17.field3_0xc.field0.field1_0x4 = 0.93;
  KVar17._8_8_ = 0x3f6e147b00000003;
  KVar17.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar17.field0_0x0 = 0.4;
  KVar17.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar17);
  IVar71 = backCloud2(param_1,puVar67);
  fVar79 = 4.0;
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar78);
  IVar71 = backCloud2(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_03,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar78)),
                     0,0,0,0x20);
  auVar54._4_4_ = (int)uVar81;
  auVar54._0_4_ = 1;
  auVar54._8_4_ = (int)uVar80;
  auVar54._12_8_ = in_stack_ffffff5c;
  auVar54._20_8_ = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,(KeyFrame)(auVar54 << 0x40));
  IVar71 = backCloud2(param_1,puVar67);
  uVar83 = (undefined4)((ulonglong)unaff_d9 >> 0x20);
  uVar82 = *(undefined4 *)(IVar71 + iVar75);
  IVar71 = backCloud2(param_1,puVar67);
  uVar80 = FPToFixed(CONCAT44(uVar83,uVar82),0,0,3,0x20);
  uVar80 = FixedToFP(uVar80,0,0,0,0x20);
  uVar81 = FPToFixed(CONCAT44(extraout_s3_01,*(undefined4 *)(IVar71 + iVar77)),0,0,3,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar18.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar18.field2_0x8 = 2;
  KVar18.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar18.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar18.field0_0x0 = 0.4;
  KVar18.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar18);
  IVar71 = backCloud2(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) - fVar78);
  IVar71 = backCloud2(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_04,(int)(longlong)(*(float *)(IVar71 + iVar77) - fVar78)),
                     0,0,0,0x20);
  KVar19.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar19.field2_0x8 = 3;
  KVar19.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar19.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar19.field0_0x0 = 0.4;
  KVar19.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar19);
  IVar71 = backCloud2(param_1,puVar67);
  fVar78 = *(float *)(IVar71 + iVar75);
  IVar71 = backCloud2(param_1,puVar67);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_05,(int)(longlong)(fVar78 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_02,(int)(longlong)(*(float *)(IVar71 + iVar77) + 0.0)),0,0
                     ,0,0x20);
  KVar20.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar20.field2_0x8 = 2;
  KVar20.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar20.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar20.field0_0x0 = 0.4;
  KVar20.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar20);
  IVar71 = backCloud2(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar78);
  IVar71 = backCloud2(param_1,puVar67);
  if (((*puVar59 & *puVar58) == 0) && (fVar79 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar79 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_06,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar79)),
                     0,0,0,0x20);
  KVar21.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar21.field2_0x8 = 3;
  KVar21.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar21.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar21.field0_0x0 = 0.4;
  KVar21.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar21);
  IVar71 = backCloud2(param_1,puVar67);
  BaseElement::addTimeline_withID_(IVar71,puVar68,IVar69,0);
  IVar69 = backCloud2(param_1,puVar67);
  BaseElement::playTimeline_(IVar69,puVar65,0);
  IVar69 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xaf,3);
  setBackCloud3_(param_1,PTR_s_setBackCloud3__00383944,IVar69);
  puVar67 = PTR_s_backCloud3_00383948;
  fVar78 = *pfVar73;
  if ((*puVar59 & *puVar58) == 0) {
    dVar85 = 28.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      dVar85 = DAT_0009cac8;
    }
  }
  else {
    dVar85 = DAT_0009cac0;
  }
  IVar69 = backCloud3(param_1,PTR_s_backCloud3_00383948);
  *(float *)(IVar69 + iVar75) = (float)((double)fVar78 - dVar85);
  fVar78 = *pfVar70;
  if ((*puVar59 & *puVar58) == 0) {
    fVar79 = 5.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar79 = 10.0;
    }
  }
  else {
    fVar79 = 20.0;
  }
  IVar69 = backCloud3(param_1,puVar67);
  *(float *)(IVar69 + iVar77) = fVar78 + fVar79;
  IVar69 = backCloud3(param_1,puVar67);
  *(undefined1 *)(IVar69 + iVar74) = uVar3;
  IVar69 = backCloud3(param_1,puVar67);
  BaseElement::addChild_(param_1,puVar62,IVar69);
  IVar69 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar69 = Timeline::initWithMaxKeyFramesOnTrack_(IVar69,puVar63,5);
  *(undefined4 *)(IVar69 + *(int *)puVar61) = 1;
  KVar22.field3_0xc.field0.field1_0x4 = 0.33;
  KVar22._8_8_ = 0x3ea8f5c300000001;
  KVar22.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar22.field0_0x0 = 0.0;
  KVar22.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar22);
  KVar23.field3_0xc.field0.field1_0x4 = 0.365;
  KVar23._8_8_ = 0x3ebae14800000002;
  KVar23.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar23.field0_0x0 = 0.43;
  KVar23.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar23);
  KVar24.field3_0xc.field0.field1_0x4 = 0.4;
  KVar24._8_8_ = 0x3ecccccd00000003;
  KVar24.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar24.field0_0x0 = 0.43;
  KVar24.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar24);
  KVar25.field3_0xc.field0.field1_0x4 = 0.365;
  KVar25._8_8_ = 0x3ebae14800000002;
  KVar25.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar25.field0_0x0 = 0.43;
  KVar25.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar25);
  KVar26.field3_0xc.field0.field1_0x4 = 0.33;
  KVar26._8_8_ = 0x3ea8f5c300000003;
  KVar26.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar26.field0_0x0 = 0.43;
  KVar26.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar26);
  IVar71 = backCloud3(param_1,puVar67);
  fVar79 = 4.0;
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar78);
  IVar71 = backCloud3(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_07,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar78)),
                     0,0,0,0x20);
  auVar55._4_4_ = (int)uVar81;
  auVar55._0_4_ = 1;
  auVar55._8_4_ = (int)uVar80;
  auVar55._12_8_ = in_stack_ffffff5c;
  auVar55._20_8_ = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,(KeyFrame)(auVar55 << 0x40));
  IVar71 = backCloud3(param_1,puVar67);
  uVar82 = *(undefined4 *)(IVar71 + iVar75);
  IVar71 = backCloud3(param_1,puVar67);
  uVar80 = FPToFixed(CONCAT44(uVar83,uVar82),0,0,3,0x20);
  uVar80 = FixedToFP(uVar80,0,0,0,0x20);
  uVar81 = FPToFixed(CONCAT44(extraout_s3_03,*(undefined4 *)(IVar71 + iVar77)),0,0,3,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar27.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar27.field2_0x8 = 2;
  KVar27.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar27.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar27.field0_0x0 = 0.43;
  KVar27.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar27);
  IVar71 = backCloud3(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) - fVar78);
  IVar71 = backCloud3(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_08,(int)(longlong)(*(float *)(IVar71 + iVar77) - fVar78)),
                     0,0,0,0x20);
  KVar28.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar28.field2_0x8 = 3;
  KVar28.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar28.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar28.field0_0x0 = 0.43;
  KVar28.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar28);
  IVar71 = backCloud3(param_1,puVar67);
  fVar78 = *(float *)(IVar71 + iVar75);
  IVar71 = backCloud3(param_1,puVar67);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_09,(int)(longlong)(fVar78 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_04,(int)(longlong)(*(float *)(IVar71 + iVar77) + 0.0)),0,0
                     ,0,0x20);
  KVar29.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar29.field2_0x8 = 2;
  KVar29.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar29.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar29.field0_0x0 = 0.43;
  KVar29.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar29);
  IVar71 = backCloud3(param_1,puVar67);
  fVar78 = 4.0;
  if (((*puVar59 & *puVar58) == 0) && (fVar78 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar78 = 2.0;
  }
  uVar82 = (undefined4)(longlong)(*(float *)(IVar71 + iVar75) + fVar78);
  IVar71 = backCloud3(param_1,puVar67);
  if (((*puVar59 & *puVar58) == 0) && (fVar79 = 1.0, *puVar59 != 0 || *puVar58 != 0)) {
    fVar79 = 2.0;
  }
  uVar81 = FixedToFP(CONCAT44(uVar82,uVar82),0,0,0,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_10,(int)(longlong)(*(float *)(IVar71 + iVar77) + fVar79)),
                     0,0,0,0x20);
  KVar30.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar30.field2_0x8 = 3;
  KVar30.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar30.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar30.field0_0x0 = 0.43;
  KVar30.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar69,puVar64,KVar30);
  IVar71 = backCloud3(param_1,puVar67);
  BaseElement::addTimeline_withID_(IVar71,puVar68,IVar69,0);
  IVar69 = backCloud3(param_1,puVar67);
  BaseElement::playTimeline_(IVar69,puVar65,0);
  IVar69 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xaf,4);
  bVar2 = *puVar59;
  bVar1 = *puVar58;
  if ((bVar2 & bVar1) == 0) {
    dVar85 = 23.0;
    if (bVar2 != 0 || bVar1 != 0) {
      dVar85 = DAT_0009d2b8;
    }
  }
  else {
    dVar85 = DAT_0009d2b0;
  }
  pfVar76 = (float *)(iVar75 + IVar69);
  *pfVar76 = (float)((double)*pfVar73 - dVar85);
  if ((bVar2 & bVar1) == 0) {
    dVar85 = 16.0;
    if (bVar1 != 0 || bVar2 != 0) {
      dVar85 = DAT_0009d2c8;
    }
  }
  else {
    dVar85 = DAT_0009d2c0;
  }
  pfVar72 = (float *)(iVar77 + IVar69);
  *pfVar72 = (float)((double)*pfVar70 + dVar85);
  *(undefined1 *)(IVar69 + iVar74) = uVar3;
  puVar67 = PTR_s_doRestoreCutTransparency_0038262c;
  Image::doRestoreCutTransparency(IVar69,PTR_s_doRestoreCutTransparency_0038262c);
  BaseElement::addChild_(param_1,puVar62,IVar69);
  IVar71 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar71 = Timeline::initWithMaxKeyFramesOnTrack_(IVar71,puVar63,5);
  *(undefined4 *)(IVar71 + *(int *)puVar61) = 1;
  KVar31.field3_0xc.field0.field1_0x4 = 0.6;
  KVar31._8_8_ = 0x3f19999a00000001;
  KVar31.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar31.field0_0x0 = 0.0;
  KVar31.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar31);
  KVar32.field3_0xc.field0.field1_0x4 = 0.565;
  KVar32._8_8_ = 0x3f10a3d700000002;
  KVar32.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar32.field0_0x0 = 0.42;
  KVar32.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar32);
  KVar33.field3_0xc.field0.field1_0x4 = 0.53;
  KVar33._8_8_ = 0x3f07ae1400000003;
  KVar33.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar33.field0_0x0 = 0.42;
  KVar33.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar33);
  KVar34.field3_0xc.field0.field1_0x4 = 0.565;
  KVar34._8_8_ = 0x3f10a3d700000002;
  KVar34.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar34.field0_0x0 = 0.42;
  KVar34.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar34);
  KVar35.field3_0xc.field0.field1_0x4 = 0.6;
  KVar35._8_8_ = 0x3f19999a00000003;
  KVar35.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar35.field0_0x0 = 0.42;
  KVar35.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar35);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
    fVar79 = *pfVar76 - fVar78;
  }
  else {
    fVar79 = *pfVar76 + -4.0;
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_11,(int)(longlong)fVar79),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_05,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) + fVar78)),0,0,0,
                     0x20);
  auVar56._4_4_ = (int)uVar80;
  auVar56._0_4_ = 1;
  auVar56._8_4_ = (int)uVar81;
  auVar56._12_8_ = in_stack_ffffff5c;
  auVar56._20_8_ = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,(KeyFrame)(auVar56 << 0x40));
  uVar81 = FPToFixed(CONCAT44(extraout_s3_06,*pfVar72),0,0,3,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_12,(int)(longlong)(*pfVar76 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar36.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar36.field2_0x8 = 2;
  KVar36.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar36.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar36.field0_0x0 = 0.42;
  KVar36.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar36);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
  }
  else {
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_13,(int)(longlong)(*pfVar76 + fVar78)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_07,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) - fVar78)),0,0,0,
                     0x20);
  KVar37.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar37.field2_0x8 = 3;
  KVar37.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar37.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar37.field0_0x0 = 0.42;
  KVar37.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar37);
  uVar81 = FPToFixed(CONCAT44(extraout_s3_08,*pfVar76),0,0,3,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_14,(int)(longlong)(*pfVar72 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar38.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar38.field2_0x8 = 2;
  KVar38.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar38.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar38.field0_0x0 = 0.42;
  KVar38.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar38);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
    fVar79 = *pfVar76 - fVar78;
  }
  else {
    fVar79 = *pfVar76 + -4.0;
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_15,(int)(longlong)fVar79),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_09,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) + fVar78)),0,0,0,
                     0x20);
  KVar39.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar39.field2_0x8 = 3;
  KVar39.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar39.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar39.field0_0x0 = 0.42;
  KVar39.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar39);
  BaseElement::addTimeline_withID_(IVar69,puVar68,IVar71,0);
  BaseElement::playTimeline_(IVar69,puVar65,0);
  IVar69 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xaf,0);
  bVar2 = *puVar59;
  bVar1 = *puVar58;
  if ((bVar2 & bVar1) == 0) {
    fVar78 = 5.0;
    if (bVar2 != 0 || bVar1 != 0) {
      fVar78 = 10.0;
    }
  }
  else {
    fVar78 = 20.0;
  }
  pfVar76 = (float *)(iVar75 + IVar69);
  *pfVar76 = *pfVar73 - fVar78;
  if ((bVar2 & bVar1) == 0) {
    dVar85 = 25.0;
    if (bVar1 != 0 || bVar2 != 0) {
      dVar85 = DAT_0009d640;
    }
  }
  else {
    dVar85 = DAT_0009d638;
  }
  pfVar73 = (float *)(iVar77 + IVar69);
  *pfVar73 = (float)((double)*pfVar70 + dVar85);
  *(undefined1 *)(IVar69 + iVar74) = uVar3;
  Image::doRestoreCutTransparency(IVar69,puVar67);
  BaseElement::addChild_(param_1,puVar62,IVar69);
  IVar71 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar71 = Timeline::initWithMaxKeyFramesOnTrack_(IVar71,puVar63,5);
  *(undefined4 *)(IVar71 + *(int *)puVar61) = 1;
  KVar40.field3_0xc.field0.field1_0x4 = 0.93;
  KVar40._8_8_ = 0x3f6e147b00000001;
  KVar40.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar40.field0_0x0 = 0.0;
  KVar40.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar40);
  KVar41.field3_0xc.field0.field1_0x4 = 0.965;
  KVar41._8_8_ = 0x3f770a3d00000002;
  KVar41.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar41.field0_0x0 = 0.47;
  KVar41.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar41);
  KVar42.field3_0xc.field0.field1_0x4 = 1.0;
  KVar42._8_8_ = 0x3f80000000000003;
  KVar42.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar42.field0_0x0 = 0.47;
  KVar42.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar42);
  KVar43.field3_0xc.field0.field1_0x4 = 0.965;
  KVar43._8_8_ = 0x3f770a3d00000002;
  KVar43.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar43.field0_0x0 = 0.47;
  KVar43.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar43);
  KVar44.field3_0xc.field0.field1_0x4 = 0.93;
  KVar44._8_8_ = 0x3f6e147b00000003;
  KVar44.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar44.field0_0x0 = 0.47;
  KVar44.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar44);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
  }
  else {
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_16,(int)(longlong)(*pfVar76 + fVar78)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_10,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) - fVar78)),0,0,0,
                     0x20);
  auVar57._4_4_ = (int)uVar80;
  auVar57._0_4_ = 1;
  auVar57._8_4_ = (int)uVar81;
  auVar57._12_8_ = in_stack_ffffff5c;
  auVar57._20_8_ = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,(KeyFrame)(auVar57 << 0x40));
  uVar81 = FPToFixed(CONCAT44(extraout_s3_11,*pfVar76),0,0,3,0x20);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_17,(int)(longlong)(*pfVar73 + 0.0)),0,0,0,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar45.field3_0xc.field0.field0_0x0 = (float)(int)uVar81;
  KVar45.field2_0x8 = 2;
  KVar45.field3_0xc.field0.field1_0x4 = (float)(int)uVar80;
  KVar45.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar45.field0_0x0 = 0.47;
  KVar45.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar45);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
    fVar79 = *pfVar76 - fVar78;
  }
  else {
    fVar79 = *pfVar76 + -4.0;
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_18,(int)(longlong)fVar79),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_12,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) + fVar78)),0,0,0,
                     0x20);
  KVar46.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar46.field2_0x8 = 3;
  KVar46.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar46.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar46.field0_0x0 = 0.47;
  KVar46.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar46);
  uVar80 = FixedToFP(CONCAT44(extraout_s1_19,(int)(longlong)(*pfVar76 + 0.0)),0,0,0,0x20);
  uVar81 = FPToFixed(CONCAT44(extraout_s3_13,*pfVar73),0,0,3,0x20);
  uVar81 = FixedToFP(uVar81,0,0,0,0x20);
  KVar47.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar47.field2_0x8 = 2;
  KVar47.field3_0xc.field0.field1_0x4 = (float)(int)uVar81;
  KVar47.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar47.field0_0x0 = 0.47;
  KVar47.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar47);
  if ((*puVar59 & *puVar58) == 0) {
    fVar78 = 1.0;
    if (*puVar59 != 0 || *puVar58 != 0) {
      fVar78 = 2.0;
    }
  }
  else {
    fVar78 = 4.0;
  }
  uVar80 = FixedToFP(CONCAT44(extraout_s1_20,(int)(longlong)(*pfVar76 + fVar78)),0,0,0,0x20);
  uVar81 = FixedToFP(CONCAT44(extraout_s3_14,
                              (int)(longlong)(*(float *)(*(int *)puVar60 + IVar69) - fVar78)),0,0,0,
                     0x20);
  uVar82 = (undefined4)uVar81;
  KVar48.field3_0xc.field0.field0_0x0 = (float)(int)uVar80;
  KVar48.field2_0x8 = 3;
  KVar48.field3_0xc._4_4_ = uVar82;
  KVar48.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar48.field0_0x0 = 0.47;
  KVar48.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar48);
  KVar49.field3_0xc._4_4_ = uVar82;
  KVar49._8_8_ = 0x43af000000000001;
  KVar49.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar49.field0_0x0 = 0.0;
  KVar49.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar49);
  KVar50.field3_0xc._4_4_ = uVar82;
  KVar50._8_8_ = 0x43af000000000001;
  KVar50.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar50.field0_0x0 = 0.0;
  KVar50.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar50);
  KVar51.field3_0xc._4_4_ = uVar82;
  KVar51._8_8_ = 0x43af000000000001;
  KVar51.field3_0xc._8_8_ = in_stack_ffffff5c;
  KVar51.field0_0x0 = 0.0;
  KVar51.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar71,puVar64,KVar51);
  BaseElement::addTimeline_withID_(IVar69,puVar68,IVar71,0);
  BaseElement::playTimeline_(IVar69,puVar65,0);
  *(undefined1 *)(param_1 + *(int *)PTR_passTransformationsToChilds_003209bc) = 1;
  return;
}



// ===== -[GhostBubble draw] @ 0x9d649 =====

/* Function Stack Size: 0x8 bytes */

void GhostBubble::draw(ID param_1,SEL param_2)

{
  ID local_20;
  undefined *local_1c;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_GhostBubble_00388a6c;
  local_18 = param_1;
  BaseElement::preDraw((ID)&local_18,PTR_s_preDraw_00382c6c);
  if (*(char *)(param_1 + *(int *)PTR_withoutShadow_00320b08) == '\0') {
    if (*(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0) == 0xffffffff) {
      thunk_FUN_0000c998(*(undefined4 *)(param_1 + *(int *)PTR_texture_00320d18),
                         *(undefined4 *)(param_1 + *(int *)PTR_drawX_00320ab8),
                         *(undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc));
    }
    else {
      Image::drawQuad_(param_1,PTR_s_drawQuad__003833f0,
                       *(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0));
    }
  }
  if (*(char *)(param_1 + *(int *)PTR_popped_00320b04) == '\0') {
    local_1c = PTR_GhostBubble_00388a6c;
    local_20 = param_1;
    BaseElement::postDraw((ID)&local_20,PTR_s_postDraw_00382ca0);
  }
  else {
    FUN_000ba424(param_1);
  }
  return;
}



// ===== -[GhostBubble dealloc] @ 0x9d71d =====

/* Function Stack Size: 0x8 bytes */

void GhostBubble::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setBackCloud_(param_1,PTR_s_setBackCloud__0038393c,0);
  setBackCloud2_(param_1,PTR_s_setBackCloud2__00383934,0);
  setBackCloud3_(param_1,PTR_s_setBackCloud3__00383944,0);
  local_10 = PTR_GhostBubble_00388a6c;
  local_14 = param_1;
  Bubble::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[GhostBubble backCloud] @ 0x9d789 =====

/* Function Stack Size: 0x8 bytes */

ID GhostBubble::backCloud(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _backCloud);
}



// ===== -[GhostBubble setBackCloud:] @ 0x9d799 =====

/* Function Stack Size: 0xc bytes */

void GhostBubble::setBackCloud_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_backCloud);
  return;
}



// ===== -[GhostBubble backCloud2] @ 0x9d7a9 =====

/* Function Stack Size: 0x8 bytes */

ID GhostBubble::backCloud2(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _backCloud2);
}



// ===== -[GhostBubble setBackCloud2:] @ 0x9d7b9 =====

/* Function Stack Size: 0xc bytes */

void GhostBubble::setBackCloud2_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_backCloud2);
  return;
}



// ===== -[GhostBubble backCloud3] @ 0x9d7c9 =====

/* Function Stack Size: 0x8 bytes */

ID GhostBubble::backCloud3(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _backCloud3);
}



// ===== -[GhostBubble setBackCloud3:] @ 0x9d7d9 =====

/* Function Stack Size: 0xc bytes */

void GhostBubble::setBackCloud3_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_backCloud3);
  return;
}



