// Cut the Rope 2.6 (iOS) -[ GameScene ] decompiled by Ghidra

// ===== -[GameScene pointOutOfScreen:] @ 0x23351 =====

/* Function Stack Size: 0xc bytes */

bool GameScene::pointOutOfScreen_(ID param_1,SEL param_2,ID param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  double *pdVar4;
  double dVar5;
  double dVar6;
  
  bVar1 = *PTR_DAT_00320914;
  bVar2 = *PTR_DAT_00320944;
  bVar3 = bVar2 & bVar1;
  dVar5 = (double)*(float *)(*(int *)PTR_pos_00320bdc + param_3 + 4);
  if (*(int *)(param_1 + pack) == 10) {
    if (bVar3 == 0) {
      pdVar4 = (double *)&DAT_00023480;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar4 = (double *)&DAT_00023488;
      }
      dVar6 = *pdVar4;
    }
    else {
      dVar6 = DAT_00023478;
    }
    if ((double)*(float *)(mapHeight + param_1) + dVar6 < dVar5) {
      return 1;
    }
    if (bVar3 == 0) {
      pdVar4 = (double *)&DAT_00023498;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar4 = (double *)&DAT_000234a0;
      }
      dVar6 = *pdVar4;
    }
    else {
      dVar6 = DAT_00023490;
    }
  }
  else {
    if (bVar3 == 0) {
      pdVar4 = (double *)&DAT_00023450;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar4 = (double *)&DAT_00023458;
      }
      dVar6 = *pdVar4;
    }
    else {
      dVar6 = DAT_00023448;
    }
    if ((double)*(float *)(mapHeight + param_1) + dVar6 < dVar5) {
      return 1;
    }
    if (bVar3 == 0) {
      pdVar4 = (double *)&DAT_00023468;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar4 = (double *)&DAT_00023470;
      }
      dVar6 = *pdVar4;
    }
    else {
      dVar6 = DAT_00023460;
    }
  }
  return (uint)(dVar5 < dVar6);
}



// ===== -[GameScene init] @ 0x234a9 =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::init(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  KeyFrame KVar8;
  KeyFrame KVar9;
  undefined1 auVar10 [16];
  undefined1 auVar11 [20];
  undefined1 auVar12 [20];
  undefined1 auVar13 [20];
  undefined1 auVar14 [20];
  undefined1 auVar15 [20];
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined *puVar21;
  undefined *puVar22;
  ID self;
  ID IVar23;
  ID IVar24;
  undefined4 *puVar25;
  undefined4 *puVar26;
  int iVar27;
  int iVar28;
  undefined4 uVar29;
  int iVar30;
  int iVar31;
  undefined4 uVar32;
  float extraout_s0;
  undefined4 extraout_s1;
  undefined8 uVar33;
  undefined4 extraout_s1_00;
  undefined4 uVar34;
  undefined8 extraout_d0;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined8 extraout_d0_00;
  undefined4 extraout_s3;
  undefined4 uVar35;
  undefined8 extraout_d1;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined8 extraout_d1_00;
  undefined8 uVar36;
  undefined8 uVar37;
  undefined8 uVar38;
  undefined8 uVar39;
  ID local_38;
  undefined *local_34;
  
  puVar21 = PTR_s_init_00382150;
  local_34 = PTR_GameScene_0038890c;
  local_38 = param_1;
  self = BaseElement::init((ID)&local_38,PTR_s_init_00382150);
  if (self != 0) {
    IVar23 = Application::sharedRootController
                       ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    puVar17 = PTR_s_alloc_0038215c;
    IVar24 = _objc_msgSend((ID)PTR_DelayedDispatcher_00387fe0,PTR_s_alloc_0038215c);
    IVar24 = DelayedDispatcher::init(IVar24,puVar21);
    *(ID *)(self + dd) = IVar24;
    puVar20 = PTR_s_allocAndAutorelease_003822a4;
    IVar24 = NSMutableSet::allocAndAutorelease
                       ((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,
                        PTR_s_allocAndAutorelease_003822a4);
    IVar24 = NSMutableSet::init(IVar24,puVar21);
    _objc_msgSend(self,PTR_s_setReplayTouchesBegan__0038295c,IVar24);
    IVar24 = NSMutableSet::allocAndAutorelease((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,puVar20);
    IVar24 = NSMutableSet::init(IVar24,puVar21);
    _objc_msgSend(self,PTR_s_setReplayTouchesMoved__00382960,IVar24);
    IVar24 = NSMutableSet::allocAndAutorelease((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,puVar20);
    IVar24 = NSMutableSet::init(IVar24,puVar21);
    _objc_msgSend(self,PTR_s_setReplayTouchesEnded__00382964,IVar24);
    IVar24 = NSMutableSet::allocAndAutorelease((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,puVar20);
    IVar24 = NSMutableSet::init(IVar24,puVar21);
    _objc_msgSend(self,PTR_s_setReplayTouchesCanceled__00382968,IVar24);
    IVar24 = _objc_msgSend((ID)PTR_XMLDomLoader_00387fe4,puVar17);
    IVar24 = XMLDomLoader::init(IVar24,puVar21);
    iVar31 = tempLoader;
    *(ID *)(self + tempLoader) = IVar24;
    Loader::turnOnCache(IVar24,PTR_s_turnOnCache_0038296c);
    _objc_msgSend(*(ID *)(self + iVar31),PTR_s_setDelegate__00382240,self);
    *(undefined4 *)(self + initialCameraToStarDistance) = 0xbf800000;
    *(undefined4 *)(self + restartState) = 0xffffffff;
    puVar16 = PTR_s_create_00382148;
    IVar24 = _objc_msgSend((ID)PTR_AnimationsPool_00387fe8,PTR_s_create_00382148);
    iVar31 = aniPool;
    iVar30 = *(int *)PTR_visible_003209d4;
    *(ID *)(self + aniPool) = IVar24;
    *(undefined1 *)(IVar24 + iVar30) = 0;
    puVar22 = PTR_s_addChild__00382194;
    BaseElement::addChild_(self,PTR_s_addChild__00382194,*(ID *)(self + iVar31));
    IVar24 = _objc_msgSend((ID)PTR_AnimationsPool_00387fe8,puVar16);
    iVar31 = staticAniPool;
    *(ID *)(self + staticAniPool) = IVar24;
    *(undefined1 *)(IVar24 + iVar30) = 0;
    BaseElement::addChild_(self,puVar22,*(ID *)(self + iVar31));
    IVar24 = _objc_msgSend((ID)PTR_Curtains_00387fec,puVar17);
    IVar24 = Curtains::init(IVar24,puVar21);
    *(ID *)(self + hintCurtains) = IVar24;
    Curtains::hide_(IVar24,PTR_s_hide__00382970,'\x01');
    IVar24 = _objc_msgSend((ID)PTR_BaseElement_00387eec,PTR_s_new_00382974);
    *(ID *)(self + decalsLayer) = IVar24;
    IVar24 = _objc_msgSend((ID)PTR_Camera2D_00387ff0,puVar17);
    IVar24 = Camera2D::initWithSpeed_andType_
                       (IVar24,PTR_s_initWithSpeed_andType__00382978,extraout_s0,0x40e00000);
    *(ID *)(self + camera) = IVar24;
    IVar23 = _objc_msgSend(IVar23,PTR_s_getPack_003824ac);
    puVar21 = PTR_DAT_003209a4;
    *(ID *)(self + pack) = IVar23;
    if ((*puVar21 == '\0') || (IVar23 != 0x10)) {
      uVar32 = *(undefined4 *)(&DAT_00316248 + IVar23 * 4);
    }
    else {
      uVar32 = 0x164;
    }
    IVar23 = _objc_msgSend((ID)PTR_TileMap_00387ff4,puVar17);
    IVar23 = TileMap::initWithRows_Columns_(IVar23,PTR_s_initWithRows_Columns__0038297c,1,1);
    iVar31 = back;
    *(ID *)(self + back) = IVar23;
    TileMap::setRepeatHorizontally_(IVar23,PTR_s_setRepeatHorizontally__00382980,1);
    _objc_msgSend(*(ID *)(self + iVar31),PTR_s_setRepeatVertically__00382984,1);
    IVar24 = *(ID *)(self + iVar31);
    IVar23 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,uVar32);
    iVar30 = 0;
    _objc_msgSend(IVar24,PTR_s_addTile_Quad_withID__00382988,IVar23,0,0);
    _objc_msgSend(*(ID *)(self + iVar31),PTR_s_fillStartAtRow_Column_Rows_Colum_0038298c,0,0,1,1,0);
    puVar21 = PTR_s_retain_00382158;
    iVar31 = self + fingerCuts;
    do {
      IVar23 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar16);
      *(ID *)(iVar31 + iVar30 * 4) = IVar23;
      _objc_msgSend(IVar23,puVar21);
      iVar30 = iVar30 + 1;
    } while (iVar30 != 5);
    IVar23 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xe3,9);
    iVar31 = spTutorialFinger;
    *(ID *)(self + spTutorialFinger) = IVar23;
    BaseElement::setName_(IVar23,PTR_s_setName__00382298,0x32d4b8);
    iVar30 = *(int *)PTR_width_00320960;
    *(undefined4 *)(*(int *)(self + iVar31) + *(int *)PTR_rotation_003209c0) = 0;
    puVar16 = PTR_height_0032094c;
    uVar33 = FloatVectorMult(CONCAT44(extraout_s1,*(undefined4 *)(iVar30 + *(int *)(self + iVar31)))
                             ,0xbf000000bf000000,2,0x20);
    iVar30 = *(int *)PTR_rotationCenterY_003209c8;
    *(int *)(*(int *)(self + iVar31) + *(int *)PTR_rotationCenterX_003209c4) = (int)uVar33;
    puVar17 = PTR_s_setEnabled__0038225c;
    uVar33 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar33 >> 0x20),
                                      *(undefined4 *)(*(int *)puVar16 + *(int *)(self + iVar31))),
                             0xbf000000bf000000,2,0x20);
    *(int *)(*(int *)(self + iVar31) + iVar30) = (int)uVar33;
    _objc_msgSend(*(ID *)(self + iVar31),puVar17,(int)uVar33,0);
    puVar17 = PTR_DAT_00320944;
    puVar16 = PTR_DAT_00320914;
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      puVar26 = &DAT_00023d6c;
      puVar25 = &DAT_00023d64;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        puVar25 = &DAT_00023d68;
        puVar26 = &DAT_00023d70;
      }
      uVar29 = *puVar25;
      uVar32 = *puVar26;
    }
    else {
      uVar32 = DAT_00023d60;
      uVar29 = DAT_00023d5c;
    }
    iVar30 = *(int *)PTR_scaleX_00320958;
    *(undefined4 *)(*(int *)(self + iVar31) + *(int *)PTR_scaleY_0032095c) = 0x3f19999a;
    puVar18 = PTR_x_00320964;
    *(undefined4 *)(*(int *)(self + iVar31) + iVar30) = 0x3f19999a;
    puVar19 = PTR_y_00320968;
    iVar30 = *(int *)puVar18;
    *(undefined4 *)(*(int *)(self + iVar31) + iVar30) = uVar32;
    iVar28 = *(int *)puVar19;
    *(undefined4 *)(*(int *)(self + iVar31) + iVar28) = uVar29;
    IVar23 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar20,uVar29);
    IVar23 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar23,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,0x23);
    puVar20 = PTR_DAT_00320990;
    uVar37 = *(undefined8 *)PTR_DAT_00320990;
    uVar36 = *(undefined8 *)PTR_DAT_00320990;
    uVar33 = *(undefined8 *)PTR_DAT_00320990;
    *(undefined4 *)(IVar23 + *(int *)PTR_timelineLoopType_00320a58) = 1;
    puVar18 = PTR_s_addKeyFrame__00382310;
    uVar32 = *(undefined4 *)(puVar20 + 0xc);
    uVar29 = *(undefined4 *)(puVar20 + 8);
    auVar11._8_4_ = uVar29;
    auVar11._0_8_ = uVar33;
    auVar11._12_4_ = uVar32;
    auVar11._16_4_ = 0;
    KVar1.field2_0x8 = SUB204(auVar11 << 0x20,0);
    KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar11 << 0x20,4);
    KVar1.field0_0x0 = 0.0;
    KVar1.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar23,PTR_s_addKeyFrame__00382310,KVar1);
    auVar12._8_4_ = uVar29;
    auVar12._0_8_ = uVar36;
    auVar12._12_4_ = uVar32;
    auVar12._16_4_ = 0;
    KVar2.field2_0x8 = SUB204(auVar12 << 0x20,0);
    KVar2.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar12 << 0x20,4);
    KVar2.field0_0x0 = 1.0;
    KVar2.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar23,puVar18,KVar2);
    auVar10 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar13._16_4_ = 0;
    auVar13._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
    KVar3.field2_0x8 = SUB204(auVar13 << 0x20,0);
    KVar3.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar13 << 0x20,4);
    KVar3.field0_0x0 = 1.0;
    KVar3.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar23,puVar18,KVar3);
    auVar14._16_4_ = 0;
    auVar14._0_16_ = auVar10;
    KVar4.field2_0x8 = SUB204(auVar14 << 0x20,0);
    KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar14 << 0x20,4);
    KVar4.field0_0x0 = 4.0;
    KVar4.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar23,puVar18,KVar4);
    auVar15._8_4_ = uVar29;
    auVar15._0_8_ = uVar37;
    auVar15._12_4_ = uVar32;
    auVar15._16_4_ = 0;
    KVar5.field2_0x8 = SUB204(auVar15 << 0x20,0);
    KVar5.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar15 << 0x20,4);
    KVar5.field0_0x0 = 1.0;
    KVar5.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar23,puVar18,KVar5);
    if ((*puVar17 & *puVar16) == 0) {
      uVar36 = 0x40a0000040a00000;
      uVar33 = 0x40e0000040e00000;
      uVar34 = 0x41600000;
      uVar35 = 0x41200000;
      if (*puVar17 != 0 || *puVar16 != 0) {
        uVar33 = 0x40e0000041600000;
        uVar36 = 0x40a0000041200000;
      }
    }
    else {
      uVar33 = 0x41e0000041e00000;
      uVar36 = 0x41a0000041a00000;
      uVar34 = extraout_s1_00;
      uVar35 = extraout_s3;
    }
    uVar37 = FPToFixed(CONCAT44(uVar34,*(undefined4 *)(*(int *)(self + iVar31) + iVar28)),0,0,3,0x20
                      );
    uVar38 = FPToFixed(CONCAT44(uVar35,*(undefined4 *)(*(int *)(self + iVar31) + iVar30)),0,0,3,0x20
                      );
    uVar37 = FixedToFP(uVar37,0,0,0,0x20);
    uVar38 = FixedToFP(uVar38,0,0,0,0x20);
    Timeline::addKeyFrame_
              (IVar23,puVar18,
               (KeyFrame)
               (ZEXT1628(CONCAT412(uVar32,CONCAT48(uVar29,CONCAT44((int)uVar37,(int)uVar38)))) <<
               0x60));
    IVar24 = *(ID *)(self + iVar31);
    iVar27 = 7;
    uVar37 = extraout_d0;
    uVar38 = extraout_d1;
    do {
      uVar38 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar38 >> 0x20),
                                       *(undefined4 *)(IVar24 + iVar28)),uVar33,2,0x20);
      uVar37 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar37 >> 0x20),
                                       *(undefined4 *)(IVar24 + iVar30)),uVar36,2,0x20);
      uVar39 = FPToFixed(uVar38,0,0,3,0x20);
      uVar38 = FPToFixed(uVar37,0,0,3,0x20);
      uVar37 = FixedToFP(uVar39,0,0,0,0x20);
      uVar38 = FixedToFP(uVar38,0,0,0,0x20);
      KVar6.field3_0xc.field0.field0_0x0 = (float)(int)uVar38;
      KVar6.field2_0x8 = 3;
      KVar6.field3_0xc.field0.field1_0x4 = (float)(int)uVar37;
      KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar29;
      KVar6.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
      KVar6.field0_0x0 = 0.25;
      KVar6.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar23,puVar18,KVar6);
      uVar38 = FPToFixed(CONCAT44(extraout_s1_01,*(undefined4 *)(*(int *)(self + iVar31) + iVar30)),
                         0,0,3,0x20);
      uVar37 = FPToFixed(CONCAT44(extraout_s3_00,*(undefined4 *)(*(int *)(self + iVar31) + iVar28)),
                         0,0,3,0x20);
      uVar38 = FixedToFP(uVar38,0,0,0,0x20);
      uVar37 = FixedToFP(uVar37,0,0,0,0x20);
      KVar7.field3_0xc.field0.field0_0x0 = (float)(int)uVar38;
      KVar7.field2_0x8 = 2;
      KVar7.field3_0xc.field0.field1_0x4 = (float)(int)uVar37;
      KVar7.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar29;
      KVar7.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
      KVar7.field0_0x0 = 0.25;
      KVar7.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar23,puVar18,KVar7);
      uVar38 = FloatVectorAdd(uVar36,CONCAT44(extraout_s1_02,
                                              *(undefined4 *)(*(int *)(self + iVar31) + iVar30)),2);
      uVar37 = FloatVectorAdd(uVar33,CONCAT44(extraout_s3_01,
                                              *(undefined4 *)(*(int *)(self + iVar31) + iVar28)),2);
      uVar38 = FPToFixed(uVar38,0,0,3,0x20);
      uVar37 = FPToFixed(uVar37,0,0,3,0x20);
      uVar38 = FixedToFP(uVar38,0,0,0,0x20);
      uVar37 = FixedToFP(uVar37,0,0,0,0x20);
      KVar8.field3_0xc.field0.field0_0x0 = (float)(int)uVar38;
      KVar8.field2_0x8 = 3;
      KVar8.field3_0xc.field0.field1_0x4 = (float)(int)uVar37;
      KVar8.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar29;
      KVar8.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
      KVar8.field0_0x0 = 0.25;
      KVar8.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar23,puVar18,KVar8);
      uVar37 = FPToFixed(CONCAT44(extraout_s1_03,*(undefined4 *)(*(int *)(self + iVar31) + iVar30)),
                         0,0,3,0x20);
      uVar38 = FPToFixed(CONCAT44(extraout_s3_02,*(undefined4 *)(*(int *)(self + iVar31) + iVar28)),
                         0,0,3,0x20);
      uVar37 = FixedToFP(uVar37,0,0,0,0x20);
      uVar38 = FixedToFP(uVar38,0,0,0,0x20);
      KVar9.field3_0xc.field0.field0_0x0 = (float)(int)uVar37;
      KVar9.field2_0x8 = 2;
      KVar9.field3_0xc.field0.field1_0x4 = (float)(int)uVar38;
      KVar9.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar29;
      KVar9.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
      KVar9.field0_0x0 = 0.25;
      KVar9.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar23,puVar18,KVar9);
      IVar24 = *(ID *)(self + iVar31);
      iVar27 = iVar27 + -1;
      uVar37 = extraout_d0_00;
      uVar38 = extraout_d1_00;
    } while (iVar27 != 0);
    _objc_msgSend(IVar24,PTR_s_addTimeline__00382314,IVar23);
    BaseElement::addChild_(self,puVar22,*(ID *)(self + iVar31));
    IVar23 = AnimationHelper::createWithAction_
                       ((ID)PTR_AnimationHelper_00387ff8,PTR_s_createWithAction__00382990,0);
    IVar23 = _objc_msgSend(IVar23,puVar21);
    *(ID *)(self + animHelper) = IVar23;
  }
  return self;
}



// ===== -[GameScene xmlLoaderFinishedWith:from:withSuccess:] @ 0x23d75 =====

/* Function Stack Size: 0x14 bytes */

void GameScene::xmlLoaderFinishedWith_from_withSuccess_
               (ID param_1,SEL param_2,ID param_3,ID param_4,char param_5)

{
  ID self;
  undefined **ppuVar1;
  
  self = Application::sharedRootController
                   ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  _objc_msgSend(self,PTR_s_setMap__00382994,param_3);
  CTRRootController::checkMapIsValid_
            ((ID)PTR_CTRRootController_00387f6c,PTR_s_checkMapIsValid__00382998,
             *(ID *)(*(int *)(param_1 + tempLoader) + *(int *)PTR_receivedData_00320bd0));
  if (*(char *)(param_1 + animateRestartDim) == '\0') {
    ppuVar1 = &PTR_s_restart_003829a0;
  }
  else {
    ppuVar1 = &PTR_s_animateLevelRestart_0038299c;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,*ppuVar1);
  return;
}



// ===== -[GameScene updateHintCurtains] @ 0x23e19 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::updateHintCurtains(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = *(int *)PTR_playHint_00320b54;
  if (*(char *)(*(int *)(param_1 + gameController) + iVar2) == '\0') {
    iVar2 = 1;
    puVar1 = PTR_s_hide__00382970;
  }
  else {
    puVar1 = PTR_s_show_003822fc;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + hintCurtains),puVar1,iVar2);
  return;
}



// ===== -[GameScene reload] @ 0x23e69 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::reload(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  ID IVar3;
  undefined4 uVar4;
  
  _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_cancelAllDispatches_003829a4);
  *(undefined4 *)(param_1 + levelTime) = 0;
  *(undefined4 *)(param_1 + frameNumber) = 0;
  *(undefined1 *)(param_1 + pauseReplay) = 0;
  iVar1 = hintFinger1;
  if (*(ID *)(param_1 + hintFinger1) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_release_00382168);
    *(undefined4 *)(param_1 + iVar1) = 0;
  }
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = _objc_msgSend(IVar2,PTR_s_isPicker_003825ec);
  if (IVar3 == 1) {
    IVar2 = _objc_msgSend(IVar2,PTR_s_getMapName_003827b0);
    IVar3 = *(ID *)(param_1 + tempLoader);
    IVar2 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf_____,&cf___,IVar2);
    _objc_msgSend(IVar3,PTR_s_loadAuth_User_Pass__003829a8,IVar2,&cf___,&cf___);
    return;
  }
  IVar3 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  uVar4 = *(undefined4 *)(param_1 + tempLoader);
  IVar2 = MapPickerController::getLevelNameForPack_Level_
                    ((ID)PTR_MapPickerController_00387ffc,PTR_s_getLevelNameForPack_Level__003829ac,
                     IVar3,IVar2);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar4,PTR_s_loadFromBundle__003829b0,IVar2);
  return;
}



// ===== -[GameScene loadNextMap] @ 0x23ff1 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::loadNextMap(ID param_1,SEL param_2)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *op;
  char cVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  ID IVar9;
  undefined4 uVar10;
  int iVar11;
  ID local_24;
  
  _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_cancelAllDispatches_003829a4);
  *(undefined4 *)(param_1 + initialCameraToStarDistance) = 0xbf800000;
  *(undefined1 *)(param_1 + animateRestartDim) = 0;
  *(undefined4 *)(param_1 + levelTime) = 0;
  *(undefined4 *)(param_1 + frameNumber) = 0;
  puVar4 = PTR_s_sharedRootController_003823dc;
  IVar6 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar7 = _objc_msgSend(IVar6,PTR_s_isPicker_003825ec);
  if (IVar7 == 1) {
    local_24 = _objc_msgSend(IVar6,PTR_s_getMapName_003827b0);
    IVar6 = _objc_msgSend(IVar6,PTR_s_getMapsList_003829b4);
    puVar3 = PTR_s_count_00382254;
    IVar7 = _objc_msgSend(IVar6,PTR_s_count_00382254);
    op = PTR_s_objectAtIndex__00382410;
    puVar2 = PTR_s_isEqualToString__00382170;
    if (0 < (int)IVar7) {
      iVar11 = 1;
      do {
        IVar7 = _objc_msgSend(IVar6,op,iVar11 + -1);
        IVar7 = _objc_msgSend(IVar7,puVar2,local_24);
        if (((IVar7 & 0xff) != 0) && (IVar7 = _objc_msgSend(IVar6,puVar3), iVar11 + -1 != IVar7 - 1)
           ) {
          local_24 = _objc_msgSend(IVar6,op,iVar11);
          IVar6 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
          _objc_msgSend(IVar6,PTR_s_setMapName__003829b8,local_24);
          break;
        }
        IVar7 = _objc_msgSend(IVar6,puVar3);
        bVar1 = iVar11 < (int)IVar7;
        iVar11 = iVar11 + 1;
      } while (bVar1);
    }
    IVar7 = *(ID *)(param_1 + tempLoader);
    IVar6 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf_____,&cf___,local_24);
    _objc_msgSend(IVar7,PTR_s_loadAuth_User_Pass__003829a8,IVar6,&cf___,&cf___);
  }
  else {
    IVar7 = _objc_msgSend(IVar6,PTR_s_getPack_003824ac);
    IVar8 = _objc_msgSend(IVar6,PTR_s_getLevel_003824b0);
    cVar5 = CTRPreferences::isTrialPack_
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_isTrialPack__003826f8,IVar7);
    puVar3 = PTR_s_integerValue_00382700;
    puVar2 = PTR_s_trialLevelsForPack__003826fc;
    puVar4 = PTR_s_objectAtIndex__00382410;
    if (cVar5 == '\0') {
      if (0x17 < (int)IVar8) {
        FUN_0006462c(&cf_Assert,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m"
                     ,0x23e,"-[GameScene loadNextMap]");
        return;
      }
      _objc_msgSend(IVar6,PTR_s_setLevel__003829bc,IVar8 + 1);
      IVar7 = MapPickerController::getLevelNameForPack_Level_
                        ((ID)PTR_MapPickerController_00387ffc,
                         PTR_s_getLevelNameForPack_Level__003829ac,IVar7,IVar8 + 1);
      _objc_msgSend(IVar6,PTR_s_setMapName__003829b8,IVar7);
      uVar10 = *(undefined4 *)(param_1 + tempLoader);
LAB_000242e0:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar10,PTR_s_loadFromBundle__003829b0,IVar7);
      return;
    }
    iVar11 = 0;
    do {
      IVar9 = CTRPreferences::trialLevelsForPack_((ID)PTR_CTRPreferences_00387f18,puVar2,IVar7);
      IVar9 = _objc_msgSend(IVar9,puVar4,iVar11);
      IVar9 = _objc_msgSend(IVar9,puVar3);
      iVar11 = iVar11 + 1;
      if (IVar9 == IVar8) {
        IVar8 = CTRPreferences::trialLevelsForPack_
                          ((ID)PTR_CTRPreferences_00387f18,puVar2,*(int *)(param_1 + pack));
        IVar8 = _objc_msgSend(IVar8,puVar4,iVar11);
        IVar8 = _objc_msgSend(IVar8,puVar3);
        _objc_msgSend(IVar6,PTR_s_setLevel__003829bc,IVar8);
        IVar7 = MapPickerController::getLevelNameForPack_Level_
                          ((ID)PTR_MapPickerController_00387ffc,
                           PTR_s_getLevelNameForPack_Level__003829ac,IVar7,IVar8);
        _objc_msgSend(IVar6,PTR_s_setMapName__003829b8,IVar7);
        uVar10 = *(undefined4 *)(param_1 + tempLoader);
        goto LAB_000242e0;
      }
    } while (iVar11 < 2);
  }
  return;
}



// ===== -[GameScene restart] @ 0x243bd =====

/* Function Stack Size: 0x8 bytes */

void GameScene::restart(ID param_1,SEL param_2)

{
  hide(param_1,PTR_s_hide_0038241c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_show_003822fc);
  return;
}



// ===== -[GameScene createEarthImageWithOffsetX:Y:] @ 0x243ed =====

/* Function Stack Size: 0x10 bytes */

void GameScene::createEarthImageWithOffsetX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  undefined1 auVar5 [20];
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  ID IVar10;
  ID IVar11;
  undefined4 in_r2;
  undefined4 in_r3;
  undefined4 extraout_s1;
  undefined8 uVar12;
  undefined1 in_stack_ffffffc8 [12];
  
  IVar10 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xd7,0x58);
  puVar6 = PTR_s_alloc_0038215c;
  *(char *)(IVar10 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
  IVar11 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar6);
  puVar7 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar11 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar11,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
  puVar8 = PTR_s_addKeyFrame__00382310;
  auVar5._12_8_ = 0;
  auVar5._0_12_ = in_stack_ffffffc8;
  KVar1.field2_0x8 = SUB204(auVar5 << 0x40,0);
  KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar5 << 0x40,4);
  KVar1.field0_0x0 = 0.0;
  KVar1.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar11,PTR_s_addKeyFrame__00382310,KVar1);
  KVar2.field3_0xc._4_12_ = in_stack_ffffffc8;
  KVar2._8_8_ = 0x4334000000000003;
  KVar2.field0_0x0 = 0.3;
  KVar2.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar11,puVar8,KVar2);
  puVar9 = PTR_s_addTimeline_withID__0038292c;
  BaseElement::addTimeline_withID_(IVar10,PTR_s_addTimeline_withID__0038292c,IVar11,1);
  IVar11 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar6);
  IVar11 = Timeline::initWithMaxKeyFramesOnTrack_(IVar11,puVar7,2);
  KVar3.field3_0xc._4_12_ = in_stack_ffffffc8;
  KVar3._8_8_ = 0x4334000000000000;
  KVar3.field0_0x0 = 0.0;
  KVar3.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar11,puVar8,KVar3);
  KVar4.field3_0xc._4_12_ = in_stack_ffffffc8;
  KVar4._8_8_ = 3;
  KVar4.field0_0x0 = 0.3;
  KVar4.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar11,puVar8,KVar4);
  BaseElement::addTimeline_withID_(IVar10,puVar9,IVar11,0);
  FUN_000720a0(IVar10,0x11d,3);
  puVar6 = PTR_y_00320968;
  uVar12 = FloatVectorAdd(CONCAT44(extraout_s1,*(undefined4 *)(*(int *)PTR_x_00320964 + IVar10)),
                          CONCAT44(in_r2,in_r2),2);
  *(undefined4 *)(*(int *)PTR_x_00320964 + IVar10) = (int)uVar12;
  uVar12 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar12 >> 0x20),
                                   *(undefined4 *)(*(int *)puVar6 + IVar10)),CONCAT44(in_r3,in_r3),2
                         );
  *(undefined4 *)(*(int *)puVar6 + IVar10) = (int)uVar12;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            ((int)uVar12,*(undefined4 *)(param_1 + earthAnims),PTR_s_addObject__00382160,IVar10);
  return;
}



// ===== -[GameScene shouldSkipTutorialElement:] @ 0x245a9 =====

/* Function Stack Size: 0xc bytes */

bool GameScene::shouldSkipTutorialElement_(ID param_1,SEL param_2,ID param_3)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  char cVar4;
  ID IVar5;
  cfstringStruct *self;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  bool bVar10;
  
  IVar5 = Application::sharedAppSettings
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedAppSettings_003821a4);
  self = (cfstringStruct *)_objc_msgSend(IVar5,PTR_s_getString__00382334,8);
  IVar5 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c),
                        PTR_s_objectForKey__00382178,&cf_locale);
  IVar6 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar7 = _objc_msgSend(IVar6,PTR_s_getPack_003824ac);
  IVar6 = _objc_msgSend(IVar6,PTR_s_getLevel_003824b0);
  puVar2 = PTR_s_isTrialPack__003826f8;
  cVar4 = CTRPreferences::isTrialPack_
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isTrialPack__003826f8,IVar7);
  if (cVar4 == '\0') {
    bVar10 = false;
  }
  else {
    IVar8 = CTRPreferences::trialLevelsForPack_
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_trialLevelsForPack__003826fc,IVar7);
    bVar10 = false;
    IVar8 = _objc_msgSend(IVar8,PTR_s_objectAtIndex__00382410,0);
    IVar8 = _objc_msgSend(IVar8,PTR_s_integerValue_00382700);
    puVar3 = PTR_CTRPreferences_00387f18;
    if (IVar8 == IVar6) {
      iVar9 = CTRPreferences::getSeasonForPack_
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSeasonForPack__00382358,IVar7);
      cVar4 = CTRPreferences::isUnlockedSeason_((ID)puVar3,PTR_s_isUnlockedSeason__003828d8,iVar9);
      bVar10 = cVar4 != '\0';
    }
  }
  cVar4 = CTRPreferences::isTrialPack_((ID)PTR_CTRPreferences_00387f18,puVar2,IVar7);
  puVar2 = PTR_s_trialLevelsForPack__003826fc;
  if (cVar4 == '\0') {
    IVar8 = CTRPreferences::trialLevelsForPack_
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_trialLevelsForPack__003826fc,IVar7);
    puVar3 = PTR_s_objectAtIndex__00382410;
    bVar1 = false;
    IVar8 = _objc_msgSend(IVar8,PTR_s_objectAtIndex__00382410,0);
    op = PTR_s_integerValue_00382700;
    IVar8 = _objc_msgSend(IVar8,PTR_s_integerValue_00382700);
    if (IVar8 != 0) {
      IVar7 = CTRPreferences::trialLevelsForPack_((ID)PTR_CTRPreferences_00387f18,puVar2,IVar7);
      IVar7 = _objc_msgSend(IVar7,puVar3,0);
      IVar7 = _objc_msgSend(IVar7,op);
      if (IVar7 == IVar6) {
        bVar1 = true;
      }
    }
  }
  else {
    bVar1 = false;
  }
  puVar2 = PTR_s_isEqualToString__00382170;
  if (!bVar10 && !bVar1) {
    IVar6 = _objc_msgSend((ID)self,PTR_s_isEqualToString__00382170,&cf_en);
    if ((((((IVar6 & 0xff) == 0) &&
          (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_ru), (IVar6 & 0xff) == 0)) &&
         (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_de), (IVar6 & 0xff) == 0)) &&
        ((((IVar6 = _objc_msgSend((ID)self,puVar2,&cf_fr), (IVar6 & 0xff) == 0 &&
           (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_br), (IVar6 & 0xff) == 0)) &&
          ((IVar6 = _objc_msgSend((ID)self,puVar2,&cf_ja), (IVar6 & 0xff) == 0 &&
           ((IVar6 = _objc_msgSend((ID)self,puVar2,&cf_ko), (IVar6 & 0xff) == 0 &&
            (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_zh), (IVar6 & 0xff) == 0)))))) &&
         (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_es), (IVar6 & 0xff) == 0)))) &&
       (((IVar6 = _objc_msgSend((ID)self,puVar2,&cf_it), (IVar6 & 0xff) == 0 &&
         (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_nl), (IVar6 & 0xff) == 0)) &&
        (IVar6 = _objc_msgSend((ID)self,puVar2,&cf_tr), (IVar6 & 0xff) == 0)))) {
      self = &cf_en;
    }
    IVar5 = _objc_msgSend(IVar5,puVar2,self);
    if ((IVar5 & 0xff) != 0) {
      return 0;
    }
  }
  return 1;
}



// ===== -[GameScene showGreeting] @ 0x248ed =====

/* Function Stack Size: 0x8 bytes */

void GameScene::showGreeting(ID param_1,SEL param_2)

{
  if (*(char *)(param_1 + sleep) == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (*(undefined4 *)(param_1 + target),PTR_s_playTimeline__00382318,10);
    return;
  }
  return;
}



// ===== -[GameScene showBoundsAnimation] @ 0x24921 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::showBoundsAnimation(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  undefined1 auVar6 [20];
  undefined *puVar7;
  undefined *puVar8;
  undefined *op;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  ID IVar14;
  ID IVar15;
  ID IVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  int iVar21;
  int iVar22;
  undefined4 *puVar23;
  undefined4 *puVar24;
  int iVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined8 uVar30;
  undefined8 extraout_d0;
  float fVar31;
  undefined8 uVar32;
  undefined8 extraout_d1;
  undefined8 unaff_d8;
  undefined8 uVar33;
  undefined8 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  int local_64;
  undefined8 local_5c;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  
  IVar14 = _objc_msgSend((ID)PTR_BaseElement_00387eec,PTR_s_create_00382148);
  BaseElement::setName_(IVar14,PTR_s_setName__00382298,0x32ecb8);
  puVar8 = PTR_height_0032094c;
  puVar7 = PTR_DAT_00320924;
  *(undefined4 *)(*(int *)PTR_width_00320960 + IVar14) = *(undefined4 *)PTR_DAT_00320928;
  op = PTR_s_addChild__00382194;
  uVar29 = *(undefined4 *)puVar7;
  *(undefined4 *)(IVar14 + *(int *)puVar8) = uVar29;
  _objc_msgSend(*(ID *)(param_1 + decalsLayer),op,uVar29,IVar14);
  puVar13 = PTR_s_createWithWidth_Height__003829c0;
  puVar12 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
  puVar11 = PTR_s_setTimelineLoopType__00382574;
  puVar10 = PTR_s_playTimeline__00382318;
  puVar9 = PTR_s_addTimeline__00382314;
  puVar8 = PTR_s_addKeyFrame__00382310;
  puVar7 = PTR_DAT_00320aac;
  uVar30 = 0x3f8000003f800000;
  puVar23 = (undefined4 *)(mapHeight + param_1);
  uVar33 = *(undefined8 *)PTR_DAT_00320990;
  uVar34 = *(undefined8 *)(PTR_DAT_00320990 + 8);
  uVar29 = *(undefined4 *)PTR_DAT_00320990;
  puVar24 = (undefined4 *)(mapWidth + param_1);
  iVar25 = 4;
  if (*PTR_DAT_00320944 != '\0' || *PTR_DAT_00320914 != '\0') {
    iVar25 = 6;
  }
  uVar17 = *(undefined4 *)(PTR_DAT_00320990 + 4);
  uVar32 = FixedToFP(CONCAT44(iVar25,iVar25),0,0,0,0x20);
  uVar18 = *(undefined4 *)(PTR_DAT_00320990 + 8);
  uVar19 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
  fVar31 = (float)uVar32;
  uVar26 = *(undefined4 *)PTR_DAT_0032098c;
  uVar27 = *(undefined4 *)(PTR_DAT_0032098c + 4);
  uVar28 = *(undefined4 *)(PTR_DAT_0032098c + 8);
  uVar20 = *(undefined4 *)(PTR_DAT_0032098c + 0xc);
  iVar21 = *(int *)PTR_color_003209b4;
  iVar22 = *(int *)PTR_blendingMode_003209b0;
  local_64 = 0;
  do {
    uVar30 = FPToFixed(CONCAT44((int)((ulonglong)uVar30 >> 0x20),*puVar24),0,0,3,0x20);
    uVar32 = FPToFixed(CONCAT44((int)((ulonglong)uVar32 >> 0x20),*puVar23),0,0,3,0x20);
    IVar15 = BoundsAnimations::createWithWidth_Height_
                       ((ID)PTR_BoundsAnimations_00388000,puVar13,(int)uVar30,(int)uVar32);
    *(undefined4 *)(IVar15 + iVar22) = 2;
    *(undefined8 *)(iVar21 + IVar15) = uVar33;
    ((undefined8 *)(iVar21 + IVar15))[1] = uVar34;
    IVar16 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar12,2);
    KVar1.field3_0xc.field0.field0_0x0 = (float)uVar26;
    KVar1.field2_0x8 = 1;
    KVar1.field3_0xc.field0.field1_0x4 = (float)uVar27;
    KVar1.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar28;
    KVar1.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar20;
    KVar1.field0_0x0 = 0.0;
    KVar1.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar16,puVar8,KVar1);
    auVar6._4_4_ = uVar17;
    auVar6._0_4_ = uVar29;
    auVar6._8_4_ = uVar18;
    auVar6._12_4_ = uVar19;
    auVar6._16_4_ = 0;
    KVar2.field2_0x8 = SUB204(auVar6 << 0x20,0);
    KVar2.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar6 << 0x20,4);
    KVar2.field0_0x0 = 1.0;
    KVar2.field1_0x4 = 4;
    uVar35 = uVar18;
    uVar36 = uVar19;
    Timeline::addKeyFrame_(IVar16,puVar8,KVar2);
    KVar3.field3_0xc.field0.field1_0x4 = 1.1;
    KVar3._8_8_ = 0x3f8ccccd00000001;
    KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar35;
    KVar3.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar36;
    KVar3.field0_0x0 = 0.0;
    KVar3.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar16,puVar8,KVar3);
    KVar4.field3_0xc.field0.field1_0x4 = 0.89;
    KVar4._8_8_ = 0x3f63d70a00000000;
    KVar4.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar35;
    KVar4.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar36;
    KVar4.field0_0x0 = 1.0;
    KVar4.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar16,puVar8,KVar4);
    Timeline::setTimelineLoopType_(IVar16,puVar11,1);
    BaseElement::addTimeline_(IVar15,puVar9,IVar16);
    uVar30 = FixedToFP(CONCAT44(local_64,local_64),0,0,0,0x20);
    uVar30 = FloatVectorMult(uVar30,CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),1.0 / fVar31),2,0x20
                            );
    IVar16 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar12,2);
    FUN_00086f30(&local_5c,IVar15,*(undefined4 *)puVar7,0,0,(int)uVar30);
    KVar5.field3_0xc.field0.field0_0x0 = (float)uStack_50;
    KVar5.field2_0x8 = local_54;
    KVar5.field3_0xc.field0.field1_0x4 = (float)uStack_4c;
    KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uStack_48;
    KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)local_44;
    KVar5.field0_0x0 = (float)(undefined4)local_5c;
    KVar5.field1_0x4 = local_5c._4_4_;
    Timeline::addKeyFrame_(IVar16,puVar8,KVar5);
    BaseElement::addTimeline_(IVar15,puVar9,IVar16);
    BaseElement::playTimeline_(IVar15,puVar10,1);
    BaseElement::addChild_(IVar14,op,IVar15);
    local_64 = local_64 + 1;
    uVar30 = extraout_d0;
    uVar32 = extraout_d1;
  } while (local_64 < iVar25);
  return;
}



// ===== -[GameScene hideBoundsAnimation] @ 0x24c81 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::hideBoundsAnimation(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = decalsLayer;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + decalsLayer),PTR_s_getChildWithName__00382258,&cf_bounds);
  if (IVar2 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar1),PTR_s_removeChild__00382294);
  return;
}



// ===== -[GameScene showAntimagnetAnimation] @ 0x24ccd =====

/* Function Stack Size: 0x8 bytes */

void GameScene::showAntimagnetAnimation(ID param_1,SEL param_2)

{
  return;
}



// ===== -[GameScene hideAntimagnetAnimation] @ 0x24cd1 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::hideAntimagnetAnimation(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + antimagnetFlash),PTR_s_setIsActive__003829c4,0);
  return;
}



// ===== -[GameScene show] @ 0x24cf1 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::show(ID param_1,SEL param_2)

{
  ulonglong uVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  float fVar8;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  double dVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *puVar26;
  undefined *puVar27;
  undefined *puVar28;
  undefined *puVar29;
  undefined *puVar30;
  undefined *puVar31;
  undefined *puVar32;
  undefined *puVar33;
  undefined *puVar34;
  undefined *puVar35;
  undefined *puVar36;
  undefined *puVar37;
  undefined *puVar38;
  undefined *puVar39;
  undefined *puVar40;
  undefined *puVar41;
  undefined *puVar42;
  undefined *puVar43;
  undefined *puVar44;
  undefined *puVar45;
  undefined *puVar46;
  undefined *puVar47;
  undefined *puVar48;
  undefined *puVar49;
  undefined *puVar50;
  undefined *puVar51;
  undefined *puVar52;
  undefined *puVar53;
  undefined *puVar54;
  undefined *puVar55;
  undefined *puVar56;
  undefined *puVar57;
  undefined *puVar58;
  undefined *puVar59;
  undefined *puVar60;
  undefined *puVar61;
  undefined *puVar62;
  undefined *puVar63;
  undefined *puVar64;
  undefined *puVar65;
  undefined *puVar66;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *op_06;
  undefined *op_07;
  undefined *op_08;
  undefined *op_09;
  undefined *op_10;
  undefined *op_11;
  undefined *op_12;
  undefined *op_13;
  undefined *op_14;
  undefined *op_15;
  undefined *op_16;
  undefined *op_17;
  undefined *puVar67;
  undefined *op_18;
  undefined *op_19;
  undefined *puVar68;
  undefined *op_20;
  undefined *op_21;
  undefined *op_22;
  undefined *op_23;
  undefined *op_24;
  undefined *op_25;
  undefined *op_26;
  undefined *op_27;
  undefined *op_28;
  undefined *op_29;
  undefined *op_30;
  undefined *op_31;
  undefined *op_32;
  undefined *op_33;
  undefined *op_34;
  undefined *op_35;
  undefined *op_36;
  undefined *op_37;
  undefined *op_38;
  undefined *op_39;
  undefined *op_40;
  undefined *op_41;
  undefined *op_42;
  undefined *op_43;
  undefined *op_44;
  undefined *op_45;
  undefined *op_46;
  undefined *op_47;
  undefined *op_48;
  undefined *op_49;
  undefined *op_50;
  undefined *op_51;
  undefined *op_52;
  undefined *op_53;
  undefined *op_54;
  undefined *op_55;
  undefined *op_56;
  undefined *op_57;
  undefined *op_58;
  undefined *op_59;
  undefined *op_60;
  undefined *op_61;
  undefined *op_62;
  undefined *op_63;
  undefined *op_64;
  undefined *op_65;
  undefined *op_66;
  undefined *puVar69;
  undefined *op_67;
  undefined *op_68;
  undefined *op_69;
  undefined *op_70;
  undefined *op_71;
  undefined *op_72;
  undefined *op_73;
  int iVar70;
  int iVar71;
  int iVar72;
  int iVar73;
  int iVar74;
  int iVar75;
  int iVar76;
  int iVar77;
  int iVar78;
  int iVar79;
  int iVar80;
  int iVar81;
  int iVar82;
  int iVar83;
  int iVar84;
  int iVar85;
  int iVar86;
  int iVar87;
  int iVar88;
  int iVar89;
  int iVar90;
  int iVar91;
  int iVar92;
  int iVar93;
  int iVar94;
  int iVar95;
  int iVar96;
  int iVar97;
  ID IVar98;
  undefined4 *puVar99;
  ID IVar100;
  ID IVar101;
  ID IVar102;
  undefined8 *puVar103;
  int iVar104;
  int iVar105;
  undefined4 uVar106;
  float *pfVar107;
  float *pfVar108;
  float *pfVar109;
  int iVar110;
  int iVar111;
  int iVar112;
  undefined4 uVar113;
  int iVar114;
  ID IVar115;
  float fVar116;
  int iVar117;
  int iVar118;
  int iVar119;
  int iVar120;
  int iVar121;
  int iVar122;
  int iVar123;
  int iVar124;
  int iVar125;
  int iVar126;
  int iVar127;
  u_int32_t uVar128;
  undefined4 *puVar129;
  ID IVar130;
  ID IVar131;
  ID IVar132;
  ID IVar133;
  ID IVar134;
  ID IVar135;
  ID IVar136;
  ID IVar137;
  ID IVar138;
  ID IVar139;
  int iVar140;
  double *pdVar141;
  int iVar142;
  undefined1 *puVar143;
  ID IVar144;
  ID IVar145;
  undefined1 extraout_r1;
  undefined1 uVar146;
  ushort uVar147;
  undefined4 uVar148;
  int iVar149;
  int iVar150;
  undefined4 uVar151;
  undefined4 uVar152;
  int iVar153;
  int iVar154;
  ID IVar155;
  undefined4 uVar156;
  SEL pcVar157;
  uint uVar158;
  undefined4 *puVar159;
  int iVar160;
  ID IVar161;
  undefined4 uVar162;
  ID IVar163;
  int iVar164;
  uint uVar165;
  undefined4 uVar166;
  undefined4 uVar167;
  int iVar168;
  undefined4 uVar169;
  undefined4 uVar170;
  int iVar171;
  undefined4 *puVar172;
  int iVar173;
  undefined4 uVar174;
  int iVar175;
  undefined4 uVar176;
  int iVar177;
  int iVar178;
  ID IVar179;
  int iVar180;
  uint uVar181;
  int iVar182;
  int *piVar183;
  int iVar184;
  int iVar185;
  ID IVar186;
  bool bVar187;
  uint in_fpscr;
  uint uVar188;
  undefined4 extraout_s1;
  undefined8 uVar189;
  undefined4 extraout_s1_00;
  undefined8 uVar190;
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
  undefined8 uVar191;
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
  float fVar192;
  undefined4 uVar193;
  undefined8 uVar194;
  undefined8 unaff_d9;
  int iVar196;
  undefined1 auVar195 [16];
  undefined8 uVar197;
  undefined8 uVar198;
  double dVar199;
  undefined8 uVar200;
  ulonglong uVar201;
  undefined1 auVar203 [16];
  undefined8 uVar202;
  undefined1 auVar204 [16];
  double dVar205;
  double dVar206;
  undefined1 auVar207 [16];
  undefined1 auVar208 [16];
  undefined1 auVar209 [16];
  undefined1 auVar210 [16];
  undefined1 auVar211 [16];
  undefined8 uVar212;
  undefined8 uVar213;
  undefined1 auVar214 [16];
  undefined1 auVar215 [16];
  undefined4 uVar216;
  uint local_66c;
  uint local_624;
  undefined4 local_5cc;
  uint local_4f0;
  uint local_4d8;
  int *local_4c8;
  uint local_4c4;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  int iStack_4b0;
  int *local_4ac;
  undefined4 uStack_4a8;
  undefined4 local_4a4;
  int iStack_4a0;
  int *piStack_49c;
  undefined4 uStack_498;
  undefined4 local_494;
  int iStack_490;
  int *local_48c;
  undefined4 uStack_488;
  undefined4 local_484;
  int iStack_480;
  int *piStack_47c;
  undefined4 uStack_478;
  undefined4 local_474;
  int iStack_470;
  int *local_46c;
  undefined4 uStack_468;
  undefined4 local_464;
  int iStack_460;
  int *piStack_45c;
  undefined4 uStack_458;
  undefined4 local_454;
  int iStack_450;
  int *local_44c;
  undefined4 uStack_448;
  undefined4 local_444;
  int iStack_440;
  int *piStack_43c;
  undefined4 uStack_438;
  undefined4 local_434;
  int iStack_430;
  int *local_42c;
  undefined4 uStack_428;
  undefined4 local_424;
  int iStack_420;
  int *piStack_41c;
  undefined4 uStack_418;
  undefined4 local_414;
  int iStack_410;
  int *local_40c;
  undefined4 uStack_408;
  undefined4 local_404;
  int iStack_400;
  int *piStack_3fc;
  undefined4 uStack_3f8;
  undefined8 local_3f4;
  undefined8 local_3ec;
  undefined8 local_3e4;
  undefined8 uStack_3dc;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined8 local_3bc;
  undefined8 local_3b4;
  undefined8 local_3ac;
  undefined8 uStack_3a4;
  undefined8 local_39c;
  undefined8 local_394;
  undefined8 local_38c;
  undefined8 uStack_384;
  undefined8 local_37c;
  undefined8 local_374;
  undefined8 local_36c;
  undefined8 uStack_364;
  undefined4 local_35c;
  int iStack_358;
  int *local_354;
  undefined4 uStack_350;
  undefined4 local_34c;
  int iStack_348;
  int *piStack_344;
  undefined4 uStack_340;
  undefined4 local_33c [2];
  float local_334 [2];
  float local_32c [2];
  undefined1 auStack_324 [64];
  undefined1 auStack_2e4 [64];
  undefined1 auStack_2a4 [64];
  undefined1 auStack_264 [64];
  undefined1 auStack_224 [64];
  undefined1 auStack_1e4 [64];
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [64];
  int local_64;
  
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  *(undefined1 *)(param_1 + powerUpCandyMagnetActivate) = 0;
  puVar63 = PTR_s_create_00382148;
  IVar98 = _objc_msgSend((ID)PTR_CandyMagnetEffect_00388004,PTR_s_create_00382148);
  iVar196 = magnetEffect;
  uVar176 = *(undefined4 *)PTR_DAT_00320980;
  uVar148 = *(undefined4 *)PTR_DAT_003209a8;
  iVar168 = *(int *)PTR_anchor_00320948;
  bVar5 = (byte)uVar148 | (byte)uVar176;
  *(ID *)(param_1 + magnetEffect) = IVar98;
  *(byte *)(IVar98 + iVar168) = bVar5;
  _objc_msgSend(*(ID *)(param_1 + iVar196),PTR_s_activate__003829c8,0);
  puVar65 = PTR_s_retain_00382158;
  _objc_msgSend(*(ID *)(param_1 + iVar196),PTR_s_retain_00382158);
  puVar16 = PTR_s_stopSound__00382794;
  _objc_msgSend((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopSound__00382794,0x69);
  iVar184 = isCandyInLantern;
  *(undefined1 *)(param_1 + isCandyInLantern) = 0;
  *(undefined1 *)(param_1 + sleep) = 0;
  *(undefined1 *)(param_1 + superpowerUsed) = 0;
  iVar196 = aniPool;
  puVar21 = PTR_s_removeAllChilds_003829cc;
  _objc_msgSend(*(ID *)(param_1 + aniPool),PTR_s_removeAllChilds_003829cc);
  iVar160 = staticAniPool;
  _objc_msgSend(*(ID *)(param_1 + staticAniPool),puVar21);
  *(undefined4 *)(param_1 + drawingPoppedUp) = 0;
  iVar142 = gravityButton;
  *(undefined4 *)(param_1 + gravityButton) = 0;
  *(undefined4 *)(param_1 + gravityTouchDown) = 0xffffffff;
  iVar185 = twoParts;
  *(undefined4 *)(param_1 + twoParts) = 2;
  *(undefined4 *)(param_1 + partsDist) = 0;
  *(undefined1 *)(param_1 + gravityNormal) = 1;
  puVar60 = PTR_DAT_00320cdc;
  *(undefined4 *)PTR_DAT_00320cdc = 0;
  *(undefined4 *)(puVar60 + 4) = 0x44440000;
  iVar70 = wind;
  *(undefined4 *)(param_1 + wind) = 0;
  puVar99 = (undefined4 *)(iVar70 + param_1);
  puVar99[1] = 0;
  *(undefined4 *)(param_1 + currentTimeToPlaySleepSound) = 0;
  _objc_msgSend((ID)PTR_CTRSoundMgr_00387f70,puVar16,0x3f);
  puVar68 = PTR_s_sharedRootController_003823dc;
  IVar98 = _objc_msgSend((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar100 = _objc_msgSend(IVar98,PTR_s_getMap_003829d0);
  puVar66 = PTR_s_alloc_0038215c;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
  puVar64 = PTR_s_init_00382150;
  IVar101 = _objc_msgSend(IVar101,PTR_s_init_00382150);
  iVar70 = bungees;
  *(ID *)(param_1 + bungees) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  *(ID *)(param_1 + razors) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar71 = spikes;
  *(ID *)(param_1 + spikes) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar72 = stars;
  *(ID *)(param_1 + stars) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar73 = bubbles;
  *(ID *)(param_1 + bubbles) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar74 = pumps;
  *(ID *)(param_1 + pumps) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar75 = rockets;
  *(ID *)(param_1 + rockets) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar76 = socks;
  *(ID *)(param_1 + socks) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar77 = tutorialImages;
  *(ID *)(param_1 + tutorialImages) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar78 = tutorialImages2;
  *(ID *)(param_1 + tutorialImages2) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar79 = tutorials;
  *(ID *)(param_1 + tutorials) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar80 = drawings;
  *(ID *)(param_1 + drawings) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar81 = bouncers;
  *(ID *)(param_1 + bouncers) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar82 = loads;
  *(ID *)(param_1 + loads) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar83 = rotatedCircles;
  *(ID *)(param_1 + rotatedCircles) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar84 = ghosts;
  *(ID *)(param_1 + ghosts) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar85 = transporters;
  *(ID *)(param_1 + transporters) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar86 = hiddenElements;
  *(ID *)(param_1 + hiddenElements) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar87 = tubes;
  *(ID *)(param_1 + tubes) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar88 = lightBulbs;
  *(ID *)(param_1 + lightBulbs) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR_BoxGapContainer_00388008,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  iVar89 = boxGaps;
  *(ID *)(param_1 + boxGaps) = IVar101;
  IVar101 = _objc_msgSend((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,puVar66);
  IVar101 = _objc_msgSend(IVar101,PTR_s_initWithObjectsAndKeys__003829d4,
                          *(undefined4 *)(param_1 + iVar72),&cf_Stars,
                          *(undefined4 *)(param_1 + iVar73),&cf_Bubbles,
                          *(undefined4 *)(param_1 + iVar81),&cf_Bouncers,
                          *(undefined4 *)(param_1 + iVar70),&cf_Bungees,
                          *(undefined4 *)(param_1 + iVar74),&cf_Pumps,
                          *(undefined4 *)(param_1 + iVar76),&cf_Socks,
                          *(undefined4 *)(param_1 + iVar87),&cf_StaeamTubes,
                          *(undefined4 *)(param_1 + iVar88),&cf_LightBulbs,0);
  iVar90 = transporterObjects;
  *(ID *)(param_1 + transporterObjects) = IVar101;
  iVar91 = pollenDrawer;
  *(undefined4 *)(param_1 + pollenDrawer) = 0;
  IVar101 = _objc_msgSend((ID)PTR_ConstraintedPoint_0038800c,puVar66);
  IVar101 = _objc_msgSend(IVar101,puVar64);
  puVar18 = PTR_s_setWeight__003829d8;
  _objc_msgSend(IVar101,PTR_s_setWeight__003829d8,0x3f800000);
  puVar67 = PTR_s_createWithResID_Quad__00382348;
  IVar102 = _objc_msgSend((ID)PTR_BindableGameObject_00388010,PTR_s_createWithResID_Quad__00382348,
                          0xdb,0);
  iVar92 = candy;
  *(ID *)(param_1 + candy) = IVar102;
  op_26 = PTR_s_doRestoreCutTransparency_0038262c;
  _objc_msgSend(IVar102,PTR_s_doRestoreCutTransparency_0038262c);
  _objc_msgSend(*(ID *)(param_1 + iVar92),puVar65);
  puVar29 = PTR_matPoint_00320ad8;
  auVar195._8_8_ = SUB168((undefined1  [16])0x0,8);
  auVar195._0_8_ = 0x1f0000001f;
  auVar195 = FloatVectorNeg(*(undefined1 (*) [16])(auVar195 << 0x40 | auVar195),1,4);
  *(ID *)(*(int *)(param_1 + iVar92) + *(int *)PTR_matPoint_00320ad8) = IVar101;
  puVar21 = PTR_DAT_00320938;
  uVar146 = *PTR_DAT_00320938;
  *(undefined1 *)(*(int *)(param_1 + iVar92) + iVar168) = uVar146;
  puVar19 = PTR_bb_00320b60;
  puVar16 = PTR_DAT_00320914;
  uVar191 = DAT_00026228;
  uVar194 = DAT_00026220;
  puVar103 = (undefined8 *)(*(int *)PTR_bb_00320b60 + *(int *)(param_1 + iVar92));
  auVar204._8_8_ = DAT_00026238;
  auVar204._0_8_ = DAT_00026230;
  uVar147 = (ushort)(byte)*PTR_DAT_00320914;
  if (*PTR_DAT_00320914 != 0) {
    uVar147 = 1;
  }
  auVar207 = VectorCopyLong(CONCAT44(CONCAT22(uVar147,uVar147),CONCAT22(uVar147,uVar147)),2,1);
  auVar207 = VectorShiftLeft(auVar207,0x1f,0x20,0);
  auVar208 = VectorShiftLeft(auVar207,auVar195,4,0);
  auVar207._8_8_ = DAT_00026228;
  auVar207._0_8_ = DAT_00026220;
  auVar208 = VectorBitwiseSelect(auVar208,auVar204,auVar207);
  *puVar103 = auVar208._0_8_;
  puVar103[1] = auVar208._8_8_;
  iVar149 = *(int *)PTR_passTransformationsToChilds_003209bc;
  *(undefined1 *)(*(int *)(param_1 + iVar92) + iVar149) = 0;
  iVar104 = *(int *)PTR_scaleY_0032095c;
  *(undefined4 *)(*(int *)(param_1 + iVar92) + iVar104) = 0x3f35c28f;
  iVar105 = *(int *)PTR_scaleX_00320958;
  *(undefined4 *)(*(int *)(param_1 + iVar92) + iVar105) = 0x3f35c28f;
  puVar28 = PTR_candyNumber_00320acc;
  *(undefined4 *)(*(int *)(param_1 + iVar92) + *(int *)PTR_candyNumber_00320acc) = 0;
  IVar101 = _objc_msgSend((ID)PTR_GameObject_00388014,puVar67,0xdb,1);
  iVar93 = candyMain;
  *(ID *)(param_1 + candyMain) = IVar101;
  _objc_msgSend(IVar101,op_26);
  iVar150 = *(int *)PTR_parentAnchor_00320954;
  *(undefined1 *)(*(int *)(param_1 + iVar93) + iVar150) = uVar146;
  *(undefined1 *)(*(int *)(param_1 + iVar93) + iVar168) = uVar146;
  op_05 = PTR_s_addChild__00382194;
  _objc_msgSend(*(ID *)(param_1 + iVar92),PTR_s_addChild__00382194,*(undefined4 *)(param_1 + iVar93)
               );
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar104) = 0x3f35c28f;
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar105) = 0x3f35c28f;
  IVar101 = _objc_msgSend((ID)PTR_GameObject_00388014,puVar67,0xdb,2);
  iVar93 = candyTop;
  *(ID *)(param_1 + candyTop) = IVar101;
  _objc_msgSend(IVar101,op_26);
  *(undefined1 *)(*(int *)(param_1 + iVar93) + iVar150) = uVar146;
  *(undefined1 *)(*(int *)(param_1 + iVar93) + iVar168) = uVar146;
  _objc_msgSend(*(ID *)(param_1 + iVar92),op_05,*(undefined4 *)(param_1 + iVar93));
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar104) = 0x3f35c28f;
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar105) = 0x3f35c28f;
  op_09 = PTR_s_createWithResID__0038229c;
  IVar101 = _objc_msgSend((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xe0);
  iVar93 = candyBlink;
  *(ID *)(param_1 + candyBlink) = IVar101;
  _objc_msgSend(IVar101,op_26);
  op_33 = PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc;
  _objc_msgSend(*(ID *)(param_1 + iVar93),PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc,0,
                0x3d8f5c29,0,5,0xe);
  op_34 = PTR_s_addAnimationWithID_Delay_Loop_Co_003829e0;
  _objc_msgSend(*(ID *)(param_1 + iVar93),PTR_s_addAnimationWithID_Delay_Loop_Co_003829e0,1,
                0x3e99999a,0,2,0xf,0xf);
  op_08 = PTR_s_getTimeline__00382284;
  IVar102 = _objc_msgSend(*(ID *)(param_1 + iVar93),PTR_s_getTimeline__00382284,1);
  op_13 = PTR_s_addKeyFrame__00382310;
  uVar151 = *(undefined4 *)PTR_DAT_0032098c;
  uVar162 = *(undefined4 *)(PTR_DAT_0032098c + 4);
  uVar13 = *(undefined8 *)PTR_DAT_0032098c;
  uVar11 = *(undefined8 *)PTR_DAT_0032098c;
  uVar169 = *(undefined4 *)(PTR_DAT_0032098c + 8);
  uVar174 = *(undefined4 *)(PTR_DAT_0032098c + 0xc);
  _objc_msgSend(IVar102,PTR_s_addKeyFrame__00382310,0,4,0,uVar151,uVar162,uVar169,uVar174);
  puVar23 = PTR_DAT_00320990;
  uVar106 = *(undefined4 *)PTR_DAT_00320990;
  uVar152 = *(undefined4 *)(PTR_DAT_00320990 + 4);
  uVar14 = *(undefined8 *)PTR_DAT_00320990;
  uVar12 = *(undefined8 *)PTR_DAT_00320990;
  auVar210._0_8_ = *(undefined8 *)PTR_DAT_00320990;
  IVar163 = *(ID *)(PTR_DAT_00320990 + 8);
  uVar170 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
  IVar101 = IVar163;
  uVar167 = uVar170;
  _objc_msgSend(IVar102,op_13,0x3e4ccccd,4,0,uVar106,uVar152,IVar163,uVar170);
  iVar153 = *(int *)PTR_visible_003209d4;
  *(undefined1 *)(*(int *)(param_1 + iVar93) + iVar153) = 0;
  *(byte *)(*(int *)(param_1 + iVar93) + iVar150) = bVar5;
  *(byte *)(*(int *)(param_1 + iVar93) + iVar168) = bVar5;
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar104) = 0x3f35c28f;
  *(undefined4 *)(*(int *)(param_1 + iVar93) + iVar105) = 0x3f35c28f;
  _objc_msgSend(*(ID *)(param_1 + iVar92),op_05,*(undefined4 *)(param_1 + iVar93));
  iVar154 = starsBox;
  puVar17 = PTR_s_getCurrentTimeline_003829e4;
  puVar22 = PTR_DAT_00320944;
  if ((*PTR_DAT_00320944 & *puVar16) == 0) {
    uVar197 = 0x3f8000003f800000;
    if (*PTR_DAT_00320944 != 0 || *puVar16 != 0) {
      uVar197 = 0x3f80000000000000;
    }
  }
  else {
    uVar197 = 0x4080000040800000;
  }
  IVar102 = _objc_msgSend(*(ID *)(param_1 + starsBox),PTR_s_getCurrentTimeline_003829e4);
  puVar20 = PTR_s_stopTimeline_003829e8;
  _objc_msgSend(IVar102,PTR_s_stopTimeline_003829e8);
  if ((*puVar22 & *puVar16) == 0) {
    dVar199 = (double)VectorSignedToFloat(*(undefined4 *)PTR_DAT_00320ab4,
                                          (byte)(in_fpscr >> 0x16) & 3);
    if (*puVar22 != 0 || *puVar16 != 0) {
      dVar199 = dVar199 + dVar199;
    }
  }
  else {
    auVar208._0_8_ = 0x4010000000000000;
    dVar199 = (double)VectorSignedToFloat(*(undefined4 *)PTR_DAT_00320ab4,
                                          (byte)(in_fpscr >> 0x16) & 3);
    dVar199 = dVar199 * 4.0;
  }
  FUN_00071b90(local_32c,0xec,0);
  FUN_00071ad4(local_334,0xec,0);
  FUN_000720a0(*(undefined4 *)(param_1 + iVar154),0xd8,0);
  FUN_00071b90(local_33c,0xdc,0);
  iVar154 = *(int *)(param_1 + iVar154);
  iVar175 = 0;
  iVar164 = *(int *)PTR_width_00320960;
  auVar209._8_8_ = auVar208._8_8_;
  uVar189 = CONCAT44(extraout_s1,(float)(dVar199 + (double)local_32c[0] + (double)local_334[0]));
  uVar212 = FloatVectorSub(CONCAT44(extraout_s3,local_33c[0]),uVar189,2,0x20);
  iVar171 = *(int *)PTR_x_00320964;
  iVar180 = param_1 + hudStar;
  uVar200 = FloatVectorMult(CONCAT44(extraout_s3,*(undefined4 *)(iVar154 + iVar164)),
                            0x3e0000003e000000,2,0x20);
  uVar212 = FloatVectorMult(uVar212,0x3f0000003f000000,2,0x20);
  auVar209._0_8_ = (double)FloatVectorAdd(uVar189,uVar212,2);
  uVar189 = FloatVectorAdd(auVar209._0_8_,uVar200,2);
  *(int *)(iVar154 + iVar171) = (int)uVar189;
  op_27 = PTR_s_setDrawQuad__0038269c;
  do {
    IVar102 = _objc_msgSend(*(ID *)(iVar180 + iVar175 * 4),puVar17);
    _objc_msgSend(IVar102,puVar20);
    IVar102 = *(ID *)(iVar180 + iVar175 * 4);
    if (iVar175 < 3) {
      _objc_msgSend(IVar102,op_27,0);
    }
    else {
      _objc_msgSend(IVar102,op_27,3);
      *(undefined1 *)(*(int *)(iVar180 + iVar175 * 4) + iVar153) = 0;
    }
    op_00 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    puVar26 = PTR_childs_00320aa0;
    iVar175 = iVar175 + 1;
  } while (iVar175 != 4);
  iStack_358 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_354 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_350 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34c = 0;
  local_35c = 0;
  IVar102 = *(ID *)(IVar100 + *(int *)PTR_childs_00320aa0);
  iStack_348 = iStack_358;
  piStack_344 = local_354;
  uStack_340 = uStack_350;
  local_624 = _objc_msgSend(IVar102,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_35c,
                            auStack_a4,0x10);
  iVar96 = candyR;
  iVar95 = candyL;
  iVar94 = nightLevel;
  iVar180 = special;
  iVar175 = earthAnims;
  iVar154 = back;
  puVar39 = PTR_s_setLitRadius__003829f0;
  puVar38 = PTR_s_createEarthImageWithOffsetX_Y__003829ec;
  puVar37 = PTR_s_getPack_003824ac;
  puVar36 = PTR_s_floatValue_00382184;
  puVar35 = PTR_s_intValue_00382180;
  puVar34 = PTR_s_objectForKey__00382178;
  puVar33 = PTR_s_isEqualToString__00382170;
  puVar32 = PTR_s_addObject__00382160;
  puVar31 = PTR_weight_00320be8;
  puVar30 = PTR_pos_00320bdc;
  puVar27 = PTR_name_00320aa8;
  puVar25 = PTR_attributes_00320a9c;
  puVar24 = PTR_DAT_003209a4;
  puVar20 = PTR_DAT_00320928;
  puVar17 = PTR_DAT_00320924;
  uVar202 = DAT_00026258;
  uVar212 = DAT_00026250;
  uVar200 = DAT_00026248;
  uVar189 = DAT_00026240;
  dVar206 = DAT_00025cf8;
  dVar15 = DAT_00025cf0;
  if (local_624 == 0) {
    uVar198 = 0;
    dVar206 = dVar199;
  }
  else {
    pfVar107 = (float *)(mapHeight + param_1);
    uVar198 = 0;
    pfVar108 = (float *)(param_1 + mapWidth);
    uVar213 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),DAT_00025d00);
    pfVar109 = (float *)(ropePhysicsSpeed + param_1);
    iVar110 = *local_354;
    iVar111 = *(int *)PTR_translateY_00320a90;
    iVar112 = *(int *)PTR_y_00320968;
    uVar113 = *(undefined4 *)puVar21;
    do {
      uVar165 = 0;
      do {
        if (*local_354 != iVar110) {
          _objc_enumerationMutation(IVar102);
        }
        local_36c = 0;
        uStack_364 = 0;
        local_37c = 0;
        local_374 = 0;
        IVar155 = *(ID *)(*(int *)(iStack_358 + uVar165 * 4) + *(int *)puVar26);
        local_4d8 = _objc_msgSend(IVar155,op_00,&local_37c,auStack_e4,0x10);
        if (local_4d8 != 0) {
          iVar114 = *(int *)local_374;
          do {
            uVar181 = 0;
            do {
              if (*(int *)local_374 != iVar114) {
                _objc_enumerationMutation(IVar155);
              }
              iVar177 = *(int *)(local_37c._4_4_ + uVar181 * 4);
              IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,&cf_map);
              if ((IVar115 & 0xff) == 0) {
                IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,&cf_gameDesign);
                if ((IVar115 & 0xff) == 0) {
                  IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,&cf_candyL);
                  uVar146 = (undefined1)uVar113;
                  if ((IVar115 & 0xff) == 0) {
                    IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,&cf_candyR);
                    if ((IVar115 & 0xff) == 0) {
                      IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,&cf_candy);
                      if ((IVar115 & 0xff) == 0) {
                        IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar27),puVar33,
                                                &cf_lightBulb);
                        if ((IVar115 & 0xff) != 0) {
                          IVar115 = _objc_msgSend((ID)PTR_ConstraintedPoint_0038800c,puVar66);
                          IVar115 = _objc_msgSend(IVar115,puVar64);
                          *(undefined4 *)(IVar115 + *(int *)puVar31) = 0x3f800000;
                          IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_x);
                          IVar186 = _objc_msgSend(IVar186,puVar35);
                          uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                          uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                          uVar190 = FloatVectorAdd(uVar190,0,2);
                          *(int *)(*(int *)puVar30 + IVar115) = (int)uVar190;
                          IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                                  (int)uVar190,&cf_y);
                          IVar186 = _objc_msgSend(IVar186,puVar35);
                          uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                          uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                          uVar190 = FloatVectorAdd(uVar198,uVar190,2);
                          *(int *)(*(int *)puVar30 + IVar115 + 4) = (int)uVar190;
                          IVar186 = _objc_msgSend((ID)PTR_LightBulb_0038801c,puVar63,(int)uVar190);
                          IVar144 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                                  &cf_bulbNumber);
                          IVar161 = _objc_msgSend(IVar144,puVar33,&cf_first);
                          if ((IVar161 & 0xff) == 0) {
                            IVar161 = _objc_msgSend(IVar144,puVar33,&cf_second);
                            if ((IVar161 & 0xff) == 0) {
                              IVar161 = _objc_msgSend(IVar144,puVar33,&cf_third);
                              if ((IVar161 & 0xff) == 0) {
                                IVar161 = _objc_msgSend(IVar144,puVar33,&cf_fourth);
                                if ((IVar161 & 0xff) == 0) {
                                  IVar144 = _objc_msgSend(IVar144,puVar33,&cf_fifth);
                                  if ((IVar144 & 0xff) == 0) {
                                    FUN_0006462c(&cf_Assert,
                                                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m"
                                                 ,0x3da,"-[GameScene show]");
                                    local_5cc = 0xffffffff;
                                  }
                                  else {
                                    local_5cc = 7;
                                  }
                                }
                                else {
                                  local_5cc = 6;
                                }
                              }
                              else {
                                local_5cc = 5;
                              }
                            }
                            else {
                              local_5cc = 4;
                            }
                          }
                          else {
                            local_5cc = 3;
                          }
                          IVar144 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                                  &cf_litRadius);
                          IVar144 = _objc_msgSend(IVar144,puVar35);
                          uVar190 = FixedToFP(CONCAT44(IVar144,IVar144),0,0,0,0x20);
                          *(undefined4 *)(IVar186 + *(int *)puVar28) = local_5cc;
                          *(undefined1 *)(IVar186 + iVar168) = uVar146;
                          *(undefined4 *)(iVar171 + IVar186) =
                               *(undefined4 *)(*(int *)puVar30 + IVar115);
                          *(undefined4 *)(iVar112 + IVar186) =
                               *(undefined4 *)(*(int *)puVar30 + IVar115 + 4);
                          uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                          bVar6 = *puVar22;
                          bVar2 = *puVar16;
                          iVar177 = *(int *)puVar19;
                          auVar203._8_8_ = uVar200;
                          auVar203._0_8_ = uVar189;
                          if ((bVar6 & bVar2) == 0) {
                            uVar201 = (ulonglong)bVar2 | (ulonglong)bVar2 << 0x10;
                            uVar1 = (ulonglong)bVar6 | (ulonglong)bVar6 << 0x10;
                            auVar209._8_8_ = uVar191;
                            auVar209._0_8_ = (double)uVar194;
                            uVar201 = VectorCompareEqual(uVar1 | uVar1 << 0x20 |
                                                         uVar201 | uVar201 << 0x20,0,2);
                            auVar10._8_8_ = uVar202;
                            auVar10._0_8_ = uVar212;
                            auVar204 = VectorCopyLong(~uVar201,2,1);
                            auVar204 = VectorShiftLeft(auVar204,0x1f,0x20,0);
                            auVar204 = VectorShiftLeft(auVar204,auVar195,4,0);
                            auVar203 = VectorBitwiseSelect(auVar204,auVar10,auVar209);
                          }
                          *(undefined8 *)(iVar177 + IVar186) = auVar203._0_8_;
                          ((undefined8 *)(iVar177 + IVar186))[1] = auVar203._8_8_;
                          _objc_msgSend(IVar186,puVar39,(int)uVar190);
                          *(ID *)(IVar186 + *(int *)puVar29) = IVar115;
                          _objc_msgSend(*(ID *)(param_1 + iVar88),puVar32,IVar186);
                        }
                      }
                      else {
                        IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_x);
                        IVar115 = _objc_msgSend(IVar115,puVar35);
                        uVar190 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                        uVar190 = FloatVectorAdd(uVar190,0,2);
                        *(int *)(*(int *)(*(int *)(param_1 + iVar92) + *(int *)puVar29) +
                                *(int *)puVar30) = (int)uVar190;
                        IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                                (int)uVar190,&cf_y);
                        IVar115 = _objc_msgSend(IVar115,puVar35);
                        uVar190 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                        uVar190 = FloatVectorAdd(uVar198,uVar190,2);
                        *(int *)(*(int *)(*(int *)(param_1 + iVar92) + *(int *)puVar29) +
                                 *(int *)puVar30 + 4) = (int)uVar190;
                      }
                    }
                    else {
                      if (*(int *)(param_1 + iVar185) == 2) {
                        FUN_0006462c(&cf_Assert,
                                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m"
                                     ,0x3ac,"-[GameScene show]");
                      }
                      IVar115 = _objc_msgSend((ID)PTR_ConstraintedPoint_0038800c,puVar66);
                      IVar115 = _objc_msgSend(IVar115,puVar64);
                      _objc_msgSend(IVar115,puVar18,0x3f800000);
                      IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_x);
                      IVar186 = _objc_msgSend(IVar186,puVar35);
                      uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                      uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                      uVar190 = FloatVectorAdd(uVar190,0,2);
                      *(int *)(*(int *)puVar30 + IVar115) = (int)uVar190;
                      IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                              (int)uVar190,&cf_y);
                      IVar186 = _objc_msgSend(IVar186,puVar35);
                      uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                      uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                      uVar190 = FloatVectorAdd(uVar198,uVar190,2);
                      *(int *)(*(int *)puVar30 + IVar115 + 4) = (int)uVar190;
                      IVar186 = _objc_msgSend((ID)PTR_BindableGameObject_00388010,puVar67,
                                              (int)uVar190,0xdb,9);
                      *(ID *)(param_1 + iVar96) = IVar186;
                      *(undefined4 *)(IVar186 + iVar104) = 0x3f35c28f;
                      *(undefined4 *)(*(int *)(param_1 + iVar96) + iVar105) = 0x3f35c28f;
                      *(undefined1 *)(*(int *)(param_1 + iVar96) + iVar149) = 0;
                      _objc_msgSend(*(ID *)(param_1 + iVar96),op_26);
                      _objc_msgSend(*(ID *)(param_1 + iVar96),puVar65);
                      *(undefined1 *)(*(int *)(param_1 + iVar96) + iVar168) = uVar146;
                      *(undefined4 *)(iVar171 + *(int *)(param_1 + iVar96)) =
                           *(undefined4 *)(*(int *)puVar30 + IVar115);
                      *(undefined4 *)(iVar112 + *(int *)(param_1 + iVar96)) =
                           *(undefined4 *)(*(int *)puVar30 + IVar115 + 4);
                      *(ID *)(*(int *)(param_1 + iVar96) + *(int *)puVar29) = IVar115;
                      *(undefined4 *)(*(int *)(param_1 + iVar96) + *(int *)puVar28) = 2;
                      uVar147 = (ushort)(byte)*puVar16;
                      if (*puVar16 != 0) {
                        uVar147 = 1;
                      }
                      auVar204 = VectorCopyLong(CONCAT44(CONCAT22(uVar147,uVar147),
                                                         CONCAT22(uVar147,uVar147)),2,1);
                      auVar209._8_8_ = DAT_00026268;
                      auVar209._0_8_ = (double)DAT_00026260;
                      auVar215._8_8_ = DAT_00026278;
                      auVar215._0_8_ = DAT_00026270;
                      auVar204 = VectorShiftLeft(auVar204,0x1f,0x20,0);
                      auVar204 = VectorShiftLeft(auVar204,auVar195,4,0);
                      puVar103 = (undefined8 *)(*(int *)(param_1 + iVar96) + *(int *)puVar19);
                      auVar204 = VectorBitwiseSelect(auVar204,auVar215,auVar209);
                      *puVar103 = auVar204._0_8_;
                      puVar103[1] = auVar204._8_8_;
                    }
                  }
                  else {
                    IVar115 = _objc_msgSend((ID)PTR_ConstraintedPoint_0038800c,puVar66);
                    IVar115 = _objc_msgSend(IVar115,puVar64);
                    _objc_msgSend(IVar115,puVar18,0x3f800000);
                    IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_x);
                    IVar186 = _objc_msgSend(IVar186,puVar35);
                    uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                    uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                    uVar190 = FloatVectorAdd(uVar190,0,2);
                    *(int *)(*(int *)puVar30 + IVar115) = (int)uVar190;
                    IVar186 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,(int)uVar190,
                                            &cf_y);
                    IVar186 = _objc_msgSend(IVar186,puVar35);
                    uVar190 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                    uVar190 = FloatVectorMult(uVar197,uVar190,2,0x20);
                    uVar190 = FloatVectorAdd(uVar198,uVar190,2);
                    *(int *)(*(int *)puVar30 + IVar115 + 4) = (int)uVar190;
                    IVar186 = _objc_msgSend((ID)PTR_BindableGameObject_00388010,puVar67,(int)uVar190
                                            ,0xdb,8);
                    *(ID *)(param_1 + iVar95) = IVar186;
                    *(undefined4 *)(IVar186 + iVar104) = 0x3f35c28f;
                    *(undefined4 *)(*(int *)(param_1 + iVar95) + iVar105) = 0x3f35c28f;
                    *(undefined1 *)(*(int *)(param_1 + iVar95) + iVar149) = 0;
                    _objc_msgSend(*(ID *)(param_1 + iVar95),op_26);
                    _objc_msgSend(*(ID *)(param_1 + iVar95),puVar65);
                    *(undefined1 *)(*(int *)(param_1 + iVar95) + iVar168) = uVar146;
                    *(undefined4 *)(iVar171 + *(int *)(param_1 + iVar95)) =
                         *(undefined4 *)(*(int *)puVar30 + IVar115);
                    *(undefined4 *)(iVar112 + *(int *)(param_1 + iVar95)) =
                         *(undefined4 *)(*(int *)puVar30 + IVar115 + 4);
                    *(ID *)(*(int *)(param_1 + iVar95) + *(int *)puVar29) = IVar115;
                    *(undefined4 *)(*(int *)(param_1 + iVar95) + *(int *)puVar28) = 1;
                    uVar147 = (ushort)(byte)*puVar16;
                    if (*puVar16 != 0) {
                      uVar147 = 1;
                    }
                    auVar204 = VectorCopyLong(CONCAT44(CONCAT22(uVar147,uVar147),
                                                       CONCAT22(uVar147,uVar147)),2,1);
                    auVar209._8_8_ = DAT_00026268;
                    auVar209._0_8_ = (double)DAT_00026260;
                    auVar214._8_8_ = DAT_00026278;
                    auVar214._0_8_ = DAT_00026270;
                    auVar204 = VectorShiftLeft(auVar204,0x1f,0x20,0);
                    auVar204 = VectorShiftLeft(auVar204,auVar195,4,0);
                    puVar103 = (undefined8 *)(*(int *)(param_1 + iVar95) + *(int *)puVar19);
                    auVar204 = VectorBitwiseSelect(auVar204,auVar214,auVar209);
                    *puVar103 = auVar204._0_8_;
                    puVar103[1] = auVar204._8_8_;
                  }
                }
                else {
                  IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_special);
                  IVar115 = _objc_msgSend(IVar115,puVar35);
                  *(ID *)(param_1 + iVar180) = IVar115;
                  IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,
                                          &cf_ropePhysicsSpeed);
                  fVar116 = (float)_objc_msgSend(IVar115,puVar36);
                  *pfVar109 = fVar116;
                  IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_nightLevel)
                  ;
                  IVar115 = _objc_msgSend(IVar115,puVar33,&cf_true);
                  uVar146 = (undefined1)IVar115;
                  if ((IVar115 & 0xff) != 0) {
                    uVar146 = 1;
                  }
                  *(undefined1 *)(param_1 + iVar94) = uVar146;
                  IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_twoParts);
                  IVar115 = _objc_msgSend(IVar115,puVar33,&cf_true);
                  uVar166 = 2;
                  if ((IVar115 & 0xff) != 0) {
                    uVar166 = 0;
                  }
                  *(undefined4 *)(param_1 + iVar185) = uVar166;
                  if (*puVar16 != '\0') {
                    *pfVar109 = (float)((double)*pfVar109 * dVar15);
                  }
                }
              }
              else {
                IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_width);
                fVar116 = (float)_objc_msgSend(IVar115,puVar36);
                *pfVar108 = fVar116;
                IVar115 = _objc_msgSend(*(ID *)(iVar177 + *(int *)puVar25),puVar34,&cf_height);
                fVar116 = (float)_objc_msgSend(IVar115,puVar36);
                *pfVar107 = fVar116;
                if ((*puVar16 == '\0') || (*puVar22 != '\0')) {
                  if (*puVar24 != '\0') goto LAB_00025f3e;
                }
                else {
                  uVar190 = FloatVectorAdd(CONCAT44(extraout_s1_00,*pfVar108),
                                           CONCAT44(extraout_s1_00,*pfVar108),2);
                  *pfVar108 = (float)uVar190;
                  uVar190 = CONCAT44((int)((ulonglong)uVar190 >> 0x20),*pfVar107);
                  uVar190 = FloatVectorAdd(uVar190,uVar190,2);
                  fVar116 = (float)uVar190;
                  *pfVar107 = fVar116;
                  if (*puVar24 != '\0') {
                    uVar158 = in_fpscr & 0xfffffff | (uint)(fVar116 == *(float *)puVar17) << 0x1e;
                    in_fpscr = uVar158 | (uint)(*(float *)puVar17 <= fVar116) << 0x1d;
                    if (!(bool)((byte)(in_fpscr >> 0x1d) & 1) || SUB41(uVar158 >> 0x1e,0)) {
                      fVar116 = (float)((double)fVar116 * dVar206);
                      uVar198 = FloatVectorAdd(uVar198,uVar213,2);
                      *pfVar107 = fVar116;
                    }
LAB_00025f3e:
                    uVar158 = in_fpscr & 0xfffffff | (uint)(fVar116 == *(float *)puVar17) << 0x1e;
                    in_fpscr = uVar158 | (uint)(*(float *)puVar17 <= fVar116) << 0x1d;
                    if (((bool)((byte)(in_fpscr >> 0x1d) & 1) && !SUB41(uVar158 >> 0x1e,0)) ||
                       (IVar115 = _objc_msgSend(IVar98,puVar37), IVar115 == 0x10)) {
                      *(undefined4 *)(*(int *)(param_1 + iVar154) + iVar111) = 0;
                      uVar166 = 0x3f800000;
                      iVar177 = *(int *)(param_1 + iVar154);
                    }
                    else {
                      *(undefined4 *)(*(int *)(param_1 + iVar154) + iVar111) = 0x42b00000;
                      uVar166 = 0x3f977777;
                      iVar177 = *(int *)(param_1 + iVar154);
                    }
                    *(undefined4 *)(iVar177 + iVar104) = uVar166;
                  }
                }
                IVar115 = _objc_msgSend(IVar98,puVar37);
                if (IVar115 == 7) {
                  IVar115 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
                  IVar115 = _objc_msgSend(IVar115,puVar64);
                  *(ID *)(param_1 + iVar175) = IVar115;
                  fVar116 = *(float *)puVar20;
                  fVar192 = *pfVar108;
                  uVar158 = in_fpscr & 0xfffffff | (uint)(fVar192 < fVar116) << 0x1f |
                            (uint)(fVar192 == fVar116) << 0x1e;
                  uVar188 = uVar158 | (uint)(NAN(fVar192) || NAN(fVar116)) << 0x1c;
                  bVar6 = (byte)(uVar158 >> 0x18);
                  if (!(bool)(bVar6 >> 6 & 1) && bVar6 >> 7 == ((byte)(uVar188 >> 0x1c) & 1)) {
                    _objc_msgSend(param_1,puVar38,fVar116,0);
                  }
                  fVar192 = *pfVar107;
                  fVar116 = *(float *)puVar17;
                  uVar158 = uVar188 & 0xfffffff | (uint)(fVar192 < fVar116) << 0x1f |
                            (uint)(fVar192 == fVar116) << 0x1e;
                  in_fpscr = uVar158 | (uint)(NAN(fVar192) || NAN(fVar116)) << 0x1c;
                  bVar6 = (byte)(uVar158 >> 0x18);
                  if (!(bool)(bVar6 >> 6 & 1) && bVar6 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
                    if (*puVar24 != '\0') {
                      fVar116 = 960.0;
                    }
                    _objc_msgSend(param_1,puVar38,0,fVar116);
                  }
                  _objc_msgSend(param_1,puVar38,0,0);
                }
              }
              uVar181 = uVar181 + 1;
            } while (uVar181 < local_4d8);
            local_4d8 = _objc_msgSend(IVar155,op_00,&local_37c,auStack_e4,0x10);
          } while (local_4d8 != 0);
        }
        uVar165 = uVar165 + 1;
      } while (uVar165 < local_624);
      local_624 = _objc_msgSend(IVar102,op_00,&local_35c,auStack_a4,0x10);
    } while (local_624 != 0);
  }
  local_38c = 0;
  uStack_384 = 0;
  local_39c = 0;
  local_394 = 0;
  IVar100 = *(ID *)(IVar100 + *(int *)puVar26);
  local_66c = _objc_msgSend(IVar100,op_00,&local_39c,auStack_124,0x10);
  iVar97 = zz2;
  iVar177 = zz1;
  iVar114 = idlesTimer;
  iVar112 = support;
  iVar111 = blinkTimer;
  iVar110 = blink;
  iVar96 = targetex;
  iVar95 = candyR;
  iVar94 = candyL;
  iVar180 = nightLevel;
  iVar175 = target;
  iVar149 = animHelper;
  iVar154 = dd;
  op_73 = PTR_s_initWithPosX_Y_angle_radius_acti_00382a90;
  op_72 = PTR_s_initWithPosition_Angle__00382a8c;
  op_71 = PTR_s_goTargetSleep_00382a88;
  op_70 = PTR_s_setAction_Target_Param_SubParam__00382a84;
  op_69 = PTR_s_setPauseAtIndex_forAnimation__00382a80;
  op_68 = PTR_s_setShowGreeting__00382a7c;
  op_67 = PTR_s_callObject_Selector_Param_afterD_00382a78;
  puVar69 = PTR_s_showGreeting_00382a74;
  op_66 = PTR_s_isShowGreeting_00382a70;
  op_65 = PTR_s_switchToAnimation_atEndOfAnimati_00382a6c;
  op_64 = PTR_s_setMoveLength_Vertical_Offset__00382a68;
  op_63 = PTR_s_setRadius__00382a64;
  op_62 = PTR_s_setRope__00382a60;
  op_61 = PTR_s_initWithHead_AtX_Y_Tail_AtTX_TY__00382a5c;
  op_60 = PTR_s_fillWithPolenFromPathIndex_ToPat_00382a58;
  op_59 = PTR_s_setBee_00382a54;
  op_58 = PTR_s_setSpider__00382a50;
  op_57 = PTR_s_initWithPosX_Y_Width_AndAngle__00382a4c;
  op_56 = PTR_s_createWithId_x_y_width_length_ro_00382a48;
  op_55 = PTR_s_createAnimation_00382a44;
  op_54 = PTR_s_initWithPosition_PossibleStatesM_00382a40;
  op_53 = PTR_s_captureCandy__00382a3c;
  op_52 = PTR_s_initWithPosition__00382a38;
  op_51 = PTR_s_setHasOneHandle__00382a34;
  op_50 = PTR_s_startSystem__00382a30;
  op_49 = PTR_s_setParticlesDelegate__00382a2c;
  op_48 = PTR_s_initWithBounds_Wind__00382a28;
  op_47 = PTR_s_turnElectroOff_00382a24;
  op_46 = PTR_s_initWithPosX_Y_Width_AndAngle_To_00382a20;
  op_45 = PTR_s_updateRotation_00382a1c;
  op_44 = PTR_s_addAnimationWithDelay_Looped_Cou_00382a18;
  op_43 = PTR_s_addAnimationDelay_Loop_First_Las_00382a14;
  op_42 = PTR_s_initWithHidden_Drawing__00382a10;
  op_41 = PTR_s_showDrawing__00382a0c;
  op_40 = PTR_s_substringFromIndex__00382a08;
  op_39 = PTR_s_shouldSkipTutorialElement__00382a04;
  op_38 = PTR_s_parseMover__00382a00;
  op_37 = PTR_s_setState_withEffect__003829fc;
  op_36 = PTR_s_createAnimations_003829f8;
  op_35 = PTR_s_createGravityButtonWithDelegate__003829f4;
  op_32 = PTR_s_new_00382974;
  op_31 = PTR_s_addTimeline_withID__0038292c;
  op_30 = PTR_s_boolValue_003828dc;
  op_29 = PTR_s_getDrawingUnlocked__003828c8;
  op_28 = PTR_s_sharedResourceMgr_00382844;
  op_25 = PTR_s_setSize__00382628;
  op_24 = PTR_s_setTimelineLoopType__00382574;
  op_23 = PTR_s_addChild_withID__00382568;
  op_22 = PTR_s_getLevel_003824b0;
  op_21 = PTR_s_getPack_003824ac;
  op_20 = PTR_s_update__0038240c;
  op_19 = PTR_s_setString_andWidth__00382364;
  op_18 = PTR_s_setAlignment__00382360;
  op_17 = PTR_s_hasPrefix__00382344;
  op_16 = PTR_s_initWithFont__00382330;
  op_15 = PTR_s_getResource__0038232c;
  op_14 = PTR_s_playTimeline__00382318;
  op_12 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  op_11 = PTR_s_autorelease_003822c0;
  op_10 = PTR_s_allocAndAutorelease_003822a4;
  op_07 = PTR_s_count_00382254;
  op_06 = PTR_s_setDelegate__00382240;
  op_04 = PTR_s_floatValue_00382184;
  op_03 = PTR_s_intValue_00382180;
  op_02 = PTR_s_objectForKey__00382178;
  op_01 = PTR_s_isEqualToString__00382170;
  op = PTR_s_addObject__00382160;
  puVar62 = PTR_DAT_00320ce4;
  puVar61 = PTR_DAT_00320ce0;
  puVar59 = PTR_loopsLimit_00320cb8;
  puVar58 = PTR_delegate_00320cb4;
  puVar57 = PTR_timeout_00320ca0;
  puVar56 = PTR_onTime_00320c7c;
  puVar55 = PTR_offTime_00320c78;
  puVar54 = PTR_initialDelay_00320c74;
  puVar53 = PTR_electroTimer_00320c6c;
  puVar52 = PTR_electro_00320c64;
  puVar51 = PTR_group_00320c4c;
  puVar50 = PTR_handle2_00320c28;
  puVar49 = PTR_handle1_00320c24;
  puVar48 = PTR_time_00320c18;
  puVar47 = PTR_impulse_00320c10;
  puVar46 = PTR_pathLen_00320bf0;
  puVar45 = PTR_angle_00320bec;
  puVar44 = PTR_pos_00320bdc;
  puVar43 = PTR_radius_00320bc4;
  puVar42 = PTR_wheel_00320bbc;
  puVar41 = PTR_kickable_00320b88;
  puVar40 = PTR_invisible_00320b84;
  puVar39 = PTR_helicopter_00320b7c;
  puVar38 = PTR_candyNumber_00320b70;
  puVar37 = PTR_back_00320b6c;
  puVar36 = PTR_state_00320b68;
  puVar35 = PTR_mover_00320b64;
  puVar34 = PTR_delegate_00320b48;
  puVar33 = PTR_pin_00320b40;
  puVar32 = PTR_bungeeAnchor_00320b0c;
  puVar31 = PTR_popped_00320b04;
  puVar30 = PTR_handledObject_00320b00;
  puVar27 = PTR_animation_00320afc;
  puVar25 = PTR_DAT_00320ab0;
  puVar24 = PTR_attributes_00320a9c;
  puVar20 = PTR_DAT_003209a4;
  puVar17 = PTR_DAT_00320928;
  puVar18 = PTR_DAT_00320924;
  dVar15 = DAT_000266e0;
  uVar189 = DAT_00026298;
  uVar191 = DAT_00026290;
  uVar194 = DAT_00026288;
  dVar199 = DAT_00026280;
  if (local_66c != 0) {
    uVar113 = *(undefined4 *)PTR_DAT_0032093c;
    iVar117 = *(int *)local_394;
    iVar118 = *(int *)PTR_touchable_003209cc;
    iVar119 = *(int *)PTR_rotation_003209c0;
    iVar120 = *(int *)PTR_scaleInRotationCenter_00320ac0;
    iVar121 = *(int *)PTR_rotationCenterX_003209c4;
    iVar122 = *(int *)PTR_blendingMode_003209b0;
    iVar123 = *(int *)PTR_rotationCenterY_003209c8;
    iVar124 = *(int *)PTR_height_0032094c;
    iVar125 = *(int *)PTR_y_00320968;
    uVar166 = *(undefined4 *)puVar21;
    iVar126 = *(int *)PTR_color_003209b4;
    local_4c8 = (int *)PTR_name_00320aa8;
    piVar183 = (int *)PTR_name_00320aa8;
    do {
      uVar165 = 0;
      do {
        if (*(int *)local_394 != iVar117) {
          _objc_enumerationMutation(IVar100);
        }
        local_3ac = 0;
        uStack_3a4 = 0;
        local_3bc = 0;
        local_3b4 = 0;
        IVar102 = *(ID *)(*(int *)(local_39c._4_4_ + uVar165 * 4) + *(int *)puVar26);
        local_4c4 = _objc_msgSend(IVar102,op_00,&local_3bc,auStack_164,0x10);
        if (local_4c4 != 0) {
          iVar127 = *(int *)local_3b4;
          do {
            uVar181 = 0;
            do {
              if (*(int *)local_3b4 != iVar127) {
                _objc_enumerationMutation(IVar102);
              }
              iVar178 = *(int *)(local_3bc._4_4_ + uVar181 * 4);
              IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_gravitySwitch);
              uVar146 = (undefined1)uVar166;
              if ((IVar155 & 0xff) == 0) {
                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_star);
                if ((IVar155 & 0xff) != 0) {
                  IVar155 = _objc_msgSend((ID)PTR_Star_00388020,op_09,0xd7);
                  IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                  IVar115 = _objc_msgSend(IVar115,op_03);
                  uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                  uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                  uVar200 = FloatVectorAdd(uVar200,0,2);
                  *(int *)(iVar171 + IVar155) = (int)uVar200;
                  IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,(int)uVar200,
                                          &cf_y);
                  IVar115 = _objc_msgSend(IVar115,op_03);
                  uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                  uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                  uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                  *(int *)(iVar125 + IVar155) = (int)uVar200;
                  IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,(int)uVar200,
                                          &cf_timeout);
                  IVar115 = _objc_msgSend(IVar115,op_04);
                  *(ID *)(IVar155 + *(int *)puVar57) = IVar115;
                  _objc_msgSend(IVar155,op_36);
                  if (*(char *)(param_1 + iVar180) != '\0') {
                    _objc_msgSend(IVar155,op_37,1,0);
                  }
                  if (*puVar16 != '\0') {
                    iVar140 = *(int *)puVar19;
                    *(undefined4 *)(IVar155 + iVar140) = 0x42300000;
                    iVar140 = iVar140 + IVar155;
                    *(undefined4 *)(iVar140 + 4) = 0x42200000;
                    *(undefined4 *)(iVar140 + 8) = 0x425c0000;
                    *(undefined4 *)(iVar140 + 0xc) = 0x425c0000;
                  }
                  _objc_msgSend(IVar155,op_38,iVar178);
                  _objc_msgSend(IVar155,op_20,0);
                  iVar178 = iVar72;
                  goto LAB_00029c50;
                }
                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorialText);
                if ((IVar155 & 0xff) == 0) {
                  IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial01);
                  if ((((((((IVar155 & 0xff) == 0) &&
                          (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial02
                                                  ), (IVar155 & 0xff) == 0)) &&
                         (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial03)
                         , (IVar155 & 0xff) == 0)) &&
                        ((IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial04)
                         , (IVar155 & 0xff) == 0 &&
                         (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial05)
                         , (IVar155 & 0xff) == 0)))) &&
                       ((IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial06),
                        (IVar155 & 0xff) == 0 &&
                        ((IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial07)
                         , (IVar155 & 0xff) == 0 &&
                         (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial08)
                         , (IVar155 & 0xff) == 0)))))) &&
                      (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial09),
                      (IVar155 & 0xff) == 0)) &&
                     (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_tutorial10),
                     (IVar155 & 0xff) == 0)) {
                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_hidden01);
                    if ((((IVar155 & 0xff) == 0) &&
                        (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_hidden02),
                        (IVar155 & 0xff) == 0)) &&
                       (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_hidden03),
                       (IVar155 & 0xff) == 0)) {
                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_bubble);
                      if ((IVar155 & 0xff) != 0) {
                        uVar128 = _arc4random();
                        uVar216 = (undefined4)((ulonglong)auVar210._0_8_ >> 0x20);
                        IVar155 = _objc_msgSend((ID)PTR_Bubble_00388030,puVar67,0xd3,uVar128 % 3 + 1
                                               );
                        _objc_msgSend(IVar155,op_26);
                        puVar159 = (undefined4 *)(*(int *)puVar19 + IVar155);
                        if (*puVar16 == '\0') {
                          *puVar159 = 0;
                          uVar156 = 0x42640000;
                          puVar159[1] = 0;
                        }
                        else {
                          *puVar159 = 0x41f00000;
                          puVar159[1] = 0x41f00000;
                          uVar156 = 0x42c80000;
                        }
                        puVar159[2] = uVar156;
                        puVar159[3] = uVar156;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        auVar210._0_8_ = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                        auVar210._0_8_ = FloatVectorAdd(auVar210._0_8_,0,2);
                        *(int *)(iVar171 + IVar155) = (int)auVar210._0_8_;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                (int)auVar210._0_8_,&cf_y);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        auVar210._0_8_ = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                        auVar210._0_8_ = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                        *(int *)(iVar125 + IVar155) = (int)auVar210._0_8_;
                        *(undefined1 *)(IVar155 + iVar168) = uVar146;
                        *(undefined1 *)(IVar155 + *(int *)puVar31) = 0;
                        *(undefined4 *)(IVar155 + *(int *)puVar30) = 0;
                        IVar115 = _objc_msgSend((ID)PTR_Image_00387f1c,puVar67,(int)auVar210._0_8_,
                                                0xd3,0);
                        _objc_msgSend(IVar115,op_26);
                        *(undefined1 *)(IVar115 + iVar168) = uVar146;
                        *(undefined1 *)(IVar115 + iVar150) = uVar146;
                        _objc_msgSend(IVar155,op_05,IVar115);
                        IVar115 = _objc_msgSend((ID)PTR_Animation_00388018,op_09,0xd1);
                        IVar115 = _objc_msgSend(IVar115,puVar65);
                        *(ID *)(IVar155 + *(int *)puVar27) = IVar115;
                        *(undefined1 *)(*(int *)(IVar155 + *(int *)puVar27) + iVar168) = uVar146;
                        *(undefined1 *)(*(int *)(IVar155 + *(int *)puVar27) + iVar150) = uVar146;
                        auVar210._0_8_ = CONCAT44(uVar216,0xc);
                        _objc_msgSend(*(ID *)(IVar155 + *(int *)puVar27),op_43,0x3d4ccccd,1,0);
                        _objc_msgSend(*(ID *)(IVar155 + *(int *)puVar27),op_14,0);
                        iVar178 = iVar73;
                        goto LAB_0002a504;
                      }
                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_pump);
                      if ((IVar155 & 0xff) == 0) {
                        IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_rocket);
                        if ((IVar155 & 0xff) == 0) {
                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_sock);
                          if ((IVar155 & 0xff) == 0) {
                            IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_spike1);
                            if ((((IVar155 & 0xff) != 0) ||
                                (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,
                                                         &cf_spike2), (IVar155 & 0xff) != 0)) ||
                               ((IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,
                                                         &cf_spike3), (IVar155 & 0xff) != 0 ||
                                ((IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,
                                                          &cf_spike4), (IVar155 & 0xff) != 0 ||
                                 (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,
                                                          &cf_electro), (IVar155 & 0xff) != 0))))))
                            {
                              IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x
                                                     );
                              IVar101 = _objc_msgSend(IVar101,op_03);
                              IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_y
                                                     );
                              IVar155 = _objc_msgSend(IVar155,op_03);
                              IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                      &cf_size);
                              IVar115 = _objc_msgSend(IVar115,op_03);
                              auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                              IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                      &cf_angle);
                              IVar101 = _objc_msgSend(IVar101,op_03);
                              uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                              auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                              uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                              IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                      &cf_toggled);
                              if (IVar155 == 0) {
                                IVar186 = 0xffffffff;
                              }
                              else {
                                IVar186 = _objc_msgSend(IVar155,op_01,&cf_false);
                                if ((IVar186 & 0xff) == 0) {
                                  IVar186 = _objc_msgSend(IVar155,op_03);
                                }
                                else {
                                  IVar186 = 0xffffffff;
                                }
                              }
                              uVar212 = FloatVectorAdd(auVar210._0_8_,0,2);
                              uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                              auVar210._8_8_ = auVar209._8_8_;
                              auVar210._0_8_ =
                                   VectorSignedToFloat(IVar101,(byte)(in_fpscr >> 0x16) & 3);
                              auVar209 = auVar210;
                              IVar155 = _objc_msgSend((ID)PTR_Spikes_00388040,op_10);
                              IVar101 = IVar186;
                              IVar155 = _objc_msgSend(IVar155,op_46,(int)uVar212,(int)uVar200,
                                                      IVar115,auVar210._0_8_,IVar186);
                              _objc_msgSend(IVar155,op_38,iVar178);
                              if (IVar186 != 0) {
                                _objc_msgSend(IVar155,op_06,param_1);
                              }
                              IVar115 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_electro
                                                     );
                              if ((IVar115 & 0xff) == 0) {
                                *(undefined1 *)(IVar155 + *(int *)puVar52) = 0;
                              }
                              else {
                                *(undefined1 *)(IVar155 + *(int *)puVar52) = 1;
                                IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                        &cf_initialDelay);
                                IVar115 = _objc_msgSend(IVar115,op_04);
                                *(ID *)(IVar155 + *(int *)puVar54) = IVar115;
                                IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                        &cf_onTime);
                                IVar115 = _objc_msgSend(IVar115,op_04);
                                *(ID *)(IVar155 + *(int *)puVar56) = IVar115;
                                IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                        &cf_offTime);
                                IVar115 = _objc_msgSend(IVar115,op_04);
                                *(ID *)(IVar155 + *(int *)puVar55) = IVar115;
                                *(undefined4 *)(IVar155 + *(int *)puVar53) = 0;
                                _objc_msgSend(IVar155,op_47);
                                puVar159 = (undefined4 *)(*(int *)puVar53 + IVar155);
                                uVar200 = FloatVectorAdd(CONCAT44(extraout_s3_01,
                                                                  *(undefined4 *)
                                                                   (*(int *)puVar54 + IVar155)),
                                                         CONCAT44(extraout_s1_04,*puVar159),2);
                                *puVar159 = (int)uVar200;
                                _objc_msgSend(IVar155,op_45,(int)uVar200);
                              }
                              iVar178 = iVar71;
                              local_4c8 = piVar183;
                              goto LAB_0002a504;
                            }
                            IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_01,&cf_wind);
                            if ((IVar155 & 0xff) == 0) {
                              IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,&cf_load);
                              pcVar157 = op;
                              if ((IVar155 & 0xff) == 0) {
                                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                        &cf_rotatedCircle);
                                if ((IVar155 & 0xff) == 0) {
                                  IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                          &cf_lantern);
                                  if ((IVar155 & 0xff) != 0) {
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02
                                                            ,&cf_x);
                                    IVar155 = _objc_msgSend(IVar155,op_03);
                                    uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02
                                                            ,&cf_y);
                                    IVar155 = _objc_msgSend(IVar155,op_03);
                                    uVar212 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                    auVar209._0_8_ = (double)FloatVectorMult(uVar197,uVar200,2,0x20)
                                    ;
                                    uVar200 = FloatVectorAdd(auVar209._0_8_,0,2);
                                    uVar212 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02
                                                            ,&cf_candyCaptured);
                                    IVar155 = _objc_msgSend(IVar155,op_30);
                                    uVar212 = FloatVectorAdd(uVar198,uVar212,2);
                                    IVar115 = _objc_msgSend((ID)PTR_Lantern_0038804c,puVar66);
                                    IVar115 = _objc_msgSend(IVar115,op_52,(int)uVar200,(int)uVar212)
                                    ;
                                    _objc_msgSend(IVar115,op_38,iVar178);
                                    if ((IVar155 & 0xff) != 0) {
                                      *(undefined1 *)(param_1 + iVar184) = 1;
                                      _objc_msgSend(IVar115,op_53,
                                                    *(undefined4 *)
                                                     (*(int *)(param_1 + iVar92) + *(int *)puVar29))
                                      ;
                                      *(undefined4 *)(*(int *)(param_1 + iVar92) + iVar171) =
                                           *(undefined4 *)
                                            (*(int *)(*(int *)(param_1 + iVar92) + *(int *)puVar29)
                                            + *(int *)puVar44);
                                      *(undefined4 *)(*(int *)(param_1 + iVar92) + iVar125) =
                                           *(undefined4 *)
                                            (*(int *)(*(int *)(param_1 + iVar92) + *(int *)puVar29)
                                             + *(int *)puVar44 + 4);
                                      auVar204 = *(undefined1 (*) [16])puVar23;
                                      puVar103 = (undefined8 *)
                                                 (*(int *)(param_1 + iVar92) + iVar126);
                                      *puVar103 = auVar204._0_8_;
                                      puVar103[1] = auVar204._8_8_;
                                    }
                                    goto LAB_0002a536;
                                  }
                                  IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                          &cf_ghost);
                                  if ((IVar155 & 0xff) == 0) {
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                            &cf_hiddenElement);
                                    if ((IVar155 & 0xff) != 0) {
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_x);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                      uVar200 = FloatVectorAdd(uVar200,0,2);
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_y);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      uVar212 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      uVar212 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                      uVar212 = FloatVectorAdd(uVar198,uVar212,2);
                                      IVar186 = _objc_msgSend((ID)PTR_HiddenElement_00388054,puVar63
                                                             );
                                      uVar216 = DAT_0002877c;
                                      *(int *)(iVar171 + IVar186) = (int)uVar200;
                                      *(int *)(iVar125 + IVar186) = (int)uVar212;
                                      if ((*puVar22 & *puVar16) == 0) {
                                        puVar159 = &DAT_00028780;
                                        if (*puVar22 == 0 && *puVar16 == 0) {
                                          puVar159 = &DAT_00028784;
                                        }
                                        uVar216 = *puVar159;
                                      }
                                      *(undefined4 *)(*(int *)puVar43 + IVar186) = uVar216;
                                      _objc_msgSend(IVar186,op_38,uVar216,iVar178);
                                      _objc_msgSend(IVar186,op_55);
                                      IVar155 = *(ID *)(param_1 + iVar86);
                                      goto LAB_00027c6c;
                                    }
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                            &cf_transporter);
                                    if ((IVar155 & 0xff) != 0) {
                                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_x);
                                      IVar155 = _objc_msgSend(IVar101,op_03);
                                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_y);
                                      IVar115 = _objc_msgSend(IVar101,op_03);
                                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_angle);
                                      IVar101 = _objc_msgSend(IVar101,op_04);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_width);
                                      IVar186 = _objc_msgSend(IVar186,op_03);
                                      IVar144 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_length);
                                      IVar144 = _objc_msgSend(IVar144,op_03);
                                      IVar161 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_velocity);
                                      IVar161 = _objc_msgSend(IVar161,op_03);
                                      auVar210._0_8_ =
                                           FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                                      uVar213 = auVar209._8_8_;
                                      uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      auVar210._0_8_ =
                                           FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                                      uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                      uVar200 = FloatVectorAdd(uVar200,0,2);
                                      uVar212 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20);
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_direction);
                                      IVar155 = _objc_msgSend(IVar155,op_01,&cf_forward);
                                      uVar190 = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                                      uVar202 = FixedToFP(CONCAT44(IVar144,IVar144),0,0,0,0x20);
                                      auVar210._0_8_ = 0x3f8000003f800000;
                                      auVar209._0_8_ =
                                           (double)FixedToFP(CONCAT44(IVar161,IVar161),0,0,0,0x20);
                                      auVar209._8_8_ = uVar213;
                                      uVar202 = FloatVectorMult(uVar197,uVar202,2,0x20);
                                      uVar213 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                      uVar212 = FloatVectorMult(uVar197,auVar209._0_8_,2,0x20);
                                      if ((IVar155 & 0xff) != 0) {
                                        auVar210._0_8_ = 0x3f800000bf800000;
                                      }
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_type);
                                      IVar155 = _objc_msgSend(IVar155,op_01,&cf_manual);
                                      puVar21 = PTR_Transporter_00388058;
                                      auVar210._0_8_ =
                                           FloatVectorMult(uVar212,auVar210._0_8_,2,0x20);
                                      IVar115 = _objc_msgSend(*(ID *)(param_1 + iVar85),op_07);
                                      uVar167 = (undefined4)auVar210._0_8_;
                                      auVar210._0_8_ = CONCAT44((int)uVar202,(int)uVar213);
                                      IVar155 = _objc_msgSend((ID)puVar21,op_56,(int)uVar190,IVar115
                                                              ,(int)uVar200,(int)uVar190,
                                                              (int)uVar213,(int)uVar202,IVar101,
                                                              uVar167,(uint)((IVar155 & 0xff) != 0))
                                      ;
                                      _objc_msgSend(IVar155,op_06,param_1);
                                      _objc_msgSend(*(ID *)(param_1 + iVar85),op,IVar155);
                                      goto LAB_0002a536;
                                    }
                                    IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                            &cf_bouncer1);
                                    if (((IVar155 & 0xff) == 0) &&
                                       (IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                                &cf_bouncer2), (IVar155 & 0xff) == 0
                                       )) {
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                              &cf_grab);
                                      if ((IVar155 & 0xff) == 0) {
                                        IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_01,
                                                                &cf_target);
                                        if ((IVar155 & 0xff) == 0) {
                                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),
                                                                  op_01,&cf_steamTube);
                                          if ((IVar155 & 0xff) != 0) {
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_x);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20
                                                               );
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_y);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            uVar212 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20
                                                               );
                                            auVar209._0_8_ =
                                                 (double)FloatVectorMult(uVar197,uVar200,2,0x20);
                                            uVar200 = FloatVectorAdd(auVar209._0_8_,0,2);
                                            uVar212 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_angle);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            uVar212 = FloatVectorAdd(uVar198,uVar212,2);
                                            IVar115 = _objc_msgSend((ID)PTR_SteamTube_0038806c,op_10
                                                                   );
                                            dVar206 = (double)VectorSignedToFloat(IVar155,(byte)(
                                                  in_fpscr >> 0x16) & 3);
                                            IVar186 = _objc_msgSend(IVar115,op_72,(int)uVar200,
                                                                    (int)uVar212,(float)dVar206);
                                            IVar155 = *(ID *)(param_1 + iVar87);
                                            goto LAB_00028148;
                                          }
                                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),
                                                                  op_01,&cf_gap);
                                          if ((IVar155 & 0xff) != 0) {
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_x);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            IVar115 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_y);
                                            IVar115 = _objc_msgSend(IVar115,op_03);
                                            IVar186 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_angle);
                                            IVar186 = _objc_msgSend(IVar186,op_03);
                                            auVar210._0_8_ =
                                                 FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_radius);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            uVar213 = auVar209._8_8_;
                                            uVar212 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20
                                                               );
                                            auVar210._0_8_ =
                                                 FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                                            uVar200 = FloatVectorAdd(auVar210._0_8_,0,2);
                                            auVar210._0_8_ = FloatVectorMult(uVar197,uVar212,2,0x20)
                                            ;
                                            uVar202 = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                                            IVar115 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_activeTime);
                                            IVar115 = _objc_msgSend(IVar115,op_04);
                                            auVar209._0_8_ =
                                                 (double)FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,
                                                                   0x20);
                                            auVar209._8_8_ = uVar213;
                                            uVar212 = FixedToFP(CONCAT44(IVar186,IVar186),0,0,0,0x20
                                                               );
                                            uVar213 = FloatVectorMult(uVar197,auVar209._0_8_,2,0x20)
                                            ;
                                            IVar155 = _objc_msgSend(*(ID *)(iVar178 +
                                                                           *(int *)puVar24),op_02,
                                                                    &cf_index);
                                            IVar155 = _objc_msgSend(IVar155,op_03);
                                            IVar186 = _objc_msgSend((ID)PTR_BoxGap_00388070,op_10);
                                            auVar210._0_8_ = CONCAT44(IVar115,(int)uVar213);
                                            IVar115 = _objc_msgSend(IVar186,op_73,(int)uVar200,
                                                                    (int)uVar202,(int)uVar212,
                                                                    (int)uVar213,IVar115);
                                            _objc_msgSend(*(ID *)(param_1 + iVar89),op_23,IVar115,
                                                          IVar155);
                                          }
                                        }
                                        else {
                                          IVar101 = _objc_msgSend((ID)PTR_GameObject_00388014,op_09,
                                                                  0xd9);
                                          *(ID *)(param_1 + iVar175) = IVar101;
                                          _objc_msgSend(IVar101,op_26);
                                          uVar147 = (ushort)(byte)*puVar16;
                                          if (*puVar16 != 0) {
                                            uVar147 = 1;
                                          }
                                          auVar209._8_8_ = uVar194;
                                          auVar209._0_8_ = dVar199;
                                          auVar204 = VectorCopyLong(CONCAT44(CONCAT22(uVar147,
                                                  uVar147),CONCAT22(uVar147,uVar147)),2,1);
                                          auVar9._8_8_ = uVar189;
                                          auVar9._0_8_ = uVar191;
                                          auVar204 = VectorShiftLeft(auVar204,0x1f,0x20,0);
                                          auVar204 = VectorShiftLeft(auVar204,auVar195,4,0);
                                          puVar103 = (undefined8 *)
                                                     (*(int *)(param_1 + iVar175) + *(int *)puVar19)
                                          ;
                                          auVar204 = VectorBitwiseSelect(auVar204,auVar9,auVar209);
                                          *puVar103 = auVar204._0_8_;
                                          puVar103[1] = auVar204._8_8_;
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,10,
                                                        0x3d4ccccd,0,0x90);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,0,
                                                        0x3d4ccccd,1,0);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,1,
                                                        0x3d4ccccd,0,0x4c);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_34,2,
                                                        0x3d4ccccd,0,0x20,0x65,0x66,0x67,0x68,0x69,
                                                        0x6a,0x6b,0x6c,0x6d,0x6e,0x6f,0x70,0x71,0x72
                                                        ,0x73,0x74,0x65,0x66,0x67,0x68,0x69,0x6a,
                                                        0x6b,0x6c,0x6d,0x6e,0x6f,0x70,0x71,0x72,0x73
                                                        ,0x74);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,3,
                                                        0x3d4ccccd,0,0x38);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,4,
                                                        0x3d4ccccd,0,0x75);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,5,
                                                        0x3d4ccccd,0,0x13);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,6,
                                                        0x3d4ccccd,0,0x29);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,7,
                                                        0x3d4ccccd,0,0x20);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,8,
                                                        0x3d4ccccd,0,0x29);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,9,
                                                        0x3d4ccccd,1,0x2d);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_33,0xb,
                                                        0x3d4ccccd,0,0xad);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_34,0xc,
                                                        0x3d4ccccd,0,9,0x38,0x39,0x3a,0x3b,0x3c,0x3d
                                                        ,0x49,0x4a,0x4b);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,9,6,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,4,8,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,10,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,1,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,2,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,3,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,4,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_65,0,0xc,
                                                        0x3d4ccccd);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),puVar65);
                                          IVar101 = _objc_msgSend((ID)PTR_GameObject_00388014,op_09,
                                                                  0xda);
                                          *(ID *)(param_1 + iVar96) = IVar101;
                                          *(undefined1 *)(IVar101 + iVar168) = uVar146;
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_26);
                                          *(undefined1 *)(*(int *)(param_1 + iVar96) + iVar153) = 0;
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_33,0,0x3d4ccccd
                                                        ,0,0);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_33,1,0x3dcccccd
                                                        ,1,0x10);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_33,2,0x3d4ccccd
                                                        ,1,0x19);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_33,3,0x3d4ccccd
                                                        ,0,0x22);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_33,4,0x3d4ccccd
                                                        ,0,0x27);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_34,5,0x3d4ccccd
                                                        ,0,1);
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),op_65,1,0,
                                                        0x3d4ccccd);
                                          IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar96),op_08,3)
                                          ;
                                          *(ID *)(IVar101 + *(int *)puVar58) = param_1;
                                          IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar96),op_08,4)
                                          ;
                                          *(undefined4 *)(IVar101 + *(int *)puVar58) =
                                               *(undefined4 *)(param_1 + iVar149);
                                          IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar96),op_08,1)
                                          ;
                                          *(ID *)(IVar101 + *(int *)puVar58) = param_1;
                                          IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar175),op_08,8
                                                                 );
                                          *(ID *)(IVar101 + *(int *)puVar58) = param_1;
                                          _objc_msgSend(*(ID *)(param_1 + iVar96),puVar65);
                                          IVar101 = _objc_msgSend((ID)PTR_CTRRootController_00387f6c
                                                                  ,op_66);
                                          if (IVar101 == 1) {
                                            _objc_msgSend(*(ID *)(param_1 + iVar154),op_67,param_1,
                                                          puVar69,0,0x3fa66666);
                                            _objc_msgSend((ID)PTR_CTRRootController_00387f6c,op_68,0
                                                         );
                                          }
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_14,0);
                                          IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar175),op_08,0
                                                                 );
                                          *(ID *)(IVar101 + *(int *)puVar58) = param_1;
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_69,8,7);
                                          IVar101 = _objc_msgSend((ID)PTR_Animation_00388018,op_09,
                                                                  0xd9);
                                          *(ID *)(param_1 + iVar110) = IVar101;
                                          *(byte *)(IVar101 + iVar150) = bVar5;
                                          *(undefined1 *)(*(int *)(param_1 + iVar110) + iVar153) = 0
                                          ;
                                          uVar167 = 0x37;
                                          _objc_msgSend(*(ID *)(param_1 + iVar110),op_34,0,
                                                        0x3d4ccccd,0,4,0x36,0x37,0x37,0x37);
                                          auVar210._0_8_ = 0x200000000;
                                          IVar101 = 0;
                                          _objc_msgSend(*(ID *)(param_1 + iVar110),op_70,
                                                        *(undefined4 *)puVar25,
                                                        *(ID *)(param_1 + iVar110),0,0,2,0);
                                          *(undefined4 *)(param_1 + iVar111) = 3;
                                          _objc_msgSend(*(ID *)(param_1 + iVar110),op_26);
                                          _objc_msgSend(*(ID *)(param_1 + iVar175),op_05,
                                                        *(undefined4 *)(param_1 + iVar110));
                                          IVar155 = _objc_msgSend((ID)PTR_Application_00387ed8,
                                                                  puVar68);
                                          IVar155 = _objc_msgSend(IVar155,op_21);
                                          if ((*puVar20 == '\0') || (IVar155 != 0x10)) {
                                            uVar216 = *(undefined4 *)(&DAT_0031628c + IVar155 * 4);
                                          }
                                          else {
                                            uVar216 = 0x165;
                                          }
                                          IVar155 = _objc_msgSend((ID)PTR_Image_00387f1c,op_09,
                                                                  uVar216);
                                          *(ID *)(param_1 + iVar112) = IVar155;
                                          _objc_msgSend(IVar155,puVar65);
                                          _objc_msgSend(*(ID *)(param_1 + iVar112),op_26);
                                          *(undefined1 *)(*(int *)(param_1 + iVar112) + iVar168) =
                                               uVar146;
                                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24)
                                                                  ,op_02,&cf_x);
                                          IVar155 = _objc_msgSend(IVar155,op_03);
                                          uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                          uVar200 = FloatVectorAdd(uVar200,0,2);
                                          uVar216 = (undefined4)uVar200;
                                          *(undefined4 *)(*(int *)(param_1 + iVar112) + iVar171) =
                                               uVar216;
                                          *(undefined4 *)(*(int *)(param_1 + iVar96) + iVar171) =
                                               uVar216;
                                          *(undefined4 *)(*(int *)(param_1 + iVar175) + iVar171) =
                                               uVar216;
                                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24)
                                                                  ,op_02,uVar216,&cf_y);
                                          IVar155 = _objc_msgSend(IVar155,op_03);
                                          uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                          uVar212 = CONCAT44(extraout_s3_03,DAT_0002964c);
                                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                          uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                                          uVar216 = (undefined4)uVar200;
                                          *(undefined4 *)(*(int *)(param_1 + iVar112) + iVar125) =
                                               uVar216;
                                          *(undefined4 *)(*(int *)(param_1 + iVar96) + iVar125) =
                                               uVar216;
                                          *(undefined4 *)(*(int *)(param_1 + iVar175) + iVar125) =
                                               uVar216;
                                          uVar200 = FloatVectorMult(CONCAT44((int)((ulonglong)
                                                                                   uVar200 >> 0x20),
                                                                             *(undefined4 *)
                                                                              (iVar124 +
                                                                              *(int *)(param_1 +
                                                                                      iVar175))),
                                                                    uVar212,2,0x20);
                                          *(int *)(*(int *)(param_1 + iVar175) + iVar123) =
                                               (int)uVar200;
                                          uVar128 = _arc4random();
                                          *(u_int32_t *)(param_1 + iVar114) = (uVar128 & 0xf) + 5;
                                          if (*(char *)(param_1 + iVar180) != '\0') {
                                            IVar155 = _objc_msgSend((ID)PTR_Image_00387f1c,puVar67,
                                                                    0xb4,0);
                                            IVar155 = _objc_msgSend(IVar155,puVar65);
                                            *(ID *)(param_1 + iVar177) = IVar155;
                                            IVar155 = _objc_msgSend((ID)PTR_Image_00387f1c,puVar67,
                                                                    0xb4,0);
                                            IVar155 = _objc_msgSend(IVar155,puVar65);
                                            dVar206 = DAT_00029650;
                                            *(ID *)(param_1 + iVar97) = IVar155;
                                            *(undefined4 *)(IVar155 + iVar122) = 0;
                                            *(undefined4 *)(*(int *)(param_1 + iVar177) + iVar122) =
                                                 0;
                                            bVar6 = *puVar22;
                                            bVar2 = *puVar16;
                                            bVar7 = bVar6 & bVar2;
                                            if ((bVar7 == 0) &&
                                               (dVar206 = 30.0, bVar6 != 0 || bVar2 != 0)) {
                                              dVar206 = DAT_00029658;
                                            }
                                            *(float *)(*(int *)(param_1 + iVar177) + iVar171) =
                                                 (float)((double)*(float *)(*(int *)(param_1 +
                                                                                    iVar175) +
                                                                           iVar171) + dVar206);
                                            dVar206 = DAT_00029660;
                                            if ((bVar7 == 0) &&
                                               (dVar206 = -30.0, bVar6 != 0 || bVar2 != 0)) {
                                              dVar206 = DAT_00029668;
                                            }
                                            *(float *)(*(int *)(param_1 + iVar177) + iVar125) =
                                                 (float)((double)*(float *)(*(int *)(param_1 +
                                                                                    iVar175) +
                                                                           iVar125) + dVar206);
                                            auVar209._0_8_ = -20.0;
                                            if ((bVar7 == 0) &&
                                               (auVar209._0_8_ = -5.0, bVar6 != 0 || bVar2 != 0)) {
                                              auVar209._0_8_ = -10.0;
                                            }
                                            *(float *)(*(int *)(param_1 + iVar97) + iVar171) =
                                                 (float)((double)*(float *)(*(int *)(param_1 +
                                                                                    iVar177) +
                                                                           iVar171) + auVar209._0_8_
                                                        );
                                            fVar116 = *(float *)(*(int *)(param_1 + iVar177) +
                                                                iVar125);
                                            if (bVar7 == 0) {
                                              auVar209._0_8_ = 5.0;
                                              if (bVar2 != 0 || bVar6 != 0) {
                                                auVar209._0_8_ = 10.0;
                                              }
                                              puVar159 = &DAT_00029674;
                                              if (bVar2 != 0 || bVar6 != 0) {
                                                puVar159 = &DAT_00029678;
                                              }
                                              uVar216 = *puVar159;
                                              *(float *)(iVar125 + *(int *)(param_1 + iVar97)) =
                                                   (float)((double)fVar116 + auVar209._0_8_);
                                            }
                                            else {
                                              uVar200 = FloatVectorAdd(CONCAT44(extraout_s1_06,
                                                                                fVar116),
                                                                       0x41a0000041a00000,2);
                                              *(int *)(*(int *)(param_1 + iVar97) + iVar125) =
                                                   (int)uVar200;
                                              uVar216 = DAT_00029670;
                                            }
                                            *(undefined4 *)(*(int *)(param_1 + iVar97) + iVar121) =
                                                 uVar216;
                                            *(undefined4 *)(*(int *)(param_1 + iVar177) + iVar121) =
                                                 uVar216;
                                            *(undefined1 *)(*(int *)(param_1 + iVar97) + iVar120) =
                                                 0;
                                            *(undefined1 *)(*(int *)(param_1 + iVar177) + iVar120) =
                                                 0;
                                            _objc_msgSend(param_1,op_71,uVar216);
                                          }
                                        }
                                        goto LAB_0002a536;
                                      }
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_x);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_y);
                                      IVar115 = _objc_msgSend(IVar115,op_03);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_length);
                                      IVar144 = _objc_msgSend(IVar186,op_03);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_radius);
                                      IVar161 = _objc_msgSend(IVar186,op_04);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_wheel);
                                      IVar145 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_kickable);
                                      IVar179 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_invisible);
                                      IVar130 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_moveLength);
                                      IVar131 = _objc_msgSend(IVar186,op_04);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_moveVertical);
                                      IVar132 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_moveOffset);
                                      IVar133 = _objc_msgSend(IVar186,op_04);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_spider);
                                      IVar134 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_part);
                                      IVar135 = _objc_msgSend(IVar186,op_01,&cf_L);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_gun);
                                      IVar136 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_helicopter);
                                      IVar137 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_hidePath);
                                      IVar138 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_bindBulb);
                                      IVar139 = _objc_msgSend(IVar186,op_01,&cf_true);
                                      IVar186 = _objc_msgSend((ID)PTR_Grab_00388060,op_10);
                                      IVar186 = _objc_msgSend(IVar186,puVar64);
                                      uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                      uVar200 = FloatVectorAdd(uVar200,0,2);
                                      uVar212 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                                      uVar216 = (undefined4)uVar200;
                                      *(undefined4 *)(iVar171 + IVar186) = uVar216;
                                      uVar200 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                      uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                                      *(int *)(iVar125 + IVar186) = (int)uVar200;
                                      uVar146 = (undefined1)IVar145;
                                      if ((IVar145 & 0xff) != 0) {
                                        uVar146 = 1;
                                      }
                                      *(undefined1 *)(IVar186 + *(int *)puVar42) = uVar146;
                                      uVar146 = (undefined1)IVar179;
                                      if ((IVar179 & 0xff) != 0) {
                                        uVar146 = 1;
                                      }
                                      *(undefined1 *)(IVar186 + *(int *)puVar41) = uVar146;
                                      uVar146 = (undefined1)IVar130;
                                      if ((IVar130 & 0xff) != 0) {
                                        uVar146 = 1;
                                      }
                                      *(undefined1 *)(IVar186 + *(int *)puVar40) = uVar146;
                                      uVar146 = (undefined1)IVar137;
                                      if ((IVar137 & 0xff) != 0) {
                                        uVar146 = 1;
                                      }
                                      *(undefined1 *)(IVar186 + *(int *)puVar39) = uVar146;
                                      _objc_msgSend(IVar186,op_58,uVar216,
                                                    (uint)((IVar134 & 0xff) != 0));
                                      _objc_msgSend(IVar186,op_38,iVar178);
                                      uVar212 = FloatVectorMult(uVar197,CONCAT44(IVar133,IVar133),2,
                                                                0x20);
                                      auVar211._8_8_ = auVar209._8_8_;
                                      auVar211._0_8_ =
                                           FloatVectorMult(uVar197,CONCAT44(IVar131,IVar131),2,0x20)
                                      ;
                                      uVar202 = FixedToFP(CONCAT44(IVar144,IVar144),0,0,0,0x20);
                                      uVar202 = FloatVectorMult(uVar197,uVar202,2,0x20);
                                      auVar209 = auVar211;
                                      if ((IVar139 & 0xff) == 0) {
                                        if (*(int *)(param_1 + iVar185) == 2) {
                                          uVar156 = 0;
                                        }
                                        else {
                                          uVar156 = 2;
                                          if ((IVar135 & 0xff) != 0) {
                                            uVar156 = 1;
                                          }
                                        }
                                      }
                                      else {
                                        IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                                op_02,&cf_bulbNumber);
                                        IVar115 = _objc_msgSend(IVar155,op_01,&cf_first);
                                        if ((IVar115 & 0xff) == 0) {
                                          IVar115 = _objc_msgSend(IVar155,op_01,&cf_second);
                                          if ((IVar115 & 0xff) == 0) {
                                            IVar115 = _objc_msgSend(IVar155,op_01,&cf_third);
                                            if ((IVar115 & 0xff) == 0) {
                                              IVar115 = _objc_msgSend(IVar155,op_01,&cf_fourth);
                                              if ((IVar115 & 0xff) == 0) {
                                                IVar155 = _objc_msgSend(IVar155,op_01,&cf_fifth);
                                                if ((IVar155 & 0xff) == 0) {
                                                  FUN_0006462c(&cf_Assert,
                                                                                                                              
                                                  "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m"
                                                  ,0x5d2,"-[GameScene show]");
                                                  uVar156 = 0xffffffff;
                                                }
                                                else {
                                                  uVar156 = 7;
                                                }
                                              }
                                              else {
                                                uVar156 = 6;
                                              }
                                            }
                                            else {
                                              uVar156 = 5;
                                            }
                                          }
                                          else {
                                            uVar156 = 4;
                                          }
                                        }
                                        else {
                                          uVar156 = 3;
                                        }
                                      }
                                      *(undefined4 *)(IVar186 + *(int *)puVar38) = uVar156;
                                      uVar158 = 0;
                                      if (*(int *)(IVar186 + *(int *)puVar35) != 0) {
                                        _objc_msgSend(IVar186,op_59);
                                        uVar158 = IVar138;
                                        if ((IVar138 & 0xff) == 0) {
                                          if (*(int *)(param_1 + iVar91) == 0) {
                                            IVar155 = _objc_msgSend((ID)PTR_PollenDrawer_00388064,
                                                                    op_32);
                                            *(ID *)(param_1 + iVar91) = IVar155;
                                          }
                                          cVar3 = *puVar22;
                                          cVar4 = *puVar16;
                                          IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24)
                                                                  ,op_02,&cf_path);
                                          IVar155 = _objc_msgSend(IVar155,op_17,&cf_R);
                                          uVar156 = 2;
                                          iVar178 = *(int *)puVar35;
                                          iVar140 = *(int *)puVar46;
                                          uVar158 = *(uint *)(*(int *)(IVar186 + iVar178) + iVar140)
                                          ;
                                          if (cVar3 != '\0' || cVar4 != '\0') {
                                            uVar156 = 3;
                                          }
                                          iVar173 = uVar158 - 1;
                                          if (0 < iVar173) {
                                            iVar182 = 0;
                                            do {
                                              if (((IVar155 & 0xff) == 0) ||
                                                 (iVar173 = ___modsi3(iVar182,uVar156), iVar173 == 0
                                                 )) {
                                                _objc_msgSend(*(ID *)(param_1 + iVar91),op_60,
                                                              iVar182,iVar182 + 1,IVar186);
                                                iVar140 = *(int *)puVar46;
                                                iVar178 = *(int *)puVar35;
                                              }
                                              iVar182 = iVar182 + 1;
                                              uVar158 = *(uint *)(*(int *)(IVar186 + iVar178) +
                                                                 iVar140);
                                              iVar173 = uVar158 - 1;
                                            } while (iVar182 < iVar173);
                                          }
                                          if (2 < (int)uVar158) {
                                            uVar158 = _objc_msgSend(*(ID *)(param_1 + iVar91),op_60,
                                                                    0,iVar173,IVar186);
                                          }
                                        }
                                      }
                                      in_fpscr = in_fpscr & 0xfffffff;
                                      uVar213 = FloatVectorMult(uVar197,CONCAT44(IVar161,IVar161),2,
                                                                0x20);
                                      fVar116 = (float)uVar213;
                                      if (fVar116 == -1.0) {
                                        uVar158 = IVar136;
                                      }
                                      if (fVar116 == -1.0 && (uVar158 & 0xff) == 0) {
                                        if ((IVar139 & 0xff) == 0) {
                                          if (*(int *)(param_1 + iVar185) == 2) {
                                            iVar178 = *(int *)(*(int *)(param_1 + iVar92) +
                                                              *(int *)puVar29);
                                          }
                                          else {
                                            if ((IVar135 & 0xff) == 0) {
                                              iVar178 = iVar95;
                                            }
                                            else {
                                              iVar178 = iVar94;
                                            }
                                            iVar178 = *(int *)(*(int *)(param_1 + iVar178) +
                                                              *(int *)puVar29);
                                          }
                                        }
                                        else {
                                          local_3e4 = 0;
                                          uStack_3dc = 0;
                                          local_3f4 = 0;
                                          local_3ec = 0;
                                          IVar155 = *(ID *)(param_1 + iVar88);
                                          IVar101 = _objc_msgSend(IVar155,op_00,&local_3f4,
                                                                  auStack_1a4,0x10);
                                          if (IVar101 == 0) {
                                            iVar178 = 0;
                                          }
                                          else {
                                            iVar178 = 0;
                                            iVar140 = *(int *)local_3ec;
                                            do {
                                              uVar158 = 0;
                                              do {
                                                if (*(int *)local_3ec != iVar140) {
                                                  _objc_enumerationMutation(IVar155);
                                                }
                                                iVar173 = *(int *)(local_3f4._4_4_ + uVar158 * 4);
                                                uVar158 = uVar158 + 1;
                                                if (*(int *)(iVar173 + *(int *)puVar28) ==
                                                    *(int *)(IVar186 + *(int *)puVar38)) {
                                                  iVar178 = *(int *)(iVar173 + *(int *)puVar29);
                                                }
                                              } while (uVar158 < IVar101);
                                              IVar101 = _objc_msgSend(IVar155,op_00,&local_3f4,
                                                                      auStack_1a4,0x10);
                                            } while (IVar101 != 0);
                                          }
                                        }
                                        IVar155 = _objc_msgSend((ID)PTR_Bungee_00388068,op_10);
                                        uVar156 = *(undefined4 *)(*(int *)puVar44 + iVar178);
                                        IVar101 = ((undefined4 *)(*(int *)puVar44 + iVar178))[1];
                                        uVar167 = (undefined4)uVar202;
                                        auVar210._0_8_ = CONCAT44(uVar156,iVar178);
                                        IVar155 = _objc_msgSend(IVar155,op_61,uVar167,0,uVar216,
                                                                (int)uVar200,iVar178,uVar156,IVar101
                                                                ,uVar167);
                                        iVar140 = *(int *)puVar33;
                                        iVar178 = *(int *)(IVar155 + *(int *)puVar32);
                                        uVar216 = *(undefined4 *)(*(int *)puVar44 + iVar178 + 4);
                                        *(undefined4 *)(iVar178 + iVar140) =
                                             *(undefined4 *)(iVar178 + *(int *)puVar44);
                                        *(undefined4 *)(iVar178 + iVar140 + 4) = uVar216;
                                        _objc_msgSend(IVar186,op_62);
                                      }
                                      _objc_msgSend(IVar186,op_63,fVar116);
                                      _objc_msgSend(IVar186,op_64,(int)uVar212,(int)auVar211._0_8_,
                                                    (uint)((IVar132 & 0xff) != 0),(int)uVar212,
                                                    auVar210._0_8_,IVar101,uVar167);
                                      if ((IVar137 & 0xff) != 0) {
                                        *(undefined4 *)
                                         (*(int *)(IVar186 + *(int *)puVar37) + iVar104) =
                                             0x40400000;
                                        *(undefined4 *)
                                         (*(int *)(IVar186 + *(int *)puVar37) + iVar105) =
                                             0x40400000;
                                      }
                                      iVar178 = iVar70;
                                    }
                                    else {
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_x);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      auVar210._0_8_ =
                                           FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      auVar210._0_8_ =
                                           FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_y);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      uVar212 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                      uVar200 = FloatVectorAdd(auVar210._0_8_,0,2);
                                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_size);
                                      IVar155 = _objc_msgSend(IVar155,op_03);
                                      auVar210._0_8_ = FloatVectorMult(uVar197,uVar212,2,0x20);
                                      uVar212 = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                                      IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),
                                                              op_02,&cf_angle);
                                      IVar115 = _objc_msgSend(IVar115,op_03);
                                      auVar210._0_8_ =
                                           VectorSignedToFloat(IVar115,(byte)(in_fpscr >> 0x16) & 3)
                                      ;
                                      IVar115 = _objc_msgSend((ID)PTR_Bouncer_0038805c,puVar66);
                                      IVar155 = _objc_msgSend(IVar115,op_57,(int)uVar200,
                                                              (int)uVar212,IVar155);
                                      IVar186 = _objc_msgSend(IVar155,op_11);
                                      _objc_msgSend(IVar186,op_38,iVar178);
                                      iVar178 = iVar81;
                                    }
                                    IVar155 = *(ID *)(param_1 + iVar178);
                                    goto LAB_00027c6c;
                                  }
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_x);
                                  IVar155 = _objc_msgSend(IVar101,op_03);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_y);
                                  IVar115 = _objc_msgSend(IVar101,op_03);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_radius);
                                  IVar186 = _objc_msgSend(IVar101,op_04);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_angle);
                                  IVar144 = _objc_msgSend(IVar101,op_04);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_grab);
                                  IVar161 = _objc_msgSend(IVar101,op_30);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_bubble);
                                  IVar145 = _objc_msgSend(IVar101,op_30);
                                  IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_bouncer);
                                  IVar179 = _objc_msgSend(IVar101,op_30);
                                  IVar130 = _objc_msgSend((ID)PTR_Ghost_00388050,puVar66);
                                  IVar101 = *(ID *)(param_1 + iVar73);
                                  uVar167 = *(undefined4 *)(param_1 + iVar70);
                                  auVar210._0_8_ = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                                  uVar212 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                  uVar200 = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                                  auVar210._0_8_ = CONCAT44(IVar144,IVar186);
                                  uVar158 = 0;
                                  if ((IVar161 & 0xff) != 0) {
                                    uVar158 = 4;
                                  }
                                  auVar209._0_8_ = (double)FloatVectorMult(uVar197,uVar212,2,0x20);
                                  if ((IVar145 & 0xff) != 0) {
                                    uVar158 = uVar158 | 2;
                                  }
                                  uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                                  if ((IVar179 & 0xff) != 0) {
                                    uVar158 = uVar158 | 8;
                                  }
                                  uVar212 = FloatVectorAdd(auVar209._0_8_,0,2);
                                  IVar155 = _objc_msgSend(IVar130,op_54,(int)uVar212,(int)uVar200,
                                                          uVar158,IVar186,IVar144,IVar101,uVar167,
                                                          *(undefined4 *)(param_1 + iVar81));
                                  IVar186 = _objc_msgSend(IVar155,op_11);
                                  IVar155 = *(ID *)(param_1 + iVar84);
                                }
                                else {
                                  IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_x);
                                  IVar155 = _objc_msgSend(IVar155,op_03);
                                  IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_y);
                                  IVar115 = _objc_msgSend(IVar115,op_03);
                                  IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_size);
                                  IVar144 = _objc_msgSend(IVar186,op_03);
                                  IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_handleAngle);
                                  IVar161 = _objc_msgSend(IVar186,op_03);
                                  IVar186 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                          &cf_oneHandle);
                                  IVar145 = _objc_msgSend(IVar186,op_30);
                                  IVar186 = _objc_msgSend((ID)PTR_RotatedCircle_00388048,puVar63);
                                  auVar210._0_8_ = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                  uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                                  *(undefined1 *)(IVar186 + iVar168) = uVar146;
                                  auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                                  uVar212 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                  pfVar108 = (float *)(IVar186 + iVar125);
                                  uVar200 = FloatVectorAdd(auVar210._0_8_,0,2);
                                  uVar212 = FloatVectorAdd(uVar198,uVar212,2);
                                  pfVar107 = (float *)(IVar186 + iVar171);
                                  auVar210._0_8_ = FixedToFP(CONCAT44(IVar161,IVar161),0,0,0,0x20);
                                  *pfVar107 = (float)uVar200;
                                  *pfVar108 = (float)uVar212;
                                  *(float *)(iVar119 + IVar186) = (float)auVar210._0_8_;
                                  fVar116 = *pfVar107;
                                  uVar200 = FixedToFP(CONCAT44(IVar144,IVar144),0,0,0,0x20);
                                  fVar192 = (float)uVar200;
                                  if ((*puVar22 & *puVar16) == 0) {
                                    fVar8 = fVar192;
                                    if (*puVar22 != 0 || *puVar16 != 0) {
                                      fVar8 = fVar192 + fVar192;
                                    }
                                  }
                                  else {
                                    fVar8 = fVar192 * 4.0;
                                  }
                                  pfVar109 = (float *)(*(int *)puVar49 + IVar186);
                                  pfVar109[1] = *pfVar108;
                                  *pfVar109 = fVar116 - fVar8;
                                  auVar209._0_8_ = (double)fVar192;
                                  fVar116 = *pfVar107;
                                  if ((*puVar22 & *puVar16) == 0) {
                                    if (*puVar22 != 0 || *puVar16 != 0) {
                                      auVar209._0_8_ = auVar209._0_8_ + auVar209._0_8_;
                                    }
                                  }
                                  else {
                                    auVar209._0_8_ = auVar209._0_8_ * 4.0;
                                  }
                                  pfVar109 = (float *)(*(int *)puVar50 + IVar186);
                                  pfVar109[1] = *pfVar108;
                                  dVar206 = ((double)(float)auVar210._0_8_ * DAT_00027ed0) /
                                            DAT_00027ed8;
                                  uVar216 = (undefined4)((ulonglong)dVar206 >> 0x20);
                                  uVar156 = SUB84(dVar206,0);
                                  *pfVar109 = (float)((double)fVar116 + auVar209._0_8_);
                                  iVar178 = *(int *)puVar49;
                                  FUN_0007b5ec(&local_3cc,*(undefined4 *)(IVar186 + iVar178),
                                               *(undefined4 *)(IVar186 + iVar178 + 4),uVar156,
                                               uVar216,*pfVar107);
                                  *(undefined4 *)(IVar186 + iVar178) = local_3cc;
                                  *(undefined4 *)(IVar186 + iVar178 + 4) = local_3c8;
                                  iVar178 = *(int *)puVar50;
                                  auVar210._0_8_ = CONCAT44(*pfVar108,*pfVar107);
                                  FUN_0007b5ec(*pfVar107,&local_3d4,
                                               *(undefined4 *)(IVar186 + iVar178),
                                               *(undefined4 *)(IVar186 + iVar178 + 4),uVar156,
                                               uVar216);
                                  *(undefined4 *)(IVar186 + iVar178) = local_3d4;
                                  *(undefined4 *)(IVar186 + iVar178 + 4) = local_3d0;
                                  _objc_msgSend(IVar186,op_25,fVar192);
                                  _objc_msgSend(IVar186,op_51,IVar145);
                                  IVar155 = *(ID *)(param_1 + iVar83);
                                }
                              }
                              else {
                                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                        &cf_x);
                                IVar155 = _objc_msgSend(IVar155,op_03);
                                IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                        &cf_y);
                                IVar115 = _objc_msgSend(IVar115,op_03);
                                IVar186 = _objc_msgSend((ID)PTR_GameObject_00388014,puVar67,0xd3,0);
                                uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                                auVar209 = *(undefined1 (*) [16])puVar61;
                                uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                                *(undefined8 *)(iVar126 + IVar186) = auVar209._0_8_;
                                ((undefined8 *)(iVar126 + IVar186))[1] = auVar209._8_8_;
                                uVar200 = FloatVectorAdd(uVar200,0,2);
                                uVar212 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                                *(undefined1 *)(IVar186 + iVar168) = uVar146;
                                *(int *)(iVar171 + IVar186) = (int)uVar200;
                                uVar200 = FloatVectorMult(uVar197,uVar212,2,0x20);
                                uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                                *(int *)(iVar125 + IVar186) = (int)uVar200;
                                IVar155 = *(ID *)(param_1 + iVar82);
                              }
                            }
                            else {
                              IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                      &cf_angle);
                              IVar101 = _objc_msgSend(IVar101,op_03);
                              auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                              IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                      &cf_power);
                              IVar101 = _objc_msgSend(IVar101,op_03);
                              uVar200 = auVar209._8_8_;
                              dVar206 = ((double)(float)auVar210._0_8_ * DAT_00027ed0) /
                                        DAT_00027ed8;
                              auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                              FUN_0007b57c(&local_3c4,(int)auVar210._0_8_,0,SUB84(dVar206,0),
                                           (int)((ulonglong)dVar206 >> 0x20));
                              *puVar99 = local_3c4;
                              puVar99[1] = local_3c0;
                              auVar209._0_8_ = (double)CONCAT44(*puVar99,*puVar99);
                              auVar209._8_8_ = uVar200;
                              auVar210._0_8_ =
                                   FloatVectorAdd(CONCAT44(extraout_s1_05,*(undefined4 *)puVar60),
                                                  auVar209._0_8_,2);
                              uVar200 = FloatVectorAdd(CONCAT44(extraout_s3_02,
                                                                *(undefined4 *)(puVar60 + 4)),
                                                       CONCAT44(puVar99[1],puVar99[1]),2);
                              *(int *)puVar60 = (int)auVar210._0_8_;
                              *(int *)(puVar60 + 4) = (int)uVar200;
                              IVar155 = _objc_msgSend((ID)PTR_Snow_00388044,op_10,
                                                      (int)auVar210._0_8_);
                              IVar101 = *(ID *)(puVar60 + 4);
                              auVar210._0_8_ =
                                   CONCAT44(*(undefined4 *)puVar60,*(undefined4 *)puVar18);
                              IVar186 = _objc_msgSend(IVar155,op_48,*(undefined4 *)puVar17,0,0,
                                                      *(undefined4 *)puVar17,*(undefined4 *)puVar18,
                                                      *(undefined4 *)puVar60,IVar101);
                              _objc_msgSend(IVar186,op_49,*(undefined4 *)(param_1 + iVar196));
                              _objc_msgSend(IVar186,op_50,0x14);
                              IVar155 = *(ID *)(param_1 + iVar196);
                              pcVar157 = op_05;
LAB_00027c6c:
                            }
LAB_00028148:
                            _objc_msgSend(IVar155,pcVar157,IVar186);
                            goto LAB_0002a536;
                          }
                          IVar155 = _objc_msgSend((ID)PTR_Sock_0038803c,op_09,0xa9);
                          _objc_msgSend(IVar155,op_36);
                          *(undefined4 *)(IVar155 + iVar104) = 0x3f333333;
                          *(undefined4 *)(IVar155 + iVar105) = 0x3f333333;
                          _objc_msgSend(IVar155,op_26);
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                          IVar115 = _objc_msgSend(IVar115,op_03);
                          uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                          uVar200 = FloatVectorAdd(uVar200,0,2);
                          *(int *)(iVar171 + IVar155) = (int)uVar200;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                  (int)uVar200,&cf_y);
                          IVar115 = _objc_msgSend(IVar115,op_03);
                          uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                          uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                          *(int *)(iVar125 + IVar155) = (int)uVar200;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                  (int)uVar200,&cf_group);
                          IVar115 = _objc_msgSend(IVar115,op_03);
                          dVar206 = DAT_00027670;
                          *(ID *)(IVar155 + *(int *)puVar51) = IVar115;
                          *(byte *)(IVar155 + iVar168) = (byte)uVar113 | (byte)uVar176;
                          dVar205 = 25.0;
                          if (*puVar16 != '\0') {
                            dVar205 = dVar206;
                          }
                          pfVar107 = (float *)(iVar123 + IVar155);
                          auVar209._0_8_ = (double)*pfVar107;
                          *pfVar107 = (float)(auVar209._0_8_ -
                                             ((double)*(float *)(iVar124 + IVar155) * 0.5 - dVar205)
                                             );
                          _objc_msgSend(IVar155,op_27,
                                        (uint)(*(int *)(IVar155 + *(int *)puVar51) != 0));
                          *(undefined4 *)(IVar155 + *(int *)puVar36) = 2;
                          _objc_msgSend(IVar155,op_38,iVar178);
                          uVar200 = FloatVectorAdd(CONCAT44(extraout_s1_03,
                                                            *(undefined4 *)(iVar119 + IVar155)),
                                                   CONCAT44(extraout_s3_00,DAT_00027668),2);
                          *(undefined4 *)(iVar119 + IVar155) = (int)uVar200;
                          if (*(int *)(IVar155 + *(int *)puVar35) != 0) {
                            auVar209._0_8_ = DAT_00027678;
                            pdVar141 = (double *)
                                       (*(int *)(IVar155 + *(int *)puVar35) + *(int *)puVar45);
                            *pdVar141 = *pdVar141 + DAT_00027678;
                          }
                          _objc_msgSend(IVar155,op_45,(int)uVar200);
                          iVar178 = iVar76;
                        }
                        else {
                          IVar155 = _objc_msgSend((ID)PTR_Rocket_00388038,op_09,0xa8);
                          auVar204 = *(undefined1 (*) [16])puVar62;
                          *(undefined8 *)(iVar126 + IVar155) = auVar204._0_8_;
                          ((undefined8 *)(iVar126 + IVar155))[1] = auVar204._8_8_;
                          _objc_msgSend(IVar155,op_26);
                          uVar216 = 4;
                          auVar210._0_8_ = 0x200000001;
                          IVar101 = 3;
                          uVar167 = 0;
                          _objc_msgSend(IVar155,op_44,0x3d4ccccd,0,4,1,2,3,0);
                          puVar159 = &DAT_000266e8;
                          puVar172 = &DAT_000266f0;
                          if (*puVar16 != '\0') {
                            puVar159 = &DAT_000266ec;
                            puVar172 = &DAT_000266f4;
                          }
                          puVar129 = &DAT_000266f8;
                          uVar156 = *puVar172;
                          if (*puVar16 != '\0') {
                            puVar129 = &DAT_000266fc;
                          }
                          uVar193 = *puVar129;
                          puVar129 = (undefined4 *)(IVar155 + *(int *)puVar19);
                          *puVar129 = *puVar159;
                          puVar129[1] = uVar193;
                          puVar129[2] = uVar156;
                          puVar129[3] = uVar156;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,uVar156,
                                                  &cf_x,puVar172,uVar216,auVar210._0_8_,IVar101,
                                                  uVar167);
                          IVar115 = _objc_msgSend(IVar115,op_03);
                          uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                          uVar200 = FloatVectorAdd(uVar200,0,2);
                          *(int *)(iVar171 + IVar155) = (int)uVar200;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                  (int)uVar200,&cf_y);
                          IVar115 = _objc_msgSend(IVar115,op_03);
                          uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                          uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                          uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                          *(int *)(iVar125 + IVar155) = (int)uVar200;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                  (int)uVar200,&cf_angle);
                          IVar115 = _objc_msgSend(IVar115,op_04);
                          uVar200 = FloatVectorAdd(CONCAT44(IVar115,IVar115),
                                                   CONCAT44(extraout_s1_02,DAT_00027668),2);
                          *(int *)(iVar119 + IVar155) = (int)uVar200;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                  (int)uVar200,&cf_impulse);
                          IVar115 = _objc_msgSend(IVar115,op_04);
                          *(ID *)(IVar155 + *(int *)puVar47) = IVar115;
                          IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_time)
                          ;
                          IVar115 = _objc_msgSend(IVar115,op_04);
                          *(ID *)(IVar155 + *(int *)puVar48) = IVar115;
                          _objc_msgSend(IVar155,op_45);
                          *(undefined1 *)(IVar155 + iVar168) = uVar146;
                          iVar178 = iVar75;
                        }
                      }
                      else {
                        IVar155 = _objc_msgSend((ID)PTR_Pump_00388034,op_09,0xa8);
                        _objc_msgSend(IVar155,op_26);
                        uVar216 = 4;
                        auVar210._0_8_ = 0x200000001;
                        IVar101 = 3;
                        uVar167 = 0;
                        _objc_msgSend(IVar155,op_44,0x3d4ccccd,0,4,1,2,3,0);
                        puVar159 = &DAT_000266e8;
                        puVar172 = &DAT_000266f0;
                        if (*puVar16 != '\0') {
                          puVar159 = &DAT_000266ec;
                          puVar172 = &DAT_000266f4;
                        }
                        puVar129 = &DAT_000266f8;
                        uVar156 = *puVar172;
                        if (*puVar16 != '\0') {
                          puVar129 = &DAT_000266fc;
                        }
                        uVar193 = *puVar129;
                        puVar129 = (undefined4 *)(IVar155 + *(int *)puVar19);
                        *puVar129 = *puVar159;
                        puVar129[1] = uVar193;
                        puVar129[2] = uVar156;
                        puVar129[3] = uVar156;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,uVar156,
                                                &cf_x,puVar172,uVar216,auVar210._0_8_,IVar101,
                                                uVar167);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                        uVar200 = FloatVectorAdd(uVar200,0,2);
                        *(int *)(iVar171 + IVar155) = (int)uVar200;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                (int)uVar200,&cf_y);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                        uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                        *(int *)(iVar125 + IVar155) = (int)uVar200;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                (int)uVar200,&cf_angle);
                        IVar115 = _objc_msgSend(IVar115,op_04);
                        uVar200 = FloatVectorAdd(CONCAT44(IVar115,IVar115),
                                                 CONCAT44(extraout_s1_01,DAT_00027668),2);
                        *(int *)(iVar119 + IVar155) = (int)uVar200;
                        _objc_msgSend(IVar155,op_45,(int)uVar200);
                        *(undefined1 *)(IVar155 + iVar168) = uVar146;
                        iVar178 = iVar74;
                      }
LAB_00029c50:
                      _objc_msgSend(*(ID *)(param_1 + iVar178),op,IVar155);
                    }
                    else {
                      IVar155 = _objc_msgSend(*(ID *)(iVar178 + *piVar183),op_40,7);
                      IVar155 = _objc_msgSend(IVar155,op_03);
                      IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_drawing);
                      IVar115 = _objc_msgSend(IVar115,op_03);
                      IVar186 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,op_29,IVar115 - 1);
                      if ((IVar186 == 0) &&
                         (IVar186 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,op_41,IVar115),
                         (IVar186 & 0xff) != 0)) {
                        IVar186 = _objc_msgSend((ID)PTR_Drawing_0038802c,op_10);
                        IVar155 = _objc_msgSend(IVar186,op_42,IVar155 - 1,IVar115 - 1);
                        *(ID *)(IVar155 + *(int *)puVar34) = param_1;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                        uVar200 = FloatVectorAdd(uVar200,0,2);
                        *(int *)(iVar171 + IVar155) = (int)uVar200;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                (int)uVar200,&cf_y);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                        uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                        *(int *)(iVar125 + IVar155) = (int)uVar200;
                        IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                                (int)uVar200,&cf_angle);
                        IVar115 = _objc_msgSend(IVar115,op_03);
                        uVar200 = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                        *(int *)(iVar119 + IVar155) = (int)uVar200;
                        _objc_msgSend(*(ID *)(param_1 + iVar80),op,(int)uVar200,IVar155);
                      }
                    }
                  }
                  else {
                    IVar155 = _objc_msgSend(param_1,op_39,iVar178);
                    if (IVar155 == 0) {
                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *local_4c8),op_40,8);
                      IVar101 = _objc_msgSend(IVar101,op_03);
                      IVar155 = _objc_msgSend((ID)PTR_GameObjectSpecial_00388028,puVar67,0xe3,
                                              IVar101 - 1);
                      auVar204 = *(undefined1 (*) [16])puVar23;
                      *(undefined8 *)(iVar126 + IVar155) = auVar204._0_8_;
                      ((undefined8 *)(iVar126 + IVar155))[1] = auVar204._8_8_;
                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                      IVar101 = _objc_msgSend(IVar101,op_03);
                      auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                      pfVar107 = (float *)(iVar171 + IVar155);
                      auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                      auVar210._0_8_ = FloatVectorAdd(auVar210._0_8_,0,2);
                      *pfVar107 = (float)auVar210._0_8_;
                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                              (float)auVar210._0_8_,&cf_y);
                      IVar101 = _objc_msgSend(IVar101,op_03);
                      auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                      puVar159 = (undefined4 *)(iVar125 + IVar155);
                      auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                      auVar210._0_8_ = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                      *puVar159 = (int)auVar210._0_8_;
                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                              (int)auVar210._0_8_,&cf_angle);
                      IVar101 = _objc_msgSend(IVar101,op_03);
                      auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                      *(undefined4 *)(iVar119 + IVar155) = (int)auVar210._0_8_;
                      IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                              (int)auVar210._0_8_,&cf_special);
                      IVar101 = _objc_msgSend(IVar101,op_03);
                      *(ID *)(IVar155 + GameObjectSpecial::special) = IVar101;
                      _objc_msgSend(IVar155,op_38,iVar178);
                      IVar101 = _objc_msgSend((ID)PTR_Timeline_00387f08,op_10);
                      IVar115 = _objc_msgSend(IVar101,op_12,4);
                      _objc_msgSend(IVar115,op_13,0,4,0,uVar106,uVar152,IVar163,uVar170);
                      _objc_msgSend(IVar115,op_13,0x3f800000,4,0,uVar151,uVar162,uVar169,uVar174);
                      IVar101 = _objc_msgSend(IVar98,op_21);
                      if ((IVar101 == 0) && (IVar101 = _objc_msgSend(IVar98,op_22), IVar101 == 0)) {
                        uVar167 = 0x41200000;
                      }
                      else {
                        uVar167 = 0x40a66666;
                      }
                      _objc_msgSend(IVar115,op_13,uVar167,4,0,uVar13,uVar169,uVar174);
                      auVar210._0_8_ = uVar14;
                      IVar101 = IVar163;
                      uVar167 = uVar170;
                      _objc_msgSend(IVar115,op_13,0x3f000000,4,0,uVar106,uVar152,IVar163,uVar170);
                      _objc_msgSend(IVar155,op_31,IVar115,0);
                      iVar178 = *(int *)(IVar155 + GameObjectSpecial::special);
                      if (iVar178 == 0) {
                        _objc_msgSend(IVar155,op_14,0);
                        iVar178 = *(int *)(IVar155 + GameObjectSpecial::special);
                      }
                      if (iVar178 == 2) {
                        IVar101 = _objc_msgSend((ID)PTR_Timeline_00387f08,op_10);
                        IVar115 = _objc_msgSend(IVar101,op_12,5);
                        _objc_msgSend(IVar115,op_13,0,4,0,uVar106,uVar152,IVar163,uVar170);
                        _objc_msgSend(IVar115,op_13,0x3f000000,4,0,uVar151,uVar162,uVar169,uVar174);
                        _objc_msgSend(IVar115,op_13,0x3f800000,4,0,uVar151,uVar162,uVar169,uVar174);
                        _objc_msgSend(IVar115,op_13,0x3f8ccccd,4,0,uVar151,uVar162,uVar169,uVar174);
                        IVar101 = IVar163;
                        uVar167 = uVar170;
                        _objc_msgSend(IVar115,op_13,0x3f000000,4,0,uVar106,uVar152,IVar163,uVar170);
                        auVar210._0_8_ = FPToFixed(CONCAT44(extraout_s1_07,*pfVar107),0,0,3,0x20);
                        uVar212 = auVar209._8_8_;
                        uVar200 = FPToFixed(CONCAT44(extraout_s3_04,*puVar159),0,0,3,0x20);
                        auVar210._0_8_ = FixedToFP(auVar210._0_8_,0,0,0,0x20);
                        FixedToFP(uVar200,0,0,0,0x20);
                        _objc_msgSend(IVar115,op_13,(int)auVar210._0_8_,0,0,0,(int)auVar210._0_8_);
                        auVar210._0_8_ = FPToFixed(CONCAT44(extraout_s1_08,*pfVar107),0,0,3,0x20);
                        uVar200 = FPToFixed(CONCAT44(extraout_s3_05,*puVar159),0,0,3,0x20);
                        auVar210._0_8_ = FixedToFP(auVar210._0_8_,0,0,0,0x20);
                        FixedToFP(uVar200,0,0,0,0x20);
                        _objc_msgSend(IVar115,op_13,(int)auVar210._0_8_,0x3f000000,0,0,
                                      (int)auVar210._0_8_);
                        auVar210._0_8_ = FPToFixed(CONCAT44(extraout_s1_09,*pfVar107),0,0,3,0x20);
                        uVar200 = FPToFixed(CONCAT44(extraout_s3_06,*puVar159),0,0,3,0x20);
                        auVar210._0_8_ = FixedToFP(auVar210._0_8_,0,0,0,0x20);
                        FixedToFP(uVar200,0,0,0,0x20);
                        _objc_msgSend(IVar115,op_13,(int)auVar210._0_8_,0x3f800000,0,0,
                                      (int)auVar210._0_8_);
                        dVar206 = DAT_0002a518;
                        if ((*puVar22 & *puVar16) == 0) {
                          pdVar141 = (double *)&DAT_0002b380;
                          if (*puVar22 != 0 || *puVar16 != 0) {
                            pdVar141 = (double *)&DAT_0002b388;
                          }
                          dVar206 = *pdVar141;
                        }
                        auVar210._0_8_ =
                             FixedToFP(CONCAT44(extraout_s1_10,
                                                (int)(longlong)((double)*pfVar107 + dVar206)),0,0,0,
                                       0x20);
                        uVar200 = FPToFixed(CONCAT44(extraout_s3_07,*puVar159),0,0,3,0x20);
                        uVar200 = FixedToFP(uVar200,0,0,0,0x20);
                        _objc_msgSend(IVar115,op_13,(int)auVar210._0_8_,0x3f000000,0,2,
                                      (int)auVar210._0_8_,(int)uVar200,IVar101,uVar167);
                        dVar206 = dVar15;
                        if ((*puVar22 & *puVar16) == 0) {
                          pdVar141 = (double *)&DAT_0002b390;
                          if (*puVar22 != 0 || *puVar16 != 0) {
                            pdVar141 = (double *)&DAT_0002b398;
                          }
                          dVar206 = *pdVar141;
                        }
                        auVar209._8_8_ = uVar212;
                        auVar209._0_8_ = dVar206;
                        uVar200 = FixedToFP(CONCAT44(extraout_s1_11,
                                                     (int)(longlong)((double)*pfVar107 + dVar206)),0
                                            ,0,0,0x20);
                        auVar210._0_8_ = FPToFixed(CONCAT44(extraout_s3_08,*puVar159),0,0,3,0x20);
                        auVar210._0_8_ = FixedToFP(auVar210._0_8_,0,0,0,0x20);
                        auVar210._0_8_ = CONCAT44((int)auVar210._0_8_,(int)uVar200);
                        _objc_msgSend(IVar115,op_13,(int)uVar200,0x3f000000,0,3);
                        *(undefined4 *)(IVar115 + *(int *)puVar59) = 2;
                        _objc_msgSend(IVar115,op_24,1);
                        _objc_msgSend(IVar155,op_31,IVar115,1);
                        _objc_msgSend(IVar155,op_14,1);
                        *(undefined4 *)(iVar119 + IVar155) = 0x41200000;
                        iVar178 = iVar78;
LAB_0002a504:
                        IVar115 = *(ID *)(param_1 + iVar178);
                      }
                      else {
                        IVar115 = *(ID *)(param_1 + iVar77);
                      }
                      goto LAB_0002a52e;
                    }
                  }
                }
                else {
                  IVar155 = _objc_msgSend(param_1,op_39,iVar178);
                  if (IVar155 == 0) {
                    IVar101 = _objc_msgSend((ID)PTR_TutorialText_00388024,op_10);
                    IVar155 = _objc_msgSend((ID)PTR_Application_00387ed8,op_28);
                    IVar155 = _objc_msgSend(IVar155,op_15,10);
                    IVar155 = _objc_msgSend(IVar101,op_16,IVar155);
                    *(undefined4 *)(IVar155 + iVar126) = 0x3f800000;
                    *(undefined4 *)(IVar155 + iVar126 + 4) = 0x3f800000;
                    *(undefined4 *)(IVar155 + iVar126 + 8) = 0x3f800000;
                    *(undefined4 *)(IVar155 + iVar126 + 0xc) = 0x3f666666;
                    IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                    IVar101 = _objc_msgSend(IVar101,op_03);
                    auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                    auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                    auVar210._0_8_ = FloatVectorAdd(auVar210._0_8_,0,2);
                    *(int *)(IVar155 + iVar171) = (int)auVar210._0_8_;
                    IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                            (int)auVar210._0_8_,&cf_y);
                    IVar101 = _objc_msgSend(IVar101,op_03);
                    auVar210._0_8_ = FixedToFP(CONCAT44(IVar101,IVar101),0,0,0,0x20);
                    auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                    auVar210._0_8_ = FloatVectorAdd(uVar198,auVar210._0_8_,2);
                    *(int *)(IVar155 + iVar125) = (int)auVar210._0_8_;
                    IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,
                                            (int)auVar210._0_8_,&cf_special);
                    IVar101 = _objc_msgSend(IVar101,op_03);
                    *(ID *)(IVar155 + TutorialText::special) = IVar101;
                    _objc_msgSend(IVar155,op_18,uVar113);
                    IVar101 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_text);
                    IVar115 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_width);
                    IVar115 = _objc_msgSend(IVar115,op_03);
                    auVar210._0_8_ = FixedToFP(CONCAT44(IVar115,IVar115),0,0,0,0x20);
                    auVar210._0_8_ = FloatVectorMult(uVar197,auVar210._0_8_,2,0x20);
                    _objc_msgSend(IVar155,op_19,IVar101,(int)auVar210._0_8_);
                    auVar204 = *(undefined1 (*) [16])puVar23;
                    *(undefined8 *)(iVar126 + IVar155) = auVar204._0_8_;
                    ((undefined8 *)(iVar126 + IVar155))[1] = auVar204._8_8_;
                    IVar101 = _objc_msgSend((ID)PTR_Timeline_00387f08,op_10);
                    IVar115 = _objc_msgSend(IVar101,op_12,4);
                    _objc_msgSend(IVar115,op_13,0,4,0,uVar106,uVar152,IVar163,uVar170);
                    _objc_msgSend(IVar115,op_13,0x3f800000,4,0,uVar151,uVar162,uVar169,uVar174);
                    IVar101 = _objc_msgSend(IVar98,op_21);
                    if ((IVar101 == 0) && (IVar101 = _objc_msgSend(IVar98,op_22), IVar101 == 0)) {
                      uVar167 = 0x41200000;
                    }
                    else {
                      uVar167 = 0x40a00000;
                    }
                    _objc_msgSend(IVar115,op_13,uVar167,4,0,uVar11,uVar169,uVar174);
                    auVar210._0_8_ = uVar12;
                    IVar101 = IVar163;
                    uVar167 = uVar170;
                    _objc_msgSend(IVar115,op_13,0x3f000000,4,0,uVar106,uVar152,IVar163,uVar170);
                    _objc_msgSend(IVar155,op_31,IVar115,0);
                    if (*(int *)(IVar155 + TutorialText::special) == 0) {
                      _objc_msgSend(IVar155,op_14,0);
                    }
                    IVar115 = *(ID *)(param_1 + iVar79);
LAB_0002a52e:
                    _objc_msgSend(IVar115,op,IVar155);
                  }
                }
              }
              else {
                IVar155 = _objc_msgSend((ID)PTR_GameScene_00387f78,op_35,param_1);
                *(ID *)(param_1 + iVar142) = IVar155;
                *(undefined1 *)(IVar155 + iVar153) = 0;
                *(undefined1 *)(*(int *)(param_1 + iVar142) + iVar118) = 0;
                _objc_msgSend(param_1,op_05,*(undefined4 *)(param_1 + iVar142));
                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,&cf_x);
                IVar155 = _objc_msgSend(IVar155,op_03);
                uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                uVar200 = FloatVectorAdd(uVar200,0,2);
                *(int *)(*(int *)(param_1 + iVar142) + iVar171) = (int)uVar200;
                IVar155 = _objc_msgSend(*(ID *)(iVar178 + *(int *)puVar24),op_02,(int)uVar200,&cf_y)
                ;
                IVar155 = _objc_msgSend(IVar155,op_03);
                uVar200 = FixedToFP(CONCAT44(IVar155,IVar155),0,0,0,0x20);
                uVar200 = FloatVectorMult(uVar197,uVar200,2,0x20);
                uVar200 = FloatVectorAdd(uVar198,uVar200,2);
                *(int *)(*(int *)(param_1 + iVar142) + iVar125) = (int)uVar200;
                *(undefined1 *)(*(int *)(param_1 + iVar142) + iVar168) = uVar146;
              }
LAB_0002a536:
              uVar181 = uVar181 + 1;
              piVar183 = local_4c8;
            } while (uVar181 < local_4c4);
            local_4c4 = _objc_msgSend(IVar102,op_00,&local_3bc,auStack_164,0x10);
          } while (local_4c4 != 0);
        }
        uVar165 = uVar165 + 1;
      } while (uVar165 < local_66c);
      local_66c = _objc_msgSend(IVar100,op_00,&local_39c,auStack_124,0x10);
      dVar206 = dVar199;
    } while (local_66c != 0);
  }
  uVar176 = 0;
  iVar196 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar183 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar167 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_404 = 0;
  local_414 = 0;
  IVar100 = *(ID *)(param_1 + iVar83);
  iStack_410 = iVar196;
  local_40c = piVar183;
  uStack_408 = uVar167;
  iStack_400 = iVar196;
  piStack_3fc = piVar183;
  uStack_3f8 = uVar167;
  IVar101 = _objc_msgSend(IVar100,op_00,&local_414,auStack_1e4,0x10);
  puVar29 = PTR_operating_00320c30;
  puVar21 = PTR_circlesArray_00320c1c;
  if (IVar101 != 0) {
    iVar184 = *local_40c;
    do {
      uVar165 = 0;
      do {
        if (*local_40c != iVar184) {
          _objc_enumerationMutation(IVar100);
        }
        iVar142 = *(int *)(iStack_410 + uVar165 * 4);
        uVar165 = uVar165 + 1;
        *(undefined4 *)(iVar142 + *(int *)puVar29) = 0xffffffff;
        *(undefined4 *)(iVar142 + *(int *)puVar21) = *(undefined4 *)(param_1 + iVar83);
      } while (uVar165 < IVar101);
      IVar101 = _objc_msgSend(IVar100,op_00,&local_414,auStack_1e4,0x10);
    } while (IVar101 != 0);
  }
  _objc_msgSend(param_1,PTR_s_startCamera_00382a94);
  *(undefined4 *)(param_1 + tummyTeasers) = 0;
  *(undefined4 *)(param_1 + starsCollected) = 0;
  *(undefined4 *)(param_1 + candyBubble) = 0;
  *(undefined4 *)(param_1 + candyBubbleL) = 0;
  *(undefined4 *)(param_1 + candyBubbleR) = 0;
  *(undefined1 *)(param_1 + mouthOpen) = 0;
  *(bool *)(param_1 + noCandy) = *(int *)(param_1 + iVar185) != 2;
  *(undefined1 *)(param_1 + noCandyL) = 0;
  *(undefined1 *)(param_1 + noCandyR) = 0;
  *(undefined1 *)(param_1 + noLightBulbs) = 0;
  puVar21 = PTR_s_playTimeline__00382318;
  _objc_msgSend(*(ID *)(param_1 + blink),PTR_s_playTimeline__00382318,0);
  *(undefined1 *)(param_1 + spiderTookCandy) = 0;
  *(undefined4 *)(param_1 + time) = 0;
  *(undefined4 *)(param_1 + score) = 0;
  *(undefined4 *)(param_1 + dimTime) = 0;
  *(undefined4 *)(param_1 + ropesCutAtOnce) = 0;
  *(undefined4 *)(param_1 + ropeAtOnceTimer) = 0;
  _objc_msgSend(param_1,PTR_s_forceSPUsingIfNeeded_00382600);
  uVar113 = 0;
  _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_callObject_Selector_Param_afterD_00382a78,param_1,
                PTR_s_doCandyBlink_00382a98,0,0x3f800000);
  puVar19 = PTR_CTRPreferences_00387f18;
  puVar29 = PTR_s_getPack_003824ac;
  IVar100 = _objc_msgSend(IVar98,PTR_s_getPack_003824ac);
  IVar100 = _objc_msgSend((ID)puVar19,PTR_s_isTrialPack__003826f8,IVar100);
  puVar60 = PTR_Text_00387f10;
  puVar19 = PTR__OBJC_CLASS___NSString_00387f00;
  if ((IVar100 & 0xff) == 0) {
    IVar100 = _objc_msgSend(IVar98,puVar29);
    IVar101 = _objc_msgSend(IVar98,PTR_s_getLevel_003824b0);
    iVar184 = IVar101 + 1;
    IVar100 = _objc_msgSend((ID)puVar19,PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar100 + 1,
                            iVar184);
    puVar19 = PTR_s_createWithFont_andString__00382630;
    IVar100 = _objc_msgSend((ID)puVar60,PTR_s_createWithFont_andString__00382630,9,IVar100);
    bVar6 = (byte)uVar148 | (byte)*(undefined4 *)PTR_DAT_00320934;
    *(byte *)(IVar100 + iVar168) = bVar6;
    puVar60 = PTR_Text_00387f10;
    IVar101 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,"perpowers");
    IVar101 = _objc_msgSend((ID)puVar60,puVar19,9,IVar101);
    *(byte *)(IVar101 + iVar168) = bVar6;
    uVar148 = 0x40a00000;
    *(byte *)(IVar101 + iVar150) = bVar5;
    puVar19 = PTR_DAT_00320924;
    fVar116 = 10.0;
    bVar5 = *puVar16;
    if (bVar5 != 0) {
      uVar148 = 0x41200000;
    }
    *(undefined4 *)(iVar171 + IVar100) = uVar148;
    if (bVar5 != 0) {
      fVar116 = 20.0;
    }
    iVar142 = *(int *)PTR_y_00320968;
    *(float *)(IVar100 + iVar142) = *(float *)puVar19 + fVar116;
    bVar6 = *puVar22;
    if ((bVar6 & bVar5) == 0) {
      uVar148 = 0x41f00000;
      if (bVar5 != 0 || bVar6 != 0) {
        uVar148 = DAT_0002ac38;
      }
    }
    else {
      uVar148 = DAT_0002ac34;
    }
    *(undefined4 *)(IVar101 + iVar142) = uVar148;
    *(float *)(*(int *)PTR_rotationCenterX_003209c4 + IVar101) =
         *(float *)(*(int *)PTR_rotationCenterX_003209c4 + IVar101) +
         *(float *)(iVar164 + IVar101) * -0.5;
    *(undefined4 *)(IVar101 + iVar104) = 0x3f333333;
    *(undefined4 *)(IVar101 + iVar105) = 0x3f333333;
    _objc_msgSend(IVar100,op_05,IVar101,(uint)bVar6,iVar184);
    IVar101 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
    IVar101 = _objc_msgSend(IVar101,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
    _objc_msgSend(IVar101,op_13,0,4,0,uVar106,uVar152,IVar163,uVar170);
    _objc_msgSend(IVar101,op_13,0x3f000000,4,0,uVar106,uVar152,IVar163,uVar170);
    _objc_msgSend(IVar101,op_13,0x3f000000,4,0,uVar151,uVar162,uVar169,uVar174);
    _objc_msgSend(IVar101,op_13,0x3f800000,4,0,uVar151,uVar162,uVar169,uVar174);
    uVar113 = 0;
    _objc_msgSend(IVar101,op_13,0x3f000000,4,0,uVar106,uVar152,IVar163,uVar170);
    _objc_msgSend(IVar100,PTR_s_addTimeline_withID__0038292c,IVar101,0);
    _objc_msgSend(IVar100,puVar21,0);
    _objc_msgSend(IVar101,PTR_s_setDelegate__00382240,*(undefined4 *)(param_1 + iVar160));
    _objc_msgSend(*(ID *)(param_1 + iVar160),op_05,IVar100);
  }
  iVar142 = 0;
  iVar160 = prevStartPos + param_1;
  iVar184 = startPos + param_1;
  puVar143 = (undefined1 *)(dragging + param_1);
  do {
    *puVar143 = 0;
    *(undefined4 *)(iVar160 + iVar142) = 0;
    *(undefined4 *)(iVar160 + iVar142 + 4) = 0;
    iVar185 = iVar184 + iVar142;
    *(undefined4 *)(iVar184 + iVar142) = 0;
    iVar142 = iVar142 + 8;
    *(undefined4 *)(iVar185 + 4) = 0;
    puVar21 = PTR_CTRPreferences_00387f18;
    puVar143 = puVar143 + 1;
  } while (iVar142 != 0x28);
  IVar100 = _objc_msgSend(IVar98,puVar29,iVar184,0x28,uVar113);
  puVar19 = PTR_s_getLevel_003824b0;
  IVar101 = _objc_msgSend(IVar98,PTR_s_getLevel_003824b0);
  IVar100 = _objc_msgSend((ID)puVar21,PTR_s_getAttemptsForPack_Level__00382a9c,IVar100,IVar101);
  puVar21 = PTR_CTRPreferences_00387f18;
  IVar101 = _objc_msgSend(IVar98,puVar29);
  IVar98 = _objc_msgSend(IVar98,puVar19);
  _objc_msgSend((ID)puVar21,PTR_s_setAttempts_ForPack_Level__00382aa0,IVar100 + 1,IVar101,IVar98);
  *(undefined4 *)(param_1 + ropesCutFromLevelStart) = 0;
  IVar98 = _objc_msgSend((ID)PTR_AntimagnetFlash_00388074,puVar66);
  if ((*puVar22 & *puVar16) == 0) {
    dVar199 = 30.0;
    if (*puVar22 != 0 || *puVar16 != 0) {
      dVar199 = DAT_0002ac48;
    }
  }
  else {
    dVar199 = DAT_0002ac40;
  }
  IVar98 = _objc_msgSend(IVar98,PTR_s_initWithCasterPosition_PulsePosi_00382aa4,
                         *(undefined4 *)(*(int *)(param_1 + target) + iVar171),
                         (float)((double)*(float *)(*(int *)PTR_y_00320968 +
                                                   *(int *)(param_1 + target)) - dVar199),0xbf800000
                         ,0xbf800000);
  *(ID *)(param_1 + antimagnetFlash) = IVar98;
  IVar98 = _objc_msgSend((ID)PTR_BounceFlash_00388078,puVar66);
  IVar98 = _objc_msgSend(IVar98,PTR_s_initWithCandyBlink_andTimelineIn_00382aa8,
                         *(undefined4 *)(param_1 + iVar93),1);
  *(ID *)(param_1 + bounceFlash) = IVar98;
  IVar98 = _objc_msgSend((ID)PTR_SuperpowerTip_0038807c,puVar66);
  IVar98 = _objc_msgSend(IVar98,puVar64);
  *(ID *)(param_1 + superpowerTip) = IVar98;
  *(undefined1 *)(param_1 + blueStarCollected) = 0;
  puVar16 = PTR_s_count_00382254;
  IVar98 = _objc_msgSend(*(ID *)(param_1 + iVar85),PTR_s_count_00382254);
  if (0 < (int)IVar98) {
    IVar98 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
    IVar100 = _objc_msgSend(*(ID *)(param_1 + iVar85),puVar16);
    puVar29 = PTR_s_initWithCapacity__003827c0;
    IVar98 = _objc_msgSend(IVar98,PTR_s_initWithCapacity__003827c0,IVar100);
    IVar100 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
    IVar101 = _objc_msgSend(*(ID *)(param_1 + iVar85),puVar16);
    IVar100 = _objc_msgSend(IVar100,puVar29,IVar101);
    IVar101 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
    IVar102 = _objc_msgSend(*(ID *)(param_1 + iVar85),puVar16);
    IVar101 = _objc_msgSend(IVar101,puVar29,IVar102);
    IVar102 = _objc_msgSend((ID)PTR__OBJC_CLASS___NSArray_00387fd8,puVar66);
    IVar102 = _objc_msgSend(IVar102,PTR_s_initWithObjects__00382aac,IVar98,IVar100,IVar101,0);
    IVar163 = *(ID *)(param_1 + iVar85);
    local_434 = uVar176;
    iStack_430 = iVar196;
    local_42c = piVar183;
    uStack_428 = uVar167;
    local_424 = uVar176;
    iStack_420 = iVar196;
    piStack_41c = piVar183;
    uStack_418 = uVar167;
    IVar155 = _objc_msgSend(IVar163,op_00,&local_434,auStack_224,0x10);
    puVar60 = PTR_s_isActive_00382ab4;
    puVar19 = PTR_s_isManual_00382ab0;
    puVar21 = PTR_s_addObject__00382160;
    if (IVar155 != 0) {
      iVar160 = *local_42c;
      do {
        uVar165 = 0;
        do {
          if (*local_42c != iVar160) {
            _objc_enumerationMutation(IVar163);
          }
          IVar186 = *(ID *)(iStack_430 + uVar165 * 4);
          IVar115 = _objc_msgSend(IVar186,puVar19);
          if (IVar115 == 0) {
            IVar115 = IVar98;
          }
          else {
            IVar115 = _objc_msgSend(IVar186,puVar60);
            if (IVar115 == 1) {
              IVar115 = IVar100;
            }
            else {
              IVar115 = IVar101;
            }
          }
          _objc_msgSend(IVar115,puVar21,IVar186);
          uVar165 = uVar165 + 1;
        } while (uVar165 < IVar155);
        IVar155 = _objc_msgSend(IVar163,op_00,&local_434,auStack_224,0x10);
      } while (IVar155 != 0);
    }
    _objc_msgSend(*(ID *)(param_1 + iVar85),PTR_s_removeAllObjects_00382918);
    local_454 = uVar176;
    iStack_450 = iVar196;
    local_44c = piVar183;
    uStack_448 = uVar167;
    local_444 = uVar176;
    iStack_440 = iVar196;
    piStack_43c = piVar183;
    uStack_438 = uVar167;
    local_4c4 = _objc_msgSend(IVar102,op_00,&local_454,auStack_264,0x10);
    puVar21 = PTR_s_addObject__00382160;
    if (local_4c4 != 0) {
      iVar160 = *local_44c;
      do {
        uVar165 = 0;
        do {
          if (*local_44c != iVar160) {
            _objc_enumerationMutation(IVar102);
          }
          IVar155 = *(ID *)(iStack_450 + uVar165 * 4);
          local_474 = uVar176;
          iStack_470 = iVar196;
          local_46c = piVar183;
          uStack_468 = uVar167;
          local_464 = uVar176;
          iStack_460 = iVar196;
          piStack_45c = piVar183;
          uStack_458 = uVar167;
          IVar163 = _objc_msgSend(IVar155,op_00,&local_474,auStack_2a4,0x10);
          if (IVar163 != 0) {
            iVar184 = *local_46c;
            do {
              uVar181 = 0;
              do {
                if (*local_46c != iVar184) {
                  _objc_enumerationMutation(IVar155);
                }
                _objc_msgSend(*(ID *)(param_1 + iVar85),puVar21,
                              *(undefined4 *)(iStack_470 + uVar181 * 4));
                uVar181 = uVar181 + 1;
              } while (uVar181 < IVar163);
              IVar163 = _objc_msgSend(IVar155,op_00,&local_474,auStack_2a4,0x10);
            } while (IVar163 != 0);
          }
          uVar165 = uVar165 + 1;
        } while (uVar165 < local_4c4);
        local_4c4 = _objc_msgSend(IVar102,op_00,&local_454,auStack_264,0x10);
      } while (local_4c4 != 0);
    }
    IVar163 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,puVar66);
    IVar163 = _objc_msgSend(IVar163,puVar29,0x10);
    IVar155 = _objc_msgSend(*(ID *)(param_1 + iVar85),puVar16);
    puVar68 = PTR_s_isMemberOfClass__00382ad0;
    puVar67 = PTR_s_bindObject__00382acc;
    puVar66 = PTR_s_collidesWithCircle_radius__00382ac8;
    puVar65 = PTR_s_collisionRadius_00382ac4;
    puVar64 = PTR_s_bindPoint_00382ac0;
    puVar63 = PTR_s_getObjectIndex__00382abc;
    puVar60 = PTR_s_allValues_00382ab8;
    puVar19 = PTR_s_objectAtIndex__00382410;
    puVar29 = PTR_s_class_00382398;
    puVar21 = PTR_s_addObject__00382160;
    puVar16 = PTR_withoutShadow_00320b08;
    if (0 < (int)IVar155) {
      uVar194 = CONCAT44((int)((ulonglong)dVar206 >> 0x20),DAT_0002b3a0);
      do {
        IVar155 = IVar155 - 1;
        IVar115 = _objc_msgSend(*(ID *)(param_1 + iVar85),puVar19);
        local_494 = uVar176;
        iStack_490 = iVar196;
        local_48c = piVar183;
        uStack_488 = uVar167;
        local_484 = uVar176;
        iStack_480 = iVar196;
        piStack_47c = piVar183;
        uStack_478 = uVar167;
        IVar186 = _objc_msgSend(*(ID *)(param_1 + iVar90),puVar60);
        local_4f0 = _objc_msgSend(IVar186,op_00,&local_494,auStack_2e4,0x10);
        if (local_4f0 != 0) {
          iVar160 = *local_48c;
          do {
            uVar165 = 0;
            do {
              if (*local_48c != iVar160) {
                _objc_enumerationMutation(IVar186);
              }
              IVar161 = *(ID *)(iStack_490 + uVar165 * 4);
              local_4b4 = uVar176;
              iStack_4b0 = iVar196;
              local_4ac = piVar183;
              uStack_4a8 = uVar167;
              local_4a4 = uVar176;
              iStack_4a0 = iVar196;
              piStack_49c = piVar183;
              uStack_498 = uVar167;
              IVar144 = _objc_msgSend(IVar161,op_00,&local_4b4,auStack_324,0x10);
              if (IVar144 != 0) {
                iVar184 = *local_4ac;
                do {
                  uVar181 = 0;
                  do {
                    if (*local_4ac != iVar184) {
                      _objc_enumerationMutation(IVar161);
                    }
                    IVar179 = *(ID *)(iStack_4b0 + uVar181 * 4);
                    IVar145 = _objc_msgSend(IVar163,puVar63,IVar179);
                    if (IVar145 == 0xffffffff) {
                      if (IVar179 == 0) {
                        local_4b8 = 0;
                        local_4bc = 0;
                      }
                      else {
                        _objc_msgSend_stret((undefined *)&local_4bc,IVar179,puVar64);
                      }
                      IVar145 = _objc_msgSend(IVar179,puVar65);
                      uVar191 = FloatVectorMult(CONCAT44(IVar145,IVar145),uVar194,2,0x20);
                      IVar145 = _objc_msgSend(IVar115,puVar66,(int)uVar191,local_4bc,local_4b8,
                                              (int)uVar191);
                      if (IVar145 == 1) {
                        _objc_msgSend(IVar115,puVar67,IVar179);
                        _objc_msgSend(IVar163,puVar21,IVar179);
                        IVar145 = _objc_msgSend((ID)PTR_Bubble_00388030,puVar29);
                        IVar145 = _objc_msgSend(IVar179,puVar68,IVar145);
                        bVar187 = (IVar145 & 0xff) != 0;
                        uVar146 = extraout_r1;
                        if (bVar187) {
                          IVar145 = *(ID *)puVar16;
                          uVar146 = 1;
                        }
                        if (bVar187) {
                          *(undefined1 *)(IVar179 + IVar145) = uVar146;
                        }
                      }
                    }
                    uVar181 = uVar181 + 1;
                  } while (uVar181 < IVar144);
                  IVar144 = _objc_msgSend(IVar161,op_00,&local_4b4,auStack_324,0x10);
                } while (IVar144 != 0);
              }
              uVar165 = uVar165 + 1;
            } while (uVar165 < local_4f0);
            local_4f0 = _objc_msgSend(IVar186,op_00,&local_494,auStack_2e4,0x10);
          } while (local_4f0 != 0);
        }
      } while (0 < (int)IVar155);
    }
    puVar16 = PTR_s_release_00382168;
    _objc_msgSend(IVar98,PTR_s_release_00382168);
    _objc_msgSend(IVar100,puVar16);
    _objc_msgSend(IVar101,puVar16);
    _objc_msgSend(IVar102,puVar16);
    _objc_msgSend(IVar163,puVar16);
  }
  iVar196 = gameSceneDelegate;
  puVar16 = PTR_s_levelReload_00382ad4;
  if ((*(ID *)(param_1 + gameSceneDelegate) != 0) &&
     (IVar98 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_respondsToSelector__00382ad8
                             ,PTR_s_levelReload_00382ad4), (IVar98 & 0xff) != 0)) {
    _objc_msgSend(*(ID *)(param_1 + iVar196),puVar16);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene startCamera] @ 0x2b3a5 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::startCamera(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  float fVar9;
  float *pfVar10;
  undefined8 in_d0;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  float fVar14;
  undefined8 in_d2;
  undefined8 unaff_d8;
  float fVar15;
  undefined8 unaff_d9;
  undefined4 uVar16;
  undefined8 unaff_d10;
  undefined8 unaff_d11;
  undefined4 uVar17;
  undefined8 unaff_d12;
  undefined4 uVar18;
  undefined8 unaff_d13;
  undefined8 uVar19;
  undefined8 uVar20;
  
  puVar2 = PTR_s_moveToX_Y_Immediate__00382adc;
  puVar1 = PTR_DAT_00320928;
  pfVar10 = (float *)(param_1 + mapWidth);
  if ((*pfVar10 <= *(float *)PTR_DAT_00320928) &&
     (*(float *)(param_1 + mapHeight) <= *(float *)PTR_DAT_00320924)) {
    *(undefined1 *)(param_1 + ignoreTouches) = 0;
    _objc_msgSend(*(ID *)(param_1 + camera),puVar2,0,0,1);
    return;
  }
  *(undefined1 *)(param_1 + ignoreTouches) = 1;
  iVar4 = camera;
  puVar3 = PTR_type_00320b38;
  *(undefined1 *)(param_1 + fastenCamera) = 0;
  puVar2 = PTR_speed_00320b34;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + *(int *)puVar3) = 0;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + *(int *)puVar2) = 0x41200000;
  *(undefined4 *)(param_1 + cameraMoveMode) = 0;
  if (*(int *)(param_1 + twoParts) == 2) {
    piVar5 = &candy;
  }
  else {
    piVar5 = &candyL;
  }
  uVar20 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),*(float *)puVar1);
  fVar15 = *pfVar10;
  uVar11 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),fVar15);
  iVar6 = *(int *)(*(int *)(param_1 + *piVar5) + *(int *)PTR_matPoint_00320ad8);
  iVar8 = *(int *)PTR_pos_00320bdc;
  if (fVar15 <= *(float *)puVar1) {
    if (*(float *)(iVar8 + iVar6 + 4) <= *(float *)(mapHeight + param_1) * 0.5) {
      uVar12 = 0;
      uVar13 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d0 >> 0x20),
                                       *(float *)(mapHeight + param_1)),
                              CONCAT44((int)((ulonglong)in_d2 >> 0x20),
                                       *(undefined4 *)PTR_DAT_00320924),2,0x20);
      uVar7 = (undefined4)uVar13;
      goto LAB_0002b59e;
    }
  }
  else if (*(float *)(iVar6 + iVar8) <= fVar15 * 0.5) {
    uVar13 = FloatVectorSub(uVar11,uVar20,2,0x20);
    uVar12 = (undefined4)uVar13;
    uVar7 = 0;
    goto LAB_0002b59e;
  }
  uVar7 = 0;
  uVar12 = 0;
LAB_0002b59e:
  uVar18 = *(undefined4 *)(iVar6 + iVar8);
  uVar16 = ((undefined4 *)(iVar6 + iVar8))[1];
  uVar19 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),*(undefined4 *)PTR_DAT_00320924);
  uVar17 = *(undefined4 *)(mapHeight + param_1);
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_moveToX_Y_Immediate__00382adc,uVar12,uVar7,1);
  uVar11 = FloatVectorSub(uVar11,uVar20,2,0x20);
  uVar13 = FloatVectorSub(CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),uVar17),uVar19,2,0x20);
  uVar20 = FloatVectorMult(uVar20,0x3f0000003f000000,2,0x20);
  uVar19 = FloatVectorMult(uVar19,0x3f0000003f000000,2,0x20);
  uVar20 = FloatVectorSub(CONCAT44((int)((ulonglong)unaff_d13 >> 0x20),uVar18),uVar20,2,0x20);
  fVar15 = (float)uVar11;
  if ((float)uVar20 < (float)uVar11) {
    fVar15 = (float)uVar20;
  }
  uVar20 = FloatVectorSub(CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),uVar16),uVar19,2,0x20);
  fVar14 = (float)uVar13;
  if ((float)uVar20 < (float)uVar13) {
    fVar14 = (float)uVar20;
  }
  fVar9 = 0.0;
  if (0.0 < fVar15) {
    fVar9 = fVar15;
  }
  fVar15 = 0.0;
  if (0.0 < fVar14) {
    fVar15 = fVar14;
  }
  uVar7 = FUN_0007b54c(*(undefined4 *)(*(int *)(param_1 + iVar4) + *(int *)PTR_pos_00320b30),
                       *(undefined4 *)(*(int *)(param_1 + iVar4) + *(int *)PTR_pos_00320b30 + 4),
                       fVar9,fVar15);
  *(undefined4 *)(param_1 + initialCameraToStarDistance) = uVar7;
  return;
}



// ===== -[GameScene doCandyBlink] @ 0x2b685 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::doCandyBlink(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + candyBlink),PTR_s_playTimeline__00382318,0);
  return;
}



// ===== -[GameScene startTargetExAnims] @ 0x2b6a5 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::startTargetExAnims(ID param_1,SEL param_2)

{
  return;
}



// ===== -[GameScene stopTargetExAnims] @ 0x2b6a9 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::stopTargetExAnims(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  ID IVar3;
  
  iVar2 = *(int *)PTR_visible_003209d4;
  if (*(char *)(*(int *)(param_1 + target) + iVar2) != '\0') {
    return;
  }
  *(undefined1 *)(*(int *)(param_1 + target) + iVar2) = 1;
  iVar1 = targetex;
  *(undefined1 *)(*(int *)(param_1 + targetex) + iVar2) = 0;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_getCurrentTimeline_003829e4);
  if (IVar3 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar1),PTR_s_stopCurrentTimeline_00382ae0);
  return;
}



// ===== -[GameScene timeline:reachedKeyFrame:withIndex:] @ 0x2b719 =====

/* Function Stack Size: 0x14 bytes */

void GameScene::timeline_reachedKeyFrame_withIndex_
               (ID param_1,SEL param_2,ID param_3,KeyFrame *param_4,int param_5)

{
  bool bVar1;
  undefined *puVar2;
  undefined *op;
  int iVar3;
  ID IVar4;
  undefined4 uVar5;
  int iVar6;
  ID IVar7;
  u_int32_t uVar8;
  int iVar9;
  undefined4 uVar10;
  
  IVar4 = _objc_msgSend(*(ID *)(param_1 + rotatedCircles),PTR_s_getObjectIndex__00382abc,
                        *(undefined4 *)(param_3 + *(int *)PTR_element_00320974));
  iVar6 = blinkTimer;
  iVar3 = target;
  puVar2 = PTR_s_getTimeline__00382284;
  if (IVar4 != 0xffffffff) {
    return;
  }
  if (*(int *)(param_1 + activeSuperPower) != 0) {
    IVar4 = _objc_msgSend(*(ID *)(param_1 + target),PTR_s_getTimeline__00382284,8);
    iVar6 = targetex;
    if ((IVar4 == param_3) &&
       (iVar9 = *(int *)PTR_visible_003209d4,
       *(char *)(*(ID *)(param_1 + targetex) + iVar9) == '\0' && param_5 == 3)) {
      *(undefined1 *)(*(int *)(param_1 + iVar3) + iVar9) = 0;
      *(undefined1 *)(*(int *)(param_1 + iVar6) + iVar9) = 1;
      uVar5 = *(undefined4 *)(param_1 + iVar6);
      uVar10 = 5;
    }
    else {
      IVar4 = _objc_msgSend(*(ID *)(param_1 + targetex),puVar2,1);
      if (IVar4 != param_3 || param_5 != 1) {
        return;
      }
      if (*(char *)(param_1 + dragging) == '\0') {
        return;
      }
      iVar6 = *(int *)PTR_visible_003209d4;
      *(undefined1 *)(*(int *)(param_1 + iVar3) + iVar6) = 0;
      iVar3 = targetex;
      *(undefined1 *)(*(int *)(param_1 + targetex) + iVar6) = 1;
      uVar10 = 2;
      uVar5 = *(undefined4 *)(param_1 + iVar3);
    }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar5,PTR_s_playTimeline__00382318,uVar10);
    return;
  }
  if (param_5 != 1) {
    return;
  }
  *(int *)(param_1 + blinkTimer) = *(int *)(param_1 + blinkTimer) + -1;
  op = PTR_s_getCurrentTimeline_003829e4;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_getCurrentTimeline_003829e4);
  puVar2 = PTR_s_getTimeline__00382284;
  IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_getTimeline__00382284,7);
  if (IVar4 != IVar7) {
    IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar3),op);
    IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar3),puVar2,8);
    iVar9 = targetex;
    if (IVar4 != IVar7) {
      IVar4 = _objc_msgSend(*(ID *)(param_1 + targetex),op);
      IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar9),puVar2,4);
      if (IVar4 != IVar7) {
        IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar9),op);
        IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar9),puVar2,5);
        if (IVar4 != IVar7) {
          bVar1 = true;
          goto LAB_0002b912;
        }
      }
    }
  }
  bVar1 = false;
LAB_0002b912:
  iVar9 = blink;
  if (*(int *)(param_1 + iVar6) == 0) {
    if (bVar1) {
      *(undefined1 *)(*(int *)(param_1 + blink) + *(int *)PTR_visible_003209d4) = 1;
      _objc_msgSend(*(ID *)(param_1 + iVar9),PTR_s_playTimeline__00382318,0);
      iVar6 = blinkTimer;
    }
    *(undefined4 *)(param_1 + iVar6) = 3;
  }
  iVar6 = idlesTimer;
  iVar9 = *(int *)(param_1 + idlesTimer) + -1;
  *(int *)(param_1 + idlesTimer) = iVar9;
  if (iVar9 == 0) {
    uVar8 = _arc4random();
    if ((uVar8 & 1) == 0) {
      uVar5 = 1;
    }
    else {
      uVar5 = 2;
    }
    _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_playTimeline__00382318,uVar5);
    uVar8 = _arc4random();
    *(u_int32_t *)(param_1 + iVar6) = (uVar8 & 0xf) + 5;
  }
  return;
}



// ===== -[GameScene timelineFinished:] @ 0x2b9b1 =====

/* Function Stack Size: 0xc bytes */

void GameScene::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  puVar1 = PTR_element_00320974;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + rotatedCircles),PTR_s_getObjectIndex__00382abc,
                        *(undefined4 *)(param_3 + *(int *)PTR_element_00320974));
  if (IVar4 != 0xffffffff) {
    *(undefined1 *)(*(int *)(param_3 + *(int *)puVar1) + *(int *)PTR_removeOnNextUpdate_00320c34) =
         1;
  }
  iVar3 = targetex;
  iVar2 = target;
  IVar4 = *(ID *)(param_3 + *(int *)puVar1);
  if (IVar4 == *(ID *)(param_1 + targetex)) {
    if ((*(char *)(param_1 + noCandy) == '\0') &&
       (IVar4 = _objc_msgSend(*(ID *)(param_1 + targetex),PTR_s_getTimeline__00382284,3),
       iVar2 = target, IVar4 == param_3)) {
      iVar5 = *(int *)PTR_visible_003209d4;
      *(undefined1 *)(*(int *)(param_1 + target) + iVar5) = 1;
      *(undefined1 *)(*(int *)(param_1 + iVar3) + iVar5) = 0;
      uVar7 = 0;
      uVar6 = *(undefined4 *)(param_1 + iVar2);
LAB_0002bb3c:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar6,PTR_s_playTimeline__00382318,uVar7);
      return;
    }
  }
  else if ((IVar4 == *(ID *)(param_1 + target)) &&
          (IVar4 = _objc_msgSend(*(ID *)(param_1 + target),PTR_s_getTimeline__00382284,8),
          IVar4 == param_3)) {
    iVar5 = *(int *)PTR_visible_003209d4;
    if (*(int *)(param_1 + activeSuperPower) != 0) {
      *(undefined1 *)(*(int *)(param_1 + iVar2) + iVar5) = 0;
      *(undefined1 *)(*(int *)(param_1 + iVar3) + iVar5) = 1;
      _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_setDrawQuad__0038269c,0x10);
      IVar4 = _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),PTR_s_isActive_00382ab4);
      uVar6 = *(undefined4 *)(param_1 + iVar3);
      if ((IVar4 & 0xff) == 0) {
        uVar7 = 1;
      }
      else {
        uVar7 = 2;
      }
      goto LAB_0002bb3c;
    }
    *(undefined1 *)(*(int *)(param_1 + iVar2) + iVar5) = 1;
    *(undefined1 *)(*(int *)(param_1 + iVar3) + iVar5) = 0;
  }
  return;
}



// ===== -[GameScene hide] @ 0x2bb49 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::hide(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  ID IVar12;
  
  CTRSoundMgr::stopSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopSound__00382794,0x69);
  if (*(ID *)(param_1 + m_missingPoster) != 0) {
    BaseElement::removeChild_
              (param_1,PTR_s_removeChild__00382294,*(ID *)(param_1 + m_missingPoster));
  }
  if (*(ID *)(param_1 + m_missingPosterMask) != 0) {
    BaseElement::removeChild_
              (param_1,PTR_s_removeChild__00382294,*(ID *)(param_1 + m_missingPosterMask));
  }
  if (*(ID *)(param_1 + gravityButton) != 0) {
    BaseElement::removeChild_(param_1,PTR_s_removeChild__00382294,*(ID *)(param_1 + gravityButton));
  }
  iVar2 = blackView;
  puVar1 = PTR_s_removeChild__00382294;
  if (*(int *)(param_1 + blackView) != 0) {
    *(undefined1 *)(param_1 + forceSpUsing) = 0;
    BaseElement::removeChild_(param_1,puVar1,*(ID *)(param_1 + iVar2));
    *(undefined4 *)(param_1 + iVar2) = 0;
  }
  puVar1 = PTR__OBJC_CLASS___NSDictionary_00387f44;
  if (0 < *(int *)(param_1 + ropesCutFromLevelStart)) {
    IVar12 = NSNumber::numberWithInt_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480);
    IVar12 = NSDictionary::dictionaryWithObjectsAndKeys_
                       ((ID)puVar1,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar12,&cf_ropes_cut
                        ,0);
    postGameEventToFlurry_andAdditionalParams_
              (param_1,PTR_s_postGameEventToFlurry_andAdditio_00382ae4,0x32f378,IVar12);
  }
  puVar1 = PTR__OBJC_CLASS___NSDictionary_00387f44;
  if (0 < *(int *)(param_1 + starsCollected)) {
    IVar12 = NSNumber::numberWithInt_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480);
    IVar12 = NSDictionary::dictionaryWithObjectsAndKeys_
                       ((ID)puVar1,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar12,
                        &cf_stars_collected,0);
    postGameEventToFlurry_andAdditionalParams_
              (param_1,PTR_s_postGameEventToFlurry_andAdditio_00382ae4,0x32f398,IVar12);
  }
  disableAllSuperpowers(param_1,PTR_s_disableAllSuperpowers_00382ae8);
  iVar3 = stars;
  puVar1 = PTR_s_removeAllObjects_00382918;
  _objc_msgSend(*(ID *)(param_1 + stars),PTR_s_removeAllObjects_00382918);
  iVar4 = bubbles;
  _objc_msgSend(*(ID *)(param_1 + bubbles),puVar1);
  iVar7 = bouncers;
  _objc_msgSend(*(ID *)(param_1 + bouncers),puVar1);
  iVar2 = bungees;
  _objc_msgSend(*(ID *)(param_1 + bungees),puVar1);
  iVar5 = pumps;
  _objc_msgSend(*(ID *)(param_1 + pumps),puVar1);
  iVar6 = socks;
  _objc_msgSend(*(ID *)(param_1 + socks),puVar1);
  iVar8 = tubes;
  _objc_msgSend(*(ID *)(param_1 + tubes),puVar1);
  iVar9 = lightBulbs;
  _objc_msgSend(*(ID *)(param_1 + lightBulbs),puVar1);
  puVar1 = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + pollenDrawer),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + decalsLayer),PTR_s_removeAllChilds_003829cc);
  _objc_msgSend(*(ID *)(param_1 + earthAnims),puVar1);
  _objc_msgSend(*(ID *)(param_1 + magnetEffect),puVar1);
  _objc_msgSend(*(ID *)(param_1 + candy),puVar1);
  iVar10 = candyL;
  _objc_msgSend(*(ID *)(param_1 + candyL),puVar1);
  iVar11 = candyR;
  _objc_msgSend(*(ID *)(param_1 + candyR),puVar1);
  _objc_msgSend(*(ID *)(param_1 + razors),puVar1);
  _objc_msgSend(*(ID *)(param_1 + spikes),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar2),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar3),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar4),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar5),puVar1);
  _objc_msgSend(*(ID *)(param_1 + rockets),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar6),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar7),puVar1);
  _objc_msgSend(*(ID *)(param_1 + loads),puVar1);
  _objc_msgSend(*(ID *)(param_1 + rotatedCircles),puVar1);
  _objc_msgSend(*(ID *)(param_1 + ghosts),puVar1);
  _objc_msgSend(*(ID *)(param_1 + transporters),puVar1);
  _objc_msgSend(*(ID *)(param_1 + hiddenElements),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar8),puVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar9),puVar1);
  Lantern::removeAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_removeAllLanterns_00382aec);
  _objc_msgSend(*(ID *)(param_1 + boxGaps),puVar1);
  iVar2 = transporterObjects;
  _objc_msgSend(*(ID *)(param_1 + transporterObjects),puVar1);
  *(undefined4 *)(param_1 + iVar2) = 0;
  _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),puVar1);
  _objc_msgSend(*(ID *)(param_1 + bounceFlash),puVar1);
  _objc_msgSend(*(ID *)(param_1 + superpowerTip),puVar1);
  _objc_msgSend(*(ID *)(param_1 + target),puVar1);
  _objc_msgSend(*(ID *)(param_1 + targetex),puVar1);
  iVar2 = zz1;
  _objc_msgSend(*(ID *)(param_1 + zz1),puVar1);
  *(undefined4 *)(param_1 + iVar2) = 0;
  iVar2 = zz2;
  _objc_msgSend(*(ID *)(param_1 + zz2),puVar1);
  *(undefined4 *)(param_1 + iVar2) = 0;
  _objc_msgSend(*(ID *)(param_1 + support),puVar1);
  _objc_msgSend(*(ID *)(param_1 + tutorialImages),puVar1);
  _objc_msgSend(*(ID *)(param_1 + tutorialImages2),puVar1);
  _objc_msgSend(*(ID *)(param_1 + tutorials),puVar1);
  _objc_msgSend(*(ID *)(param_1 + drawings),puVar1);
  *(undefined4 *)(param_1 + iVar10) = 0;
  *(undefined4 *)(param_1 + iVar11) = 0;
  return;
}



// ===== -[GameScene replayUpdate:] @ 0x2c0c1 =====

/* Function Stack Size: 0xc bytes */

void GameScene::replayUpdate_(ID param_1,SEL param_2,float param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID IVar1;
  int iVar2;
  undefined4 in_r2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  op_01 = PTR_s_removeObject__00382af0;
  op_00 = PTR_s_objectAtIndex__00382410;
  op = PTR_s_count_00382254;
  iVar3 = 0;
  iVar5 = param_1 + fingerCuts;
  do {
    IVar1 = _objc_msgSend(*(ID *)(iVar5 + iVar3 * 4),op);
    if (0 < (int)IVar1) {
      iVar4 = 0;
      do {
        IVar1 = _objc_msgSend(*(ID *)(iVar5 + iVar3 * 4),op_00,iVar4);
        iVar2 = FUN_0008297c(FingerCut::life + IVar1,0,0x40e00000,in_r2);
        if (iVar2 == 1) {
          _objc_msgSend(*(ID *)(iVar5 + iVar3 * 4),op_01,IVar1);
          iVar4 = iVar4 + -1;
        }
        IVar1 = _objc_msgSend(*(ID *)(iVar5 + iVar3 * 4),op);
        iVar4 = iVar4 + 1;
      } while (iVar4 < (int)IVar1);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 5);
  if (*(ID *)(param_1 + hintFinger1) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_update__0038240c,in_r2);
  }
  if (*(int *)(param_1 + hintFinger2) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(int *)(param_1 + hintFinger2),PTR_s_update__0038240c,in_r2);
  return;
}



// ===== -[GameScene simulationUpdate:] @ 0x2c1d1 =====
// decompile failed: Exception while decompiling 0002c1d0: Response buffer size exceeded for: CutTheRope


// ===== -[GameScene update:] @ 0x358d1 =====

/* Function Stack Size: 0xc bytes */

void GameScene::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *self;
  int iVar8;
  ID IVar9;
  undefined4 uVar10;
  CandyRecord *pCVar11;
  ID IVar12;
  ID IVar13;
  ID IVar14;
  ID IVar15;
  int iVar16;
  undefined4 uVar17;
  SEL pcVar18;
  ID self_00;
  uint uVar19;
  ID IVar20;
  undefined **ppuVar21;
  int iVar22;
  uint uVar23;
  int iVar24;
  float extraout_s0;
  float extraout_s0_00;
  float extraout_s0_01;
  float fVar25;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  Vector extraout_d0;
  Vector extraout_d0_00;
  Vector extraout_d0_01;
  Vector VVar26;
  undefined4 extraout_s1_07;
  Vector extraout_d0_02;
  undefined4 extraout_s1_08;
  undefined4 uVar28;
  undefined8 uVar27;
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
  undefined4 uVar29;
  undefined4 uVar30;
  int iVar31;
  int *piVar32;
  undefined4 uVar33;
  uint local_1e8;
  undefined4 local_1d4;
  int iStack_1d0;
  int *local_1cc;
  undefined4 uStack_1c8;
  undefined4 local_1c4;
  int iStack_1c0;
  int *piStack_1bc;
  undefined4 uStack_1b8;
  undefined4 local_1b4;
  int iStack_1b0;
  int *local_1ac;
  undefined4 uStack_1a8;
  undefined4 local_1a4;
  int iStack_1a0;
  int *piStack_19c;
  undefined4 uStack_198;
  undefined4 local_194;
  int iStack_190;
  int *local_18c;
  undefined4 uStack_188;
  undefined4 local_184;
  int iStack_180;
  int *piStack_17c;
  undefined4 uStack_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  int iStack_150;
  int *local_14c;
  undefined4 uStack_148;
  undefined4 local_144;
  int iStack_140;
  int *piStack_13c;
  undefined4 uStack_138;
  undefined1 auStack_134 [64];
  undefined1 auStack_f4 [64];
  undefined1 auStack_b4 [64];
  undefined1 auStack_74 [64];
  int local_34;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar30 = 0;
  iVar31 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar32 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar33 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  local_144 = 0;
  local_154 = 0;
  IVar20 = *(ID *)(param_1 + drawings);
  iStack_150 = iVar31;
  local_14c = piVar32;
  uStack_148 = uVar33;
  iStack_140 = iVar31;
  piStack_13c = piVar32;
  uStack_138 = uVar33;
  IVar9 = _objc_msgSend(IVar20,PTR_s_countByEnumeratingWithState_obje_0038216c,param_3,&local_154,
                        auStack_74,0x10);
  puVar2 = PTR_s_update__0038240c;
  if (IVar9 != 0) {
    iVar22 = *local_14c;
    do {
      uVar23 = 0;
      do {
        if (*local_14c != iVar22) {
          _objc_enumerationMutation(IVar20);
        }
        _objc_msgSend(*(ID *)(iStack_150 + uVar23 * 4),puVar2,0x3c83126f);
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar9);
      IVar9 = _objc_msgSend(IVar20,op,&local_154,auStack_74,0x10);
    } while (IVar9 != 0);
  }
  _objc_msgSend(*(ID *)(param_1 + hintCurtains),PTR_s_update__0038240c,0x3c83126f);
  iVar8 = pauseReplay;
  iVar22 = gameController;
  puVar2 = PTR_s_replayTouchesBegan_00382bf0;
  if (*(int *)(param_1 + drawingPoppedUp) != 0) goto LAB_000364b6;
  if (*(char *)(param_1 + pauseReplay) == '\0') {
    iVar16 = *(int *)(param_1 + gameController);
    fVar25 = extraout_s0;
    if (((iVar16 != 0) && (*(char *)(iVar16 + *(int *)PTR_recordHint_00320b58) == '\0')) &&
       (*(char *)(iVar16 + *(int *)PTR_playHint_00320b54) != '\0')) {
      IVar9 = replayTouchesBegan(param_1,PTR_s_replayTouchesBegan_00382bf0);
      puVar1 = PTR_s_count_00382254;
      IVar9 = _objc_msgSend(IVar9,PTR_s_count_00382254);
      if (IVar9 != 0) {
        IVar20 = *(ID *)(param_1 + iVar22);
        IVar9 = replayTouchesBegan(param_1,puVar2);
        _objc_msgSend(IVar20,PTR_s_processTouchesBegan_event__003827e4,IVar9,0);
        IVar9 = replayTouchesBegan(param_1,puVar2);
        _objc_msgSend(IVar9,PTR_s_removeAllObjects_00382918);
      }
      puVar2 = PTR_s_replayTouchesMoved_00382bf4;
      IVar9 = replayTouchesMoved(param_1,PTR_s_replayTouchesMoved_00382bf4);
      IVar9 = _objc_msgSend(IVar9,puVar1);
      if (IVar9 != 0) {
        IVar20 = *(ID *)(param_1 + iVar22);
        IVar9 = replayTouchesMoved(param_1,puVar2);
        _objc_msgSend(IVar20,PTR_s_processTouchesMoved_event__003827f4,IVar9,0);
        IVar9 = replayTouchesMoved(param_1,puVar2);
        _objc_msgSend(IVar9,PTR_s_removeAllObjects_00382918);
      }
      puVar2 = PTR_s_replayTouchesEnded_00382bf8;
      IVar9 = replayTouchesEnded(param_1,PTR_s_replayTouchesEnded_00382bf8);
      IVar9 = _objc_msgSend(IVar9,puVar1);
      if (IVar9 != 0) {
        IVar20 = *(ID *)(param_1 + iVar22);
        IVar9 = replayTouchesEnded(param_1,puVar2);
        _objc_msgSend(IVar20,PTR_s_processTouchesEnded_event__003827fc,IVar9,0);
        IVar9 = replayTouchesEnded(param_1,puVar2);
        _objc_msgSend(IVar9,PTR_s_removeAllObjects_00382918);
      }
      puVar2 = PTR_s_replayTouchesCanceled_00382bfc;
      IVar9 = replayTouchesCanceled(param_1,PTR_s_replayTouchesCanceled_00382bfc);
      IVar9 = _objc_msgSend(IVar9,puVar1);
      fVar25 = extraout_s0_00;
      if (IVar9 != 0) {
        IVar20 = *(ID *)(param_1 + iVar22);
        IVar9 = replayTouchesCanceled(param_1,puVar2);
        _objc_msgSend(IVar20,PTR_s_processTouchesCanceled_event__00382804,IVar9,0);
        IVar9 = replayTouchesCanceled(param_1,puVar2);
        _objc_msgSend(IVar9,PTR_s_removeAllObjects_00382918);
        fVar25 = extraout_s0_01;
      }
    }
    simulationUpdate_(param_1,PTR_s_simulationUpdate__00382c00,fVar25);
    puVar2 = PTR_playHint_00320b54;
    uVar29 = extraout_s3_00;
    uVar28 = extraout_s1_00;
    if ((*(char *)(*(int *)(param_1 + iVar22) + *(int *)PTR_playHint_00320b54) != '\0') &&
       (IVar9 = *(ID *)(*(int *)(param_1 + iVar22) + *(int *)PTR_levelHint_00320b50),
       *(char *)(IVar9 + *(int *)PTR_candyRecorded_00320a44) != '\0')) {
      IVar9 = _objc_msgSend(IVar9,PTR_s_candyRecord__00382c04,*(undefined4 *)(param_1 + frameNumber)
                           );
      IVar20 = _objc_msgSend(IVar9,PTR_s_twoCandies_00382c08);
      puVar3 = PTR_pos_00320bdc;
      puVar1 = PTR_matPoint_00320ad8;
      uVar29 = extraout_s3_01;
      uVar28 = extraout_s1_01;
      if ((IVar20 & 0xff) == 0) {
        iVar16 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
        iVar24 = *(int *)PTR_pos_00320bdc;
        if (IVar9 == 0) {
          uVar10 = 0;
          uVar17 = 0;
          local_168 = 0;
          local_16c = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_16c,IVar9,PTR_s_candyPosition_00382c14);
          uVar10 = local_16c;
          uVar17 = local_168;
          uVar29 = extraout_s3_03;
          uVar28 = extraout_s1_03;
        }
      }
      else {
        iVar24 = *(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
        iVar16 = *(int *)PTR_pos_00320bdc;
        if (IVar9 == 0) {
          local_158 = 0;
          local_15c = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_15c,IVar9,PTR_s_candyLPosition_00382c0c);
          uVar29 = extraout_s3_02;
          uVar28 = extraout_s1_02;
        }
        *(undefined4 *)(iVar24 + iVar16) = local_15c;
        *(undefined4 *)(iVar24 + iVar16 + 4) = local_158;
        iVar24 = *(int *)puVar3;
        iVar16 = *(int *)(*(int *)(param_1 + candyR) + *(int *)puVar1);
        if (IVar9 == 0) {
          local_160 = 0;
          local_164 = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_164,IVar9,PTR_s_candyRPosition_00382c10);
          uVar29 = extraout_s3_04;
          uVar28 = extraout_s1_04;
        }
        uVar10 = local_164;
        uVar17 = local_160;
      }
      *(undefined4 *)(iVar16 + iVar24) = uVar10;
      *(undefined4 *)(iVar16 + iVar24 + 4) = uVar17;
    }
    iVar16 = *(int *)(param_1 + iVar22);
    if ((*(char *)(iVar16 + *(int *)puVar2) != '\0') &&
       (*(char *)(*(ID *)(iVar16 + *(int *)PTR_levelHint_00320b50) +
                 *(int *)PTR_lampRecorded_00320a48) != '\0')) {
      IVar9 = _objc_msgSend(*(ID *)(iVar16 + *(int *)PTR_levelHint_00320b50),
                            PTR_s_lampRecord__00382c18,*(undefined4 *)(param_1 + frameNumber));
      IVar20 = _objc_msgSend(*(ID *)(param_1 + lightBulbs),PTR_s_objectAtIndex__00382410,0);
      iVar24 = *(int *)PTR_pos_00320bdc;
      iVar16 = *(int *)(IVar20 + *(int *)PTR_matPoint_00320ad8);
      if (IVar9 == 0) {
        local_170 = 0;
        local_174 = 0;
        uVar29 = extraout_s3_05;
        uVar28 = extraout_s1_05;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_174,IVar9,PTR_s_candyPosition_00382c14);
        uVar29 = extraout_s3_06;
        uVar28 = extraout_s1_06;
      }
      *(undefined4 *)(iVar16 + iVar24) = local_174;
      *(undefined4 *)(iVar16 + iVar24 + 4) = local_170;
      iVar16 = *(int *)(param_1 + gameController);
    }
    puVar1 = PTR_recordHint_00320b58;
    puVar2 = PTR_levelHint_00320b50;
    if (*(char *)(iVar16 + *(int *)PTR_recordHint_00320b58) != '\0') {
      if (*(char *)(*(int *)(iVar16 + *(int *)PTR_levelHint_00320b50) +
                   *(int *)PTR_candyRecorded_00320a44) != '\0') {
        IVar9 = _objc_msgSend((ID)PTR_CandyRecord_00388088,PTR_s_allocAndAutorelease_003822a4);
        pCVar11 = (CandyRecord *)_objc_msgSend(IVar9,PTR_s_init_00382150);
        if (*(int *)(param_1 + twoParts) == 2) {
          CandyRecord::setTwoCandies_((ID)pCVar11,PTR_s_setTwoCandies__00382c1c,'\0');
          iVar16 = *(int *)(param_1 + candy);
          iVar24 = *(int *)PTR_matPoint_00320ad8;
          ppuVar21 = &PTR_s_setCandyPosition__00382c28;
          VVar26 = extraout_d0;
LAB_00035f84:
          CandyRecord::setCandyRPosition_
                    (pCVar11,(ID)*ppuVar21,
                     *(SEL *)(*(int *)(iVar16 + iVar24) + *(int *)PTR_pos_00320bdc),VVar26);
        }
        else {
          CandyRecord::setTwoCandies_((ID)pCVar11,PTR_s_setTwoCandies__00382c1c,'\x01');
          VVar26 = extraout_d0_00;
          if (*(char *)(param_1 + noCandyL) == '\0') {
            CandyRecord::setCandyLPosition_
                      (pCVar11,(ID)PTR_s_setCandyLPosition__00382c20,
                       *(SEL *)(*(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8)
                               + *(int *)PTR_pos_00320bdc),extraout_d0_00);
            VVar26 = extraout_d0_01;
          }
          if (*(char *)(param_1 + noCandyR) == '\0') {
            iVar16 = *(int *)(param_1 + candyR);
            iVar24 = *(int *)PTR_matPoint_00320ad8;
            ppuVar21 = &PTR_s_setCandyRPosition__00382c24;
            goto LAB_00035f84;
          }
        }
        _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar22) + *(int *)puVar2),
                      PTR_s_addCandyRecord_forFrame__00382c2c,pCVar11,
                      *(undefined4 *)(param_1 + frameNumber));
        iVar16 = *(int *)(param_1 + gameController);
        uVar29 = extraout_s3_07;
        uVar28 = extraout_s1_07;
        if (*(char *)(iVar16 + *(int *)puVar1) == '\0') goto LAB_000360b4;
      }
      if (*(char *)(*(int *)(iVar16 + *(int *)puVar2) + *(int *)PTR_lampRecorded_00320a48) != '\0')
      {
        IVar9 = _objc_msgSend((ID)PTR_CandyRecord_00388088,PTR_s_allocAndAutorelease_003822a4);
        pCVar11 = (CandyRecord *)_objc_msgSend(IVar9,PTR_s_init_00382150);
        CandyRecord::setTwoCandies_((ID)pCVar11,PTR_s_setTwoCandies__00382c1c,'\0');
        IVar9 = _objc_msgSend(*(ID *)(param_1 + lightBulbs),PTR_s_objectAtIndex__00382410,0);
        CandyRecord::setCandyPosition_
                  (pCVar11,(ID)PTR_s_setCandyPosition__00382c28,
                   *(SEL *)(*(int *)(IVar9 + *(int *)PTR_matPoint_00320ad8) +
                           *(int *)PTR_pos_00320bdc),extraout_d0_02);
        _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar22) + *(int *)puVar2),
                      PTR_s_addLampRecord_forFrame__00382c30,pCVar11,
                      *(undefined4 *)(param_1 + frameNumber));
        uVar29 = extraout_s3_08;
        uVar28 = extraout_s1_08;
      }
    }
  }
  else {
    replayUpdate_(param_1,PTR_s_replayUpdate__00382c34,extraout_s0);
    uVar29 = extraout_s3;
    uVar28 = extraout_s1;
  }
LAB_000360b4:
  iVar22 = *(int *)(param_1 + gameController);
  if ((((iVar22 != 0) && (*(char *)(iVar22 + *(int *)PTR_recordHint_00320b58) == '\0')) &&
      (*(char *)(iVar22 + *(int *)PTR_playHint_00320b54) != '\0')) &&
     (*(char *)(param_1 + iVar8) == '\0')) {
    uVar27 = FloatVectorAdd(CONCAT44(uVar29,*(undefined4 *)(levelTime + param_1)),
                            CONCAT44(uVar28,DAT_00036340),2);
    IVar9 = *(ID *)(iVar22 + *(int *)PTR_levelHint_00320b50);
    IVar20 = _objc_msgSend(IVar9,PTR_s_touchesInRange_endTime__00382c38,(int)uVar27,
                           *(undefined4 *)(levelTime + param_1));
    puVar2 = PTR_s_alloc_0038215c;
    IVar12 = NSMutableArray::alloc
                       ((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,PTR_s_alloc_0038215c);
    IVar12 = NSMutableArray::init(IVar12,PTR_s_init_00382150);
    IVar12 = NSMutableArray::autorelease(IVar12,PTR_s_autorelease_003822c0);
    local_194 = uVar30;
    iStack_190 = iVar31;
    local_18c = piVar32;
    uStack_188 = uVar33;
    local_184 = uVar30;
    iStack_180 = iVar31;
    piStack_17c = piVar32;
    uStack_178 = uVar33;
    IVar13 = _objc_msgSend(IVar20,op,&local_194,auStack_b4,0x10);
    op_03 = PTR_s_numberWithFloat__00382c48;
    op_02 = PTR_s_time_00382c44;
    op_01 = PTR_s_events_00382c40;
    op_00 = PTR_s_type_00382c3c;
    puVar7 = PTR_s_replayTouchesCanceled_00382bfc;
    puVar6 = PTR_s_replayTouchesEnded_00382bf8;
    puVar5 = PTR_s_replayTouchesMoved_00382bf4;
    puVar4 = PTR_s_replayTouchesBegan_00382bf0;
    puVar3 = PTR_s_objectForKey__00382178;
    puVar1 = PTR_s_addObject__00382160;
    if (IVar13 != 0) {
      iVar22 = *local_18c;
      do {
        uVar23 = 0;
        do {
          if (*local_18c != iVar22) {
            _objc_enumerationMutation(IVar20);
          }
          self_00 = *(ID *)(iStack_190 + uVar23 * 4);
          IVar14 = _objc_msgSend(self_00,op_00);
          switch(IVar14) {
          case 0:
            IVar14 = _objc_msgSend(IVar9,op_01);
            self = PTR__OBJC_CLASS___NSNumber_00387f58;
            IVar15 = _objc_msgSend(self_00,op_02);
            IVar15 = NSNumber::numberWithFloat_((ID)self,op_03,IVar15);
            IVar14 = _objc_msgSend(IVar14,puVar3,IVar15);
            local_1b4 = uVar30;
            iStack_1b0 = iVar31;
            local_1ac = piVar32;
            uStack_1a8 = uVar33;
            local_1a4 = uVar30;
            iStack_1a0 = iVar31;
            piStack_19c = piVar32;
            uStack_198 = uVar33;
            IVar15 = _objc_msgSend(IVar14,op,&local_1b4,auStack_f4,0x10);
            if (IVar15 != 0) {
              iVar16 = *local_1ac;
              do {
                uVar19 = 0;
                do {
                  if (*local_1ac != iVar16) {
                    _objc_enumerationMutation(IVar14);
                  }
                  NSMutableArray::addObject_(IVar12,puVar1,*(undefined4 *)(iStack_1b0 + uVar19 * 4))
                  ;
                  uVar19 = uVar19 + 1;
                } while (uVar19 < IVar15);
                IVar15 = _objc_msgSend(IVar14,op,&local_1b4,auStack_f4,0x10);
              } while (IVar15 != 0);
            }
            IVar14 = replayTouchesBegan(param_1,puVar4);
            _objc_msgSend(IVar14,puVar1,self_00);
            goto switchD_00036274_default;
          case 1:
            pcVar18 = puVar5;
            break;
          case 2:
            pcVar18 = puVar6;
            break;
          case 3:
            pcVar18 = puVar7;
            break;
          default:
            goto switchD_00036274_default;
          }
          IVar14 = replayTouchesMoved(param_1,pcVar18);
          _objc_msgSend(IVar14,puVar1,self_00);
switchD_00036274_default:
          uVar23 = uVar23 + 1;
        } while (uVar23 < IVar13);
        IVar13 = _objc_msgSend(IVar20,op,&local_194,auStack_b4,0x10);
      } while (IVar13 != 0);
    }
    local_1d4 = uVar30;
    iStack_1d0 = iVar31;
    local_1cc = piVar32;
    uStack_1c8 = uVar33;
    local_1c4 = uVar30;
    iStack_1c0 = iVar31;
    piStack_1bc = piVar32;
    uStack_1b8 = uVar33;
    local_1e8 = NSMutableArray::countByEnumeratingWithState_objects_count_
                          (IVar12,op,&local_1d4,auStack_134,0x10);
    iVar22 = hintFinger2;
    iVar31 = hintFinger1;
    puVar5 = PTR_s_multitouch_00382c50;
    puVar4 = PTR_s_initWithEvent_firstFinger__00382c4c;
    puVar3 = PTR_s_setDelegate__00382240;
    puVar1 = PTR_s_release_00382168;
    if (local_1e8 != 0) {
      iVar16 = *local_1cc;
      do {
        uVar23 = 0;
        do {
          if (*local_1cc != iVar16) {
            _objc_enumerationMutation(IVar12);
          }
          IVar9 = *(ID *)(iStack_1d0 + uVar23 * 4);
          *(undefined1 *)(param_1 + iVar8) = 1;
          if (*(ID *)(param_1 + iVar31) != 0) {
            _objc_msgSend(*(ID *)(param_1 + iVar31),puVar1);
            *(undefined4 *)(param_1 + iVar31) = 0;
          }
          IVar20 = _objc_msgSend((ID)PTR_TouchableHint_0038808c,puVar2);
          IVar20 = TouchableHint::initWithEvent_firstFinger_(IVar20,puVar4,IVar9,'\x01');
          *(ID *)(param_1 + iVar31) = IVar20;
          TouchableHint::setDelegate_(IVar20,puVar3,param_1);
          IVar20 = _objc_msgSend(IVar9,puVar5);
          if (IVar20 == 1) {
            if (*(ID *)(param_1 + iVar22) != 0) {
              _objc_msgSend(*(ID *)(param_1 + iVar22),puVar1);
              *(undefined4 *)(param_1 + iVar22) = 0;
            }
            IVar20 = _objc_msgSend((ID)PTR_TouchableHint_0038808c,puVar2);
            IVar9 = TouchableHint::initWithEvent_firstFinger_(IVar20,puVar4,IVar9,'\0');
            *(ID *)(param_1 + iVar22) = IVar9;
            TouchableHint::setDelegate_(IVar9,puVar3,param_1);
          }
          uVar23 = uVar23 + 1;
        } while (uVar23 < local_1e8);
        local_1e8 = NSMutableArray::countByEnumeratingWithState_objects_count_
                              (IVar12,op,&local_1d4,auStack_134,0x10);
      } while (local_1e8 != 0);
    }
  }
LAB_000364b6:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene goTargetSleep] @ 0x364e1 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::goTargetSleep(ID param_1,SEL param_2)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + sleep) = 1;
  _objc_msgSend(*(ID *)(param_1 + target),PTR_s_playTimeline__00382318,0xb);
  iVar1 = *(int *)PTR_visible_003209d4;
  *(undefined1 *)(*(int *)(param_1 + zz2) + iVar1) = 1;
  *(undefined1 *)(*(int *)(param_1 + zz1) + iVar1) = 1;
  *(undefined4 *)(param_1 + zz_state1) = 0;
  *(undefined4 *)(param_1 + zz_state2) = 4;
  *(undefined4 *)(param_1 + zz_time2) = 0;
  *(undefined4 *)(param_1 + zz_time1) = 0;
  *(undefined4 *)(param_1 + currentTimeToPlaySleepSound) = 0;
  return;
}



// ===== -[GameScene goTargetWakeUp] @ 0x36591 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::goTargetWakeUp(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = target;
  puVar1 = PTR_s_playTimeline__00382318;
  *(undefined1 *)(param_1 + sleep) = 0;
  _objc_msgSend(*(ID *)(param_1 + iVar3),puVar1,0xc);
  _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_setScale__003824c8,0x3f800000);
  puVar1 = PTR_visible_003209d4;
  iVar2 = *(int *)PTR_skewX_00320ac4;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + *(int *)PTR_skewY_00320ac8) = 0;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar2) = 0;
  iVar3 = *(int *)puVar1;
  *(undefined1 *)(*(int *)(param_1 + zz2) + iVar3) = 0;
  *(undefined1 *)(*(int *)(param_1 + zz1) + iVar3) = 0;
  return;
}



// ===== -[GameScene teleport:] @ 0x36631 =====

/* Function Stack Size: 0xc bytes */

void GameScene::teleport_(ID param_1,SEL param_2,ID param_3)

{
  double dVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  float fVar16;
  undefined8 uVar17;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined8 uVar18;
  undefined4 extraout_s3_00;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  double dVar19;
  double dVar20;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  puVar4 = PTR_light_00320c54;
  puVar5 = PTR_targetSock_00320ae0;
  if (param_3 != 0) {
    if (*(int *)(param_3 + *(int *)PTR_targetSock_00320ae0) != 0) {
      _objc_msgSend(*(ID *)(*(int *)(param_3 + *(int *)PTR_targetSock_00320ae0) +
                           *(int *)PTR_light_00320c54),PTR_s_playTimeline__00382318,0);
      puVar3 = PTR_DAT_00320944;
      puVar2 = PTR_DAT_00320914;
      *(undefined1 *)
       (*(int *)(*(int *)(param_3 + *(int *)puVar5) + *(int *)puVar4) + *(int *)PTR_visible_003209d4
       ) = 1;
      dVar20 = DAT_00036908;
      dVar1 = DAT_00036900;
      if ((*puVar3 & *puVar2) == 0) {
        uVar15 = 0x41000000;
        if (*puVar3 != 0 || *puVar2 != 0) {
          uVar15 = 0x41800000;
        }
      }
      else {
        uVar15 = 0x42000000;
      }
      iVar14 = *(int *)PTR_rotation_003209c0;
      dVar19 = ((double)*(float *)(*(int *)(param_3 + *(int *)puVar5) + iVar14) * DAT_00036900) /
               DAT_00036908;
      FUN_0007b57c(&local_38,0,uVar15 ^ 0x80000000,SUB84(dVar19,0),(int)((ulonglong)dVar19 >> 0x20))
      ;
      puVar3 = PTR_pos_00320bdc;
      puVar4 = PTR_matPoint_00320ad8;
      *(undefined4 *)(*(int *)(param_3 + *(int *)PTR_matPoint_00320ad8) + *(int *)PTR_pos_00320bdc)
           = *(undefined4 *)(*(int *)(param_3 + *(int *)puVar5) + *(int *)PTR_x_00320964);
      *(undefined4 *)(*(int *)(param_3 + *(int *)puVar4) + *(int *)puVar3 + 4) =
           *(undefined4 *)(*(int *)(param_3 + *(int *)puVar5) + *(int *)PTR_y_00320968);
      uVar9 = *(undefined4 *)(*(int *)(param_3 + *(int *)puVar4) + *(int *)puVar3);
      puVar8 = (undefined4 *)(*(int *)(param_3 + *(int *)puVar4) + *(int *)puVar3);
      uVar17 = FloatVectorAdd(CONCAT44(extraout_s3,local_38),CONCAT44(uVar9,uVar9),2);
      uVar18 = FloatVectorAdd(CONCAT44(extraout_s5,local_34),CONCAT44(puVar8[1],puVar8[1]),2);
      *puVar8 = (int)uVar17;
      puVar8[1] = (int)uVar18;
      puVar2 = PTR_prevPos_00320b44;
      *(undefined4 *)(*(int *)PTR_prevPos_00320b44 + *(int *)(param_3 + *(int *)puVar4)) =
           *(undefined4 *)(*(int *)(param_3 + *(int *)puVar4) + *(int *)puVar3);
      *(undefined4 *)(*(int *)puVar2 + *(int *)(param_3 + *(int *)puVar4) + 4) =
           *(undefined4 *)(*(int *)(param_3 + *(int *)puVar4) + *(int *)puVar3 + 4);
      puVar7 = PTR_v_00320be4;
      iVar13 = *(int *)(param_3 + *(int *)puVar4);
      fVar16 = *(float *)(*(int *)(param_3 + *(int *)puVar5) + iVar14);
      iVar14 = *(int *)PTR_v_00320be4;
      dVar20 = ((double)fVar16 * dVar1) / dVar20;
      FUN_0007b57c(fVar16,&local_40,0,0xbf800000,SUB84(dVar20,0),(int)((ulonglong)dVar20 >> 0x20));
      puVar8 = (undefined4 *)(iVar13 + iVar14);
      uVar17 = CONCAT44(extraout_s1,*(undefined4 *)(*(int *)PTR_savedSockSpeed_00320adc + param_3));
      uVar18 = FloatVectorMult(uVar17,CONCAT44(extraout_s5_00,local_3c),2,0x20);
      uVar17 = FloatVectorMult(uVar17,CONCAT44(extraout_s3_00,local_40),2,0x20);
      *puVar8 = (int)uVar17;
      puVar8[1] = (int)uVar18;
      puVar6 = PTR_posDelta_00320be0;
      iVar13 = *(int *)(param_3 + *(int *)puVar4);
      iVar14 = *(int *)PTR_posDelta_00320be0;
      fVar16 = *(float *)(iVar13 + *(int *)puVar7 + 4) / DAT_00036910;
      *(float *)(iVar14 + iVar13) = *(float *)(iVar13 + *(int *)puVar7) / DAT_00036910;
      ((float *)(iVar14 + iVar13))[1] = fVar16;
      iVar13 = *(int *)(param_3 + *(int *)puVar4);
      uVar11 = *(undefined4 *)(iVar13 + *(int *)puVar6);
      uVar9 = *(undefined4 *)(*(int *)puVar6 + iVar13 + 4);
      uVar10 = *(undefined4 *)(iVar13 + *(int *)puVar3);
      puVar8 = (undefined4 *)(iVar13 + *(int *)puVar2);
      uVar12 = *(undefined4 *)(iVar13 + *(int *)puVar3 + 4);
      uVar17 = FloatVectorSub(CONCAT44(uVar10,uVar10),CONCAT44(uVar11,uVar11),2,0x20);
      uVar18 = FloatVectorSub(CONCAT44(uVar12,uVar12),CONCAT44(uVar9,uVar9),2,0x20);
      *puVar8 = (int)uVar17;
      puVar8[1] = (int)uVar18;
      *(undefined4 *)(param_3 + *(int *)puVar5) = 0;
    }
  }
  return;
}



// ===== -[GameScene animateLevelRestart] @ 0x36915 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::animateLevelRestart(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  
  *(undefined4 *)(param_1 + restartState) = 0;
  puVar1 = PTR_s_getSuperpowersCount_00382548;
  *(undefined4 *)(param_1 + dimTime) = 0x3e19999a;
  iVar3 = CTRPreferences::getSuperpowersCount((ID)PTR_CTRPreferences_00387f18,puVar1);
  puVar1 = PTR_DAT_00320cd8;
  if (iVar3 == 0) {
    IVar4 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getIntForKey__00382554,
                          *(undefined4 *)PTR_DAT_00320cd8);
    _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_setInt_forKey__00382610,IVar4 + 1,
                  *(undefined4 *)puVar1);
  }
  iVar2 = gameSceneDelegate;
  puVar1 = PTR_s_showSuperpowersInfoPopup_00382c54;
  if (*(ID *)(param_1 + gameSceneDelegate) != 0) {
    IVar4 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_respondsToSelector__00382ad8,
                          PTR_s_showSuperpowersInfoPopup_00382c54);
    if ((IVar4 & 0xff) != 0) {
      _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_callObject_Selector_Param_afterD_00382a78,
                    *(undefined4 *)(param_1 + iVar2),puVar1,0,0x3e99999a);
    }
  }
  return;
}



// ===== -[GameScene releaseAllRopes:] @ 0x36a01 =====

/* Function Stack Size: 0xc bytes */

void GameScene::releaseAllRopes_(ID param_1,SEL param_2,bool param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  ID IVar14;
  ID IVar15;
  int iVar16;
  ID IVar17;
  int iVar18;
  uint uVar19;
  int iVar20;
  ID self;
  ID IVar21;
  
  iVar10 = bungees;
  op = PTR_s_count_00382254;
  IVar14 = _objc_msgSend(*(ID *)(param_1 + bungees),PTR_s_count_00382254);
  iVar13 = candyR;
  iVar12 = candyL;
  iVar11 = candy;
  puVar9 = PTR_s_spiderBusted__00382c5c;
  op_01 = PTR_s_setCut__00382c58;
  op_00 = PTR_s_objectAtIndex__00382410;
  puVar8 = PTR_spiderActive_00320bb4;
  puVar7 = PTR_rope_00320ba8;
  puVar6 = PTR_hasSpider_00320b74;
  puVar5 = PTR_parts_00320b3c;
  puVar4 = PTR_tail_00320b2c;
  puVar3 = PTR_hideTailParts_00320b20;
  puVar2 = PTR_cut_00320b14;
  puVar1 = PTR_matPoint_00320ad8;
  if (0 < (int)IVar14) {
    IVar21 = 0;
    do {
      IVar15 = _objc_msgSend(*(ID *)(param_1 + iVar10),op_00,IVar21);
      self = *(ID *)(IVar15 + *(int *)puVar7);
      if (self != 0) {
        iVar16 = *(int *)puVar1;
        iVar20 = *(int *)(*(int *)(param_1 + iVar11) + iVar16);
        iVar18 = *(int *)(self + *(int *)puVar4);
        uVar19 = (uint)(iVar18 == iVar20);
        if (*(int *)(param_1 + iVar12) != 0) {
          uVar19 = iVar18 == *(int *)(*(int *)(param_1 + iVar12) + iVar16) & param_3 |
                   (uint)(iVar18 == iVar20);
        }
        if ((*(int *)(param_1 + iVar13) == 0) ||
           (iVar18 != *(int *)(*(int *)(param_1 + iVar13) + iVar16))) {
          if (uVar19 == 1) goto LAB_00036b76;
        }
        else if (param_3 != 1 || uVar19 != 0) {
LAB_00036b76:
          if (*(int *)(self + *(int *)puVar2) == -1) {
            IVar17 = _objc_msgSend(*(ID *)(self + *(int *)puVar5),op);
            _objc_msgSend(self,op_01,IVar17 - 2);
          }
          else {
            *(undefined1 *)(self + *(int *)puVar3) = 1;
          }
          if ((*(char *)(IVar15 + *(int *)puVar6) != '\0') &&
             (*(char *)(IVar15 + *(int *)puVar8) != '\0')) {
            spiderBusted_(param_1,puVar9,IVar15);
          }
        }
      }
      IVar21 = IVar21 + 1;
    } while (IVar14 != IVar21);
  }
  return;
}



// ===== -[GameScene releaseAllRopesForObject:] @ 0x36bd5 =====

/* Function Stack Size: 0xc bytes */

void GameScene::releaseAllRopesForObject_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *op;
  undefined *op_00;
  undefined *puVar9;
  int iVar10;
  ID IVar11;
  ID IVar12;
  ID IVar13;
  ID IVar14;
  int iVar15;
  
  iVar10 = bungees;
  op = PTR_s_count_00382254;
  if (param_3 != 0) {
    IVar11 = _objc_msgSend(*(ID *)(param_1 + bungees),PTR_s_count_00382254);
    puVar9 = PTR_s_spiderBusted__00382c5c;
    op_00 = PTR_s_objectAtIndex__00382410;
    puVar8 = PTR_spiderActive_00320bb4;
    puVar7 = PTR_rope_00320ba8;
    puVar6 = PTR_hasSpider_00320b74;
    puVar5 = PTR_parts_00320b3c;
    puVar4 = PTR_tail_00320b2c;
    puVar3 = PTR_hideTailParts_00320b20;
    puVar2 = PTR_cut_00320b14;
    puVar1 = PTR_matPoint_00320ad8;
    if (0 < (int)IVar11) {
      IVar14 = 0;
      do {
        IVar12 = _objc_msgSend(*(ID *)(param_1 + iVar10),op_00,IVar14);
        if (((IVar12 != 0) && (iVar15 = *(int *)(IVar12 + *(int *)puVar7), iVar15 != 0)) &&
           (*(int *)(iVar15 + *(int *)puVar4) == *(int *)(param_3 + *(int *)puVar1))) {
          if (*(int *)(iVar15 + *(int *)puVar2) == -1) {
            IVar13 = _objc_msgSend(*(ID *)(iVar15 + *(int *)puVar5),op);
            *(ID *)(iVar15 + *(int *)puVar2) = IVar13 - 2;
          }
          else {
            *(undefined1 *)(iVar15 + *(int *)puVar3) = 1;
          }
          if ((*(char *)(IVar12 + *(int *)puVar6) != '\0') &&
             (*(char *)(IVar12 + *(int *)puVar8) != '\0')) {
            spiderBusted_(param_1,puVar9,IVar12);
          }
        }
        IVar14 = IVar14 + 1;
      } while (IVar11 != IVar14);
    }
  }
  return;
}



// ===== -[GameScene calculateScore] @ 0x36d39 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::calculateScore(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  uint in_fpscr;
  undefined8 in_d0;
  undefined8 uVar3;
  undefined4 in_s3;
  double dVar4;
  
  iVar1 = timeBonus;
  uVar3 = FloatVectorSub(0x41f0000041f00000,
                         CONCAT44((int)((ulonglong)in_d0 >> 0x20),*(undefined4 *)(time + param_1)),2
                         ,0x20);
  if (0.0 <= (float)uVar3) {
    uVar3 = FloatVectorMult(uVar3,CONCAT44(in_s3,DAT_00036df4),2,0x20);
    uVar3 = FPToFixed(uVar3,0,0,3,0x20);
    iVar2 = ((int)uVar3 / 10) * 10;
  }
  else {
    iVar2 = 0;
  }
  *(int *)(param_1 + timeBonus) = iVar2;
  iVar2 = *(int *)(param_1 + starsCollected);
  *(int *)(param_1 + starBonus) = iVar2 * 1000;
  uVar3 = VectorSignedToFloat(iVar2 * 1000 + *(int *)(param_1 + iVar1),
                              (byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
  dVar4 = (double)_ceil((int)uVar3,(int)((ulonglong)uVar3 >> 0x20));
  *(int *)(score + param_1) = (int)(longlong)dVar4;
  return;
}



// ===== -[GameScene gameWon] @ 0x36df9 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::gameWon(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  float fVar6;
  undefined1 auVar7 [20];
  undefined1 auVar8 [20];
  undefined1 auVar9 [20];
  undefined *puVar10;
  undefined *puVar11;
  undefined *op;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  ID IVar16;
  ID IVar17;
  int iVar18;
  int iVar19;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined4 in_stack_ffffffcc;
  undefined4 in_stack_ffffffd0;
  
  iVar12 = dd;
  _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_cancelAllDispatches_003829a4);
  stopTargetExAnims(param_1,PTR_s_stopTargetExAnims_00382c60);
  disableAllSuperpowers(param_1,PTR_s_disableAllSuperpowers_00382ae8);
  iVar13 = target;
  op = PTR_s_playTimeline__00382318;
  _objc_msgSend(*(ID *)(param_1 + target),PTR_s_playTimeline__00382318,6);
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x33);
  if (*(char *)(param_1 + powerUpCandyMagnetActivate) != '\0') {
    CTRSoundMgr::stopSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopSound__00382794,0x69);
  }
  if (*(ID *)(param_1 + candyBubble) != 0) {
    popBubble_(param_1,PTR_s_popBubble__00382b78,*(ID *)(param_1 + candyBubble));
  }
  iVar14 = candy;
  puVar11 = PTR_passTransformationsToChilds_003209bc;
  *(undefined1 *)(param_1 + noCandy) = 1;
  puVar10 = PTR_scaleY_0032095c;
  *(undefined1 *)(*(int *)(param_1 + iVar14) + *(int *)puVar11) = 1;
  iVar19 = candyMain;
  iVar15 = *(int *)puVar10;
  iVar18 = *(int *)PTR_scaleX_00320958;
  *(undefined4 *)(*(int *)(param_1 + candyMain) + iVar15) = 0x3f800000;
  *(undefined4 *)(*(int *)(param_1 + iVar19) + iVar18) = 0x3f800000;
  iVar19 = candyTop;
  *(undefined4 *)(*(int *)(param_1 + candyTop) + iVar15) = 0x3f800000;
  *(undefined4 *)(*(int *)(param_1 + iVar19) + iVar18) = 0x3f800000;
  IVar16 = _objc_msgSend(*(ID *)(param_1 + iVar14),PTR_s_hasTimeline__00382b18,0);
  if ((IVar16 & 0xff) != 0) {
    _objc_msgSend(*(ID *)(param_1 + iVar14),PTR_s_removeTimeline__00382b74,0);
  }
  IVar16 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar16 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar16,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
  puVar10 = PTR_s_addKeyFrame__00382310;
  iVar15 = *(int *)PTR_x_00320964;
  iVar19 = *(int *)PTR_y_00320968;
  uVar20 = FPToFixed(CONCAT44(extraout_s1,*(undefined4 *)(*(int *)(param_1 + iVar14) + iVar19)),0,0,
                     3,0x20);
  uVar21 = FPToFixed(CONCAT44(extraout_s3,*(undefined4 *)(*(int *)(param_1 + iVar14) + iVar15)),0,0,
                     3,0x20);
  uVar20 = FixedToFP(uVar20,0,0,0,0x20);
  uVar21 = FixedToFP(uVar21,0,0,0,0x20);
  Timeline::addKeyFrame_
            (IVar16,PTR_s_addKeyFrame__00382310,
             (KeyFrame)
             (ZEXT1628(CONCAT412(in_stack_ffffffd0,
                                 CONCAT48(in_stack_ffffffcc,CONCAT44((int)uVar20,(int)uVar21)))) <<
             0x60));
  fVar6 = 10.0;
  if (*PTR_DAT_00320914 != '\0') {
    fVar6 = 20.0;
  }
  uVar21 = FPToFixed(CONCAT44(extraout_s3_00,*(undefined4 *)(*(int *)(param_1 + iVar13) + iVar15)),0
                     ,0,3,0x20);
  uVar20 = FixedToFP(CONCAT44(extraout_s1_00,
                              (int)(longlong)
                                   (*(float *)(*(int *)(param_1 + iVar13) + iVar19) + fVar6)),0,0,0,
                     0x20);
  uVar21 = FixedToFP(uVar21,0,0,0,0x20);
  auVar7._4_4_ = (int)uVar20;
  auVar7._0_4_ = (int)uVar21;
  auVar7._8_4_ = in_stack_ffffffcc;
  auVar7._12_4_ = in_stack_ffffffd0;
  auVar7._16_4_ = 0;
  KVar1.field2_0x8 = SUB204(auVar7 << 0x20,0);
  KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar7 << 0x20,4);
  KVar1.field0_0x0 = 0.1;
  KVar1.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar16,puVar10,KVar1);
  KVar2.field3_0xc.field0.field1_0x4 = 0.71;
  KVar2._8_8_ = 0x3f35c28f00000000;
  KVar2.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffcc;
  KVar2.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffd0;
  KVar2.field0_0x0 = 0.0;
  KVar2.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar16,puVar10,KVar2);
  KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffffcc;
  KVar3._8_12_ = ZEXT812(0);
  KVar3.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffffd0;
  KVar3.field0_0x0 = 0.1;
  KVar3.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar16,puVar10,KVar3);
  auVar8._16_4_ = 0;
  auVar8._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
  KVar4.field2_0x8 = SUB204(auVar8 << 0x20,0);
  KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar8 << 0x20,4);
  KVar4.field0_0x0 = 0.0;
  KVar4.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar16,puVar10,KVar4);
  auVar9._16_4_ = 0;
  auVar9._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
  KVar5.field2_0x8 = SUB204(auVar9 << 0x20,0);
  KVar5.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar9 << 0x20,4);
  KVar5.field0_0x0 = 0.1;
  KVar5.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar16,puVar10,KVar5);
  _objc_msgSend(*(ID *)(param_1 + iVar14),PTR_s_addTimeline_withID__0038292c,IVar16,0);
  _objc_msgSend(*(ID *)(param_1 + iVar14),op,0);
  iVar13 = aniPool;
  Timeline::setDelegate_(IVar16,PTR_s_setDelegate__00382240,*(ID *)(param_1 + aniPool));
  _objc_msgSend(*(ID *)(param_1 + iVar13),PTR_s_addChild__00382194,*(undefined4 *)(param_1 + iVar14)
               );
  _objc_msgSend(*(ID *)(param_1 + iVar12),PTR_s_callObject_Selector_Param_afterD_00382a78,
                *(undefined4 *)(param_1 + gameSceneDelegate),PTR_s_gameWon_00382bdc,0,0x40000000);
  calculateScore(param_1,PTR_s_calculateScore_00382c64);
  releaseAllRopes_(param_1,PTR_s_releaseAllRopes__00382b04,0);
  postGameEventToFlurry_andAdditionalParams_
            (param_1,PTR_s_postGameEventToFlurry_andAdditio_00382ae4,0x32f488,0);
  _objc_msgSend(*(ID *)(param_1 + boxGaps),PTR_s_levelWon_003826ec);
  IVar16 = Application::sharedRootController
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar17 = _objc_msgSend(IVar16,PTR_s_getPack_003824ac);
  if ((IVar17 == 0) &&
     (IVar16 = _objc_msgSend(IVar16,PTR_s_getLevel_003824b0), IVar16 == *(ID *)PTR_DAT_003209ac)) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (PTR_CTRPreferences_00387f18,PTR_s_setSuperpowerTutorialShown__00382c68,1);
    return;
  }
  return;
}



// ===== -[GameScene gameLost] @ 0x3728d =====

/* Function Stack Size: 0x8 bytes */

void GameScene::gameLost(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = dd;
  _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_cancelAllDispatches_003829a4);
  _objc_msgSend(*(ID *)(param_1 + target),PTR_s_playTimeline__00382318,5);
  if (*(char *)(param_1 + nightLevel) != '\0') {
    iVar2 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + zz2) + iVar2) = 0;
    *(undefined1 *)(*(int *)(param_1 + zz1) + iVar2) = 0;
  }
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x36);
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_callObject_Selector_Param_afterD_00382a78,param_1,
                PTR_s_animateLevelRestart_0038299c,0,0x3f800000);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + gameSceneDelegate),PTR_s_gameLost_00382ba0);
  return;
}



// ===== -[GameScene postGameEventToFlurry:andAdditionalParams:] @ 0x37389 =====

/* Function Stack Size: 0x10 bytes */

void GameScene::postGameEventToFlurry_andAdditionalParams_
               (ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *puVar1;
  undefined *op;
  undefined *op_00;
  ID IVar2;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  puVar1 = PTR__OBJC_CLASS___NSMutableDictionary_00387f40;
  IVar2 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                     &cf__d__d,*(undefined4 *)(param_1 + pack),IVar2);
  IVar3 = NSNumber::numberWithBool_
                    ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithBool__003826dc,
                     (int)*(char *)(param_1 + superpowerUsed));
  IVar2 = NSMutableDictionary::dictionaryWithObjectsAndKeys_
                    ((ID)puVar1,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar2,&cf_level,IVar3,
                     &cf_superpowers_enabled,0);
  if (param_4 != 0) {
    iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_74 = 0;
    local_84 = 0;
    iStack_70 = iStack_80;
    piStack_6c = local_7c;
    uStack_68 = uStack_78;
    IVar3 = _objc_msgSend(param_4,PTR_s_allKeys_0038294c);
    puVar1 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    IVar4 = _objc_msgSend(IVar3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64
                          ,0x10);
    op_00 = PTR_s_setObject_forKey__00382484;
    op = PTR_s_objectForKey__00382178;
    if (IVar4 != 0) {
      iVar6 = *local_7c;
      do {
        uVar7 = 0;
        do {
          if (*local_7c != iVar6) {
            _objc_enumerationMutation(IVar3);
          }
          uVar8 = *(undefined4 *)(iStack_80 + uVar7 * 4);
          IVar5 = _objc_msgSend(param_4,op,uVar8);
          NSMutableDictionary::setObject_forKey_(IVar2,op_00,IVar5,uVar8);
          uVar7 = uVar7 + 1;
        } while (uVar7 < IVar4);
        IVar4 = _objc_msgSend(IVar3,puVar1,&local_84,auStack_64,0x10);
      } while (IVar4 != 0);
    }
  }
  CTRRootController::logEvent_withParameters_
            ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,param_3,
             IVar2);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene draw] @ 0x37571 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::draw(ID param_1,SEL param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  byte bVar3;
  double dVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *op;
  int iVar13;
  int iVar14;
  float *pfVar15;
  ID IVar16;
  ID IVar17;
  ID IVar18;
  ID IVar19;
  int iVar20;
  int iVar21;
  undefined4 uVar22;
  int iVar23;
  undefined4 extraout_r2;
  int iVar24;
  int extraout_r3;
  int iVar25;
  int iVar26;
  int iVar27;
  int iVar28;
  int iVar29;
  int iVar30;
  uint uVar31;
  undefined4 uVar32;
  char cVar33;
  bool bVar34;
  undefined4 extraout_s1;
  undefined8 uVar35;
  undefined4 extraout_s1_00;
  undefined8 uVar36;
  float fVar37;
  undefined4 extraout_s3;
  undefined8 uVar38;
  undefined8 extraout_d1;
  undefined4 uVar39;
  undefined4 extraout_s3_00;
  undefined8 extraout_d1_00;
  undefined8 extraout_d1_01;
  float fVar40;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 uVar41;
  undefined4 extraout_s5_02;
  float fVar42;
  undefined8 uVar43;
  float fVar44;
  undefined4 extraout_s9;
  undefined4 extraout_s9_00;
  undefined4 extraout_s9_01;
  undefined4 uVar45;
  undefined4 extraout_s9_02;
  undefined8 extraout_d5;
  undefined4 uVar46;
  undefined4 extraout_s11;
  undefined8 extraout_d5_00;
  undefined8 extraout_d5_01;
  float fVar47;
  float fVar48;
  undefined8 extraout_d7;
  undefined4 uVar50;
  undefined4 extraout_s15;
  undefined8 uVar49;
  undefined8 extraout_d7_00;
  undefined8 extraout_d7_01;
  int *piVar53;
  undefined1 in_q4 [16];
  undefined1 auVar51 [16];
  undefined1 auVar52 [16];
  undefined8 unaff_d12;
  undefined8 uVar54;
  undefined8 uVar55;
  undefined8 unaff_d15;
  double dVar56;
  undefined4 uVar57;
  undefined4 uVar58;
  undefined4 local_af8;
  int iStack_af4;
  int *local_af0;
  undefined4 uStack_aec;
  undefined4 local_ae8;
  int iStack_ae4;
  int *piStack_ae0;
  undefined4 uStack_adc;
  ID local_ad8;
  undefined *local_ad4;
  undefined4 local_ad0;
  int iStack_acc;
  int *local_ac8;
  undefined4 uStack_ac4;
  undefined4 local_ac0;
  int iStack_abc;
  int *piStack_ab8;
  undefined4 uStack_ab4;
  undefined4 local_ab0;
  int iStack_aac;
  int *local_aa8;
  undefined4 uStack_aa4;
  undefined4 local_aa0;
  int iStack_a9c;
  int *piStack_a98;
  undefined4 uStack_a94;
  undefined4 local_a90;
  int iStack_a8c;
  int *local_a88;
  undefined4 uStack_a84;
  undefined4 local_a80;
  int iStack_a7c;
  int *piStack_a78;
  undefined4 uStack_a74;
  undefined4 local_a70;
  int iStack_a6c;
  int *local_a68;
  undefined4 uStack_a64;
  undefined4 local_a60;
  int iStack_a5c;
  int *piStack_a58;
  undefined4 uStack_a54;
  undefined4 local_a50;
  int iStack_a4c;
  int *local_a48;
  undefined4 uStack_a44;
  undefined4 local_a40;
  int iStack_a3c;
  int *piStack_a38;
  undefined4 uStack_a34;
  undefined4 local_a30;
  int iStack_a2c;
  int *local_a28;
  undefined4 uStack_a24;
  undefined4 local_a20;
  int iStack_a1c;
  int *piStack_a18;
  undefined4 uStack_a14;
  undefined4 local_a10;
  int iStack_a0c;
  int *local_a08;
  undefined4 uStack_a04;
  undefined4 local_a00;
  int iStack_9fc;
  int *piStack_9f8;
  undefined4 uStack_9f4;
  undefined4 local_9f0;
  int iStack_9ec;
  int *local_9e8;
  undefined4 uStack_9e4;
  undefined4 local_9e0;
  int iStack_9dc;
  int *piStack_9d8;
  undefined4 uStack_9d4;
  undefined4 local_9d0;
  int iStack_9cc;
  int *local_9c8;
  undefined4 uStack_9c4;
  undefined4 local_9c0;
  int iStack_9bc;
  int *piStack_9b8;
  undefined4 uStack_9b4;
  undefined4 local_9b0;
  int iStack_9ac;
  int *local_9a8;
  undefined4 uStack_9a4;
  undefined4 local_9a0;
  int iStack_99c;
  int *piStack_998;
  undefined4 uStack_994;
  undefined4 local_990;
  int iStack_98c;
  int *local_988;
  undefined4 uStack_984;
  undefined4 local_980;
  int iStack_97c;
  int *piStack_978;
  undefined4 uStack_974;
  undefined4 local_970;
  int iStack_96c;
  int *local_968;
  undefined4 uStack_964;
  undefined4 local_960;
  int iStack_95c;
  int *piStack_958;
  undefined4 uStack_954;
  undefined4 local_950;
  int iStack_94c;
  int *local_948;
  undefined4 uStack_944;
  undefined4 local_940;
  int iStack_93c;
  int *piStack_938;
  undefined4 uStack_934;
  undefined4 local_930;
  int iStack_92c;
  int *local_928;
  undefined4 uStack_924;
  undefined4 local_920;
  int iStack_91c;
  int *piStack_918;
  undefined4 uStack_914;
  undefined4 local_910;
  int iStack_90c;
  int *local_908;
  undefined4 uStack_904;
  undefined4 local_900;
  int iStack_8fc;
  int *piStack_8f8;
  undefined4 uStack_8f4;
  undefined4 local_8f0;
  int iStack_8ec;
  int *local_8e8;
  undefined4 uStack_8e4;
  undefined4 local_8e0;
  int iStack_8dc;
  int *piStack_8d8;
  undefined4 uStack_8d4;
  undefined4 local_8d0;
  int iStack_8cc;
  int *local_8c8;
  undefined4 uStack_8c4;
  undefined4 local_8c0;
  int iStack_8bc;
  int *piStack_8b8;
  undefined4 uStack_8b4;
  undefined4 local_8b0;
  int iStack_8ac;
  int *local_8a8;
  undefined4 uStack_8a4;
  undefined4 local_8a0;
  int iStack_89c;
  int *piStack_898;
  undefined4 uStack_894;
  undefined4 local_890;
  int iStack_88c;
  int *local_888;
  undefined4 uStack_884;
  undefined4 local_880;
  int iStack_87c;
  int *piStack_878;
  undefined4 uStack_874;
  undefined4 local_870;
  int iStack_86c;
  int *local_868;
  undefined4 uStack_864;
  undefined4 local_860;
  int iStack_85c;
  int *piStack_858;
  undefined4 uStack_854;
  undefined4 local_850;
  int iStack_84c;
  int *local_848;
  undefined4 uStack_844;
  undefined4 local_840;
  int iStack_83c;
  int *piStack_838;
  undefined4 uStack_834;
  ID local_830;
  undefined4 local_82c;
  int iStack_828;
  int *local_824;
  undefined4 uStack_820;
  undefined4 local_81c;
  int iStack_818;
  int *piStack_814;
  undefined4 uStack_810;
  undefined4 local_80c;
  int iStack_808;
  int *local_804;
  undefined4 uStack_800;
  undefined4 local_7fc;
  int iStack_7f8;
  int *piStack_7f4;
  undefined4 uStack_7f0;
  undefined4 local_7ec;
  int iStack_7e8;
  int *local_7e4;
  undefined4 uStack_7e0;
  undefined4 local_7dc;
  int iStack_7d8;
  int *piStack_7d4;
  undefined4 uStack_7d0;
  undefined4 local_7cc;
  int iStack_7c8;
  int *local_7c4;
  undefined4 uStack_7c0;
  undefined4 local_7bc;
  int iStack_7b8;
  int *piStack_7b4;
  undefined4 uStack_7b0;
  undefined4 local_7ac;
  int iStack_7a8;
  int *local_7a4;
  undefined4 uStack_7a0;
  undefined4 local_79c;
  int iStack_798;
  int *piStack_794;
  undefined4 uStack_790;
  undefined4 local_78c;
  int iStack_788;
  int *local_784;
  undefined4 uStack_780;
  undefined4 local_77c;
  int iStack_778;
  int *piStack_774;
  undefined4 uStack_770;
  ID local_76c;
  undefined *local_768;
  undefined1 auStack_764 [64];
  undefined1 auStack_724 [64];
  undefined1 auStack_6e4 [64];
  undefined1 auStack_6a4 [64];
  undefined1 auStack_664 [64];
  undefined1 auStack_624 [64];
  undefined1 auStack_5e4 [64];
  undefined1 auStack_5a4 [64];
  undefined1 auStack_564 [64];
  undefined1 auStack_524 [64];
  undefined1 auStack_4e4 [64];
  undefined1 auStack_4a4 [64];
  undefined1 auStack_464 [64];
  undefined1 auStack_424 [64];
  undefined1 auStack_3e4 [64];
  undefined1 auStack_3a4 [64];
  undefined1 auStack_364 [64];
  undefined1 auStack_324 [64];
  undefined1 auStack_2e4 [64];
  undefined1 auStack_2a4 [64];
  undefined1 auStack_264 [64];
  undefined1 auStack_224 [64];
  undefined1 auStack_1e4 [64];
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [68];
  undefined8 local_60;
  undefined8 uStack_58;
  
  local_60 = in_q4._0_8_;
  uStack_58 = in_q4._8_8_;
  iVar14 = *(int *)PTR____stack_chk_guard_003208fc;
  _glClear(0x4000);
  local_768 = PTR_GameScene_0038890c;
  local_76c = param_1;
  BaseElement::preDraw((ID)&local_76c,PTR_s_preDraw_00382c6c);
  iVar26 = camera;
  _objc_msgSend(*(ID *)(param_1 + camera),PTR_s_applyCameraTransformation_00382c70);
  _glEnable(0xde1);
  _glDisable(0xbe2);
  iVar21 = back;
  puVar10 = PTR_pos_00320b30;
  _objc_msgSend(*(ID *)(param_1 + back),PTR_s_updateWithCameraPos__00382c74,
                *(undefined4 *)(*(int *)(param_1 + iVar26) + *(int *)PTR_pos_00320b30),
                *(undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + iVar26) + 4));
  op = PTR_s_draw_003821dc;
  _objc_msgSend(*(ID *)(param_1 + iVar21),PTR_s_draw_003821dc);
  _glEnable(0xbe2);
  _glBlendFunc(1,0x303);
  puVar7 = PTR_DAT_003209a4;
  puVar6 = PTR_DAT_00320924;
  pfVar15 = (float *)(mapHeight + param_1);
  if (*(float *)PTR_DAT_00320924 < *pfVar15) {
    auVar1._8_8_ = 0;
    auVar1._0_8_ = in_q4._8_8_;
    in_q4 = auVar1 << 0x40;
    if (*PTR_DAT_00320914 != '\0') {
      in_q4._0_4_ = 0x40800000;
    }
    IVar16 = Application::sharedRootController
                       ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar16 = _objc_msgSend(IVar16,PTR_s_getPack_003824ac);
    if ((*puVar7 == '\0') || (IVar16 != 0x10)) {
      uVar22 = *(undefined4 *)(&DAT_00316248 + IVar16 * 4);
    }
    else {
      uVar22 = 0x164;
    }
    IVar17 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,uVar22);
    if (IVar16 == 0) {
      iVar21 = 1;
    }
    else {
      iVar21 = 2;
      if (IVar16 == 9) {
        iVar21 = 1;
      }
    }
    iVar27 = *(int *)(IVar17 + *(int *)PTR_quadRects_00320cb0) + iVar21 * 0x10;
    uVar35 = FloatVectorAdd(in_q4._0_8_,CONCAT44(extraout_s1,*(undefined4 *)(iVar27 + 4)),2);
    fVar44 = *(float *)(iVar27 + 0xc) + in_q4._0_4_ * -2.0;
    uVar38 = FloatVectorAdd(in_q4._0_8_,
                            CONCAT44(extraout_s3,
                                     *(undefined4 *)
                                      (*(int *)(IVar17 + *(int *)PTR_quadOffsets_00320cac) +
                                       iVar21 * 8 + 4)),2);
    FUN_0009ef24(fVar44,IVar17,
                 *(undefined4 *)(*(int *)(IVar17 + *(int *)PTR_quadRects_00320cb0) + iVar21 * 0x10),
                 (int)uVar35,*(undefined4 *)(iVar27 + 8),fVar44,0,(int)uVar38);
  }
  puVar9 = PTR_DAT_003209a4;
  puVar7 = PTR_DAT_00320928;
  if (*(float *)PTR_DAT_00320928 < *(float *)(mapWidth + param_1)) {
    auVar2._8_8_ = 0;
    auVar2._0_8_ = in_q4._8_8_;
    auVar51 = auVar2 << 0x40;
    if (*PTR_DAT_00320914 != '\0') {
      auVar51._0_4_ = 0x40800000;
    }
    IVar16 = Application::sharedRootController
                       ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar16 = _objc_msgSend(IVar16,PTR_s_getPack_003824ac);
    if ((*puVar9 == '\0') || (IVar16 != 0x10)) {
      uVar22 = *(undefined4 *)(&DAT_00316248 + IVar16 * 4);
    }
    else {
      uVar22 = 0x164;
    }
    IVar16 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,uVar22);
    iVar21 = *(int *)(IVar16 + *(int *)PTR_quadRects_00320cb0);
    uVar32 = *(undefined4 *)(iVar21 + 0x1c);
    fVar44 = *(float *)(iVar21 + 0x18) + auVar51._0_4_ * -2.0;
    uVar22 = *(undefined4 *)(iVar21 + 0x14);
    auVar52._0_8_ = auVar51._0_8_;
    uVar35 = FloatVectorAdd(auVar52._0_8_,CONCAT44(extraout_s1_00,*(undefined4 *)(iVar21 + 0x10)),2)
    ;
    auVar52._12_4_ = auVar51._12_4_;
    auVar52._8_4_ = *(undefined4 *)(*(int *)(IVar16 + *(int *)PTR_quadOffsets_00320cac) + 8);
    if (*puVar9 != '\0') {
      _glScalef(0x3f800000,0x3f977777,0x3f800000,fVar44);
    }
    uVar38 = FloatVectorAdd(auVar52._0_8_,auVar52._8_8_,2);
    FUN_0009ef24((int)uVar38,IVar16,(int)uVar35,uVar22,fVar44,uVar32,(int)uVar38,0);
    if (*puVar9 == '\0') goto LAB_00037950;
    _glScalef(0x3f800000,0x3f585689,0x3f800000);
  }
  if ((*PTR_DAT_003209a4 != '\0') && (*pfVar15 <= *(float *)puVar6)) {
    _glScalef(0x3f800000,0x3f977777,0x3f800000);
  }
LAB_00037950:
  puVar9 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar22 = 0;
  iVar21 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar53 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar32 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_77c = 0;
  local_78c = 0;
  IVar17 = *(ID *)(param_1 + earthAnims);
  iStack_788 = iVar21;
  local_784 = piVar53;
  uStack_780 = uVar32;
  iStack_778 = iVar21;
  piStack_774 = piVar53;
  uStack_770 = uVar32;
  IVar16 = _objc_msgSend(IVar17,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_78c,
                         auStack_a4,0x10);
  if (IVar16 != 0) {
    iVar27 = *local_784;
    do {
      uVar31 = 0;
      do {
        if (*local_784 != iVar27) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_788 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_78c,auStack_a4,0x10);
    } while (IVar16 != 0);
  }
  if ((*PTR_DAT_003209a4 != '\0') && (*pfVar15 <= *(float *)puVar6)) {
    _glScalef(0x3f800000,0x3f585689,0x3f800000);
  }
  _objc_msgSend(*(ID *)(param_1 + decalsLayer),op);
  _objc_msgSend(*(ID *)(param_1 + pollenDrawer),op);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _glBlendFunc(1,0x303);
  _objc_msgSend(*(ID *)(param_1 + gravityButton),op);
  iVar27 = drawings;
  IVar17 = *(ID *)(param_1 + drawings);
  local_7ac = uVar22;
  iStack_7a8 = iVar21;
  local_7a4 = piVar53;
  uStack_7a0 = uVar32;
  local_79c = uVar22;
  iStack_798 = iVar21;
  piStack_794 = piVar53;
  uStack_790 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_7ac,auStack_e4,0x10);
  if (IVar16 != 0) {
    iVar28 = *local_7a4;
    do {
      uVar31 = 0;
      do {
        if (*local_7a4 != iVar28) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_7a8 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_7ac,auStack_e4,0x10);
    } while (IVar16 != 0);
  }
  _objc_msgSend(*(ID *)(param_1 + boxGaps),op);
  IVar16 = *(ID *)(param_1 + support);
  if ((IVar16 != 0) && (*(char *)(IVar16 + *(int *)PTR_visible_003209d4) != '\0')) {
    _objc_msgSend(IVar16,op);
  }
  iVar28 = antimagnetFlash;
  _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),op);
  IVar16 = *(ID *)(param_1 + target);
  if ((IVar16 != 0) && (*(char *)(IVar16 + *(int *)PTR_visible_003209d4) != '\0')) {
    _objc_msgSend(IVar16,op);
  }
  IVar16 = *(ID *)(param_1 + targetex);
  if ((IVar16 != 0) && (*(char *)(IVar16 + *(int *)PTR_visible_003209d4) != '\0')) {
    _objc_msgSend(IVar16,op);
  }
  IVar16 = *(ID *)(param_1 + zz2);
  if ((IVar16 != 0) && (*(char *)(IVar16 + *(int *)PTR_visible_003209d4) != '\0')) {
    _objc_msgSend(IVar16,op);
  }
  IVar16 = *(ID *)(param_1 + zz1);
  if ((IVar16 != 0) && (*(char *)(IVar16 + *(int *)PTR_visible_003209d4) != '\0')) {
    _objc_msgSend(IVar16,op);
  }
  _glBlendFunc(1,0x303);
  IVar17 = *(ID *)(param_1 + tutorials);
  local_7cc = uVar22;
  iStack_7c8 = iVar21;
  local_7c4 = piVar53;
  uStack_7c0 = uVar32;
  local_7bc = uVar22;
  iStack_7b8 = iVar21;
  piStack_7b4 = piVar53;
  uStack_7b0 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_7cc,auStack_124,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_7c4;
    do {
      uVar31 = 0;
      do {
        if (*local_7c4 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_7c8 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_7cc,auStack_124,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + razors);
  local_7ec = uVar22;
  iStack_7e8 = iVar21;
  local_7e4 = piVar53;
  uStack_7e0 = uVar32;
  local_7dc = uVar22;
  iStack_7d8 = iVar21;
  piStack_7d4 = piVar53;
  uStack_7d0 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_7ec,auStack_164,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_7e4;
    do {
      uVar31 = 0;
      do {
        if (*local_7e4 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_7e8 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_7ec,auStack_164,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + loads);
  local_80c = uVar22;
  iStack_808 = iVar21;
  local_804 = piVar53;
  uStack_800 = uVar32;
  local_7fc = uVar22;
  iStack_7f8 = iVar21;
  piStack_7f4 = piVar53;
  uStack_7f0 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_80c,auStack_1a4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_804;
    do {
      uVar31 = 0;
      do {
        if (*local_804 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_808 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_80c,auStack_1a4,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + rotatedCircles);
  local_82c = uVar22;
  iStack_828 = iVar21;
  local_824 = piVar53;
  uStack_820 = uVar32;
  local_81c = uVar22;
  iStack_818 = iVar21;
  piStack_814 = piVar53;
  uStack_810 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_82c,auStack_1e4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_824;
    do {
      uVar31 = 0;
      do {
        if (*local_824 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_828 + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_82c,auStack_1e4,0x10);
    } while (IVar16 != 0);
  }
  local_830 = NSSortDescriptor::sortDescriptorWithKey_ascending_
                        ((ID)PTR__OBJC_CLASS___NSSortDescriptor_00388090,
                         PTR_s_sortDescriptorWithKey_ascending__00382c78,&cf_activeSetTime,1);
  IVar16 = NSArray::arrayWithObjects_count_
                     ((ID)PTR__OBJC_CLASS___NSArray_00387fd8,PTR_s_arrayWithObjects_count__003828fc,
                      &local_830,1);
  IVar17 = NSMutableArray::new((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,PTR_s_new_00382974);
  IVar17 = NSMutableArray::autorelease(IVar17,PTR_s_autorelease_003822c0);
  iVar29 = transporters;
  IVar18 = *(ID *)(param_1 + transporters);
  local_850 = uVar22;
  iStack_84c = iVar21;
  local_848 = piVar53;
  uStack_844 = uVar32;
  local_840 = uVar22;
  iStack_83c = iVar21;
  piStack_838 = piVar53;
  uStack_834 = uVar32;
  IVar19 = _objc_msgSend(IVar18,puVar9,&local_850,auStack_224,0x10);
  puVar5 = PTR_s_addObject__00382160;
  if (IVar19 != 0) {
    iVar30 = *local_848;
    do {
      uVar31 = 0;
      do {
        if (*local_848 != iVar30) {
          _objc_enumerationMutation(IVar18);
        }
        NSMutableArray::addObject_(IVar17,puVar5,*(undefined4 *)(iStack_84c + uVar31 * 4));
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar19);
      IVar19 = _objc_msgSend(IVar18,puVar9,&local_850,auStack_224,0x10);
    } while (IVar19 != 0);
  }
  NSMutableArray::sortUsingDescriptors_(IVar17,PTR_s_sortUsingDescriptors__00382c7c,IVar16);
  local_870 = uVar22;
  iStack_86c = iVar21;
  local_868 = piVar53;
  uStack_864 = uVar32;
  local_860 = uVar22;
  iStack_85c = iVar21;
  piStack_858 = piVar53;
  uStack_854 = uVar32;
  IVar16 = NSMutableArray::countByEnumeratingWithState_objects_count_
                     (IVar17,puVar9,&local_870,auStack_264,0x10);
  puVar8 = PTR_s_drawTransporter__00382c80;
  puVar5 = PTR_s_isManual_00382ab0;
  if (IVar16 != 0) {
    iVar30 = *local_868;
    do {
      uVar31 = 0;
      do {
        if (*local_868 != iVar30) {
          _objc_enumerationMutation(IVar17);
        }
        IVar19 = *(ID *)(iStack_86c + uVar31 * 4);
        IVar18 = _objc_msgSend(IVar19,puVar5);
        if (IVar18 == 1) {
          drawTransporter_(param_1,puVar8,IVar19);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = NSMutableArray::countByEnumeratingWithState_objects_count_
                         (IVar17,puVar9,&local_870,auStack_264,0x10);
    } while (IVar16 != 0);
  }
  IVar16 = *(ID *)(param_1 + iVar29);
  local_890 = uVar22;
  iStack_88c = iVar21;
  local_888 = piVar53;
  uStack_884 = uVar32;
  local_880 = uVar22;
  iStack_87c = iVar21;
  piStack_878 = piVar53;
  uStack_874 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_890,auStack_2a4,0x10);
  puVar8 = PTR_s_drawTransporter__00382c80;
  puVar5 = PTR_s_isManual_00382ab0;
  if (IVar17 != 0) {
    iVar29 = *local_888;
    do {
      uVar31 = 0;
      do {
        if (*local_888 != iVar29) {
          _objc_enumerationMutation(IVar16);
        }
        IVar19 = *(ID *)(iStack_88c + uVar31 * 4);
        IVar18 = _objc_msgSend(IVar19,puVar5);
        if (IVar18 == 0) {
          drawTransporter_(param_1,puVar8,IVar19);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_890,auStack_2a4,0x10);
    } while (IVar17 != 0);
  }
  IVar17 = *(ID *)(param_1 + bubbles);
  local_8b0 = uVar22;
  iStack_8ac = iVar21;
  local_8a8 = piVar53;
  uStack_8a4 = uVar32;
  local_8a0 = uVar22;
  iStack_89c = iVar21;
  piStack_898 = piVar53;
  uStack_894 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_8b0,auStack_2e4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_8a8;
    do {
      uVar31 = 0;
      do {
        if (*local_8a8 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_8ac + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_8b0,auStack_2e4,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + pumps);
  local_8d0 = uVar22;
  iStack_8cc = iVar21;
  local_8c8 = piVar53;
  uStack_8c4 = uVar32;
  local_8c0 = uVar22;
  iStack_8bc = iVar21;
  piStack_8b8 = piVar53;
  uStack_8b4 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_8d0,auStack_324,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_8c8;
    do {
      uVar31 = 0;
      do {
        if (*local_8c8 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_8cc + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_8d0,auStack_324,0x10);
    } while (IVar16 != 0);
  }
  IVar16 = *(ID *)(param_1 + spikes);
  uVar57 = 0x10;
  local_8f0 = uVar22;
  iStack_8ec = iVar21;
  local_8e8 = piVar53;
  uStack_8e4 = uVar32;
  local_8e0 = uVar22;
  iStack_8dc = iVar21;
  piStack_8d8 = piVar53;
  uStack_8d4 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_8f0,auStack_364,0x10);
  iVar29 = activeSuperPower;
  puVar12 = PTR_t2_00320c8c;
  puVar11 = PTR_t1_00320c88;
  puVar8 = PTR_DAT_00320944;
  puVar5 = PTR_DAT_00320914;
  uVar58 = DAT_00038268;
  if (IVar17 != 0) {
    uVar54 = CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),DAT_00038264);
    iVar30 = *local_8e8;
    uVar35 = extraout_d1;
    uVar41 = extraout_s5;
    uVar45 = extraout_s9;
    uVar38 = extraout_d5;
    uVar49 = extraout_d7;
    do {
      uVar31 = 0;
      do {
        uVar46 = (undefined4)((ulonglong)uVar38 >> 0x20);
        uVar39 = (undefined4)((ulonglong)uVar35 >> 0x20);
        uVar50 = (undefined4)((ulonglong)uVar49 >> 0x20);
        if (*local_8e8 != iVar30) {
          _objc_enumerationMutation(IVar16);
          uVar41 = extraout_s5_00;
          uVar45 = extraout_s9_00;
          uVar50 = extraout_s15;
          uVar39 = extraout_s3_00;
          uVar46 = extraout_s11;
        }
        IVar18 = *(ID *)(iStack_8ec + uVar31 * 4);
        if (*(int *)(param_1 + iVar29) == 0) {
          uVar36 = 0;
        }
        else {
          uVar36 = uVar54;
          if (((*puVar8 & *puVar5) == 0) &&
             (uVar36 = 0x41f0000041f00000, *puVar8 != 0 || *puVar5 != 0)) {
            uVar36 = CONCAT44(0x41f00000,uVar58);
          }
        }
        fVar42 = ((float *)(*(int *)puVar11 + IVar18))[1];
        fVar48 = ((float *)(*(int *)puVar12 + IVar18))[1];
        uVar49 = CONCAT44(uVar50,fVar48);
        bVar3 = (byte)(((uint)(fVar42 == fVar48) << 0x1e) >> 0x18);
        fVar44 = *(float *)(*(int *)puVar12 + IVar18);
        cVar33 = -((char)((byte)(((uint)(fVar42 < fVar48) << 0x1f) >> 0x18) | bVar3) >> 7);
        fVar47 = *(float *)(*(int *)puVar11 + IVar18);
        pfVar15 = (float *)(*(int *)(param_1 + iVar26) + *(int *)puVar10);
        fVar40 = *pfVar15;
        fVar37 = pfVar15[1];
        uVar35 = CONCAT44(uVar39,fVar37);
        uVar38 = uVar49;
        if (cVar33 != '\0') {
          uVar38 = CONCAT44(uVar50,fVar42);
        }
        uVar55 = FloatVectorSub(uVar38,uVar36,2,0x20);
        if (!(bool)(bVar3 >> 6) && (bool)cVar33 == (NAN(fVar42) || NAN(fVar48))) {
          uVar49 = CONCAT44(uVar50,fVar42);
        }
        uVar43 = FloatVectorAdd(uVar36,uVar49,2);
        uVar38 = FloatVectorAdd(CONCAT44(uVar41,fVar40),CONCAT44(uVar46,*(undefined4 *)puVar7),2);
        fVar42 = fVar44;
        if (fVar47 < fVar44) {
          fVar42 = fVar47;
        }
        uVar49 = FloatVectorSub(CONCAT44(uVar45,fVar42),uVar36,2,0x20);
        unaff_d15 = FloatVectorAdd(uVar35,CONCAT44((int)((ulonglong)unaff_d15 >> 0x20),
                                                   *(undefined4 *)puVar6),2);
        if (fVar44 < fVar47) {
          fVar44 = fVar47;
        }
        uVar36 = FloatVectorAdd(uVar36,CONCAT44(uVar45,fVar44),2);
        bVar34 = fVar40 <= (float)uVar36;
        if ((fVar37 <= (float)uVar43) &&
           ((float)uVar55 <= (float)unaff_d15 && ((float)uVar49 <= (float)uVar38 && bVar34))) {
          _objc_msgSend(IVar18,op,(uint)((float)uVar49 <= (float)uVar38 && bVar34),(uint)bVar34,
                        uVar57);
          uVar35 = extraout_d1_00;
          uVar41 = extraout_s5_01;
          uVar45 = extraout_s9_01;
          uVar38 = extraout_d5_00;
          uVar49 = extraout_d7_00;
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      uVar57 = 0x10;
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_8f0,auStack_364,0x10);
      uVar35 = extraout_d1_01;
      uVar41 = extraout_s5_02;
      uVar45 = extraout_s9_02;
      uVar38 = extraout_d5_01;
      uVar49 = extraout_d7_01;
    } while (IVar17 != 0);
  }
  IVar16 = *(ID *)(param_1 + rockets);
  local_910 = uVar22;
  iStack_90c = iVar21;
  local_908 = piVar53;
  uStack_904 = uVar32;
  local_900 = uVar22;
  iStack_8fc = iVar21;
  piStack_8f8 = piVar53;
  uStack_8f4 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_910,auStack_3a4,0x10);
  puVar6 = PTR_state_00320b68;
  if (IVar17 != 0) {
    iVar29 = *local_908;
    do {
      uVar31 = 0;
      do {
        if (*local_908 != iVar29) {
          _objc_enumerationMutation(IVar16);
        }
        IVar18 = *(ID *)(iStack_90c + uVar31 * 4);
        if (*(int *)(IVar18 + *(int *)puVar6) == 0) {
          _objc_msgSend(IVar18,op);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_910,auStack_3a4,0x10);
    } while (IVar17 != 0);
  }
  IVar17 = *(ID *)(param_1 + bouncers);
  local_930 = uVar22;
  iStack_92c = iVar21;
  local_928 = piVar53;
  uStack_924 = uVar32;
  local_920 = uVar22;
  iStack_91c = iVar21;
  piStack_918 = piVar53;
  uStack_914 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_930,auStack_3e4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_928;
    do {
      uVar31 = 0;
      do {
        if (*local_928 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_92c + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_930,auStack_3e4,0x10);
    } while (IVar16 != 0);
  }
  IVar16 = *(ID *)(param_1 + socks);
  local_950 = uVar22;
  iStack_94c = iVar21;
  local_948 = piVar53;
  uStack_944 = uVar32;
  local_940 = uVar22;
  iStack_93c = iVar21;
  piStack_938 = piVar53;
  uStack_934 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_950,auStack_424,0x10);
  puVar6 = PTR_DAT_00320914;
  dVar4 = DAT_00038270;
  if (IVar17 != 0) {
    iVar29 = *local_948;
    iVar30 = *(int *)PTR_y_00320968;
    do {
      uVar31 = 0;
      do {
        if (*local_948 != iVar29) {
          _objc_enumerationMutation(IVar16);
        }
        IVar18 = *(ID *)(iStack_94c + uVar31 * 4);
        pfVar15 = (float *)(IVar18 + iVar30);
        dVar56 = 25.0;
        if (*puVar6 != '\0') {
          dVar56 = dVar4;
        }
        *pfVar15 = (float)((double)*pfVar15 - dVar56);
        _objc_msgSend(IVar18,op);
        uVar31 = uVar31 + 1;
        dVar56 = 25.0;
        if (*puVar6 != '\0') {
          dVar56 = dVar4;
        }
        *pfVar15 = (float)(dVar56 + (double)*pfVar15);
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_950,auStack_424,0x10);
    } while (IVar17 != 0);
  }
  iVar29 = tubes;
  IVar17 = *(ID *)(param_1 + tubes);
  local_970 = uVar22;
  iStack_96c = iVar21;
  local_968 = piVar53;
  uStack_964 = uVar32;
  local_960 = uVar22;
  iStack_95c = iVar21;
  piStack_958 = piVar53;
  uStack_954 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_970,auStack_464,0x10);
  puVar6 = PTR_s_drawBack_00382c84;
  if (IVar16 != 0) {
    iVar30 = *local_968;
    do {
      uVar31 = 0;
      do {
        if (*local_968 != iVar30) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_96c + uVar31 * 4),puVar6);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_970,auStack_464,0x10);
    } while (IVar16 != 0);
  }
  _glBlendFunc(0x302,0x303);
  iVar30 = bungees;
  IVar17 = *(ID *)(param_1 + bungees);
  local_990 = uVar22;
  iStack_98c = iVar21;
  local_988 = piVar53;
  uStack_984 = uVar32;
  local_980 = uVar22;
  iStack_97c = iVar21;
  piStack_978 = piVar53;
  uStack_974 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_990,auStack_4a4,0x10);
  puVar6 = PTR_s_drawBack_00382c84;
  if (IVar16 != 0) {
    iVar25 = *local_988;
    do {
      uVar31 = 0;
      do {
        if (*local_988 != iVar25) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_98c + uVar31 * 4),puVar6);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_990,auStack_4a4,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + iVar30);
  local_9b0 = uVar22;
  iStack_9ac = iVar21;
  local_9a8 = piVar53;
  uStack_9a4 = uVar32;
  local_9a0 = uVar22;
  iStack_99c = iVar21;
  piStack_998 = piVar53;
  uStack_994 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_9b0,auStack_4e4,0x10);
  if (IVar16 != 0) {
    iVar25 = *local_9a8;
    do {
      uVar31 = 0;
      do {
        if (*local_9a8 != iVar25) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_9ac + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_9b0,auStack_4e4,0x10);
    } while (IVar16 != 0);
  }
  _glBlendFunc(1,0x303);
  IVar17 = *(ID *)(param_1 + ghosts);
  local_9d0 = uVar22;
  iStack_9cc = iVar21;
  local_9c8 = piVar53;
  uStack_9c4 = uVar32;
  local_9c0 = uVar22;
  iStack_9bc = iVar21;
  piStack_9b8 = piVar53;
  uStack_9b4 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_9d0,auStack_524,0x10);
  if (IVar16 != 0) {
    iVar25 = *local_9c8;
    do {
      uVar31 = 0;
      do {
        if (*local_9c8 != iVar25) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_9cc + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_9d0,auStack_524,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + stars);
  local_9f0 = uVar22;
  iStack_9ec = iVar21;
  local_9e8 = piVar53;
  uStack_9e4 = uVar32;
  local_9e0 = uVar22;
  iStack_9dc = iVar21;
  piStack_9d8 = piVar53;
  uStack_9d4 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_9f0,auStack_564,0x10);
  if (IVar16 != 0) {
    iVar25 = *local_9e8;
    do {
      uVar31 = 0;
      do {
        if (*local_9e8 != iVar25) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_9ec + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_9f0,auStack_564,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + hiddenElements);
  uVar58 = 0x10;
  local_a10 = uVar22;
  iStack_a0c = iVar21;
  local_a08 = piVar53;
  uStack_a04 = uVar32;
  local_a00 = uVar22;
  iStack_9fc = iVar21;
  piStack_9f8 = piVar53;
  uStack_9f4 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_a10,auStack_5a4,0x10);
  if (IVar16 != 0) {
    iVar25 = *local_a08;
    do {
      uVar31 = 0;
      do {
        if (*local_a08 != iVar25) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_a0c + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      uVar58 = 0x10;
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_a10,auStack_5a4,0x10);
    } while (IVar16 != 0);
  }
  iVar13 = candy;
  iVar25 = isCandyInLantern;
  puVar10 = PTR_pos_00320bdc;
  puVar7 = PTR_matPoint_00320ad8;
  puVar6 = PTR_y_00320968;
  if ((*(char *)(param_1 + noCandy) == '\0') &&
     (iVar20 = *(int *)(param_1 + candy), *(int *)(iVar20 + *(int *)PTR_targetSock_00320ae0) == 0))
  {
    if (*(char *)(param_1 + isCandyInLantern) == '\0') {
      *(undefined4 *)(iVar20 + *(int *)PTR_x_00320964) =
           *(undefined4 *)
            (*(int *)(iVar20 + *(int *)PTR_matPoint_00320ad8) + *(int *)PTR_pos_00320bdc);
      *(undefined4 *)(*(int *)(param_1 + iVar13) + *(int *)puVar6) =
           *(undefined4 *)
            (*(int *)(*(int *)(param_1 + iVar13) + *(int *)puVar7) + *(int *)puVar10 + 4);
    }
    iVar20 = magnetEffect;
    if (*(char *)(param_1 + powerUpCandyMagnetActivate) != '\0') {
      iVar23 = *(int *)PTR_y_00320968;
      *(undefined4 *)(*(int *)PTR_x_00320964 + *(int *)(param_1 + magnetEffect)) =
           *(undefined4 *)(*(int *)(param_1 + iVar13) + *(int *)PTR_x_00320964);
      iVar24 = *(int *)(param_1 + iVar20);
      uVar57 = *(undefined4 *)(*(int *)(param_1 + iVar13) + iVar23);
      *(undefined4 *)(iVar24 + iVar23) = uVar57;
      _objc_msgSend(*(ID *)(param_1 + iVar20),op,uVar57,iVar23,iVar24,uVar58);
    }
    _objc_msgSend(*(ID *)(param_1 + iVar13),op);
    iVar13 = candyBlink;
    IVar16 = _objc_msgSend(*(ID *)(param_1 + candyBlink),PTR_s_getCurrentTimeline_003829e4);
    if (IVar16 != 0) {
      uVar31 = *(uint *)(IVar16 + *(int *)PTR_state_00320cbc);
      bVar34 = uVar31 == 1;
      if (bVar34) {
        uVar31 = (uint)*(byte *)(param_1 + iVar25);
      }
      if (bVar34 && uVar31 == 0) {
        _glBlendFunc(0x302,1);
        _objc_msgSend(*(ID *)(param_1 + iVar13),op);
        _glBlendFunc(1,0x303);
      }
    }
  }
  iVar25 = candyL;
  puVar7 = PTR_pos_00320bdc;
  puVar6 = PTR_matPoint_00320ad8;
  if (*(int *)(param_1 + twoParts) != 2) {
    if (*(char *)(param_1 + noCandyL) == '\0') {
      iVar24 = *(int *)PTR_x_00320964;
      *(undefined4 *)(*(int *)(param_1 + candyL) + iVar24) =
           *(undefined4 *)
            (*(int *)PTR_pos_00320bdc +
            *(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8));
      iVar23 = *(int *)PTR_y_00320968;
      iVar20 = *(int *)puVar7 + *(int *)(*(int *)(param_1 + iVar25) + *(int *)puVar6);
      *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar23) = *(undefined4 *)(iVar20 + 4);
      iVar13 = magnetEffect;
      uVar57 = 0;
      if (*(char *)(param_1 + powerUpCandyMagnetActivate) != '\0') {
        *(undefined4 *)(*(int *)(param_1 + magnetEffect) + iVar24) =
             *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar24);
        iVar20 = *(int *)(param_1 + iVar13);
        uVar57 = *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar23);
        *(undefined4 *)(iVar20 + iVar23) = uVar57;
        _objc_msgSend(*(ID *)(param_1 + iVar13),op,uVar57,iVar13,iVar20,uVar58);
        uVar57 = extraout_r2;
        iVar20 = extraout_r3;
      }
      _objc_msgSend(*(ID *)(param_1 + iVar25),op,uVar57,iVar20,uVar58);
    }
    iVar25 = candyR;
    puVar7 = PTR_pos_00320bdc;
    puVar6 = PTR_matPoint_00320ad8;
    if (*(char *)(param_1 + noCandyR) == '\0') {
      iVar23 = *(int *)PTR_x_00320964;
      *(undefined4 *)(*(int *)(param_1 + candyR) + iVar23) =
           *(undefined4 *)
            (*(int *)PTR_pos_00320bdc +
            *(int *)(*(int *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8));
      iVar20 = *(int *)PTR_y_00320968;
      *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar20) =
           *(undefined4 *)
            (*(int *)puVar7 + *(int *)(*(int *)(param_1 + iVar25) + *(int *)puVar6) + 4);
      iVar13 = magnetEffect;
      if (*(char *)(param_1 + powerUpCandyMagnetActivate) != '\0') {
        *(undefined4 *)(*(int *)(param_1 + magnetEffect) + iVar23) =
             *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar23);
        iVar23 = *(int *)(param_1 + iVar13);
        uVar57 = *(undefined4 *)(*(int *)(param_1 + iVar25) + iVar20);
        *(undefined4 *)(iVar23 + iVar20) = uVar57;
        _objc_msgSend(*(ID *)(param_1 + iVar13),op,uVar57,iVar13,iVar23,uVar58);
      }
      _objc_msgSend(*(ID *)(param_1 + iVar25),op);
    }
  }
  IVar17 = *(ID *)(param_1 + iVar29);
  local_a30 = uVar22;
  iStack_a2c = iVar21;
  local_a28 = piVar53;
  uStack_a24 = uVar32;
  local_a20 = uVar22;
  iStack_a1c = iVar21;
  piStack_a18 = piVar53;
  uStack_a14 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_a30,auStack_5e4,0x10);
  puVar6 = PTR_s_drawFront_00382c88;
  if (IVar16 != 0) {
    iVar29 = *local_a28;
    do {
      uVar31 = 0;
      do {
        if (*local_a28 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_a2c + uVar31 * 4),puVar6);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_a30,auStack_5e4,0x10);
    } while (IVar16 != 0);
  }
  local_a50 = uVar22;
  iStack_a4c = iVar21;
  local_a48 = piVar53;
  uStack_a44 = uVar32;
  local_a40 = uVar22;
  iStack_a3c = iVar21;
  piStack_a38 = piVar53;
  uStack_a34 = uVar32;
  IVar16 = Lantern::getAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_getAllLanterns_00382b6c);
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_a50,auStack_624,0x10);
  if (IVar17 != 0) {
    iVar29 = *local_a48;
    do {
      uVar31 = 0;
      do {
        if (*local_a48 != iVar29) {
          _objc_enumerationMutation(IVar16);
        }
        _objc_msgSend(*(ID *)(iStack_a4c + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_a50,auStack_624,0x10);
    } while (IVar17 != 0);
  }
  _objc_msgSend(*(ID *)(param_1 + bounceFlash),op);
  IVar16 = *(ID *)(param_1 + iVar30);
  local_a70 = uVar22;
  iStack_a6c = iVar21;
  local_a68 = piVar53;
  uStack_a64 = uVar32;
  local_a60 = uVar22;
  iStack_a5c = iVar21;
  piStack_a58 = piVar53;
  uStack_a54 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_a70,auStack_664,0x10);
  puVar7 = PTR_s_drawSpider_00382c8c;
  puVar6 = PTR_hasSpider_00320b74;
  if (IVar17 != 0) {
    iVar29 = *local_a68;
    do {
      uVar31 = 0;
      do {
        if (*local_a68 != iVar29) {
          _objc_enumerationMutation(IVar16);
        }
        IVar18 = *(ID *)(iStack_a6c + uVar31 * 4);
        if (*(char *)(IVar18 + *(int *)puVar6) != '\0') {
          _objc_msgSend(IVar18,puVar7);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_a70,auStack_664,0x10);
    } while (IVar17 != 0);
  }
  IVar17 = *(ID *)(param_1 + tutorialImages);
  local_a90 = uVar22;
  iStack_a8c = iVar21;
  local_a88 = piVar53;
  uStack_a84 = uVar32;
  local_a80 = uVar22;
  iStack_a7c = iVar21;
  piStack_a78 = piVar53;
  uStack_a74 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_a90,auStack_6a4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_a88;
    do {
      uVar31 = 0;
      do {
        if (*local_a88 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_a8c + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_a90,auStack_6a4,0x10);
    } while (IVar16 != 0);
  }
  IVar17 = *(ID *)(param_1 + tutorialImages2);
  local_ab0 = uVar22;
  iStack_aac = iVar21;
  local_aa8 = piVar53;
  uStack_aa4 = uVar32;
  local_aa0 = uVar22;
  iStack_a9c = iVar21;
  piStack_a98 = piVar53;
  uStack_a94 = uVar32;
  IVar16 = _objc_msgSend(IVar17,puVar9,&local_ab0,auStack_6e4,0x10);
  if (IVar16 != 0) {
    iVar29 = *local_aa8;
    do {
      uVar31 = 0;
      do {
        if (*local_aa8 != iVar29) {
          _objc_enumerationMutation(IVar17);
        }
        _objc_msgSend(*(ID *)(iStack_aac + uVar31 * 4),op);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar16);
      IVar16 = _objc_msgSend(IVar17,puVar9,&local_ab0,auStack_6e4,0x10);
    } while (IVar16 != 0);
  }
  _objc_msgSend(*(ID *)(param_1 + iVar28),PTR_s_drawFadingWaves_00382c90);
  _objc_msgSend(*(ID *)(param_1 + aniPool),op);
  _glBlendFunc(0x302,0x303);
  IVar16 = *(ID *)(param_1 + lightBulbs);
  local_ad0 = uVar22;
  iStack_acc = iVar21;
  local_ac8 = piVar53;
  uStack_ac4 = uVar32;
  local_ac0 = uVar22;
  iStack_abc = iVar21;
  piStack_ab8 = piVar53;
  uStack_ab4 = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_ad0,auStack_724,0x10);
  puVar5 = PTR_s_isDrawnByTransporter_00382c94;
  puVar10 = PTR_pos_00320bdc;
  puVar7 = PTR_targetSock_00320ae0;
  puVar6 = PTR_matPoint_00320ad8;
  if (IVar17 != 0) {
    iVar30 = *local_ac8;
    iVar28 = *(int *)PTR_y_00320968;
    iVar29 = *(int *)PTR_x_00320964;
    do {
      uVar31 = 0;
      do {
        if (*local_ac8 != iVar30) {
          _objc_enumerationMutation(IVar16);
        }
        IVar19 = *(ID *)(iStack_acc + uVar31 * 4);
        IVar18 = _objc_msgSend(IVar19,puVar5);
        if (IVar18 == 0) {
          *(undefined4 *)(iVar29 + IVar19) =
               *(undefined4 *)(*(int *)(IVar19 + *(int *)puVar6) + *(int *)puVar10);
          uVar58 = *(undefined4 *)(*(int *)(IVar19 + *(int *)puVar6) + *(int *)puVar10 + 4);
          *(undefined4 *)(iVar28 + IVar19) = uVar58;
        }
        else {
          *(undefined4 *)(*(int *)(IVar19 + *(int *)puVar6) + *(int *)puVar10) =
               *(undefined4 *)(iVar29 + IVar19);
          uVar58 = *(undefined4 *)(iVar28 + IVar19);
          *(undefined4 *)(*(int *)(IVar19 + *(int *)puVar6) + *(int *)puVar10 + 4) = uVar58;
        }
        if (*(int *)(IVar19 + *(int *)puVar7) == 0) {
          _objc_msgSend(IVar19,op,uVar58);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_ad0,auStack_724,0x10);
    } while (IVar17 != 0);
  }
  _glDisable(0xde1);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  drawCuts(param_1,PTR_s_drawCuts_00382c98);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _glBlendFunc(1,0x303);
  _objc_msgSend(*(ID *)(param_1 + iVar26),PTR_s_cancelCameraTransformation_00382c9c);
  _objc_msgSend(*(ID *)(param_1 + staticAniPool),op);
  if (*(char *)(param_1 + nightLevel) != '\0') {
    _glDisable(0xc11);
  }
  _objc_msgSend(*(ID *)(param_1 + superpowerTip),op);
  if (*(char *)(*(ID *)(param_1 + hintCurtains) + *(int *)PTR_visible_003209d4) != '\0') {
    _objc_msgSend(*(ID *)(param_1 + hintCurtains),op);
  }
  local_ad4 = PTR_GameScene_0038890c;
  local_ad8 = param_1;
  BaseElement::postDraw((ID)&local_ad8,PTR_s_postDraw_00382ca0);
  IVar16 = *(ID *)(param_1 + iVar27);
  local_af8 = uVar22;
  iStack_af4 = iVar21;
  local_af0 = piVar53;
  uStack_aec = uVar32;
  local_ae8 = uVar22;
  iStack_ae4 = iVar21;
  piStack_ae0 = piVar53;
  uStack_adc = uVar32;
  IVar17 = _objc_msgSend(IVar16,puVar9,&local_af8,auStack_764,0x10);
  puVar7 = PTR_s_drawDrawing_00382ca4;
  puVar6 = PTR_drawingVisible_003209f8;
  if (IVar17 != 0) {
    iVar26 = *local_af0;
    do {
      uVar31 = 0;
      do {
        if (*local_af0 != iVar26) {
          _objc_enumerationMutation(IVar16);
        }
        IVar18 = *(ID *)(iStack_af4 + uVar31 * 4);
        if (*(char *)(IVar18 + *(int *)puVar6) != '\0') {
          _objc_msgSend(IVar18,puVar7);
        }
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar17);
      IVar17 = _objc_msgSend(IVar16,puVar9,&local_af8,auStack_764,0x10);
    } while (IVar17 != 0);
  }
  if (*(ID *)(param_1 + hintFinger1) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger1),op);
    _glBlendFunc(1,0x303);
  }
  if (*(ID *)(param_1 + hintFinger2) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger2),op);
    _glBlendFunc(1,0x303);
  }
  if ((*(char *)(param_1 + forceSpUsing) != '\0') && (*(ID *)(param_1 + blackView) != 0)) {
    _objc_msgSend(*(ID *)(param_1 + blackView),op);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != iVar14) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene removeObjectFromTransporters:] @ 0x39279 =====

/* Function Stack Size: 0xc bytes */

void GameScene::removeObjectFromTransporters_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  ID IVar1;
  ID self_00;
  int iVar2;
  uint uVar3;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + transporters);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_01 = PTR_s_boundObjects_00382ca8;
  op_00 = PTR_s_removeObject__00382af0;
  if (IVar1 != 0) {
    iVar2 = *local_7c;
    do {
      uVar3 = 0;
      do {
        if (*local_7c != iVar2) {
          _objc_enumerationMutation(self);
        }
        self_00 = _objc_msgSend(*(ID *)(iStack_80 + uVar3 * 4),op_01);
        _objc_msgSend(self_00,op_00,param_3);
        uVar3 = uVar3 + 1;
      } while (uVar3 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene drawTransporter:] @ 0x39355 =====

/* Function Stack Size: 0xc bytes */

void GameScene::drawTransporter_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_3,PTR_s_draw_003821dc);
  return;
}



// ===== -[GameScene drawCuts] @ 0x39369 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::drawCuts(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  undefined1 auVar2 [16];
  undefined8 uVar3;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 uVar6;
  undefined8 uVar7;
  SEL op;
  undefined4 uVar8;
  ID IVar9;
  ID IVar10;
  undefined8 *puVar11;
  undefined4 uVar12;
  int iVar13;
  undefined8 *puVar14;
  int iVar15;
  int iVar16;
  undefined1 *puVar17;
  ID IVar18;
  undefined8 *puVar19;
  undefined1 *puVar20;
  uint in_fpscr;
  undefined4 uVar21;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  undefined4 uVar22;
  undefined4 unaff_s17;
  float fVar23;
  undefined4 uVar24;
  int iVar25;
  undefined8 unaff_d12;
  undefined4 uVar26;
  undefined8 unaff_d14;
  undefined8 uVar27;
  double dVar28;
  undefined8 uVar29;
  undefined1 auVar30 [16];
  undefined1 auStack_b0 [8];
  int iStack_a8;
  byte *pbStack_a4;
  byte *pbStack_a0;
  int iStack_9c;
  ID IStack_98;
  SEL pcStack_94;
  undefined1 *puStack_90;
  SEL pcStack_8c;
  undefined8 uStack_88;
  int iStack_80;
  int iStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined8 uStack_70;
  int iStack_68;
  
  puVar20 = auStack_b0;
  iStack_68 = *(int *)PTR____stack_chk_guard_003208fc;
  pcStack_8c = PTR_s_objectAtIndex__00382410;
  iVar15 = 0;
  iStack_9c = pauseReplay;
  pcStack_94 = PTR_s_count_00382254;
  iStack_a8 = param_1 + hintFingerCutColor;
  iStack_80 = param_1 + fingerCuts;
  pbStack_a0 = PTR_DAT_00320944;
  pbStack_a4 = PTR_DAT_00320914;
  IStack_98 = param_1;
  do {
    IVar9 = _objc_msgSend(*(ID *)(iStack_80 + iVar15 * 4),pcStack_94);
    op = pcStack_8c;
    if (0 < (int)IVar9) {
      uVar12 = (undefined4)((ulonglong)unaff_d14 >> 0x20);
      if ((*pbStack_a0 & *pbStack_a4) == 0) {
        unaff_d14 = CONCAT44(uVar12,0x40c00000);
        if (*pbStack_a0 != 0 || *pbStack_a4 != 0) {
          unaff_d14 = CONCAT44(uVar12,0x41400000);
        }
      }
      else {
        unaff_d14 = CONCAT44(uVar12,0x41c00000);
      }
      iVar16 = IVar9 + 1;
      puVar17 = puVar20 + iVar16 * -8;
      IVar18 = 0;
      iVar13 = 0;
      puStack_90 = puVar20;
      iStack_7c = iVar15;
      do {
        IVar10 = _objc_msgSend(*(ID *)(iStack_80 + iStack_7c * 4),op,IVar18);
        if (IVar18 == 0) {
          uVar12 = *(undefined4 *)(FingerCut::start + IVar10 + 4);
          *(undefined4 *)(puVar17 + iVar13 * 8) = *(undefined4 *)(IVar10 + FingerCut::start);
          iVar15 = iVar13 * 8;
          iVar13 = iVar13 + 1;
          *(undefined4 *)(puVar17 + iVar15 + 4) = uVar12;
        }
        IVar18 = IVar18 + 1;
        iVar15 = iVar13 * 8;
        uVar12 = *(undefined4 *)(IVar10 + FingerCut::end + 4);
        *(undefined4 *)(puVar17 + iVar13 * 8) = *(undefined4 *)(IVar10 + FingerCut::end);
        iVar13 = iVar13 + 1;
        *(undefined4 *)(puVar17 + iVar15 + 4) = uVar12;
      } while (IVar9 != IVar18);
      puVar14 = (undefined8 *)(puVar17 + IVar9 * -0x10);
      pcStack_8c = op;
      FUN_0009fa0c(&uStack_70,puVar17,iVar16,0);
      iVar15 = IVar9 << 1;
      puVar19 = puVar14 + 1;
      uStack_88 = CONCAT44(uStack_88._4_4_,iVar15);
      fVar23 = 0.0;
      uVar12 = 0;
      dVar28 = (double)VectorSignedToFloat(iVar15,(byte)(in_fpscr >> 0x16) & 3);
      *puVar14 = uStack_70;
      puVar11 = puVar19;
      do {
        uVar29 = FloatVectorAdd(CONCAT44(unaff_s17,(float)(1.0 / dVar28)),CONCAT44(uVar12,fVar23),2)
        ;
        uVar29 = FloatVectorMin(0x3f8000003f800000,uVar29,2,0x20);
        fVar23 = (float)uVar29;
        uVar12 = (undefined4)((ulonglong)uVar29 >> 0x20);
        FUN_0009fa0c(&uStack_70,puVar17,iVar16,fVar23);
        in_fpscr = in_fpscr & 0xfffffff;
        *puVar11 = uStack_70;
        puVar11 = puVar11 + 1;
      } while (fVar23 != 1.0);
      puVar14 = (undefined8 *)((int)puVar14 - (IVar9 << 5 | 8));
      if ((int)uStack_88 + -1 < 1) {
        iVar13 = 0;
      }
      else {
        uVar29 = FixedToFP(CONCAT44(iVar15,iVar15),0,0,0,0x20);
        uVar27 = 0x3f8000003f800000;
        iVar16 = IVar9 * -2 + 2;
        iVar13 = 0;
        uStack_88 = CONCAT44((int)((ulonglong)uVar29 >> 0x20),(float)unaff_d14 / (float)uVar29);
        do {
          if (iVar16 != 0) {
            FloatVectorAdd(uStack_88,uVar27,2);
          }
          uVar22 = *(undefined4 *)(puVar19 + -1);
          uVar24 = *(undefined4 *)puVar19;
          uVar26 = *(undefined4 *)((int)puVar19 + -4);
          uVar6 = puVar19[-1];
          unaff_d14 = CONCAT44((int)((ulonglong)unaff_d14 >> 0x20),uVar26);
          iVar25 = *(int *)((int)puVar19 + 4);
          uVar7 = *puVar19;
          unaff_d12 = CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),iVar25);
          uVar29 = FloatVectorSub(CONCAT44(iVar15,uVar24),CONCAT44(unaff_s17,uVar22),2,0x20);
          uVar3 = FloatVectorSub(unaff_d12,unaff_d14,2,0x20);
          FUN_0007b4d0((int)uVar29,(int)((ulonglong)uVar29 >> 0x20),(int)uVar3,
                       (int)((ulonglong)uVar3 >> 0x20),&uStack_78,(int)uVar29,(int)uVar3);
          uVar8 = uStack_74;
          uVar12 = uStack_78;
          uVar29 = FloatVectorNeg(CONCAT44(extraout_s3,uStack_74),2,2);
          uVar21 = (undefined4)uVar29;
          uVar29 = FloatVectorNeg(CONCAT44(extraout_s5,uStack_78),2,2);
          if (iVar13 == 0) {
            iVar13 = 4;
            uVar1 = VectorGetElement(CONCAT44(uStack_78,uVar21),0,4,0);
            auVar30._4_4_ = uStack_78;
            auVar30._0_4_ = uVar21;
            auVar30._8_4_ = uStack_74;
            auVar30._12_4_ = (int)uVar29;
            auVar30 = VectorMultiply(auVar30,uVar1,4);
            auVar4._8_4_ = uVar22;
            auVar4._0_8_ = uVar6;
            auVar4._12_4_ = uVar26;
            auVar30 = FloatVectorAdd(auVar4,auVar30,2);
            *puVar14 = auVar30._0_8_;
            puVar14[1] = auVar30._8_8_;
            unaff_s17 = uVar26;
          }
          puVar11 = (undefined8 *)((int)puVar14 + iVar13 * 4);
          iVar16 = iVar16 + 1;
          puVar19 = puVar19 + 1;
          iVar13 = iVar13 + 4;
          uVar27 = FloatVectorAdd(uStack_88,uVar27,2);
          uVar22 = VectorGetElement(CONCAT44(uVar12,uVar21),0,4,0);
          auVar2._4_4_ = uVar12;
          auVar2._0_4_ = uVar21;
          auVar2._8_4_ = uVar8;
          auVar2._12_4_ = (int)uVar29;
          auVar30 = VectorMultiply(auVar2,uVar22,4);
          auVar5._8_4_ = uVar24;
          auVar5._0_8_ = uVar7;
          auVar5._12_4_ = iVar25;
          auVar30 = FloatVectorAdd(auVar5,auVar30,2);
          *puVar11 = auVar30._0_8_;
          puVar11[1] = auVar30._8_8_;
          iVar15 = iVar25;
        } while (iVar16 != 1);
        iVar13 = iVar13 / 2;
      }
      iVar15 = iStack_7c;
      puVar20 = puStack_90;
      if (*(char *)(IStack_98 + iStack_9c) != '\0') {
        iVar16 = iStack_a8 + iStack_7c * 0x10;
        _glColor4f(*(undefined4 *)(iStack_a8 + iStack_7c * 0x10),*(undefined4 *)(iVar16 + 4),
                   *(undefined4 *)(iVar16 + 8),*(undefined4 *)(iVar16 + 0xc));
      }
      _glVertexPointer(2,0x1406,0,puVar14);
      _glDrawArrays(5,0,iVar13);
    }
    iVar15 = iVar15 + 1;
  } while (iVar15 != 5);
  if (*(int *)PTR____stack_chk_guard_003208fc != iStack_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene handlePumpFlow:Pt:Skin:] @ 0x396b5 =====

/* Function Stack Size: 0x14 bytes */

void GameScene::handlePumpFlow_Pt_Skin_(ID param_1,SEL param_2,ID param_3,ID param_4,ID param_5)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  float *pfVar12;
  undefined8 in_d0;
  undefined8 uVar13;
  undefined8 in_d1;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  float fVar17;
  undefined8 unaff_d8;
  undefined8 uVar18;
  float fVar19;
  undefined8 unaff_d9;
  float fVar20;
  float fVar21;
  double dVar22;
  undefined4 local_50;
  undefined4 local_4c;
  float local_48;
  float local_44;
  
  pfVar8 = (float *)&DAT_000398dc;
  iVar9 = *(int *)PTR_y_00320968;
  iVar10 = *(int *)PTR_x_00320964;
  pfVar11 = (float *)(param_3 + iVar9);
  if (*PTR_DAT_00320914 != '\0') {
    pfVar8 = (float *)&DAT_000398e0;
  }
  pfVar12 = (float *)(param_3 + iVar10);
  fVar17 = *pfVar8;
  uVar18 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),fVar17);
  uVar14 = CONCAT44((int)((ulonglong)in_d1 >> 0x20),*pfVar11);
  uVar13 = CONCAT44((int)((ulonglong)in_d0 >> 0x20),*pfVar12);
  uVar16 = FloatVectorSub(uVar14,uVar18,2,0x20);
  uVar15 = FloatVectorSub(uVar13,uVar18,2,0x20);
  uVar13 = FloatVectorAdd(uVar13,uVar18,2);
  uVar14 = FloatVectorAdd(uVar18,uVar14,2);
  iVar5 = FUN_000f5960((int)uVar15,(int)uVar16,(int)uVar13,(int)uVar14,param_5);
  puVar4 = PTR_angle_00320c00;
  puVar3 = PTR_bb_00320b60;
  if (iVar5 == 1) {
    fVar20 = *pfVar12;
    fVar21 = *(float *)(*(int *)PTR_bb_00320b60 + param_3 + 8);
    fVar7 = *(float *)(param_5 + iVar9);
    fVar6 = *(float *)(param_5 + iVar10);
    fVar19 = *pfVar11;
    uVar13 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),fVar19);
    if (*(double *)(*(int *)PTR_angle_00320c00 + param_3) != 0.0) {
      dVar22 = -*(double *)(*(int *)PTR_angle_00320c00 + param_3);
      FUN_0007b5ec(&local_48,fVar6,fVar7,SUB84(dVar22,0),(int)((ulonglong)dVar22 >> 0x20),fVar20,
                   fVar19);
      fVar6 = local_48;
      fVar7 = local_44;
    }
    if (fVar7 < fVar19) {
      fVar21 = fVar21 * 0.5;
      fVar1 = *(float *)(*(int *)puVar3 + param_5 + 8) * 0.5;
      uVar14 = FloatVectorSub(uVar13,uVar18,2,0x20);
      fVar2 = *(float *)(*(int *)puVar3 + param_5 + 0xc) * 0.5;
      if (((float)uVar14 <= fVar7 + fVar2) &&
         (fVar7 - fVar2 <= fVar19 &&
          (fVar20 - fVar21 <= fVar6 + fVar1 && fVar6 - fVar1 <= fVar20 + fVar21))) {
        uVar13 = FloatVectorSub(uVar13,CONCAT44(fVar7,fVar7),2,0x20);
        uVar14 = FloatVectorAdd(uVar18,uVar18,2);
        uVar13 = FloatVectorSub(uVar18,uVar13,2,0x20);
        uVar13 = FloatVectorMult(uVar14,uVar13,2,0x20);
        FUN_0007b57c(&local_50,0,-((float)uVar13 / fVar17),
                     (int)*(undefined8 *)(*(int *)puVar4 + param_3),
                     (int)((ulonglong)*(undefined8 *)(*(int *)puVar4 + param_3) >> 0x20));
        _objc_msgSend(param_4,PTR_s_applyImpulse_Delta__00382b80,local_50,local_4c,0x3c83126f);
      }
    }
  }
  return;
}



// ===== -[GameScene handleBoundsSuperpoweBounceWithPoint:] @ 0x398e9 =====

/* Function Stack Size: 0xc bytes */

void GameScene::handleBoundsSuperpoweBounceWithPoint_(ID param_1,SEL param_2,ID param_3)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  float fVar4;
  bool bVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  float fVar9;
  undefined4 uVar10;
  float *pfVar11;
  float *pfVar12;
  float fVar13;
  float *pfVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  float fVar17;
  undefined8 uVar18;
  undefined8 in_d1;
  ulonglong uVar19;
  undefined4 extraout_s3;
  undefined8 uVar20;
  float fVar21;
  undefined4 extraout_s5;
  undefined8 uVar22;
  undefined8 unaff_d8;
  undefined4 unaff_s18;
  double dVar23;
  double dVar24;
  undefined4 local_58;
  undefined4 local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  
  puVar8 = PTR_pos_00320bdc;
  puVar7 = PTR_DAT_00320944;
  puVar6 = PTR_DAT_00320914;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    uVar20 = 0x4170000041700000;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      uVar20 = 0x4170000041f00000;
    }
  }
  else {
    uVar20 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),DAT_00039ca4);
  }
  uVar18 = FloatVectorAdd(uVar20,0,2);
  pfVar11 = (float *)(param_3 + *(int *)PTR_pos_00320bdc);
  fVar9 = (float)uVar18;
  if (fVar9 <= *pfVar11) {
    bVar5 = false;
    in_d1 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                    *(undefined4 *)(mapWidth + param_1)),uVar20,2,0x20);
    if ((float)in_d1 < *pfVar11) {
      bVar5 = true;
    }
  }
  else {
    bVar5 = true;
  }
  fVar21 = pfVar11[1];
  if (fVar9 <= fVar21) {
    uVar18 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                     *(undefined4 *)(mapHeight + param_1)),uVar20,2,0x20);
    bVar3 = (float)uVar18 < fVar21;
    if (!bVar5 && fVar21 <= (float)uVar18) {
      return;
    }
  }
  else {
    bVar3 = true;
  }
  fVar13 = *(float *)PTR_prevPos_00320b44;
  fVar21 = *pfVar11;
  fVar17 = pfVar11[1];
  uVar15 = *(undefined4 *)(param_3 + (int)fVar13 + 4);
  uVar16 = *(undefined4 *)(param_3 + (int)fVar13);
  *(float *)(param_3 + (int)fVar13) = fVar21;
  *(float *)(param_3 + (int)fVar13 + 4) = fVar17;
  uVar19 = FloatVectorSub(CONCAT44(fVar21,fVar21),CONCAT44(uVar16,uVar16),2,0x20);
  if (bVar5) {
    uVar19 = FloatVectorAbsolute(uVar19,4);
    pfVar11 = (float *)(param_3 + *(int *)puVar8);
    if (fVar9 <= *pfVar11) {
      uVar19 = FloatVectorNeg(uVar19,2,2);
      bVar1 = *puVar7;
      bVar2 = *puVar6;
      if ((bVar1 & bVar2) == 0) {
        dVar23 = 15.0;
        if (bVar1 != 0 || bVar2 != 0) {
          dVar23 = 30.0;
        }
      }
      else {
        dVar23 = DAT_00039ca8;
      }
      pfVar14 = &local_3c;
      pfVar12 = &local_40;
      local_3c = (float)((double)*(float *)(mapWidth + param_1) - dVar23);
      local_40 = pfVar11[1];
      unaff_s18 = DAT_00039e34;
    }
    else {
      bVar1 = *puVar7;
      bVar2 = *puVar6;
      if ((bVar1 & bVar2) == 0) {
        local_34 = 15.0;
        if (bVar1 != 0 || bVar2 != 0) {
          local_34 = 30.0;
        }
      }
      else {
        local_34 = DAT_00039ca4;
      }
      pfVar12 = &local_38;
      local_38 = pfVar11[1];
      pfVar14 = &local_34;
      unaff_s18 = 0;
    }
    uVar18 = FloatVectorAbsolute(uVar19,4);
    fVar21 = *pfVar14;
    fVar13 = *pfVar12;
    if ((bVar1 & bVar2) == 0) {
      fVar4 = 3.0;
      if (bVar1 != 0 || bVar2 != 0) {
        fVar4 = 6.0;
      }
    }
    else {
      fVar4 = 12.0;
    }
    if ((float)uVar18 < fVar4) {
      dVar23 = -1.0;
      if (*pfVar11 < fVar9) {
        dVar23 = 1.0;
      }
      if ((bVar1 & bVar2) == 0) {
        dVar24 = 3.0;
        if (bVar1 != 0 || bVar2 != 0) {
          dVar24 = 6.0;
        }
      }
      else {
        dVar24 = 12.0;
      }
      uVar19 = (ulonglong)(uint)(float)(dVar23 * dVar24);
    }
  }
  uVar16 = (undefined4)uVar19;
  uVar18 = FloatVectorSub(CONCAT44(fVar17,fVar17),CONCAT44(uVar15,uVar15),2,0x20);
  if (bVar3) {
    uVar19 = FloatVectorAbsolute(uVar18,4);
    pfVar11 = (float *)(*(int *)puVar8 + param_3);
    if (fVar9 <= pfVar11[1]) {
      uVar19 = FloatVectorNeg(uVar19,2,2);
      bVar2 = *puVar6;
      bVar1 = *puVar7;
      if ((bVar1 & bVar2) == 0) {
        dVar23 = 15.0;
        if (bVar1 != 0 || bVar2 != 0) {
          dVar23 = 30.0;
        }
      }
      else {
        dVar23 = DAT_00039e28;
      }
      pfVar12 = &local_50;
      pfVar14 = &local_4c;
      local_4c = *pfVar11;
      local_50 = (float)((double)*(float *)(mapHeight + param_1) - dVar23);
      unaff_s18 = DAT_00039e38;
    }
    else {
      bVar1 = *puVar7;
      bVar2 = *puVar6;
      if ((bVar1 & bVar2) == 0) {
        local_48 = 15.0;
        if (bVar1 != 0 || bVar2 != 0) {
          local_48 = 30.0;
        }
      }
      else {
        local_48 = DAT_00039e30;
      }
      local_44 = *pfVar11;
      pfVar12 = &local_48;
      pfVar14 = &local_44;
      unaff_s18 = DAT_00039e3c;
    }
    uVar18 = FloatVectorAbsolute(uVar19,4);
    fVar13 = *pfVar12;
    fVar21 = *pfVar14;
    if ((bVar1 & bVar2) == 0) {
      fVar17 = 3.0;
      if (bVar1 != 0 || bVar2 != 0) {
        fVar17 = 6.0;
      }
    }
    else {
      fVar17 = 12.0;
    }
    if ((float)uVar18 < fVar17) {
      dVar23 = -1.0;
      if (pfVar11[1] < fVar9) {
        dVar23 = 1.0;
      }
      if ((bVar1 & bVar2) == 0) {
        dVar24 = 3.0;
        if (bVar1 != 0 || bVar2 != 0) {
          dVar24 = 6.0;
        }
      }
      else {
        dVar24 = 12.0;
      }
      uVar19 = (ulonglong)(uint)(float)(dVar23 * dVar24);
    }
    uVar15 = (undefined4)uVar19;
    fVar9 = (float)FUN_0007b494(uVar16,uVar15);
    if ((*puVar7 & *puVar6) == 0) {
      fVar17 = 5.0;
      if (*puVar7 != 0 || *puVar6 != 0) {
        fVar17 = 10.0;
      }
    }
    else {
      fVar17 = 20.0;
    }
    if (fVar9 < fVar17) {
      FUN_0007b4d0(&local_58,uVar16,uVar15);
      if ((*puVar7 & *puVar6) == 0) {
        uVar15 = 0x41200000;
        uVar18 = 0x40a0000040a00000;
        if (*puVar7 != 0 || *puVar6 != 0) {
          uVar18 = 0x40a0000041200000;
        }
      }
      else {
        uVar18 = 0x41a0000041a00000;
        uVar15 = extraout_s3;
      }
      uVar22 = FloatVectorMult(uVar18,CONCAT44(extraout_s5,local_54),2,0x20);
      uVar18 = FloatVectorMult(uVar18,CONCAT44(uVar15,local_58),2,0x20);
      uVar15 = (undefined4)uVar22;
      uVar16 = (undefined4)uVar18;
    }
  }
  else {
    uVar15 = (undefined4)uVar18;
  }
  uVar10 = *(undefined4 *)(param_3 + *(int *)puVar8);
  pfVar11 = (float *)(*(int *)puVar8 + param_3);
  uVar18 = FloatVectorAdd(CONCAT44(uVar16,uVar16),CONCAT44(uVar10,uVar10),2);
  uVar22 = FloatVectorAdd(CONCAT44(uVar15,uVar15),CONCAT44(pfVar11[1],pfVar11[1]),2);
  fVar9 = (float)uVar18;
  *pfVar11 = fVar9;
  pfVar11[1] = (float)uVar22;
  if ((*(byte *)(param_1 + activeSuperPower) & 4) != 0) {
    pfVar11 = (float *)(*(int *)puVar8 + param_3);
    fVar17 = (float)uVar20;
    if (fVar17 <= *pfVar11) {
      uVar22 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar22 >> 0x20),
                                       *(undefined4 *)(mapWidth + param_1)),uVar20,2,0x20);
      if ((float)uVar22 < *pfVar11) {
        *pfVar11 = (float)uVar22;
      }
    }
    else {
      *pfVar11 = fVar17;
    }
    fVar9 = *(float *)(*(int *)puVar8 + param_3 + 4);
    pfVar11 = (float *)(*(int *)puVar8 + param_3 + 4);
    if (fVar17 <= fVar9) {
      uVar20 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar22 >> 0x20),
                                       *(undefined4 *)(mapHeight + param_1)),uVar20,2,0x20);
      if ((float)uVar20 < fVar9) {
        *pfVar11 = (float)uVar20;
      }
    }
    else {
      *pfVar11 = fVar17;
    }
  }
  _objc_msgSend(*(ID *)(param_1 + bounceFlash),PTR_s_flashAtPos_andAngle__00382cac,fVar9,fVar21,
                fVar13,unaff_s18);
  return;
}



// ===== -[GameScene handleSpikeSuperpowerBounce:Pt:Delta:] @ 0x39e41 =====

/* Function Stack Size: 0x14 bytes */

void GameScene::handleSpikeSuperpowerBounce_Pt_Delta_
               (ID param_1,SEL param_2,ID param_3,ID param_4,float param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  double *pdVar8;
  int iVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  float *pfVar12;
  undefined8 uVar13;
  undefined4 extraout_s1;
  undefined8 extraout_d0;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 unaff_d8;
  undefined8 unaff_d9;
  undefined4 uVar16;
  undefined8 unaff_d10;
  undefined8 unaff_d11;
  float fVar17;
  undefined8 unaff_d12;
  double dVar18;
  double dVar19;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined1 auStack_68 [4];
  float local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  puVar1 = PTR_s_prevPos_00382af8;
  if (param_4 == 0) {
    uVar7 = 0;
    uVar11 = 0;
    local_54 = 0;
    local_5c = 0;
    local_6c = 0;
    local_58 = 0;
    local_60 = 0;
    local_70 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_58,param_4,PTR_s_prevPos_00382af8,param_5);
    _objc_msgSend_stret((undefined *)&local_60,param_4,PTR_s_pos_00382afc);
    unaff_d9 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),local_60);
    uVar13 = CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),local_5c);
    unaff_d11 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),local_58);
    uVar14 = CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),local_54);
    _objc_msgSend_stret((undefined *)&local_70,param_4,puVar1);
    uVar13 = FloatVectorSub(uVar14,uVar13,2,0x20);
    uVar14 = FloatVectorSub(unaff_d11,unaff_d9,2,0x20);
    uVar7 = (undefined4)uVar13;
    uVar11 = (undefined4)uVar14;
  }
  puVar5 = PTR_angle_00320c60;
  puVar10 = (undefined4 *)(param_3 + *(int *)PTR_x_00320964);
  pfVar12 = (float *)(param_3 + *(int *)PTR_y_00320968);
  FUN_0007b5ec(auStack_68,local_70,local_6c,
               SUB84(-*(double *)(*(int *)PTR_angle_00320c60 + param_3),0),
               (int)((ulonglong)-*(double *)(*(int *)PTR_angle_00320c60 + param_3) >> 0x20),*puVar10
               ,*pfVar12);
  fVar17 = *pfVar12;
  uVar6 = FUN_0007b494(uVar11,uVar7);
  puVar2 = PTR_DAT_00320944;
  puVar1 = PTR_DAT_00320914;
  uVar16 = (undefined4)((ulonglong)unaff_d9 >> 0x20);
  uVar14 = CONCAT44(uVar16,DAT_0003a2e0);
  uVar13 = FloatVectorMult(CONCAT44(uVar6,uVar6),uVar14,2,0x20);
  pdVar8 = (double *)&DAT_0003a2b8;
  if (*PTR_DAT_00320914 != '\0' || *PTR_DAT_00320944 != '\0') {
    pdVar8 = (double *)&DAT_0003a2c0;
  }
  dVar18 = *pdVar8;
  if (dVar18 < (double)(float)uVar13) {
    uVar7 = FUN_0007b494(uVar11,uVar7);
    uVar13 = FloatVectorMult(CONCAT44(uVar7,uVar7),uVar14,2,0x20);
    dVar18 = (double)(float)uVar13;
  }
  FUN_0007b508(&local_78,(float)*(double *)(*(int *)puVar5 + param_3));
  puVar4 = PTR_pos_00320bdc;
  iVar9 = *(int *)PTR_pos_00320bdc;
  FUN_0007b5ec(&local_80,*(undefined4 *)(param_4 + iVar9),*(undefined4 *)(param_4 + iVar9 + 4),
               SUB84(-*(double *)(param_3 + *(int *)puVar5),0),
               (int)((ulonglong)-*(double *)(param_3 + *(int *)puVar5) >> 0x20),*puVar10,*pfVar12);
  *(undefined4 *)(param_4 + iVar9) = local_80;
  *(undefined4 *)(param_4 + iVar9 + 4) = local_7c;
  puVar3 = PTR_prevPos_00320b44;
  iVar9 = *(int *)PTR_prevPos_00320b44;
  FUN_0007b5ec(&local_88,*(undefined4 *)(param_4 + iVar9),*(undefined4 *)(param_4 + iVar9 + 4),
               SUB84(-*(double *)(*(int *)puVar5 + param_3),0),
               (int)((ulonglong)-*(double *)(*(int *)puVar5 + param_3) >> 0x20),*puVar10,*pfVar12);
  dVar19 = 1.0;
  if (local_64 < fVar17) {
    dVar19 = -1.0;
  }
  uVar13 = CONCAT44(extraout_s1,(float)(dVar19 * dVar18));
  uVar14 = FloatVectorMult(uVar13,CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),local_74),2,0x20);
  uVar13 = FloatVectorMult(uVar13,CONCAT44(uVar16,local_78),2,0x20);
  *(undefined4 *)(param_4 + iVar9) = local_88;
  *(undefined4 *)(param_4 + iVar9 + 4) = local_84;
  if (param_4 == 0) {
    local_8c = 0;
    local_90 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_90,param_4,PTR_s_pos_00382afc);
  }
  *(undefined4 *)(*(int *)puVar3 + param_4 + 4) = local_8c;
  iVar9 = *(int *)puVar4;
  FUN_0007b5ec(*puVar10,&local_98,*(undefined4 *)(param_4 + iVar9),
               *(undefined4 *)(param_4 + iVar9 + 4),(int)*(undefined8 *)(*(int *)puVar5 + param_3),
               (int)((ulonglong)*(undefined8 *)(*(int *)puVar5 + param_3) >> 0x20),*puVar10,*pfVar12
              );
  *(undefined4 *)(param_4 + iVar9) = local_98;
  *(undefined4 *)(param_4 + iVar9 + 4) = local_94;
  iVar9 = *(int *)puVar3;
  uVar7 = FUN_0007b5ec(*puVar10,&local_a0,*(undefined4 *)(param_4 + iVar9),
                       *(undefined4 *)(param_4 + iVar9 + 4),
                       (int)*(undefined8 *)(*(int *)puVar5 + param_3),
                       (int)((ulonglong)*(undefined8 *)(*(int *)puVar5 + param_3) >> 0x20),*puVar10,
                       *pfVar12);
  *(undefined4 *)(param_4 + iVar9) = local_a0;
  *(undefined4 *)(param_4 + iVar9 + 4) = local_9c;
  _objc_msgSend(param_4,PTR_s_applyImpulse_Delta__00382b80,uVar7,(uint)uVar14 ^ 0x80000000,
                (int)uVar13);
  uVar13 = extraout_d0;
  if (fVar17 <= local_64) {
    uVar13 = CONCAT44((int)((ulonglong)extraout_d0 >> 0x20),DAT_0003a2e4);
  }
  uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                                   (float)((*(double *)(*(int *)puVar5 + param_3) * DAT_0003a2c8) /
                                           DAT_0003a2d0 + DAT_0003a2d8)),uVar13,2);
  iVar9 = *(int *)puVar4;
  uVar11 = *(undefined4 *)(param_4 + iVar9);
  uVar7 = *(undefined4 *)(iVar9 + param_4 + 4);
  if ((*puVar2 & *puVar1) == 0) {
    uVar6 = 0x41700000;
    if (*puVar2 != 0 || *puVar1 != 0) {
      uVar6 = 0x41f00000;
    }
  }
  else {
    uVar6 = 0x42700000;
  }
  dVar18 = ((double)(float)uVar13 * DAT_0003a2d0) / DAT_0003a2c8;
  FUN_0007b57c(&local_a8,uVar6,0,SUB84(dVar18,0),(int)((ulonglong)dVar18 >> 0x20));
  if (*(int *)(param_3 + *(int *)PTR_hitTimes_00320c70) < 2) {
    CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x54);
    uVar14 = FloatVectorAdd(CONCAT44(uVar11,uVar11),CONCAT44(local_a8,local_a8),2);
    uVar15 = FloatVectorAdd(CONCAT44(uVar7,uVar7),CONCAT44(local_a4,local_a4),2);
    _objc_msgSend(*(ID *)(param_1 + bounceFlash),PTR_s_flashAtPos_andAngle__00382cac,(int)uVar14,
                  (int)uVar14,(int)uVar15,(float)uVar13);
  }
  return;
}



// ===== -[GameScene handleBounce:Pt:Delta:] @ 0x3a2e9 =====

/* Function Stack Size: 0x14 bytes */

void GameScene::handleBounce_Pt_Delta_(ID param_1,SEL param_2,ID param_3,ID param_4,float param_5)

{
  byte bVar1;
  byte bVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  float fVar6;
  double *pdVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined4 extraout_s1;
  undefined8 uVar15;
  undefined8 unaff_d9;
  undefined8 uVar16;
  undefined8 unaff_d11;
  double dVar17;
  double dVar18;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 auStack_60 [4];
  float local_5c;
  undefined4 local_58;
  float local_54;
  
  if (param_3 == 0) {
    local_54 = 0.0;
    local_58 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_58,param_3,PTR_s_position_003827e8,param_5);
  }
  puVar3 = PTR_angle_00320ae4;
  if (*(float *)(*(int *)PTR_skip_00320af0 + param_3) == 0.0) {
    *(float *)(*(int *)PTR_skip_00320af0 + param_3) = 1.0;
    puVar5 = PTR_pos_00320bdc;
    puVar4 = PTR_prevPos_00320b44;
    uVar11 = *(undefined4 *)(param_4 + *(int *)PTR_pos_00320bdc);
    uVar12 = *(undefined4 *)(*(int *)PTR_pos_00320bdc + param_4 + 4);
    uVar10 = *(undefined4 *)(param_4 + *(int *)PTR_prevPos_00320b44);
    uVar8 = *(undefined4 *)(param_4 + *(int *)PTR_prevPos_00320b44 + 4);
    FUN_0007b5ec(auStack_60,uVar10,uVar8,SUB84(-*(double *)(*(int *)puVar3 + param_3),0),
                 (int)((ulonglong)-*(double *)(*(int *)puVar3 + param_3) >> 0x20),local_58,local_54)
    ;
    fVar6 = local_54;
    uVar13 = FloatVectorSub(CONCAT44(uVar10,uVar10),CONCAT44(uVar11,uVar11),2,0x20);
    uVar15 = FloatVectorSub(CONCAT44(uVar8,uVar8),CONCAT44(uVar12,uVar12),2,0x20);
    uVar8 = FUN_0007b494((int)uVar13,(int)uVar15);
    uVar10 = (undefined4)((ulonglong)unaff_d9 >> 0x20);
    uVar16 = CONCAT44(uVar10,DAT_0003a648);
    uVar14 = FloatVectorMult(CONCAT44(uVar8,uVar8),uVar16,2,0x20);
    bVar1 = *PTR_DAT_00320914;
    bVar2 = *PTR_DAT_00320944;
    if ((bVar2 & bVar1) == 0) {
      pdVar7 = (double *)&DAT_0003a638;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar7 = (double *)&DAT_0003a640;
      }
      dVar17 = *pdVar7;
    }
    else {
      dVar17 = DAT_0003a630;
    }
    if ((double)(float)uVar14 <= dVar17) {
      if ((bVar2 & bVar1) == 0) {
        pdVar7 = (double *)&DAT_0003a638;
        if (bVar1 != 0 || bVar2 != 0) {
          pdVar7 = (double *)&DAT_0003a640;
        }
        dVar17 = *pdVar7;
      }
      else {
        dVar17 = DAT_0003a630;
      }
    }
    else {
      uVar8 = FUN_0007b494((int)uVar13,(int)uVar15);
      uVar13 = FloatVectorMult(CONCAT44(uVar8,uVar8),uVar16,2,0x20);
      dVar17 = (double)(float)uVar13;
    }
    FUN_0007b508(&local_68,(float)*(double *)(*(int *)puVar3 + param_3));
    iVar9 = *(int *)puVar5;
    FUN_0007b5ec(&local_70,*(undefined4 *)(param_4 + iVar9),*(undefined4 *)(param_4 + iVar9 + 4),
                 SUB84(-*(double *)(*(int *)puVar3 + param_3),0),
                 (int)((ulonglong)-*(double *)(*(int *)puVar3 + param_3) >> 0x20),local_58,local_54)
    ;
    *(undefined4 *)(param_4 + iVar9) = local_70;
    *(undefined4 *)(param_4 + iVar9 + 4) = local_6c;
    iVar9 = *(int *)puVar4;
    FUN_0007b5ec(&local_78,*(undefined4 *)(param_4 + iVar9),*(undefined4 *)(param_4 + iVar9 + 4),
                 SUB84(-*(double *)(*(int *)puVar3 + param_3),0),
                 (int)((ulonglong)-*(double *)(*(int *)puVar3 + param_3) >> 0x20),local_58,local_54)
    ;
    *(undefined4 *)(param_4 + iVar9) = local_78;
    *(undefined4 *)(param_4 + iVar9 + 4) = local_74;
    *(undefined4 *)(*(int *)puVar4 + param_4 + 4) = *(undefined4 *)(*(int *)puVar5 + param_4 + 4);
    iVar9 = *(int *)puVar5;
    FUN_0007b5ec(local_58,&local_80,*(undefined4 *)(param_4 + iVar9),
                 *(undefined4 *)(param_4 + iVar9 + 4),(int)*(undefined8 *)(*(int *)puVar3 + param_3)
                 ,(int)((ulonglong)*(undefined8 *)(*(int *)puVar3 + param_3) >> 0x20),local_58,
                 local_54);
    *(undefined4 *)(param_4 + iVar9) = local_80;
    *(undefined4 *)(param_4 + iVar9 + 4) = local_7c;
    iVar9 = *(int *)puVar4;
    FUN_0007b5ec(local_58,&local_88,*(undefined4 *)(param_4 + iVar9),
                 *(undefined4 *)(param_4 + iVar9 + 4),(int)*(undefined8 *)(*(int *)puVar3 + param_3)
                 ,(int)((ulonglong)*(undefined8 *)(*(int *)puVar3 + param_3) >> 0x20),local_58,
                 local_54);
    dVar18 = 1.0;
    if (local_5c < fVar6) {
      dVar18 = -1.0;
    }
    *(undefined4 *)(param_4 + iVar9) = local_88;
    *(undefined4 *)(param_4 + iVar9 + 4) = local_84;
    uVar13 = CONCAT44(extraout_s1,(float)(dVar18 * dVar17));
    uVar14 = FloatVectorMult(uVar13,CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),local_64),2,0x20);
    uVar13 = FloatVectorMult(uVar13,CONCAT44(uVar10,local_68),2,0x20);
    _objc_msgSend(param_4,PTR_s_applyImpulse_Delta__00382b80,(int)uVar13,(uint)uVar14 ^ 0x80000000,
                  (int)uVar13);
    _objc_msgSend(param_3,PTR_s_playTimeline__00382318,0);
    _objc_msgSend(*(ID *)PTR_DAT_00320ce8,PTR_s_playSound__00382698,0x4d);
  }
  return;
}



// ===== -[GameScene operatePump:] @ 0x3a651 =====

/* Function Stack Size: 0xc bytes */

void GameScene::operatePump_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *op;
  undefined *puVar2;
  u_int32_t uVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  float fVar11;
  undefined4 uVar12;
  double dVar13;
  double dVar14;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  _objc_msgSend(param_3,PTR_s_playTimeline__00382318,0);
  puVar1 = PTR_CTRSoundMgr_00387f70;
  uVar3 = _arc4random();
  CTRSoundMgr::playSound_((ID)puVar1,PTR_s_playSound__00382698,uVar3 & 3 | 0x40);
  Image::createWithResID_((ID)PTR_Image_00387f1c,PTR_s_createWithResID__0038229c,0xa8);
  IVar4 = _objc_msgSend((ID)PTR_PumpDirt_00388094,PTR_s_allocAndAutorelease_003822a4);
  puVar1 = PTR_angle_00320c00;
  fVar11 = (float)((*(double *)(*(int *)PTR_angle_00320c00 + param_3) * DAT_0003a9c8) / DAT_0003a9d0
                  + DAT_0003a9d8);
  IVar4 = PumpDirt::initWithTotalParticles_Angle_andImageGrid_
                    (IVar4,PTR_s_initWithTotalParticles_Angle_and_00382cb0,5,fVar11,(ID)fVar11);
  iVar8 = aniPool;
  Particles::setParticlesDelegate_
            (IVar4,PTR_s_setParticlesDelegate__00382a2c,*(ID *)(param_1 + aniPool));
  iVar9 = *(int *)PTR_x_00320964;
  fVar11 = *(float *)(param_3 + iVar9);
  dVar13 = 25.0;
  if (*PTR_DAT_00320914 != '\0') {
    dVar13 = DAT_0003a9e0;
  }
  dVar14 = *(double *)(*(int *)puVar1 + param_3) + DAT_0003a9e8;
  iVar7 = *(int *)PTR_y_00320968;
  uVar12 = *(undefined4 *)(param_3 + iVar7);
  FUN_0007b5ec(&local_6c,(float)((double)fVar11 + dVar13),uVar12,SUB84(dVar14,0),
               (int)((ulonglong)dVar14 >> 0x20),fVar11,uVar12);
  *(undefined4 *)(IVar4 + iVar9) = local_6c;
  *(undefined4 *)(IVar4 + iVar7) = local_68;
  Particles::startSystem_(IVar4,PTR_s_startSystem__00382a30,5);
  _objc_msgSend(*(ID *)(param_1 + iVar8),PTR_s_addChild__00382194,IVar4);
  if (*(char *)(param_1 + noCandy) == '\0') {
    handlePumpFlow_Pt_Skin_
              (param_1,PTR_s_handlePumpFlow_Pt_Skin__00382cb4,param_3,
               *(ID *)(*(ID *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8),
               *(ID *)(param_1 + candy));
  }
  if (*(int *)(param_1 + twoParts) != 2) {
    if (*(char *)(param_1 + noCandyL) == '\0') {
      handlePumpFlow_Pt_Skin_
                (param_1,PTR_s_handlePumpFlow_Pt_Skin__00382cb4,param_3,
                 *(ID *)(*(ID *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8),
                 *(ID *)(param_1 + candyL));
    }
    if (*(char *)(param_1 + noCandyR) == '\0') {
      handlePumpFlow_Pt_Skin_
                (param_1,PTR_s_handlePumpFlow_Pt_Skin__00382cb4,param_3,
                 *(ID *)(*(ID *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8),
                 *(ID *)(param_1 + candyR));
    }
  }
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_7c = 0;
  local_8c = 0;
  IVar4 = *(ID *)(param_1 + lightBulbs);
  iStack_78 = iStack_88;
  piStack_74 = local_84;
  uStack_70 = uStack_80;
  IVar5 = _objc_msgSend(IVar4,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,auStack_64,
                        0x10);
  puVar2 = PTR_s_handlePumpFlow_Pt_Skin__00382cb4;
  puVar1 = PTR_matPoint_00320ad8;
  if (IVar5 != 0) {
    iVar8 = *local_84;
    do {
      uVar10 = 0;
      do {
        if (*local_84 != iVar8) {
          _objc_enumerationMutation(IVar4);
        }
        IVar6 = *(ID *)(iStack_88 + uVar10 * 4);
        handlePumpFlow_Pt_Skin_(param_1,puVar2,param_3,*(ID *)(IVar6 + *(int *)puVar1),IVar6);
        uVar10 = uVar10 + 1;
      } while (uVar10 < IVar5);
      IVar5 = _objc_msgSend(IVar4,op,&local_8c,auStack_64,0x10);
    } while (IVar5 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene operateSteamTube:] @ 0x3a9f1 =====

/* Function Stack Size: 0xc bytes */

void GameScene::operateSteamTube_(ID param_1,SEL param_2,ID param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  byte bVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *op;
  undefined *op_00;
  int iVar13;
  float *pfVar14;
  ID IVar15;
  int iVar16;
  int iVar17;
  undefined4 uVar18;
  int iVar19;
  int iVar20;
  double *pdVar21;
  undefined4 *puVar22;
  int iVar23;
  undefined4 *puVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  ID IVar27;
  uint uVar28;
  uint uVar29;
  ID self;
  undefined4 uVar30;
  float fVar31;
  float fVar32;
  undefined8 uVar33;
  undefined8 uVar34;
  undefined8 extraout_d1;
  undefined8 extraout_d1_00;
  undefined8 extraout_d1_01;
  undefined8 extraout_d1_02;
  undefined8 extraout_d1_03;
  undefined8 extraout_d1_04;
  undefined8 extraout_d1_05;
  undefined8 extraout_d1_06;
  float fVar35;
  float fVar36;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 extraout_s5_02;
  undefined4 extraout_s5_03;
  undefined4 extraout_s5_04;
  undefined4 extraout_s5_05;
  undefined4 extraout_s5_06;
  float fVar37;
  float fVar38;
  undefined8 unaff_d8;
  undefined8 uVar39;
  undefined8 unaff_d9;
  undefined8 uVar40;
  float fVar41;
  undefined8 unaff_d10;
  undefined8 uVar42;
  undefined8 unaff_d11;
  undefined4 uVar44;
  undefined8 uVar43;
  undefined8 unaff_d12;
  undefined8 uVar45;
  undefined8 unaff_d13;
  undefined8 uVar46;
  float fVar47;
  undefined8 unaff_d14;
  undefined8 uVar48;
  float fVar49;
  undefined8 uVar50;
  undefined4 uVar51;
  undefined8 uVar52;
  undefined8 uVar53;
  double dVar54;
  undefined8 uVar55;
  undefined8 uVar56;
  undefined8 local_2e0;
  uint local_2d0;
  undefined8 local_2b0;
  undefined4 local_2a4;
  undefined4 local_2a0;
  undefined8 local_29c;
  undefined8 local_294;
  undefined8 local_28c;
  undefined8 uStack_284;
  float local_27c;
  float local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined8 local_26c;
  undefined8 local_264;
  undefined8 local_25c;
  undefined8 uStack_254;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  int iStack_240;
  int *local_23c;
  undefined4 uStack_238;
  undefined4 local_234;
  int iStack_230;
  int *piStack_22c;
  undefined4 uStack_228;
  float local_224;
  float local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  int iStack_208;
  int *local_204;
  undefined4 uStack_200;
  undefined4 local_1fc;
  int iStack_1f8;
  int *piStack_1f4;
  undefined4 uStack_1f0;
  float local_1ec;
  float local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  int iStack_1d0;
  int *local_1cc;
  undefined4 uStack_1c8;
  undefined4 local_1c4;
  int iStack_1c0;
  int *piStack_1bc;
  undefined4 uStack_1b8;
  float local_1b4;
  float local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [64];
  int local_64;
  
  puVar7 = PTR_DAT_00320944;
  puVar6 = PTR_DAT_00320914;
  local_2e0 = 0x4070000040700000;
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  pfVar14 = (float *)(*(int *)PTR_rotation_003209c0 + param_3);
  bVar4 = *PTR_DAT_00320914;
  bVar5 = *PTR_DAT_00320944;
  if (bVar5 == 0 || bVar4 == 0) {
    local_2e0 = 0x4070000040a00000;
  }
  if ((bVar4 & bVar5) == 0) {
    uVar53 = 0x4120000041200000;
    if (bVar4 != 0 || bVar5 != 0) {
      uVar53 = 0x4120000041a00000;
    }
  }
  else {
    uVar53 = CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),DAT_0003ae08);
  }
  uVar18 = (undefined4)((ulonglong)unaff_d8 >> 0x20);
  fVar37 = (float)(((double)*pfVar14 * DAT_0003adf8) / DAT_0003ae00);
  uVar46 = CONCAT44(uVar18,fVar37);
  IVar15 = _objc_msgSend(param_3,PTR_s_getCurrentHeightModulated_00382cb8);
  iVar13 = candy;
  puVar12 = PTR_v_00320be4;
  puVar11 = PTR_pos_00320bdc;
  puVar8 = PTR_matPoint_00320ad8;
  uVar50 = CONCAT44(IVar15,IVar15);
  if ((*puVar7 & *puVar6) == 0) {
    local_2b0 = 0x3f8000003f800000;
    puVar22 = &DAT_0003ae10;
    if (*puVar6 != 0 || *puVar7 != 0) {
      local_2b0 = 0x3f80000000000000;
      puVar22 = &DAT_0003ae14;
    }
    uVar25 = *puVar22;
  }
  else {
    local_2b0 = 0x4080000040800000;
    uVar25 = DAT_0003ae0c;
  }
  uVar40 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar25);
  uVar33 = FloatVectorNeg(uVar46,2,2);
  uVar30 = (undefined4)((ulonglong)(double)(float)uVar33 >> 0x20);
  uVar51 = SUB84((double)(float)uVar33,0);
  puVar24 = (undefined4 *)(param_3 + *(int *)PTR_x_00320964);
  iVar16 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
  puVar22 = (undefined4 *)(param_3 + *(int *)PTR_y_00320968);
  uVar48 = CONCAT44((int)((ulonglong)unaff_d13 >> 0x20),*puVar24);
  uVar25 = *(undefined4 *)(iVar16 + *(int *)PTR_v_00320be4);
  uVar42 = CONCAT44((int)((ulonglong)unaff_d14 >> 0x20),*puVar22);
  uVar26 = *(undefined4 *)(iVar16 + *(int *)PTR_v_00320be4 + 4);
  FUN_0007b5ec(&local_1ac,*(undefined4 *)(iVar16 + *(int *)PTR_pos_00320bdc),
               *(undefined4 *)(iVar16 + *(int *)PTR_pos_00320bdc + 4),uVar51,uVar30,*puVar24,
               *puVar22);
  uVar44 = (undefined4)((ulonglong)unaff_d11 >> 0x20);
  uVar43 = CONCAT44(uVar44,local_1ac);
  uVar45 = CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),local_1a8);
  FUN_0007b57c(&local_1b4,uVar25,uVar26,uVar51,uVar30);
  puVar10 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar39 = FloatVectorSub(uVar42,uVar40,2,0x20);
  uVar34 = FloatVectorSub(uVar43,uVar40,2,0x20);
  uVar55 = FloatVectorMult(uVar40,0x3f0000003f000000,2,0x20);
  uVar52 = FloatVectorMult(uVar53,0x3f0000003f000000,2,0x20);
  uVar33 = FloatVectorSub(uVar45,uVar55,2,0x20);
  uVar56 = FloatVectorSub(uVar42,uVar50,2,0x20);
  fVar38 = (float)uVar39;
  uVar39 = FloatVectorAdd(uVar40,uVar43,2);
  uVar42 = FloatVectorSub(uVar48,uVar52,2,0x20);
  fVar41 = (float)uVar42;
  uVar42 = FloatVectorAdd(uVar40,uVar45,2);
  uVar52 = FloatVectorAdd(uVar52,uVar48,2);
  uVar48 = FloatVectorSub(uVar56,local_2b0,2,0x20);
  fVar49 = (float)uVar52;
  fVar47 = (float)uVar48;
  if ((fVar47 <= (float)uVar42) &&
     (((float)uVar34 <= fVar49 && fVar41 <= (float)uVar39) && (float)uVar33 <= fVar38)) {
    iStack_1d0 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_1cc = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_1c8 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_1c4 = 0;
    local_1d4 = 0;
    IVar27 = *(ID *)(param_1 + bouncers);
    iStack_1c0 = iStack_1d0;
    piStack_1bc = local_1cc;
    uStack_1b8 = uStack_1c8;
    IVar15 = _objc_msgSend(IVar27,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_1d4,
                           auStack_a4,0x10);
    puVar9 = PTR_skip_00320af0;
    uVar33 = extraout_d1;
    uVar25 = extraout_s5;
    if (IVar15 != 0) {
      iVar16 = *local_1cc;
      do {
        uVar29 = 0;
        do {
          if (*local_1cc != iVar16) {
            _objc_enumerationMutation(IVar27);
          }
          iVar17 = uVar29 * 4;
          uVar29 = uVar29 + 1;
          *(undefined4 *)(*(int *)(iStack_1d0 + iVar17) + *(int *)puVar9) = 0;
        } while (uVar29 < IVar15);
        IVar15 = _objc_msgSend(IVar27,puVar10,&local_1d4,auStack_a4,0x10);
        uVar33 = extraout_d1_00;
        uVar25 = extraout_s5_00;
      } while (IVar15 != 0);
    }
    fVar31 = *pfVar14;
    if (((fVar31 == 0.0) &&
        ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0'))))
       || ((uVar39 = CONCAT44(uVar25,DAT_0003ae18), fVar31 == DAT_0003ae18 &&
           ((*(int *)(param_1 + gravityButton) != 0 && (*(char *)(param_1 + gravityNormal) == '\0'))
           )))) {
      uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar33 >> 0x20),*puVar24),uVar43,2,0x20);
      uVar42 = FloatVectorNeg(uVar33,2,2);
      uVar34 = FloatVectorMult(uVar53,0x3e8000003e800000,2,0x20);
      uVar39 = CONCAT44(local_1b4,local_1b4);
      if ((float)uVar42 <= (float)uVar34) {
        uVar43 = FloatVectorNeg(uVar39,2,2);
        uVar33 = 0x3f8000003f800000;
        if (local_1b4 < 0.0) {
          uVar39 = CONCAT44(local_1b4,(float)uVar43);
        }
        if (1.0 <= (float)uVar39) {
          uVar43 = CONCAT44((int)((ulonglong)uVar43 >> 0x20),(float)uVar43 / (float)local_2e0);
        }
      }
      else {
        fVar35 = local_1b4 / (float)local_2e0;
        uVar39 = CONCAT44(local_1b4,fVar35);
        uVar43 = CONCAT44(uVar44,(float)uVar33 * 0.25 - fVar35);
      }
    }
    else {
      uVar43 = 0;
    }
    if ((*puVar7 & *puVar6) == 0) {
      pdVar21 = (double *)&DAT_0003bb70;
      if (*puVar7 != 0 || *puVar6 != 0) {
        pdVar21 = (double *)&DAT_0003bb78;
      }
      dVar54 = *pdVar21;
    }
    else {
      dVar54 = DAT_0003ae20;
    }
    uVar33 = CONCAT44((int)((ulonglong)uVar33 >> 0x20),
                      (float)(dVar54 / (double)*(float *)(*(int *)PTR_weight_00320be8 +
                                                         *(int *)(*(int *)(param_1 + iVar13) +
                                                                 *(int *)puVar8))));
    if (((fVar31 != 0.0) &&
        ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0'))))
       || ((fVar31 != DAT_0003ae18 &&
           ((*(int *)(param_1 + gravityButton) != 0 && (*(char *)(param_1 + gravityNormal) == '\0'))
           )))) {
      bVar1 = fVar31 != DAT_0003ae28;
      local_2e0 = FloatVectorMult(local_2e0,0x4170000041700000,2,0x20);
      fVar35 = DAT_0003ae28;
      if (bVar1) {
        fVar35 = DAT_0003ae2c;
      }
      if (bVar1 && (bVar1 && fVar31 != fVar35)) {
        uVar42 = 0x3f0000003f000000;
      }
      else {
        uVar42 = 0x3e8000003e800000;
      }
      uVar33 = FloatVectorMult(uVar33,uVar42,2,0x20);
    }
    uVar42 = FloatVectorAdd(uVar50,uVar40,2);
    uVar39 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar39 >> 0x20),*puVar22),uVar45,2,0x20);
    uVar33 = FloatVectorSub(uVar33,CONCAT44((int)((ulonglong)local_2e0 >> 0x20),
                                            local_1b0 / (float)local_2e0),2,0x20);
    if ((float)uVar42 < (float)uVar39) {
      uVar39 = FloatVectorSub(uVar39,uVar42,2,0x20);
      uVar39 = FloatVectorMult(uVar39,0xc0000000c0000000,2,0x20);
      uVar25 = _expf((int)uVar39);
      uVar33 = FloatVectorMult(uVar33,CONCAT44(uVar25,uVar25),2,0x20);
      uVar43 = FloatVectorMult(uVar43,CONCAT44(uVar25,uVar25),2,0x20);
    }
    FUN_0007b57c(&local_1dc,(int)uVar43,(int)uVar33,SUB84((double)fVar37,0),
                 (int)((ulonglong)(double)fVar37 >> 0x20));
    _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar13) + *(int *)puVar8),
                  PTR_s_applyImpulse_Delta__00382b80,local_1dc,local_1d8,0x3c83126f);
  }
  iVar16 = candyL;
  if (*(int *)(param_1 + twoParts) != 2) {
    iVar17 = *(int *)(*(int *)(param_1 + candyL) + *(int *)puVar8);
    uVar26 = *(undefined4 *)(iVar17 + *(int *)puVar12);
    uVar25 = *(undefined4 *)(*(int *)puVar12 + iVar17 + 4);
    FUN_0007b5ec(*puVar24,&local_1e4,*(undefined4 *)(iVar17 + *(int *)puVar11),
                 *(undefined4 *)(iVar17 + *(int *)puVar11 + 4),uVar51,uVar30,*puVar24,*puVar22);
    uVar44 = (undefined4)((ulonglong)uVar43 >> 0x20);
    uVar43 = CONCAT44(uVar44,local_1e4);
    uVar45 = CONCAT44(uVar18,local_1e0);
    FUN_0007b57c(&local_1ec,uVar26,uVar25,uVar51,uVar30);
    puVar10 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    uVar42 = FloatVectorAdd(uVar40,uVar43,2);
    uVar39 = FloatVectorSub(uVar45,uVar55,2,0x20);
    uVar34 = FloatVectorSub(uVar43,uVar40,2,0x20);
    uVar33 = FloatVectorAdd(uVar40,uVar45,2);
    if ((fVar47 <= (float)uVar33) &&
       ((float)uVar39 <= fVar38 && (fVar41 <= (float)uVar42 && (float)uVar34 <= fVar49))) {
      iStack_208 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      local_204 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uStack_200 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_1fc = 0;
      local_20c = 0;
      IVar27 = *(ID *)(param_1 + bouncers);
      iStack_1f8 = iStack_208;
      piStack_1f4 = local_204;
      uStack_1f0 = uStack_200;
      IVar15 = _objc_msgSend(IVar27,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_20c,
                             auStack_e4,0x10);
      puVar9 = PTR_skip_00320af0;
      uVar33 = extraout_d1_01;
      uVar25 = extraout_s5_01;
      if (IVar15 != 0) {
        iVar17 = *local_204;
        do {
          uVar29 = 0;
          do {
            if (*local_204 != iVar17) {
              _objc_enumerationMutation(IVar27);
            }
            iVar2 = uVar29 * 4;
            uVar29 = uVar29 + 1;
            *(undefined4 *)(*(int *)(iStack_208 + iVar2) + *(int *)puVar9) = 0;
          } while (uVar29 < IVar15);
          IVar15 = _objc_msgSend(IVar27,puVar10,&local_20c,auStack_e4,0x10);
          uVar33 = extraout_d1_02;
          uVar25 = extraout_s5_02;
        } while (IVar15 != 0);
      }
      fVar31 = *pfVar14;
      if (((fVar31 == 0.0) &&
          ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0')))
          ) || ((uVar39 = CONCAT44(uVar25,DAT_0003ae18), fVar31 == DAT_0003ae18 &&
                ((*(int *)(param_1 + gravityButton) != 0 &&
                 (*(char *)(param_1 + gravityNormal) == '\0')))))) {
        uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar33 >> 0x20),*puVar24),uVar43,2,0x20);
        uVar42 = FloatVectorNeg(uVar33,2,2);
        uVar34 = FloatVectorMult(uVar53,0x3e8000003e800000,2,0x20);
        uVar39 = CONCAT44(local_1ec,local_1ec);
        if ((float)uVar42 <= (float)uVar34) {
          uVar43 = FloatVectorNeg(uVar39,2,2);
          uVar33 = 0x3f8000003f800000;
          if (local_1ec < 0.0) {
            uVar39 = CONCAT44(local_1ec,(float)uVar43);
          }
          if (1.0 <= (float)uVar39) {
            uVar43 = CONCAT44((int)((ulonglong)uVar43 >> 0x20),(float)uVar43 / (float)local_2e0);
          }
        }
        else {
          fVar35 = local_1ec / (float)local_2e0;
          uVar39 = CONCAT44(local_1ec,fVar35);
          uVar43 = CONCAT44(uVar44,(float)uVar33 * 0.25 - fVar35);
        }
      }
      else {
        uVar43 = 0;
      }
      if ((*puVar7 & *puVar6) == 0) {
        pdVar21 = (double *)&DAT_0003bb70;
        if (*puVar7 != 0 || *puVar6 != 0) {
          pdVar21 = (double *)&DAT_0003bb78;
        }
        dVar54 = *pdVar21;
      }
      else {
        dVar54 = DAT_0003b590;
      }
      uVar33 = CONCAT44((int)((ulonglong)uVar33 >> 0x20),
                        (float)(dVar54 / (double)*(float *)(*(int *)PTR_weight_00320be8 +
                                                           *(int *)(*(int *)(param_1 + iVar13) +
                                                                   *(int *)puVar8))));
      if (((fVar31 != 0.0) &&
          ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0')))
          ) || ((fVar31 != DAT_0003b598 &&
                ((*(int *)(param_1 + gravityButton) != 0 &&
                 (*(char *)(param_1 + gravityNormal) == '\0')))))) {
        bVar1 = fVar31 != DAT_0003b59c;
        local_2e0 = FloatVectorMult(local_2e0,0x4170000041700000,2,0x20);
        fVar35 = DAT_0003b59c;
        if (bVar1) {
          fVar35 = DAT_0003b5a0;
        }
        if (bVar1 && (bVar1 && fVar31 != fVar35)) {
          uVar42 = 0x3f0000003f000000;
        }
        else {
          uVar42 = 0x3e8000003e800000;
        }
        uVar33 = FloatVectorMult(uVar33,uVar42,2,0x20);
      }
      uVar42 = FloatVectorAdd(uVar50,uVar40,2);
      uVar34 = FloatVectorSub(uVar33,CONCAT44((int)((ulonglong)local_2e0 >> 0x20),
                                              local_1e8 / (float)local_2e0),2,0x20);
      uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar39 >> 0x20),*puVar22),uVar45,2,0x20);
      if ((float)uVar42 < (float)uVar33) {
        uVar33 = FloatVectorSub(uVar33,uVar42,2,0x20);
        uVar33 = FloatVectorMult(uVar33,0xc0000000c0000000,2,0x20);
        uVar25 = _expf((int)uVar33);
        uVar34 = FloatVectorMult(uVar34,CONCAT44(uVar25,uVar25),2,0x20);
        uVar43 = FloatVectorMult(uVar43,CONCAT44(uVar25,uVar25),2,0x20);
      }
      FUN_0007b57c(&local_214,(int)uVar43,(int)uVar34,SUB84((double)fVar37,0),
                   (int)((ulonglong)(double)fVar37 >> 0x20));
      _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar16) + *(int *)puVar8),
                    PTR_s_applyImpulse_Delta__00382b80,local_214,local_210,0x3c83126f);
    }
    iVar16 = candyR;
    iVar17 = *(int *)(*(int *)(param_1 + candyR) + *(int *)puVar8);
    uVar26 = *(undefined4 *)(iVar17 + *(int *)puVar12);
    uVar25 = *(undefined4 *)(*(int *)puVar12 + iVar17 + 4);
    FUN_0007b5ec(*puVar24,&local_21c,*(undefined4 *)(iVar17 + *(int *)puVar11),
                 *(undefined4 *)(iVar17 + *(int *)puVar11 + 4),uVar51,uVar30,*puVar24,*puVar22);
    uVar44 = (undefined4)((ulonglong)uVar43 >> 0x20);
    uVar43 = CONCAT44(uVar44,local_21c);
    uVar45 = CONCAT44(uVar18,local_218);
    FUN_0007b57c(&local_224,uVar26,uVar25,uVar51,uVar30);
    puVar10 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    uVar42 = FloatVectorAdd(uVar40,uVar43,2);
    uVar39 = FloatVectorSub(uVar45,uVar55,2,0x20);
    uVar34 = FloatVectorSub(uVar43,uVar40,2,0x20);
    uVar33 = FloatVectorAdd(uVar40,uVar45,2);
    if ((fVar47 <= (float)uVar33) &&
       ((float)uVar39 <= fVar38 && (fVar41 <= (float)uVar42 && (float)uVar34 <= fVar49))) {
      iStack_240 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      local_23c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uStack_238 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_234 = 0;
      local_244 = 0;
      IVar27 = *(ID *)(param_1 + bouncers);
      iStack_230 = iStack_240;
      piStack_22c = local_23c;
      uStack_228 = uStack_238;
      IVar15 = _objc_msgSend(IVar27,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_244,
                             auStack_124,0x10);
      puVar9 = PTR_skip_00320af0;
      uVar33 = extraout_d1_03;
      uVar18 = extraout_s5_03;
      if (IVar15 != 0) {
        iVar17 = *local_23c;
        do {
          uVar29 = 0;
          do {
            if (*local_23c != iVar17) {
              _objc_enumerationMutation(IVar27);
            }
            iVar2 = uVar29 * 4;
            uVar29 = uVar29 + 1;
            *(undefined4 *)(*(int *)(iStack_240 + iVar2) + *(int *)puVar9) = 0;
          } while (uVar29 < IVar15);
          IVar15 = _objc_msgSend(IVar27,puVar10,&local_244,auStack_124,0x10);
          uVar33 = extraout_d1_04;
          uVar18 = extraout_s5_04;
        } while (IVar15 != 0);
      }
      fVar31 = *pfVar14;
      if (((fVar31 == 0.0) &&
          ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0')))
          ) || ((uVar39 = CONCAT44(uVar18,DAT_0003b598), fVar31 == DAT_0003b598 &&
                ((*(int *)(param_1 + gravityButton) != 0 &&
                 (*(char *)(param_1 + gravityNormal) == '\0')))))) {
        uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar33 >> 0x20),*puVar24),uVar43,2,0x20);
        uVar42 = FloatVectorNeg(uVar33,2,2);
        uVar34 = FloatVectorMult(uVar53,0x3e8000003e800000,2,0x20);
        uVar39 = CONCAT44(local_224,local_224);
        if ((float)uVar42 <= (float)uVar34) {
          uVar42 = FloatVectorNeg(uVar39,2,2);
          uVar33 = 0x3f8000003f800000;
          if (local_224 < 0.0) {
            uVar39 = CONCAT44(local_224,(float)uVar42);
          }
          if (1.0 <= (float)uVar39) {
            uVar42 = CONCAT44((int)((ulonglong)uVar42 >> 0x20),(float)uVar42 / (float)local_2e0);
          }
        }
        else {
          fVar35 = local_224 / (float)local_2e0;
          uVar39 = CONCAT44(local_224,fVar35);
          uVar42 = CONCAT44(uVar44,(float)uVar33 * 0.25 - fVar35);
        }
      }
      else {
        uVar42 = 0;
      }
      if ((*puVar7 & *puVar6) == 0) {
        pdVar21 = (double *)&DAT_0003bb70;
        if (*puVar7 != 0 || *puVar6 != 0) {
          pdVar21 = (double *)&DAT_0003bb78;
        }
        dVar54 = *pdVar21;
      }
      else {
        dVar54 = DAT_0003b590;
      }
      uVar33 = CONCAT44((int)((ulonglong)uVar33 >> 0x20),
                        (float)(dVar54 / (double)*(float *)(*(int *)PTR_weight_00320be8 +
                                                           *(int *)(*(int *)(param_1 + iVar13) +
                                                                   *(int *)puVar8))));
      if (((fVar31 != 0.0) &&
          ((*(int *)(param_1 + gravityButton) == 0 || (*(char *)(param_1 + gravityNormal) != '\0')))
          ) || ((fVar31 != DAT_0003b598 &&
                ((*(int *)(param_1 + gravityButton) != 0 &&
                 (*(char *)(param_1 + gravityNormal) == '\0')))))) {
        bVar1 = fVar31 != DAT_0003b59c;
        local_2e0 = FloatVectorMult(local_2e0,0x4170000041700000,2,0x20);
        fVar35 = DAT_0003b59c;
        if (bVar1) {
          fVar35 = DAT_0003b5a0;
        }
        if (bVar1 && (bVar1 && fVar31 != fVar35)) {
          uVar34 = 0x3f0000003f000000;
        }
        else {
          uVar34 = 0x3e8000003e800000;
        }
        uVar33 = FloatVectorMult(uVar33,uVar34,2,0x20);
      }
      uVar34 = FloatVectorAdd(uVar50,uVar40,2);
      uVar43 = FloatVectorSub(uVar33,CONCAT44((int)((ulonglong)local_2e0 >> 0x20),
                                              local_220 / (float)local_2e0),2,0x20);
      uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar39 >> 0x20),*puVar22),uVar45,2,0x20);
      if ((float)uVar34 < (float)uVar33) {
        uVar33 = FloatVectorSub(uVar33,uVar34,2,0x20);
        uVar33 = FloatVectorMult(uVar33,0xc0000000c0000000,2,0x20);
        uVar18 = _expf((int)uVar33);
        uVar43 = FloatVectorMult(uVar43,CONCAT44(uVar18,uVar18),2,0x20);
        uVar42 = FloatVectorMult(uVar42,CONCAT44(uVar18,uVar18),2,0x20);
      }
      FUN_0007b57c(&local_24c,(int)uVar42,(int)uVar43,SUB84((double)fVar37,0),
                   (int)((ulonglong)(double)fVar37 >> 0x20));
      _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar16) + *(int *)puVar8),
                    PTR_s_applyImpulse_Delta__00382b80,local_24c,local_248,0x3c83126f);
    }
  }
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_25c = 0;
  uStack_254 = 0;
  local_26c = 0;
  local_264 = 0;
  IVar15 = *(ID *)(param_1 + lightBulbs);
  local_2d0 = _objc_msgSend(IVar15,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_26c,
                            auStack_164,0x10);
  iVar2 = bouncers;
  iVar17 = gravityNormal;
  iVar16 = gravityButton;
  op_00 = PTR_s_applyImpulse_Delta__00382b80;
  puVar9 = PTR_weight_00320be8;
  puVar10 = PTR_skip_00320af0;
  if (local_2d0 != 0) {
    uVar50 = FloatVectorAdd(uVar50,uVar40,2);
    uVar53 = FloatVectorMult(uVar53,0x3e8000003e800000,2,0x20);
    iVar19 = *(int *)local_264;
    do {
      uVar29 = 0;
      do {
        if (*(int *)local_264 != iVar19) {
          _objc_enumerationMutation(IVar15);
        }
        iVar23 = *(int *)(local_26c._4_4_ + uVar29 * 4);
        iVar20 = *(int *)(iVar23 + *(int *)puVar8);
        uVar18 = *(undefined4 *)(iVar20 + *(int *)puVar12);
        uVar25 = *(undefined4 *)(*(int *)puVar12 + iVar20 + 4);
        FUN_0007b5ec(*puVar24,&local_274,*(undefined4 *)(iVar20 + *(int *)puVar11),
                     *(undefined4 *)(iVar20 + *(int *)puVar11 + 4),uVar51,uVar30,*puVar24,*puVar22);
        uVar26 = (undefined4)((ulonglong)uVar48 >> 0x20);
        uVar48 = CONCAT44(uVar26,local_274);
        uVar46 = CONCAT44((int)((ulonglong)uVar46 >> 0x20),local_270);
        FUN_0007b57c(&local_27c,uVar18,uVar25,uVar51,uVar30);
        fVar35 = local_278;
        fVar31 = local_27c;
        uVar42 = FloatVectorAdd(uVar40,uVar48,2);
        uVar39 = FloatVectorSub(uVar46,uVar55,2,0x20);
        uVar34 = FloatVectorSub(uVar48,uVar40,2,0x20);
        uVar33 = FloatVectorAdd(uVar40,uVar46,2);
        if ((fVar47 <= (float)uVar33) &&
           ((float)uVar39 <= fVar38 && (fVar41 <= (float)uVar42 && (float)uVar34 <= fVar49))) {
          local_28c = 0;
          uStack_284 = 0;
          local_29c = 0;
          local_294 = 0;
          self = *(ID *)(param_1 + iVar2);
          IVar27 = _objc_msgSend(self,op,&local_29c,auStack_1a4,0x10);
          uVar33 = extraout_d1_05;
          uVar18 = extraout_s5_05;
          if (IVar27 != 0) {
            iVar20 = *(int *)local_294;
            do {
              uVar28 = 0;
              do {
                if (*(int *)local_294 != iVar20) {
                  _objc_enumerationMutation(self);
                }
                iVar3 = uVar28 * 4;
                uVar28 = uVar28 + 1;
                *(undefined4 *)(*(int *)(local_29c._4_4_ + iVar3) + *(int *)puVar10) = 0;
              } while (uVar28 < IVar27);
              IVar27 = _objc_msgSend(self,op,&local_29c,auStack_1a4,0x10);
              uVar33 = extraout_d1_06;
              uVar18 = extraout_s5_06;
            } while (IVar27 != 0);
          }
          fVar32 = *pfVar14;
          if (((fVar32 == 0.0) &&
              ((*(int *)(param_1 + iVar16) == 0 || (*(char *)(param_1 + iVar17) != '\0')))) ||
             ((uVar39 = CONCAT44(uVar18,DAT_0003bb80), fVar32 == DAT_0003bb80 &&
              ((*(int *)(param_1 + iVar16) != 0 && (*(char *)(param_1 + iVar17) == '\0')))))) {
            uVar33 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar33 >> 0x20),*puVar24),uVar48,2,
                                    0x20);
            uVar42 = FloatVectorNeg(uVar33,2,2);
            uVar39 = CONCAT44(fVar31,fVar31);
            if ((float)uVar42 <= (float)uVar53) {
              uVar48 = FloatVectorNeg(uVar39,2,2);
              uVar33 = 0x3f8000003f800000;
              if (fVar31 < 0.0) {
                uVar39 = CONCAT44(fVar31,(float)uVar48);
              }
              if (1.0 <= (float)uVar39) {
                uVar48 = CONCAT44((int)((ulonglong)uVar48 >> 0x20),(float)uVar48 / (float)local_2e0)
                ;
              }
            }
            else {
              fVar36 = fVar31 / (float)local_2e0;
              uVar39 = CONCAT44(fVar31,fVar36);
              uVar48 = CONCAT44(uVar26,(float)uVar33 * 0.25 - fVar36);
            }
          }
          else {
            uVar48 = 0;
          }
          dVar54 = DAT_0003bb68;
          if ((*puVar7 & *puVar6) == 0) {
            pdVar21 = (double *)&DAT_0003bb70;
            if (*puVar7 != 0 || *puVar6 != 0) {
              pdVar21 = (double *)&DAT_0003bb78;
            }
            dVar54 = *pdVar21;
          }
          uVar33 = CONCAT44((int)((ulonglong)uVar33 >> 0x20),
                            (float)(dVar54 / (double)*(float *)(*(int *)(*(int *)(param_1 + iVar13)
                                                                        + *(int *)puVar8) +
                                                               *(int *)puVar9)));
          if (((fVar32 != 0.0) &&
              ((*(int *)(param_1 + iVar16) == 0 || (*(char *)(param_1 + iVar17) != '\0')))) ||
             ((fVar32 != DAT_0003bb80 &&
              ((*(int *)(param_1 + iVar16) != 0 && (*(char *)(param_1 + iVar17) == '\0')))))) {
            bVar1 = fVar32 != DAT_0003bb84;
            local_2e0 = FloatVectorMult(local_2e0,0x4170000041700000,2,0x20);
            fVar31 = DAT_0003bb84;
            if (bVar1) {
              fVar31 = DAT_0003bb88;
            }
            if (bVar1 && (bVar1 && fVar32 != fVar31)) {
              uVar42 = 0x3f0000003f000000;
            }
            else {
              uVar42 = 0x3e8000003e800000;
            }
            uVar33 = FloatVectorMult(uVar33,uVar42,2,0x20);
          }
          uVar42 = FloatVectorSub(CONCAT44(fVar35,*puVar22),uVar46,2,0x20);
          uVar46 = FloatVectorSub(uVar33,CONCAT44((int)((ulonglong)uVar39 >> 0x20),
                                                  fVar35 / (float)local_2e0),2,0x20);
          if ((float)uVar50 < (float)uVar42) {
            uVar33 = FloatVectorSub(uVar42,uVar50,2,0x20);
            uVar33 = FloatVectorMult(uVar33,0xc0000000c0000000,2,0x20);
            uVar18 = _expf((int)uVar33);
            uVar46 = FloatVectorMult(uVar46,CONCAT44(uVar18,uVar18),2,0x20);
            uVar48 = FloatVectorMult(uVar48,CONCAT44(uVar18,uVar18),2,0x20);
          }
          FUN_0007b57c(&local_2a4,(int)uVar48,(int)uVar46,SUB84((double)fVar37,0),
                       (int)((ulonglong)(double)fVar37 >> 0x20));
          _objc_msgSend(*(ID *)(iVar23 + *(int *)puVar8),op_00,local_2a4,local_2a0,0x3c83126f);
        }
        uVar29 = uVar29 + 1;
      } while (uVar29 < local_2d0);
      local_2d0 = _objc_msgSend(IVar15,op,&local_26c,auStack_164,0x10);
    } while (local_2d0 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene cutWithRazor:OrLine1:Line2:Immediate:] @ 0x3bb91 =====

/* WARNING: Heritage AFTER dead removal. Example location: s1 : 0x0003bbd8 */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* Function Stack Size: 0x20 bytes */

int GameScene::cutWithRazor_OrLine1_Line2_Immediate_
              (ID param_1,SEL param_2,ID param_3,Vector param_4,Vector param_5,bool param_6)

{
  uint uVar1;
  byte bVar2;
  byte bVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *op;
  undefined *op_00;
  undefined *puVar19;
  undefined *op_01;
  undefined *puVar20;
  undefined *op_02;
  int iVar21;
  ID IVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  ID IVar27;
  float *pfVar28;
  ID IVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  undefined4 *puVar33;
  int iVar34;
  int iVar35;
  int iVar36;
  int iVar37;
  int iVar38;
  int iVar39;
  ID self;
  uint in_fpscr;
  float fVar40;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined8 uVar41;
  undefined4 uVar42;
  float fVar43;
  undefined4 extraout_s7;
  undefined4 extraout_s11;
  undefined8 uVar44;
  float fVar45;
  undefined4 extraout_s15;
  undefined8 unaff_d13;
  undefined8 uVar46;
  double dVar47;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  int in_stack_0000000c;
  int local_c4;
  
  iVar21 = bungees;
  op = PTR_s_count_00382254;
  IVar22 = _objc_msgSend(*(ID *)(param_1 + bungees),PTR_s_count_00382254,param_4.field0_0x0,
                         param_4.field1_0x4,param_5.field0_0x0);
  op_02 = PTR_s_removePart__00382cbc;
  puVar20 = PTR_s_spiderBusted__00382c5c;
  op_01 = PTR_s_setCut__00382c58;
  puVar19 = PTR_s_playSound__00382698;
  op_00 = PTR_s_objectAtIndex__00382410;
  puVar18 = PTR_pos_00320bdc;
  puVar17 = PTR_wheel_00320bbc;
  puVar16 = PTR_spiderActive_00320bb4;
  puVar15 = PTR_shouldActivate_00320bac;
  puVar14 = PTR_rope_00320ba8;
  puVar13 = PTR_moveLength_00320b98;
  puVar12 = PTR_hasSpider_00320b74;
  puVar11 = PTR_prevPos_00320b44;
  puVar10 = PTR_parts_00320b3c;
  puVar9 = PTR_relaxed_00320b28;
  puVar8 = PTR_cutTime_00320b18;
  puVar7 = PTR_cut_00320b14;
  puVar6 = PTR_DAT_00320944;
  puVar5 = PTR_DAT_00320914;
  uVar4 = DAT_0003bf38;
  local_c4 = 0;
  if (0 < (int)IVar22) {
    iVar23 = *(int *)PTR_height_0032094c;
    iVar36 = *(int *)PTR_width_00320960;
    iVar35 = *(int *)PTR_drawY_00320abc;
    uVar46 = CONCAT44((int)((ulonglong)unaff_d13 >> 0x20),DAT_0003bf34);
    iVar37 = 0;
    iVar24 = *(int *)PTR_drawX_00320ab8;
    iVar25 = *(int *)PTR_y_00320968;
    iVar26 = *(int *)PTR_x_00320964;
    local_c4 = 0;
    do {
      IVar22 = _objc_msgSend(*(ID *)(param_1 + iVar21),op_00);
      self = *(ID *)(IVar22 + *(int *)puVar14);
      if (((self != 0) && (*(int *)(self + *(int *)puVar7) == -1)) &&
         (IVar27 = _objc_msgSend(*(ID *)(self + *(int *)puVar10),op), 0 < (int)(IVar27 - 1))) {
        pfVar28 = (float *)(iVar25 + IVar22);
        iVar38 = 0;
        do {
          IVar27 = _objc_msgSend(*(ID *)(self + *(int *)puVar10),op_00,iVar38);
          iVar39 = iVar38 + 1;
          IVar29 = _objc_msgSend(*(ID *)(self + *(int *)puVar10),op_00,iVar39);
          if (param_3 == 0) {
            if (*(char *)(IVar22 + *(int *)puVar17) != '\0') {
              param_4.field0_0x0 = *(float *)(iVar26 + IVar22);
              bVar2 = *puVar5;
              bVar3 = *puVar6;
              if ((bVar3 & bVar2) == 0) {
                dVar47 = 30.0;
                if (bVar3 != 0 || bVar2 != 0) {
                  dVar47 = DAT_0003c128;
                }
                puVar33 = &DAT_0003c130;
                if (bVar3 != 0 || bVar2 != 0) {
                  puVar33 = &DAT_0003c134;
                }
                fVar40 = (float)((double)*pfVar28 - dVar47);
                uVar42 = *puVar33;
              }
              else {
                param_4 = (Vector)FloatVectorAdd(param_4,uVar46,2);
                uVar41 = FloatVectorAdd(CONCAT44(extraout_s3,*pfVar28),uVar46,2);
                fVar40 = (float)uVar41;
                uVar42 = uVar4;
              }
              iVar34 = FUN_000b85bc(param_4.field0_0x0,param_6,in_stack_00000000,in_stack_00000004,
                                    in_stack_00000008,param_4.field0_0x0,fVar40,uVar42,uVar42);
              if (iVar34 != 0) goto LAB_0003c056;
            }
            fVar40 = *(float *)(*(int *)puVar13 + IVar22);
            uVar1 = in_fpscr & 0xfffffff | (uint)(fVar40 < 0.0) << 0x1f |
                    (uint)(fVar40 == 0.0) << 0x1e;
            in_fpscr = uVar1 | (uint)NAN(fVar40) << 0x1c;
            bVar2 = (byte)(uVar1 >> 0x18);
            if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
              fVar40 = 7.0;
              uVar42 = 0x41700000;
              if (*puVar5 != '\0') {
                fVar40 = 14.0;
                uVar42 = 0x41f00000;
              }
              iVar34 = FUN_000b85bc(param_6,in_stack_00000000,in_stack_00000004,in_stack_00000008,
                                    *(float *)(iVar26 + IVar22) - fVar40,*pfVar28 - fVar40,uVar42,
                                    uVar42);
              if (iVar34 == 1) goto LAB_0003c056;
            }
            iVar34 = *(int *)puVar18;
            iVar34 = FUN_000b82f0(*(undefined4 *)(iVar34 + IVar27),param_6,in_stack_00000000,
                                  in_stack_00000004,in_stack_00000008,
                                  *(undefined4 *)(iVar34 + IVar27),
                                  *(undefined4 *)(IVar27 + iVar34 + 4),
                                  *(undefined4 *)(IVar29 + iVar34),
                                  *(undefined4 *)(IVar29 + iVar34 + 4));
            if (iVar34 == 1) {
LAB_0003c07a:
              if ((*(char *)(IVar22 + *(int *)puVar12) != '\0') &&
                 ((*(char *)(IVar22 + *(int *)puVar16) != '\0' ||
                  (*(char *)(IVar22 + *(int *)puVar15) != '\0')))) {
                spiderBusted_(param_1,puVar20,IVar22);
              }
              local_c4 = local_c4 + 1;
              CTRSoundMgr::playSound_
                        ((ID)PTR_CTRSoundMgr_00387f70,puVar19,*(int *)(self + *(int *)puVar9) + 0x37
                        );
              _objc_msgSend(self,op_01,iVar38);
              if (in_stack_0000000c == 1) {
                *(undefined4 *)(self + *(int *)puVar8) = 0;
                _objc_msgSend(self,op_02,iVar38);
              }
              break;
            }
          }
          else {
            fVar40 = *(float *)(IVar27 + *(int *)puVar11);
            in_fpscr = in_fpscr & 0xfffffff | (uint)(fVar40 == 2.1474836e+09) << 0x1e;
            if ((byte)(in_fpscr >> 0x1e) == 0) {
              fVar40 = (float)FUN_000231b0(*(undefined4 *)(IVar27 + *(int *)puVar18),fVar40,
                                           *(undefined4 *)(IVar29 + *(int *)puVar18),
                                           *(undefined4 *)(IVar29 + *(int *)puVar11));
              fVar30 = (float)FUN_000231b0(*(undefined4 *)(IVar27 + *(int *)puVar18 + 4),
                                           *(undefined4 *)(IVar27 + *(int *)puVar11 + 4),
                                           *(undefined4 *)(IVar29 + *(int *)puVar18 + 4),
                                           *(undefined4 *)(IVar29 + *(int *)puVar11 + 4));
              fVar31 = (float)FUN_000230e4(*(undefined4 *)(IVar27 + *(int *)puVar18),
                                           *(undefined4 *)(IVar27 + *(int *)puVar11),
                                           *(undefined4 *)(IVar29 + *(int *)puVar18),
                                           *(undefined4 *)(IVar29 + *(int *)puVar11));
              fVar32 = (float)FUN_000230e4(*(undefined4 *)(IVar27 + *(int *)puVar18 + 4),
                                           *(undefined4 *)(IVar27 + *(int *)puVar11 + 4),
                                           *(undefined4 *)(IVar29 + *(int *)puVar18 + 4),
                                           *(undefined4 *)(IVar29 + *(int *)puVar11 + 4));
              fVar45 = *(float *)(iVar24 + param_3);
              fVar43 = *(float *)(param_3 + iVar35);
              uVar41 = FloatVectorAdd(CONCAT44(extraout_s7,fVar43),
                                      CONCAT44(extraout_s3_00,*(undefined4 *)(iVar23 + param_3)),2);
              uVar44 = FloatVectorAdd(CONCAT44(extraout_s15,fVar45),
                                      CONCAT44(extraout_s11,*(undefined4 *)(param_3 + iVar36)),2);
              uVar1 = in_fpscr & 0xfffffff;
              in_fpscr = uVar1 | (uint)(fVar32 < fVar43) << 0x1f | (uint)(fVar32 == fVar43) << 0x1e
                         | (uint)(fVar43 <= fVar32) << 0x1d;
              if ((-1 < (int)in_fpscr) &&
                 (fVar30 <= (float)uVar41 &&
                  (-1 < (int)(uVar1 | (uint)(fVar31 < fVar45) << 0x1f |
                              (uint)(fVar31 == fVar45) << 0x1e | (uint)(fVar45 <= fVar31) << 0x1d)
                  && fVar40 <= (float)uVar44))) goto LAB_0003c07a;
            }
          }
LAB_0003c056:
          IVar27 = _objc_msgSend(*(ID *)(self + *(int *)puVar10),op);
          iVar38 = iVar39;
        } while (iVar39 < (int)(IVar27 - 1));
      }
      IVar22 = _objc_msgSend(*(ID *)(param_1 + iVar21),op);
      iVar37 = iVar37 + 1;
    } while (iVar37 < (int)IVar22);
  }
  return local_c4;
}



// ===== -[GameScene spiderBusted:] @ 0x3c139 =====

/* Function Stack Size: 0xc bytes */

void GameScene::spiderBusted_(ID param_1,SEL param_2,ID param_3)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  undefined1 auVar6 [28];
  undefined1 auVar7 [28];
  undefined1 auVar8 [20];
  undefined1 auVar9 [20];
  undefined *puVar10;
  undefined *puVar11;
  ID IVar12;
  ID IVar13;
  u_int32_t uVar14;
  double *pdVar15;
  undefined4 uVar16;
  cfstringStruct *pcVar17;
  int iVar18;
  int iVar19;
  undefined4 uVar20;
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
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 in_stack_ffffffd0;
  
  puVar10 = PTR_DAT_00320cd4;
  IVar12 = _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_getIntForKey__00382554,
                         *(undefined4 *)PTR_DAT_00320cd4);
  _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_setInt_forKey__00382610,IVar12 + 1,
                *(undefined4 *)puVar10);
  puVar11 = PTR_CTRRootController_00387f6c;
  puVar10 = PTR__OBJC_CLASS___NSString_00387f00;
  if (IVar12 == 199) {
    IVar12 = CTRResourceMgr::getString_
                       ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar12 = NSString::stringWithFormat_
                       ((ID)puVar10,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__SpiderTammer_,
                        IVar12);
    pcVar17 = &cf_1058341284;
  }
  else {
    if (IVar12 != 0x27) goto LAB_0003c28c;
    IVar12 = CTRResourceMgr::getString_
                       ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar12 = NSString::stringWithFormat_
                       ((ID)puVar10,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__SpiderBusted_,
                        IVar12);
    pcVar17 = &cf_681486608;
  }
  CTRRootController::postAchievement_Name_
            ((ID)puVar11,PTR_s_postAchievement_Name__00382670,(ID)pcVar17,IVar12);
LAB_0003c28c:
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x45);
  *(undefined1 *)(param_3 + *(int *)PTR_hasSpider_00320b74) = 0;
  IVar12 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xa6,0xb);
  Image::doRestoreCutTransparency(IVar12,PTR_s_doRestoreCutTransparency_0038262c);
  IVar13 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar13 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar13,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
  puVar11 = PTR_s_addKeyFrame__00382310;
  puVar10 = PTR_spider_00320bb0;
  if ((*(int *)(param_1 + gravityButton) == 0) || (*(char *)(param_1 + gravityNormal) != '\0')) {
    iVar18 = *(int *)PTR_x_00320964;
    iVar19 = *(int *)PTR_y_00320968;
    uVar22 = FPToFixed(CONCAT44(extraout_s3,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar18)),0,0,3,
                       0x20);
    uVar21 = FPToFixed(CONCAT44(extraout_s1,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar19)),0,0,3,
                       0x20);
    uVar22 = FixedToFP(uVar22,0,0,0,0x20);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    auVar6._4_4_ = (int)uVar22;
    auVar6._0_4_ = 3;
    auVar6._8_4_ = (int)uVar21;
    auVar6._12_8_ = in_stack_ffffffd0;
    auVar6._20_8_ = 0;
    Timeline::addKeyFrame_(IVar13,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar6 << 0x40));
    pdVar15 = (double *)&DAT_0003c6f0;
    if (*PTR_DAT_00320914 != '\0') {
      pdVar15 = (double *)&DAT_0003c6f8;
    }
    uVar21 = FPToFixed(CONCAT44(extraout_s1_00,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar18)),0,0,3
                       ,0x20);
    uVar22 = FixedToFP(CONCAT44(extraout_s3_00,
                                (int)(longlong)
                                     ((double)*(float *)(*(int *)(param_3 + *(int *)puVar10) +
                                                        iVar19) - *pdVar15)),0,0,0,0x20);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    KVar2.field3_0xc.field0.field0_0x0 = (float)(int)uVar21;
    KVar2.field2_0x8 = 3;
    KVar2.field3_0xc.field0.field1_0x4 = (float)(int)uVar22;
    KVar2.field3_0xc._8_8_ = in_stack_ffffffd0;
    KVar2.field0_0x0 = 0.3;
    KVar2.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar13,puVar11,KVar2);
    uVar21 = FPToFixed(CONCAT44(extraout_s5,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar18)),0,0,3
                       ,0x20);
    uVar22 = FloatVectorAdd(CONCAT44(extraout_s3_01,
                                     *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar19)),
                            CONCAT44(extraout_s1_01,*(undefined4 *)PTR_DAT_00320924),2);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    uVar22 = FPToFixed(uVar22,0,0,3,0x20);
    uVar16 = (undefined4)uVar21;
    uVar21 = FixedToFP(uVar22,0,0,0,0x20);
    uVar20 = (undefined4)uVar21;
  }
  else {
    iVar18 = *(int *)PTR_x_00320964;
    iVar19 = *(int *)PTR_y_00320968;
    uVar22 = FPToFixed(CONCAT44(extraout_s3,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar18)),0,0,3,
                       0x20);
    uVar21 = FPToFixed(CONCAT44(extraout_s1,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar19)),0,0,3,
                       0x20);
    uVar22 = FixedToFP(uVar22,0,0,0,0x20);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    auVar7._4_4_ = (int)uVar22;
    auVar7._0_4_ = 3;
    auVar7._8_4_ = (int)uVar21;
    auVar7._12_8_ = in_stack_ffffffd0;
    auVar7._20_8_ = 0;
    Timeline::addKeyFrame_(IVar13,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar7 << 0x40));
    pdVar15 = (double *)&DAT_0003c6f0;
    if (*PTR_DAT_00320914 != '\0') {
      pdVar15 = (double *)&DAT_0003c6f8;
    }
    uVar21 = FPToFixed(CONCAT44(extraout_s1_02,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar18)),0,0,3
                       ,0x20);
    uVar22 = FixedToFP(CONCAT44(extraout_s3_02,
                                (int)(longlong)
                                     ((double)*(float *)(*(int *)(param_3 + *(int *)puVar10) +
                                                        iVar19) + *pdVar15)),0,0,0,0x20);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    KVar1.field3_0xc.field0.field0_0x0 = (float)(int)uVar21;
    KVar1.field2_0x8 = 3;
    KVar1.field3_0xc.field0.field1_0x4 = (float)(int)uVar22;
    KVar1.field3_0xc._8_8_ = in_stack_ffffffd0;
    KVar1.field0_0x0 = 0.3;
    KVar1.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar13,puVar11,KVar1);
    uVar21 = FPToFixed(CONCAT44(extraout_s5_00,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar18)),0,0,3
                       ,0x20);
    uVar22 = FloatVectorSub(CONCAT44(extraout_s3_03,
                                     *(undefined4 *)(*(int *)(param_3 + *(int *)puVar10) + iVar19)),
                            CONCAT44(extraout_s1_03,*(undefined4 *)PTR_DAT_00320924),2,0x20);
    uVar21 = FixedToFP(uVar21,0,0,0,0x20);
    uVar22 = FPToFixed(uVar22,0,0,3,0x20);
    uVar16 = (undefined4)uVar21;
    uVar21 = FixedToFP(uVar22,0,0,0,0x20);
    uVar20 = (undefined4)uVar21;
  }
  KVar3.field3_0xc.field0.field0_0x0 = (float)uVar16;
  KVar3.field2_0x8 = 2;
  KVar3.field3_0xc.field0.field1_0x4 = (float)uVar20;
  KVar3.field3_0xc._8_8_ = in_stack_ffffffd0;
  KVar3.field0_0x0 = 1.0;
  KVar3.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar13,puVar11,KVar3);
  puVar10 = PTR_s_addKeyFrame__00382310;
  auVar8._4_8_ = in_stack_ffffffd0;
  auVar8._0_4_ = uVar20;
  auVar8._12_8_ = 0;
  KVar4.field2_0x8 = SUB204(auVar8 << 0x40,0);
  KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar8 << 0x40,4);
  KVar4.field0_0x0 = 0.0;
  KVar4.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar13,PTR_s_addKeyFrame__00382310,KVar4);
  uVar14 = _arc4random();
  iVar18 = uVar14 % 0xf1 - 0x78;
  uVar21 = FixedToFP(CONCAT44(iVar18,iVar18),0,0,0,0x20);
  auVar9._4_4_ = uVar20;
  auVar9._0_4_ = (int)uVar21;
  auVar9._8_8_ = in_stack_ffffffd0;
  auVar9._16_4_ = 0;
  KVar5.field2_0x8 = SUB204(auVar9 << 0x20,0);
  KVar5.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar9 << 0x20,4);
  KVar5.field0_0x0 = 1.0;
  KVar5.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar13,puVar10,KVar5);
  BaseElement::addTimeline_withID_(IVar12,PTR_s_addTimeline_withID__0038292c,IVar13,0);
  BaseElement::playTimeline_(IVar12,PTR_s_playTimeline__00382318,0);
  puVar11 = PTR_spider_00320bb0;
  iVar18 = *(int *)PTR_y_00320968;
  *(undefined4 *)(*(int *)PTR_x_00320964 + IVar12) =
       *(undefined4 *)(*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + *(int *)PTR_x_00320964);
  puVar10 = PTR_anchor_00320948;
  uVar16 = *(undefined4 *)PTR_DAT_00320938;
  *(undefined4 *)(IVar12 + iVar18) = *(undefined4 *)(*(int *)(param_3 + *(int *)puVar11) + iVar18);
  iVar18 = aniPool;
  *(char *)(IVar12 + *(int *)puVar10) = (char)uVar16;
  Timeline::setDelegate_(IVar13,PTR_s_setDelegate__00382240,*(ID *)(param_1 + iVar18));
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar18),PTR_s_addChild__00382194,IVar12);
  return;
}



// ===== -[GameScene spiderWon:] @ 0x3c701 =====

/* Function Stack Size: 0xc bytes */

void GameScene::spiderWon_(ID param_1,SEL param_2,ID param_3)

{
  undefined1 uVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  float fVar5;
  undefined1 auVar6 [28];
  undefined1 auVar7 [28];
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *puVar16;
  int iVar17;
  ID IVar18;
  ID self;
  ID IVar19;
  double *pdVar20;
  int iVar21;
  int iVar22;
  ID IVar23;
  int iVar24;
  ID IVar25;
  bool bVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 extraout_s1;
  undefined8 uVar29;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined8 uVar30;
  undefined8 in_stack_ffffff9c;
  
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x46);
  iVar17 = bungees;
  op = PTR_s_count_00382254;
  IVar18 = _objc_msgSend(*(ID *)(param_1 + bungees),PTR_s_count_00382254);
  iVar21 = candy;
  puVar16 = PTR_s_spiderBusted__00382c5c;
  op_02 = PTR_s_setCut__00382c58;
  op_01 = PTR_s_destroyRope_00382b0c;
  op_00 = PTR_s_objectAtIndex__00382410;
  puVar15 = PTR_spiderActive_00320bb4;
  puVar14 = PTR_rope_00320ba8;
  puVar13 = PTR_hasSpider_00320b74;
  puVar12 = PTR_parts_00320b3c;
  puVar11 = PTR_tail_00320b2c;
  puVar10 = PTR_forceWhite_00320b1c;
  puVar9 = PTR_cut_00320b14;
  puVar8 = PTR_matPoint_00320ad8;
  if (0 < (int)IVar18) {
    IVar25 = 0;
    do {
      self = _objc_msgSend(*(ID *)(param_1 + iVar17),op_00,IVar25);
      IVar23 = *(ID *)(self + *(int *)puVar14);
      if ((IVar23 != 0) &&
         (*(int *)(IVar23 + *(int *)puVar11) ==
          *(int *)(*(int *)(param_1 + iVar21) + *(int *)puVar8))) {
        if (*(int *)(IVar23 + *(int *)puVar9) == -1) {
          IVar19 = _objc_msgSend(*(ID *)(IVar23 + *(int *)puVar12),op);
          _objc_msgSend(IVar23,op_02,IVar19 - 2);
          *(undefined1 *)(IVar23 + *(int *)puVar10) = 0;
        }
        else {
          _objc_msgSend(self,op_01);
        }
        if (*(char *)(self + *(int *)puVar13) != '\0') {
          bVar26 = *(char *)(self + *(int *)puVar15) != '\0';
          IVar23 = 0;
          if (bVar26) {
            IVar23 = param_3;
          }
          if (bVar26 && self != IVar23) {
            spiderBusted_(param_1,puVar16,self);
          }
        }
      }
      IVar25 = IVar25 + 1;
    } while (IVar18 != IVar25);
  }
  *(undefined1 *)(param_3 + *(int *)PTR_hasSpider_00320b74) = 0;
  *(undefined1 *)(param_1 + spiderTookCandy) = 1;
  *(undefined1 *)(param_1 + noCandy) = 1;
  IVar18 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xa6,0xc);
  Image::doRestoreCutTransparency(IVar18,PTR_s_doRestoreCutTransparency_0038262c);
  iVar17 = candy;
  puVar8 = PTR_anchor_00320948;
  uVar1 = (undefined1)*(undefined4 *)PTR_DAT_00320938;
  *(undefined1 *)(*(int *)(param_1 + candy) + *(int *)PTR_parentAnchor_00320954) = uVar1;
  puVar9 = PTR_x_00320964;
  iVar21 = *(int *)puVar8;
  *(undefined1 *)(*(int *)(param_1 + iVar17) + iVar21) = uVar1;
  puVar8 = PTR_y_00320968;
  iVar22 = *(int *)puVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar17) + iVar22) = 0;
  iVar24 = *(int *)puVar8;
  *(undefined4 *)(*(int *)(param_1 + iVar17) + iVar24) = 0xc0a00000;
  puVar10 = PTR_s_addChild__00382194;
  BaseElement::addChild_(IVar18,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar17));
  IVar25 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar25 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar25,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
  puVar11 = PTR_s_addKeyFrame__00382310;
  puVar9 = PTR_spider_00320bb0;
  puVar8 = PTR_DAT_00320914;
  if ((*(int *)(param_1 + gravityButton) == 0) || (*(char *)(param_1 + gravityNormal) != '\0')) {
    fVar5 = 10.0;
    if (*PTR_DAT_00320914 != '\0') {
      fVar5 = 20.0;
    }
    uVar30 = FPToFixed(CONCAT44(extraout_s3,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar22)),0,0,3,
                       0x20);
    uVar29 = FixedToFP(CONCAT44(extraout_s1,
                                (int)(longlong)
                                     (*(float *)(*(int *)(param_3 + *(int *)PTR_spider_00320bb0) +
                                                iVar24) - fVar5)),0,0,0,0x20);
    uVar30 = FixedToFP(uVar30,0,0,0,0x20);
    auVar6._4_4_ = (int)uVar30;
    auVar6._0_4_ = 3;
    auVar6._8_4_ = (int)uVar29;
    auVar6._12_8_ = in_stack_ffffff9c;
    auVar6._20_8_ = 0;
    Timeline::addKeyFrame_(IVar25,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar6 << 0x40));
    pdVar20 = (double *)&DAT_0003cdb8;
    if (*puVar8 != '\0') {
      pdVar20 = (double *)&DAT_0003cdc0;
    }
    uVar29 = FPToFixed(CONCAT44(extraout_s1_00,
                                *(undefined4 *)(iVar22 + *(int *)(param_3 + *(int *)puVar9))),0,0,3,
                       0x20);
    uVar30 = FixedToFP(CONCAT44(extraout_s3_00,
                                (int)(longlong)
                                     ((double)*(float *)(*(int *)(param_3 + *(int *)puVar9) + iVar24
                                                        ) - *pdVar20)),0,0,0,0x20);
    uVar29 = FixedToFP(uVar29,0,0,0,0x20);
    KVar3.field3_0xc.field0.field0_0x0 = (float)(int)uVar29;
    KVar3.field2_0x8 = 3;
    KVar3.field3_0xc.field0.field1_0x4 = (float)(int)uVar30;
    KVar3.field3_0xc._8_8_ = in_stack_ffffff9c;
    KVar3.field0_0x0 = 0.3;
    KVar3.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar25,puVar11,KVar3);
    uVar29 = FPToFixed(CONCAT44(extraout_s5,
                                *(undefined4 *)(iVar22 + *(int *)(param_3 + *(int *)puVar9))),0,0,3,
                       0x20);
    uVar30 = FloatVectorAdd(CONCAT44(extraout_s3_01,
                                     *(undefined4 *)(*(int *)(param_3 + *(int *)puVar9) + iVar24)),
                            CONCAT44(extraout_s1_01,*(undefined4 *)PTR_DAT_00320924),2);
    uVar29 = FixedToFP(uVar29,0,0,0,0x20);
    uVar30 = FPToFixed(uVar30,0,0,3,0x20);
    uVar27 = (undefined4)uVar29;
    uVar29 = FixedToFP(uVar30,0,0,0,0x20);
    uVar28 = (undefined4)uVar29;
  }
  else {
    fVar5 = 10.0;
    if (*PTR_DAT_00320914 != '\0') {
      fVar5 = 20.0;
    }
    uVar30 = FPToFixed(CONCAT44(extraout_s3,
                                *(undefined4 *)
                                 (*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar22)),0,0,3,
                       0x20);
    uVar29 = FixedToFP(CONCAT44(extraout_s1,
                                (int)(longlong)
                                     (*(float *)(*(int *)(param_3 + *(int *)PTR_spider_00320bb0) +
                                                iVar24) - fVar5)),0,0,0,0x20);
    uVar30 = FixedToFP(uVar30,0,0,0,0x20);
    auVar7._4_4_ = (int)uVar30;
    auVar7._0_4_ = 3;
    auVar7._8_4_ = (int)uVar29;
    auVar7._12_8_ = in_stack_ffffff9c;
    auVar7._20_8_ = 0;
    Timeline::addKeyFrame_(IVar25,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar7 << 0x40));
    pdVar20 = (double *)&DAT_0003cdb8;
    if (*puVar8 != '\0') {
      pdVar20 = (double *)&DAT_0003cdc0;
    }
    uVar29 = FPToFixed(CONCAT44(extraout_s1_02,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar9) + iVar22)),0,0,3,
                       0x20);
    uVar30 = FixedToFP(CONCAT44(extraout_s3_02,
                                (int)(longlong)
                                     ((double)*(float *)(*(int *)(param_3 + *(int *)puVar9) + iVar24
                                                        ) + *pdVar20)),0,0,0,0x20);
    uVar29 = FixedToFP(uVar29,0,0,0,0x20);
    KVar2.field3_0xc.field0.field0_0x0 = (float)(int)uVar29;
    KVar2.field2_0x8 = 3;
    KVar2.field3_0xc.field0.field1_0x4 = (float)(int)uVar30;
    KVar2.field3_0xc._8_8_ = in_stack_ffffff9c;
    KVar2.field0_0x0 = 0.3;
    KVar2.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar25,puVar11,KVar2);
    uVar29 = FPToFixed(CONCAT44(extraout_s5_00,
                                *(undefined4 *)(*(int *)(param_3 + *(int *)puVar9) + iVar22)),0,0,3,
                       0x20);
    uVar30 = FloatVectorSub(CONCAT44(extraout_s3_03,
                                     *(undefined4 *)(*(int *)(param_3 + *(int *)puVar9) + iVar24)),
                            CONCAT44(extraout_s1_03,*(undefined4 *)PTR_DAT_00320924),2,0x20);
    uVar29 = FixedToFP(uVar29,0,0,0,0x20);
    uVar30 = FPToFixed(uVar30,0,0,3,0x20);
    uVar27 = (undefined4)uVar29;
    uVar29 = FixedToFP(uVar30,0,0,0,0x20);
    uVar28 = (undefined4)uVar29;
  }
  KVar4.field3_0xc.field0.field0_0x0 = (float)uVar27;
  KVar4.field2_0x8 = 2;
  KVar4.field3_0xc.field0.field1_0x4 = (float)uVar28;
  KVar4.field3_0xc._8_8_ = in_stack_ffffff9c;
  KVar4.field0_0x0 = 1.0;
  KVar4.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar25,puVar11,KVar4);
  BaseElement::addTimeline_withID_(IVar18,PTR_s_addTimeline_withID__0038292c,IVar25,0);
  BaseElement::playTimeline_(IVar18,PTR_s_playTimeline__00382318,0);
  puVar8 = PTR_spider_00320bb0;
  *(undefined4 *)(IVar18 + iVar22) =
       *(undefined4 *)(*(int *)(param_3 + *(int *)PTR_spider_00320bb0) + iVar22);
  uVar29 = FloatVectorAdd(CONCAT44(extraout_s1_04,
                                   *(undefined4 *)(*(int *)(param_3 + *(int *)puVar8) + iVar24)),
                          0xc1200000c1200000,2);
  *(int *)(IVar18 + iVar24) = (int)uVar29;
  iVar17 = aniPool;
  *(undefined1 *)(IVar18 + iVar21) = uVar1;
  Timeline::setDelegate_(IVar25,PTR_s_setDelegate__00382240,*(ID *)(param_1 + iVar17));
  _objc_msgSend(*(ID *)(param_1 + iVar17),puVar10,IVar18);
  if (*(int *)(param_1 + restartState) != 0) {
    IVar18 = NSDictionary::dictionaryWithObjectsAndKeys_
                       ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                        PTR_s_dictionaryWithObjectsAndKeys__00382464,&cf_spiderhasgotcandy,
                        &cf_reason,0);
    postGameEventToFlurry_andAdditionalParams_
              (param_1,PTR_s_postGameEventToFlurry_andAdditio_00382ae4,0x32f3e8,IVar18);
    _objc_msgSend(*(ID *)(param_1 + dd),PTR_s_callObject_Selector_Param_afterD_00382a78,param_1,
                  PTR_s_gameLost_00382ba0,0,0x40000000);
  }
  return;
}



// ===== -[GameScene popBubble:] @ 0x3cdc9 =====

/* Function Stack Size: 0xc bytes */

void GameScene::popBubble_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *puVar1;
  undefined *op_00;
  undefined *op_01;
  int iVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  ID IVar10;
  int iVar11;
  ID IVar12;
  float extraout_s0;
  float extraout_s0_00;
  float extraout_s0_01;
  float extraout_s1;
  float extraout_s1_00;
  float extraout_s1_01;
  undefined4 uVar13;
  int *piVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 local_f4;
  int iStack_f0;
  int *local_ec;
  undefined4 uStack_e8;
  undefined4 local_e4;
  int iStack_e0;
  int *piStack_dc;
  undefined4 uStack_d8;
  undefined4 local_d4;
  int iStack_d0;
  int *local_cc;
  undefined4 uStack_c8;
  undefined4 local_c4;
  int iStack_c0;
  int *piStack_bc;
  undefined4 uStack_b8;
  undefined1 auStack_b4 [64];
  undefined1 auStack_74 [64];
  int local_34;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar13 = 0;
  iVar9 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar14 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar15 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  local_c4 = 0;
  local_d4 = 0;
  IVar10 = *(ID *)(param_1 + ghosts);
  uVar16 = 0x10;
  iStack_d0 = iVar9;
  local_cc = piVar14;
  uStack_c8 = uVar15;
  iStack_c0 = iVar9;
  piStack_bc = piVar14;
  uStack_b8 = uVar15;
  IVar3 = _objc_msgSend(IVar10,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_d4,auStack_74,
                        0x10);
  iVar2 = shouldRestoreSecondGhost;
  iVar7 = candyBubbleR;
  iVar5 = candyBubble;
  op_01 = PTR_s_resetToState__00382b28;
  op_00 = PTR_s_setCyclingEnabled__00382b24;
  puVar1 = PTR_s_bubble_00382b1c;
  if (IVar3 != 0) {
    iVar11 = *local_cc;
    do {
      uVar8 = 0;
      do {
        if (*local_cc != iVar11) {
          _objc_enumerationMutation(IVar10);
        }
        IVar12 = *(ID *)(iStack_d0 + uVar8 * 4);
        IVar4 = _objc_msgSend(IVar12,puVar1);
        if (IVar4 == param_3) {
          _objc_msgSend(IVar12,op_00,1);
          _objc_msgSend(IVar12,op_01,1);
        }
        if (((*(ID *)(param_1 + iVar5) == param_3) && (*(char *)(param_1 + iVar2) != '\0')) &&
           (IVar4 = _objc_msgSend(IVar12,puVar1), IVar4 == *(ID *)(param_1 + iVar7))) {
          _objc_msgSend(IVar12,op_00,1);
          _objc_msgSend(IVar12,op_01,1);
          *(undefined4 *)(param_1 + iVar7) = 0;
          *(undefined1 *)(param_1 + iVar2) = 0;
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < IVar3);
      uVar16 = 0x10;
      IVar3 = _objc_msgSend(IVar10,op,&local_d4,auStack_74,0x10);
    } while (IVar3 != 0);
  }
  if (*(int *)(param_1 + twoParts) == 2) {
    if (*(ID *)(param_1 + candyBubble) != param_3) goto LAB_0003d06a;
    piVar6 = &candy;
    iVar5 = candyBubble;
  }
  else {
    if (*(ID *)(param_1 + candyBubbleL) == param_3) {
      *(undefined4 *)(param_1 + candyBubbleL) = 0;
      _objc_msgSend(*(ID *)(param_1 + candyL),PTR_s_setBubble__00382b20,0,0,uVar16);
      popBubbleAtX_Y_(param_1,PTR_s_popBubbleAtX_Y__00382b50,extraout_s0,extraout_s1);
    }
    if (*(ID *)(param_1 + candyBubbleR) != param_3) goto LAB_0003d06a;
    piVar6 = &candyR;
    iVar5 = candyBubbleR;
  }
  iVar7 = *piVar6;
  *(undefined4 *)(param_1 + iVar5) = 0;
  _objc_msgSend(*(ID *)(param_1 + iVar7),PTR_s_setBubble__00382b20,0,0,uVar16);
  popBubbleAtX_Y_(param_1,PTR_s_popBubbleAtX_Y__00382b50,extraout_s0_00,extraout_s1_00);
LAB_0003d06a:
  IVar10 = *(ID *)(param_1 + lightBulbs);
  local_f4 = uVar13;
  iStack_f0 = iVar9;
  local_ec = piVar14;
  uStack_e8 = uVar15;
  local_e4 = uVar13;
  iStack_e0 = iVar9;
  piStack_dc = piVar14;
  uStack_d8 = uVar15;
  IVar3 = _objc_msgSend(IVar10,op,&local_f4,auStack_b4,0x10);
  puVar1 = PTR_s_bubble_00382b1c;
  if (IVar3 != 0) {
    iVar9 = *local_ec;
    do {
      uVar8 = 0;
      do {
        if (*local_ec != iVar9) {
          _objc_enumerationMutation(IVar10);
        }
        IVar12 = *(ID *)(iStack_f0 + uVar8 * 4);
        IVar4 = _objc_msgSend(IVar12,puVar1);
        if (IVar4 == param_3) {
          _objc_msgSend(IVar12,PTR_s_setBubble__00382b20,0);
          popBubbleAtX_Y_(param_1,PTR_s_popBubbleAtX_Y__00382b50,extraout_s0_01,extraout_s1_01);
          goto LAB_0003d13e;
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < IVar3);
      IVar3 = _objc_msgSend(IVar10,op,&local_f4,auStack_b4,0x10);
    } while (IVar3 != 0);
  }
LAB_0003d13e:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene popBubbleAtX:Y:] @ 0x3d169 =====

/* Function Stack Size: 0x10 bytes */

void GameScene::popBubbleAtX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  int iVar6;
  ID self;
  undefined4 in_r2;
  undefined4 in_r3;
  float extraout_s0;
  
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x30);
  IVar5 = Image::createWithResID_((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xd2);
  Image::doRestoreCutTransparency(IVar5,PTR_s_doRestoreCutTransparency_0038262c);
  puVar3 = PTR_y_00320968;
  puVar2 = PTR_anchor_00320948;
  *(undefined4 *)(IVar5 + *(int *)PTR_x_00320964) = in_r2;
  puVar1 = PTR_DAT_00320938;
  *(undefined4 *)(IVar5 + *(int *)puVar3) = in_r3;
  *(char *)(IVar5 + *(int *)puVar2) = (char)*(undefined4 *)puVar1;
  iVar6 = Animation::addAnimationDelay_Loop_First_Last_
                    (IVar5,PTR_s_addAnimationDelay_Loop_First_Las_00382a14,extraout_s0,0x3d4ccccd,0,
                     0);
  self = BaseElement::getTimeline_(IVar5,PTR_s_getTimeline__00382284,iVar6);
  iVar4 = aniPool;
  _objc_msgSend(self,PTR_s_setDelegate__00382240,*(undefined4 *)(param_1 + aniPool));
  BaseElement::playTimeline_(IVar5,PTR_s_playTimeline__00382318,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar4),PTR_s_addChild__00382194,IVar5);
  return;
}



// ===== -[GameScene handleBubbleTouch:X:Y:] @ 0x3d299 =====

/* Function Stack Size: 0x14 bytes */

bool GameScene::handleBubbleTouch_X_Y_
               (ID param_1,SEL param_2,ID param_3,float param_4,float param_5)

{
  double dVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  undefined4 *puVar5;
  float *pfVar6;
  cfstringStruct *pcVar7;
  undefined4 in_r3;
  undefined8 uVar8;
  undefined8 in_d1;
  undefined8 uVar9;
  undefined8 in_d2;
  undefined8 uVar10;
  undefined8 in_d3;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined8 in_d4;
  undefined8 uVar13;
  undefined8 in_d5;
  undefined8 uVar14;
  undefined4 in_stack_00000000;
  
  puVar5 = (undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera));
  uVar12 = (undefined4)((ulonglong)in_d2 >> 0x20);
  uVar9 = FloatVectorAdd(CONCAT44((int)((ulonglong)in_d1 >> 0x20),*puVar5),CONCAT44(in_r3,in_r3),2);
  uVar8 = FloatVectorAdd(CONCAT44(uVar12,puVar5[1]),CONCAT44(param_5,in_stack_00000000),2);
  pfVar6 = (float *)(*(int *)(param_3 + *(int *)PTR_matPoint_00320ad8) + *(int *)PTR_pos_00320bdc);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    puVar5 = &DAT_0003d558;
    dVar1 = 30.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      puVar5 = &DAT_0003d55c;
      dVar1 = DAT_0003d548;
    }
    uVar11 = CONCAT44((int)((ulonglong)in_d3 >> 0x20),(float)((double)*pfVar6 - dVar1));
    uVar10 = CONCAT44(uVar12,(float)((double)pfVar6[1] - dVar1));
    uVar12 = *puVar5;
  }
  else {
    uVar10 = CONCAT44((int)((ulonglong)in_d5 >> 0x20),DAT_0003d550);
    uVar11 = FloatVectorAdd(CONCAT44(uVar12,*pfVar6),uVar10,2);
    uVar10 = FloatVectorAdd(CONCAT44(uVar12,pfVar6[1]),uVar10,2);
    uVar12 = DAT_0003d554;
  }
  uVar13 = CONCAT44((int)((ulonglong)in_d4 >> 0x20),uVar12);
  uVar14 = FloatVectorAdd(uVar11,uVar13,2);
  uVar13 = FloatVectorAdd(uVar10,uVar13,2);
  if ((float)uVar8 < (float)uVar13) {
    if (((float)uVar9 < (float)uVar11 || (float)uVar14 <= (float)uVar9) ||
        (float)uVar8 < (float)uVar10) {
      return 0;
    }
    IVar4 = _objc_msgSend(param_3,PTR_s_bubble_00382b1c);
    popBubble_(param_1,PTR_s_popBubble__00382b78,IVar4);
    puVar2 = PTR_DAT_00320cc0;
    IVar4 = _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_getIntForKey__00382554,
                          *(undefined4 *)PTR_DAT_00320cc0);
    _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_setInt_forKey__00382610,IVar4 + 1,
                  *(undefined4 *)puVar2);
    puVar3 = PTR_CTRRootController_00387f6c;
    puVar2 = PTR__OBJC_CLASS___NSString_00387f00;
    if (IVar4 == 299) {
      IVar4 = CTRResourceMgr::getString_
                        ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
      IVar4 = NSString::stringWithFormat_
                        ((ID)puVar2,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__BubbleMaster_,
                         IVar4);
      pcVar7 = &cf_1058345234;
    }
    else {
      if (IVar4 != 0x31) {
        return 1;
      }
      IVar4 = CTRResourceMgr::getString_
                        ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
      IVar4 = NSString::stringWithFormat_
                        ((ID)puVar2,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__BubblePopper_,
                         IVar4);
      pcVar7 = &cf_681513183;
    }
    CTRRootController::postAchievement_Name_
              ((ID)puVar3,PTR_s_postAchievement_Name__00382670,(ID)pcVar7,IVar4);
    return 1;
  }
  return 0;
}



// ===== -[GameScene canOpenMouth] @ 0x3d561 =====

/* Function Stack Size: 0x8 bytes */

char GameScene::canOpenMouth(ID param_1,SEL param_2)

{
  float fVar1;
  double *pdVar2;
  int iVar3;
  double dVar4;
  
  if ((*(char *)(param_1 + isCandyInLantern) != '\0') ||
     (((*(char *)(param_1 + nightLevel) != '\0' && (*(char *)(param_1 + isLitByLightBulb) == '\0'))
      && (*(int *)(param_1 + activeSuperPower) == 0)))) {
    return '\0';
  }
  iVar3 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
  fVar1 = (float)FUN_0007b54c(*(undefined4 *)(iVar3 + *(int *)PTR_pos_00320bdc),
                              *(undefined4 *)(iVar3 + *(int *)PTR_pos_00320bdc + 4),
                              *(undefined4 *)(*(int *)(param_1 + target) + *(int *)PTR_x_00320964),
                              *(undefined4 *)(*(int *)(param_1 + target) + *(int *)PTR_y_00320968));
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar2 = (double *)&DAT_0003d668;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar2 = (double *)&DAT_0003d670;
    }
    dVar4 = *pdVar2;
  }
  else {
    dVar4 = DAT_0003d660;
  }
  return (double)fVar1 < dVar4;
}



// ===== -[GameScene canCloseMouth] @ 0x3d679 =====

/* Function Stack Size: 0x8 bytes */

char GameScene::canCloseMouth(ID param_1,SEL param_2)

{
  float fVar1;
  double *pdVar2;
  int iVar3;
  double dVar4;
  
  if ((*(char *)(param_1 + isCandyInLantern) != '\0') ||
     (((*(char *)(param_1 + nightLevel) != '\0' && (*(char *)(param_1 + isLitByLightBulb) == '\0'))
      && (*(int *)(param_1 + activeSuperPower) == 0)))) {
    return '\x01';
  }
  iVar3 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
  fVar1 = (float)FUN_0007b54c(*(undefined4 *)(iVar3 + *(int *)PTR_pos_00320bdc),
                              *(undefined4 *)(iVar3 + *(int *)PTR_pos_00320bdc + 4),
                              *(undefined4 *)(*(int *)(param_1 + target) + *(int *)PTR_x_00320964),
                              *(undefined4 *)(*(int *)(param_1 + target) + *(int *)PTR_y_00320968));
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar2 = (double *)&DAT_0003d780;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar2 = (double *)&DAT_0003d788;
    }
    dVar4 = *pdVar2;
  }
  else {
    dVar4 = DAT_0003d778;
  }
  return dVar4 < (double)fVar1;
}



// ===== -[GameScene handleBallCollisionsC1:C2:delta:diameter:] @ 0x3d791 =====

/* Function Stack Size: 0x18 bytes */

void GameScene::handleBallCollisionsC1_C2_delta_diameter_
               (ID param_1,SEL param_2,ID param_3,ID param_4,float param_5,float param_6)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 uVar6;
  float fVar7;
  float *pfVar8;
  undefined4 *puVar9;
  float *pfVar10;
  undefined4 uVar11;
  float fVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  float fVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  float fVar18;
  undefined8 uVar19;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 extraout_s7;
  undefined4 extraout_s9;
  double dVar20;
  undefined8 unaff_d9;
  double dVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  float in_stack_00000004;
  undefined4 local_50 [2];
  undefined4 local_48 [2];
  
  puVar2 = PTR_pos_00320bdc;
  iVar5 = *(int *)PTR_pos_00320bdc;
  uVar11 = *(undefined4 *)(param_3 + iVar5 + 4);
  uVar6 = *(undefined4 *)(iVar5 + param_4 + 4);
  uVar16 = FloatVectorSub(CONCAT44(*(undefined4 *)(param_3 + iVar5),*(undefined4 *)(param_3 + iVar5)
                                  ),
                          CONCAT44(*(undefined4 *)(param_4 + iVar5),*(undefined4 *)(param_4 + iVar5)
                                  ),2,0x20);
  uVar19 = FloatVectorSub(CONCAT44(uVar11,uVar11),CONCAT44(uVar6,uVar6),2,0x20);
  fVar7 = (float)FUN_0007b494((int)uVar16,(int)uVar19);
  puVar4 = PTR_v_00320be4;
  if (fVar7 < in_stack_00000004) {
    uVar6 = FUN_0007b494(*(undefined4 *)(param_3 + *(int *)PTR_v_00320be4),
                         *(undefined4 *)(*(int *)PTR_v_00320be4 + param_3 + 4));
    uVar11 = FUN_0007b494(*(undefined4 *)(param_4 + *(int *)puVar4),
                          *(undefined4 *)(*(int *)puVar4 + param_4 + 4));
    uVar16 = FloatVectorAdd(CONCAT44(uVar6,uVar6),CONCAT44(uVar11,uVar11),2);
    iVar5 = *(int *)puVar2;
    dVar21 = DAT_0003db98 / (double)(float)uVar16;
    uVar16 = FloatVectorSub(CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),in_stack_00000004),
                            CONCAT44(fVar7,fVar7),2,0x20);
    dVar20 = (double)(float)uVar16;
    if (dVar21 + dVar21 <= dVar20) {
      uVar11 = *(undefined4 *)(param_3 + iVar5 + 4);
      uVar6 = *(undefined4 *)(iVar5 + param_4 + 4);
      uVar16 = FloatVectorSub(CONCAT44(*(undefined4 *)(param_4 + iVar5),
                                       *(undefined4 *)(param_4 + iVar5)),
                              CONCAT44(*(undefined4 *)(param_3 + iVar5),
                                       *(undefined4 *)(param_3 + iVar5)),2,0x20);
      uVar19 = FloatVectorSub(CONCAT44(uVar6,uVar6),CONCAT44(uVar11,uVar11),2,0x20);
      puVar9 = (undefined4 *)(param_3 + *(int *)puVar4);
      uVar17 = CONCAT44(extraout_s5,*(undefined4 *)(*(int *)puVar4 + param_4));
      uVar22 = FloatVectorMult(uVar16,uVar17,2,0x20);
      uVar26 = FloatVectorMult(CONCAT44(extraout_s7,*puVar9),uVar19,2,0x20);
      uVar27 = FloatVectorMult(CONCAT44(extraout_s9,puVar9[1]),uVar16,2,0x20);
      uVar25 = FloatVectorMult(CONCAT44(extraout_s7,*puVar9),uVar16,2,0x20);
      uVar23 = FloatVectorMult(uVar17,uVar19,2,0x20);
      uVar24 = FloatVectorMult(CONCAT44(extraout_s9,puVar9[1]),uVar19,2,0x20);
      uVar17 = FloatVectorAdd(uVar26,uVar22,2);
      uVar26 = FloatVectorSub(uVar27,uVar26,2,0x20);
      uVar23 = FloatVectorSub(uVar25,uVar23,2,0x20);
      uVar22 = FloatVectorAdd(uVar25,uVar24,2);
      uVar19 = CONCAT44((int)((ulonglong)uVar19 >> 0x20),(float)uVar19 / in_stack_00000004);
      uVar17 = CONCAT44((int)((ulonglong)uVar17 >> 0x20),(float)uVar17 / in_stack_00000004);
      uVar16 = CONCAT44((int)((ulonglong)uVar16 >> 0x20),(float)uVar16 / in_stack_00000004);
      uVar26 = CONCAT44((int)((ulonglong)uVar26 >> 0x20),(float)uVar26 / in_stack_00000004);
      uVar22 = CONCAT44((int)((ulonglong)uVar22 >> 0x20),(float)uVar22 / in_stack_00000004);
      uVar23 = CONCAT44((int)((ulonglong)uVar23 >> 0x20),(float)uVar23 / in_stack_00000004);
      uVar24 = FloatVectorMult(uVar17,uVar19,2,0x20);
      uVar25 = FloatVectorMult(uVar26,uVar16,2,0x20);
      uVar26 = FloatVectorMult(uVar26,uVar19,2,0x20);
      uVar27 = FloatVectorMult(uVar17,uVar16,2,0x20);
      uVar17 = FloatVectorMult(uVar22,uVar16,2,0x20);
      uVar28 = FloatVectorMult(uVar23,uVar16,2,0x20);
      uVar22 = FloatVectorMult(uVar22,uVar19,2,0x20);
      uVar23 = FloatVectorMult(uVar23,uVar19,2,0x20);
      uVar19 = FloatVectorSub(uVar27,uVar26,2,0x20);
      uVar16 = FloatVectorAdd(uVar25,uVar24,2);
      *puVar9 = (int)uVar19;
      uVar19 = FloatVectorAdd(uVar28,uVar22,2);
      puVar9[1] = (int)uVar16;
      uVar16 = FloatVectorSub(uVar17,uVar23,2,0x20);
      iVar5 = *(int *)puVar4;
      *(undefined4 *)(iVar5 + param_4) = (int)uVar16;
      ((undefined4 *)(iVar5 + param_4))[1] = (int)uVar19;
      pfVar8 = (float *)(param_4 + *(int *)puVar2);
      pfVar10 = (float *)(*(int *)puVar2 + param_3);
      if (*pfVar10 <= *pfVar8) {
        fVar7 = *pfVar10;
        fVar12 = *pfVar8;
        uVar16 = CONCAT44(pfVar10[1],pfVar10[1]);
        uVar19 = CONCAT44(pfVar8[1],pfVar8[1]);
      }
      else {
        fVar7 = *pfVar8;
        fVar12 = *pfVar10;
        uVar16 = CONCAT44(pfVar8[1],pfVar8[1]);
        uVar19 = CONCAT44(pfVar10[1],pfVar10[1]);
      }
      uVar16 = FloatVectorSub(uVar19,uVar16,2,0x20);
      uVar19 = FloatVectorSub(CONCAT44(fVar12,fVar12),CONCAT44(fVar7,fVar7),2,0x20);
      FUN_0007b4d0(local_50,(int)uVar19,(int)uVar16);
      uVar6 = _acosf(local_50[0]);
      fVar7 = (float)_cosf();
      fVar12 = (float)_sinf(uVar6);
      pfVar8 = (float *)(param_3 + *(int *)puVar2);
      pfVar10 = (float *)(*(int *)puVar2 + param_4);
      uVar16 = FloatVectorAbsolute(CONCAT44(fVar7,(float)(dVar20 * 0.5 * (double)fVar12)),4);
      fVar15 = *pfVar10;
      uVar19 = FloatVectorAbsolute(CONCAT44(extraout_s5_01,(float)(dVar20 * 0.5 * (double)fVar7)),4)
      ;
      fVar18 = *pfVar8;
      if (fVar18 <= fVar15) {
        uVar17 = FloatVectorSub(CONCAT44(fVar7,fVar18),uVar19,2,0x20);
        *pfVar8 = (float)uVar17;
        puVar9 = (undefined4 *)(*(int *)puVar2 + param_4);
      }
      else {
        uVar17 = FloatVectorSub(CONCAT44(fVar12,fVar15),uVar19,2,0x20);
        *pfVar10 = (float)uVar17;
        puVar9 = (undefined4 *)(*(int *)puVar2 + param_3);
      }
      uVar19 = FloatVectorAdd(uVar19,CONCAT44((int)((ulonglong)uVar17 >> 0x20),*puVar9),2);
      *puVar9 = (int)uVar19;
      pfVar8 = (float *)(param_4 + *(int *)puVar2 + 4);
      pfVar10 = (float *)(*(int *)puVar2 + 4 + param_3);
      fVar12 = *pfVar8;
      fVar15 = *pfVar10;
      if (fVar15 <= fVar12) {
        uVar19 = FloatVectorSub(CONCAT44(fVar7,fVar15),uVar16,2,0x20);
        *pfVar10 = (float)uVar19;
        iVar5 = *(int *)puVar2 + param_4;
      }
      else {
        uVar19 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar19 >> 0x20),fVar12),uVar16,2,0x20);
        *pfVar8 = (float)uVar19;
        iVar5 = *(int *)puVar2 + param_3;
      }
      uVar16 = FloatVectorAdd(uVar16,CONCAT44((int)((ulonglong)uVar19 >> 0x20),
                                              *(undefined4 *)(iVar5 + 4)),2);
      *(int *)(iVar5 + 4) = (int)uVar16;
      puVar3 = PTR_posDelta_00320be0;
      fVar7 = DAT_0003dcb4;
      iVar5 = *(int *)PTR_posDelta_00320be0;
      fVar12 = *(float *)(*(int *)puVar4 + param_3 + 4) / DAT_0003dcb4;
      *(float *)(iVar5 + param_3) = *(float *)(param_3 + *(int *)puVar4) / DAT_0003dcb4;
      ((float *)(iVar5 + param_3))[1] = fVar12;
      puVar1 = PTR_prevPos_00320b44;
      uVar13 = *(undefined4 *)(param_3 + *(int *)puVar2);
      uVar6 = *(undefined4 *)(param_3 + *(int *)puVar3);
      uVar11 = *(undefined4 *)(param_3 + *(int *)puVar2 + 4);
      uVar14 = *(undefined4 *)(param_3 + *(int *)puVar3 + 4);
      uVar16 = FloatVectorSub(CONCAT44(uVar13,uVar13),CONCAT44(uVar6,uVar6),2,0x20);
      uVar19 = FloatVectorSub(CONCAT44(uVar11,uVar11),CONCAT44(uVar14,uVar14),2,0x20);
      iVar5 = *(int *)PTR_prevPos_00320b44;
      *(undefined4 *)(iVar5 + param_3) = (int)uVar16;
      ((undefined4 *)(iVar5 + param_3))[1] = (int)uVar19;
      fVar12 = *(float *)(*(int *)puVar4 + param_4 + 4);
      iVar5 = *(int *)puVar3;
      *(float *)(iVar5 + param_4) = *(float *)(param_4 + *(int *)puVar4) / fVar7;
      ((float *)(iVar5 + param_4))[1] = fVar12 / fVar7;
      iVar5 = *(int *)puVar1;
      uVar13 = *(undefined4 *)(param_4 + *(int *)puVar2);
      uVar14 = *(undefined4 *)(param_4 + *(int *)puVar3);
      uVar11 = *(undefined4 *)(*(int *)puVar2 + param_4 + 4);
      uVar6 = *(undefined4 *)(*(int *)puVar3 + param_4 + 4);
      uVar16 = FloatVectorSub(CONCAT44(uVar13,uVar13),CONCAT44(uVar14,uVar14),2,0x20);
      uVar19 = FloatVectorSub(CONCAT44(uVar11,uVar11),CONCAT44(uVar6,uVar6),2,0x20);
      *(undefined4 *)(param_4 + iVar5) = (int)uVar16;
      ((undefined4 *)(param_4 + iVar5))[1] = (int)uVar19;
    }
    else {
      pfVar8 = (float *)(param_4 + iVar5);
      pfVar10 = (float *)(iVar5 + param_3);
      if (*pfVar10 <= *pfVar8) {
        fVar7 = *pfVar10;
        fVar12 = *pfVar8;
        uVar16 = CONCAT44(pfVar10[1],pfVar10[1]);
        uVar19 = CONCAT44(pfVar8[1],pfVar8[1]);
      }
      else {
        fVar7 = *pfVar8;
        fVar12 = *pfVar10;
        uVar16 = CONCAT44(pfVar8[1],pfVar8[1]);
        uVar19 = CONCAT44(pfVar10[1],pfVar10[1]);
      }
      uVar16 = FloatVectorSub(uVar19,uVar16,2,0x20);
      uVar19 = FloatVectorSub(CONCAT44(fVar12,fVar12),CONCAT44(fVar7,fVar7),2,0x20);
      FUN_0007b4d0(local_48,(int)uVar19,(int)uVar16);
      uVar6 = _acosf(local_48[0]);
      fVar7 = (float)_cosf();
      fVar12 = (float)_sinf(uVar6);
      pfVar8 = (float *)(param_3 + *(int *)puVar2);
      pfVar10 = (float *)(*(int *)puVar2 + param_4);
      uVar16 = FloatVectorAbsolute(CONCAT44(fVar7,(float)(dVar20 * 0.5 * (double)fVar12)),4);
      fVar15 = *pfVar10;
      uVar19 = FloatVectorAbsolute(CONCAT44(extraout_s5_00,(float)(dVar20 * 0.5 * (double)fVar7)),4)
      ;
      fVar18 = *pfVar8;
      if (fVar18 <= fVar15) {
        uVar17 = FloatVectorSub(CONCAT44(fVar7,fVar18),uVar19,2,0x20);
        *pfVar8 = (float)uVar17;
        puVar9 = (undefined4 *)(*(int *)puVar2 + param_4);
      }
      else {
        uVar17 = FloatVectorSub(CONCAT44(fVar12,fVar15),uVar19,2,0x20);
        *pfVar10 = (float)uVar17;
        puVar9 = (undefined4 *)(*(int *)puVar2 + param_3);
      }
      uVar19 = FloatVectorAdd(uVar19,CONCAT44((int)((ulonglong)uVar17 >> 0x20),*puVar9),2);
      *puVar9 = (int)uVar19;
      pfVar8 = (float *)(param_4 + *(int *)puVar2 + 4);
      pfVar10 = (float *)(*(int *)puVar2 + 4 + param_3);
      fVar12 = *pfVar8;
      fVar15 = *pfVar10;
      if (fVar15 <= fVar12) {
        uVar19 = FloatVectorSub(CONCAT44(fVar7,fVar15),uVar16,2,0x20);
        *pfVar10 = (float)uVar19;
        iVar5 = *(int *)puVar2 + param_4;
      }
      else {
        uVar19 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar19 >> 0x20),fVar12),uVar16,2,0x20);
        *pfVar8 = (float)uVar19;
        iVar5 = *(int *)puVar2 + param_3;
      }
      uVar16 = FloatVectorAdd(uVar16,CONCAT44((int)((ulonglong)uVar19 >> 0x20),
                                              *(undefined4 *)(iVar5 + 4)),2);
      *(int *)(iVar5 + 4) = (int)uVar16;
    }
  }
  return;
}



// ===== -[GameScene drawingHidden:] @ 0x3dcb9 =====

/* Function Stack Size: 0xc bytes */

void GameScene::drawingHidden_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  int iVar10;
  
  puVar1 = PTR_s_retain_00382158;
  iVar9 = 0;
  *(undefined4 *)(param_1 + drawingPoppedUp) = 0;
  _objc_msgSend(param_3,puVar1);
  _objc_msgSend(*(ID *)(param_1 + drawings),PTR_s_removeObject__00382af0,param_3);
  puVar1 = PTR_dg_00320b4c;
  CTRPreferences::setDrawing_Unlocked_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_setDrawing_Unlocked__00382cc0,
             *(int *)(param_3 + *(int *)PTR_dg_00320b4c),1);
  _objc_msgSend(param_3,PTR_s_autorelease_003822c0);
  CTRPreferences::increaseNewDrawingsCounter
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_increaseNewDrawingsCounter_00382cc4);
  puVar2 = PTR_s_getDrawingUnlocked__003828c8;
  iVar10 = 0;
  do {
    iVar4 = CTRPreferences::getDrawingUnlocked_((ID)PTR_CTRPreferences_00387f18,puVar2,iVar10);
    iVar10 = iVar10 + 1;
    if (iVar4 != 0) {
      iVar9 = iVar9 + 1;
    }
  } while (iVar10 != 0x15);
  IVar5 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar3 = PTR__OBJC_CLASS___NSString_00387f00;
  IVar6 = _objc_msgSend(IVar5,PTR_s_getPack_003824ac);
  IVar5 = _objc_msgSend(IVar5,PTR_s_getLevel_003824b0);
  puVar2 = PTR_s_stringWithFormat__003822e8;
  IVar5 = NSString::stringWithFormat_
                    ((ID)puVar3,PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar6,IVar5);
  puVar3 = PTR__OBJC_CLASS___NSDictionary_00387f44;
  IVar6 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar2,&cf__i,
                     *(undefined4 *)(param_3 + *(int *)puVar1));
  IVar7 = NSNumber::numberWithInt_
                    ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,iVar9);
  IVar8 = NSNumber::numberWithBool_
                    ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithBool__003826dc,
                     (int)*(char *)(param_1 + superpowerUsed));
  IVar5 = NSDictionary::dictionaryWithObjectsAndKeys_
                    ((ID)puVar3,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar5,&cf_level,IVar6,
                     &cf_drawing_id,IVar7,&cf_found_total,IVar8,&cf_superpowers_enabled,0);
  CTRRootController::logEvent_withParameters_
            ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,0x32f558,
             IVar5);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CloudSupport_00387fb4,PTR_s_updateInBackground_003826f0);
  return;
}



// ===== -[GameScene clearFingerCuts] @ 0x3df19 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::clearFingerCuts(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID IVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  op_01 = PTR_s_release_00382168;
  op_00 = PTR_s_retain_00382158;
  op = PTR_s_create_00382148;
  iVar4 = 0;
  iVar2 = param_1 + dragging;
  iVar3 = param_1 + fingerCuts;
  do {
    *(undefined1 *)(iVar2 + iVar4) = 0;
    IVar1 = *(ID *)(iVar3 + iVar4 * 4);
    if (IVar1 != 0) {
      _objc_msgSend(IVar1,op_01);
    }
    IVar1 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    *(ID *)(iVar3 + iVar4 * 4) = IVar1;
    _objc_msgSend(IVar1,op_00);
    iVar4 = iVar4 + 1;
  } while (iVar4 != 5);
  return;
}



// ===== -[GameScene touchDownX:Y:Index:] @ 0x3dfa9 =====

/* Function Stack Size: 0x14 bytes */

bool GameScene::touchDownX_Y_Index_(ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  bool bVar8;
  undefined1 auVar9 [16];
  undefined1 auVar10 [20];
  undefined1 auVar11 [20];
  undefined1 auVar12 [20];
  bool bVar13;
  bool bVar14;
  double dVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *puVar26;
  undefined *puVar27;
  undefined *puVar28;
  undefined *op;
  undefined *puVar29;
  undefined *op_00;
  ID IVar30;
  int iVar31;
  uint uVar32;
  ID IVar33;
  ID IVar34;
  int *piVar35;
  undefined8 *puVar36;
  bool bVar37;
  int iVar38;
  int iVar39;
  float fVar40;
  int iVar41;
  ID IVar42;
  float fVar43;
  double *pdVar44;
  undefined **ppuVar45;
  undefined4 *puVar46;
  undefined4 *puVar47;
  undefined4 uVar48;
  undefined4 in_r3;
  int iVar49;
  undefined4 uVar50;
  int iVar51;
  ID IVar52;
  int iVar53;
  int iVar54;
  uint uVar55;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined8 uVar56;
  undefined4 extraout_s1_03;
  undefined8 extraout_d0;
  undefined8 extraout_d0_00;
  undefined8 extraout_d0_01;
  undefined8 extraout_d0_02;
  undefined8 extraout_d0_03;
  undefined8 extraout_d0_04;
  longlong extraout_d0_05;
  uint extraout_s1_04;
  longlong extraout_d0_06;
  longlong extraout_d0_07;
  undefined4 extraout_s1_05;
  undefined8 extraout_d0_08;
  undefined4 extraout_s1_06;
  undefined8 extraout_d0_09;
  undefined8 extraout_d0_10;
  undefined8 extraout_d0_11;
  undefined4 extraout_s1_07;
  undefined8 extraout_d0_12;
  undefined8 extraout_d0_13;
  undefined4 extraout_s1_08;
  longlong extraout_d0_14;
  undefined4 extraout_s1_09;
  undefined4 extraout_s1_10;
  uint extraout_s1_11;
  longlong extraout_d0_15;
  undefined4 extraout_s1_12;
  undefined4 extraout_s1_13;
  longlong lVar57;
  longlong extraout_d0_16;
  longlong extraout_d0_17;
  longlong extraout_d0_18;
  longlong extraout_d0_19;
  uint extraout_s1_14;
  longlong extraout_d0_20;
  longlong extraout_d0_21;
  longlong extraout_d0_22;
  undefined8 extraout_d0_23;
  undefined4 uVar58;
  undefined4 extraout_s1_15;
  undefined8 extraout_d0_24;
  undefined8 extraout_d0_25;
  float fVar59;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined8 uVar60;
  undefined4 extraout_s3_03;
  longlong extraout_d1;
  uint extraout_s3_04;
  longlong extraout_d1_00;
  longlong extraout_d1_01;
  undefined4 extraout_s3_05;
  undefined8 extraout_d1_02;
  undefined4 extraout_s3_06;
  undefined8 extraout_d1_03;
  undefined8 extraout_d1_04;
  undefined8 extraout_d1_05;
  undefined4 extraout_s3_07;
  undefined8 extraout_d1_06;
  undefined8 extraout_d1_07;
  undefined4 extraout_s3_08;
  longlong extraout_d1_08;
  undefined4 extraout_s3_09;
  undefined4 extraout_s3_10;
  uint extraout_s3_11;
  longlong extraout_d1_09;
  undefined4 extraout_s3_12;
  undefined4 extraout_s3_13;
  undefined4 extraout_s3_14;
  longlong lVar61;
  longlong extraout_d1_10;
  longlong extraout_d1_11;
  longlong extraout_d1_12;
  longlong extraout_d1_13;
  uint extraout_s3_15;
  longlong extraout_d1_14;
  longlong extraout_d1_15;
  longlong extraout_d1_16;
  undefined8 extraout_d1_17;
  undefined4 uVar62;
  undefined4 extraout_s3_16;
  undefined8 extraout_d1_18;
  undefined8 extraout_d1_19;
  float fVar63;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 extraout_s5_02;
  undefined4 extraout_s5_03;
  longlong extraout_d2;
  uint extraout_s5_04;
  longlong lVar64;
  longlong extraout_d2_00;
  longlong extraout_d2_01;
  longlong extraout_d2_02;
  undefined4 extraout_s7;
  undefined4 extraout_s7_00;
  undefined4 extraout_s7_01;
  undefined4 extraout_s7_02;
  undefined4 uVar66;
  longlong extraout_d3;
  uint extraout_s7_03;
  longlong lVar65;
  longlong extraout_d3_00;
  longlong extraout_d3_01;
  longlong extraout_d3_02;
  undefined4 extraout_s9;
  undefined4 extraout_s9_00;
  undefined4 extraout_s9_01;
  undefined4 extraout_s9_02;
  undefined4 uVar67;
  undefined8 extraout_d4;
  undefined8 extraout_d4_00;
  undefined8 extraout_d4_01;
  undefined8 extraout_d4_02;
  undefined8 extraout_d4_03;
  undefined8 uVar68;
  undefined8 uVar69;
  undefined8 uVar70;
  double unaff_d11;
  double dVar71;
  int *piVar72;
  undefined8 unaff_d15;
  undefined8 uVar73;
  double dVar74;
  int in_stack_00000000;
  undefined4 uVar75;
  undefined4 *local_49c;
  uint local_480;
  uint local_430;
  ID local_42c;
  undefined4 local_428;
  int iStack_424;
  int *local_420;
  undefined4 uStack_41c;
  undefined4 local_418;
  int iStack_414;
  int *piStack_410;
  undefined4 uStack_40c;
  undefined4 local_408;
  int iStack_404;
  int *local_400;
  undefined4 uStack_3fc;
  undefined4 local_3f8;
  int iStack_3f4;
  int *piStack_3f0;
  undefined4 uStack_3ec;
  undefined4 local_3e8;
  int iStack_3e4;
  int *local_3e0;
  undefined4 uStack_3dc;
  undefined4 local_3d8;
  int iStack_3d4;
  int *piStack_3d0;
  undefined4 uStack_3cc;
  undefined4 local_3c8;
  int iStack_3c4;
  int *local_3c0;
  undefined4 uStack_3bc;
  undefined4 local_3b8;
  int iStack_3b4;
  int *piStack_3b0;
  undefined4 uStack_3ac;
  undefined4 local_3a8;
  int iStack_3a4;
  int *local_3a0;
  undefined4 uStack_39c;
  undefined4 local_398;
  int iStack_394;
  int *piStack_390;
  undefined4 uStack_38c;
  undefined4 local_388;
  int iStack_384;
  int *local_380;
  undefined4 uStack_37c;
  undefined4 local_378;
  int iStack_374;
  int *piStack_370;
  undefined4 uStack_36c;
  undefined4 local_368;
  int iStack_364;
  int *local_360;
  undefined4 uStack_35c;
  undefined4 local_358;
  int iStack_354;
  int *piStack_350;
  undefined4 uStack_34c;
  undefined4 local_348;
  int iStack_344;
  int *local_340;
  undefined4 uStack_33c;
  undefined4 local_338;
  int iStack_334;
  int *piStack_330;
  undefined4 uStack_32c;
  undefined4 local_328;
  int iStack_324;
  int *local_320;
  undefined4 uStack_31c;
  undefined4 local_318;
  int iStack_314;
  int *piStack_310;
  undefined4 uStack_30c;
  undefined4 local_308;
  int iStack_304;
  int *local_300;
  undefined4 uStack_2fc;
  undefined4 local_2f8;
  int iStack_2f4;
  int *piStack_2f0;
  undefined4 uStack_2ec;
  ID local_2e8;
  undefined1 auStack_2e4 [64];
  undefined1 auStack_2a4 [64];
  undefined1 auStack_264 [64];
  undefined1 auStack_224 [64];
  undefined1 auStack_1e4 [64];
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [64];
  int local_64;
  
  iVar39 = drawingPoppedUp;
  iVar49 = hintFinger1;
  iVar31 = pauseReplay;
  fVar40 = (float)((ulonglong)unaff_d15 >> 0x20);
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(char *)(param_1 + pauseReplay) == '\0') {
    uVar69 = CONCAT44(in_r3,in_r3);
    uVar70 = CONCAT44(param_5,param_5);
    if ((*(ID *)(param_1 + drawingPoppedUp) == 0) ||
       (IVar30 = _objc_msgSend(*(ID *)(param_1 + drawingPoppedUp),PTR_s_onTouchDownX_Y__00382440,
                               param_5,in_r3), IVar30 == 0)) {
      iVar49 = prevStartPos;
      iVar31 = startPos;
      if (*(char *)(param_1 + ignoreTouches) == '\0') {
        if (in_stack_00000000 < 5) {
          local_2e8 = NSSortDescriptor::sortDescriptorWithKey_ascending_
                                ((ID)PTR__OBJC_CLASS___NSSortDescriptor_00388090,
                                 PTR_s_sortDescriptorWithKey_ascending__00382c78,&cf_activeSetTime,0
                                );
          IVar30 = NSArray::arrayWithObjects_count_
                             ((ID)PTR__OBJC_CLASS___NSArray_00387fd8,
                              PTR_s_arrayWithObjects_count__003828fc,&local_2e8,1);
          IVar33 = NSMutableArray::new((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,
                                       PTR_s_new_00382974);
          puVar18 = PTR_s_autorelease_003822c0;
          IVar33 = NSMutableArray::autorelease(IVar33,PTR_s_autorelease_003822c0);
          op = PTR_s_countByEnumeratingWithState_obje_0038216c;
          uVar58 = 0;
          iVar31 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
          piVar72 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
          uVar62 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
          local_2f8 = 0;
          local_308 = 0;
          IVar52 = *(ID *)(param_1 + transporters);
          iStack_304 = iVar31;
          local_300 = piVar72;
          uStack_2fc = uVar62;
          iStack_2f4 = iVar31;
          piStack_2f0 = piVar72;
          uStack_2ec = uVar62;
          IVar34 = _objc_msgSend(IVar52,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_308,
                                 auStack_a4,0x10);
          puVar16 = PTR_s_addObject__00382160;
          if (IVar34 != 0) {
            iVar49 = *local_300;
            do {
              uVar32 = 0;
              do {
                if (*local_300 != iVar49) {
                  _objc_enumerationMutation(IVar52);
                }
                NSMutableArray::addObject_(IVar33,puVar16,*(undefined4 *)(iStack_304 + uVar32 * 4));
                uVar32 = uVar32 + 1;
              } while (uVar32 < IVar34);
              IVar34 = _objc_msgSend(IVar52,op,&local_308,auStack_a4,0x10);
            } while (IVar34 != 0);
          }
          NSMutableArray::sortUsingDescriptors_(IVar33,PTR_s_sortUsingDescriptors__00382c7c,IVar30);
          iVar49 = 0x10;
          local_328 = uVar58;
          iStack_324 = iVar31;
          local_320 = piVar72;
          uStack_31c = uVar62;
          local_318 = uVar58;
          iStack_314 = iVar31;
          piStack_310 = piVar72;
          uStack_30c = uVar62;
          IVar30 = NSMutableArray::countByEnumeratingWithState_objects_count_
                             (IVar33,op,&local_328,auStack_e4,0x10);
          puVar19 = PTR_s_isManual_00382ab0;
          puVar16 = PTR_s_touchDownX_Y_Index__003827f0;
          uVar75 = extraout_s1;
          uVar48 = extraout_s5;
          uVar50 = extraout_s3;
          uVar66 = extraout_s7;
          uVar67 = extraout_s9;
          if (IVar30 != 0) {
            iVar54 = *local_320;
            do {
              uVar32 = 0;
              do {
                if (*local_320 != iVar54) {
                  _objc_enumerationMutation(IVar33);
                }
                IVar52 = *(ID *)(iStack_324 + uVar32 * 4);
                IVar34 = _objc_msgSend(IVar52,puVar19);
                if (IVar34 == 1) {
                  iVar49 = in_stack_00000000;
                  IVar34 = _objc_msgSend(IVar52,puVar16,param_5,in_r3,in_stack_00000000);
                  if (IVar34 != 0) {
                    bVar8 = true;
                    uVar75 = extraout_s1_00;
                    uVar48 = extraout_s5_00;
                    uVar50 = extraout_s3_00;
                    uVar66 = extraout_s7_00;
                    uVar67 = extraout_s9_00;
                    goto LAB_0003e35c;
                  }
                }
                uVar32 = uVar32 + 1;
              } while (uVar32 < IVar30);
              iVar49 = 0x10;
              IVar30 = NSMutableArray::countByEnumeratingWithState_objects_count_
                                 (IVar33,op,&local_328,auStack_e4,0x10);
              uVar75 = extraout_s1_01;
              uVar48 = extraout_s5_01;
              uVar50 = extraout_s3_01;
              uVar66 = extraout_s7_01;
              uVar67 = extraout_s9_01;
            } while (IVar30 != 0);
          }
          bVar8 = false;
LAB_0003e35c:
          IVar30 = *(ID *)(param_1 + gravityButton);
          if (IVar30 != 0) {
            IVar33 = _objc_msgSend(IVar30,PTR_s_on_00382750);
            IVar30 = _objc_msgSend(IVar30,PTR_s_getChild__003822bc,IVar33);
            puVar46 = (undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera));
            uVar56 = FloatVectorAdd(CONCAT44(extraout_s1_02,*puVar46),uVar70,2);
            uVar60 = FloatVectorAdd(CONCAT44(extraout_s3_02,puVar46[1]),uVar69,2);
            iVar49 = 1;
            IVar30 = _objc_msgSend(IVar30,PTR_s_isInTouchZoneX_Y_forTouchDown__00382ccc,(int)uVar56,
                                   (int)uVar60,1);
            uVar75 = extraout_s1_03;
            uVar48 = extraout_s5_02;
            uVar50 = extraout_s3_03;
            uVar66 = extraout_s7_02;
            uVar67 = extraout_s9_02;
            if (IVar30 == 1) {
              piVar35 = &gravityTouchDown;
              IVar30 = param_1;
LAB_0003e3ee:
              *(int *)(IVar30 + *piVar35) = in_stack_00000000;
              goto LAB_0003e160;
            }
          }
          iVar38 = candy;
          iVar53 = boxGaps;
          iVar54 = camera;
          puVar21 = PTR_s_isHoldingCandy_00382b00;
          puVar17 = PTR_weight_00320be8;
          puVar28 = PTR_pos_00320bdc;
          puVar20 = PTR_pos_00320b30;
          puVar19 = PTR_matPoint_00320ad8;
          puVar16 = PTR_DAT_00320914;
          dVar15 = DAT_0003e590;
          IVar30 = *(ID *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
          dVar71 = 30.0;
          if (*PTR_DAT_00320914 != '\0') {
            dVar71 = DAT_0003e590;
          }
          puVar46 = &DAT_0003e598;
          puVar47 = (undefined4 *)(*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30);
          fVar59 = (float)((double)*(float *)(*(int *)PTR_pos_00320bdc + IVar30) - dVar71);
          uVar56 = FloatVectorAdd(CONCAT44(uVar48,*puVar47),uVar70,2);
          if (*PTR_DAT_00320914 != '\0') {
            puVar46 = &DAT_0003e59c;
          }
          uVar60 = FloatVectorAdd(CONCAT44(uVar66,puVar47[1]),uVar69,2);
          fVar43 = (float)uVar56;
          bVar1 = fVar59 <= fVar43;
          uVar56 = FloatVectorAdd(CONCAT44(uVar67,*puVar46),CONCAT44(uVar50,fVar59),2);
          fVar59 = (float)((double)((float *)(*(int *)PTR_pos_00320bdc + IVar30))[1] - dVar71);
          fVar63 = (float)uVar56;
          uVar56 = FloatVectorAdd(CONCAT44(uVar67,*puVar46),CONCAT44(uVar75,fVar59),2);
          uVar32 = (uint)bVar1;
          uVar55 = (uint)(fVar43 < fVar63);
          if ((((float)uVar56 <= (float)uVar60) ||
              (uVar32 = (uint)(bVar1 && fVar43 < fVar63),
              (float)uVar60 < fVar59 || (!bVar1 || fVar63 <= fVar43))) ||
             (*(float *)(*(int *)PTR_weight_00320be8 + IVar30) <= 1.0)) {
            local_49c = &DAT_0003e59c;
            IVar30 = _objc_msgSend(*(ID *)(param_1 + boxGaps),PTR_s_isHoldingCandy_00382b00,uVar32,
                                   uVar55,iVar49);
            uVar56 = extraout_d0;
            if (IVar30 == 1) {
              IVar30 = _objc_msgSend(*(ID *)(param_1 + iVar53),PTR_s_onTouchDownX_Y__00382440,
                                     param_5,in_r3,iVar49);
              uVar56 = extraout_d0_00;
              if (IVar30 != 0) goto LAB_0003e160;
            }
            if (*(int *)(param_1 + candyBubble) != 0) {
              IVar30 = _objc_msgSend(*(ID *)(param_1 + iVar53),puVar21);
              uVar56 = extraout_d0_01;
              if (IVar30 == 0) {
                bVar37 = handleBubbleTouch_X_Y_
                                   (param_1,PTR_s_handleBubbleTouch_X_Y__00382cd0,
                                    *(ID *)(param_1 + iVar38),(float)extraout_d0_01,
                                    (float)((ulonglong)extraout_d0_01 >> 0x20));
                uVar56 = extraout_d0_02;
                if (bVar37 != 0) goto LAB_0003e160;
              }
            }
            if (*(int *)(param_1 + twoParts) != 2) {
              if (*(int *)(param_1 + candyBubbleL) != 0) {
                bVar37 = handleBubbleTouch_X_Y_
                                   (param_1,PTR_s_handleBubbleTouch_X_Y__00382cd0,
                                    *(ID *)(param_1 + candyL),(float)uVar56,
                                    (float)((ulonglong)uVar56 >> 0x20));
                uVar56 = extraout_d0_03;
                if (bVar37 != 0) goto LAB_0003e160;
              }
              if ((*(int *)(param_1 + candyBubbleR) != 0) &&
                 (bVar37 = handleBubbleTouch_X_Y_
                                     (param_1,PTR_s_handleBubbleTouch_X_Y__00382cd0,
                                      *(ID *)(param_1 + candyR),(float)uVar56,
                                      (float)((ulonglong)uVar56 >> 0x20)), bVar37 != 0))
              goto LAB_0003e160;
            }
            IVar30 = *(ID *)(param_1 + lightBulbs);
            local_348 = uVar58;
            iStack_344 = iVar31;
            local_340 = piVar72;
            uStack_33c = uVar62;
            local_338 = uVar58;
            iStack_334 = iVar31;
            piStack_330 = piVar72;
            uStack_32c = uVar62;
            IVar33 = _objc_msgSend(IVar30,op,&local_348,auStack_124,0x10);
            puVar17 = PTR_s_handleBubbleTouch_X_Y__00382cd0;
            puVar19 = PTR_s_bubble_00382b1c;
            if (IVar33 != 0) {
              iVar49 = *local_340;
              do {
                uVar32 = 0;
                do {
                  if (*local_340 != iVar49) {
                    _objc_enumerationMutation(IVar30);
                  }
                  IVar52 = *(ID *)(iStack_344 + uVar32 * 4);
                  IVar34 = _objc_msgSend(IVar52,puVar19);
                  if ((IVar34 != 0) &&
                     (bVar37 = handleBubbleTouch_X_Y_
                                         (param_1,puVar17,IVar52,(float)extraout_d0_04,
                                          (float)((ulonglong)extraout_d0_04 >> 0x20)), bVar37 != 0))
                  goto LAB_0003e160;
                  uVar32 = uVar32 + 1;
                } while (uVar32 < IVar33);
                IVar33 = _objc_msgSend(IVar30,op,&local_348,auStack_124,0x10);
              } while (IVar33 != 0);
            }
            IVar33 = *(ID *)(param_1 + spikes);
            uVar75 = 0x10;
            local_368 = uVar58;
            iStack_364 = iVar31;
            local_360 = piVar72;
            uStack_35c = uVar62;
            local_358 = uVar58;
            iStack_354 = iVar31;
            piStack_350 = piVar72;
            uStack_34c = uVar62;
            IVar34 = _objc_msgSend(IVar33,op,&local_368,auStack_164,0x10);
            puVar17 = PTR_s_onTouchDownX_Y__00382440;
            piVar35 = (int *)PTR_touchIndex_00320c90;
            puVar19 = PTR_rotateButton_00320c80;
            if (IVar34 != 0) {
              iVar49 = *local_360;
              lVar57 = extraout_d0_05;
              lVar61 = extraout_d1;
              do {
                uVar32 = 0;
                do {
                  if (*local_360 != iVar49) {
                    _objc_enumerationMutation(IVar33);
                    lVar61 = (ulonglong)extraout_s3_04 << 0x20;
                    lVar57 = (ulonglong)extraout_s1_04 << 0x20;
                  }
                  IVar30 = *(ID *)(iStack_364 + uVar32 * 4);
                  if ((*(ID *)(IVar30 + *(int *)puVar19) != 0) &&
                     (*(int *)(IVar30 + *piVar35) == -1)) {
                    puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                    uVar56 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar57 >> 0x20),*puVar46),
                                            uVar70,2);
                    uVar60 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar61 >> 0x20),puVar46[1]),
                                            uVar69,2);
                    IVar52 = _objc_msgSend(*(ID *)(IVar30 + *(int *)puVar19),puVar17,(int)uVar56,
                                           (int)uVar60,uVar75);
                    lVar57 = extraout_d0_06;
                    lVar61 = extraout_d1_00;
                    if (IVar52 == 1) goto LAB_0003e3ee;
                  }
                  uVar32 = uVar32 + 1;
                } while (uVar32 < IVar34);
                uVar75 = 0x10;
                IVar34 = _objc_msgSend(IVar33,op,&local_368,auStack_164,0x10);
                lVar57 = extraout_d0_07;
                lVar61 = extraout_d1_01;
              } while (IVar34 != 0);
            }
            iVar49 = pumps;
            puVar19 = PTR_s_count_00382254;
            IVar30 = _objc_msgSend(*(ID *)(param_1 + pumps),PTR_s_count_00382254);
            puVar17 = PTR_s_objectAtIndex__00382410;
            if (0 < (int)IVar30) {
              iVar53 = 0;
              do {
                IVar33 = _objc_msgSend(*(ID *)(param_1 + iVar49),puVar17,iVar53);
                puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                uVar56 = FloatVectorAdd(CONCAT44(extraout_s1_05,*puVar46),uVar70,2);
                uVar60 = FloatVectorAdd(CONCAT44(extraout_s3_05,puVar46[1]),uVar69,2);
                iVar38 = FUN_000f580c((int)uVar56,(int)uVar60,IVar33);
                puVar21 = PTR_pumpTouch_00320c04;
                if (iVar38 == 1) {
                  *(undefined4 *)(IVar33 + *(int *)PTR_pumpTouchTimer_00320c08) = 0x3d4ccccd;
                  *(int *)(IVar33 + *(int *)puVar21) = in_stack_00000000;
LAB_0003eed0:
                  iVar31 = startPos + param_1;
                  *(int *)(iVar31 + in_stack_00000000 * 8) = param_5;
                  *(undefined4 *)(iVar31 + in_stack_00000000 * 8 + 4) = in_r3;
                  goto LAB_0003e160;
                }
                iVar53 = iVar53 + 1;
              } while (iVar53 < (int)IVar30);
            }
            IVar30 = *(ID *)(param_1 + tubes);
            uVar75 = 0x10;
            local_388 = uVar58;
            iStack_384 = iVar31;
            local_380 = piVar72;
            uStack_37c = uVar62;
            local_378 = uVar58;
            iStack_374 = iVar31;
            piStack_370 = piVar72;
            uStack_36c = uVar62;
            IVar33 = _objc_msgSend(IVar30,op,&local_388,auStack_1a4,0x10);
            puVar17 = PTR_s_isTouchInside__00382cd4;
            if (IVar33 != 0) {
              iVar49 = *local_380;
              uVar56 = extraout_d0_08;
              uVar60 = extraout_d1_02;
              do {
                uVar32 = 0;
                do {
                  uVar50 = (undefined4)((ulonglong)uVar60 >> 0x20);
                  uVar48 = (undefined4)((ulonglong)uVar56 >> 0x20);
                  if (*local_380 != iVar49) {
                    _objc_enumerationMutation(IVar30);
                    uVar48 = extraout_s1_06;
                    uVar50 = extraout_s3_06;
                  }
                  puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                  uVar56 = FloatVectorAdd(CONCAT44(uVar48,*puVar46),uVar70,2);
                  uVar60 = FloatVectorAdd(CONCAT44(uVar50,puVar46[1]),uVar69,2);
                  IVar52 = *(ID *)(iStack_384 + uVar32 * 4);
                  IVar34 = _objc_msgSend(IVar52,puVar17,(int)uVar56,(int)uVar60,uVar75);
                  puVar21 = PTR_touch_00320ca4;
                  if (IVar34 == 1) {
                    *(undefined4 *)(IVar52 + *(int *)PTR_touchTimer_00320ca8) = 0x3e19999a;
                    *(int *)(IVar52 + *(int *)puVar21) = in_stack_00000000;
                    goto LAB_0003eed0;
                  }
                  uVar32 = uVar32 + 1;
                  uVar56 = extraout_d0_09;
                  uVar60 = extraout_d1_03;
                } while (uVar32 < IVar33);
                uVar75 = 0x10;
                IVar33 = _objc_msgSend(IVar30,op,&local_388,auStack_1a4,0x10);
                uVar56 = extraout_d0_10;
                uVar60 = extraout_d1_04;
              } while (IVar33 != 0);
            }
            local_3a8 = uVar58;
            iStack_3a4 = iVar31;
            local_3a0 = piVar72;
            uStack_39c = uVar62;
            local_398 = uVar58;
            iStack_394 = iVar31;
            piStack_390 = piVar72;
            uStack_38c = uVar62;
            IVar30 = Lantern::getAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_getAllLanterns_00382b6c)
            ;
            uVar75 = 0x10;
            IVar33 = _objc_msgSend(IVar30,op,&local_3a8,auStack_1e4,0x10);
            puVar17 = PTR_s_onTouchDownX_Y__00382440;
            if (IVar33 != 0) {
              iVar49 = *local_3a0;
              uVar56 = extraout_d0_11;
              uVar60 = extraout_d1_05;
              do {
                uVar32 = 0;
                do {
                  uVar50 = (undefined4)((ulonglong)uVar60 >> 0x20);
                  uVar48 = (undefined4)((ulonglong)uVar56 >> 0x20);
                  if (*local_3a0 != iVar49) {
                    _objc_enumerationMutation(IVar30);
                    uVar48 = extraout_s1_07;
                    uVar50 = extraout_s3_07;
                  }
                  puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                  uVar56 = FloatVectorAdd(CONCAT44(uVar48,*puVar46),uVar70,2);
                  uVar60 = FloatVectorAdd(CONCAT44(uVar50,puVar46[1]),uVar69,2);
                  IVar34 = _objc_msgSend(*(ID *)(iStack_3a4 + uVar32 * 4),puVar17,(int)uVar56,
                                         (int)uVar60,uVar75);
                  if (IVar34 == 1) {
                    _objc_msgSend(*(ID *)(param_1 + dd),
                                  PTR_s_callObject_Selector_Param_afterD_00382a78,param_1,
                                  PTR_s_revealCandyFromLantern_00382cd8,0,0x3dcccccd);
                    goto LAB_0003e160;
                  }
                  uVar32 = uVar32 + 1;
                  uVar56 = extraout_d0_12;
                  uVar60 = extraout_d1_06;
                } while (uVar32 < IVar33);
                uVar75 = 0x10;
                IVar33 = _objc_msgSend(IVar30,op,&local_3a8,auStack_1e4,0x10);
                uVar56 = extraout_d0_13;
                uVar60 = extraout_d1_07;
              } while (IVar33 != 0);
            }
            iVar49 = drawings;
            if (!bVar8) {
              if (*(int *)(param_1 + iVar39) == 0) {
                IVar30 = _objc_msgSend(*(ID *)(param_1 + drawings),puVar19);
                puVar17 = PTR_s_objectAtIndex__00382410;
                if (0 < (int)IVar30) {
                  iVar53 = 0;
                  do {
                    IVar33 = _objc_msgSend(*(ID *)(param_1 + iVar49),puVar17,iVar53);
                    puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                    uVar56 = FloatVectorAdd(CONCAT44(extraout_s1_08,*puVar46),uVar70,2);
                    uVar60 = FloatVectorAdd(CONCAT44(extraout_s3_08,puVar46[1]),uVar69,2);
                    iVar38 = FUN_000f580c((int)uVar56,(int)uVar60,IVar33);
                    if (iVar38 == 1) {
                      *(ID *)(param_1 + iVar39) = IVar33;
                      _objc_msgSend(IVar33,PTR_s_showDrawing_00382cdc);
                      *(undefined1 *)(param_1 + dragging + in_stack_00000000) = 0;
                      goto LAB_0003e160;
                    }
                    iVar53 = iVar53 + 1;
                  } while (iVar53 < (int)IVar30);
                }
              }
              iVar49 = rotatedCircles;
              IVar30 = *(ID *)(param_1 + rotatedCircles);
              local_3c8 = uVar58;
              iStack_3c4 = iVar31;
              local_3c0 = piVar72;
              uStack_3bc = uVar62;
              local_3b8 = uVar58;
              iStack_3b4 = iVar31;
              piStack_3b0 = piVar72;
              uStack_3ac = uVar62;
              local_480 = _objc_msgSend(IVar30,op,&local_3c8,auStack_224,0x10);
              op_00 = PTR_s_setIsRightControllerActive__00382ce8;
              puVar29 = PTR_s_setIsLeftControllerActive__00382ce4;
              puVar27 = PTR_s_hasOneHandle_00382ce0;
              puVar26 = PTR_s_getObjectIndex__00382abc;
              puVar25 = PTR_sizeInPixels_00320c3c;
              puVar24 = PTR_operating_00320c30;
              puVar23 = PTR_lastTouch_00320c2c;
              puVar22 = PTR_handle2_00320c28;
              puVar21 = PTR_handle1_00320c24;
              puVar17 = PTR_DAT_00320944;
              dVar71 = DAT_0003ee88;
              bVar4 = 0;
              if (local_480 == 0) {
                bVar8 = false;
                local_42c = 0;
                bVar1 = false;
                dVar71 = unaff_d11;
              }
              else {
                iVar39 = *local_3c0;
                iVar53 = *(int *)PTR_y_00320968;
                iVar38 = *(int *)PTR_x_00320964;
                bVar8 = false;
                local_42c = 0;
                bVar1 = false;
                lVar57 = extraout_d0_14;
                lVar61 = extraout_d1_08;
                do {
                  uVar32 = 0;
                  do {
                    uVar48 = (undefined4)((ulonglong)lVar61 >> 0x20);
                    uVar75 = (undefined4)((ulonglong)lVar57 >> 0x20);
                    if (*local_3c0 != iVar39) {
                      _objc_enumerationMutation(IVar30);
                      uVar75 = extraout_s1_09;
                      uVar48 = extraout_s3_09;
                    }
                    IVar33 = *(ID *)(iStack_3c4 + uVar32 * 4);
                    puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                    uVar56 = FloatVectorAdd(CONCAT44(uVar75,*puVar46),uVar70,2);
                    uVar60 = FloatVectorAdd(CONCAT44(uVar48,puVar46[1]),uVar69,2);
                    fVar59 = (float)FUN_0007b54c((int)uVar56,(int)uVar60,
                                                 *(undefined4 *)(IVar33 + *(int *)puVar21),
                                                 *(undefined4 *)(IVar33 + *(int *)puVar21 + 4));
                    puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                    uVar56 = FloatVectorAdd(CONCAT44(extraout_s1_10,*puVar46),uVar70,2);
                    uVar60 = FloatVectorAdd(CONCAT44(extraout_s3_10,puVar46[1]),uVar69,2);
                    fVar40 = (float)FUN_0007b54c((int)uVar56,(int)uVar60,
                                                 *(undefined4 *)(IVar33 + *(int *)puVar22),
                                                 *(undefined4 *)(*(int *)puVar22 + IVar33 + 4));
                    lVar61 = (ulonglong)extraout_s3_11 << 0x20;
                    lVar57 = (ulonglong)extraout_s1_11 << 0x20;
                    bVar2 = *puVar17;
                    bVar3 = *puVar16;
                    dVar74 = dVar71;
                    if (((bVar2 & bVar3) == 0) && (dVar74 = 30.0, bVar2 != 0 || bVar3 != 0)) {
                      dVar74 = dVar15;
                    }
                    if (dVar74 <= (double)fVar59) {
LAB_0003ec68:
                      dVar74 = dVar71;
                      if (((bVar2 & bVar3) == 0) && (dVar74 = 30.0, bVar3 != 0 || bVar2 != 0)) {
                        dVar74 = dVar15;
                      }
                      if ((double)fVar40 < dVar74) goto LAB_0003ec8c;
                    }
                    else {
                      IVar34 = _objc_msgSend(IVar33,puVar27);
                      if ((IVar34 & 0xff) != 0) {
                        bVar2 = *puVar17;
                        bVar3 = *puVar16;
                        lVar57 = extraout_d0_15;
                        lVar61 = extraout_d1_09;
                        goto LAB_0003ec68;
                      }
LAB_0003ec8c:
                      IVar34 = *(ID *)(param_1 + iVar49);
                      local_3e8 = uVar58;
                      iStack_3e4 = iVar31;
                      local_3e0 = piVar72;
                      uStack_3dc = uVar62;
                      local_3d8 = uVar58;
                      iStack_3d4 = iVar31;
                      piStack_3d0 = piVar72;
                      uStack_3cc = uVar62;
                      local_42c = _objc_msgSend(IVar34,op,&local_3e8,auStack_264,0x10);
                      uVar75 = extraout_s1_12;
                      uVar48 = extraout_s3_12;
                      if (local_42c != 0) {
                        iVar41 = *local_3e0;
                        do {
                          uVar55 = 0;
                          do {
                            if (*local_3e0 != iVar41) {
                              _objc_enumerationMutation(IVar34);
                            }
                            iVar51 = *(int *)(iStack_3e4 + uVar55 * 4);
                            IVar52 = _objc_msgSend(*(ID *)(param_1 + iVar49),puVar26,iVar51);
                            IVar42 = _objc_msgSend(*(ID *)(param_1 + iVar49),puVar26,IVar33);
                            if ((int)IVar42 < (int)IVar52) {
                              fVar43 = (float)FUN_0007b54c(*(undefined4 *)(iVar51 + iVar38),
                                                           *(undefined4 *)(iVar51 + iVar53),
                                                           *(undefined4 *)(iVar38 + IVar33),
                                                           *(undefined4 *)(iVar53 + IVar33));
                              uVar56 = CONCAT44(extraout_s3_13,
                                                *(undefined4 *)(iVar51 + *(int *)puVar25));
                              uVar60 = FloatVectorAdd(CONCAT44(fVar43,fVar43),uVar56,2);
                              fVar63 = *(float *)(IVar33 + *(int *)puVar25);
                              uVar56 = FloatVectorAdd(uVar56,CONCAT44(extraout_s5_03,fVar63),2);
                              bVar8 = (bool)(bVar8 | (float)uVar60 <= fVar63);
                              if (fVar43 <= (float)uVar56) {
                                bVar4 = 1;
                              }
                            }
                            uVar55 = uVar55 + 1;
                          } while (uVar55 < local_42c);
                          local_42c = _objc_msgSend(IVar34,op,&local_3e8,auStack_264,0x10);
                          uVar75 = extraout_s1_13;
                          uVar48 = extraout_s3_14;
                        } while (local_42c != 0);
                      }
                      iVar41 = *(int *)puVar23;
                      puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                      lVar57 = FloatVectorAdd(CONCAT44(uVar75,*puVar46),uVar70,2);
                      lVar61 = FloatVectorAdd(CONCAT44(uVar48,puVar46[1]),uVar69,2);
                      *(undefined4 *)(IVar33 + iVar41) = (int)lVar57;
                      ((undefined4 *)(IVar33 + iVar41))[1] = (int)lVar61;
                      *(int *)(IVar33 + *(int *)puVar24) = in_stack_00000000;
                      bVar2 = *puVar16;
                      bVar3 = *puVar17;
                      dVar74 = dVar71;
                      if (((bVar3 & bVar2) == 0) && (dVar74 = 30.0, bVar3 != 0 || bVar2 != 0)) {
                        dVar74 = dVar15;
                      }
                      if ((double)fVar59 < dVar74) {
                        _objc_msgSend(IVar33,puVar29,(int)lVar57,1);
                        bVar2 = *puVar16;
                        bVar3 = *puVar17;
                        lVar57 = extraout_d0_16;
                        lVar61 = extraout_d1_10;
                      }
                      dVar74 = dVar71;
                      if (((bVar3 & bVar2) == 0) && (dVar74 = 30.0, bVar3 != 0 || bVar2 != 0)) {
                        dVar74 = dVar15;
                      }
                      if ((double)fVar40 < dVar74) {
                        _objc_msgSend(IVar33,op_00,1);
                        lVar57 = extraout_d0_17;
                        lVar61 = extraout_d1_11;
                      }
                      bVar1 = true;
                      local_42c = IVar33;
                    }
                    uVar32 = uVar32 + 1;
                  } while (uVar32 < local_480);
                  local_480 = _objc_msgSend(IVar30,op,&local_3c8,auStack_224,0x10);
                  lVar57 = extraout_d0_18;
                  lVar61 = extraout_d1_12;
                } while (local_480 != 0);
              }
              puVar17 = PTR_s_getObjectIndex__00382abc;
              IVar30 = _objc_msgSend(*(ID *)(param_1 + iVar49),PTR_s_getObjectIndex__00382abc,
                                     local_42c);
              IVar33 = _objc_msgSend(*(ID *)(param_1 + iVar49),puVar19);
              puVar19 = PTR_s_allocAndAutorelease_003822a4;
              if (IVar30 != IVar33 - 1) {
                bVar14 = (bool)(bVar4 ^ 1);
                bVar13 = bVar14;
                if (!bVar14) {
                  bVar13 = bVar8;
                }
                if (!bVar14 && !bVar13) {
                  IVar30 = _objc_msgSend((ID)PTR_Timeline_00387f08,
                                         PTR_s_allocAndAutorelease_003822a4);
                  puVar21 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
                  IVar30 = Timeline::initWithMaxKeyFramesOnTrack_
                                     (IVar30,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
                  puVar22 = PTR_s_addKeyFrame__00382310;
                  auVar10._16_4_ = 0;
                  auVar10._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
                  KVar5.field2_0x8 = SUB204(auVar10 << 0x20,0);
                  KVar5.field3_0xc.field4.field0_0x0 =
                       (ColorParams)(ColorParams)SUB2016(auVar10 << 0x20,4);
                  KVar5.field0_0x0 = 0.0;
                  KVar5.field1_0x4 = 4;
                  Timeline::addKeyFrame_(IVar30,PTR_s_addKeyFrame__00382310,KVar5);
                  auVar9 = *(undefined1 (*) [16])PTR_DAT_0032098c;
                  auVar11._16_4_ = 0;
                  auVar11._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
                  KVar6.field2_0x8 = SUB204(auVar11 << 0x20,0);
                  KVar6.field3_0xc.field4.field0_0x0 =
                       (ColorParams)(ColorParams)SUB2016(auVar11 << 0x20,4);
                  KVar6.field0_0x0 = 0.2;
                  KVar6.field1_0x4 = 4;
                  Timeline::addKeyFrame_(IVar30,puVar22,KVar6);
                  IVar33 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar19);
                  IVar33 = Timeline::initWithMaxKeyFramesOnTrack_(IVar33,puVar21,1);
                  auVar12._16_4_ = 0;
                  auVar12._0_16_ = auVar9;
                  KVar7.field2_0x8 = SUB204(auVar12 << 0x20,0);
                  KVar7.field3_0xc.field4.field0_0x0 =
                       (ColorParams)(ColorParams)SUB2016(auVar12 << 0x20,4);
                  KVar7.field0_0x0 = 0.2;
                  KVar7.field1_0x4 = 4;
                  Timeline::addKeyFrame_(IVar33,puVar22,KVar7);
                  Timeline::setDelegate_(IVar33,PTR_s_setDelegate__00382240,param_1);
                  IVar34 = _objc_msgSend(local_42c,PTR_s_copy_00382154);
                  IVar34 = _objc_msgSend(IVar34,puVar18);
                  puVar18 = PTR_s_addTimeline__00382314;
                  _objc_msgSend(IVar34,PTR_s_addTimeline__00382314,IVar33);
                  puVar19 = PTR_s_playTimeline__00382318;
                  _objc_msgSend(IVar34,PTR_s_playTimeline__00382318,0);
                  _objc_msgSend(local_42c,puVar18,IVar30);
                  _objc_msgSend(local_42c,puVar19,0);
                  _objc_msgSend(local_42c,PTR_s_retain_00382158);
                  IVar33 = *(ID *)(param_1 + iVar49);
                  IVar30 = _objc_msgSend(IVar33,puVar17,local_42c);
                  _objc_msgSend(IVar33,PTR_s_setObject_At__00382414,IVar34,IVar30);
                  _objc_msgSend(*(ID *)(param_1 + iVar49),PTR_s_addObject__00382160,local_42c);
                  _objc_msgSend(local_42c,PTR_s_release_00382168);
                }
              }
              if (!bVar1) {
                IVar30 = *(ID *)(param_1 + bungees);
                uVar75 = 0x10;
                local_408 = uVar58;
                iStack_404 = iVar31;
                local_400 = piVar72;
                uStack_3fc = uVar62;
                local_3f8 = uVar58;
                iStack_3f4 = iVar31;
                piStack_3f0 = piVar72;
                uStack_3ec = uVar62;
                local_430 = _objc_msgSend(IVar30,op,&local_408,auStack_2a4,0x10);
                puVar29 = PTR_s_setWeight__003829d8;
                puVar27 = PTR_wheel_00320bbc;
                puVar26 = PTR_rope_00320ba8;
                puVar25 = PTR_moveLength_00320b98;
                puVar24 = PTR_kicked_00320b8c;
                puVar23 = PTR_kickable_00320b88;
                puVar22 = PTR_helicopter_00320b7c;
                puVar21 = PTR_heliTouched_00320b78;
                puVar17 = PTR_pin_00320b40;
                puVar19 = PTR_bungeeAnchor_00320b0c;
                puVar18 = PTR_DAT_00320944;
                if (local_430 != 0) {
                  uVar60 = CONCAT44((int)((ulonglong)dVar71 >> 0x20),DAT_0003ee90);
                  iVar49 = *local_400;
                  iVar39 = *(int *)PTR_y_00320968;
                  uVar73 = CONCAT44(fVar40,DAT_0003ee94);
                  iVar53 = *(int *)PTR_x_00320964;
                  lVar57 = extraout_d0_19;
                  lVar61 = extraout_d1_13;
                  lVar64 = extraout_d2;
                  lVar65 = extraout_d3;
                  uVar56 = extraout_d4;
                  do {
                    uVar32 = 0;
                    do {
                      if (*local_400 != iVar49) {
                        _objc_enumerationMutation(IVar30);
                        lVar65 = (ulonglong)extraout_s7_03 << 0x20;
                        lVar64 = (ulonglong)extraout_s5_04 << 0x20;
                        lVar61 = (ulonglong)extraout_s3_15 << 0x20;
                        lVar57 = (ulonglong)extraout_s1_14 << 0x20;
                        uVar56 = extraout_d4_00;
                      }
                      IVar33 = *(ID *)(iStack_404 + uVar32 * 4);
                      if (*(char *)(IVar33 + *(int *)puVar27) != '\0') {
                        puVar46 = &DAT_0003f808;
                        uVar48 = (undefined4)((ulonglong)lVar57 >> 0x20);
                        pdVar44 = (double *)&DAT_0003f7f0;
                        if (*puVar16 != '\0') {
                          pdVar44 = (double *)&DAT_0003f7f8;
                        }
                        iVar38 = *(int *)puVar20;
                        if (*puVar16 != '\0') {
                          puVar46 = &DAT_0003f80c;
                        }
                        uVar50 = (undefined4)((ulonglong)lVar61 >> 0x20);
                        fVar59 = (float)((double)*(float *)(IVar33 + iVar53) - *pdVar44);
                        lVar61 = CONCAT44(uVar50,fVar59);
                        lVar64 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar64 >> 0x20),
                                                         *(undefined4 *)
                                                          (*(int *)(param_1 + iVar54) + iVar38)),
                                                uVar70,2);
                        uVar56 = CONCAT44((int)((ulonglong)uVar56 >> 0x20),*puVar46);
                        uVar68 = FloatVectorAdd(uVar56,lVar61,2);
                        fVar40 = (float)((double)*(float *)(IVar33 + iVar39) - *pdVar44);
                        lVar57 = CONCAT44(uVar48,fVar40);
                        lVar65 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar65 >> 0x20),
                                                         *(undefined4 *)
                                                          (*(int *)(param_1 + iVar54) + iVar38 + 4))
                                                ,uVar69,2);
                        uVar56 = FloatVectorAdd(uVar56,lVar57,2);
                        if (((float)uVar56 <= (float)lVar65) ||
                           (((float)lVar64 < fVar59 || (float)uVar68 <= (float)lVar64) ||
                            (float)lVar65 < fVar40)) goto LAB_0003f2f6;
                        uVar70 = FloatVectorAdd(CONCAT44(uVar48,*(undefined4 *)
                                                                 (iVar38 + *(int *)(param_1 + iVar54
                                                                                   ))),uVar70,2);
                        uVar69 = FloatVectorAdd(CONCAT44(uVar50,*(undefined4 *)
                                                                 (iVar38 + 4 +
                                                                 *(int *)(param_1 + iVar54))),uVar69
                                                ,2);
                        _objc_msgSend(IVar33,PTR_s_handleWheelTouch__00382cec,(int)uVar70,
                                      (int)uVar69,uVar75);
                        ppuVar45 = &PTR_wheelOperating_00320bc0;
LAB_0003f7e2:
                        *(int *)(IVar33 + *(int *)*ppuVar45) = in_stack_00000000;
                        goto LAB_0003e160;
                      }
LAB_0003f2f6:
                      if ((*(char *)(IVar33 + *(int *)puVar23) != '\0') &&
                         (iVar38 = *(int *)(IVar33 + *(int *)puVar26), iVar38 != 0)) {
                        if (*(char *)(IVar33 + *(int *)puVar24) == '\0') {
                          pdVar44 = (double *)&DAT_0003f7f0;
                          if (*puVar16 != '\0') {
                            pdVar44 = (double *)&DAT_0003f7f8;
                          }
                          puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                          fVar40 = (float)((double)*(float *)(IVar33 + iVar53) - *pdVar44);
                          lVar61 = CONCAT44((int)((ulonglong)lVar61 >> 0x20),fVar40);
                          lVar64 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar64 >> 0x20),*puVar46
                                                          ),uVar70,2);
                          puVar47 = &DAT_0003f808;
                          if (*puVar16 != '\0') {
                            puVar47 = &DAT_0003f80c;
                          }
                          uVar56 = CONCAT44((int)((ulonglong)uVar56 >> 0x20),*puVar47);
                          uVar68 = FloatVectorAdd(uVar56,lVar61,2);
                          fVar59 = (float)((double)*(float *)(IVar33 + iVar39) - *pdVar44);
                          lVar57 = CONCAT44((int)((ulonglong)lVar57 >> 0x20),fVar59);
                          lVar65 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar65 >> 0x20),
                                                           puVar46[1]),uVar69,2);
                          uVar56 = FloatVectorAdd(uVar56,lVar57,2);
                          if (((float)lVar65 < (float)uVar56) &&
                             ((fVar40 <= (float)lVar64 && (float)lVar64 < (float)uVar68) &&
                              fVar59 <= (float)lVar65)) {
                            iVar41 = *(int *)puVar17;
                            iVar38 = *(int *)(iVar38 + *(int *)puVar19);
                            *(undefined4 *)(iVar38 + iVar41) = 0xbf800000;
                            *(undefined4 *)(iVar38 + iVar41 + 4) = 0xbf800000;
                            _objc_msgSend(*(ID *)(*(int *)(IVar33 + *(int *)puVar26) +
                                                 *(int *)puVar19),puVar29,0x3dcccccd,puVar19,uVar75)
                            ;
                            *(undefined1 *)(IVar33 + *(int *)puVar24) = 1;
                            lVar57 = extraout_d0_21;
                            lVar61 = extraout_d1_15;
                            lVar64 = extraout_d2_01;
                            lVar65 = extraout_d3_01;
                            uVar56 = extraout_d4_02;
                          }
                        }
                        else {
                          iVar38 = *(int *)(iVar38 + *(int *)puVar19);
                          uVar50 = *(undefined4 *)(iVar38 + *(int *)puVar28);
                          iVar41 = *(int *)puVar17;
                          uVar48 = *(undefined4 *)(*(int *)puVar28 + iVar38 + 4);
                          *(undefined4 *)(iVar38 + iVar41) = uVar50;
                          *(undefined4 *)(iVar38 + iVar41 + 4) = uVar48;
                          *(undefined1 *)(IVar33 + *(int *)puVar24) = 0;
                          _objc_msgSend(*(ID *)(*(int *)(IVar33 + *(int *)puVar26) + *(int *)puVar19
                                               ),puVar29,0x3ca3d70a,uVar50,uVar75);
                          lVar57 = extraout_d0_20;
                          lVar61 = extraout_d1_14;
                          lVar64 = extraout_d2_00;
                          lVar65 = extraout_d3_00;
                          uVar56 = extraout_d4_01;
                        }
                      }
                      uVar48 = (undefined4)((ulonglong)lVar57 >> 0x20);
                      lVar57 = CONCAT44(uVar48,*(float *)(*(int *)puVar25 + IVar33));
                      if (0.0 < *(float *)(*(int *)puVar25 + IVar33)) {
                        puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                        lVar61 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar61 >> 0x20),*puVar46),
                                                uVar70,2);
                        bVar4 = *puVar16;
                        uVar50 = (undefined4)((ulonglong)lVar64 >> 0x20);
                        lVar57 = FloatVectorAdd(CONCAT44(uVar48,puVar46[1]),uVar69,2);
                        bVar2 = *puVar18;
                        if ((bVar2 & bVar4) == 0) {
                          dVar71 = 30.0;
                          if (bVar2 != 0 || bVar4 != 0) {
                            dVar71 = dVar15;
                          }
                          puVar46 = &DAT_0003f800;
                          if (bVar2 != 0 || bVar4 != 0) {
                            puVar46 = local_49c;
                          }
                          lVar65 = CONCAT44((int)((ulonglong)lVar65 >> 0x20),
                                            (float)((double)*(float *)(IVar33 + iVar53) - dVar71));
                          lVar64 = CONCAT44(uVar50,(float)((double)*(float *)(IVar33 + iVar39) -
                                                          dVar71));
                          uVar68 = CONCAT44((int)((ulonglong)uVar56 >> 0x20),*puVar46);
                        }
                        else {
                          lVar65 = FloatVectorAdd(CONCAT44(uVar50,*(float *)(IVar33 + iVar53)),
                                                  uVar60,2);
                          lVar64 = FloatVectorAdd(CONCAT44(uVar50,*(undefined4 *)(IVar33 + iVar39)),
                                                  uVar60,2);
                          uVar68 = uVar73;
                        }
                        uVar56 = FloatVectorAdd(lVar65,uVar68,2);
                        uVar68 = FloatVectorAdd(lVar64,uVar68,2);
                        if (((float)lVar57 < (float)uVar68) &&
                           (((float)lVar65 <= (float)lVar61 && (float)lVar61 < (float)uVar56) &&
                            (float)lVar64 <= (float)lVar57)) {
                          ppuVar45 = &PTR_moverDragging_00320ba0;
                          goto LAB_0003f7e2;
                        }
                      }
                      if (*(char *)(IVar33 + *(int *)puVar22) != '\0') {
                        puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                        lVar61 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar61 >> 0x20),*puVar46),
                                                uVar70,2);
                        bVar4 = *puVar16;
                        uVar48 = (undefined4)((ulonglong)lVar64 >> 0x20);
                        lVar57 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar57 >> 0x20),puVar46[1]
                                                        ),uVar69,2);
                        bVar2 = *puVar18;
                        if ((bVar2 & bVar4) == 0) {
                          dVar71 = 30.0;
                          if (bVar2 != 0 || bVar4 != 0) {
                            dVar71 = dVar15;
                          }
                          puVar46 = &DAT_0003f800;
                          if (bVar2 != 0 || bVar4 != 0) {
                            puVar46 = local_49c;
                          }
                          lVar65 = CONCAT44((int)((ulonglong)lVar65 >> 0x20),
                                            (float)((double)*(float *)(IVar33 + iVar53) - dVar71));
                          lVar64 = CONCAT44(uVar48,(float)((double)*(float *)(IVar33 + iVar39) -
                                                          dVar71));
                          uVar68 = CONCAT44((int)((ulonglong)uVar56 >> 0x20),*puVar46);
                        }
                        else {
                          lVar65 = FloatVectorAdd(CONCAT44(uVar48,*(float *)(IVar33 + iVar53)),
                                                  uVar60,2);
                          lVar64 = FloatVectorAdd(CONCAT44(uVar48,*(undefined4 *)(IVar33 + iVar39)),
                                                  uVar60,2);
                          uVar68 = uVar73;
                        }
                        uVar56 = FloatVectorAdd(lVar65,uVar68,2);
                        uVar68 = FloatVectorAdd(lVar64,uVar68,2);
                        if (((float)lVar57 < (float)uVar68) &&
                           (((float)lVar65 <= (float)lVar61 && (float)lVar61 < (float)uVar56) &&
                            (float)lVar64 <= (float)lVar57)) {
                          *(int *)(IVar33 + *(int *)puVar21) = in_stack_00000000;
                        }
                      }
                      uVar32 = uVar32 + 1;
                    } while (uVar32 < local_430);
                    uVar75 = 0x10;
                    local_430 = _objc_msgSend(IVar30,op,&local_408,auStack_2a4,0x10);
                    lVar57 = extraout_d0_22;
                    lVar61 = extraout_d1_16;
                    lVar64 = extraout_d2_02;
                    lVar65 = extraout_d3_02;
                    uVar56 = extraout_d4_03;
                  } while (local_430 != 0);
                }
                IVar33 = *(ID *)(param_1 + ghosts);
                uVar75 = 0x10;
                local_428 = uVar58;
                iStack_424 = iVar31;
                local_420 = piVar72;
                uStack_41c = uVar62;
                local_418 = uVar58;
                iStack_414 = iVar31;
                piStack_410 = piVar72;
                uStack_40c = uVar62;
                IVar30 = _objc_msgSend(IVar33,op,&local_428,auStack_2e4,0x10);
                puVar16 = PTR_s_onTouchDownX_Y__00382440;
                if (IVar30 != 0) {
                  iVar31 = *local_420;
                  uVar56 = extraout_d0_23;
                  uVar60 = extraout_d1_17;
                  do {
                    uVar32 = 0;
                    do {
                      uVar62 = (undefined4)((ulonglong)uVar60 >> 0x20);
                      uVar58 = (undefined4)((ulonglong)uVar56 >> 0x20);
                      if (*local_420 != iVar31) {
                        _objc_enumerationMutation(IVar33);
                        uVar58 = extraout_s1_15;
                        uVar62 = extraout_s3_16;
                      }
                      puVar46 = (undefined4 *)(*(int *)(param_1 + iVar54) + *(int *)puVar20);
                      uVar56 = FloatVectorAdd(CONCAT44(uVar58,*puVar46),uVar70,2);
                      uVar60 = FloatVectorAdd(CONCAT44(uVar62,puVar46[1]),uVar69,2);
                      IVar34 = _objc_msgSend(*(ID *)(iStack_424 + uVar32 * 4),puVar16,(int)uVar56,
                                             (int)uVar60,uVar75);
                      if (IVar34 != 0) goto LAB_0003e160;
                      uVar32 = uVar32 + 1;
                      uVar56 = extraout_d0_24;
                      uVar60 = extraout_d1_18;
                    } while (uVar32 < IVar30);
                    uVar75 = 0x10;
                    IVar30 = _objc_msgSend(IVar33,op,&local_428,auStack_2e4,0x10);
                    uVar56 = extraout_d0_25;
                    uVar60 = extraout_d1_19;
                  } while (IVar30 != 0);
                }
                if (((*(uint *)(param_1 + activeSuperPower) & 4) != 0) && (in_stack_00000000 == 0))
                {
                  *(undefined4 *)(param_1 + antimagnetTime) = 0;
                }
                if (*(char *)(param_1 + dragging + in_stack_00000000) == '\0') {
                  *(undefined1 *)(param_1 + dragging + in_stack_00000000) = 1;
                  iVar31 = prevStartPos;
                  iVar49 = startPos + param_1;
                  *(int *)(iVar49 + in_stack_00000000 * 8) = param_5;
                  *(undefined4 *)(iVar49 + in_stack_00000000 * 8 + 4) = in_r3;
                  *(int *)(param_1 + iVar31 + in_stack_00000000 * 8) = param_5;
                  *(undefined4 *)(param_1 + iVar31 + in_stack_00000000 * 8 + 4) = in_r3;
                }
              }
            }
          }
          else {
            uVar69 = FloatVectorAdd(CONCAT44(uVar75,*(float *)(*(int *)PTR_weight_00320be8 + IVar30)
                                            ),0xc0400000c0400000,2);
            _objc_msgSend(IVar30,PTR_s_setWeight__003829d8,(int)uVar69,uVar55,iVar49);
            iVar31 = *(int *)(param_1 + iVar38);
            if (*(float *)(*(int *)(iVar31 + *(int *)puVar19) + *(int *)puVar17) == 1.0) {
              uVar69 = *(undefined8 *)(PTR_DAT_0032098c + 8);
              puVar36 = (undefined8 *)(iVar31 + *(int *)PTR_color_003209b4);
              *puVar36 = *(undefined8 *)PTR_DAT_0032098c;
              puVar36[1] = uVar69;
            }
          }
        }
      }
      else if (*(int *)(*(int *)(param_1 + camera) + *(int *)PTR_type_00320b38) == 0) {
        *(undefined1 *)(param_1 + fastenCamera) = 1;
        puVar46 = (undefined4 *)(iVar31 + param_1 + in_stack_00000000 * 8);
        puVar47 = (undefined4 *)(iVar49 + param_1 + in_stack_00000000 * 8);
        iVar31 = dragging + in_stack_00000000;
        iVar49 = 5;
        do {
          iVar49 = iVar49 + -1;
          *(undefined1 *)(param_1 + iVar31) = 0;
          *puVar46 = 0;
          puVar46[1] = 0;
          *puVar47 = 0;
          puVar47[1] = 0;
        } while (iVar49 != 0);
      }
    }
  }
  else {
    if (*(ID *)(param_1 + hintFinger1) == 0) {
      IVar30 = 0;
    }
    else {
      IVar30 = _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_handleTouchDown__00382cc8);
    }
    iVar39 = hintFinger2;
    if (*(ID *)(param_1 + hintFinger2) == 0) {
      uVar32 = 0;
    }
    else {
      uVar32 = _objc_msgSend(*(ID *)(param_1 + hintFinger2),PTR_s_handleTouchDown__00382cc8,param_5,
                             in_r3);
    }
    puVar16 = PTR_s_release_00382168;
    if ((uVar32 | IVar30) == 1) {
      _objc_msgSend(*(ID *)(param_1 + iVar49),PTR_s_release_00382168);
      *(undefined4 *)(param_1 + iVar49) = 0;
      _objc_msgSend(*(ID *)(param_1 + iVar39),puVar16);
      *(undefined4 *)(param_1 + iVar39) = 0;
      *(undefined1 *)(param_1 + iVar31) = 0;
      clearFingerCuts(param_1,PTR_s_clearFingerCuts_00382808);
    }
  }
LAB_0003e160:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameScene touchUpX:Y:Index:] @ 0x3f811 =====

/* Function Stack Size: 0x14 bytes */

bool GameScene::touchUpX_Y_Index_(ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  ID IVar8;
  ID IVar9;
  ID IVar10;
  int iVar11;
  uint uVar12;
  undefined4 *puVar13;
  undefined4 in_r3;
  int iVar14;
  int iVar15;
  int iVar16;
  bool bVar17;
  undefined4 extraout_s1;
  undefined8 uVar18;
  longlong extraout_d0;
  uint extraout_s1_00;
  longlong lVar19;
  longlong extraout_d0_00;
  longlong extraout_d0_01;
  undefined4 extraout_s3;
  undefined8 uVar20;
  longlong extraout_d1;
  uint extraout_s3_00;
  longlong lVar21;
  longlong extraout_d1_00;
  longlong extraout_d1_01;
  undefined4 uVar22;
  int *piVar23;
  undefined4 uVar24;
  int in_stack_00000000;
  undefined4 uVar25;
  undefined4 local_1c4;
  int iStack_1c0;
  int *local_1bc;
  undefined4 uStack_1b8;
  undefined4 local_1b4;
  int iStack_1b0;
  int *piStack_1ac;
  undefined4 uStack_1a8;
  undefined4 local_1a4;
  int iStack_1a0;
  int *local_19c;
  undefined4 uStack_198;
  undefined4 local_194;
  int iStack_190;
  int *piStack_18c;
  undefined4 uStack_188;
  undefined4 local_184;
  int iStack_180;
  int *local_17c;
  undefined4 uStack_178;
  undefined4 local_174;
  int iStack_170;
  int *piStack_16c;
  undefined4 uStack_168;
  undefined4 local_164;
  int iStack_160;
  int *local_15c;
  undefined4 uStack_158;
  undefined4 local_154;
  int iStack_150;
  int *piStack_14c;
  undefined4 uStack_148;
  undefined1 auStack_144 [64];
  undefined1 auStack_104 [64];
  undefined1 auStack_c4 [64];
  undefined1 auStack_84 [64];
  int local_44;
  
  iVar16 = hintFinger1;
  iVar15 = pauseReplay;
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(char *)(param_1 + pauseReplay) == '\0') {
    if ((((*(ID *)(param_1 + drawingPoppedUp) == 0) ||
         (IVar8 = _objc_msgSend(*(ID *)(param_1 + drawingPoppedUp),PTR_s_onTouchUpX_Y__00382444,
                                param_5), IVar8 == 0)) &&
        (*(char *)(param_1 + ignoreTouches) == '\0')) &&
       (*(undefined1 *)(param_1 + dragging + in_stack_00000000) = 0,
       puVar7 = PTR_s_countByEnumeratingWithState_obje_0038216c, in_stack_00000000 < 5)) {
      uVar22 = 0;
      iVar15 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      piVar23 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uVar24 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_154 = 0;
      local_164 = 0;
      IVar8 = *(ID *)(param_1 + transporters);
      iStack_160 = iVar15;
      local_15c = piVar23;
      uStack_158 = uVar24;
      iStack_150 = iVar15;
      piStack_14c = piVar23;
      uStack_148 = uVar24;
      IVar9 = _objc_msgSend(IVar8,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_164,
                            auStack_84,0x10);
      puVar1 = PTR_s_touchUpX_Y_Index__00382800;
      if (IVar9 != 0) {
        iVar16 = *local_15c;
        do {
          uVar12 = 0;
          do {
            if (*local_15c != iVar16) {
              _objc_enumerationMutation(IVar8);
            }
            IVar10 = _objc_msgSend(*(ID *)(iStack_160 + uVar12 * 4),puVar1,param_5,in_r3,
                                   in_stack_00000000);
            if (IVar10 != 0) goto LAB_0003fe76;
            uVar12 = uVar12 + 1;
          } while (uVar12 < IVar9);
          IVar9 = _objc_msgSend(IVar8,puVar7,&local_164,auStack_84,0x10);
        } while (IVar9 != 0);
      }
      iVar14 = gravityTouchDown;
      iVar16 = gravityButton;
      IVar8 = *(ID *)(param_1 + gravityButton);
      if ((IVar8 != 0) && (*(int *)(param_1 + gravityTouchDown) == in_stack_00000000)) {
        IVar9 = _objc_msgSend(IVar8,PTR_s_on_00382750);
        IVar8 = _objc_msgSend(IVar8,PTR_s_getChild__003822bc,IVar9);
        puVar13 = (undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera));
        uVar18 = FloatVectorAdd(CONCAT44(extraout_s1,*puVar13),CONCAT44(param_5,param_5),2);
        uVar20 = FloatVectorAdd(CONCAT44(extraout_s3,puVar13[1]),CONCAT44(in_r3,in_r3),2);
        IVar8 = _objc_msgSend(IVar8,PTR_s_isInTouchZoneX_Y_forTouchDown__00382ccc,(int)uVar18,
                              (int)uVar20,1);
        if (IVar8 == 1) {
          _objc_msgSend(*(ID *)(param_1 + iVar16),PTR_s_toggle_0038274c);
          onButtonPressed_(param_1,PTR_s_onButtonPressed__00382720,0);
        }
        *(undefined4 *)(param_1 + iVar14) = 0xffffffff;
      }
      IVar9 = *(ID *)(param_1 + spikes);
      uVar25 = 0x10;
      local_184 = uVar22;
      iStack_180 = iVar15;
      local_17c = piVar23;
      uStack_178 = uVar24;
      local_174 = uVar22;
      iStack_170 = iVar15;
      piStack_16c = piVar23;
      uStack_168 = uVar24;
      IVar8 = _objc_msgSend(IVar9,puVar7,&local_184,auStack_c4,0x10);
      iVar16 = camera;
      puVar4 = PTR_s_onTouchUpX_Y__00382444;
      puVar3 = PTR_touchIndex_00320c90;
      puVar2 = PTR_rotateButton_00320c80;
      puVar1 = PTR_pos_00320b30;
      if (IVar8 != 0) {
        iVar14 = *local_17c;
        lVar19 = extraout_d0;
        lVar21 = extraout_d1;
        do {
          uVar12 = 0;
          do {
            if (*local_17c != iVar14) {
              _objc_enumerationMutation(IVar9);
              lVar21 = (ulonglong)extraout_s3_00 << 0x20;
              lVar19 = (ulonglong)extraout_s1_00 << 0x20;
            }
            iVar11 = *(int *)(iStack_180 + uVar12 * 4);
            if ((*(int *)(iVar11 + *(int *)puVar2) != 0) &&
               (*(int *)(iVar11 + *(int *)puVar3) == in_stack_00000000)) {
              *(undefined4 *)(iVar11 + *(int *)puVar3) = 0xffffffff;
              puVar13 = (undefined4 *)(*(int *)(param_1 + iVar16) + *(int *)puVar1);
              uVar18 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar19 >> 0x20),*puVar13),
                                      CONCAT44(param_5,param_5),2);
              uVar20 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar21 >> 0x20),puVar13[1]),
                                      CONCAT44(in_r3,in_r3),2);
              IVar10 = _objc_msgSend(*(ID *)(iVar11 + *(int *)puVar2),puVar4,(int)uVar18,(int)uVar20
                                     ,uVar25);
              lVar19 = extraout_d0_00;
              lVar21 = extraout_d1_00;
              if (IVar10 != 0) goto LAB_0003fe76;
            }
            uVar12 = uVar12 + 1;
          } while (uVar12 < IVar8);
          uVar25 = 0x10;
          IVar8 = _objc_msgSend(IVar9,puVar7,&local_184,auStack_c4,0x10);
          lVar19 = extraout_d0_01;
          lVar21 = extraout_d1_01;
        } while (IVar8 != 0);
      }
      IVar9 = *(ID *)(param_1 + rotatedCircles);
      local_1a4 = uVar22;
      iStack_1a0 = iVar15;
      local_19c = piVar23;
      uStack_198 = uVar24;
      local_194 = uVar22;
      iStack_190 = iVar15;
      piStack_18c = piVar23;
      uStack_188 = uVar24;
      IVar8 = _objc_msgSend(IVar9,puVar7,&local_1a4,auStack_104,0x10);
      puVar4 = PTR_s_setIsRightControllerActive__00382ce8;
      puVar3 = PTR_s_setIsLeftControllerActive__00382ce4;
      puVar2 = PTR_soundPlaying_00320c40;
      puVar1 = PTR_operating_00320c30;
      if (IVar8 != 0) {
        iVar16 = *local_19c;
        do {
          uVar12 = 0;
          do {
            if (*local_19c != iVar16) {
              _objc_enumerationMutation(IVar9);
            }
            IVar10 = *(ID *)(iStack_1a0 + uVar12 * 4);
            if (*(int *)(IVar10 + *(int *)puVar1) == in_stack_00000000) {
              *(undefined4 *)(IVar10 + *(int *)puVar1) = 0xffffffff;
              *(undefined4 *)(IVar10 + *(int *)puVar2) = 0xffffffff;
              _objc_msgSend(IVar10,puVar3,0);
              _objc_msgSend(IVar10,puVar4,0);
            }
            uVar12 = uVar12 + 1;
          } while (uVar12 < IVar8);
          IVar8 = _objc_msgSend(IVar9,puVar7,&local_1a4,auStack_104,0x10);
        } while (IVar8 != 0);
      }
      IVar8 = *(ID *)(param_1 + bungees);
      uVar25 = 0x10;
      local_1c4 = uVar22;
      iStack_1c0 = iVar15;
      local_1bc = piVar23;
      uStack_1b8 = uVar24;
      local_1b4 = uVar22;
      iStack_1b0 = iVar15;
      piStack_1ac = piVar23;
      uStack_1a8 = uVar24;
      IVar9 = _objc_msgSend(IVar8,puVar7,&local_1c4,auStack_144,0x10);
      puVar6 = PTR_wheelOperating_00320bc0;
      puVar5 = PTR_wheel_00320bbc;
      puVar4 = PTR_moverDragging_00320ba0;
      puVar3 = PTR_moveLength_00320b98;
      puVar2 = PTR_helicopter_00320b7c;
      puVar1 = PTR_heliTouched_00320b78;
      if (IVar9 != 0) {
        iVar15 = *local_1bc;
        do {
          uVar12 = 0;
          do {
            if (*local_1bc != iVar15) {
              _objc_enumerationMutation(IVar8);
            }
            iVar16 = *(int *)(iStack_1c0 + uVar12 * 4);
            if (*(char *)(iVar16 + *(int *)puVar2) != '\0') {
              iVar14 = *(int *)(iVar16 + *(int *)puVar1);
              bVar17 = iVar14 == in_stack_00000000;
              if (bVar17) {
                iVar14 = -1;
              }
              if (bVar17) {
                *(int *)(iVar16 + *(int *)puVar1) = iVar14;
              }
            }
            if (*(char *)(iVar16 + *(int *)puVar5) != '\0') {
              iVar14 = *(int *)(iVar16 + *(int *)puVar6);
              bVar17 = iVar14 == in_stack_00000000;
              if (bVar17) {
                iVar14 = -1;
              }
              if (bVar17) {
                *(int *)(iVar16 + *(int *)puVar6) = iVar14;
              }
            }
            if (0.0 < *(float *)(*(int *)puVar3 + iVar16)) {
              iVar14 = *(int *)(iVar16 + *(int *)puVar4);
              bVar17 = iVar14 == in_stack_00000000;
              if (bVar17) {
                iVar14 = -1;
              }
              if (bVar17) {
                *(int *)(iVar16 + *(int *)puVar4) = iVar14;
              }
            }
            uVar12 = uVar12 + 1;
          } while (uVar12 < IVar9);
          uVar25 = 0x10;
          IVar9 = _objc_msgSend(IVar8,puVar7,&local_1c4,auStack_144,0x10);
        } while (IVar9 != 0);
      }
      iVar15 = targetex;
      if ((in_stack_00000000 == 0) && ((*(byte *)(param_1 + activeSuperPower) & 4) != 0)) {
        IVar8 = _objc_msgSend(*(ID *)(param_1 + targetex),PTR_s_getCurrentTimelineIndex_00382b4c);
        if (IVar8 == 2) {
          iVar16 = *(int *)PTR_visible_003209d4;
          *(undefined1 *)(*(int *)(param_1 + target) + iVar16) = 0;
          *(undefined1 *)(*(int *)(param_1 + iVar15) + iVar16) = 1;
          _objc_msgSend(*(ID *)(param_1 + iVar15),PTR_s_playTimeline__00382318,1,1,uVar25);
        }
        _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),PTR_s_setIsActive__003829c4,0);
      }
    }
  }
  else {
    if (*(ID *)(param_1 + hintFinger1) == 0) {
      IVar8 = 0;
    }
    else {
      IVar8 = _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_handleTouchUp__00382cf0,param_5);
    }
    iVar14 = hintFinger2;
    if (*(ID *)(param_1 + hintFinger2) == 0) {
      uVar12 = 0;
    }
    else {
      uVar12 = _objc_msgSend(*(ID *)(param_1 + hintFinger2),PTR_s_handleTouchUp__00382cf0,param_5,
                             in_r3);
    }
    puVar7 = PTR_s_release_00382168;
    if ((uVar12 | IVar8) == 1) {
      _objc_msgSend(*(ID *)(param_1 + iVar16),PTR_s_release_00382168);
      *(undefined4 *)(param_1 + iVar16) = 0;
      _objc_msgSend(*(ID *)(param_1 + iVar14),puVar7);
      *(undefined4 *)(param_1 + iVar14) = 0;
      *(undefined1 *)(param_1 + iVar15) = 0;
      clearFingerCuts(param_1,PTR_s_clearFingerCuts_00382808);
    }
  }
LAB_0003fe76:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameScene touchMoveX:Y:Index:] @ 0x3feb1 =====

/* Function Stack Size: 0x14 bytes */

bool GameScene::touchMoveX_Y_Index_(ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  float fVar4;
  float fVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *op;
  undefined *op_00;
  ID IVar15;
  ID IVar16;
  ID IVar17;
  float fVar18;
  uint uVar19;
  undefined8 *puVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  float *pfVar24;
  float *pfVar25;
  int iVar26;
  undefined4 *puVar27;
  uint uVar28;
  float *pfVar29;
  undefined4 uVar30;
  int iVar31;
  undefined **ppuVar32;
  cfstringStruct *pcVar33;
  undefined4 in_r3;
  undefined4 uVar34;
  int iVar35;
  int iVar36;
  int iVar37;
  int iVar38;
  undefined4 uVar39;
  undefined4 uVar40;
  int iVar41;
  int iVar42;
  longlong extraout_d0;
  uint extraout_s1;
  longlong lVar43;
  undefined8 uVar44;
  longlong extraout_d0_00;
  longlong extraout_d0_01;
  longlong extraout_d0_02;
  uint extraout_s1_00;
  longlong extraout_d0_03;
  undefined4 extraout_s1_01;
  Vector extraout_d0_04;
  float extraout_s1_02;
  Vector VVar45;
  Vector extraout_d0_05;
  Vector extraout_d0_06;
  float extraout_s2;
  longlong extraout_d1;
  uint extraout_s3;
  longlong lVar46;
  undefined8 uVar47;
  longlong extraout_d1_00;
  longlong extraout_d1_01;
  longlong extraout_d1_02;
  uint extraout_s3_00;
  longlong extraout_d1_03;
  undefined4 extraout_s3_01;
  Vector extraout_d1_04;
  float extraout_s3_02;
  Vector VVar48;
  Vector extraout_d1_05;
  Vector extraout_d1_06;
  undefined4 extraout_s3_03;
  undefined4 extraout_s3_04;
  float fVar49;
  undefined4 extraout_s7;
  undefined4 extraout_s7_00;
  float fVar50;
  undefined4 extraout_s11;
  undefined4 extraout_s11_00;
  undefined4 uVar51;
  float fVar52;
  float fVar53;
  undefined4 extraout_s15;
  undefined4 extraout_s15_00;
  undefined1 auVar54 [16];
  undefined8 uVar55;
  float fVar56;
  undefined8 unaff_d11;
  undefined8 uVar57;
  undefined8 uVar58;
  undefined8 uVar59;
  double dVar60;
  double dVar61;
  double dVar62;
  int in_stack_00000000;
  undefined4 uVar63;
  undefined8 local_3f4;
  undefined8 local_3ec;
  undefined8 local_3e4;
  undefined8 uStack_3dc;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined8 local_3c4;
  undefined8 local_3bc;
  undefined8 local_3b4;
  undefined8 uStack_3ac;
  undefined4 local_3a4;
  undefined4 local_3a0;
  undefined8 local_39c;
  undefined8 local_394;
  undefined8 local_38c;
  undefined8 uStack_384;
  undefined4 local_37c;
  undefined4 local_378;
  undefined8 local_374;
  undefined8 local_36c;
  undefined8 local_364;
  undefined8 uStack_35c;
  undefined4 local_354;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined8 local_344;
  undefined8 local_33c;
  undefined8 local_334;
  undefined8 uStack_32c;
  undefined8 local_324;
  undefined8 local_31c;
  undefined8 local_314;
  undefined8 uStack_30c;
  undefined8 local_304;
  undefined8 local_2fc;
  undefined8 local_2f4;
  undefined8 uStack_2ec;
  undefined8 local_2e4;
  undefined8 local_2dc;
  undefined8 local_2d4;
  undefined8 uStack_2cc;
  undefined8 local_2c4;
  undefined8 local_2bc;
  undefined8 local_2b4;
  undefined8 uStack_2ac;
  undefined1 auStack_2a4 [64];
  undefined1 auStack_264 [64];
  undefined1 auStack_224 [64];
  undefined1 auStack_1e4 [64];
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [64];
  int local_64;
  
  iVar38 = hintFinger1;
  iVar36 = pauseReplay;
  uVar30 = (undefined4)((ulonglong)unaff_d11 >> 0x20);
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(char *)(param_1 + pauseReplay) != '\0') {
    if (*(ID *)(param_1 + hintFinger1) == 0) {
      IVar15 = 0;
    }
    else {
      IVar15 = _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_handleTouchMove__00382cf4);
    }
    iVar35 = hintFinger2;
    if (*(ID *)(param_1 + hintFinger2) == 0) {
      uVar23 = 0;
    }
    else {
      uVar23 = _objc_msgSend(*(ID *)(param_1 + hintFinger2),PTR_s_handleTouchMove__00382cf4,param_5)
      ;
    }
    puVar6 = PTR_s_release_00382168;
    if ((uVar23 | IVar15) == 1) {
      _objc_msgSend(*(ID *)(param_1 + iVar38),PTR_s_release_00382168);
      *(undefined4 *)(param_1 + iVar38) = 0;
      _objc_msgSend(*(ID *)(param_1 + iVar35),puVar6);
      *(undefined4 *)(param_1 + iVar35) = 0;
      *(undefined1 *)(param_1 + iVar36) = 0;
      clearFingerCuts(param_1,PTR_s_clearFingerCuts_00382808);
    }
    goto LAB_000407d4;
  }
  uVar55 = CONCAT44(in_r3,in_r3);
  uVar57 = CONCAT44(param_5,param_5);
  if ((((*(ID *)(param_1 + drawingPoppedUp) != 0) &&
       (IVar15 = _objc_msgSend(*(ID *)(param_1 + drawingPoppedUp),PTR_s_onTouchMoveX_Y__00382448,
                               param_5,in_r3), IVar15 != 0)) ||
      (iVar36 = slastTouch, *(char *)(param_1 + ignoreTouches) != '\0')) || (4 < in_stack_00000000))
  goto LAB_000407d4;
  auVar54 = (undefined1  [16])0x0;
  *(int *)(param_1 + slastTouch) = param_5;
  *(undefined4 *)(iVar36 + param_1 + 4) = in_r3;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_2b4 = 0;
  uStack_2ac = 0;
  local_2c4 = 0;
  local_2bc = 0;
  IVar15 = *(ID *)(param_1 + spikes);
  uVar63 = 0x10;
  IVar16 = _objc_msgSend(IVar15,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_2c4,
                         auStack_a4,0x10);
  iVar36 = camera;
  puVar10 = PTR_s_onTouchMoveX_Y__00382448;
  puVar8 = PTR_touchIndex_00320c90;
  puVar7 = PTR_rotateButton_00320c80;
  puVar6 = PTR_pos_00320b30;
  if (IVar16 != 0) {
    iVar38 = *(int *)local_2bc;
    lVar43 = extraout_d0;
    lVar46 = extraout_d1;
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_2bc != iVar38) {
          _objc_enumerationMutation(IVar15);
          lVar46 = (ulonglong)extraout_s3 << 0x20;
          lVar43 = (ulonglong)extraout_s1 << 0x20;
        }
        iVar35 = *(int *)(local_2c4._4_4_ + uVar23 * 4);
        if ((*(ID *)(iVar35 + *(int *)puVar7) != 0) &&
           (*(int *)(iVar35 + *(int *)puVar8) == in_stack_00000000)) {
          puVar27 = (undefined4 *)(*(int *)(param_1 + iVar36) + *(int *)puVar6);
          uVar44 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar43 >> 0x20),*puVar27),uVar57,2);
          uVar47 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar46 >> 0x20),puVar27[1]),uVar55,2);
          IVar17 = _objc_msgSend(*(ID *)(iVar35 + *(int *)puVar7),puVar10,(int)uVar44,(int)uVar47,
                                 uVar63);
          if (IVar17 != 0) goto LAB_000407d4;
          *(undefined4 *)(iVar35 + *(int *)puVar8) = 0xffffffff;
          lVar43 = extraout_d0_00;
          lVar46 = extraout_d1_00;
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar16);
      uVar63 = 0x10;
      IVar16 = _objc_msgSend(IVar15,op,&local_2c4,auStack_a4,0x10);
      lVar43 = extraout_d0_01;
      lVar46 = extraout_d1_01;
    } while (IVar16 != 0);
  }
  iVar36 = pumps;
  local_2e4 = auVar54._0_8_;
  local_2dc = auVar54._8_8_;
  IVar15 = *(ID *)(param_1 + pumps);
  local_2d4 = local_2e4;
  uStack_2cc = local_2dc;
  IVar16 = _objc_msgSend(IVar15,op,&local_2e4,auStack_e4,0x10);
  puVar10 = PTR_pumpTouchTimer_00320c08;
  puVar8 = PTR_pumpTouch_00320c04;
  puVar7 = PTR_DAT_00320944;
  puVar6 = PTR_DAT_00320914;
  dVar62 = DAT_0003ff30;
  if (IVar16 != 0) {
    uVar30 = 0x40320000;
    iVar38 = *(int *)local_2dc;
    puVar27 = (undefined4 *)(startPos + param_1 + in_stack_00000000 * 8);
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_2dc != iVar38) {
          _objc_enumerationMutation(IVar15);
        }
        iVar35 = *(int *)(local_2e4._4_4_ + uVar23 * 4);
        if ((*(int *)(iVar35 + *(int *)puVar8) == in_stack_00000000) &&
           (*(float *)(*(int *)puVar10 + iVar35) != 0.0)) {
          fVar18 = (float)FUN_0007b54c(*puVar27,puVar27[1],param_5,in_r3);
          bVar2 = *puVar7;
          uVar19 = (uint)bVar2;
          bVar3 = *puVar6;
          uVar28 = (uint)bVar3;
          dVar60 = dVar62;
          if ((bVar2 & bVar3) == 0) {
            dVar60 = 9.0;
            uVar19 = (uint)(bVar2 | bVar3);
            if (uVar19 != 0) {
              dVar60 = 18.0;
            }
          }
          if (dVar60 < (double)fVar18) {
            uVar19 = *(uint *)puVar10;
            uVar28 = 0;
          }
          if (dVar60 < (double)fVar18) {
            *(uint *)(iVar35 + uVar19) = uVar28;
          }
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar16);
      IVar16 = _objc_msgSend(IVar15,op,&local_2e4,auStack_e4,0x10);
    } while (IVar16 != 0);
  }
  local_304 = auVar54._0_8_;
  local_2fc = auVar54._8_8_;
  IVar15 = *(ID *)(param_1 + tubes);
  local_2f4 = local_304;
  uStack_2ec = local_2fc;
  IVar16 = _objc_msgSend(IVar15,op,&local_304,auStack_124,0x10);
  puVar10 = PTR_touchTimer_00320ca8;
  puVar8 = PTR_touch_00320ca4;
  puVar7 = PTR_DAT_00320944;
  puVar6 = PTR_DAT_00320914;
  dVar62 = DAT_0003ff30;
  if (IVar16 != 0) {
    uVar30 = 0x40320000;
    iVar38 = *(int *)local_2fc;
    puVar27 = (undefined4 *)(startPos + param_1 + in_stack_00000000 * 8);
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_2fc != iVar38) {
          _objc_enumerationMutation(IVar15);
        }
        iVar35 = *(int *)(local_304._4_4_ + uVar23 * 4);
        if ((*(int *)(iVar35 + *(int *)puVar8) == in_stack_00000000) &&
           (*(float *)(*(int *)puVar10 + iVar35) != 0.0)) {
          fVar18 = (float)FUN_0007b54c(*puVar27,puVar27[1],param_5,in_r3);
          dVar60 = dVar62;
          if (((*puVar7 & *puVar6) == 0) && (dVar60 = 9.0, *puVar7 != 0 || *puVar6 != 0)) {
            dVar60 = 18.0;
          }
          if (dVar60 < (double)fVar18) {
            *(undefined4 *)(iVar35 + *(int *)puVar10) = 0;
          }
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar16);
      IVar16 = _objc_msgSend(IVar15,op,&local_304,auStack_124,0x10);
    } while (IVar16 != 0);
  }
  local_324 = auVar54._0_8_;
  local_31c = auVar54._8_8_;
  IVar16 = *(ID *)(param_1 + transporters);
  local_314 = local_324;
  uStack_30c = local_31c;
  IVar15 = _objc_msgSend(IVar16,op,&local_324,auStack_164,0x10);
  puVar6 = PTR_s_touchMoveX_Y_Index__003827f8;
  if (IVar15 != 0) {
    iVar38 = *(int *)local_31c;
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_31c != iVar38) {
          _objc_enumerationMutation(IVar16);
        }
        IVar17 = _objc_msgSend(*(ID *)(local_324._4_4_ + uVar23 * 4),puVar6,param_5,in_r3,
                               in_stack_00000000);
        if (IVar17 != 0) goto LAB_000407d4;
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar15);
      IVar15 = _objc_msgSend(IVar16,op,&local_324,auStack_164,0x10);
    } while (IVar15 != 0);
  }
  local_344 = auVar54._0_8_;
  local_33c = auVar54._8_8_;
  IVar16 = *(ID *)(param_1 + rotatedCircles);
  uVar63 = 0x10;
  local_334 = local_344;
  uStack_32c = local_33c;
  IVar15 = _objc_msgSend(IVar16,op,&local_344,auStack_1a4,0x10);
  puVar6 = PTR_operating_00320c30;
  if (IVar15 != 0) {
    iVar38 = *(int *)local_33c;
    lVar43 = extraout_d0_02;
    lVar46 = extraout_d1_02;
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_33c != iVar38) {
          _objc_enumerationMutation(IVar16);
          lVar46 = (ulonglong)extraout_s3_00 << 0x20;
          lVar43 = (ulonglong)extraout_s1_00 << 0x20;
        }
        puVar7 = PTR_lastTouch_00320c2c;
        iVar35 = *(int *)(local_344._4_4_ + uVar23 * 4);
        if (*(int *)(iVar35 + *(int *)puVar6) == in_stack_00000000) {
          iVar42 = *(int *)PTR_x_00320964;
          puVar27 = (undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera));
          iVar38 = *(int *)PTR_y_00320968;
          pfVar29 = (float *)(iVar35 + iVar42);
          pfVar24 = (float *)(iVar35 + iVar38);
          uVar58 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar43 >> 0x20),*puVar27),uVar57,2);
          uVar59 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar46 >> 0x20),puVar27[1]),uVar55,2);
          fVar56 = *pfVar24;
          uVar47 = CONCAT44(uVar30,fVar56);
          fVar18 = *pfVar29;
          uVar44 = CONCAT44(in_r3,fVar18);
          uVar57 = FloatVectorSub(uVar58,uVar44,2,0x20);
          uVar55 = FloatVectorSub(uVar59,uVar47,2,0x20);
          uVar63 = *(undefined4 *)(iVar35 + *(int *)PTR_lastTouch_00320c2c);
          uVar34 = *(undefined4 *)(*(int *)PTR_lastTouch_00320c2c + iVar35 + 4);
          uVar30 = _atan2f((int)uVar55,(int)uVar57);
          uVar57 = FloatVectorSub(CONCAT44(uVar34,uVar34),uVar47,2,0x20);
          uVar55 = FloatVectorSub(CONCAT44(uVar63,uVar63),uVar44,2,0x20);
          uVar63 = _atan2f((int)uVar57,(int)uVar55);
          dVar62 = DAT_000408e8;
          uVar55 = FloatVectorSub(CONCAT44(uVar30,uVar30),CONCAT44(uVar63,uVar63),2,0x20);
          dVar60 = (double)(float)uVar55;
          if (dVar60 <= DAT_000408e8) {
            if (dVar60 < DAT_000408f8) {
              dVar61 = DAT_00040900;
              goto LAB_0004092e;
            }
          }
          else {
            dVar61 = DAT_000408f0;
LAB_0004092e:
            uVar55 = CONCAT44((int)((ulonglong)uVar55 >> 0x20),(float)(dVar60 + dVar61));
          }
          dVar60 = (double)(float)uVar55;
          uVar30 = (undefined4)((ulonglong)dVar60 >> 0x20);
          uVar63 = SUB84(dVar60,0);
          iVar21 = *(int *)PTR_handle1_00320c24;
          FUN_0007b5ec(&local_34c,*(undefined4 *)(iVar35 + iVar21),
                       *(undefined4 *)(iVar35 + iVar21 + 4),uVar63,uVar30,fVar18,fVar56);
          *(undefined4 *)(iVar35 + iVar21) = local_34c;
          *(undefined4 *)(iVar35 + iVar21 + 4) = local_348;
          iVar37 = *(int *)PTR_handle2_00320c28;
          FUN_0007b5ec(*pfVar29,&local_354,*(undefined4 *)(iVar35 + iVar37),
                       *(undefined4 *)(iVar35 + iVar37 + 4),uVar63,uVar30,*pfVar29,*pfVar24);
          puVar6 = PTR_rotation_003209c0;
          dVar60 = dVar60 * DAT_00040908;
          *(undefined4 *)(iVar35 + iVar37) = local_354;
          iVar22 = 0x52;
          iVar21 = *(int *)puVar6;
          pfVar25 = (float *)(iVar21 + iVar35);
          *(undefined4 *)(iVar35 + iVar37 + 4) = local_350;
          puVar6 = PTR_soundPlaying_00320c40;
          dVar60 = dVar60 / dVar62;
          uVar57 = FloatVectorAbsolute(uVar55,4);
          bVar1 = (double)(float)uVar57 < DAT_00040910;
          *pfVar25 = (float)(dVar60 + (double)*pfVar25);
          if (0.0 < (float)uVar55) {
            iVar22 = 0x51;
          }
          if (bVar1) {
            iVar22 = 0xffffffff;
          }
          if (*(int *)(iVar35 + *(int *)puVar6) != iVar22 && iVar22 != 0xffffffff) {
            CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,iVar22);
            *(int *)(iVar35 + *(int *)puVar6) = iVar22;
          }
          local_374 = auVar54._0_8_;
          local_36c = auVar54._8_8_;
          IVar15 = *(ID *)(param_1 + bungees);
          local_364 = local_374;
          uStack_35c = local_36c;
          IVar16 = _objc_msgSend(IVar15,op,&local_374,auStack_1e4,0x10);
          op_00 = PTR_s_reCalcCircle_00382b08;
          puVar11 = PTR_sizeInPixels_00320c3c;
          puVar9 = PTR_pos_00320bdc;
          puVar14 = PTR_rope_00320ba8;
          puVar13 = PTR_radius_00320ba4;
          puVar12 = PTR_pin_00320b40;
          puVar10 = PTR_bungeeAnchor_00320b0c;
          puVar8 = PTR_DAT_00320944;
          puVar6 = PTR_DAT_00320914;
          if (IVar16 != 0) {
            iVar37 = *(int *)local_36c;
            do {
              uVar23 = 0;
              do {
                if (*(int *)local_36c != iVar37) {
                  _objc_enumerationMutation(IVar15);
                }
                IVar17 = *(ID *)(local_374._4_4_ + uVar23 * 4);
                fVar56 = (float)FUN_0007b54c(*(undefined4 *)(IVar17 + iVar42),
                                             *(undefined4 *)(IVar17 + iVar38),*pfVar29,*pfVar24);
                fVar18 = 20.0;
                if (((*puVar8 & *puVar6) == 0) && (fVar18 = 5.0, *puVar8 != 0 || *puVar6 != 0)) {
                  fVar18 = 10.0;
                }
                if (fVar56 <= *(float *)(*(int *)puVar11 + iVar35) + fVar18) {
                  puVar27 = (undefined4 *)(IVar17 + iVar42);
                  FUN_0007b5ec(&local_37c,*puVar27,*(undefined4 *)(IVar17 + iVar38),uVar63,uVar30,
                               *pfVar29,*pfVar24);
                  *puVar27 = local_37c;
                  *(undefined4 *)(IVar17 + iVar38) = local_378;
                  iVar26 = *(int *)(IVar17 + *(int *)puVar14);
                  if (iVar26 != 0) {
                    iVar41 = *(int *)puVar9;
                    iVar26 = *(int *)(iVar26 + *(int *)puVar10);
                    *(undefined4 *)(iVar26 + iVar41) = *puVar27;
                    *(undefined4 *)(iVar26 + iVar41 + 4) = local_378;
                    iVar31 = *(int *)puVar9;
                    iVar26 = *(int *)(*(int *)(IVar17 + *(int *)puVar14) + *(int *)puVar10);
                    iVar41 = *(int *)puVar12;
                    uVar34 = *(undefined4 *)(iVar31 + iVar26 + 4);
                    *(undefined4 *)(iVar26 + iVar41) = *(undefined4 *)(iVar26 + iVar31);
                    *(undefined4 *)(iVar26 + iVar41 + 4) = uVar34;
                  }
                  if (*(float *)(*(int *)puVar13 + IVar17) != -1.0) {
                    _objc_msgSend(IVar17,op_00);
                  }
                }
                uVar23 = uVar23 + 1;
              } while (uVar23 < IVar16);
              IVar16 = _objc_msgSend(IVar15,op,&local_374,auStack_1e4,0x10);
            } while (IVar16 != 0);
          }
          local_39c = auVar54._0_8_;
          local_394 = auVar54._8_8_;
          IVar16 = *(ID *)(param_1 + iVar36);
          local_38c = local_39c;
          uStack_384 = local_394;
          IVar15 = _objc_msgSend(IVar16,op,&local_39c,auStack_224,0x10);
          puVar12 = PTR_s_updateRotation_00382a1c;
          puVar10 = PTR_sizeInPixels_00320c3c;
          puVar8 = PTR_DAT_00320944;
          puVar6 = PTR_DAT_00320914;
          if (IVar15 != 0) {
            iVar36 = *(int *)local_394;
            do {
              uVar23 = 0;
              do {
                if (*(int *)local_394 != iVar36) {
                  _objc_enumerationMutation(IVar16);
                }
                IVar17 = *(ID *)(local_39c._4_4_ + uVar23 * 4);
                fVar56 = (float)FUN_0007b54c(*(undefined4 *)(IVar17 + iVar42),
                                             *(undefined4 *)(IVar17 + iVar38),*pfVar29,*pfVar24);
                fVar18 = 20.0;
                if (((*puVar8 & *puVar6) == 0) && (fVar18 = 5.0, *puVar8 != 0 || *puVar6 != 0)) {
                  fVar18 = 10.0;
                }
                if (fVar56 <= *(float *)(*(int *)puVar10 + iVar35) + fVar18) {
                  FUN_0007b5ec(&local_3a4,*(undefined4 *)(IVar17 + iVar42),
                               *(undefined4 *)(IVar17 + iVar38),uVar63,uVar30,*pfVar29,*pfVar24);
                  *(undefined4 *)(IVar17 + iVar42) = local_3a4;
                  *(undefined4 *)(IVar17 + iVar38) = local_3a0;
                  pfVar25 = (float *)(iVar21 + IVar17);
                  *pfVar25 = (float)(dVar60 + (double)*pfVar25);
                  _objc_msgSend(IVar17,puVar12);
                }
                uVar23 = uVar23 + 1;
              } while (uVar23 < IVar15);
              IVar15 = _objc_msgSend(IVar16,op,&local_39c,auStack_224,0x10);
            } while (IVar15 != 0);
          }
          local_3c4 = auVar54._0_8_;
          local_3bc = auVar54._8_8_;
          IVar15 = *(ID *)(param_1 + bubbles);
          local_3b4 = local_3c4;
          uStack_3ac = local_3bc;
          IVar16 = _objc_msgSend(IVar15,op,&local_3c4,auStack_264,0x10);
          iVar37 = candyBubbleR;
          iVar21 = candyBubbleL;
          iVar36 = candyBubble;
          puVar10 = PTR_sizeInPixels_00320c3c;
          puVar8 = PTR_DAT_00320944;
          puVar6 = PTR_DAT_00320914;
          uVar34 = extraout_s7;
          uVar39 = extraout_s15;
          uVar40 = extraout_s3_03;
          uVar51 = extraout_s11;
          if (IVar16 != 0) {
            auVar54._0_8_ = DAT_000411f8;
            iVar26 = *(int *)local_3bc;
            do {
              uVar23 = 0;
              do {
                if (*(int *)local_3bc != iVar26) {
                  _objc_enumerationMutation(IVar15);
                }
                iVar41 = *(int *)(local_3c4._4_4_ + uVar23 * 4);
                fVar18 = (float)FUN_0007b54c(*(undefined4 *)(iVar41 + iVar42),
                                             *(undefined4 *)(iVar41 + iVar38),*pfVar29,*pfVar24);
                dVar62 = auVar54._0_8_;
                if (((*puVar8 & *puVar6) == 0) && (dVar62 = 10.0, *puVar8 != 0 || *puVar6 != 0)) {
                  dVar62 = 20.0;
                }
                if (((((double)fVar18 <= (double)*(float *)(*(int *)puVar10 + iVar35) + dVar62) &&
                     (iVar41 != *(int *)(param_1 + iVar36))) &&
                    (iVar41 != *(int *)(param_1 + iVar37))) &&
                   (iVar41 != *(int *)(param_1 + iVar21))) {
                  FUN_0007b5ec(&local_3cc,*(undefined4 *)(iVar41 + iVar42),
                               *(undefined4 *)(iVar41 + iVar38),uVar63,uVar30,*pfVar29,*pfVar24);
                  *(undefined4 *)(iVar41 + iVar42) = local_3cc;
                  *(undefined4 *)(iVar41 + iVar38) = local_3c8;
                }
                uVar23 = uVar23 + 1;
              } while (uVar23 < IVar16);
              IVar16 = _objc_msgSend(IVar15,op,&local_3c4,auStack_264,0x10);
              uVar34 = extraout_s7_00;
              uVar39 = extraout_s15_00;
              uVar40 = extraout_s3_04;
              uVar51 = extraout_s11_00;
            } while (IVar16 != 0);
          }
          iVar36 = target;
          fVar18 = *pfVar29;
          bVar2 = *PTR_DAT_00320944;
          bVar3 = *PTR_DAT_00320914;
          fVar56 = *(float *)(iVar38 + *(int *)(param_1 + target));
          fVar50 = *(float *)(iVar42 + *(int *)(param_1 + target));
          if ((bVar2 & bVar3) == 0) {
            fVar53 = *(float *)(*(int *)PTR_size_00320c38 + iVar35);
            fVar49 = fVar53;
            if (bVar2 != 0 || bVar3 != 0) {
              fVar49 = fVar53 + fVar53;
            }
            fVar52 = *pfVar24;
            fVar4 = fVar53;
            if (bVar2 != 0 || bVar3 != 0) {
              fVar4 = fVar53 + fVar53;
            }
            fVar49 = fVar18 - fVar49;
            fVar5 = fVar53;
            if (bVar2 != 0 || bVar3 != 0) {
              fVar5 = fVar53 + fVar53;
            }
            uVar55 = CONCAT44(uVar40,fVar52 - fVar4);
            uVar57 = CONCAT44(uVar51,fVar5 + fVar5);
            if (bVar2 != 0 || bVar3 != 0) {
              fVar53 = fVar53 + fVar53;
            }
          }
          else {
            fVar53 = *(float *)(*(int *)PTR_size_00320c38 + iVar35) * 4.0;
            fVar52 = *pfVar24;
            fVar49 = fVar18 - fVar53;
            uVar55 = CONCAT44(uVar40,fVar52 - fVar53);
            uVar57 = CONCAT44(uVar51,fVar53 + fVar53);
          }
          uVar44 = FloatVectorAdd(CONCAT44(uVar34,fVar49),uVar57,2);
          uVar57 = FloatVectorAdd(uVar55,CONCAT44(uVar39,fVar53 + fVar53),2);
          if ((fVar56 < (float)uVar57) &&
             ((float)uVar55 <= fVar56 && (fVar49 <= fVar50 && fVar50 < (float)uVar44))) {
            FUN_0007b5ec(&local_3d4,fVar50,fVar56,uVar63,uVar30,fVar18,fVar52);
            *(undefined4 *)(*(int *)(param_1 + iVar36) + iVar42) = local_3d4;
            *(undefined4 *)(*(int *)(param_1 + iVar36) + iVar38) = local_3d0;
          }
          iVar36 = *(int *)puVar7;
          *(int *)(iVar35 + iVar36) = (int)uVar58;
          *(int *)(iVar36 + iVar35 + 4) = (int)uVar59;
          goto LAB_000407d4;
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar15);
      uVar63 = 0x10;
      IVar15 = _objc_msgSend(IVar16,op,&local_344,auStack_1a4,0x10);
      lVar43 = extraout_d0_03;
      lVar46 = extraout_d1_03;
    } while (IVar15 != 0);
  }
  iVar36 = bungees;
  IVar15 = _objc_msgSend(*(ID *)(param_1 + bungees),PTR_s_count_00382254);
  puVar14 = PTR_s_objectAtIndex__00382410;
  puVar13 = PTR_wheelOperating_00320bc0;
  puVar12 = PTR_wheel_00320bbc;
  puVar10 = PTR_moverDragging_00320ba0;
  puVar8 = PTR_moveLength_00320b98;
  puVar7 = PTR_helicopter_00320b7c;
  puVar6 = PTR_heliTouched_00320b78;
  if (0 < (int)IVar15) {
    iVar38 = 0;
    do {
      IVar16 = _objc_msgSend(*(ID *)(param_1 + iVar36),puVar14,iVar38);
      iVar35 = camera;
      puVar11 = PTR_pos_00320b30;
      puVar9 = PTR_y_00320968;
      if (IVar16 != 0) {
        if ((*(char *)(IVar16 + *(int *)puVar12) != '\0') &&
           (*(int *)(IVar16 + *(int *)puVar13) == in_stack_00000000)) {
          puVar27 = (undefined4 *)(*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30);
          uVar57 = FloatVectorAdd(CONCAT44(extraout_s1_01,*puVar27),uVar57,2);
          uVar55 = FloatVectorAdd(CONCAT44(extraout_s3_01,puVar27[1]),uVar55,2);
          _objc_msgSend(IVar16,PTR_s_handleWheelRotate__00382cf8,(int)uVar57,(int)uVar55);
          goto LAB_000407d4;
        }
        if ((*(char *)(IVar16 + *(int *)puVar7) != '\0') &&
           (*(int *)(IVar16 + *(int *)puVar6) == in_stack_00000000)) {
          iVar42 = *(int *)PTR_x_00320964;
          uVar57 = FloatVectorAdd(CONCAT44(extraout_s1_01,
                                           *(undefined4 *)
                                            (*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30))
                                  ,uVar57,2);
          *(int *)(IVar16 + iVar42) = (int)uVar57;
          puVar8 = PTR_pos_00320bdc;
          puVar7 = PTR_rope_00320ba8;
          puVar6 = PTR_bungeeAnchor_00320b0c;
          uVar55 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar57 >> 0x20),
                                           *(undefined4 *)
                                            (*(int *)puVar11 + *(int *)(param_1 + iVar35) + 4)),
                                  uVar55,2);
          *(int *)(*(int *)puVar9 + IVar16) = (int)uVar55;
          iVar36 = *(int *)puVar8;
          iVar38 = *(int *)(*(int *)(IVar16 + *(int *)puVar7) + *(int *)puVar6);
          *(undefined4 *)(iVar38 + iVar36) = *(undefined4 *)(IVar16 + iVar42);
          *(int *)(iVar36 + iVar38 + 4) = (int)uVar55;
          iVar35 = *(int *)puVar8;
          iVar36 = *(int *)(*(int *)(IVar16 + *(int *)puVar7) + *(int *)puVar6);
          iVar38 = *(int *)PTR_pin_00320b40;
          uVar30 = *(undefined4 *)(iVar35 + iVar36 + 4);
          *(undefined4 *)(iVar36 + iVar38) = *(undefined4 *)(iVar36 + iVar35);
          *(undefined4 *)(iVar36 + iVar38 + 4) = uVar30;
          goto LAB_000407d4;
        }
        if ((0.0 < *(float *)(*(int *)puVar8 + IVar16)) &&
           (*(int *)(IVar16 + *(int *)puVar10) == in_stack_00000000)) {
          if (*(char *)(IVar16 + *(int *)PTR_moveVertical_00320b9c) == '\0') {
            uVar55 = FloatVectorAdd(CONCAT44(extraout_s1_01,
                                             *(undefined4 *)
                                              (*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30
                                              )),uVar57,2);
            fVar18 = *(float *)(IVar16 + *(int *)PTR_maxMoveValue_00320b90);
            if ((float)uVar55 < *(float *)(IVar16 + *(int *)PTR_maxMoveValue_00320b90)) {
              fVar18 = (float)uVar55;
            }
            iVar36 = *(int *)PTR_minMoveValue_00320b94;
            ppuVar32 = &PTR_x_00320964;
          }
          else {
            uVar55 = FloatVectorAdd(CONCAT44(extraout_s1_01,
                                             *(undefined4 *)
                                              (*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30
                                              + 4)),uVar55,2);
            fVar18 = *(float *)(IVar16 + *(int *)PTR_maxMoveValue_00320b90);
            if ((float)uVar55 < *(float *)(IVar16 + *(int *)PTR_maxMoveValue_00320b90)) {
              fVar18 = (float)uVar55;
            }
            iVar36 = *(int *)PTR_minMoveValue_00320b94;
            ppuVar32 = &PTR_y_00320968;
          }
          fVar56 = *(float *)(iVar36 + IVar16);
          if (*(float *)(iVar36 + IVar16) < fVar18) {
            fVar56 = fVar18;
          }
          *(float *)(*(int *)*ppuVar32 + IVar16) = fVar56;
          puVar8 = PTR_pos_00320bdc;
          puVar7 = PTR_rope_00320ba8;
          puVar6 = PTR_bungeeAnchor_00320b0c;
          if (*(int *)(IVar16 + *(int *)PTR_rope_00320ba8) != 0) {
            iVar36 = *(int *)(*(int *)(IVar16 + *(int *)PTR_rope_00320ba8) +
                             *(int *)PTR_bungeeAnchor_00320b0c);
            iVar38 = *(int *)PTR_pos_00320bdc;
            uVar30 = *(undefined4 *)(IVar16 + *(int *)PTR_y_00320968);
            *(undefined4 *)(iVar36 + iVar38) = *(undefined4 *)(IVar16 + *(int *)PTR_x_00320964);
            *(undefined4 *)(iVar36 + iVar38 + 4) = uVar30;
            iVar36 = *(int *)(*(int *)(IVar16 + *(int *)puVar7) + *(int *)puVar6);
            iVar38 = *(int *)PTR_pin_00320b40;
            uVar30 = *(undefined4 *)(*(int *)puVar8 + iVar36 + 4);
            *(undefined4 *)(iVar36 + iVar38) = *(undefined4 *)(iVar36 + *(int *)puVar8);
            *(undefined4 *)(iVar36 + iVar38 + 4) = uVar30;
          }
          if (*(float *)(*(int *)PTR_radius_00320ba4 + IVar16) != -1.0) {
            _objc_msgSend(IVar16,PTR_s_reCalcCircle_00382b08);
          }
          goto LAB_000407d4;
        }
      }
      iVar38 = iVar38 + 1;
    } while (iVar38 < (int)IVar15);
  }
  if (*(char *)(param_1 + dragging + in_stack_00000000) == '\0') goto LAB_000407d4;
  iVar35 = param_1 + startPos;
  iVar38 = iVar35 + in_stack_00000000 * 8;
  uVar30 = *(undefined4 *)(iVar35 + in_stack_00000000 * 8);
  uVar39 = *(undefined4 *)(*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30);
  uVar40 = *(undefined4 *)(iVar38 + 4);
  uVar34 = *(undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera) + 4);
  uVar58 = CONCAT44(uVar39,uVar39);
  IVar15 = _objc_msgSend((ID)PTR_FingerCut_00388098,PTR_s_create_00382148,uVar30,uVar34,uVar63);
  uVar44 = FloatVectorAdd(CONCAT44(uVar30,uVar30),uVar58,2);
  uVar47 = FloatVectorAdd(CONCAT44(uVar40,uVar40),CONCAT44(uVar34,uVar34),2);
  uVar57 = FloatVectorAdd(uVar58,uVar57,2);
  puVar27 = (undefined4 *)(FingerCut::start + IVar15);
  *puVar27 = (int)uVar44;
  uVar55 = FloatVectorAdd(CONCAT44(uVar34,uVar34),uVar55,2);
  puVar27[1] = (int)uVar47;
  puVar27 = (undefined4 *)(FingerCut::end + IVar15);
  *puVar27 = (int)uVar57;
  puVar27[1] = (int)uVar55;
  *(undefined4 *)(IVar15 + FingerCut::startSize) = 0x40a00000;
  *(undefined4 *)(IVar15 + FingerCut::endSize) = 0x40a00000;
  puVar6 = PTR_DAT_00320cec;
  *(undefined4 *)(IVar15 + FingerCut::life) = 0x3f800000;
  uVar55 = *(undefined8 *)(puVar6 + 8);
  puVar20 = (undefined8 *)(FingerCut::c + IVar15);
  *puVar20 = *(undefined8 *)puVar6;
  puVar20[1] = uVar55;
  iVar36 = param_1 + fingerCuts;
  _objc_msgSend(*(ID *)(iVar36 + in_stack_00000000 * 4),PTR_s_addObject__00382160);
  local_3f4 = auVar54._0_8_;
  local_3ec = auVar54._8_8_;
  IVar15 = *(ID *)(iVar36 + in_stack_00000000 * 4);
  local_3e4 = local_3f4;
  uStack_3dc = local_3ec;
  IVar16 = _objc_msgSend(IVar15,op,&local_3f4,auStack_2a4,0x10);
  puVar6 = PTR_s_cutWithRazor_OrLine1_Line2_Immed_00382b8c;
  if (IVar16 != 0) {
    iVar36 = 0;
    iVar42 = *(int *)local_3ec;
    VVar45 = extraout_d0_04;
    VVar48 = extraout_d1_04;
    do {
      uVar23 = 0;
      do {
        if (*(int *)local_3ec != iVar42) {
          VVar45.field0_0x0 = (float)_objc_enumerationMutation(IVar15);
          VVar48.field1_0x4 = extraout_s3_02;
          VVar48.field0_0x0 = extraout_s2;
          VVar45.field1_0x4 = extraout_s1_02;
        }
        iVar21 = *(int *)(local_3f4._4_4_ + uVar23 * 4);
        uVar63 = *(undefined4 *)(iVar21 + FingerCut::end);
        uVar30 = *(undefined4 *)(iVar21 + FingerCut::end + 4);
        uVar34 = 0;
        iVar22 = cutWithRazor_OrLine1_Line2_Immediate_
                           (param_1,puVar6,0,VVar45,VVar48,*(bool *)(iVar21 + FingerCut::start));
        uVar23 = uVar23 + 1;
        iVar36 = iVar36 + iVar22;
        VVar45 = extraout_d0_05;
        VVar48 = extraout_d1_05;
      } while (uVar23 < IVar16);
      uVar39 = 0x10;
      IVar16 = _objc_msgSend(IVar15,op,&local_3f4,auStack_2a4,0x10,uVar63,uVar30,uVar34);
      iVar21 = ropesCutAtOnce;
      VVar45 = extraout_d0_06;
      VVar48 = extraout_d1_06;
    } while (IVar16 != 0);
    if (0 < iVar36) {
      *(undefined1 *)(param_1 + freezeCamera) = 0;
      if ((0 < *(int *)(param_1 + iVar21)) && (0.0 < *(float *)(ropeAtOnceTimer + param_1))) {
        iVar36 = iVar36 + *(int *)(param_1 + iVar21);
      }
      *(int *)(param_1 + iVar21) = iVar36;
      iVar36 = ropesCutFromLevelStart;
      *(undefined4 *)(param_1 + ropeAtOnceTimer) = 0x3cf5c28f;
      puVar6 = PTR_DAT_00320ccc;
      iVar42 = *(int *)(param_1 + iVar36);
      *(int *)(param_1 + iVar36) = iVar42 + 1;
      IVar15 = _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_getIntForKey__00382554,
                             *(undefined4 *)puVar6,iVar42,uVar39,uVar63,uVar30,uVar34);
      _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_setInt_forKey__00382610,IVar15 + 1,
                    *(undefined4 *)puVar6);
      puVar7 = PTR_CTRRootController_00387f6c;
      puVar6 = PTR__OBJC_CLASS___NSString_00387f00;
      if (IVar15 + 1 == 100) {
        IVar16 = CTRResourceMgr::getString_
                           ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
        IVar16 = NSString::stringWithFormat_
                           ((ID)puVar6,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__RopeCutter_,
                            IVar16);
        CTRRootController::postAchievement_Name_
                  ((ID)puVar7,PTR_s_postAchievement_Name__00382670,0x32f568,IVar16);
      }
      puVar7 = PTR_CTRRootController_00387f6c;
      puVar6 = PTR__OBJC_CLASS___NSString_00387f00;
      if (*(int *)(param_1 + iVar21) - 3U < 2) {
        IVar16 = CTRResourceMgr::getString_
                           ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
        IVar16 = NSString::stringWithFormat_
                           ((ID)puVar6,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__QuickFinger_,
                            IVar16);
        CTRRootController::postAchievement_Name_
                  ((ID)puVar7,PTR_s_postAchievement_Name__00382670,0x32f588,IVar16);
      }
      else if (4 < *(int *)(param_1 + iVar21)) {
        IVar16 = CTRResourceMgr::getString_
                           ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
        IVar16 = NSString::stringWithFormat_
                           ((ID)puVar6,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__MasterFinger_,
                            IVar16);
        CTRRootController::postAchievement_Name_
                  ((ID)puVar7,PTR_s_postAchievement_Name__00382670,0x32f5a8,IVar16);
      }
      puVar7 = PTR_CTRRootController_00387f6c;
      puVar6 = PTR__OBJC_CLASS___NSString_00387f00;
      if (IVar15 == 1999) {
        IVar15 = CTRResourceMgr::getString_
                           ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
        IVar15 = NSString::stringWithFormat_
                           ((ID)puVar6,PTR_s_stringWithFormat__003822e8,&cf_____,
                            &cf__UltimateRopeCutter_,IVar15);
        pcVar33 = &cf_1058248892;
      }
      else {
        if (IVar15 != 799) goto LAB_000415a2;
        IVar15 = CTRResourceMgr::getString_
                           ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
        IVar15 = NSString::stringWithFormat_
                           ((ID)puVar6,PTR_s_stringWithFormat__003822e8,&cf_____,
                            &cf__RopeCutterManiac_,IVar15);
        pcVar33 = &cf_681457931;
      }
      CTRRootController::postAchievement_Name_
                ((ID)puVar7,PTR_s_postAchievement_Name__00382670,(ID)pcVar33,IVar15);
    }
  }
LAB_000415a2:
  iVar36 = prevStartPos + param_1;
  uVar30 = *(undefined4 *)(iVar38 + 4);
  *(undefined4 *)(iVar36 + in_stack_00000000 * 8) = *(undefined4 *)(iVar35 + in_stack_00000000 * 8);
  *(undefined4 *)(iVar36 + in_stack_00000000 * 8 + 4) = uVar30;
  *(int *)(iVar35 + in_stack_00000000 * 8) = param_5;
  *(undefined4 *)(iVar38 + 4) = in_r3;
LAB_000407d4:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameScene activateSuperpowers] @ 0x416f5 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::activateSuperpowers(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  undefined1 auVar6 [16];
  undefined1 auVar7 [20];
  undefined1 auVar8 [20];
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *op;
  undefined *op_00;
  char cVar13;
  ID IVar14;
  int iVar15;
  ID IVar16;
  int iVar17;
  int iVar18;
  float fVar19;
  ID IVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  int iVar24;
  uint uVar25;
  int iVar26;
  ID IVar27;
  int iVar28;
  undefined4 uVar29;
  int *piVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  uint local_304;
  undefined4 local_2f0;
  int iStack_2ec;
  int *local_2e8;
  undefined4 uStack_2e4;
  undefined4 local_2e0;
  int iStack_2dc;
  int *piStack_2d8;
  undefined4 uStack_2d4;
  undefined4 local_2d0;
  int iStack_2cc;
  int *local_2c8;
  undefined4 uStack_2c4;
  undefined4 local_2c0;
  int iStack_2bc;
  int *piStack_2b8;
  undefined4 uStack_2b4;
  undefined4 local_2b0;
  int iStack_2ac;
  int *local_2a8;
  undefined4 uStack_2a4;
  undefined4 local_2a0;
  int iStack_29c;
  int *piStack_298;
  undefined4 uStack_294;
  undefined4 local_290;
  int iStack_28c;
  int *local_288;
  undefined4 uStack_284;
  undefined4 local_280;
  int iStack_27c;
  int *piStack_278;
  undefined4 uStack_274;
  undefined4 local_270;
  int iStack_26c;
  int *local_268;
  undefined4 uStack_264;
  undefined4 local_260;
  int iStack_25c;
  int *piStack_258;
  undefined4 uStack_254;
  undefined4 local_250;
  int iStack_24c;
  int *local_248;
  undefined4 uStack_244;
  undefined4 local_240;
  int iStack_23c;
  int *piStack_238;
  undefined4 uStack_234;
  undefined4 local_230;
  int iStack_22c;
  int *local_228;
  undefined4 uStack_224;
  undefined4 local_220;
  int iStack_21c;
  int *piStack_218;
  undefined4 uStack_214;
  undefined8 local_210;
  undefined4 local_208;
  undefined4 uStack_204;
  undefined4 uStack_200;
  undefined4 uStack_1fc;
  undefined4 uStack_1f8;
  undefined1 auStack_1f4 [64];
  undefined1 auStack_1b4 [64];
  undefined1 auStack_174 [64];
  undefined1 auStack_134 [64];
  undefined1 auStack_f4 [64];
  undefined1 auStack_b4 [64];
  undefined1 auStack_74 [64];
  int local_34;
  
  iVar28 = activeSuperPower;
  iVar24 = decalsLayer;
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(int *)(param_1 + activeSuperPower) != 0) {
    IVar14 = _objc_msgSend(*(ID *)(param_1 + decalsLayer),PTR_s_getChildWithName__00382258,&cf_dim);
    if (IVar14 == 0) {
      IVar14 = _objc_msgSend((ID)PTR_RectangleElement_00387f9c,PTR_s_create_00382148);
      BaseElement::setName_(IVar14,PTR_s_setName__00382298,0x32f608);
      iVar15 = *(int *)PTR_width_00320960;
      *(undefined4 *)(IVar14 + *(int *)PTR_blendingMode_003209b0) = 0;
      puVar10 = PTR_color_003209b4;
      puVar9 = PTR_height_0032094c;
      *(undefined4 *)(iVar15 + IVar14) = *(undefined4 *)(mapWidth + param_1);
      puVar11 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
      iVar15 = *(int *)puVar10;
      iVar26 = IVar14 + iVar15;
      *(undefined4 *)(IVar14 + *(int *)puVar9) = *(undefined4 *)(mapHeight + param_1);
      *(undefined4 *)(IVar14 + iVar15) = 0x3e34b4b5;
      *(undefined4 *)(iVar26 + 4) = 0x3c008081;
      *(undefined4 *)(iVar26 + 8) = 0x3e2cacad;
      *(undefined4 *)(iVar26 + 0xc) = 0x3e4ccccd;
      IVar16 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar11,2);
      puVar9 = PTR_s_addKeyFrame__00382310;
      auVar6 = *(undefined1 (*) [16])PTR_DAT_00320990;
      KVar1.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)PTR_DAT_00320990;
      KVar1.field2_0x8 = 1;
      KVar1.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(PTR_DAT_00320990 + 4);
      KVar1.field3_0xc.field4.field0_0x0.field2_0x8 = (float)*(undefined4 *)(PTR_DAT_00320990 + 8);
      KVar1.field3_0xc.field4.field0_0x0.field3_0xc = (float)*(undefined4 *)(PTR_DAT_00320990 + 0xc)
      ;
      KVar1.field0_0x0 = 0.0;
      KVar1.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar16,PTR_s_addKeyFrame__00382310,KVar1);
      auVar7._4_4_ = *(undefined4 *)(iVar26 + 4);
      auVar7._0_4_ = *(undefined4 *)(IVar14 + iVar15);
      auVar7._8_4_ = *(undefined4 *)(iVar26 + 8);
      auVar7._12_4_ = *(undefined4 *)(iVar26 + 0xc);
      auVar7._16_4_ = 0;
      KVar2.field2_0x8 = SUB204(auVar7 << 0x20,0);
      KVar2.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar7 << 0x20,4);
      KVar2.field0_0x0 = 0.3;
      KVar2.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar16,puVar9,KVar2);
      puVar10 = PTR_s_addTimeline__00382314;
      BaseElement::addTimeline_(IVar14,PTR_s_addTimeline__00382314,IVar16);
      IVar16 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar11,2);
      KVar3.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)(IVar14 + iVar15);
      KVar3.field2_0x8 = 1;
      KVar3.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(iVar26 + 4);
      KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = (float)*(undefined4 *)(iVar26 + 8);
      KVar3.field3_0xc.field4.field0_0x0.field3_0xc = (float)*(undefined4 *)(iVar26 + 0xc);
      KVar3.field0_0x0 = 0.0;
      KVar3.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar16,puVar9,KVar3);
      auVar8._16_4_ = 0;
      auVar8._0_16_ = auVar6;
      KVar4.field2_0x8 = SUB204(auVar8 << 0x20,0);
      KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar8 << 0x20,4);
      KVar4.field0_0x0 = 0.3;
      KVar4.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar16,puVar9,KVar4);
      FUN_00086f30(&local_210,IVar14,*(undefined4 *)PTR_DAT_00320ab0,0,0,0x3e99999a);
      KVar5.field3_0xc.field0.field0_0x0 = (float)uStack_204;
      KVar5.field2_0x8 = local_208;
      KVar5.field3_0xc.field0.field1_0x4 = (float)uStack_200;
      KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uStack_1fc;
      KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)uStack_1f8;
      KVar5.field0_0x0 = (float)(undefined4)local_210;
      KVar5.field1_0x4 = local_210._4_4_;
      Timeline::addKeyFrame_(IVar16,puVar9,KVar5);
      BaseElement::addTimeline_(IVar14,puVar10,IVar16);
      _objc_msgSend(*(ID *)(param_1 + iVar24),PTR_s_addChild__00382194,IVar14);
    }
    iVar26 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(IVar14 + iVar26) = 1;
    op = PTR_s_playTimeline__00382318;
    BaseElement::playTimeline_(IVar14,PTR_s_playTimeline__00382318,0);
    puVar12 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    uVar29 = 0;
    iVar24 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    piVar30 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uVar31 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_220 = 0;
    local_230 = 0;
    IVar14 = *(ID *)(param_1 + hiddenElements);
    iStack_22c = iVar24;
    local_228 = piVar30;
    uStack_224 = uVar31;
    iStack_21c = iVar24;
    piStack_218 = piVar30;
    uStack_214 = uVar31;
    IVar16 = _objc_msgSend(IVar14,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_230,
                           auStack_74,0x10);
    iVar15 = candy;
    op_00 = PTR_s_showBlueStar_00382bc8;
    puVar11 = PTR_pos_00320bdc;
    puVar10 = PTR_radius_00320bc4;
    puVar9 = PTR_matPoint_00320ad8;
    if (IVar16 != 0) {
      iVar17 = *(int *)PTR_y_00320968;
      iVar21 = *local_228;
      iVar18 = *(int *)PTR_x_00320964;
      do {
        uVar23 = 0;
        do {
          if (*local_228 != iVar21) {
            _objc_enumerationMutation(IVar14);
          }
          IVar27 = *(ID *)(iStack_22c + uVar23 * 4);
          iVar22 = *(int *)(*(int *)(param_1 + iVar15) + *(int *)puVar9);
          fVar19 = (float)FUN_0007b54c(*(undefined4 *)(iVar22 + *(int *)puVar11),
                                       *(undefined4 *)(iVar22 + *(int *)puVar11 + 4),
                                       *(undefined4 *)(IVar27 + iVar18),
                                       *(undefined4 *)(IVar27 + iVar17));
          if ((fVar19 <= *(float *)(*(int *)puVar10 + IVar27)) && (*(int *)(param_1 + iVar28) != 0))
          {
            _objc_msgSend(IVar27,op_00);
          }
          uVar23 = uVar23 + 1;
        } while (uVar23 < IVar16);
        IVar16 = _objc_msgSend(IVar14,puVar12,&local_230,auStack_74,0x10);
      } while (IVar16 != 0);
    }
    *(undefined1 *)(*(int *)(param_1 + target) + iVar26) = 0;
    iVar28 = targetex;
    *(undefined1 *)(*(int *)(param_1 + targetex) + iVar26) = 1;
    _objc_msgSend(*(ID *)(param_1 + iVar28),op,0);
    if (*(char *)(param_1 + nightLevel) != '\0') {
      *(undefined1 *)(*(int *)(param_1 + zz1) + iVar26) = 0;
      *(undefined1 *)(*(int *)(param_1 + zz2) + iVar26) = 0;
      IVar16 = *(ID *)(param_1 + lightBulbs);
      local_250 = uVar29;
      iStack_24c = iVar24;
      local_248 = piVar30;
      uStack_244 = uVar31;
      local_240 = uVar29;
      iStack_23c = iVar24;
      piStack_238 = piVar30;
      uStack_234 = uVar31;
      IVar14 = _objc_msgSend(IVar16,puVar12,&local_250,auStack_b4,0x10);
      puVar9 = PTR_light_00320bc8;
      if (IVar14 != 0) {
        iVar28 = *local_248;
        do {
          uVar23 = 0;
          do {
            if (*local_248 != iVar28) {
              _objc_enumerationMutation(IVar16);
            }
            iVar15 = uVar23 * 4;
            uVar23 = uVar23 + 1;
            *(undefined1 *)(*(int *)(*(int *)(iStack_24c + iVar15) + *(int *)puVar9) + iVar26) = 0;
          } while (uVar23 < IVar14);
          IVar14 = _objc_msgSend(IVar16,puVar12,&local_250,auStack_b4,0x10);
        } while (IVar14 != 0);
      }
      IVar16 = *(ID *)(param_1 + stars);
      uVar32 = 0x10;
      local_270 = uVar29;
      iStack_26c = iVar24;
      local_268 = piVar30;
      uStack_264 = uVar31;
      local_260 = uVar29;
      iStack_25c = iVar24;
      piStack_258 = piVar30;
      uStack_254 = uVar31;
      IVar14 = _objc_msgSend(IVar16,puVar12,&local_270,auStack_f4,0x10);
      puVar9 = PTR_s_setState_withEffect__003829fc;
      if (IVar14 != 0) {
        iVar24 = *local_268;
        do {
          uVar23 = 0;
          do {
            if (*local_268 != iVar24) {
              _objc_enumerationMutation(IVar16);
            }
            _objc_msgSend(*(ID *)(iStack_26c + uVar23 * 4),puVar9,0,1,uVar32);
            uVar23 = uVar23 + 1;
          } while (uVar23 < IVar14);
          uVar32 = 0x10;
          IVar14 = _objc_msgSend(IVar16,puVar12,&local_270,auStack_f4,0x10);
        } while (IVar14 != 0);
      }
    }
  }
  puVar9 = PTR_s_showBoundsAnimation_00382cfc;
  *(undefined1 *)(param_1 + superpowerUsed) = 1;
  showBoundsAnimation(param_1,puVar9);
  IVar14 = Application::sharedRootController
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar14 = _objc_msgSend(IVar14,PTR_s_getMap_003829d0);
  if (IVar14 == 0) {
    FUN_0006462c(&cf_mapnotfound,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m",
                 0x1941,"-[GameScene activateSuperpowers]");
  }
  puVar11 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  puVar9 = PTR_childs_00320aa0;
  uVar29 = 0;
  iVar24 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar30 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar31 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_280 = 0;
  local_290 = 0;
  IVar14 = *(ID *)(IVar14 + *(int *)PTR_childs_00320aa0);
  iStack_28c = iVar24;
  local_288 = piVar30;
  uStack_284 = uVar31;
  iStack_27c = iVar24;
  piStack_278 = piVar30;
  uStack_274 = uVar31;
  local_304 = _objc_msgSend(IVar14,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_290,
                            auStack_134,0x10);
  puVar12 = PTR_s_isEqualToString__00382170;
  puVar10 = PTR_name_00320aa8;
  if (local_304 == 0) {
    iVar28 = 0;
  }
  else {
    iVar28 = 0;
    iVar15 = *local_288;
    do {
      uVar23 = 0;
      do {
        if (*local_288 != iVar15) {
          _objc_enumerationMutation(IVar14);
        }
        IVar27 = *(ID *)(*(int *)(iStack_28c + uVar23 * 4) + *(int *)puVar9);
        local_2b0 = uVar29;
        iStack_2ac = iVar24;
        local_2a8 = piVar30;
        uStack_2a4 = uVar31;
        local_2a0 = uVar29;
        iStack_29c = iVar24;
        piStack_298 = piVar30;
        uStack_294 = uVar31;
        IVar16 = _objc_msgSend(IVar27,puVar11,&local_2b0,auStack_174,0x10);
        if (IVar16 != 0) {
          iVar26 = *local_2a8;
          do {
            uVar25 = 0;
            do {
              if (*local_2a8 != iVar26) {
                _objc_enumerationMutation(IVar27);
              }
              iVar17 = *(int *)(iStack_2ac + uVar25 * 4);
              IVar20 = _objc_msgSend(*(ID *)(iVar17 + *(int *)puVar10),puVar12,&cf_spike1);
              if (((((IVar20 & 0xff) == 0) &&
                   (IVar20 = _objc_msgSend(*(ID *)(iVar17 + *(int *)puVar10),puVar12,&cf_spike2),
                   (IVar20 & 0xff) == 0)) &&
                  (IVar20 = _objc_msgSend(*(ID *)(iVar17 + *(int *)puVar10),puVar12,&cf_spike3),
                  (IVar20 & 0xff) == 0)) &&
                 (IVar20 = _objc_msgSend(*(ID *)(iVar17 + *(int *)puVar10),puVar12,&cf_spike4),
                 (IVar20 & 0xff) == 0)) {
                IVar20 = _objc_msgSend(*(ID *)(iVar17 + *(int *)puVar10),puVar12,&cf_electro);
                if ((IVar20 & 0xff) != 0) {
                  iVar28 = iVar28 + 1;
                }
              }
              else {
                iVar28 = iVar28 + 1;
              }
              uVar25 = uVar25 + 1;
            } while (uVar25 < IVar16);
            IVar16 = _objc_msgSend(IVar27,puVar11,&local_2b0,auStack_174,0x10);
          } while (IVar16 != 0);
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < local_304);
      local_304 = _objc_msgSend(IVar14,puVar11,&local_290,auStack_134,0x10);
    } while (local_304 != 0);
  }
  IVar14 = *(ID *)(param_1 + spikes);
  uVar32 = 1;
  if (iVar28 < 10) {
    uVar32 = 3;
  }
  local_2d0 = uVar29;
  iStack_2cc = iVar24;
  local_2c8 = piVar30;
  uStack_2c4 = uVar31;
  local_2c0 = uVar29;
  iStack_2bc = iVar24;
  piStack_2b8 = piVar30;
  uStack_2b4 = uVar31;
  IVar16 = _objc_msgSend(IVar14,puVar11,&local_2d0,auStack_1b4,0x10);
  puVar12 = PTR_s_playBoundsAnim__00382d00;
  puVar10 = PTR_electroOn_00320c68;
  puVar9 = PTR_electro_00320c64;
  if (IVar16 != 0) {
    iVar28 = *local_2c8;
    do {
      uVar23 = 0;
      do {
        if (*local_2c8 != iVar28) {
          _objc_enumerationMutation(IVar14);
        }
        IVar27 = *(ID *)(iStack_2cc + uVar23 * 4);
        if ((*(char *)(IVar27 + *(int *)puVar9) == '\0') ||
           (*(char *)(IVar27 + *(int *)puVar10) != '\0')) {
          _objc_msgSend(IVar27,puVar12,uVar32);
        }
        uVar23 = uVar23 + 1;
      } while (uVar23 < IVar16);
      IVar16 = _objc_msgSend(IVar14,puVar11,&local_2d0,auStack_1b4,0x10);
    } while (IVar16 != 0);
  }
  showAntimagnetAnimation(param_1,PTR_s_showAntimagnetAnimation_00382d04);
  cVar13 = CTRPreferences::setTipShownFlagForPower_
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_setTipShownFlagForPower__00382d08,4);
  if (cVar13 == '\0') {
    IVar16 = *(ID *)(param_1 + superpowerTip);
    IVar14 = CTRResourceMgr::getString_
                       ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0090);
    _objc_msgSend(IVar16,PTR_s_showWithMessage__00382638,IVar14);
  }
  IVar14 = *(ID *)(param_1 + bungees);
  local_2f0 = uVar29;
  iStack_2ec = iVar24;
  local_2e8 = piVar30;
  uStack_2e4 = uVar31;
  local_2e0 = uVar29;
  iStack_2dc = iVar24;
  piStack_2d8 = piVar30;
  uStack_2d4 = uVar31;
  IVar16 = _objc_msgSend(IVar14,puVar11,&local_2f0,auStack_1f4,0x10);
  puVar10 = PTR_spiderActive_00320bb4;
  puVar9 = PTR_hasSpider_00320b74;
  if (IVar16 != 0) {
    iVar24 = *local_2e8;
    do {
      uVar23 = 0;
      do {
        if (*local_2e8 != iVar24) {
          _objc_enumerationMutation(IVar14);
        }
        iVar28 = *(int *)(iStack_2ec + uVar23 * 4);
        uVar23 = uVar23 + 1;
        *(undefined1 *)(iVar28 + *(int *)puVar10) = 0;
        *(undefined1 *)(iVar28 + *(int *)puVar9) = 0;
      } while (uVar23 < IVar16);
      IVar16 = _objc_msgSend(IVar14,puVar11,&local_2f0,auStack_1f4,0x10);
    } while (IVar16 != 0);
  }
  iVar24 = boxGaps;
  IVar14 = _objc_msgSend(*(ID *)(param_1 + boxGaps),PTR_s_isHoldingCandy_00382b00);
  if (IVar14 == 1) {
    _objc_msgSend(*(ID *)(param_1 + iVar24),PTR_s_releaseCandy_00382ba4);
  }
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x55);
  iVar24 = gameSceneDelegate;
  puVar9 = PTR_s_activateSuperpowers_00382d0c;
  if ((*(ID *)(param_1 + gameSceneDelegate) != 0) &&
     (IVar14 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_respondsToSelector__00382ad8
                             ,PTR_s_activateSuperpowers_00382d0c), (IVar14 & 0xff) != 0)) {
    _objc_msgSend(*(ID *)(param_1 + iVar24),puVar9);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene deactivateSuperpowers] @ 0x4213d =====

/* Function Stack Size: 0x8 bytes */

void GameScene::deactivateSuperpowers(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *puVar1;
  ID IVar2;
  u_int32_t uVar3;
  ID IVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  int *piVar9;
  undefined4 uVar10;
  undefined4 local_f4;
  int iStack_f0;
  int *local_ec;
  undefined4 uStack_e8;
  undefined4 local_e4;
  int iStack_e0;
  int *piStack_dc;
  undefined4 uStack_d8;
  undefined4 local_d4;
  int iStack_d0;
  int *local_cc;
  undefined4 uStack_c8;
  undefined4 local_c4;
  int iStack_c0;
  int *piStack_bc;
  undefined4 uStack_b8;
  undefined1 auStack_b4 [64];
  undefined1 auStack_74 [64];
  int local_34;
  
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  hideBoundsAnimation(param_1,PTR_s_hideBoundsAnimation_00382d10);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar8 = 0;
  iVar5 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar9 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar10 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_c4 = 0;
  local_d4 = 0;
  IVar4 = *(ID *)(param_1 + spikes);
  iStack_d0 = iVar5;
  local_cc = piVar9;
  uStack_c8 = uVar10;
  iStack_c0 = iVar5;
  piStack_bc = piVar9;
  uStack_b8 = uVar10;
  IVar2 = _objc_msgSend(IVar4,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_d4,auStack_74,
                        0x10);
  puVar1 = PTR_s_stopBoundsAnim_00382d14;
  if (IVar2 != 0) {
    iVar6 = *local_cc;
    do {
      uVar7 = 0;
      do {
        if (*local_cc != iVar6) {
          _objc_enumerationMutation(IVar4);
        }
        _objc_msgSend(*(ID *)(iStack_d0 + uVar7 * 4),puVar1);
        uVar7 = uVar7 + 1;
      } while (uVar7 < IVar2);
      IVar2 = _objc_msgSend(IVar4,op,&local_d4,auStack_74,0x10);
    } while (IVar2 != 0);
  }
  hideAntimagnetAnimation(param_1,PTR_s_hideAntimagnetAnimation_00382d18);
  iVar6 = gameSceneDelegate;
  puVar1 = PTR_s_deactivateSuperpowers_003825e4;
  if ((*(ID *)(param_1 + gameSceneDelegate) != 0) &&
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_respondsToSelector__00382ad8,
                            PTR_s_deactivateSuperpowers_003825e4), (IVar2 & 0xff) != 0)) {
    _objc_msgSend(*(ID *)(param_1 + iVar6),puVar1);
  }
  if (*(int *)(param_1 + activeSuperPower) == 0) {
    IVar2 = _objc_msgSend(*(ID *)(param_1 + decalsLayer),PTR_s_getChildWithName__00382258,&cf_dim);
    _objc_msgSend(IVar2,PTR_s_playTimeline__00382318,1);
    IVar4 = *(ID *)(param_1 + hiddenElements);
    local_f4 = uVar8;
    iStack_f0 = iVar5;
    local_ec = piVar9;
    uStack_e8 = uVar10;
    local_e4 = uVar8;
    iStack_e0 = iVar5;
    piStack_dc = piVar9;
    uStack_d8 = uVar10;
    IVar2 = _objc_msgSend(IVar4,op,&local_f4,auStack_b4,0x10);
    puVar1 = PTR_s_hideBlueStar_00382bcc;
    if (IVar2 != 0) {
      iVar5 = *local_ec;
      do {
        uVar7 = 0;
        do {
          if (*local_ec != iVar5) {
            _objc_enumerationMutation(IVar4);
          }
          _objc_msgSend(*(ID *)(iStack_f0 + uVar7 * 4),puVar1);
          uVar7 = uVar7 + 1;
        } while (uVar7 < IVar2);
        IVar2 = _objc_msgSend(IVar4,op,&local_f4,auStack_b4,0x10);
      } while (IVar2 != 0);
    }
    IVar2 = _objc_msgSend(*(ID *)(param_1 + target),PTR_s_getCurrentTimelineIndex_00382b4c);
    if (IVar2 != 7) {
      *(undefined4 *)(param_1 + blinkTimer) = 3;
      uVar3 = _arc4random();
      *(u_int32_t *)(param_1 + idlesTimer) = (uVar3 & 0xf) + 5;
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene toggleSuperpowers] @ 0x423a1 =====

/* Function Stack Size: 0x8 bytes */

char GameScene::toggleSuperpowers(ID param_1,SEL param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  undefined **ppuVar7;
  int *piVar8;
  int iVar9;
  undefined4 uVar10;
  float *pfVar11;
  double dVar12;
  double dVar13;
  
  iVar5 = activeSuperPower;
  iVar4 = twoParts;
  if (*(int *)(param_1 + activeSuperPower) == 0) {
    if (*(int *)(param_1 + twoParts) == 2) {
      piVar8 = &noCandy;
LAB_00042410:
      if ((*(char *)(param_1 + *piVar8) == '\0') &&
         ((iVar9 = CTRPreferences::getSuperpowersCount
                             ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowersCount_00382548),
          0 < (int)iVar9 ||
          (cVar6 = CTRPreferences::isUnlimitedSuperpowersEnabled
                             ((ID)PTR_CTRPreferences_00387f18,
                              PTR_s_isUnlimitedSuperpowersEnabled_00382540), cVar6 != '\0')))) {
        if (*(int *)(param_1 + iVar4) == 2) {
          if (*(char *)(param_1 + noCandy) != '\0') {
LAB_00042702:
            uVar10 = 5;
            ppuVar7 = &PTR_s_activateSuperpowers_00382d0c;
            goto LAB_000423c6;
          }
          piVar8 = &candy;
LAB_000425de:
          pfVar11 = (float *)(*(int *)(*(int *)(param_1 + *piVar8) + *(int *)PTR_matPoint_00320ad8)
                             + *(int *)PTR_pos_00320bdc);
          bVar1 = *PTR_DAT_00320914;
          dVar12 = (double)*pfVar11;
          bVar2 = *PTR_DAT_00320944;
          bVar3 = bVar2 & bVar1;
          if (bVar3 == 0) {
            dVar13 = 15.0;
            if (bVar2 != 0 || bVar1 != 0) {
              dVar13 = 30.0;
            }
          }
          else {
            dVar13 = DAT_00042710;
          }
          if (dVar13 <= dVar12) {
            if (bVar3 == 0) {
              dVar13 = 15.0;
              if (bVar2 != 0 || bVar1 != 0) {
                dVar13 = 30.0;
              }
            }
            else {
              dVar13 = DAT_00042710;
            }
            if (dVar12 <= (double)*(float *)(mapWidth + param_1) - dVar13) {
              dVar12 = (double)pfVar11[1];
              if (bVar3 == 0) {
                dVar13 = 15.0;
                if (bVar2 != 0 || bVar1 != 0) {
                  dVar13 = 30.0;
                }
              }
              else {
                dVar13 = DAT_00042710;
              }
              if (dVar13 <= dVar12) {
                if (bVar3 == 0) {
                  dVar13 = 15.0;
                  if (bVar1 != 0 || bVar2 != 0) {
                    dVar13 = 30.0;
                  }
                }
                else {
                  dVar13 = DAT_00042710;
                }
                if (dVar12 <= (double)*(float *)(mapHeight + param_1) - dVar13) goto LAB_00042702;
              }
            }
          }
        }
        else {
          if (*(char *)(param_1 + noCandyL) != '\0') {
LAB_000425c0:
            if (*(char *)(param_1 + noCandyR) == '\0') {
              piVar8 = &candyR;
              goto LAB_000425de;
            }
            goto LAB_00042702;
          }
          pfVar11 = (float *)(*(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8) +
                             *(int *)PTR_pos_00320bdc);
          bVar1 = *PTR_DAT_00320914;
          dVar12 = (double)*pfVar11;
          bVar2 = *PTR_DAT_00320944;
          bVar3 = bVar2 & bVar1;
          if (bVar3 == 0) {
            dVar13 = 15.0;
            if (bVar2 != 0 || bVar1 != 0) {
              dVar13 = 30.0;
            }
          }
          else {
            dVar13 = DAT_00042710;
          }
          if (dVar13 <= dVar12) {
            if (bVar3 == 0) {
              dVar13 = 15.0;
              if (bVar2 != 0 || bVar1 != 0) {
                dVar13 = 30.0;
              }
            }
            else {
              dVar13 = DAT_00042710;
            }
            if (dVar12 <= (double)*(float *)(mapWidth + param_1) - dVar13) {
              dVar12 = (double)pfVar11[1];
              if (bVar3 == 0) {
                dVar13 = 15.0;
                if (bVar2 != 0 || bVar1 != 0) {
                  dVar13 = 30.0;
                }
              }
              else {
                dVar13 = DAT_00042710;
              }
              if (dVar13 <= dVar12) {
                if (bVar3 == 0) {
                  dVar13 = 15.0;
                  if (bVar1 != 0 || bVar2 != 0) {
                    dVar13 = 30.0;
                  }
                }
                else {
                  dVar13 = DAT_00042710;
                }
                if (dVar12 <= (double)*(float *)(mapHeight + param_1) - dVar13) goto LAB_000425c0;
              }
            }
          }
        }
      }
    }
    else if (*(char *)(param_1 + noCandyL) == '\0') {
      piVar8 = &noCandyR;
      goto LAB_00042410;
    }
    cVar6 = '\0';
  }
  else {
    uVar10 = 0;
    ppuVar7 = &PTR_s_deactivateSuperpowers_003825e4;
LAB_000423c6:
    *(undefined4 *)(param_1 + iVar5) = uVar10;
    activateSuperpowers(param_1,*ppuVar7);
    cVar6 = '\x01';
  }
  return cVar6;
}



// ===== -[GameScene disableSuperpowerButton] @ 0x42719 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::disableSuperpowerButton(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  
  iVar1 = gameSceneDelegate;
  op = PTR_s_getSuperpowerButton_00382664;
  if (*(ID *)(param_1 + gameSceneDelegate) == 0) {
    return;
  }
  IVar2 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_respondsToSelector__00382ad8,
                        PTR_s_getSuperpowerButton_00382664);
  if ((IVar2 & 0xff) == 0) {
    return;
  }
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),op);
  _objc_msgSend(IVar2,PTR_s_toggle_0038274c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_onButtonPressed__00382720,2);
  return;
}



// ===== -[GameScene disableAllSuperpowers] @ 0x42789 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::disableAllSuperpowers(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  
  stopTargetExAnims(param_1,PTR_s_stopTargetExAnims_00382c60);
  iVar2 = activeSuperPower;
  puVar1 = PTR_s_disableSuperpowerButton_00382d1c;
  iVar3 = 3;
  do {
    if (*(int *)(param_1 + iVar2) != 0) {
      disableSuperpowerButton(param_1,puVar1);
    }
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}



// ===== -[GameScene tryToToggleSuperpowers] @ 0x427d9 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::tryToToggleSuperpowers(ID param_1,SEL param_2)

{
  char cVar1;
  ID IVar2;
  
  cVar1 = toggleSuperpowers(param_1,PTR_s_toggleSuperpowers_00382d20);
  if (cVar1 == '\0') {
    IVar2 = _objc_msgSend(*(ID *)(param_1 + gameSceneDelegate),PTR_s_getSuperpowerButton_00382664);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar2,PTR_s_toggle_0038274c);
    return;
  }
  return;
}



// ===== -[GameScene onButtonPressed:] @ 0x4282d =====

/* Function Stack Size: 0xc bytes */

void GameScene::onButtonPressed_(ID param_1,SEL param_2,int param_3)

{
  undefined *op;
  undefined *op_00;
  int iVar1;
  ID self;
  ID IVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  if (param_3 == 2) {
    tryToToggleSuperpowers(param_1,PTR_s_tryToToggleSuperpowers_00382d24);
    if (*(char *)(param_1 + forceSpUsing) != '\0') {
      if (*(int *)PTR____stack_chk_guard_003208fc == local_24) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int)&DAT_00287634 + DAT_00287634))
                  (param_1,PTR_s_unlockForceSPUsingMode_00382d28);
        return;
      }
      goto LAB_000429ea;
    }
  }
  else if (param_3 == 0) {
    if (*(float *)(PTR_DAT_00320cdc + 4) == DAT_000429f0) {
      *(undefined4 *)(PTR_DAT_00320cdc + 4) = 0xc4440000;
      *(undefined1 *)(param_1 + gravityNormal) = 0;
      iVar3 = 0x4a;
    }
    else {
      *(undefined4 *)(PTR_DAT_00320cdc + 4) = 0x44440000;
      *(undefined1 *)(param_1 + gravityNormal) = 1;
      iVar3 = 0x49;
    }
    CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,iVar3);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_74 = 0;
    local_84 = 0;
    self = *(ID *)(param_1 + earthAnims);
    iStack_70 = iStack_80;
    piStack_6c = local_7c;
    uStack_68 = uStack_78;
    IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                          0x10);
    iVar1 = gravityNormal;
    op_00 = PTR_s_playTimeline__00382318;
    if (IVar2 != 0) {
      iVar4 = *local_7c;
      do {
        uVar5 = 0;
        do {
          if (*local_7c != iVar4) {
            _objc_enumerationMutation(self);
          }
          _objc_msgSend(*(ID *)(iStack_80 + uVar5 * 4),op_00,
                        (uint)(*(char *)(param_1 + iVar1) == '\0'));
          uVar5 = uVar5 + 1;
        } while (uVar5 < IVar2);
        IVar2 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
      } while (IVar2 != 0);
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc == local_24) {
    return;
  }
LAB_000429ea:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ===== -[GameScene forceSPUsingIfNeeded] @ 0x429f5 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::forceSPUsingIfNeeded(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  ID IVar5;
  int iVar6;
  undefined *puVar7;
  SEL op;
  cfstringStruct *pcVar8;
  Vector extraout_d0;
  Vector extraout_d0_00;
  Vector VVar9;
  
  IVar5 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar5 = _objc_msgSend(IVar5,PTR_s_getLevel_003824b0);
  if ((*(int *)(param_1 + pack) == 0) && (IVar5 == *(ID *)PTR_DAT_003209ac)) {
    cVar4 = CTRPreferences::getSuperpowerTutorialShown
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowerTutorialShown_0038255c);
    if (((cVar4 != '\0') ||
        (iVar6 = CTRPreferences::getSuperpowersCount
                           ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowersCount_00382548),
        iVar2 = gameController, iVar1 = spTutorialFinger, (int)iVar6 < 1)) ||
       (*(char *)(*(int *)(param_1 + gameController) + *(int *)PTR_show_tutorial_magnet_00320b5c) !=
        '\0')) goto LAB_00042c06;
    _objc_msgSend(*(ID *)(param_1 + spTutorialFinger),PTR_s_retain_00382158);
    IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_parent_00382d2c);
    puVar7 = PTR_s_removeChild__00382294;
    _objc_msgSend(IVar5,PTR_s_removeChild__00382294,*(undefined4 *)(param_1 + iVar1));
    iVar3 = blackView;
    *(undefined1 *)(param_1 + forceSpUsing) = 1;
    VVar9 = extraout_d0;
    if (*(ID *)(param_1 + iVar3) != 0) {
      BaseElement::removeChild_(param_1,puVar7,*(ID *)(param_1 + iVar3));
      *(undefined4 *)(param_1 + iVar3) = 0;
      VVar9 = extraout_d0_00;
    }
    IVar5 = BlackoutElement::createWithPosition_
                      ((ID)PTR_BlackoutElement_0038809c,PTR_s_createWithPosition__00382d30,VVar9);
    *(ID *)(param_1 + iVar3) = IVar5;
    puVar7 = PTR_s_addChild__00382194;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,IVar5);
    BaseElement::addChild_(param_1,puVar7,*(ID *)(param_1 + iVar1));
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_setEnabled__0038225c,1);
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_fadeButtons__00382640,1);
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_release_00382168);
    op = PTR_s_logEvent__0038263c;
    *(undefined1 *)(param_1 + ignoreTouches) = 1;
    pcVar8 = &cf_TUTORIAL_SUPERPOWER_SHOWN;
    puVar7 = PTR_CTRRootController_00387f6c;
  }
  else {
    pcVar8 = (cfstringStruct *)0x0;
    puVar7 = *(undefined **)(param_1 + gameController);
    op = PTR_s_fadeButtons__00382640;
  }
  _objc_msgSend((ID)puVar7,op,pcVar8);
LAB_00042c06:
  iVar1 = spTutorialFinger;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + spTutorialFinger),PTR_s_isEnabled_00382734);
  if (IVar5 == 1) {
    IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_getCurrentTimeline_003829e4);
    _objc_msgSend(IVar5,PTR_s_stopTimeline_003829e8);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (*(undefined4 *)(param_1 + iVar1),PTR_s_playTimeline__00382318,0);
    return;
  }
  return;
}



// ===== -[GameScene isForcedSPUsing] @ 0x42c6d =====

/* Function Stack Size: 0x8 bytes */

char GameScene::isForcedSPUsing(ID param_1,SEL param_2)

{
  return *(char *)(param_1 + forceSpUsing);
}



// ===== -[GameScene activateCandyMagnet] @ 0x42c7d =====

/* Function Stack Size: 0x8 bytes */

void GameScene::activateCandyMagnet(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + powerUpCandyMagnetActivate) = 1;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + magnetEffect),PTR_s_activate__003829c8,1);
  return;
}



// ===== -[GameScene isActiveCandyMagnet] @ 0x42cad =====

/* Function Stack Size: 0x8 bytes */

bool GameScene::isActiveCandyMagnet(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + powerUpCandyMagnetActivate);
}



// ===== -[GameScene unlockForceSPUsingMode] @ 0x42cbd =====

/* Function Stack Size: 0x8 bytes */

void GameScene::unlockForceSPUsingMode(ID param_1,SEL param_2)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + forceSpUsing) = 0;
  *(undefined1 *)(param_1 + ignoreTouches) = 0;
  iVar1 = blackView;
  BaseElement::removeChild_(param_1,PTR_s_removeChild__00382294,*(ID *)(param_1 + blackView));
  *(undefined4 *)(param_1 + iVar1) = 0;
  _objc_msgSend(*(ID *)(param_1 + gameController),PTR_s_fadeButtons__00382640,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + spTutorialFinger),PTR_s_setEnabled__0038225c,0);
  return;
}



// ===== -[GameScene rotateAllSpikesWithID:] @ 0x42d49 =====

/* Function Stack Size: 0xc bytes */

void GameScene::rotateAllSpikesWithID_(ID param_1,SEL param_2,int param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  ID IVar1;
  ID IVar2;
  ID self_00;
  int iVar3;
  uint uVar4;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + spikes);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_01 = PTR_s_rotateSpikes_00382d38;
  op_00 = PTR_s_getToggled_00382d34;
  if (IVar1 != 0) {
    iVar3 = *local_7c;
    do {
      uVar4 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar4 * 4);
        IVar2 = _objc_msgSend(self_00,op_00);
        if (IVar2 == param_3) {
          _objc_msgSend(self_00,op_01);
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene isSuperpowerActive] @ 0x42e2d =====

/* Function Stack Size: 0x8 bytes */

bool GameScene::isSuperpowerActive(ID param_1,SEL param_2)

{
  return (uint)(*(int *)(param_1 + activeSuperPower) != 0);
}



// ===== -[GameScene revealCandyFromLantern] @ 0x42e45 =====

/* Function Stack Size: 0x8 bytes */

void GameScene::revealCandyFromLantern(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined8 *puVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  
  puVar1 = PTR_color_003209b4;
  *(undefined1 *)(param_1 + isCandyInLantern) = 0;
  iVar4 = candy;
  puVar3 = PTR_passTransformationsToChilds_003209bc;
  puVar5 = (undefined8 *)(*(int *)puVar1 + *(int *)(param_1 + candy));
  uVar8 = *(undefined8 *)(PTR_DAT_0032098c + 8);
  *puVar5 = *(undefined8 *)PTR_DAT_0032098c;
  puVar5[1] = uVar8;
  puVar2 = PTR_scaleY_0032095c;
  *(undefined1 *)(*(int *)(param_1 + iVar4) + *(int *)puVar3) = 0;
  puVar1 = PTR_scaleX_00320958;
  iVar6 = *(int *)puVar2;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar6) = 0x3f35c28f;
  iVar7 = *(int *)puVar1;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar7) = 0x3f35c28f;
  iVar4 = candyMain;
  *(undefined4 *)(*(int *)(param_1 + candyMain) + iVar6) = 0x3f35c28f;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar7) = 0x3f35c28f;
  iVar4 = candyTop;
  *(undefined4 *)(*(int *)(param_1 + candyTop) + iVar6) = 0x3f35c28f;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar7) = 0x3f35c28f;
  return;
}



// ===== -[GameScene dealloc] @ 0x42efd =====

/* Function Stack Size: 0x8 bytes */

void GameScene::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  int iVar2;
  ID local_20;
  undefined *local_1c;
  
  op = PTR_s_release_00382168;
  iVar1 = 0;
  iVar2 = param_1 + fingerCuts;
  do {
    _objc_msgSend(*(ID *)(iVar2 + iVar1 * 4),op);
    iVar1 = iVar1 + 1;
  } while (iVar1 != 5);
  _objc_msgSend(*(ID *)(param_1 + animHelper),op);
  _objc_msgSend(*(ID *)(param_1 + decalsLayer),op);
  _objc_msgSend(*(ID *)(param_1 + dd),op);
  _objc_msgSend(*(ID *)(param_1 + camera),op);
  _objc_msgSend(*(ID *)(param_1 + back),op);
  _objc_msgSend(*(ID *)(param_1 + tempLoader),op);
  _objc_msgSend(*(ID *)(param_1 + blackView),op);
  _objc_msgSend(*(ID *)(param_1 + hintCurtains),op);
  iVar1 = transporterObjects;
  if (*(ID *)(param_1 + transporterObjects) != 0) {
    _objc_msgSend(*(ID *)(param_1 + transporterObjects),op);
    *(undefined4 *)(param_1 + iVar1) = 0;
  }
  iVar1 = hintFinger1;
  if (*(ID *)(param_1 + hintFinger1) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger1),op);
    *(undefined4 *)(param_1 + iVar1) = 0;
  }
  iVar1 = hintFinger2;
  if (*(ID *)(param_1 + hintFinger2) != 0) {
    _objc_msgSend(*(ID *)(param_1 + hintFinger2),op);
    *(undefined4 *)(param_1 + iVar1) = 0;
  }
  local_1c = PTR_GameScene_0038890c;
  local_20 = param_1;
  BaseElement::dealloc((ID)&local_20,PTR_s_dealloc_00382188);
  return;
}



// ===== -[GameScene getTargetPos] @ 0x4306d =====

/* Function Stack Size: 0x8 bytes */

Vector __thiscall GameScene::getTargetPos(GameScene *this,ID param_1,SEL param_2)

{
  int iVar1;
  Vector in_d0;
  Vector VVar2;
  undefined4 uVar3;
  
  iVar1 = *(int *)(param_1 + target);
  if (iVar1 == 0) {
    *(undefined4 *)this = 0x4f000000;
    *(undefined4 *)(this + 4) = 0x4f000000;
    return in_d0;
  }
  VVar2.field1_0x4 = in_d0.field1_0x4;
  VVar2.field0_0x0 = *(float *)(*(int *)PTR_x_00320964 + iVar1);
  uVar3 = *(undefined4 *)(iVar1 + *(int *)PTR_y_00320968);
  *(float *)this = VVar2.field0_0x0;
  *(undefined4 *)(this + 4) = uVar3;
  return VVar2;
}



// ===== -[GameScene getMapSize] @ 0x430bd =====

/* Function Stack Size: 0x8 bytes */

Vector GameScene::getMapSize(ID param_1,SEL param_2)

{
  undefined8 in_d0;
  Vector VVar1;
  undefined4 uVar2;
  
  VVar1.field1_0x4 = (float)((ulonglong)in_d0 >> 0x20);
  VVar1.field0_0x0 = *(float *)(param_2 + mapWidth);
  uVar2 = *(undefined4 *)(param_2 + mapHeight);
  *(float *)param_1 = VVar1.field0_0x0;
  *(undefined4 *)(param_1 + 4) = uVar2;
  return VVar1;
}



// ===== -[GameScene setMainOmnomVisible:] @ 0x430f1 =====

/* Function Stack Size: 0xc bytes */

void GameScene::setMainOmnomVisible_(ID param_1,SEL param_2,bool param_3)

{
  int iVar1;
  
  iVar1 = *(int *)PTR_visible_003209d4;
  *(char *)(*(int *)(param_1 + target) + iVar1) = (char)param_3;
  *(char *)(*(int *)(param_1 + support) + iVar1) = (char)param_3;
  return;
}



// ===== -[GameScene onHintMovedFrom:to:index:] @ 0x43125 =====

/* WARNING: Heritage AFTER dead removal. Example location: s1 : 0x0004314a */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* Function Stack Size: 0x1c bytes */

void GameScene::onHintMovedFrom_to_index_
               (ID param_1,SEL param_2,Vector param_3,Vector param_4,int param_5)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  undefined8 *puVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 in_r3;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  int in_stack_00000008;
  
  IVar3 = _objc_msgSend((ID)PTR_FingerCut_00388098,PTR_s_create_00382148,param_3.field0_0x0,
                        param_3.field1_0x4,param_4.field0_0x0);
  iVar2 = camera;
  puVar1 = PTR_pos_00320b30;
  uVar7 = *(undefined4 *)(*(int *)(param_1 + camera) + *(int *)PTR_pos_00320b30);
  uVar5 = *(undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + camera) + 4);
  uVar8 = FloatVectorAdd(CONCAT44(param_5,param_5),CONCAT44(uVar7,uVar7),2);
  puVar6 = (undefined4 *)(IVar3 + FingerCut::start);
  uVar9 = FloatVectorAdd(CONCAT44(in_r3,in_r3),CONCAT44(uVar5,uVar5),2);
  *puVar6 = (int)uVar8;
  puVar6[1] = (int)uVar9;
  uVar7 = *(undefined4 *)(*(int *)(param_1 + iVar2) + *(int *)puVar1);
  uVar5 = *(undefined4 *)(*(int *)(param_1 + iVar2) + *(int *)puVar1 + 4);
  uVar9 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar9 >> 0x20),in_stack_00000000),
                         CONCAT44(uVar7,uVar7),2);
  puVar6 = (undefined4 *)(IVar3 + FingerCut::end);
  uVar8 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar8 >> 0x20),in_stack_00000004),
                         CONCAT44(uVar5,uVar5),2);
  *puVar6 = (int)uVar9;
  puVar6[1] = (int)uVar8;
  *(undefined4 *)(IVar3 + FingerCut::startSize) = 0x40a00000;
  *(undefined4 *)(IVar3 + FingerCut::endSize) = 0x40a00000;
  puVar1 = PTR_DAT_00320cec;
  *(undefined4 *)(IVar3 + FingerCut::life) = 0x3f800000;
  uVar8 = *(undefined8 *)puVar1;
  uVar9 = *(undefined8 *)(puVar1 + 8);
  puVar4 = (undefined8 *)(FingerCut::c + IVar3);
  *puVar4 = uVar8;
  puVar4[1] = uVar9;
  puVar4 = (undefined8 *)(hintFingerCutColor + param_1 + in_stack_00000008 * 0x10);
  *puVar4 = uVar8;
  puVar4[1] = uVar9;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(fingerCuts + param_1 + in_stack_00000008 * 4),PTR_s_addObject__00382160
            );
  return;
}



// ===== -[GameScene onAlphaChanged:index:] @ 0x43279 =====

/* Function Stack Size: 0x10 bytes */

void GameScene::onAlphaChanged_index_(ID param_1,SEL param_2,float param_3,int param_4)

{
  int iVar1;
  int in_r3;
  undefined8 uVar2;
  
  uVar2 = FloatVectorMax(0,CONCAT44(param_4,param_4),2,0x20);
  iVar1 = param_1 + hintFingerCutColor;
  *(undefined4 *)(iVar1 + in_r3 * 0x10) = 0x3f800000;
  iVar1 = iVar1 + in_r3 * 0x10;
  *(int *)(iVar1 + 0xc) = (int)uVar2;
  *(undefined4 *)(iVar1 + 4) = 0x3f800000;
  *(undefined4 *)(iVar1 + 8) = 0x3f800000;
  return;
}



// ===== -[GameScene hintFinishMove:] @ 0x432ad =====

/* Function Stack Size: 0xc bytes */

void GameScene::hintFinishMove_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  
  iVar2 = hintFinger1;
  puVar1 = PTR_s_isHintFinishedMoving_00382d3c;
  if (*(ID *)(param_1 + hintFinger1) != 0) {
    IVar4 = _objc_msgSend(*(ID *)(param_1 + hintFinger1),PTR_s_isHintFinishedMoving_00382d3c);
    iVar3 = hintFinger2;
    if (IVar4 == 1) {
      if ((*(ID *)(param_1 + hintFinger2) != 0) &&
         (IVar4 = _objc_msgSend(*(ID *)(param_1 + hintFinger2),puVar1),
         puVar1 = PTR_s_restartHintMove_00382d40, IVar4 == 1)) {
        _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_restartHintMove_00382d40);
        _objc_msgSend(*(ID *)(param_1 + iVar3),puVar1);
      }
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_clearFingerCuts_00382808);
  return;
}



// ===== -[GameScene destroyRopesForCandy:except:] @ 0x43335 =====

/* Function Stack Size: 0x10 bytes */

void GameScene::destroyRopesForCandy_except_(ID param_1,SEL param_2,int param_3,ID param_4)

{
  undefined *puVar1;
  undefined *op;
  undefined *op_00;
  ID self;
  ID IVar2;
  ID self_00;
  uint uVar3;
  int iVar4;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + bungees);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_00 = PTR_s_cutTheRope_00382d44;
  puVar1 = PTR_candyNumber_00320b70;
  if (IVar2 != 0) {
    iVar4 = *local_7c;
    do {
      uVar3 = 0;
      do {
        if (*local_7c != iVar4) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar3 * 4);
        if ((self_00 != param_4) && (*(int *)(self_00 + *(int *)puVar1) == param_3)) {
          _objc_msgSend(self_00,op_00);
        }
        uVar3 = uVar3 + 1;
      } while (uVar3 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar2 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene findTransporterForObject:] @ 0x43421 =====

/* Function Stack Size: 0xc bytes */

ID GameScene::findTransporterForObject_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  ID IVar1;
  ID IVar2;
  int iVar3;
  ID self_00;
  uint uVar4;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + transporters);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  local_24 = iVar3;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_01 = PTR_s_boundObjects_00382ca8;
  op_00 = PTR_s_getObjectIndex__00382abc;
  if (IVar1 == 0) {
    self_00 = 0;
  }
  else {
    iVar3 = *local_7c;
    do {
      uVar4 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar4 * 4);
        IVar2 = _objc_msgSend(self_00,op_01);
        IVar2 = _objc_msgSend(IVar2,op_00,param_3);
        if (IVar2 != 0xffffffff) goto LAB_000434ea;
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
    self_00 = 0;
LAB_000434ea:
    iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar3 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return self_00;
}



// ===== -[GameScene transporterMoves:] @ 0x43515 =====

/* Function Stack Size: 0xc bytes */

void GameScene::transporterMoves_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *puVar1;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *puVar2;
  undefined *op_06;
  undefined *puVar3;
  undefined *puVar4;
  undefined *op_07;
  char cVar5;
  ID self;
  int iVar6;
  ID IVar7;
  ID IVar8;
  ID IVar9;
  ID self_00;
  undefined4 extraout_r1;
  undefined4 extraout_r1_00;
  uint uVar10;
  int iVar11;
  uint uVar12;
  ID self_01;
  undefined8 uVar13;
  undefined4 uVar14;
  int iVar15;
  int *piVar16;
  undefined4 uVar17;
  undefined8 unaff_d10;
  undefined8 uVar18;
  uint local_158;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  int iStack_100;
  int *local_fc;
  undefined4 uStack_f8;
  undefined4 local_f4;
  int iStack_f0;
  int *piStack_ec;
  undefined4 uStack_e8;
  undefined4 local_e4;
  int iStack_e0;
  int *local_dc;
  undefined4 uStack_d8;
  undefined4 local_d4;
  int iStack_d0;
  int *piStack_cc;
  undefined4 uStack_c8;
  undefined1 auStack_c4 [64];
  undefined1 auStack_84 [64];
  int local_44;
  
  uVar14 = 0;
  iVar15 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar16 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar17 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  local_d4 = 0;
  local_e4 = 0;
  iStack_e0 = iVar15;
  local_dc = piVar16;
  uStack_d8 = uVar17;
  iStack_d0 = iVar15;
  piStack_cc = piVar16;
  uStack_c8 = uVar17;
  self = _objc_msgSend(*(ID *)(param_1 + transporterObjects),PTR_s_allValues_00382ab8);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_158 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_e4,
                            auStack_84,0x10);
  op_07 = PTR_s_activeSetTime_00382d50;
  puVar4 = PTR_s_autoTransportersOwnObject__00382d4c;
  puVar3 = PTR_s_findTransporterForObject__00382d48;
  op_06 = PTR_s_boundObjects_00382ca8;
  puVar2 = PTR_s_unbindObectFromTransporters__00382b58;
  op_05 = PTR_s_bindObject__00382acc;
  op_04 = PTR_s_collidesWithCircle_radius__00382ac8;
  op_03 = PTR_s_collisionRadius_00382ac4;
  op_02 = PTR_s_bindPoint_00382ac0;
  op_01 = PTR_s_getObjectIndex__00382abc;
  op_00 = PTR_s_isManual_00382ab0;
  puVar1 = PTR_s_playSound__00382698;
  if (local_158 != 0) {
    uVar18 = CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),DAT_000437f0);
    iVar6 = *local_dc;
    do {
      uVar10 = 0;
      do {
        if (*local_dc != iVar6) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_e0 + uVar10 * 4);
        local_104 = uVar14;
        iStack_100 = iVar15;
        local_fc = piVar16;
        uStack_f8 = uVar17;
        local_f4 = uVar14;
        iStack_f0 = iVar15;
        piStack_ec = piVar16;
        uStack_e8 = uVar17;
        IVar7 = _objc_msgSend(self_00,op,&local_104,auStack_c4,0x10);
        if (IVar7 != 0) {
          iVar11 = *local_fc;
          do {
            uVar12 = 0;
            do {
              if (*local_fc != iVar11) {
                _objc_enumerationMutation(self_00);
              }
              self_01 = *(ID *)(iStack_100 + uVar12 * 4);
              IVar8 = findTransporterForObject_(param_1,puVar3,self_01);
              if (IVar8 != 0) {
                IVar9 = _objc_msgSend(param_3,op_06);
                IVar9 = _objc_msgSend(IVar9,op_01,self_01);
                if (IVar9 == 0xffffffff) {
                  if (self_01 == 0) {
                    local_108 = 0;
                    local_10c = 0;
                  }
                  else {
                    _objc_msgSend_stret((undefined *)&local_10c,self_01,op_02);
                  }
                  IVar9 = _objc_msgSend(self_01,op_03);
                  uVar13 = FloatVectorMult(CONCAT44(IVar9,IVar9),uVar18,2,0x20);
                  IVar9 = _objc_msgSend(param_3,op_04,(int)uVar13,local_10c,local_108,(int)uVar13);
                  if ((IVar9 == 1) &&
                     (cVar5 = autoTransportersOwnObject_(param_1,puVar4,self_01), cVar5 == '\0')) {
                    IVar9 = _objc_msgSend(param_3,op_07);
                    IVar8 = _objc_msgSend(IVar8,op_07);
                    if ((((double)CONCAT44(extraout_r1_00,IVar8) <=
                          (double)CONCAT44(extraout_r1,IVar9)) ||
                        (IVar8 = _objc_msgSend(param_3,op_00), IVar8 == 0)) &&
                       (cVar5 = unbindObectFromTransporters_(param_1,puVar2,self_01), cVar5 != '\0')
                       ) {
                      _objc_msgSend(param_3,op_05,self_01);
                      CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,puVar1,0x6b);
                    }
                  }
                }
              }
              uVar12 = uVar12 + 1;
            } while (uVar12 < IVar7);
            IVar7 = _objc_msgSend(self_00,op,&local_104,auStack_c4,0x10);
          } while (IVar7 != 0);
        }
        uVar10 = uVar10 + 1;
      } while (uVar10 < local_158);
      local_158 = _objc_msgSend(self,op,&local_e4,auStack_84,0x10);
    } while (local_158 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameScene autoTransportersOwnObject:] @ 0x437f5 =====

/* Function Stack Size: 0xc bytes */

char GameScene::autoTransportersOwnObject_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  char cVar1;
  ID self;
  ID IVar2;
  ID IVar3;
  int iVar4;
  uint uVar5;
  ID self_00;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + transporters);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  local_24 = iVar4;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_02 = PTR_s_boundObjects_00382ca8;
  op_01 = PTR_s_getObjectIndex__00382abc;
  op_00 = PTR_s_isManual_00382ab0;
  if (IVar2 == 0) {
    cVar1 = '\0';
  }
  else {
    iVar4 = *local_7c;
    do {
      uVar5 = 0;
      do {
        if (*local_7c != iVar4) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar5 * 4);
        IVar3 = _objc_msgSend(self_00,op_00);
        if (IVar3 == 0) {
          IVar3 = _objc_msgSend(self_00,op_02);
          IVar3 = _objc_msgSend(IVar3,op_01,param_3);
          if (IVar3 != 0xffffffff) {
            cVar1 = '\x01';
            goto LAB_000438d6;
          }
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar2 != 0);
    cVar1 = '\0';
LAB_000438d6:
    iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar4 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return cVar1;
}



// ===== -[GameScene activeTransportersOwnObject:] @ 0x438fd =====

/* Function Stack Size: 0xc bytes */

char GameScene::activeTransportersOwnObject_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  char cVar1;
  ID self;
  ID IVar2;
  ID IVar3;
  int iVar4;
  uint uVar5;
  ID self_00;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + transporters);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  local_24 = iVar4;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_03 = PTR_s_boundObjects_00382ca8;
  op_02 = PTR_s_getObjectIndex__00382abc;
  op_01 = PTR_s_isActive_00382ab4;
  op_00 = PTR_s_isManual_00382ab0;
  if (IVar2 == 0) {
    cVar1 = '\0';
  }
  else {
    iVar4 = *local_7c;
    do {
      uVar5 = 0;
      do {
        if (*local_7c != iVar4) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar5 * 4);
        IVar3 = _objc_msgSend(self_00,op_00);
        if ((IVar3 == 1) && (IVar3 = _objc_msgSend(self_00,op_01), IVar3 == 1)) {
          IVar3 = _objc_msgSend(self_00,op_03);
          IVar3 = _objc_msgSend(IVar3,op_02,param_3);
          if (IVar3 != 0xffffffff) {
            cVar1 = '\x01';
            goto LAB_000439fa;
          }
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar2 != 0);
    cVar1 = '\0';
LAB_000439fa:
    iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar4 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return cVar1;
}



// ===== -[GameScene unbindObectFromTransporters:] @ 0x43a21 =====

/* Function Stack Size: 0xc bytes */

char GameScene::unbindObectFromTransporters_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  ID self;
  ID IVar1;
  ID IVar2;
  int iVar3;
  uint uVar4;
  ID IVar5;
  char local_90;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + transporters);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_02 = PTR_s_removeObjectAtIndex__00382d54;
  op_01 = PTR_s_boundObjects_00382ca8;
  op_00 = PTR_s_getObjectIndex__00382abc;
  if (IVar1 == 0) {
    local_90 = '\0';
  }
  else {
    iVar3 = *local_7c;
    local_90 = '\0';
    do {
      uVar4 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        IVar5 = *(ID *)(iStack_80 + uVar4 * 4);
        IVar2 = _objc_msgSend(IVar5,op_01);
        IVar2 = _objc_msgSend(IVar2,op_00,param_3);
        if (IVar2 != 0xffffffff) {
          IVar5 = _objc_msgSend(IVar5,op_01);
          _objc_msgSend(IVar5,op_02,IVar2);
          local_90 = '\x01';
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return local_90;
}



// ===== -[GameScene createHudStars] @ 0x43b39 =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::createHudStars(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  undefined1 auVar3 [20];
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op;
  undefined *puVar8;
  undefined *puVar9;
  undefined *op_00;
  undefined *op_01;
  int iVar10;
  ID IVar11;
  int iVar12;
  undefined4 uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined4 uVar17;
  int iVar18;
  int iVar19;
  uint in_fpscr;
  float fVar20;
  float fVar21;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  double dVar22;
  double dVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  undefined8 in_stack_ffffff4c;
  undefined4 local_78 [2];
  float local_70 [2];
  float local_68 [2];
  
  IVar11 = _objc_msgSend((ID)PTR_HBox_00387f0c,PTR_s_alloc_0038215c);
  puVar5 = PTR_DAT_00320944;
  puVar4 = PTR_DAT_00320914;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar20 = -2.0;
    fVar21 = -2.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar20 = -4.0;
      fVar21 = -2.0;
    }
  }
  else {
    fVar20 = -8.0;
    fVar21 = -8.0;
  }
  uVar17 = *(undefined4 *)PTR_DAT_00320980;
  IVar11 = HBox::initWithOffset_Align_Height_
                     (IVar11,PTR_s_initWithOffset_Align_Height__00382328,fVar20,(int)fVar20,fVar21);
  IVar11 = _objc_msgSend(IVar11,PTR_s_autorelease_003822c0);
  iVar10 = starsBox;
  puVar7 = PTR_visible_003209d4;
  puVar6 = PTR_x_00320964;
  *(ID *)(param_1 + starsBox) = IVar11;
  op_01 = PTR_s_setPauseAtIndex_forAnimation__00382a80;
  op_00 = PTR_s_addAnimationDelay_Loop_First_Las_00382a14;
  puVar9 = PTR_s_doRestoreCutTransparency_0038262c;
  puVar8 = PTR_s_createWithResID__0038229c;
  op = PTR_s_addChild__00382194;
  iVar19 = 0;
  iVar12 = *(int *)puVar7;
  uVar13 = *(undefined4 *)PTR_DAT_0032093c;
  iVar14 = *(int *)PTR_anchor_00320948;
  iVar15 = *(int *)puVar6;
  iVar18 = param_1 + hudStar;
  iVar16 = *(int *)PTR_width_00320960;
  dVar22 = (double)VectorSignedToFloat(*(undefined4 *)PTR_DAT_00320ab4,(byte)(in_fpscr >> 0x16) & 3)
  ;
  do {
    IVar11 = Image::createWithResID_((ID)PTR_Animation_00388018,puVar8,0xd8);
    *(ID *)(iVar18 + iVar19 * 4) = IVar11;
    Image::doRestoreCutTransparency(IVar11,puVar9);
    IVar11 = *(ID *)(iVar18 + iVar19 * 4);
    if (iVar19 < 3) {
      _objc_msgSend(IVar11,op_00,0x3d4ccccd,0,0,10);
      _objc_msgSend(*(ID *)(iVar18 + iVar19 * 4),op_01,10,0);
    }
    else {
      _objc_msgSend(IVar11,op_00,0x3d4ccccd,0,3,10);
      _objc_msgSend(*(ID *)(iVar18 + iVar19 * 4),op_01,7,0);
      *(undefined1 *)(*(int *)(iVar18 + iVar19 * 4) + iVar12) = 0;
    }
    _objc_msgSend(*(ID *)(param_1 + iVar10),op,*(undefined4 *)(iVar18 + iVar19 * 4));
    FUN_000720a0(*(undefined4 *)(param_1 + iVar10),0xd8,0);
    dVar23 = dVar22 * 4.0;
    if (((*puVar5 & *puVar4) == 0) && (dVar23 = dVar22 + dVar22, *puVar5 == 0 && *puVar4 == 0)) {
      dVar23 = dVar22;
    }
    FUN_00071b90(local_68,0xec,0);
    fVar21 = local_68[0];
    FUN_00071ad4(local_70,0xec,0);
    fVar20 = local_70[0];
    FUN_00071b90(local_78,0xdc,0);
    iVar19 = iVar19 + 1;
    uVar25 = CONCAT44(extraout_s1,(float)(dVar23 + (double)fVar21 + (double)fVar20));
    uVar24 = FloatVectorSub(CONCAT44(extraout_s3,local_78[0]),uVar25,2,0x20);
    uVar26 = FloatVectorMult(CONCAT44(extraout_s3,
                                      *(undefined4 *)(iVar16 + *(int *)(param_1 + iVar10))),
                             0x3e0000003e000000,2,0x20);
    uVar24 = FloatVectorMult(uVar24,0x3f0000003f000000,2,0x20);
    uVar25 = FloatVectorAdd(uVar25,uVar24,2);
    uVar25 = FloatVectorAdd(uVar25,uVar26,2);
    *(int *)(*(int *)(param_1 + iVar10) + iVar15) = (int)uVar25;
    *(byte *)(*(int *)(param_1 + iVar10) + iVar14) = (byte)uVar13 | (byte)uVar17;
  } while (iVar19 != 4);
  IVar11 = Timeline::createWithMaxKeyFramesOnTrack_
                     ((ID)PTR_Timeline_00387f08,PTR_s_createWithMaxKeyFramesOnTrack__003825b4,2);
  puVar4 = PTR_s_addKeyFrame__00382310;
  iVar14 = *(int *)PTR_y_00320968;
  uVar24 = FPToFixed(CONCAT44(extraout_s3_00,*(undefined4 *)(*(int *)(param_1 + iVar10) + iVar15)),0
                     ,0,3,0x20);
  uVar25 = FPToFixed(CONCAT44(extraout_s1_00,*(undefined4 *)(*(int *)(param_1 + iVar10) + iVar14)),0
                     ,0,3,0x20);
  uVar24 = FixedToFP(uVar24,0,0,0,0x20);
  uVar25 = FixedToFP(uVar25,0,0,0,0x20);
  auVar3._4_4_ = (int)uVar25;
  auVar3._0_4_ = (int)uVar24;
  auVar3._8_8_ = in_stack_ffffff4c;
  auVar3._16_4_ = 0;
  KVar1.field2_0x8 = SUB204(auVar3 << 0x20,0);
  KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar3 << 0x20,4);
  KVar1.field0_0x0 = 0.1;
  KVar1.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar11,PTR_s_addKeyFrame__00382310,KVar1);
  iVar12 = *(int *)(param_1 + iVar10);
  uVar24 = FPToFixed(CONCAT44(extraout_s3_01,*(undefined4 *)(iVar12 + iVar14)),0,0,3,0x20);
  uVar25 = FloatVectorMult(CONCAT44(extraout_s1_01,*(undefined4 *)(iVar16 + iVar12)),
                           0xbe800000be800000,2,0x20);
  uVar24 = FixedToFP(uVar24,0,0,0,0x20);
  uVar25 = FloatVectorMult(uVar25,0x3f0000003f000000,2,0x20);
  uVar25 = FloatVectorAdd(CONCAT44(extraout_s1_01,*(undefined4 *)(iVar12 + iVar15)),uVar25,2);
  uVar25 = FPToFixed(uVar25,0,0,3,0x20);
  uVar25 = FixedToFP(uVar25,0,0,0,0x20);
  KVar2.field3_0xc.field0.field0_0x0 = (float)(int)uVar25;
  KVar2.field2_0x8 = 3;
  KVar2.field3_0xc.field0.field1_0x4 = (float)(int)uVar24;
  KVar2.field3_0xc._8_8_ = in_stack_ffffff4c;
  KVar2.field0_0x0 = 0.5;
  KVar2.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar11,puVar4,KVar2);
  _objc_msgSend(*(ID *)(param_1 + iVar10),PTR_s_addTimeline__00382314,IVar11);
  *(undefined4 *)(*(int *)(param_1 + iVar10) + *(int *)PTR_blendingMode_003209b0) = 1;
  return *(ID *)(param_1 + iVar10);
}



// ===== -[GameScene gameSceneDelegate] @ 0x43f1d =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::gameSceneDelegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + gameSceneDelegate);
}



// ===== -[GameScene setGameSceneDelegate:] @ 0x43f2d =====

/* Function Stack Size: 0xc bytes */

void GameScene::setGameSceneDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + gameSceneDelegate) = param_3;
  return;
}



// ===== -[GameScene replayTouchesBegan] @ 0x43f3d =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::replayTouchesBegan(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _replayTouchesBegan);
}



// ===== -[GameScene setReplayTouchesBegan:] @ 0x43f4d =====

/* Function Stack Size: 0xc bytes */

void GameScene::setReplayTouchesBegan_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_replayTouchesBegan);
  return;
}



// ===== -[GameScene replayTouchesMoved] @ 0x43f5d =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::replayTouchesMoved(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _replayTouchesMoved);
}



// ===== -[GameScene setReplayTouchesMoved:] @ 0x43f6d =====

/* Function Stack Size: 0xc bytes */

void GameScene::setReplayTouchesMoved_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_replayTouchesMoved);
  return;
}



// ===== -[GameScene replayTouchesEnded] @ 0x43f7d =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::replayTouchesEnded(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _replayTouchesEnded);
}



// ===== -[GameScene setReplayTouchesEnded:] @ 0x43f8d =====

/* Function Stack Size: 0xc bytes */

void GameScene::setReplayTouchesEnded_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_replayTouchesEnded);
  return;
}



// ===== -[GameScene replayTouchesCanceled] @ 0x43f9d =====

/* Function Stack Size: 0x8 bytes */

ID GameScene::replayTouchesCanceled(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _replayTouchesCanceled);
}



// ===== -[GameScene setReplayTouchesCanceled:] @ 0x43fad =====

/* Function Stack Size: 0xc bytes */

void GameScene::setReplayTouchesCanceled_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_replayTouchesCanceled);
  return;
}



