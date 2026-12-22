// Cut the Rope 2.6 (iOS) -[ GameController ] decompiled by Ghidra

// ===== -[GameController shouldShowMagnetTutorial] @ 0x110c9 =====

/* Function Stack Size: 0x8 bytes */

bool GameController::shouldShowMagnetTutorial(ID param_1,SEL param_2)

{
  char cVar1;
  ID IVar2;
  bool bVar3;
  int iVar4;
  bool bVar5;
  
  bVar5 = 0;
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
  bVar3 = CTRPreferences::isMagnetTutorialShowed
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isMagnetTutorialShowed_003824e4);
  if (bVar3 == 0) {
    iVar4 = CTRPreferences::getMagnetsCount
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_getMagnetsCount_003824e8);
    if ((iVar4 == 0) &&
       (cVar1 = CTRPreferences::isUnlimitedMagnetsEnabled
                          ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedMagnetsEnabled_003824ec)
       , cVar1 == '\0')) {
      iVar4 = CTRPreferences::getTotalCompletedLevels
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_getTotalCompletedLevels_003824f0);
      bVar5 = 0;
      if (0x14 < (int)iVar4) {
        IVar2 = _objc_msgSend(IVar2,PTR_s_isForcedSPUsing_003824f4);
        bVar5 = (bool)((IVar2 & 0xff) == 0);
      }
    }
    else {
      bVar5 = 0;
    }
  }
  return bVar5;
}



// ===== -[GameController initWithParent:] @ 0x1117d =====

/* Function Stack Size: 0xc bytes */

ID GameController::initWithParent_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  ID self;
  bool bVar1;
  ID IVar2;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_GameController_003888f4;
  local_28 = param_1;
  self = ViewController::initWithParent_((ID)&local_28,PTR_s_initWithParent__003821a0,param_3);
  if (self != 0) {
    _objc_msgSend(self,PTR_s_createGameView_003824f8);
    bVar1 = CTRPreferences::isMagnetTutorialShowed
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_isMagnetTutorialShowed_003824e4);
    if (bVar1 == 0) {
      _objc_msgSend(self,PTR_s_createTutorialForMagnet_003824fc);
    }
    op = PTR_s_defaultCenter_00382244;
    IVar2 = NSNotificationCenter::defaultCenter
                      ((ID)PTR__OBJC_CLASS___NSNotificationCenter_00387ee0,
                       PTR_s_defaultCenter_00382244);
    op_00 = PTR_s_addObserver_selector_name_object_00382280;
    NSNotificationCenter::addObserver_selector_name_object_
              (IVar2,PTR_s_addObserver_selector_name_object_00382280,self,
               PTR_s_applicationDidBecomeActive_00382500,
               *(undefined4 *)PTR__UIApplicationDidBecomeActiveNotification_00320a6c,0);
    IVar2 = NSNotificationCenter::defaultCenter
                      ((ID)PTR__OBJC_CLASS___NSNotificationCenter_00387ee0,op);
    NSNotificationCenter::addObserver_selector_name_object_
              (IVar2,op_00,self,PTR_s_applicationWillResignActive_00382504,
               *(undefined4 *)PTR__UIApplicationWillResignActiveNotification_00320a70,0);
  }
  return self;
}



// ===== -[GameController activate] @ 0x11285 =====

/* Function Stack Size: 0x8 bytes */

void GameController::activate(ID param_1,SEL param_2)

{
  ID self;
  bool bVar1;
  ID local_18;
  undefined *local_14;
  
  self = Application::sharedRootController
                   ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  _objc_msgSend(self,PTR_s_setViewTransition__00382508,0xffffffff);
  local_14 = PTR_GameController_003888f4;
  local_18 = param_1;
  ViewController::activate((ID)&local_18,PTR_s_activate_00382200);
  CTRSoundMgr::stopMusic((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopMusic_0038250c);
  CTRSoundMgr::playMusic_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playMusic__00382510,0x178);
  initGameView(param_1,PTR_s_initGameView_00382514);
  ViewController::showView_(param_1,PTR_s_showView__00382408,0);
  bVar1 = shouldShowMagnetTutorial(param_1,PTR_s_shouldShowMagnetTutorial_00382518);
  if (bVar1 == 1) {
    showTutorialForMagnet(param_1,PTR_s_showTutorialForMagnet_0038251c);
  }
  return;
}



// ===== -[GameController applicationWillResignActive] @ 0x11365 =====

/* Function Stack Size: 0x8 bytes */

void GameController::applicationWillResignActive(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID self;
  ID IVar4;
  
  if (*(int *)(param_1 + popup) == 0) {
    IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    puVar2 = PTR_s_getChild__003822bc;
    self = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,0);
    if ((((*(int *)(self + *(int *)PTR_drawingPoppedUp_00320a08) == 0) &&
         (IVar4 = _objc_msgSend(self,PTR_s_isForcedSPUsing_003824f4), puVar1 = PTR_dimTime_00320a04,
         (IVar4 & 0xff) == 0)) && (*(char *)(param_1 + show_tutorial_magnet) == '\0')) &&
       (*(char *)(param_1 + isGamePaused) == '\0')) {
      *(undefined4 *)(tmpDimTime + param_1) = *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + self);
      *(undefined4 *)(self + *(int *)puVar1) = 0;
      setPaused_(param_1,PTR_s_setPaused__00382520,1);
      IVar3 = ViewController::getChild_(IVar3,puVar2,1);
      *(undefined1 *)(IVar3 + *(int *)PTR_touchable_003209cc) = 0;
    }
  }
  return;
}



// ===== -[GameController applicationDidBecomeActive] @ 0x11465 =====

/* Function Stack Size: 0x8 bytes */

void GameController::applicationDidBecomeActive(ID param_1,SEL param_2)

{
  char cVar1;
  
  if (*(char *)(param_1 + isGamePaused) == '\0') {
    return;
  }
  cVar1 = boxCloseHandled(param_1,PTR_s_boxCloseHandled_00382524);
  if (cVar1 == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(PTR_CTRSoundMgr_00387f70,PTR_s_pause_00382428);
    return;
  }
  return;
}



// ===== -[GameController updateCandyMagnetCountAnimate:] @ 0x114b9 =====

/* Function Stack Size: 0xc bytes */

void GameController::updateCandyMagnetCountAnimate_(ID param_1,SEL param_2,bool param_3)

{
  undefined *puVar1;
  char cVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  int iVar6;
  double *pdVar7;
  undefined *puVar8;
  undefined4 uVar9;
  double dVar10;
  
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar4 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,1);
  IVar3 = _objc_msgSend(IVar4,PTR_s_getChildWithName__00382258,&cf_cmCount);
  cVar2 = CTRPreferences::isUnlimitedMagnetsEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedMagnetsEnabled_003824ec);
  puVar8 = PTR_s_getMagnetsCount_003824e8;
  if (cVar2 == '\0') {
    iVar5 = CTRPreferences::getMagnetsCount
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_getMagnetsCount_003824e8);
    if ((int)iVar5 < 1) {
      puVar8 = PTR_s_setString__003822ec;
      goto LAB_0028762c;
    }
    iVar5 = CTRPreferences::getMagnetsCount((ID)PTR_CTRPreferences_00387f18,puVar8);
    puVar1 = PTR_scaleX_00320958;
    if ((int)iVar5 < 1000) {
      iVar5 = CTRPreferences::getMagnetsCount((ID)PTR_CTRPreferences_00387f18,puVar8);
      puVar1 = PTR_scaleX_00320958;
      if ((int)iVar5 < 100) {
        uVar9 = 0x3f000000;
      }
      else {
        uVar9 = 0x3ecccccd;
      }
      *(undefined4 *)(*(int *)PTR_scaleY_0032095c + IVar3) = uVar9;
      iVar6 = *(int *)puVar1;
    }
    else {
      uVar9 = 0x3e6147ae;
      *(undefined4 *)(IVar3 + *(int *)PTR_scaleY_0032095c) = 0x3e6147ae;
      iVar6 = *(int *)puVar1;
    }
    *(undefined4 *)(IVar3 + iVar6) = uVar9;
    puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
    iVar5 = CTRPreferences::getMagnetsCount((ID)PTR_CTRPreferences_00387f18,puVar8);
    IVar4 = NSString::stringWithFormat_((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf__i,iVar5);
    _objc_msgSend(IVar3,PTR_s_setString__003822ec,IVar4);
  }
  else {
    _objc_msgSend(IVar4,PTR_s_removeChild__00382294,IVar3);
    IVar3 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xec,5);
    FUN_000720a0(IVar3,0xec,5);
    puVar8 = PTR_s_setName__00382298;
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar7 = (double *)&DAT_00011728;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar7 = (double *)&DAT_00011730;
      }
      dVar10 = *pdVar7;
    }
    else {
      dVar10 = DAT_00011720;
    }
    *(float *)(*(int *)PTR_x_00320964 + IVar3) =
         (float)(dVar10 + (double)*(float *)(*(int *)PTR_x_00320964 + IVar3));
    BaseElement::setName_(IVar3,puVar8,0x32d458);
    _objc_msgSend(IVar4,PTR_s_addChild__00382194,IVar3);
  }
  if (param_3 != 1) {
    return;
  }
  IVar3 = param_1;
  puVar8 = PTR_s_animateCandyMagnetCountChange_00382528;
LAB_0028762c:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar3,puVar8);
  return;
}



// ===== -[GameController animateCandyMagnetCountChange] @ 0x11739 =====

/* Function Stack Size: 0x8 bytes */

void GameController::animateCandyMagnetCountChange(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  undefined1 auVar4 [20];
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  char cVar8;
  ID IVar9;
  ID IVar10;
  undefined8 in_stack_ffffffd8;
  
  cVar8 = CTRPreferences::isUnlimitedMagnetsEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedMagnetsEnabled_003824ec);
  if (cVar8 == '\0') {
    IVar9 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar9 = ViewController::getChild_(IVar9,PTR_s_getChild__003822bc,1);
    IVar9 = _objc_msgSend(IVar9,PTR_s_getChildWithName__00382258,&cf_cmCount);
    IVar10 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
    IVar10 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar10,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
    puVar7 = PTR_s_addKeyFrame__00382310;
    puVar6 = PTR_scaleY_0032095c;
    puVar5 = PTR_scaleX_00320958;
    auVar4._4_4_ = *(undefined4 *)(*(int *)PTR_scaleY_0032095c + IVar9);
    auVar4._0_4_ = *(undefined4 *)(*(int *)PTR_scaleX_00320958 + IVar9);
    auVar4._8_8_ = in_stack_ffffffd8;
    auVar4._16_4_ = 0;
    KVar1.field2_0x8 = SUB204(auVar4 << 0x20,0);
    KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar4 << 0x20,4);
    KVar1.field0_0x0 = 0.0;
    KVar1.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar10,PTR_s_addKeyFrame__00382310,KVar1);
    KVar2.field3_0xc.field0.field0_0x0 =
         (float)((double)*(float *)(*(int *)puVar5 + IVar9) * DAT_000118e0);
    KVar2.field2_0x8 = 3;
    KVar2.field3_0xc.field0.field1_0x4 =
         (float)((double)*(float *)(*(int *)puVar6 + IVar9) * DAT_000118e0);
    KVar2.field3_0xc._8_8_ = in_stack_ffffffd8;
    KVar2.field0_0x0 = 0.15;
    KVar2.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar10,puVar7,KVar2);
    KVar3.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)(*(int *)puVar5 + IVar9);
    KVar3.field2_0x8 = 2;
    KVar3.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(IVar9 + *(int *)puVar6);
    KVar3.field3_0xc._8_8_ = in_stack_ffffffd8;
    KVar3.field0_0x0 = 0.15;
    KVar3.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar10,puVar7,KVar3);
    IVar10 = _objc_msgSend(IVar9,PTR_s_addTimeline__00382314,IVar10);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar9,PTR_s_playTimeline__00382318,IVar10);
    return;
  }
  return;
}



// ===== -[GameController updateSuperpowersCountAnimated:] @ 0x118e9 =====

/* Function Stack Size: 0xc bytes */

void GameController::updateSuperpowersCountAnimated_(ID param_1,SEL param_2,char param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateSuperpowersCountAnimated_F_0038252c,(int)param_3,0);
  return;
}



// ===== -[GameController updateHintsCountAnimated:] @ 0x118fd =====

/* Function Stack Size: 0xc bytes */

void GameController::updateHintsCountAnimated_(ID param_1,SEL param_2,char param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateHintsCountAnimated_ForceSh_00382530,(int)param_3,0);
  return;
}



// ===== -[GameController updateHintsCountAnimated:ForceShining:] @ 0x11911 =====

/* Function Stack Size: 0x10 bytes */

void GameController::updateHintsCountAnimated_ForceShining_
               (ID param_1,SEL param_2,char param_3,char param_4)

{
  undefined8 uVar1;
  undefined *puVar2;
  char cVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  cfstringStruct *self;
  int iVar7;
  int iVar8;
  undefined *puVar9;
  undefined4 uVar10;
  
  IVar4 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar4 = ViewController::getChild_(IVar4,PTR_s_getChild__003822bc,1);
  IVar5 = _objc_msgSend(IVar4,PTR_s_getChildWithName__00382258,&cf_hintsCounter);
  if (IVar5 != 0) {
    _objc_msgSend(IVar4,PTR_s_removeChild__00382294);
  }
  IVar5 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar9 = PTR_CTRPreferences_00387f18;
  IVar6 = _objc_msgSend(IVar5,PTR_s_getPack_003824ac);
  IVar5 = _objc_msgSend(IVar5,PTR_s_getLevel_003824b0);
  cVar3 = CTRPreferences::getHintUsedForPack_level_
                    ((ID)puVar9,PTR_s_getHintUsedForPack_level__00382534,IVar6,IVar5);
  if (cVar3 == '\0') {
    cVar3 = CTRPreferences::isUnlimitedHintsEnabled
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedHintsEnabled_00382538);
    if (cVar3 == '\0') {
      IVar5 = _objc_msgSend((ID)PTR_Text_00387f10,PTR_s_alloc_0038215c);
      IVar6 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,9);
      IVar5 = Text::initWithFont_(IVar5,PTR_s_initWithFont__00382330,IVar6);
      IVar5 = _objc_msgSend(IVar5,PTR_s_autorelease_003822c0);
      Text::setAlignment_(IVar5,PTR_s_setAlignment__00382360,*(int *)PTR_DAT_0032093c);
      BaseElement::setName_(IVar5,PTR_s_setName__00382298,0x32d478);
      puVar2 = PTR_color_003209b4;
      *(char *)(IVar5 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
      puVar9 = PTR_blendingMode_003209b0;
      uVar1 = DAT_00315f20;
      iVar7 = *(int *)puVar2;
      *(undefined8 *)(iVar7 + IVar5) = DAT_00315f18;
      ((undefined8 *)(iVar7 + IVar5))[1] = uVar1;
      *(undefined4 *)(IVar5 + *(int *)puVar9) = 0;
      FUN_000720a0(IVar5,0xe7,3);
      _objc_msgSend(IVar4,PTR_s_addChild__00382194,IVar5);
      puVar9 = PTR_s_getHintsCount_0038253c;
      iVar8 = CTRPreferences::getHintsCount
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintsCount_0038253c);
      if ((int)iVar8 < 1) {
        self = &cf___;
      }
      else {
        iVar8 = CTRPreferences::getHintsCount((ID)PTR_CTRPreferences_00387f18,puVar9);
        puVar2 = PTR_scaleX_00320958;
        if ((int)iVar8 < 1000) {
          iVar8 = CTRPreferences::getHintsCount((ID)PTR_CTRPreferences_00387f18,puVar9);
          puVar2 = PTR_scaleX_00320958;
          if ((int)iVar8 < 100) {
            uVar10 = 0x3f000000;
          }
          else {
            uVar10 = 0x3ecccccd;
          }
          *(undefined4 *)(*(int *)PTR_scaleY_0032095c + IVar5) = uVar10;
          iVar7 = *(int *)puVar2;
        }
        else {
          uVar10 = 0x3e6147ae;
          *(undefined4 *)(IVar5 + *(int *)PTR_scaleY_0032095c) = 0x3e6147ae;
          iVar7 = *(int *)puVar2;
        }
        *(undefined4 *)(IVar5 + iVar7) = uVar10;
        puVar2 = PTR__OBJC_CLASS___NSString_00387f00;
        iVar8 = CTRPreferences::getHintsCount((ID)PTR_CTRPreferences_00387f18,puVar9);
        self = (cfstringStruct *)
               NSString::stringWithFormat_((ID)puVar2,PTR_s_stringWithFormat__003822e8,&cf__i,iVar8)
        ;
      }
      puVar9 = PTR_s_setString__003822ec;
      goto LAB_00011a96;
    }
    self = (cfstringStruct *)
           Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xe7,4);
    _objc_msgSend((ID)self,PTR_s_setName__00382298,&cf_hintsCounter);
    uVar10 = 4;
  }
  else {
    self = (cfstringStruct *)
           Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xe7,5);
    _objc_msgSend((ID)self,PTR_s_setName__00382298,&cf_hintsCounter);
    uVar10 = 5;
  }
  FUN_000720a0(self,0xe7,uVar10);
  IVar5 = IVar4;
  puVar9 = PTR_s_addChild__00382194;
LAB_00011a96:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar5,puVar9,self);
  return;
}



// ===== -[GameController updateSuperpowersCountAnimated:ForceShining:] @ 0x11ca9 =====

/* Function Stack Size: 0x10 bytes */

void GameController::updateSuperpowersCountAnimated_ForceShining_
               (ID param_1,SEL param_2,char param_3,char param_4)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *self;
  char cVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  double *pdVar10;
  int iVar11;
  ID IVar12;
  ID IVar13;
  bool bVar14;
  undefined4 uVar15;
  uint uVar16;
  bool bVar17;
  double dVar18;
  
  IVar5 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar6 = ViewController::getChild_(IVar5,PTR_s_getChild__003822bc,1);
  op = PTR_s_getChildWithName__00382258;
  IVar7 = _objc_msgSend(IVar6,PTR_s_getChildWithName__00382258,&cf_superpowersCounter);
  if (IVar7 != 0) {
    _objc_msgSend(IVar6,PTR_s_removeChild__00382294);
  }
  cVar4 = CTRPreferences::isUnlimitedSuperpowersEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedSuperpowersEnabled_00382540);
  if (cVar4 != '\0') {
    IVar5 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xed,5);
    BaseElement::setName_(IVar5,PTR_s_setName__00382298,0x32d488);
    FUN_000720a0(IVar5,0xed,5);
    puVar3 = PTR_s_addChild__00382194;
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar10 = (double *)&DAT_00012358;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar10 = (double *)&DAT_00012360;
      }
      dVar18 = *pdVar10;
    }
    else {
      dVar18 = DAT_00012068;
    }
    *(float *)(*(int *)PTR_x_00320964 + IVar5) =
         (float)(dVar18 + (double)*(float *)(*(int *)PTR_x_00320964 + IVar5));
    _objc_msgSend(IVar6,puVar3,IVar5);
    IVar5 = _objc_msgSend(IVar6,op,&cf_buttonIdleShine);
    *(bool *)(IVar5 + *(int *)PTR_visible_003209d4) = param_4 != '\0';
    if (param_3 == '\0') {
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (param_1,PTR_s_animateSuperpowersCountChange_00382544);
    return;
  }
  IVar7 = _objc_msgSend((ID)PTR_Text_00387f10,PTR_s_alloc_0038215c);
  IVar8 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,9);
  IVar7 = Text::initWithFont_(IVar7,PTR_s_initWithFont__00382330,IVar8);
  IVar7 = _objc_msgSend(IVar7,PTR_s_autorelease_003822c0);
  Text::setAlignment_(IVar7,PTR_s_setAlignment__00382360,*(int *)PTR_DAT_0032093c);
  BaseElement::setName_(IVar7,PTR_s_setName__00382298,0x32d488);
  puVar2 = PTR_color_003209b4;
  *(char *)(IVar7 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
  puVar3 = PTR_blendingMode_003209b0;
  uVar1 = DAT_00315f20;
  iVar9 = *(int *)puVar2;
  *(undefined8 *)(iVar9 + IVar7) = DAT_00315f18;
  ((undefined8 *)(iVar9 + IVar7))[1] = uVar1;
  *(undefined4 *)(IVar7 + *(int *)puVar3) = 0;
  FUN_000720a0(IVar7,0xed,3);
  puVar3 = PTR_s_addChild__00382194;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar10 = (double *)&DAT_00012358;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar10 = (double *)&DAT_00012360;
    }
    dVar18 = *pdVar10;
  }
  else {
    dVar18 = DAT_00012068;
  }
  *(float *)(*(int *)PTR_x_00320964 + IVar7) =
       (float)(dVar18 + (double)*(float *)(*(int *)PTR_x_00320964 + IVar7));
  _objc_msgSend(IVar6,puVar3,IVar7);
  puVar3 = PTR_s_getSuperpowersCount_00382548;
  iVar11 = CTRPreferences::getSuperpowersCount
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowersCount_00382548);
  if ((int)iVar11 < 1) {
    Text::setString_(IVar7,PTR_s_setString__003822ec,0x32d2d8);
  }
  else {
    iVar11 = CTRPreferences::getSuperpowersCount((ID)PTR_CTRPreferences_00387f18,puVar3);
    puVar2 = PTR_scaleX_00320958;
    if ((int)iVar11 < 1000) {
      iVar11 = CTRPreferences::getSuperpowersCount((ID)PTR_CTRPreferences_00387f18,puVar3);
      puVar2 = PTR_scaleX_00320958;
      if ((int)iVar11 < 100) {
        uVar15 = 0x3f000000;
      }
      else {
        uVar15 = 0x3ecccccd;
      }
      *(undefined4 *)(*(int *)PTR_scaleY_0032095c + IVar7) = uVar15;
      iVar9 = *(int *)puVar2;
    }
    else {
      uVar15 = 0x3e6147ae;
      *(undefined4 *)(IVar7 + *(int *)PTR_scaleY_0032095c) = 0x3e6147ae;
      iVar9 = *(int *)puVar2;
    }
    *(undefined4 *)(IVar7 + iVar9) = uVar15;
    puVar2 = PTR__OBJC_CLASS___NSString_00387f00;
    iVar11 = CTRPreferences::getSuperpowersCount((ID)PTR_CTRPreferences_00387f18,puVar3);
    IVar8 = NSString::stringWithFormat_((ID)puVar2,PTR_s_stringWithFormat__003822e8,&cf__i,iVar11);
    Text::setString_(IVar7,PTR_s_setString__003822ec,IVar8);
    if (param_3 != '\0') {
      animateSuperpowersCountChange(param_1,PTR_s_animateSuperpowersCountChange_00382544);
    }
  }
  IVar7 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar2 = PTR_DAT_00320a64;
  IVar8 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getStringForKey__0038254c,
                        *(undefined4 *)PTR_DAT_00320a64);
  self = PTR__OBJC_CLASS___NSString_00387f00;
  op_00 = PTR_s_getPack_003824ac;
  IVar12 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
  op_01 = PTR_s_getLevel_003824b0;
  IVar13 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
  IVar12 = NSString::stringWithFormat_
                     ((ID)self,PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar12,IVar13);
  if (IVar8 == 0) {
    bVar17 = true;
  }
  else {
    IVar8 = NSString::isEqualToString_(IVar12,PTR_s_isEqualToString__00382170,IVar8);
    bVar17 = (IVar8 & 0xff) != 0;
  }
  IVar8 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getBooleanForKey__00382550,
                        *(undefined4 *)PTR_DAT_00320a68);
  if (IVar8 == 0) {
    IVar8 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getIntForKey__00382554,
                          *(undefined4 *)PTR_DAT_00320a60);
    uVar16 = 0;
    if (((int)IVar8 < 1) || (!bVar17)) goto LAB_00012240;
    bVar14 = shouldShowMagnetTutorial(param_1,PTR_s_shouldShowMagnetTutorial_00382518);
    if (bVar14 == 0) {
      _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_setString_forKey__00382558,IVar12,
                    *(undefined4 *)puVar2);
      uVar16 = 1;
      goto LAB_00012240;
    }
  }
  uVar16 = 0;
LAB_00012240:
  IVar6 = _objc_msgSend(IVar6,op,&cf_buttonIdleShine);
  puVar2 = PTR_visible_003209d4;
  uVar16 = uVar16 | param_4 != '\0';
  *(char *)(IVar6 + *(int *)PTR_visible_003209d4) = (char)uVar16;
  if ((param_4 == '\0') &&
     ((IVar8 = _objc_msgSend(IVar7,op_00), IVar8 != 0 ||
      (IVar8 = _objc_msgSend(IVar7,op_01), IVar8 != *(ID *)PTR_DAT_003209ac)))) {
    IVar8 = _objc_msgSend(IVar5,op,&cf_spTutorialFinger);
    _objc_msgSend(IVar8,PTR_s_setEnabled__0038225c,uVar16);
    IVar5 = _objc_msgSend(IVar5,op,&cf_spTutorialFinger);
    _objc_msgSend(IVar5,PTR_s_playTimeline__00382318,0);
  }
  cVar4 = CTRPreferences::getSuperpowerTutorialShown
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowerTutorialShown_0038255c);
  if ((((cVar4 == '\0') && (IVar5 = _objc_msgSend(IVar7,op_00), IVar5 == 0)) &&
      (IVar5 = _objc_msgSend(IVar7,op_01), IVar5 == *(ID *)PTR_DAT_003209ac)) &&
     (iVar11 = CTRPreferences::getSuperpowersCount((ID)PTR_CTRPreferences_00387f18,puVar3),
     0 < (int)iVar11)) {
    *(undefined1 *)(IVar6 + *(int *)puVar2) = 1;
  }
  return;
}



// ===== -[GameController animateSuperpowersCountChange] @ 0x12369 =====

/* Function Stack Size: 0x8 bytes */

void GameController::animateSuperpowersCountChange(ID param_1,SEL param_2)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  undefined1 auVar4 [20];
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  ID IVar8;
  ID IVar9;
  undefined8 in_stack_ffffffd8;
  
  IVar8 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar8 = ViewController::getChild_(IVar8,PTR_s_getChild__003822bc,1);
  IVar8 = _objc_msgSend(IVar8,PTR_s_getChildWithName__00382258,&cf_superpowersCounter);
  IVar9 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar9 = Timeline::initWithMaxKeyFramesOnTrack_
                    (IVar9,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
  puVar7 = PTR_s_addKeyFrame__00382310;
  puVar6 = PTR_scaleY_0032095c;
  puVar5 = PTR_scaleX_00320958;
  auVar4._4_4_ = *(undefined4 *)(*(int *)PTR_scaleY_0032095c + IVar8);
  auVar4._0_4_ = *(undefined4 *)(*(int *)PTR_scaleX_00320958 + IVar8);
  auVar4._8_8_ = in_stack_ffffffd8;
  auVar4._16_4_ = 0;
  KVar1.field2_0x8 = SUB204(auVar4 << 0x20,0);
  KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar4 << 0x20,4);
  KVar1.field0_0x0 = 0.0;
  KVar1.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar9,PTR_s_addKeyFrame__00382310,KVar1);
  KVar2.field3_0xc.field0.field0_0x0 =
       (float)((double)*(float *)(*(int *)puVar5 + IVar8) * DAT_000124e8);
  KVar2.field2_0x8 = 3;
  KVar2.field3_0xc.field0.field1_0x4 =
       (float)((double)*(float *)(*(int *)puVar6 + IVar8) * DAT_000124e8);
  KVar2.field3_0xc._8_8_ = in_stack_ffffffd8;
  KVar2.field0_0x0 = 0.15;
  KVar2.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar9,puVar7,KVar2);
  KVar3.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)(*(int *)puVar5 + IVar8);
  KVar3.field2_0x8 = 2;
  KVar3.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(IVar8 + *(int *)puVar6);
  KVar3.field3_0xc._8_8_ = in_stack_ffffffd8;
  KVar3.field0_0x0 = 0.15;
  KVar3.field1_0x4 = 2;
  Timeline::addKeyFrame_(IVar9,puVar7,KVar3);
  IVar9 = _objc_msgSend(IVar8,PTR_s_addTimeline__00382314,IVar9);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar8,PTR_s_playTimeline__00382318,IVar9);
  return;
}



// ===== -[GameController createGameView] @ 0x124f1 =====

/* Function Stack Size: 0x8 bytes */

void GameController::createGameView(ID param_1,SEL param_2)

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
  KeyFrame KVar13;
  KeyFrame KVar14;
  KeyFrame KVar15;
  KeyFrame KVar16;
  KeyFrame KVar17;
  KeyFrame KVar18;
  KeyFrame KVar19;
  undefined1 auVar20 [28];
  undefined1 auVar21 [28];
  undefined1 auVar22 [28];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [20];
  undefined1 auVar28 [20];
  undefined1 auVar29 [20];
  undefined1 auVar30 [20];
  undefined1 auVar31 [20];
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
  undefined *op;
  undefined *puVar48;
  undefined *puVar49;
  char cVar50;
  undefined8 *puVar51;
  ID IVar52;
  ID IVar53;
  ID IVar54;
  ID IVar55;
  ID IVar56;
  ID IVar57;
  ID IVar58;
  ID IVar59;
  ID IVar60;
  ID IVar61;
  ID IVar62;
  double *pdVar63;
  ID IVar64;
  ID IVar65;
  ID IVar66;
  ID IVar67;
  ID IVar68;
  int iVar69;
  undefined4 *puVar70;
  int iVar71;
  undefined4 uVar72;
  int iVar73;
  float extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined8 uVar74;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  ulonglong uVar75;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  undefined4 extraout_s1_07;
  undefined4 extraout_s1_08;
  undefined4 extraout_s1_09;
  undefined4 uVar76;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined8 uVar77;
  undefined4 extraout_s3_02;
  undefined8 uVar78;
  undefined4 extraout_s3_03;
  undefined4 extraout_s3_04;
  undefined4 extraout_s5;
  double dVar79;
  undefined8 uVar80;
  float fVar81;
  undefined8 unaff_d9;
  undefined8 uVar82;
  double dVar83;
  undefined4 uVar84;
  undefined4 uVar85;
  int local_a0;
  undefined1 auStack_78 [4];
  undefined4 local_74;
  undefined1 auStack_70 [4];
  undefined4 local_6c;
  undefined1 auStack_68 [4];
  float local_64;
  
  puVar46 = PTR_s_allocAndAutorelease_003822a4;
  puVar51 = (undefined8 *)(touchAddressMap + param_1);
  *puVar51 = 0;
  puVar51[1] = 0;
  *(undefined4 *)(puVar51 + 2) = 0;
  IVar52 = _objc_msgSend((ID)PTR_GameView_00387f74,puVar46);
  IVar52 = GameView::initFullscreen(IVar52,PTR_s_initFullscreen_00382560);
  puVar32 = PTR_s_create_00382148;
  IVar53 = _objc_msgSend((ID)PTR_GameScene_00387f78,PTR_s_create_00382148);
  *(ID *)(IVar53 + *(int *)PTR_gameController_00320a0c) = param_1;
  ::GameScene::setGameSceneDelegate_(IVar53,PTR_s_setGameSceneDelegate__00382564,param_1);
  puVar49 = PTR_s_addChild_withID__00382568;
  *(ID *)(param_1 + gameScene) = IVar53;
  BaseElement::addChild_withID_(IVar52,puVar49,IVar53,0);
  IVar54 = _objc_msgSend((ID)PTR_BaseElement_00387eec,puVar32);
  puVar34 = PTR_DAT_00320928;
  *(undefined4 *)(*(int *)PTR_width_00320960 + IVar54) = *(undefined4 *)PTR_DAT_00320928;
  puVar33 = PTR_DAT_00320924;
  *(undefined4 *)(*(int *)PTR_height_0032094c + IVar54) = *(undefined4 *)PTR_DAT_00320924;
  BaseElement::addChild_withID_(IVar52,puVar49,IVar54,1);
  puVar32 = PTR_s_createButtonWithImage_Quad1_Quad_0038256c;
  IVar55 = ::MenuController::createButtonWithImage_Quad1_Quad2_ID_Delegate_
                     ((ID)PTR_MenuController_00387ef4,
                      PTR_s_createButtonWithImage_Quad1_Quad_0038256c,0xdc,4,5,5,param_1);
  IVar56 = ::MenuController::createButtonWithImage_Quad1_Quad2_ID_Delegate_
                     ((ID)PTR_MenuController_00387ef4,puVar32,0xdc,0,1,1,param_1);
  puVar38 = PTR_s_createWithResID_Quad__00382348;
  IVar57 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xed,1);
  IVar58 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,0);
  IVar59 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,1);
  IVar60 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,0);
  FUN_000720a0(IVar57,0xed,1);
  FUN_000720a0(IVar58,0xed,0);
  FUN_000720a0(IVar59,0xed,1);
  FUN_000720a0(IVar60,0xed,0);
  IVar61 = _objc_msgSend((ID)PTR_ToggleButton_00387f7c,puVar46);
  puVar39 = PTR_s_initWithUpElement1_DownElement1__00382570;
  IVar57 = ToggleButton::initWithUpElement1_DownElement1_UpElement2_DownElement2_andID_
                     (IVar61,PTR_s_initWithUpElement1_DownElement1__00382570,IVar60,IVar59,IVar58,
                      IVar57,9);
  puVar44 = PTR_s_setDelegate__00382240;
  puVar42 = PTR_x_00320964;
  puVar37 = PTR_DAT_00320944;
  puVar32 = PTR_DAT_00320914;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar63 = (double *)&DAT_00012a98;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar63 = (double *)&DAT_00012aa0;
    }
    dVar83 = *pdVar63;
  }
  else {
    dVar83 = DAT_00012a90;
  }
  *(float *)(*(int *)PTR_x_00320964 + IVar57) =
       (float)(dVar83 + (double)*(float *)(*(int *)PTR_x_00320964 + IVar57));
  ToggleButton::setDelegate_(IVar57,puVar44,param_1);
  puVar45 = PTR_s_setName__00382298;
  BaseElement::setName_(IVar57,PTR_s_setName__00382298,0x32d4c8);
  IVar58 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,1);
  IVar59 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,0);
  IVar60 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,1);
  IVar61 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,0);
  FUN_000720a0(IVar58,0xec,1);
  FUN_000720a0(IVar59,0xec,0);
  FUN_000720a0(IVar60,0xec,1);
  FUN_000720a0(IVar61,0xec,0);
  IVar62 = _objc_msgSend((ID)PTR_ToggleButton_00387f7c,puVar46);
  IVar58 = ToggleButton::initWithUpElement1_DownElement1_UpElement2_DownElement2_andID_
                     (IVar62,puVar39,IVar61,IVar60,IVar59,IVar58,0x10);
  dVar79 = DAT_00012aa8;
  dVar83 = DAT_00012aa8;
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00012ab0;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00012ab8;
    }
    dVar83 = *pdVar63;
  }
  *(float *)(*(int *)puVar42 + IVar58) =
       (float)(dVar83 + (double)*(float *)(*(int *)puVar42 + IVar58));
  ToggleButton::setDelegate_(IVar58,puVar44,param_1);
  BaseElement::setName_(IVar58,puVar45,0x32d4d8);
  IVar59 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,3);
  BaseElement::setName_(IVar59,puVar45,0x32d4e8);
  FUN_000720a0(IVar59,0xec,3);
  puVar43 = PTR_visible_003209d4;
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00012ab0;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00012ab8;
    }
    dVar79 = *pdVar63;
  }
  *(float *)(*(int *)puVar42 + IVar59) =
       (float)(dVar79 + (double)*(float *)(*(int *)puVar42 + IVar59));
  *(undefined1 *)(IVar59 + *(int *)puVar43) = 0;
  IVar60 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar46);
  puVar36 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar60 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar60,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,7);
  puVar47 = PTR_s_addKeyFrame__00382310;
  KVar3.field3_0xc.field0.field1_0x4 = 0.4;
  KVar3._8_8_ = 0x3ecccccd00000000;
  KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar3.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar3.field0_0x0 = 0.0;
  KVar3.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar60,PTR_s_addKeyFrame__00382310,KVar3);
  iVar73 = 3;
  auVar26 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar25 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar24 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar23 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  do {
    auVar27._16_4_ = 0;
    auVar27._0_16_ = auVar23;
    KVar4.field2_0x8 = SUB204(auVar27 << 0x20,0);
    KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar27 << 0x20,4);
    KVar4.field0_0x0 = 0.5;
    KVar4.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar60,puVar47,KVar4);
    KVar5.field3_0xc.field0.field1_0x4 = 0.4;
    KVar5._8_8_ = 0x3ecccccd00000000;
    KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
    KVar5.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
    KVar5.field0_0x0 = 0.5;
    KVar5.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar60,puVar47,KVar5);
    puVar41 = PTR_s_setTimelineLoopType__00382574;
    iVar73 = iVar73 + -1;
  } while (iVar73 != 0);
  Timeline::setTimelineLoopType_(IVar60,PTR_s_setTimelineLoopType__00382574,1);
  op = PTR_s_addTimeline__00382314;
  BaseElement::addTimeline_(IVar59,PTR_s_addTimeline__00382314,IVar60);
  puVar48 = PTR_s_playTimeline__00382318;
  BaseElement::playTimeline_(IVar59,PTR_s_playTimeline__00382318,0);
  cVar50 = CTRPreferences::isUnlimitedMagnetsEnabled
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedMagnetsEnabled_003824ec);
  if (cVar50 == '\0') {
    IVar60 = _objc_msgSend((ID)PTR_Text_00387f10,PTR_s_alloc_0038215c);
    IVar61 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,9);
    IVar60 = Text::initWithFont_(IVar60,PTR_s_initWithFont__00382330,IVar61);
    IVar60 = _objc_msgSend(IVar60,PTR_s_autorelease_003822c0);
    puVar35 = PTR_color_003209b4;
    *(char *)(IVar60 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
    puVar40 = PTR_blendingMode_003209b0;
    uVar74 = DAT_00315f20;
    iVar73 = *(int *)puVar35;
    *(undefined8 *)(iVar73 + IVar60) = DAT_00315f18;
    ((undefined8 *)(iVar73 + IVar60))[1] = uVar74;
    puVar35 = PTR_scaleY_0032095c;
    *(undefined4 *)(IVar60 + *(int *)puVar40) = 0;
    puVar40 = PTR_scaleX_00320958;
    *(undefined4 *)(IVar60 + *(int *)puVar35) = 0x3f000000;
    puVar35 = PTR_DAT_0032093c;
    *(undefined4 *)(IVar60 + *(int *)puVar40) = 0x3f000000;
    Text::setAlignment_(IVar60,PTR_s_setAlignment__00382360,*(int *)puVar35);
    FUN_000720a0(IVar60,0xec,4);
  }
  else {
    IVar60 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xec,5);
    FUN_000720a0(IVar60,0xec,5);
  }
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00012ab0;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00012ab8;
    }
    dVar83 = *pdVar63;
  }
  else {
    dVar83 = DAT_00012aa8;
  }
  *(float *)(IVar60 + *(int *)puVar42) =
       (float)(dVar83 + (double)*(float *)(IVar60 + *(int *)puVar42));
  BaseElement::setName_(IVar60,puVar45,0x32d458);
  IVar61 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,0);
  IVar62 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,1);
  IVar64 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,0);
  IVar65 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,1);
  FUN_000720a0(IVar62,0xe7,1);
  FUN_000720a0(IVar61,0xe7,0);
  FUN_000720a0(IVar65,0xe7,1);
  FUN_000720a0(IVar64,0xe7,0);
  IVar66 = _objc_msgSend((ID)PTR_ToggleButton_00387f7c,puVar46);
  IVar61 = ToggleButton::initWithUpElement1_DownElement1_UpElement2_DownElement2_andID_
                     (IVar66,puVar39,IVar61,IVar62,IVar64,IVar65,0xf);
  ToggleButton::setDelegate_(IVar61,puVar44,param_1);
  BaseElement::setName_(IVar61,puVar45,0x32d4f8);
  puVar39 = PTR_blendingMode_003209b0;
  *(undefined4 *)(IVar61 + *(int *)PTR_blendingMode_003209b0) = 1;
  IVar62 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,1);
  FUN_000720a0(IVar62,0xe7,1);
  BaseElement::setName_(IVar62,puVar45,0x32d508);
  IVar64 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar46);
  IVar64 = Timeline::initWithMaxKeyFramesOnTrack_(IVar64,puVar36,8);
  KVar6.field3_0xc.field0.field1_0x4 = 0.4;
  KVar6._8_8_ = 0x3ecccccd00000000;
  KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar6.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar6.field0_0x0 = 0.0;
  KVar6.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar47,KVar6);
  iVar73 = 3;
  do {
    auVar28._16_4_ = 0;
    auVar28._0_16_ = auVar24;
    KVar7.field2_0x8 = SUB204(auVar28 << 0x20,0);
    KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar28 << 0x20,4);
    KVar7.field0_0x0 = 0.5;
    KVar7.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar64,puVar47,KVar7);
    KVar8.field3_0xc.field0.field1_0x4 = 0.4;
    KVar8._8_8_ = 0x3ecccccd00000000;
    KVar8.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
    KVar8.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
    KVar8.field0_0x0 = 0.5;
    KVar8.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar64,puVar47,KVar8);
    iVar73 = iVar73 + -1;
  } while (iVar73 != 0);
  auVar29._16_4_ = 0;
  auVar29._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
  KVar9.field2_0x8 = SUB204(auVar29 << 0x20,0);
  KVar9.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar29 << 0x20,4);
  KVar9.field0_0x0 = 0.5;
  KVar9.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar47,KVar9);
  BaseElement::addTimeline_(IVar62,op,IVar64);
  BaseElement::playTimeline_(IVar62,puVar48,0);
  *(undefined1 *)(IVar62 + *(int *)PTR_passTransformationsToChilds_003209bc) = 1;
  *(undefined1 *)(IVar62 + *(int *)puVar43) = 0;
  IVar64 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,2);
  FUN_000720a0(IVar64,0xe7,2);
  puVar35 = PTR_s_addChild__00382194;
  BaseElement::addChild_(IVar62,PTR_s_addChild__00382194,IVar64);
  IVar64 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,4);
  BaseElement::setName_(IVar64,puVar45,0x32d518);
  *(undefined1 *)(IVar64 + *(int *)puVar43) = 0;
  IVar65 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar46);
  IVar65 = Timeline::initWithMaxKeyFramesOnTrack_(IVar65,puVar36,7);
  KVar10.field3_0xc.field0.field1_0x4 = 0.4;
  KVar10._8_8_ = 0x3ecccccd00000000;
  KVar10.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar10.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar10.field0_0x0 = 0.0;
  KVar10.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar65,puVar47,KVar10);
  iVar73 = 3;
  do {
    auVar30._16_4_ = 0;
    auVar30._0_16_ = auVar25;
    KVar11.field2_0x8 = SUB204(auVar30 << 0x20,0);
    KVar11.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar30 << 0x20,4);
    KVar11.field0_0x0 = 0.5;
    KVar11.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar65,puVar47,KVar11);
    KVar12.field3_0xc.field0.field1_0x4 = 0.4;
    KVar12._8_8_ = 0x3ecccccd00000000;
    KVar12.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
    KVar12.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
    KVar12.field0_0x0 = 0.5;
    KVar12.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar65,puVar47,KVar12);
    iVar73 = iVar73 + -1;
  } while (iVar73 != 0);
  Timeline::setTimelineLoopType_(IVar65,puVar41,1);
  BaseElement::addTimeline_(IVar64,op,IVar65);
  BaseElement::playTimeline_(IVar64,puVar48,0);
  FUN_000720a0(IVar64,0xed,4);
  dVar79 = DAT_00013330;
  dVar83 = DAT_00013330;
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00013e28;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00013e30;
    }
    dVar83 = *pdVar63;
  }
  *(float *)(*(int *)puVar42 + IVar64) =
       (float)(dVar83 + (double)*(float *)(*(int *)puVar42 + IVar64));
  IVar65 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,2);
  BaseElement::setName_(IVar65,puVar45,0x32d498);
  FUN_000720a0(IVar65,0xed,2);
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00013e28;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00013e30;
    }
    dVar79 = *pdVar63;
  }
  *(float *)(*(int *)puVar42 + IVar65) =
       (float)(dVar79 + (double)*(float *)(*(int *)puVar42 + IVar65));
  IVar66 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar46);
  IVar66 = Timeline::initWithMaxKeyFramesOnTrack_(IVar66,puVar36,3);
  KVar13.field3_0xc.field0.field1_0x4 = 0.4;
  KVar13._8_8_ = 0x3ecccccd00000000;
  KVar13.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar13.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar13.field0_0x0 = 0.0;
  KVar13.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar66,puVar47,KVar13);
  auVar31._16_4_ = 0;
  auVar31._0_16_ = auVar26;
  KVar14.field2_0x8 = SUB204(auVar31 << 0x20,0);
  KVar14.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar31 << 0x20,4);
  KVar14.field0_0x0 = 0.5;
  KVar14.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar66,puVar47,KVar14);
  uVar84 = 0x3ecccccd;
  uVar85 = 0x3ecccccd;
  KVar15.field3_0xc.field0.field1_0x4 = 0.4;
  KVar15._8_8_ = 0x3ecccccd00000000;
  KVar15.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar15.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar15.field0_0x0 = 0.5;
  KVar15.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar66,puVar47,KVar15);
  Timeline::setTimelineLoopType_(IVar66,puVar41,1);
  BaseElement::addTimeline_(IVar65,op,IVar66);
  BaseElement::playTimeline_(IVar65,puVar48,0);
  puVar43 = PTR_s_isUnlimitedSuperpowersEnabled_00382540;
  cVar50 = CTRPreferences::isUnlimitedSuperpowersEnabled
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedSuperpowersEnabled_00382540);
  if (cVar50 == '\0') {
    IVar66 = _objc_msgSend((ID)PTR_Text_00387f10,PTR_s_alloc_0038215c);
    IVar67 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,9);
    IVar66 = Text::initWithFont_(IVar66,PTR_s_initWithFont__00382330,IVar67);
    IVar66 = _objc_msgSend(IVar66,PTR_s_autorelease_003822c0);
    uVar74 = DAT_00315f20;
    iVar73 = *(int *)PTR_color_003209b4;
    *(undefined8 *)(iVar73 + IVar66) = DAT_00315f18;
    ((undefined8 *)(iVar73 + IVar66))[1] = uVar74;
    puVar36 = PTR_scaleY_0032095c;
    *(undefined4 *)(IVar66 + *(int *)puVar39) = 0;
    puVar41 = PTR_scaleX_00320958;
    *(undefined4 *)(IVar66 + *(int *)puVar36) = 0x3f000000;
    puVar36 = PTR_DAT_0032093c;
    *(undefined4 *)(IVar66 + *(int *)puVar41) = 0x3f000000;
    Text::setAlignment_(IVar66,PTR_s_setAlignment__00382360,*(int *)puVar36);
    FUN_000720a0(IVar66,0xed,3);
    *(char *)(IVar66 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
  }
  else {
    IVar66 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xed,5);
    FUN_000720a0(IVar66,0xed,5);
  }
  if ((*puVar37 & *puVar32) == 0) {
    pdVar63 = (double *)&DAT_00013e28;
    if (*puVar37 != 0 || *puVar32 != 0) {
      pdVar63 = (double *)&DAT_00013e30;
    }
    dVar83 = *pdVar63;
  }
  else {
    dVar83 = DAT_00013330;
  }
  *(float *)(*(int *)puVar42 + IVar66) =
       (float)(dVar83 + (double)*(float *)(*(int *)puVar42 + IVar66));
  BaseElement::setName_(IVar66,puVar45,0x32d488);
  puVar36 = PTR_s_sharedRootController_003823dc;
  IVar67 = Application::sharedRootController
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar40 = PTR_CTRPreferences_00387f18;
  puVar41 = PTR_s_getPack_003824ac;
  IVar68 = _objc_msgSend(IVar67,PTR_s_getPack_003824ac);
  puVar48 = PTR_s_getLevel_003824b0;
  IVar67 = _objc_msgSend(IVar67,PTR_s_getLevel_003824b0);
  cVar50 = CTRPreferences::getHintUsedForPack_level_
                     ((ID)puVar40,PTR_s_getHintUsedForPack_level__00382534,IVar68,IVar67);
  if (cVar50 == '\0') {
    cVar50 = CTRPreferences::isUnlimitedHintsEnabled
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedHintsEnabled_00382538);
    if (cVar50 == '\0') {
      IVar67 = _objc_msgSend((ID)PTR_Text_00387f10,PTR_s_alloc_0038215c);
      IVar68 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,9);
      IVar67 = Text::initWithFont_(IVar67,PTR_s_initWithFont__00382330,IVar68);
      IVar67 = _objc_msgSend(IVar67,PTR_s_autorelease_003822c0);
      Text::setAlignment_(IVar67,PTR_s_setAlignment__00382360,*(int *)PTR_DAT_0032093c);
      FUN_000720a0(IVar67,0xe7,3);
      puVar40 = PTR_color_003209b4;
      *(char *)(IVar67 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
      uVar74 = DAT_00315f20;
      iVar73 = *(int *)puVar40;
      *(undefined8 *)(iVar73 + IVar67) = DAT_00315f18;
      ((undefined8 *)(iVar73 + IVar67))[1] = uVar74;
      puVar40 = PTR_scaleY_0032095c;
      *(undefined4 *)(IVar67 + *(int *)puVar39) = 0;
      puVar39 = PTR_scaleX_00320958;
      *(undefined4 *)(IVar67 + *(int *)puVar40) = 0x3f000000;
      *(undefined4 *)(IVar67 + *(int *)puVar39) = 0x3f000000;
    }
    else {
      IVar67 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,4);
      FUN_000720a0(IVar67,0xe7,4);
    }
  }
  else {
    IVar67 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xe7,5);
    *(char *)(IVar67 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
    FUN_000720a0(IVar67,0xe7,5);
  }
  BaseElement::setName_(IVar67,puVar45,0x32d478);
  BaseElement::addChild_withID_(IVar54,puVar49,IVar55,5);
  BaseElement::addChild_withID_(IVar54,puVar49,IVar56,1);
  BaseElement::addChild_(IVar54,puVar35,IVar57);
  BaseElement::addChild_(IVar54,puVar35,IVar58);
  BaseElement::addChild_(IVar54,puVar35,IVar65);
  BaseElement::addChild_(IVar54,puVar35,IVar64);
  BaseElement::addChild_(IVar54,puVar35,IVar59);
  BaseElement::addChild_(IVar54,puVar35,IVar66);
  BaseElement::addChild_(IVar54,puVar35,IVar61);
  BaseElement::addChild_(IVar54,puVar35,IVar62);
  BaseElement::addChild_(IVar54,puVar35,IVar67);
  BaseElement::addChild_(IVar54,puVar35,IVar60);
  IVar53 = ::GameScene::createHudStars(IVar53,PTR_s_createHudStars_00382578);
  BaseElement::addChild_(IVar54,puVar35,IVar53);
  IVar53 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar38,0xde,0xe);
  puVar39 = PTR_parentAnchor_00320954;
  uVar72 = *(undefined4 *)PTR_DAT_00320980;
  bVar1 = (byte)*(undefined4 *)PTR_DAT_0032093c | (byte)uVar72;
  *(byte *)(IVar53 + *(int *)PTR_parentAnchor_00320954) = bVar1;
  puVar38 = PTR_anchor_00320948;
  *(byte *)(IVar53 + *(int *)PTR_anchor_00320948) = bVar1;
  BaseElement::setName_(IVar53,puVar45,0x32d528);
  IVar54 = _objc_msgSend((ID)PTR_Text_00387f10,puVar46);
  IVar55 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,10);
  IVar54 = Text::initWithFont_(IVar54,PTR_s_initWithFont__00382330,IVar55);
  iVar73 = mapNameLabel;
  *(ID *)(param_1 + mapNameLabel) = IVar54;
  IVar54 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar36);
  puVar36 = PTR_CTRPreferences_00387f18;
  IVar55 = _objc_msgSend(IVar54,puVar41);
  IVar54 = _objc_msgSend(IVar54,puVar48);
  iVar69 = CTRPreferences::getScoreForPack_Level_
                     ((ID)puVar36,PTR_s_getScoreForPack_Level__0038257c,IVar55,IVar54);
  puVar41 = PTR__OBJC_CLASS___NSString_00387f00;
  puVar36 = PTR_s_getString__00382334;
  IVar55 = *(ID *)(param_1 + iVar73);
  IVar54 = CTRResourceMgr::getString_
                     ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0017);
  IVar54 = NSString::stringWithFormat_
                     ((ID)puVar41,PTR_s_stringWithFormat__003822e8,&cf_____d,IVar54,iVar69);
  _objc_msgSend(IVar55,PTR_s_setString__003822ec,IVar54);
  uVar76 = 0x41200000;
  bVar2 = (byte)*(undefined4 *)PTR_DAT_003209a8 | (byte)uVar72;
  *(byte *)(*(int *)(param_1 + iVar73) + *(int *)puVar39) = bVar2;
  *(byte *)(*(int *)(param_1 + iVar73) + *(int *)puVar38) = bVar2;
  cVar50 = *puVar32;
  if (cVar50 != '\0') {
    uVar76 = 0x41a00000;
  }
  *(undefined4 *)(*(int *)puVar42 + *(int *)(param_1 + iVar73)) = uVar76;
  puVar41 = PTR_y_00320968;
  uVar76 = 0xc0a00000;
  if (cVar50 != '\0') {
    uVar76 = 0xc1200000;
  }
  *(undefined4 *)(*(int *)PTR_y_00320968 + *(int *)(param_1 + iVar73)) = uVar76;
  BaseElement::addChild_(IVar53,puVar35,*(ID *)(param_1 + iVar73));
  IVar54 = _objc_msgSend((ID)PTR_VBox_00387ef0,puVar46);
  IVar54 = VBox::initWithOffset_Align_Width_
                     (IVar54,PTR_s_initWithOffset_Align_Width__003822a8,*(float *)puVar34,0x40a00000
                      ,extraout_s1);
  iVar73 = pauseMenuButtonsBox;
  *(ID *)(param_1 + pauseMenuButtonsBox) = IVar54;
  BaseElement::setName_(IVar54,puVar45,0x32d548);
  puVar45 = PTR_MenuController_00387ef4;
  IVar54 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar36,0x2e0029);
  puVar34 = PTR_s_createButtonWithText_ID_Delegate_00382580;
  IVar54 = ::MenuController::createButtonWithText_ID_Delegate_
                     ((ID)puVar45,PTR_s_createButtonWithText_ID_Delegate_00382580,IVar54,0,param_1);
  _objc_msgSend(*(ID *)(param_1 + iVar73),puVar35,IVar54);
  puVar45 = PTR_MenuController_00387ef4;
  IVar54 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar36,0x2e002b);
  IVar54 = ::MenuController::createButtonWithText_ID_Delegate_((ID)puVar45,puVar34,IVar54,2,param_1)
  ;
  _objc_msgSend(*(ID *)(param_1 + iVar73),puVar35,IVar54);
  puVar45 = PTR_MenuController_00387ef4;
  IVar54 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar36,0x2e002c);
  local_a0 = 3;
  IVar54 = ::MenuController::createButtonWithText_ID_Delegate_((ID)puVar45,puVar34,IVar54,3,param_1)
  ;
  _objc_msgSend(*(ID *)(param_1 + iVar73),puVar35,IVar54);
  *(byte *)(*(int *)(param_1 + iVar73) + *(int *)puVar39) = bVar1;
  *(byte *)(*(int *)(param_1 + iVar73) + *(int *)puVar38) = bVar1;
  cVar50 = CTRPreferences::isUnlimitedSuperpowersEnabled((ID)PTR_CTRPreferences_00387f18,puVar43);
  uVar76 = extraout_s1_00;
  uVar72 = extraout_s3;
  if (cVar50 == '\0') {
    IVar54 = ::MenuController::createButton2WithImage_Quad1_Quad2_ID_Delegate_
                       ((ID)PTR_MenuController_00387ef4,
                        PTR_s_createButton2WithImage_Quad1_Qua_00382584,0xe4,0,1,10,param_1);
    _objc_msgSend(*(ID *)(param_1 + iVar73),puVar35,IVar54);
    local_a0 = 4;
    uVar76 = extraout_s1_01;
    uVar72 = extraout_s3_00;
  }
  puVar34 = PTR_DAT_003209a4;
  puVar70 = &DAT_00013e40;
  if (*puVar32 != '\0') {
    puVar70 = &DAT_00013e44;
  }
  *(undefined4 *)(*(int *)(param_1 + iVar73) + *(int *)puVar41) = *puVar70;
  if (*puVar34 != '\0') {
    puVar70 = (undefined4 *)(*(int *)(param_1 + iVar73) + *(int *)puVar41);
    uVar74 = FloatVectorAdd(CONCAT44(uVar72,*puVar70),CONCAT44(uVar76,DAT_00013b50),2);
    *puVar70 = (int)uVar74;
  }
  BaseElement::addChild_(IVar53,puVar35,*(ID *)(param_1 + iVar73));
  BaseElement::addChild_withID_(IVar52,puVar49,IVar53,2);
  ViewController::addView_withID_(param_1,PTR_s_addView_withID__00382588,IVar52,0);
  updateSuperpowersCountAnimated_(param_1,PTR_s_updateSuperpowersCountAnimated__0038258c,'\0');
  updateHintsCountAnimated_(param_1,PTR_s_updateHintsCountAnimated__00382590,'\0');
  updateCandyMagnetCountAnimate_(param_1,PTR_s_updateCandyMagnetCountAnimate__00382594,0);
  IVar53 = _objc_msgSend((ID)PTR_BoxOpenClose_00387f80,puVar46);
  IVar53 = BoxOpenClose::initWithButtonDelegate_
                     (IVar53,PTR_s_initWithButtonDelegate__00382598,param_1);
  *(ID *)(IVar53 + *(int *)PTR_delegate_003209d8) = param_1;
  BaseElement::addChild_withID_(IVar52,puVar49,IVar53,5);
  IVar52 = BannerSystemsManager::sharedInstance
                     ((ID)PTR_BannerSystemsManager_00387f84,PTR_s_sharedInstance_0038259c);
  BannerSystemsManager::fetchXML(IVar52,PTR_s_fetchXML_003825a0);
  IVar52 = BannerSystemsManager::getBannerSystemWithType_location_
                     (IVar52,PTR_s_getBannerSystemWithType_location_003825a4,0x32d558,0x32d568);
  IVar53 = _objc_msgSend(IVar52,PTR_s_haveBannersToShow_003825a8);
  if ((IVar53 & 0xff) != 0) {
    IVar53 = _objc_msgSend((ID)PTR_CurtainBanner_00387f88,PTR_s_alloc_0038215c);
    IVar52 = CurtainBanner::initWithBannerSystem_
                       (IVar53,PTR_s_initWithBannerSystem__003825ac,IVar52);
    *(ID *)(param_1 + curtainBanner) = IVar52;
    CurtainBanner::setDelegate_(IVar52,puVar44,param_1);
    FUN_00071ad4(auStack_68,8,0);
    FUN_00071ad4(auStack_70,0x11,3);
    FUN_00071ad4(auStack_78,0x12,0);
    puVar38 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
    puVar46 = PTR_s_setTouchIncreaseLeft_Right_Top_B_003825b0;
    puVar44 = PTR_s_getChild__003822bc;
    puVar34 = PTR_timelineLoopType_00320a58;
    dVar83 = DAT_00013e38;
    uVar74 = FloatVectorAdd(CONCAT44((int)((ulonglong)dVar79 >> 0x20),local_6c),
                            CONCAT44(extraout_s1_02,local_74),2);
    bVar1 = *puVar32;
    bVar2 = *puVar37;
    dVar79 = DAT_00013e20;
    if (((bVar2 & bVar1) == 0) && (dVar79 = 10.0, bVar2 != 0 || bVar1 != 0)) {
      dVar79 = 20.0;
    }
    IVar52 = *(ID *)(param_1 + iVar73);
    uVar77 = CONCAT44(extraout_s5,*(undefined4 *)(*(int *)puVar41 + IVar52));
    uVar80 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar74 >> 0x20),
                                     (float)((double)(float)uVar74 + dVar79)),uVar77,2,0x20);
    uVar74 = FloatVectorSub(CONCAT44(extraout_s3_01,*(undefined4 *)puVar33),uVar77,2,0x20);
    uVar77 = FixedToFP(CONCAT44(local_a0,local_a0),0,0,0,0x20);
    uVar74 = FloatVectorSub(uVar74,uVar80,2,0x20);
    dVar79 = DAT_00013e20;
    if (((bVar2 & bVar1) == 0) && (dVar79 = 10.0, bVar1 != 0 || bVar2 != 0)) {
      dVar79 = 20.0;
    }
    fVar81 = (float)((double)((float)uVar74 / (float)uVar77) - dVar79);
    if (local_64 < fVar81) {
      fVar81 = local_64;
    }
    uVar82 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),fVar81);
    uVar77 = FloatVectorMult(uVar77,uVar82,2,0x20);
    if ((float)uVar77 < (float)uVar74) {
      uVar74 = FloatVectorSub(uVar74,uVar77,2,0x20);
      uVar80 = FloatVectorAdd(uVar80,CONCAT44((int)((ulonglong)uVar74 >> 0x20),(float)uVar74 / 3.0),
                              2);
    }
    iVar71 = 0;
    while( true ) {
      IVar52 = _objc_msgSend(IVar52,puVar44);
      _objc_msgSend(IVar52,puVar46,0x41700000,0x41700000,0,0);
      IVar53 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar38,3);
      *(undefined4 *)(IVar53 + *(int *)puVar34) = 0;
      uVar74 = FPToFixed(CONCAT44(extraout_s1_03,*(undefined4 *)(*(int *)puVar41 + IVar52)),0,0,3,
                         0x20);
      uVar77 = FPToFixed(CONCAT44(extraout_s3_02,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar74 = FixedToFP(uVar74,0,0,0,0x20);
      uVar77 = FixedToFP(uVar77,0,0,0,0x20);
      auVar20._4_4_ = (int)uVar77;
      auVar20._0_4_ = 1;
      auVar20._8_4_ = (int)uVar74;
      auVar20._12_4_ = uVar84;
      auVar20._16_4_ = uVar85;
      auVar20._20_8_ = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,(KeyFrame)(auVar20 << 0x40));
      uVar74 = FixedToFP(CONCAT44(iVar71,iVar71),0,0,0,0x20);
      uVar75 = FPToFixed(CONCAT44(extraout_s1_04,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar74 = FloatVectorMult(uVar82,uVar74,2,0x20);
      uVar74 = FloatVectorAdd(uVar80,uVar74,2);
      dVar79 = dVar83;
      if (((*puVar37 & *puVar32) == 0) && (dVar79 = 10.0, *puVar37 != 0 || *puVar32 != 0)) {
        dVar79 = 20.0;
      }
      uVar78 = FixedToFP((uVar75 << 0x20) + (uVar75 & 0xffffffff),0,0,0,0x20);
      uVar77 = FixedToFP(CONCAT44((int)(uVar75 >> 0x20),
                                  (int)(longlong)((double)(float)uVar74 + dVar79)),0,0,0,0x20);
      KVar16.field3_0xc.field0.field0_0x0 = (float)(int)uVar78;
      KVar16.field2_0x8 = 3;
      KVar16.field3_0xc.field0.field1_0x4 = (float)(int)uVar77;
      KVar16.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar84;
      KVar16.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar85;
      KVar16.field0_0x0 = 0.25;
      KVar16.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,KVar16);
      uVar77 = FPToFixed(uVar74,0,0,3,0x20);
      uVar78 = FixedToFP(uVar77,0,0,0,0x20);
      uVar77 = FPToFixed(CONCAT44(extraout_s1_05,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar77 = FixedToFP(uVar77,0,0,0,0x20);
      KVar17.field3_0xc.field0.field0_0x0 = (float)(int)uVar77;
      KVar17.field2_0x8 = 3;
      KVar17.field3_0xc.field0.field1_0x4 = (float)(int)uVar78;
      KVar17.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar84;
      KVar17.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar85;
      KVar17.field0_0x0 = 0.15;
      KVar17.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,KVar17);
      _objc_msgSend(IVar52,op,IVar53);
      IVar53 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar38,3);
      *(undefined4 *)(IVar53 + *(int *)puVar34) = 0;
      uVar77 = FPToFixed(CONCAT44(extraout_s1_06,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar77 = FixedToFP(uVar77,0,0,0,0x20);
      auVar21._4_4_ = (int)uVar77;
      auVar21._0_4_ = 1;
      auVar21._8_4_ = (int)uVar78;
      auVar21._12_4_ = uVar84;
      auVar21._16_4_ = uVar85;
      auVar21._20_8_ = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,(KeyFrame)(auVar21 << 0x40));
      uVar75 = FPToFixed(CONCAT44(extraout_s1_07,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      dVar79 = dVar83;
      if (((*puVar37 & *puVar32) == 0) && (dVar79 = 10.0, *puVar37 != 0 || *puVar32 != 0)) {
        dVar79 = 20.0;
      }
      uVar77 = FixedToFP((uVar75 << 0x20) + (uVar75 & 0xffffffff),0,0,0,0x20);
      uVar74 = FixedToFP(CONCAT44((int)(uVar75 >> 0x20),
                                  (int)(longlong)((double)(float)uVar74 + dVar79)),0,0,0,0x20);
      KVar18.field3_0xc.field0.field0_0x0 = (float)(int)uVar77;
      KVar18.field2_0x8 = 3;
      KVar18.field3_0xc.field0.field1_0x4 = (float)(int)uVar74;
      KVar18.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar84;
      KVar18.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar85;
      KVar18.field0_0x0 = 0.15;
      KVar18.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,KVar18);
      uVar74 = FPToFixed(CONCAT44(extraout_s1_08,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar77 = FPToFixed(CONCAT44(extraout_s3_03,*(undefined4 *)(*(int *)puVar41 + IVar52)),0,0,3,
                         0x20);
      uVar74 = FixedToFP(uVar74,0,0,0,0x20);
      uVar77 = FixedToFP(uVar77,0,0,0,0x20);
      KVar19.field3_0xc.field0.field0_0x0 = (float)(int)uVar74;
      KVar19.field2_0x8 = 3;
      KVar19.field3_0xc.field0.field1_0x4 = (float)(int)uVar77;
      KVar19.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar84;
      KVar19.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar85;
      KVar19.field0_0x0 = 0.25;
      KVar19.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,KVar19);
      _objc_msgSend(IVar52,op,IVar53);
      IVar53 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar38,1);
      uVar77 = FPToFixed(CONCAT44(extraout_s3_04,*(undefined4 *)(*(int *)puVar41 + IVar52)),0,0,3,
                         0x20);
      uVar74 = FPToFixed(CONCAT44(extraout_s1_09,*(undefined4 *)(*(int *)puVar42 + IVar52)),0,0,3,
                         0x20);
      uVar77 = FixedToFP(uVar77,0,0,0,0x20);
      uVar74 = FixedToFP(uVar74,0,0,0,0x20);
      auVar22._4_4_ = (int)uVar74;
      auVar22._0_4_ = 1;
      auVar22._8_4_ = (int)uVar77;
      auVar22._12_4_ = uVar84;
      auVar22._16_4_ = uVar85;
      auVar22._20_8_ = 0;
      Timeline::addKeyFrame_(IVar53,puVar47,(KeyFrame)(auVar22 << 0x40));
      _objc_msgSend(IVar52,op,IVar53);
      iVar71 = iVar71 + 1;
      if (local_a0 <= iVar71) break;
      IVar52 = *(ID *)(param_1 + iVar73);
    }
  }
  return;
}



// ===== -[GameController fadeButtons:] @ 0x13e49 =====

/* Function Stack Size: 0xc bytes */

void GameController::fadeButtons_(ID param_1,SEL param_2,char param_3)

{
  undefined *puVar1;
  ID IVar2;
  
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar1 = PTR_s_getChild__003822bc;
  IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,1);
  ViewController::getChild_(IVar2,puVar1,1);
  ViewController::getChild_(IVar2,puVar1,5);
  puVar1 = PTR_s_getChildWithName__00382258;
  _objc_msgSend(IVar2,PTR_s_getChildWithName__00382258,&cf_playHintButton);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar2,puVar1,&cf_hintsCounter);
  return;
}



// ===== -[GameController initGameView] @ 0x13ebd =====

/* Function Stack Size: 0x8 bytes */

void GameController::initGameView(ID param_1,SEL param_2)

{
  setPaused_(param_1,PTR_s_setPaused__00382520,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_levelFirstStart_003825b8);
  return;
}



// ===== -[GameController openInternalLink:] @ 0x13eed =====

/* Function Stack Size: 0xc bytes */

void GameController::openInternalLink_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *op;
  undefined *puVar2;
  undefined *op_00;
  undefined *self;
  ID IVar3;
  ID IVar4;
  int local_38 [4];
  cfstringStruct *local_28;
  cfstringStruct *local_24;
  
  op = PTR_s_isEqualToString__00382170;
  IVar3 = _objc_msgSend(param_3,PTR_s_isEqualToString__00382170,&cf_lk_sp);
  if ((IVar3 & 0xff) != 0) {
    IVar3 = Application::sharedPreferences
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
    puVar1 = PTR_iap_0032096c;
    IVar4 = _objc_msgSend(*(ID *)(IVar3 + *(int *)PTR_iap_0032096c),
                          PTR_s_checkInAppPurchaseEnabled_00382264);
    puVar2 = PTR_SuperpowersBuyPopup_00387f8c;
    if (IVar4 == 1) {
      IVar3 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
      IVar3 = SuperpowersBuyPopup::createAndShowWithView_andDelegate_
                        ((ID)puVar2,PTR_s_createAndShowWithView_andDelegat_003825bc,IVar3,param_1);
      *(ID *)(param_1 + popup) = IVar3;
      puVar1 = PTR_CTRRootController_00387f6c;
      local_24 = &cf_sp;
      local_28 = &cf_tab;
      IVar3 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,local_38 + 5,local_38 + 4,1
                        );
      CTRRootController::logEvent_withParameters_
                ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32d588,IVar3);
    }
    else {
      IVar4 = *(ID *)(IVar3 + *(int *)puVar1);
      IVar3 = CTRResourceMgr::getString_
                        ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0098);
      _objc_msgSend(IVar4,PTR_s_showInAppPurchaseDisabledPopupWi_003825c0,IVar3);
    }
  }
  puVar1 = PTR_s_rangeOfString__00382340;
  if (param_3 == 0) {
    local_38[3] = 0;
    local_38[2] = 0;
    ::MenuController::openInternalAppLink_withDelegate_
              ((ID)PTR_MenuController_00387ef4,PTR_s_openInternalAppLink_withDelegate_003825c4,0,
               param_1);
    local_38[1] = 0;
    local_38[0] = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)(local_38 + 2),param_3,PTR_s_rangeOfString__00382340,&cf_lk_app
                       );
    if (local_38[2] == 0) {
      ::MenuController::openInternalAppLink_withDelegate_
                ((ID)PTR_MenuController_00387ef4,PTR_s_openInternalAppLink_withDelegate_003825c4,
                 param_3,param_1);
    }
    _objc_msgSend_stret((undefined *)local_38,param_3,puVar1,&cf_http);
    if (local_38[0] != 0) goto LAB_00014268;
  }
  IVar3 = _objc_msgSend(param_3,PTR_s_hasPrefix__00382344,&cf_http___www_facebook_com_);
  puVar2 = PTR_s_sharedApplication_003825c8;
  IVar4 = UIApplication::sharedApplication
                    ((ID)PTR__OBJC_CLASS___UIApplication_00387f90,PTR_s_sharedApplication_003825c8);
  self = PTR__OBJC_CLASS___NSURL_00387f94;
  puVar1 = PTR_s_stringWithFormat__003822e8;
  if ((IVar3 & 0xff) == 0) {
    IVar3 = NSURL::URLWithString_
                      ((ID)PTR__OBJC_CLASS___NSURL_00387f94,PTR_s_URLWithString__003825cc,param_3);
    UIApplication::openURL_(IVar4,PTR_s_openURL__003825d8,IVar3);
  }
  else {
    IVar3 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf_____,&cf_fb___profile_,&cf_159526264081185);
    op_00 = PTR_s_URLWithString__003825cc;
    IVar3 = NSURL::URLWithString_((ID)self,PTR_s_URLWithString__003825cc,IVar3);
    IVar4 = UIApplication::canOpenURL_(IVar4,PTR_s_canOpenURL__003825d0,IVar3);
    IVar3 = param_3;
    if ((IVar4 & 0xff) != 0) {
      IVar3 = _objc_msgSend(param_3,PTR_s_stringByReplacingOccurrencesOfSt_003825d4,
                            &cf_http___www_facebook_com_,&cf___);
      IVar3 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar1,&cf_____,&cf_fb___profile_,
                         IVar3);
    }
    IVar4 = UIApplication::sharedApplication((ID)PTR__OBJC_CLASS___UIApplication_00387f90,puVar2);
    IVar3 = NSURL::URLWithString_((ID)PTR__OBJC_CLASS___NSURL_00387f94,op_00,IVar3);
    UIApplication::openURL_(IVar4,PTR_s_openURL__003825d8,IVar3);
  }
LAB_00014268:
  IVar3 = _objc_msgSend(0x32d618,op,param_3);
  if ((IVar3 & 0xff) != 0) {
    IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar3 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,5);
    *(undefined4 *)(IVar3 + *(int *)PTR_delegate_003209d8) = 0;
    *(undefined4 *)(param_1 + exitCode) = 3;
    CTRSoundMgr::stopAll((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopAll_003825dc);
    levelQuit(param_1,PTR_s_levelQuit_003825e0);
  }
  return;
}



// ===== -[GameController startNextLevel] @ 0x14301 =====

/* Function Stack Size: 0x8 bytes */

void GameController::startNextLevel(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID IVar3;
  ID IVar4;
  bool bVar5;
  
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar4 = _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_getBooleanForKey__00382550,
                        *(undefined4 *)PTR_DAT_00320a5c);
  if (IVar4 == 1) {
    CTRSoundMgr::playMusic_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playMusic__00382510,0x178);
  }
  puVar1 = PTR_s_deactivateSuperpowers_003825e4;
  *(undefined1 *)(param_1 + playHint) = 0;
  deactivateSuperpowers(param_1,puVar1);
  bVar5 = lastLevelInPack(param_1,PTR_s_lastLevelInPack_003825e8);
  if ((bVar5 == 1) && (IVar2 = _objc_msgSend(IVar2,PTR_s_isPicker_003825ec), IVar2 == 0)) {
    IVar2 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,1);
    *(undefined1 *)(IVar2 + *(int *)PTR_touchable_003209cc) = 0;
    _objc_msgSend(param_1,PTR_s_performSelector_withObject_after_003825f0,PTR_s_deactivate_00382234,
                  0,0x9999999a,0x3fb99999);
  }
  else {
    IVar2 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,0);
    _objc_msgSend(IVar2,PTR_s_loadNextMap_003825f4);
    levelStart(param_1,PTR_s_levelStart_003825f8);
    levelStarted(param_1,PTR_s_levelStarted_003825fc);
    _objc_msgSend(IVar2,PTR_s_forceSPUsingIfNeeded_00382600);
    bVar5 = shouldShowMagnetTutorial(param_1,PTR_s_shouldShowMagnetTutorial_00382518);
    if (bVar5 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_showTutorialForMagnet_0038251c);
      return;
    }
  }
  return;
}



// ===== -[GameController showInterstitial] @ 0x144d5 =====

/* Function Stack Size: 0x8 bytes */

char GameController::showInterstitial(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  undefined *op_00;
  char cVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  
  puVar1 = PTR_s_sharedRootController_003823dc;
  IVar4 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar5 = BannerSystemsManager::sharedInstance
                    ((ID)PTR_BannerSystemsManager_00387f84,PTR_s_sharedInstance_0038259c);
  IVar5 = BannerSystemsManager::getBannerSystemWithType_location_
                    (IVar5,PTR_s_getBannerSystemWithType_location_003825a4,0x32d628,0x32d638);
  puVar2 = PTR_s_getPack_003824ac;
  IVar6 = _objc_msgSend(IVar4,PTR_s_getPack_003824ac);
  op = PTR_s_getLevel_003824b0;
  IVar4 = _objc_msgSend(IVar4,PTR_s_getLevel_003824b0);
  IVar4 = _objc_msgSend(IVar5,PTR_s_getBannerToShowAfterPack_Level__00382604,IVar6,IVar4);
  _objc_msgSend(IVar4,PTR_s_setDelegate__00382240,param_1);
  if (IVar4 == 0) {
    IVar4 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getStringForKey__0038254c,
                          &cf_bms_game_parameter_interstitials_period);
    if ((IVar4 != 0) && (IVar4 = _objc_msgSend(IVar4,PTR_s_intValue_00382180), 0 < (int)IVar4)) {
      CTRPreferences::getResultScreenShownCount
                ((ID)PTR_CTRPreferences_00387f18,PTR_s_getResultScreenShownCount_00382614);
    }
    cVar3 = '\0';
  }
  else {
    IVar5 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar6 = _objc_msgSend(IVar5,PTR_s_childsCount_00382608);
    ViewController::addChild_withID_(IVar5,PTR_s_addChild_withID__00382568,IVar4,IVar6 + 1);
    op_00 = PTR_s_identifier_0038260c;
    *(ID *)(param_1 + interstitial) = IVar4;
    IVar4 = _objc_msgSend(IVar4,op_00);
    IVar5 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar1);
    IVar6 = _objc_msgSend(IVar5,puVar2);
    IVar5 = _objc_msgSend(IVar5,op);
    IVar5 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf__d__d,IVar6,IVar5);
    IVar6 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getIntForKey__00382554,
                          &cf_Interstitial_times_shown);
    _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_setInt_forKey__00382610,IVar6 + 1,
                  &cf_Interstitial_times_shown);
    puVar2 = PTR__OBJC_CLASS___NSDictionary_00387f44;
    puVar1 = PTR_s_numberWithInt__00382480;
    IVar4 = NSNumber::numberWithInt_
                      ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,IVar4);
    IVar6 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,IVar6 + 1);
    IVar4 = NSDictionary::dictionaryWithObjectsAndKeys_
                      ((ID)puVar2,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar4,&cf_banner_id,
                       IVar5,&cf_level,IVar6,&cf_timesshown,0);
    CTRRootController::logEvent_withParameters_
              ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,0x32d688,
               IVar4);
    cVar3 = '\x01';
  }
  return cVar3;
}



// ===== -[GameController closeInterstitial] @ 0x14799 =====

/* Function Stack Size: 0x8 bytes */

void GameController::closeInterstitial(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  bool bVar7;
  
  IVar5 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar6 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  bVar7 = lastLevelInPack(param_1,PTR_s_lastLevelInPack_003825e8);
  if ((bVar7 == 1) && (IVar6 = _objc_msgSend(IVar6,PTR_s_isPicker_003825ec), IVar6 == 0)) {
    IVar5 = ViewController::getChild_(IVar5,PTR_s_getChild__003822bc,1);
    *(undefined1 *)(IVar5 + *(int *)PTR_touchable_003209cc) = 0;
    _objc_msgSend(param_1,PTR_s_performSelector_withObject_after_003825f0,PTR_s_deactivate_00382234,
                  0,0x9999999a,0x3fc99999);
  }
  else {
    puVar3 = PTR_s_getChild__003822bc;
    IVar6 = ViewController::getChild_(IVar5,PTR_s_getChild__003822bc,0);
    _objc_msgSend(IVar6,PTR_s_loadNextMap_003825f4);
    levelStart(param_1,PTR_s_levelStart_003825f8);
    levelStarted(param_1,PTR_s_levelStarted_003825fc);
    puVar2 = PTR_updateable_003209d0;
    puVar1 = PTR_touchable_003209cc;
    *(undefined1 *)(IVar6 + *(int *)PTR_touchable_003209cc) = 1;
    *(undefined1 *)(IVar6 + *(int *)puVar2) = 1;
    IVar5 = ViewController::getChild_(IVar5,puVar3,1);
    *(undefined1 *)(IVar5 + *(int *)puVar1) = 1;
  }
  IVar5 = UIApplication::sharedApplication
                    ((ID)PTR__OBJC_CLASS___UIApplication_00387f90,PTR_s_sharedApplication_003825c8);
  UIApplication::setStatusBarHidden_withAnimation_
            (IVar5,PTR_s_setStatusBarHidden_withAnimation_00382618,1,1);
  iVar4 = interstitial;
  IVar5 = *(ID *)(*(int *)(param_1 + interstitial) + *(int *)PTR_parent_00320950);
  *(undefined1 *)(*(int *)(param_1 + interstitial) + *(int *)PTR_touchable_003209cc) = 0;
  _objc_msgSend(IVar5,PTR_s_performSelector_withObject_after_003825f0,PTR_s_removeChild__00382294,
                *(undefined4 *)(param_1 + iVar4),0x9999999a,0x3fb99999);
  *(undefined4 *)(param_1 + iVar4) = 0;
  return;
}



// ===== -[GameController interstitialActionButtonPressed] @ 0x14985 =====

/* Function Stack Size: 0x8 bytes */

void GameController::interstitialActionButtonPressed(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  int local_40 [4];
  cfstringStruct *local_30;
  cfstringStruct *local_2c;
  int local_28 [2];
  
  iVar4 = interstitial;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + interstitial),PTR_s_url_0038261c);
  if (IVar5 == 0) {
    local_28[1] = 0;
    local_28[0] = 0;
LAB_000149e6:
    IVar6 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar6 = ViewController::getChild_(IVar6,PTR_s_getChild__003822bc,0);
    IVar7 = Application::sharedPreferences
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
    puVar1 = PTR_iap_0032096c;
    IVar8 = _objc_msgSend(*(ID *)(IVar7 + *(int *)PTR_iap_0032096c),
                          PTR_s_checkInAppPurchaseEnabled_00382264);
    puVar2 = PTR_dimTime_00320a04;
    if (IVar8 == 1) {
      *(undefined4 *)(tmpDimTime + param_1) = *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar6);
      puVar1 = PTR_updateable_003209d0;
      *(undefined4 *)(IVar6 + *(int *)puVar2) = 0;
      *(undefined1 *)(IVar6 + *(int *)puVar1) = 0;
      puVar1 = PTR_SuperpowersBuyPopup_00387f8c;
      IVar6 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
      IVar6 = SuperpowersBuyPopup::createAndShowWithView_andDelegate_
                        ((ID)puVar1,PTR_s_createAndShowWithView_andDelegat_003825bc,IVar6,param_1);
      *(ID *)(param_1 + popup) = IVar6;
      puVar1 = PTR_CTRRootController_00387f6c;
      local_2c = &cf_sp;
      local_30 = &cf_tab;
      IVar6 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,local_40 + 5,local_40 + 4,1
                        );
      CTRRootController::logEvent_withParameters_
                ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32d588,IVar6);
    }
    else {
      IVar7 = *(ID *)(IVar7 + *(int *)puVar1);
      IVar6 = CTRResourceMgr::getString_
                        ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0098);
      _objc_msgSend(IVar7,PTR_s_showInAppPurchaseDisabledPopupWi_003825c0,IVar6);
    }
  }
  else {
    _objc_msgSend_stret((undefined *)(local_40 + 6),IVar5,PTR_s_rangeOfString__00382340,&cf_lk_sp);
    if (local_28[0] == 0) goto LAB_000149e6;
  }
  IVar6 = _objc_msgSend(0x32d618,PTR_s_isEqualToString__00382170,IVar5);
  if ((IVar6 & 0xff) != 0) {
    IVar6 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar6 = ViewController::getChild_(IVar6,PTR_s_getChild__003822bc,5);
    *(undefined4 *)(IVar6 + *(int *)PTR_delegate_003209d8) = 0;
    *(undefined4 *)(param_1 + exitCode) = 3;
    CTRSoundMgr::stopAll((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopAll_003825dc);
    levelQuit(param_1,PTR_s_levelQuit_003825e0);
  }
  puVar1 = PTR_s_rangeOfString__00382340;
  if (IVar5 == 0) {
    local_40[3] = 0;
    local_40[2] = 0;
    ::MenuController::openInternalAppLink_withDelegate_
              ((ID)PTR_MenuController_00387ef4,PTR_s_openInternalAppLink_withDelegate_003825c4,0,
               param_1);
    local_40[1] = 0;
    local_40[0] = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)(local_40 + 2),IVar5,PTR_s_rangeOfString__00382340,&cf_lk_app);
    if (local_40[2] == 0) {
      ::MenuController::openInternalAppLink_withDelegate_
                ((ID)PTR_MenuController_00387ef4,PTR_s_openInternalAppLink_withDelegate_003825c4,
                 IVar5,param_1);
    }
    _objc_msgSend_stret((undefined *)local_40,IVar5,puVar1,&cf_http);
    if (local_40[0] != 0) goto LAB_00014e3c;
  }
  IVar6 = _objc_msgSend(IVar5,PTR_s_hasPrefix__00382344,&cf_http___www_facebook_com_);
  puVar2 = PTR_s_sharedApplication_003825c8;
  IVar7 = UIApplication::sharedApplication
                    ((ID)PTR__OBJC_CLASS___UIApplication_00387f90,PTR_s_sharedApplication_003825c8);
  puVar3 = PTR__OBJC_CLASS___NSURL_00387f94;
  puVar1 = PTR_s_stringWithFormat__003822e8;
  if ((IVar6 & 0xff) == 0) {
    IVar5 = NSURL::URLWithString_
                      ((ID)PTR__OBJC_CLASS___NSURL_00387f94,PTR_s_URLWithString__003825cc,IVar5);
    UIApplication::openURL_(IVar7,PTR_s_openURL__003825d8,IVar5);
  }
  else {
    IVar6 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf_____,&cf_fb___profile_,&cf_159526264081185);
    op = PTR_s_URLWithString__003825cc;
    IVar6 = NSURL::URLWithString_((ID)puVar3,PTR_s_URLWithString__003825cc,IVar6);
    IVar6 = UIApplication::canOpenURL_(IVar7,PTR_s_canOpenURL__003825d0,IVar6);
    if ((IVar6 & 0xff) != 0) {
      IVar5 = _objc_msgSend(IVar5,PTR_s_stringByReplacingOccurrencesOfSt_003825d4,
                            &cf_http___www_facebook_com_,&cf___);
      IVar5 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar1,&cf_____,&cf_fb___profile_,
                         IVar5);
    }
    IVar6 = UIApplication::sharedApplication((ID)PTR__OBJC_CLASS___UIApplication_00387f90,puVar2);
    IVar5 = NSURL::URLWithString_((ID)PTR__OBJC_CLASS___NSURL_00387f94,op,IVar5);
    UIApplication::openURL_(IVar6,PTR_s_openURL__003825d8,IVar5);
  }
  closeInterstitial(param_1,PTR_s_closeInterstitial_00382620);
LAB_00014e3c:
  puVar1 = PTR_s_getIntForKey__00382554;
  IVar5 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getIntForKey__00382554,
                        &cf_Interstitial_times_pressed);
  _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_setInt_forKey__00382610,IVar5 + 1,
                &cf_Interstitial_times_pressed);
  IVar5 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,puVar1,&cf_Interstitial_times_shown);
  IVar6 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
  IVar7 = _objc_msgSend(IVar6,PTR_s_getPack_003824ac);
  IVar6 = _objc_msgSend(IVar6,PTR_s_getLevel_003824b0);
  IVar6 = NSString::stringWithFormat_
                    ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar7,IVar6);
  puVar3 = PTR__OBJC_CLASS___NSNumber_00387f58;
  puVar2 = PTR__OBJC_CLASS___NSDictionary_00387f44;
  IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_identifier_0038260c);
  puVar1 = PTR_s_numberWithInt__00382480;
  IVar7 = NSNumber::numberWithInt_((ID)puVar3,PTR_s_numberWithInt__00382480,IVar7);
  IVar5 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,IVar5);
  IVar5 = NSDictionary::dictionaryWithObjectsAndKeys_
                    ((ID)puVar2,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar7,&cf_banner_id,
                     IVar6,&cf_level,IVar5,&cf_timesshown,0);
  CTRRootController::logEvent_withParameters_
            ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,0x32d6b8,
             IVar5);
  return;
}



// ===== -[GameController interstitialCancelButtonPressed] @ 0x14fcd =====

/* Function Stack Size: 0x8 bytes */

void GameController::interstitialCancelButtonPressed(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_closeInterstitial_00382620);
  return;
}



// ===== -[GameController createTutorialForMagnet] @ 0x14fe1 =====

/* Function Stack Size: 0x8 bytes */

void GameController::createTutorialForMagnet(ID param_1,SEL param_2)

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
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar33 [20];
  undefined1 auVar34 [20];
  undefined1 auVar35 [20];
  undefined1 auVar36 [20];
  undefined1 auVar37 [20];
  undefined1 auVar38 [20];
  undefined1 auVar39 [20];
  undefined1 auVar40 [20];
  undefined1 auVar41 [20];
  undefined1 auVar42 [20];
  undefined1 auVar43 [20];
  undefined1 auVar44 [20];
  undefined1 auVar45 [20];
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
  undefined *op;
  undefined *puVar57;
  undefined *puVar58;
  undefined *puVar59;
  undefined *puVar60;
  undefined *puVar61;
  ID IVar62;
  BaseElement *this;
  ID IVar63;
  ID IVar64;
  ID IVar65;
  ID IVar66;
  undefined8 *puVar67;
  ID IVar68;
  undefined4 uVar69;
  undefined4 *puVar70;
  undefined8 *puVar71;
  undefined4 *puVar72;
  undefined4 uVar73;
  int iVar74;
  undefined4 uVar75;
  Vector extraout_d0;
  Vector extraout_d0_00;
  Vector VVar76;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined8 extraout_d0_01;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined8 extraout_d0_02;
  undefined4 extraout_s1_06;
  undefined4 extraout_s1_07;
  undefined4 uVar77;
  undefined4 extraout_s3;
  undefined8 uVar78;
  undefined4 extraout_s3_00;
  undefined8 extraout_d1;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined8 extraout_d1_00;
  undefined4 extraout_s3_04;
  undefined8 unaff_d8;
  undefined8 unaff_d9;
  undefined8 uVar79;
  double dVar80;
  undefined8 uVar81;
  undefined8 uVar82;
  double dVar83;
  SEL local_38;
  undefined4 local_34;
  
  puVar49 = PTR_s_getView__003824e0;
  IVar62 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar46 = PTR_s_create_00382148;
  this = (BaseElement *)_objc_msgSend((ID)PTR_BaseElement_00387eec,PTR_s_create_00382148);
  if (IVar62 == 0) {
    local_34 = 0;
    local_38 = (SEL)0x0;
    VVar76 = extraout_d0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_38,IVar62,PTR_s_size_00382624);
    VVar76 = extraout_d0_00;
  }
  BaseElement::setSize_(this,(ID)PTR_s_setSize__00382628,local_38,VVar76);
  ViewController::addChild_withID_(IVar62,PTR_s_addChild_withID__00382568,(ID)this,3);
  IVar62 = _objc_msgSend((ID)PTR_RectangleElement_00387f9c,puVar46);
  puVar51 = PTR_width_00320960;
  puVar46 = PTR_height_0032094c;
  puVar48 = PTR_DAT_00320928;
  puVar47 = PTR_DAT_00320924;
  *(undefined4 *)(*(int *)PTR_width_00320960 + IVar62) = *(undefined4 *)PTR_DAT_00320928;
  puVar52 = PTR_visible_003209d4;
  *(undefined4 *)(*(int *)puVar46 + IVar62) = *(undefined4 *)puVar47;
  puVar50 = PTR_color_003209b4;
  *(undefined1 *)(IVar62 + *(int *)puVar52) = 0;
  iVar74 = IVar62 + *(int *)puVar50;
  *(undefined4 *)(IVar62 + *(int *)puVar50) = 0;
  *(undefined4 *)(iVar74 + 4) = 0;
  puVar56 = PTR_s_setName__00382298;
  *(undefined4 *)(iVar74 + 8) = 0;
  *(undefined4 *)(iVar74 + 0xc) = 0x3f333333;
  BaseElement::setName_(IVar62,puVar56,0x32d6c8);
  IVar63 = ViewController::getView_(param_1,puVar49,0);
  IVar63 = _objc_msgSend(IVar63,PTR_s_getChildWithName__00382258,&cf_candyMagnetButton);
  puVar60 = PTR_s_createWithResID_Quad__00382348;
  puVar53 = PTR_y_00320968;
  puVar52 = PTR_x_00320964;
  uVar79 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                    *(undefined4 *)(*(int *)PTR_y_00320968 + IVar63));
  uVar78 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),
                    *(undefined4 *)(IVar63 + *(int *)PTR_x_00320964));
  IVar63 = Image::createWithResID_Quad_
                     ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xec,1);
  IVar64 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xec,0);
  IVar65 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xec,1);
  IVar66 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xec,0);
  uVar81 = DAT_00015be8;
  iVar74 = *(int *)puVar50;
  *(undefined8 *)(iVar74 + IVar66) = DAT_00015be0;
  ((undefined8 *)(iVar74 + IVar66))[1] = uVar81;
  puVar71 = (undefined8 *)(IVar64 + *(int *)puVar50);
  puVar67 = (undefined8 *)(*(int *)puVar50 + IVar66);
  uVar81 = puVar67[1];
  *puVar71 = *puVar67;
  puVar71[1] = uVar81;
  FUN_000720a0(IVar63,0xec,1);
  FUN_000720a0(IVar64,0xec,0);
  FUN_000720a0(IVar65,0xec,1);
  FUN_000720a0(IVar66,0xec,0);
  op = PTR_s_allocAndAutorelease_003822a4;
  IVar68 = _objc_msgSend((ID)PTR_ToggleButton_00387f7c,PTR_s_allocAndAutorelease_003822a4);
  IVar63 = ToggleButton::initWithUpElement1_DownElement1_UpElement2_DownElement2_andID_
                     (IVar68,PTR_s_initWithUpElement1_DownElement1__00382570,IVar66,IVar65,IVar64,
                      IVar63,0x11);
  ToggleButton::setDelegate_(IVar63,PTR_s_setDelegate__00382240,param_1);
  BaseElement::setName_(IVar63,puVar56,0x32d6d8);
  uVar81 = FloatVectorAdd(uVar78,CONCAT44(extraout_s1,*(undefined4 *)(*(int *)puVar52 + IVar63)),2);
  *(undefined4 *)(*(int *)puVar52 + IVar63) = (int)uVar81;
  uVar81 = FloatVectorAdd(uVar79,CONCAT44((int)((ulonglong)uVar81 >> 0x20),
                                          *(undefined4 *)(*(int *)puVar53 + IVar63)),2);
  *(undefined4 *)(*(int *)puVar53 + IVar63) = (int)uVar81;
  puVar54 = PTR_s_addChild__00382194;
  BaseElement::addChild_(IVar62,PTR_s_addChild__00382194,IVar63);
  puVar55 = PTR_s_setEnabled__0038225c;
  BaseElement::setEnabled_(IVar62,PTR_s_setEnabled__0038225c,0);
  IVar63 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xec,2);
  BaseElement::setName_(IVar63,puVar56,0x32d498);
  IVar64 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xec,2);
  BaseElement::setName_(IVar64,puVar56,0x32d518);
  Image::doRestoreCutTransparency(IVar64,PTR_s_doRestoreCutTransparency_0038262c);
  FUN_000720a0(IVar64,0xec,2);
  FUN_000720a0(IVar63,0xec,2);
  IVar65 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  puVar57 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar65 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar65,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,3);
  puVar58 = PTR_s_addKeyFrame__00382310;
  KVar3.field3_0xc.field0.field1_0x4 = 0.4;
  KVar3._8_8_ = 0x3ecccccd00000000;
  KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar3.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar3.field0_0x0 = 0.0;
  KVar3.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar65,PTR_s_addKeyFrame__00382310,KVar3);
  uVar73 = *(undefined4 *)(PTR_DAT_0032098c + 8);
  uVar69 = *(undefined4 *)(PTR_DAT_0032098c + 0xc);
  auVar31 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar30 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar27 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar26 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar25 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar24 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  auVar33._16_4_ = 0;
  auVar33._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
  KVar4.field2_0x8 = SUB204(auVar33 << 0x20,0);
  KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar33 << 0x20,4);
  KVar4.field0_0x0 = 0.5;
  KVar4.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar65,puVar58,KVar4);
  KVar5.field3_0xc.field0.field1_0x4 = 0.4;
  KVar5._8_8_ = 0x3ecccccd00000000;
  KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar5.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar5.field0_0x0 = 0.5;
  KVar5.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar65,puVar58,KVar5);
  puVar61 = PTR_s_setTimelineLoopType__00382574;
  Timeline::setTimelineLoopType_(IVar65,PTR_s_setTimelineLoopType__00382574,1);
  puVar59 = PTR_s_addTimeline__00382314;
  BaseElement::addTimeline_(IVar64,PTR_s_addTimeline__00382314,IVar65);
  puVar49 = PTR_s_playTimeline__00382318;
  BaseElement::playTimeline_(IVar64,PTR_s_playTimeline__00382318,0);
  IVar64 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar64 = Timeline::initWithMaxKeyFramesOnTrack_(IVar64,puVar57,3);
  KVar6.field3_0xc.field0.field1_0x4 = 0.4;
  KVar6._8_8_ = 0x3ecccccd00000000;
  KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar6.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar6.field0_0x0 = 0.0;
  KVar6.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar58,KVar6);
  auVar34._16_4_ = 0;
  auVar34._0_16_ = auVar24;
  KVar7.field2_0x8 = SUB204(auVar34 << 0x20,0);
  KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar34 << 0x20,4);
  KVar7.field0_0x0 = 0.5;
  KVar7.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar58,KVar7);
  KVar8.field3_0xc.field0.field1_0x4 = 0.4;
  KVar8._8_8_ = 0x3ecccccd00000000;
  KVar8.field3_0xc.field4.field0_0x0.field2_0x8 = 0.4;
  KVar8.field3_0xc.field4.field0_0x0.field3_0xc = 0.4;
  KVar8.field0_0x0 = 0.5;
  KVar8.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar58,KVar8);
  Timeline::setTimelineLoopType_(IVar64,puVar61,1);
  BaseElement::addTimeline_(IVar63,puVar59,IVar64);
  BaseElement::playTimeline_(IVar63,puVar49,0);
  uVar81 = FloatVectorAdd(uVar78,CONCAT44(extraout_s1_00,*(undefined4 *)(*(int *)puVar52 + IVar63)),
                          2);
  *(undefined4 *)(*(int *)puVar52 + IVar63) = (int)uVar81;
  uVar81 = FloatVectorAdd(uVar79,CONCAT44((int)((ulonglong)uVar81 >> 0x20),
                                          *(undefined4 *)(*(int *)puVar53 + IVar63)),2);
  *(undefined4 *)(*(int *)puVar53 + IVar63) = (int)uVar81;
  BaseElement::addChild_(IVar62,puVar54,IVar63);
  IVar63 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xe3,9);
  BaseElement::setName_(IVar63,puVar56,0x32d6e8);
  *(undefined4 *)(IVar63 + *(int *)PTR_rotation_003209c0) = 0xc1700000;
  uVar81 = FloatVectorMult(CONCAT44(extraout_s1_01,*(undefined4 *)(*(int *)puVar51 + IVar63)),
                           0xbf000000bf000000,2,0x20);
  *(int *)(*(int *)PTR_rotationCenterX_003209c4 + IVar63) = (int)uVar81;
  puVar49 = PTR_DAT_00320944;
  uVar81 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar81 >> 0x20),
                                    *(undefined4 *)(*(int *)puVar46 + IVar63)),0xbf000000bf000000,2,
                           0x20);
  *(int *)(*(int *)PTR_rotationCenterY_003209c8 + IVar63) = (int)uVar81;
  puVar50 = PTR_scaleX_00320958;
  puVar46 = PTR_DAT_00320914;
  if ((*puVar49 & *PTR_DAT_00320914) == 0) {
    puVar72 = &DAT_00015c18;
    puVar70 = &DAT_00015c10;
    if (*puVar49 != 0 || *PTR_DAT_00320914 != 0) {
      puVar70 = &DAT_00015c14;
      puVar72 = &DAT_00015c1c;
    }
    uVar75 = *puVar70;
    uVar77 = *puVar72;
  }
  else {
    uVar75 = DAT_00015694;
    uVar77 = DAT_00015698;
  }
  uVar78 = FloatVectorAdd(uVar78,CONCAT44(extraout_s3,uVar77),2);
  uVar81 = FloatVectorAdd(uVar79,CONCAT44((int)((ulonglong)uVar81 >> 0x20),uVar75),2);
  *(undefined4 *)(IVar63 + *(int *)PTR_scaleY_0032095c) = 0x3f19999a;
  *(undefined4 *)(IVar63 + *(int *)puVar50) = 0x3f19999a;
  *(int *)(*(int *)puVar52 + IVar63) = (int)uVar78;
  *(int *)(*(int *)puVar53 + IVar63) = (int)uVar81;
  IVar64 = _objc_msgSend((ID)PTR_Timeline_00387f08,op,(int)uVar81);
  IVar64 = Timeline::initWithMaxKeyFramesOnTrack_(IVar64,puVar57,0x1f);
  auVar35._16_4_ = 0;
  auVar35._0_16_ = auVar25;
  KVar9.field2_0x8 = SUB204(auVar35 << 0x20,0);
  KVar9.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar35 << 0x20,4);
  KVar9.field0_0x0 = 4.0;
  KVar9.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar64,puVar58,KVar9);
  bVar1 = *puVar46;
  if ((*puVar49 & bVar1) == 0) {
    uVar81 = 0x40e0000040e00000;
    uVar75 = 0x41600000;
    if (*puVar49 != 0 || bVar1 != 0) {
      uVar81 = 0x40e0000041600000;
    }
  }
  else {
    uVar81 = 0x41e0000041e00000;
    uVar75 = extraout_s1_02;
  }
  uVar78 = FPToFixed(CONCAT44(extraout_s3_00,*(undefined4 *)(*(int *)puVar52 + IVar63)),0,0,3,0x20);
  uVar79 = FPToFixed(CONCAT44(uVar75,*(undefined4 *)(*(int *)puVar53 + IVar63)),0,0,3,0x20);
  uVar78 = FixedToFP(uVar78,0,0,0,0x20);
  uVar79 = FixedToFP(uVar79,0,0,0,0x20);
  Timeline::addKeyFrame_
            (IVar64,puVar58,
             (KeyFrame)
             (ZEXT1628(CONCAT412(uVar69,CONCAT48(uVar73,CONCAT44((int)uVar79,(int)uVar78)))) << 0x60
             ));
  iVar74 = 7;
  uVar79 = extraout_d0_01;
  uVar78 = extraout_d1;
  do {
    uVar78 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar78 >> 0x20),
                                     *(undefined4 *)(*(int *)puVar53 + IVar63)),uVar81,2,0x20);
    uVar79 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar79 >> 0x20),
                                     *(undefined4 *)(*(int *)puVar52 + IVar63)),uVar81,2,0x20);
    uVar82 = FPToFixed(uVar78,0,0,3,0x20);
    uVar78 = FPToFixed(uVar79,0,0,3,0x20);
    uVar79 = FixedToFP(uVar82,0,0,0,0x20);
    uVar78 = FixedToFP(uVar78,0,0,0,0x20);
    KVar10.field3_0xc.field0.field0_0x0 = (float)(int)uVar78;
    KVar10.field2_0x8 = 3;
    KVar10.field3_0xc.field0.field1_0x4 = (float)(int)uVar79;
    KVar10.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar73;
    KVar10.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar69;
    KVar10.field0_0x0 = 0.25;
    KVar10.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar64,puVar58,KVar10);
    uVar78 = FPToFixed(CONCAT44(extraout_s1_03,*(undefined4 *)(*(int *)puVar52 + IVar63)),0,0,3,0x20
                      );
    uVar79 = FPToFixed(CONCAT44(extraout_s3_01,*(undefined4 *)(*(int *)puVar53 + IVar63)),0,0,3,0x20
                      );
    uVar78 = FixedToFP(uVar78,0,0,0,0x20);
    uVar79 = FixedToFP(uVar79,0,0,0,0x20);
    KVar11.field3_0xc.field0.field0_0x0 = (float)(int)uVar78;
    KVar11.field2_0x8 = 2;
    KVar11.field3_0xc.field0.field1_0x4 = (float)(int)uVar79;
    KVar11.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar73;
    KVar11.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar69;
    KVar11.field0_0x0 = 0.25;
    KVar11.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar64,puVar58,KVar11);
    uVar79 = FloatVectorAdd(uVar81,CONCAT44(extraout_s1_04,*(undefined4 *)(*(int *)puVar52 + IVar63)
                                           ),2);
    uVar78 = FPToFixed(uVar79,0,0,3,0x20);
    uVar79 = FloatVectorAdd(uVar81,CONCAT44(extraout_s3_02,*(undefined4 *)(*(int *)puVar53 + IVar63)
                                           ),2);
    uVar78 = FixedToFP(uVar78,0,0,0,0x20);
    uVar79 = FPToFixed(uVar79,0,0,3,0x20);
    uVar79 = FixedToFP(uVar79,0,0,0,0x20);
    KVar12.field3_0xc.field0.field0_0x0 = (float)(int)uVar78;
    KVar12.field2_0x8 = 3;
    KVar12.field3_0xc.field0.field1_0x4 = (float)(int)uVar79;
    KVar12.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar73;
    KVar12.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar69;
    KVar12.field0_0x0 = 0.25;
    KVar12.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar64,puVar58,KVar12);
    uVar78 = FPToFixed(CONCAT44(extraout_s3_03,*(undefined4 *)(*(int *)puVar53 + IVar63)),0,0,3,0x20
                      );
    uVar79 = FPToFixed(CONCAT44(extraout_s1_05,*(undefined4 *)(*(int *)puVar52 + IVar63)),0,0,3,0x20
                      );
    uVar78 = FixedToFP(uVar78,0,0,0,0x20);
    uVar79 = FixedToFP(uVar79,0,0,0,0x20);
    KVar13.field3_0xc.field0.field0_0x0 = (float)(int)uVar79;
    KVar13.field2_0x8 = 2;
    KVar13.field3_0xc.field0.field1_0x4 = (float)(int)uVar78;
    KVar13.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar73;
    KVar13.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar69;
    KVar13.field0_0x0 = 0.25;
    KVar13.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar64,puVar58,KVar13);
    iVar74 = iVar74 + -1;
    uVar79 = extraout_d0_02;
    uVar78 = extraout_d1_00;
  } while (iVar74 != 0);
  Timeline::setTimelineLoopType_(IVar64,puVar61,1);
  BaseElement::addTimeline_(IVar63,puVar59,IVar64);
  BaseElement::addChild_(IVar62,puVar54,IVar63);
  BaseElement::setEnabled_(IVar62,puVar55,0);
  BaseElement::addChild_((ID)this,puVar54,IVar62);
  IVar62 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar60,0xe3,8);
  *(float *)(IVar62 + *(int *)puVar52) = (float)((double)*(float *)puVar48 * DAT_00015bf0);
  uVar81 = FloatVectorMult(CONCAT44(extraout_s1_06,*(undefined4 *)puVar47),0x3e8000003e800000,2,0x20
                          );
  *(int *)(*(int *)puVar53 + IVar62) = (int)uVar81;
  BaseElement::setName_(IVar62,puVar56,0x32d6f8);
  BaseElement::setEnabled_(IVar62,puVar55,0);
  IVar63 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar63 = Timeline::initWithMaxKeyFramesOnTrack_(IVar63,puVar57,6);
  auVar32 = *(undefined1 (*) [16])PTR_DAT_00320990;
  auVar29 = *(undefined1 (*) [16])PTR_DAT_00320990;
  auVar28 = *(undefined1 (*) [16])PTR_DAT_00320990;
  auVar25 = *(undefined1 (*) [16])PTR_DAT_00320990;
  auVar24 = *(undefined1 (*) [16])PTR_DAT_00320990;
  auVar36._16_4_ = 0;
  auVar36._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
  KVar14.field2_0x8 = SUB204(auVar36 << 0x20,0);
  KVar14.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar36 << 0x20,4);
  KVar14.field0_0x0 = 0.0;
  KVar14.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar63,puVar58,KVar14);
  auVar37._16_4_ = 0;
  auVar37._0_16_ = auVar24;
  KVar15.field2_0x8 = SUB204(auVar37 << 0x20,0);
  KVar15.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar37 << 0x20,4);
  KVar15.field0_0x0 = 1.0;
  KVar15.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar63,puVar58,KVar15);
  auVar38._16_4_ = 0;
  auVar38._0_16_ = auVar26;
  KVar16.field2_0x8 = SUB204(auVar38 << 0x20,0);
  KVar16.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar38 << 0x20,4);
  KVar16.field0_0x0 = 1.0;
  KVar16.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar63,puVar58,KVar16);
  auVar39._16_4_ = 0;
  auVar39._0_16_ = auVar27;
  KVar17.field2_0x8 = SUB204(auVar39 << 0x20,0);
  KVar17.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar39 << 0x20,4);
  KVar17.field0_0x0 = 4.0;
  KVar17.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar63,puVar58,KVar17);
  auVar40._16_4_ = 0;
  auVar40._0_16_ = auVar25;
  KVar18.field2_0x8 = SUB204(auVar40 << 0x20,0);
  KVar18.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar40 << 0x20,4);
  KVar18.field0_0x0 = 1.0;
  KVar18.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar63,puVar58,KVar18);
  BaseElement::addTimeline_(IVar62,puVar59,IVar63);
  BaseElement::addChild_((ID)this,puVar54,IVar62);
  puVar47 = PTR_Text_00387f10;
  IVar63 = CTRResourceMgr::getString_
                     ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0138);
  IVar63 = Text::createWithFont_andString_
                     ((ID)puVar47,PTR_s_createWithFont_andString__00382630,10,IVar63);
  dVar80 = DAT_00015bf8;
  bVar1 = *puVar49;
  uVar81 = FloatVectorAdd(CONCAT44(extraout_s3_04,*(undefined4 *)(IVar62 + *(int *)puVar52)),
                          CONCAT44(extraout_s1_07,*(undefined4 *)(*(int *)puVar51 + IVar62)),2);
  bVar2 = *puVar46;
  dVar83 = DAT_00015bf8;
  if (((bVar1 & bVar2) == 0) && (dVar83 = 20.0, bVar1 != 0 || bVar2 != 0)) {
    dVar83 = DAT_00015c00;
  }
  *(float *)(*(int *)puVar52 + IVar63) = (float)((double)(float)uVar81 + dVar83);
  dVar83 = DAT_00015c08;
  *(undefined4 *)(*(int *)puVar53 + IVar63) = *(undefined4 *)(IVar62 + *(int *)puVar53);
  if (((bVar1 & bVar2) == 0) && (dVar80 = 20.0, bVar2 != 0 || bVar1 != 0)) {
    dVar80 = DAT_00015c00;
  }
  Text::setWidth_(IVar63,PTR_s_setWidth__00382634,
                  (float)(((double)*(float *)puVar48 / dVar83 -
                          (double)*(float *)(*(int *)puVar51 + IVar62)) - dVar80));
  BaseElement::setName_(IVar63,puVar56,0x32d708);
  BaseElement::setEnabled_(IVar63,puVar55,0);
  IVar62 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
  IVar62 = Timeline::initWithMaxKeyFramesOnTrack_(IVar62,puVar57,6);
  auVar41._16_4_ = 0;
  auVar41._0_16_ = auVar28;
  KVar19.field2_0x8 = SUB204(auVar41 << 0x20,0);
  KVar19.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar41 << 0x20,4);
  KVar19.field0_0x0 = 0.0;
  KVar19.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar62,puVar58,KVar19);
  auVar42._16_4_ = 0;
  auVar42._0_16_ = auVar29;
  KVar20.field2_0x8 = SUB204(auVar42 << 0x20,0);
  KVar20.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar42 << 0x20,4);
  KVar20.field0_0x0 = 1.0;
  KVar20.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar62,puVar58,KVar20);
  auVar43._16_4_ = 0;
  auVar43._0_16_ = auVar30;
  KVar21.field2_0x8 = SUB204(auVar43 << 0x20,0);
  KVar21.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar43 << 0x20,4);
  KVar21.field0_0x0 = 1.0;
  KVar21.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar62,puVar58,KVar21);
  auVar44._16_4_ = 0;
  auVar44._0_16_ = auVar31;
  KVar22.field2_0x8 = SUB204(auVar44 << 0x20,0);
  KVar22.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar44 << 0x20,4);
  KVar22.field0_0x0 = 4.0;
  KVar22.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar62,puVar58,KVar22);
  auVar45._16_4_ = 0;
  auVar45._0_16_ = auVar32;
  KVar23.field2_0x8 = SUB204(auVar45 << 0x20,0);
  KVar23.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar45 << 0x20,4);
  KVar23.field0_0x0 = 1.0;
  KVar23.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar62,puVar58,KVar23);
  BaseElement::addTimeline_(IVar63,puVar59,IVar62);
  BaseElement::addChild_((ID)this,puVar54,IVar63);
  return;
}



// ===== -[GameController playTutorialAfterActivateMagnet] @ 0x15c21 =====

/* Function Stack Size: 0x8 bytes */

void GameController::playTutorialAfterActivateMagnet(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *puVar1;
  ID IVar2;
  ID self;
  
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  op = PTR_s_getChildWithName__00382258;
  self = _objc_msgSend(IVar2,PTR_s_getChildWithName__00382258,&cf_imTip);
  op_00 = PTR_s_setEnabled__0038225c;
  _objc_msgSend(self,PTR_s_setEnabled__0038225c,1);
  puVar1 = PTR_s_playTimeline__00382318;
  _objc_msgSend(self,PTR_s_playTimeline__00382318,0);
  IVar2 = _objc_msgSend(IVar2,op,&cf_texTutAfter);
  _objc_msgSend(IVar2,op_00,1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar2,puVar1,0);
  return;
}



// ===== -[GameController showTutorialForMagnet] @ 0x15cb9 =====

/* Function Stack Size: 0x8 bytes */

void GameController::showTutorialForMagnet(ID param_1,SEL param_2)

{
  undefined *op;
  ID IVar1;
  ID IVar2;
  ID IVar3;
  
  if (*(char *)(param_1 + show_tutorial_magnet) == '\0') {
    *(undefined1 *)(param_1 + show_tutorial_magnet) = 1;
    IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    op = PTR_s_getChildWithName__00382258;
    IVar1 = _objc_msgSend(IVar1,PTR_s_getChildWithName__00382258,&cf_candyMagnetTutorBGR);
    IVar2 = _objc_msgSend(IVar1,op,&cf_spTutorialMagnet);
    _objc_msgSend(IVar2,PTR_s_playTimeline__00382318,0);
    IVar2 = _objc_msgSend((ID)PTR_TutorialTip_00387fa0,PTR_s_alloc_0038215c);
    IVar2 = TutorialTip::init(IVar2,PTR_s_init_00382150);
    IVar2 = _objc_msgSend(IVar2,PTR_s_autorelease_003822c0);
    IVar3 = CTRResourceMgr::getString_
                      ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0137);
    TutorialTip::showWithMessage_(IVar2,PTR_s_showWithMessage__00382638,IVar3);
    _objc_msgSend(IVar1,PTR_s_addChild__00382194,IVar2);
    _objc_msgSend(IVar1,PTR_s_setEnabled__0038225c,1);
    CTRRootController::logEvent_
              ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent__0038263c,0x32d718);
    fadeButtons_(param_1,PTR_s_fadeButtons__00382640,'\x01');
    *(undefined1 *)(*(int *)(param_1 + gameScene) + *(int *)PTR_ignoreTouches_00320a10) = 1;
  }
  return;
}



// ===== -[GameController closeTutorialForMagnet] @ 0x15e31 =====

/* Function Stack Size: 0x8 bytes */

void GameController::closeTutorialForMagnet(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  puVar1 = PTR_s_getView__003824e0;
  *(undefined1 *)(param_1 + show_tutorial_magnet) = 0;
  IVar2 = ViewController::getView_(param_1,puVar1,0);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getChildWithName__00382258,&cf_candyMagnetTutorBGR);
  _objc_msgSend(IVar2,PTR_s_setEnabled__0038225c,0);
  CTRRootController::logEvent_((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent__0038263c,0x32d728)
  ;
  fadeButtons_(param_1,PTR_s_fadeButtons__00382640,'\0');
  *(undefined1 *)(*(int *)(param_1 + gameScene) + *(int *)PTR_ignoreTouches_00320a10) = 0;
  return;
}



// ===== -[GameController levelStarted] @ 0x15ee1 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelStarted(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  ID IVar3;
  
  updateSuperpowersCountAnimated_(param_1,PTR_s_updateSuperpowersCountAnimated__0038258c,'\0');
  updateHintsCountAnimated_(param_1,PTR_s_updateHintsCountAnimated__00382590,'\0');
  updateCandyMagnetCountAnimate_(param_1,PTR_s_updateCandyMagnetCountAnimate__00382594,0);
  IVar1 = Application::sharedPreferences
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  if ((((IVar3 == 0) && (IVar2 == *(ID *)PTR_DAT_003209ac)) ||
      ((IVar3 == 10 || IVar3 == 5 && (IVar2 == 0)))) &&
     ((*(char *)(param_1 + playHint) == '\0' &&
      (IVar1 = _objc_msgSend(IVar1,PTR_s_trigger114Gift_00382644), (IVar1 & 0xff) != 0)))) {
    updateSuperpowersCountAnimated_ForceShining_
              (param_1,PTR_s_updateSuperpowersCountAnimated_F_0038252c,'\x01','\x01');
  }
  IVar1 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                     &cf__d__d,IVar3,IVar2);
  CTRPreferences::setLastPackAndLevel_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_setLastPackAndLevel__00382648,IVar1);
  setBoxCloseHandled_(param_1,PTR_s_setBoxCloseHandled__0038264c,'\0');
  loadHint(param_1,PTR_s_loadHint_00382650);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + gameScene),PTR_s_updateHintCurtains_00382654);
  return;
}



// ===== -[GameController loadHint] @ 0x16089 =====

/* Function Stack Size: 0x8 bytes */

void GameController::loadHint(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  ID IVar3;
  
  if (*(char *)(param_1 + recordHint) == '\0') {
    IVar1 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar2 = _objc_msgSend((ID)PTR_LevelHint_00387fa4,PTR_s_alloc_0038215c);
    IVar3 = _objc_msgSend(IVar1,PTR_s_getLevel_003824b0);
    IVar1 = _objc_msgSend(IVar1,PTR_s_getPack_003824ac);
    IVar1 = LevelHint::initWithLevel_pack_(IVar2,PTR_s_initWithLevel_pack__00382658,IVar3,IVar1);
    *(ID *)(param_1 + levelHint) = IVar1;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_loadHint_00382650);
    return;
  }
  return;
}



// ===== -[GameController levelFirstStart] @ 0x16149 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelFirstStart(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID IVar4;
  
  levelStarted(param_1,PTR_s_levelStarted_003825fc);
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar2 = PTR_s_getChild__003822bc;
  IVar4 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,5);
  levelFirstStart(IVar4,PTR_s_levelFirstStart_003825b8);
  *(undefined1 *)(param_1 + isGamePaused) = 0;
  IVar4 = ViewController::getChild_(IVar3,puVar2,0);
  puVar1 = PTR_touchable_003209cc;
  *(undefined1 *)(IVar4 + *(int *)PTR_touchable_003209cc) = 1;
  IVar3 = ViewController::getChild_(IVar3,puVar2,1);
  *(undefined1 *)(IVar3 + *(int *)puVar1) = 1;
  return;
}



// ===== -[GameController levelStart] @ 0x161ed =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelStart(ID param_1,SEL param_2)

{
  byte bVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  ID IVar5;
  
  IVar4 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar3 = PTR_s_getChild__003822bc;
  IVar5 = ViewController::getChild_(IVar4,PTR_s_getChild__003822bc,5);
  levelStart(IVar5,PTR_s_levelStart_003825f8);
  *(undefined1 *)(param_1 + isGamePaused) = 0;
  IVar5 = ViewController::getChild_(IVar4,puVar3,0);
  puVar2 = PTR_touchable_003209cc;
  *(undefined1 *)(IVar5 + *(int *)PTR_touchable_003209cc) = 1;
  IVar5 = ViewController::getChild_(IVar4,puVar3,1);
  *(undefined1 *)(IVar5 + *(int *)puVar2) = 1;
  IVar4 = ViewController::getChild_(IVar4,puVar3,5);
  *(undefined1 *)(IVar4 + *(int *)puVar2) = 0;
  IVar4 = PeriodicalUpdateDispatcher::sharedDispatcher
                    ((ID)PTR_PeriodicalUpdateDispatcher_00387fa8,PTR_s_sharedDispatcher_0038265c);
  PeriodicalUpdateDispatcher::firePeriodicalUpdate(IVar4,PTR_s_firePeriodicalUpdate_00382660);
  bVar1 = *(byte *)(param_1 + playHint);
  IVar4 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
  *(byte *)(IVar4 + *(int *)puVar2) = bVar1 ^ 1;
  return;
}



// ===== -[GameController levelQuit] @ 0x162e5 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelQuit(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID IVar3;
  
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar1 = PTR_s_getChild__003822bc;
  IVar3 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,5);
  levelQuit(IVar3,PTR_s_levelQuit_003825e0);
  IVar2 = ViewController::getChild_(IVar2,puVar1,0);
  *(undefined1 *)(IVar2 + *(int *)PTR_touchable_003209cc) = 0;
  return;
}



// ===== -[GameController boxClosed] @ 0x16401 =====

/* Function Stack Size: 0x8 bytes */

void GameController::boxClosed(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  char cVar3;
  ID self;
  ID IVar4;
  ID IVar5;
  int iVar6;
  ID IVar7;
  ID IVar8;
  ID IVar9;
  int iVar10;
  int iVar11;
  bool bVar12;
  cfstringStruct *pcVar13;
  SEL pcVar14;
  undefined4 in_stack_ffffffd4;
  ID in_stack_ffffffd8;
  
  setBoxCloseHandled_(param_1,PTR_s_setBoxCloseHandled__0038264c,'\x01');
  self = Application::sharedPreferences
                   ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
  IVar4 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar5 = _objc_msgSend(IVar4,PTR_s_getPack_003824ac);
  IVar4 = _objc_msgSend(IVar4,PTR_s_getLevel_003824b0);
  puVar2 = PTR_CTRRootController_00387f6c;
  puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
  if (IVar4 == 0x18) {
    IVar4 = CTRResourceMgr::getString_
                      ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar4 = NSString::stringWithFormat_
                      ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf_____,
                       (&PTR_cf__CardboardBoxCompleted__0032158c)[IVar5],IVar4);
    CTRRootController::postAchievement_Name_
              ((ID)puVar2,PTR_s_postAchievement_Name__00382670,
               (ID)(&PTR_cf_681486798_00321548)[IVar5],IVar4);
  }
  else {
    iVar6 = FUN_000e5440();
    puVar1 = PTR_s_getString__00382334;
    if (iVar6 == 1) {
      in_stack_ffffffd8 =
           CTRResourceMgr::getString_
                     ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e00e3);
      IVar4 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar1,0x2e00e4);
      IVar7 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar1,0x2e003a);
      IVar8 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar1,0x2e003d);
      IVar9 = CTRResourceMgr::getString_((ID)PTR_CTRResourceMgr_00387f14,puVar1,0x2e003b);
      in_stack_ffffffd4 = 0x16aad19a;
      FUN_000e54e8(in_stack_ffffffd8,IVar4,IVar7,IVar8,IVar9);
    }
  }
  checkForBoxPerfect_((ID)PTR_GameController_00387fac,PTR_s_checkForBoxPerfect__00382674,IVar5);
  iVar10 = CTRPreferences::getTotalStars
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_getTotalStars_00382678);
  puVar2 = PTR_CTRRootController_00387f6c;
  puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
  if (iVar10 - 0x32 < 100) {
    IVar4 = CTRResourceMgr::getString_
                      ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar4 = NSString::stringWithFormat_
                      ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__BronzeScissors_,
                       IVar4);
    pcVar13 = &cf_677900534;
  }
  else if (iVar10 - 0x96 < 0x96) {
    IVar4 = CTRResourceMgr::getString_
                      ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar4 = NSString::stringWithFormat_
                      ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__SilverScissors_,
                       IVar4);
    pcVar13 = &cf_681508185;
  }
  else {
    if ((int)iVar10 < 300) goto LAB_0001675a;
    IVar4 = CTRResourceMgr::getString_
                      ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0028);
    IVar4 = NSString::stringWithFormat_
                      ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf_____,&cf__GoldenScissors_,
                       IVar4);
    pcVar13 = &cf_681473653;
  }
  CTRRootController::postAchievement_Name_
            ((ID)puVar2,PTR_s_postAchievement_Name__00382670,(ID)pcVar13,IVar4);
LAB_0001675a:
  puVar2 = PTR_s_savePreferences_0038267c;
  _objc_msgSend((ID)PTR_Preferences_00387f98,PTR_s_savePreferences_0038267c);
  puVar1 = PTR_s_getScoreForPack_Level__0038257c;
  iVar10 = 0;
  pcVar14 = (SEL)0x0;
  do {
    iVar11 = CTRPreferences::getScoreForPack_Level_
                       ((ID)PTR_CTRPreferences_00387f18,puVar1,IVar5,iVar10);
    iVar10 = iVar10 + 1;
    pcVar14 = pcVar14 + iVar11;
  } while (iVar10 != 0x19);
  bVar12 = CTRRootController::isHacked((ID)PTR_CTRRootController_00387f6c,PTR_s_isHacked_00382680);
  if (bVar12 == 0) {
    _objc_msgSend(self,PTR_s_setScoreHash_00382684);
    _objc_msgSend((ID)PTR_Preferences_00387f98,puVar2);
    cVar3 = CTRRootController::isGameCenterEnabled
                      ((ID)PTR_CTRRootController_00387f6c,PTR_s_isGameCenterEnabled_00382688);
    if (cVar3 != '\0') {
      GameCenter::reportScore_forCategory_
                ((GameCenter *)PTR_GameCenter_00387fb0,(ID)PTR_s_reportScore_forCategory__0038268c,
                 pcVar14,CONCAT44(in_stack_ffffffd4,(&PTR_cf_681538203_003215d0)[IVar5]),
                 in_stack_ffffffd8);
    }
  }
  return;
}



// ===== -[GameController levelWon] @ 0x16835 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelWon(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  ID IVar10;
  ID IVar11;
  ID IVar12;
  ID IVar13;
  ID IVar14;
  ID IVar15;
  ID IVar16;
  ID IVar17;
  ID self;
  ID self_00;
  int iVar18;
  int iVar19;
  int iVar20;
  int extraout_r0;
  int iVar21;
  bool bVar22;
  undefined1 extraout_r1;
  undefined1 uVar23;
  undefined4 *puVar24;
  undefined4 uVar25;
  int iVar26;
  ID extraout_r2;
  ID *pIVar27;
  cfstringStruct **ppcVar28;
  undefined *puVar29;
  undefined4 uVar30;
  undefined4 extraout_s1;
  undefined8 uVar31;
  undefined4 extraout_s3;
  undefined8 uVar32;
  cfstringStruct *local_74;
  cfstringStruct *local_70;
  cfstringStruct *local_6c;
  cfstringStruct *local_68;
  ID local_64;
  ID local_60;
  ID local_5c;
  ID local_58;
  cfstringStruct *local_54;
  cfstringStruct *local_50;
  cfstringStruct *local_4c;
  ID local_48;
  ID local_44;
  ID local_40;
  cfstringStruct *local_3c;
  cfstringStruct *local_38;
  cfstringStruct *local_34;
  ID local_30;
  ID local_2c;
  ID local_28;
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  setBoxCloseHandled_(param_1,PTR_s_setBoxCloseHandled__0038264c,'\0');
  IVar10 = Application::sharedPreferences
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
  IVar11 = Application::sharedRootController
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar12 = _objc_msgSend(IVar11,PTR_s_getPack_003824ac);
  IVar13 = _objc_msgSend(IVar11,PTR_s_getLevel_003824b0);
  IVar10 = _objc_msgSend(IVar10,PTR_s_isScoreHashValid_00382690);
  if (IVar10 == 0) {
    CTRRootController::setHacked((ID)PTR_CTRRootController_00387f6c,PTR_s_setHacked_00382694);
  }
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x48);
  puVar9 = PTR_s_getView__003824e0;
  IVar10 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar8 = PTR_s_getChild__003822bc;
  IVar14 = ViewController::getChild_(IVar10,PTR_s_getChild__003822bc,5);
  puVar1 = PTR_touchable_003209cc;
  *(undefined1 *)(IVar14 + *(int *)PTR_touchable_003209cc) = 1;
  IVar14 = ViewController::getChild_(IVar10,puVar8,0);
  IVar15 = ViewController::getChild_(IVar10,puVar8,5);
  puVar7 = PTR_s_getChildWithName__00382258;
  puVar2 = PTR_result_003209dc;
  IVar16 = _objc_msgSend(*(ID *)(IVar15 + *(int *)PTR_result_003209dc),
                         PTR_s_getChildWithName__00382258,&cf_star1);
  IVar17 = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,&cf_star2);
  self = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,&cf_star3);
  self_00 = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,&cf_blueStar);
  puVar3 = PTR_s_setDrawQuad__0038269c;
  puVar5 = PTR_starsCollected_00320a34;
  uVar25 = 0xb;
  uVar30 = 0xb;
  if (0 < *(int *)(IVar14 + *(int *)PTR_starsCollected_00320a34)) {
    uVar25 = 10;
  }
  _objc_msgSend(IVar16,PTR_s_setDrawQuad__0038269c,uVar25);
  uVar25 = 0xb;
  if (1 < *(int *)(IVar14 + *(int *)puVar5)) {
    uVar25 = 10;
  }
  _objc_msgSend(IVar17,puVar3,uVar25);
  if (2 < *(int *)(IVar14 + *(int *)puVar5)) {
    uVar30 = 10;
  }
  _objc_msgSend(self,puVar3,uVar30);
  puVar3 = PTR_blueStarCollected_00320a00;
  _objc_msgSend(self_00,PTR_s_setEnabled__0038225c,
                (uint)(*(char *)(IVar14 + *(int *)PTR_blueStarCollected_00320a00) != '\0'));
  if (*(char *)(IVar14 + *(int *)puVar3) == '\0') {
    FUN_000720a0(IVar16,0xde,0x13);
    FUN_000720a0(IVar17,0xde,0x14);
    uVar25 = 0x15;
  }
  else {
    CTRPreferences::setBlueStar_ForPack_Level_
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_setBlueStar_ForPack_Level__003826a0,'\x01',
               IVar12,IVar13);
    FUN_000720a0(IVar16,0xde,0xf);
    FUN_000720a0(IVar17,0xde,0x10);
    uVar25 = 0x11;
  }
  uVar25 = FUN_000720a0(self,0xde,uVar25);
  puVar29 = PTR_y_00320968;
  if (*PTR_DAT_003209a4 != '\0') {
    uVar31 = CONCAT44(extraout_s1,DAT_00016ac8);
    uVar32 = FloatVectorAdd(CONCAT44(extraout_s3,*(undefined4 *)(*(int *)PTR_y_00320968 + IVar16)),
                            uVar31,2);
    *(undefined4 *)(*(int *)PTR_y_00320968 + IVar16) = (int)uVar32;
    puVar24 = (undefined4 *)(*(int *)puVar29 + IVar17);
    uVar32 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar32 >> 0x20),*puVar24),uVar31,2);
    *puVar24 = (int)uVar32;
    puVar24 = (undefined4 *)(*(int *)puVar29 + self);
    uVar31 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar32 >> 0x20),*puVar24),uVar31,2);
    uVar25 = (undefined4)uVar31;
    *puVar24 = uVar25;
  }
  IVar16 = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,uVar25,&cf_passText);
  IVar17 = CTRResourceMgr::getString_
                     ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,
                      (int)("tryToToggleSuperpowers" + *(int *)(IVar14 + *(int *)puVar5) + 9));
  _objc_msgSend(IVar16,PTR_s_setString__003822ec,IVar17);
  puVar4 = PTR_starBonus_00320a30;
  puVar29 = PTR_starBonus_003209ec;
  *(undefined4 *)(IVar15 + *(int *)PTR_time_003209f0) =
       *(undefined4 *)(*(int *)PTR_time_00320a3c + IVar14);
  puVar6 = PTR_timeBonus_00320a40;
  *(undefined4 *)(IVar15 + *(int *)puVar29) = *(undefined4 *)(IVar14 + *(int *)puVar4);
  puVar4 = PTR_score_00320a2c;
  puVar29 = PTR_score_003209e0;
  *(undefined4 *)(IVar15 + *(int *)PTR_timeBonus_003209f4) =
       *(undefined4 *)(IVar14 + *(int *)puVar6);
  *(undefined4 *)(IVar15 + *(int *)puVar29) = *(undefined4 *)(IVar14 + *(int *)puVar4);
  *(undefined1 *)(param_1 + isGamePaused) = 1;
  *(undefined1 *)(IVar14 + *(int *)puVar1) = 0;
  IVar10 = ViewController::getChild_(IVar10,puVar8,1);
  *(undefined1 *)(IVar10 + *(int *)puVar1) = 0;
  iVar18 = CTRPreferences::getScoreForPack_Level_
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_getScoreForPack_Level__0038257c,IVar12,
                      IVar13);
  puVar6 = PTR_s_getStarsForPack_Level__003826a4;
  iVar19 = CTRPreferences::getStarsForPack_Level_
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_getStarsForPack_Level__003826a4,IVar12,
                      IVar13);
  iVar20 = CTRPreferences::getWinsForPack_Level_
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_getWinsForPack_Level__003826a8,IVar12,
                      IVar13);
  puVar29 = PTR_shouldShowImprovedResult_003209e8;
  *(undefined1 *)(IVar15 + *(int *)PTR_shouldShowImprovedResult_003209e8) = 0;
  iVar26 = *(int *)(IVar14 + *(int *)puVar4);
  if ((((int)iVar18 < (int)iVar26) &&
      (*(char *)(IVar14 + *(int *)PTR_superpowerUsed_00320a38) == '\0')) &&
     (CTRPreferences::setScore_ForPack_Level_
                ((ID)PTR_CTRPreferences_00387f18,PTR_s_setScore_ForPack_Level__003826ac,iVar26,
                 IVar12,IVar13), 0 < (int)iVar18)) {
    *(undefined1 *)(IVar15 + *(int *)puVar29) = 1;
  }
  if ((int)iVar19 < (int)*(int *)(IVar14 + *(int *)puVar5)) {
    CTRPreferences::setStars_ForPack_Level_
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_setStars_ForPack_Level__003826b0,
               *(int *)(IVar14 + *(int *)puVar5),IVar12,IVar13);
    IVar10 = extraout_r2;
    uVar23 = extraout_r1;
    iVar21 = extraout_r0;
    if (0 < (int)iVar19) {
      iVar21 = *(int *)puVar29;
      uVar23 = 1;
      IVar10 = IVar15;
    }
    if (0 < (int)iVar19) {
      *(undefined1 *)(IVar10 + iVar21) = uVar23;
    }
  }
  CTRPreferences::setWins_ForPack_Level_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_setWins_ForPack_Level__003826b4,iVar20 + 1,IVar12
             ,IVar13);
  IVar10 = _objc_msgSend(IVar11,PTR_s_winsInCurrentSession_003826b8);
  _objc_msgSend(IVar11,PTR_s_setWinsInCurrentSession__003826bc,IVar10 + 1);
  puVar29 = PTR_superpowerUsed_00320a38;
  *(bool *)(IVar15 + *(int *)PTR_shouldShowConfetti_003209e4) =
       *(int *)(IVar14 + *(int *)puVar5) == 3;
  IVar10 = _objc_msgSend(IVar15,PTR_s_levelWon__003826c0,(int)*(char *)(IVar14 + *(int *)puVar29));
  unlockNextLevel(param_1,PTR_s_unlockNextLevel_003826c4);
  IVar11 = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,&cf_hintPanel);
  IVar15 = _objc_msgSend(*(ID *)(IVar15 + *(int *)puVar2),puVar7,&cf_hintOfferPanel);
  iVar18 = CTRPreferences::getStarsForPack_Level_
                     ((ID)PTR_CTRPreferences_00387f18,puVar6,IVar12,IVar13);
  bVar22 = CTRPreferences::isHintsPurchased
                     ((ID)PTR_CTRPreferences_00387f18,PTR_s_isHintsPurchased_003826c8);
  iVar21 = lastHintUsed;
  if (((bVar22 == 0) && (*(char *)(param_1 + lastHintUsed) != '\0')) &&
     (iVar19 = CTRPreferences::getBoughtHintsCount
                         ((ID)PTR_CTRPreferences_00387f18,PTR_s_getBoughtHintsCount_003826cc),
     puVar2 = PTR_visible_003209d4, iVar19 == 0)) {
    *(undefined1 *)(param_1 + iVar21) = 0;
    *(undefined1 *)(IVar15 + *(int *)puVar2) = 1;
    *(undefined1 *)(IVar15 + *(int *)puVar1) = 1;
    *(undefined1 *)(IVar11 + *(int *)puVar2) = 0;
    *(undefined1 *)(IVar11 + *(int *)puVar1) = 0;
    _objc_msgSend(IVar15,PTR_s_playTimeline__00382318,0);
    CTRPreferences::showedHintPromo((ID)PTR_CTRPreferences_00387f18,PTR_s_showedHintPromo_003826d0);
    puVar29 = PTR_CTRRootController_00387f6c;
    local_3c = &cf_level;
    local_30 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                          &cf__i__i,IVar12,IVar13);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_38 = &cf_times;
    iVar18 = CTRPreferences::getHintPromoTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoTimes_003826d4);
    puVar1 = PTR_s_numberWithInt__00382480;
    local_2c = NSNumber::numberWithInt_((ID)puVar2,PTR_s_numberWithInt__00382480,iVar18);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_34 = &cf_times_session;
    iVar18 = CTRPreferences::getHintPromoSessionTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoSessionTimes_003826d8);
    local_28 = NSNumber::numberWithInt_((ID)puVar2,puVar1,iVar18);
    ppcVar28 = &local_3c;
    pIVar27 = &local_30;
  }
  else {
    puVar2 = PTR_visible_003209d4;
    if (2 < (int)iVar18) {
      *(undefined1 *)(IVar11 + *(int *)PTR_visible_003209d4) = 0;
      *(undefined1 *)(IVar11 + *(int *)puVar1) = 0;
      *(undefined1 *)(IVar15 + *(int *)puVar2) = 0;
      *(undefined1 *)(IVar15 + *(int *)puVar1) = 0;
      goto LAB_0001712e;
    }
    *(undefined1 *)(IVar11 + *(int *)PTR_visible_003209d4) = 1;
    *(undefined1 *)(IVar11 + *(int *)puVar1) = 1;
    *(undefined1 *)(IVar15 + *(int *)puVar2) = 0;
    *(undefined1 *)(IVar15 + *(int *)puVar1) = 0;
    _objc_msgSend(IVar11,PTR_s_playTimeline__00382318,0);
    CTRPreferences::showedHintPromo((ID)PTR_CTRPreferences_00387f18,PTR_s_showedHintPromo_003826d0);
    puVar29 = PTR_CTRRootController_00387f6c;
    local_54 = &cf_level;
    local_48 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                          &cf__i__i,IVar12,IVar13);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_50 = &cf_times;
    iVar18 = CTRPreferences::getHintPromoTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoTimes_003826d4);
    puVar1 = PTR_s_numberWithInt__00382480;
    local_44 = NSNumber::numberWithInt_((ID)puVar2,PTR_s_numberWithInt__00382480,iVar18);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_4c = &cf_times_session;
    iVar18 = CTRPreferences::getHintPromoSessionTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoSessionTimes_003826d8);
    local_40 = NSNumber::numberWithInt_((ID)puVar2,puVar1,iVar18);
    ppcVar28 = &local_54;
    pIVar27 = &local_48;
  }
  IVar11 = NSDictionary::dictionaryWithObjects_forKeys_count_
                     ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                      PTR_s_dictionaryWithObjects_forKeys_co_003824d8,pIVar27,ppcVar28,3);
  CTRRootController::logEvent_withParameters_
            ((ID)puVar29,PTR_s_logEvent_withParameters__003824dc,0x32dd58,IVar11);
LAB_0001712e:
  puVar2 = PTR__OBJC_CLASS___NSDictionary_00387f44;
  puVar1 = PTR_s_numberWithInt__00382480;
  IVar11 = NSNumber::numberWithInt_
                     ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,
                      *(undefined4 *)(IVar14 + *(int *)puVar5));
  puVar29 = PTR_s_numberWithBool__003826dc;
  IVar15 = NSNumber::numberWithBool_
                     ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithBool__003826dc,
                      (int)*(char *)(IVar14 + *(int *)puVar3));
  IVar10 = NSNumber::numberWithBool_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar29,IVar10);
  IVar10 = NSDictionary::dictionaryWithObjectsAndKeys_
                     ((ID)puVar2,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar11,
                      &cf_stars_collected_on_level,IVar15,&cf_blue_star_collected,IVar10,
                      &cf_banner_rope_shown,0);
  puVar2 = PTR_s_logEvent_withParameters__003824dc;
  CTRRootController::logEvent_withParameters_
            ((ID)PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,0x32ddc8,
             IVar10);
  IVar10 = ViewController::getView_(param_1,puVar9,0);
  IVar10 = ViewController::getChild_(IVar10,puVar8,1);
  _objc_msgSend(IVar10,puVar7,&cf_superpowersButton);
  puVar7 = PTR_CTRRootController_00387f6c;
  local_74 = &cf_level;
  local_64 = NSString::stringWithFormat_
                       ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                        &cf__d__d,IVar12,IVar13);
  local_70 = &cf_stars_collected_on_level;
  local_60 = NSNumber::numberWithInt_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,
                        *(undefined4 *)(IVar14 + *(int *)puVar5));
  local_6c = &cf_blue_star_collected;
  local_5c = NSNumber::numberWithBool_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar29,
                        (int)*(char *)(IVar14 + *(int *)puVar3));
  local_68 = &cf_hint;
  local_58 = NSNumber::numberWithBool_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar29,
                        (int)*(char *)(param_1 + playHint));
  IVar10 = NSDictionary::dictionaryWithObjects_forKeys_count_
                     ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                      PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_64,&local_74,4);
  CTRRootController::logEvent_withParameters_((ID)puVar7,puVar2,0x32ddd8,IVar10);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameController levelLost] @ 0x17319 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelLost(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_candyMagnetButtonDeactive_003826e0);
  return;
}



// ===== -[GameController gameWon] @ 0x17329 =====

/* Function Stack Size: 0x8 bytes */

void GameController::gameWon(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  
  if (*(char *)(param_1 + recordHint) != '\0') {
    *(undefined1 *)(param_1 + recordHint) = 0;
    iVar2 = levelHint;
    _objc_msgSend(*(ID *)(param_1 + levelHint),PTR_s_process_003826e4);
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_saveHint_003826e8);
  }
  candyMagnetButtonDeactive(param_1,PTR_s_candyMagnetButtonDeactive_003826e0);
  puVar1 = PTR_s_levelWon_003826ec;
  *(undefined1 *)(param_1 + restart_active_magnet) = 0;
  levelWon(param_1,puVar1);
  if (*(char *)(param_1 + playHint) != '\0') {
    *(undefined1 *)(param_1 + playHint) = 0;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CloudSupport_00387fb4,PTR_s_updateInBackground_003826f0);
  return;
}



// ===== -[GameController gameLost] @ 0x173dd =====

/* Function Stack Size: 0x8 bytes */

void GameController::gameLost(ID param_1,SEL param_2)

{
  levelLost(param_1,PTR_s_levelLost_003826f4);
  if (*(char *)(param_1 + playHint) != '\0') {
    *(undefined1 *)(param_1 + playHint) = 0;
  }
  *(undefined1 *)(param_1 + recordHint) = 0;
  return;
}



// ===== -[GameController lastLevelInPack] @ 0x1741d =====

/* Function Stack Size: 0x8 bytes */

bool GameController::lastLevelInPack(ID param_1,SEL param_2)

{
  int iVar1;
  char cVar2;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  bool bVar6;
  int iVar7;
  undefined4 uVar8;
  bool bVar9;
  
  IVar3 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar4 = _objc_msgSend(IVar3,PTR_s_getPack_003824ac);
  IVar3 = _objc_msgSend(IVar3,PTR_s_getLevel_003824b0);
  cVar2 = CTRPreferences::isTrialPack_
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isTrialPack__003826f8,IVar4);
  if (cVar2 == '\0') {
    bVar9 = true;
  }
  else {
    IVar5 = CTRPreferences::trialLevelsForPack_
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_trialLevelsForPack__003826fc,IVar4);
    IVar5 = _objc_msgSend(IVar5,PTR_s_objectAtIndex__00382410,1);
    IVar5 = _objc_msgSend(IVar5,PTR_s_integerValue_00382700);
    bVar9 = IVar5 != IVar3;
  }
  iVar1 = exitCode;
  if (IVar3 == 0x18 || !bVar9) {
    *(undefined4 *)(param_1 + exitCode) = 2;
    if ((!bVar9) &&
       (cVar2 = CTRPreferences::isLastTrialPackOfSeason_
                          ((ID)PTR_CTRPreferences_00387f18,PTR_s_isLastTrialPackOfSeason__00382704,
                           IVar4), cVar2 != '\0')) {
      iVar7 = CTRPreferences::getSeasonForPack_
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSeasonForPack__00382358,IVar4);
      uVar8 = 6;
      if (iVar7 == 1) {
        uVar8 = 5;
      }
      *(undefined4 *)(param_1 + iVar1) = uVar8;
    }
    CTRSoundMgr::stopAll((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopAll_003825dc);
    bVar6 = 1;
  }
  else {
    bVar6 = 0;
  }
  return bVar6;
}



// ===== -[GameController unlockNextLevel] @ 0x17555 =====

/* Function Stack Size: 0x8 bytes */

void GameController::unlockNextLevel(ID param_1,SEL param_2)

{
  char cVar1;
  ID IVar2;
  ID IVar3;
  int iVar4;
  
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  cVar1 = CTRPreferences::isTrialPack_level_
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isTrialPack_level__00382708,IVar3,IVar2);
  if ((int)IVar2 < 0x18) {
    iVar4 = CTRPreferences::getUnlockedForPack_Level_
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_getUnlockedForPack_Level__0038270c,
                       IVar3,IVar2 + 1);
    if (iVar4 == 0 && cVar1 == '\0') {
      CTRPreferences::setUnlocked_ForPack_Level_
                ((ID)PTR_CTRPreferences_00387f18,PTR_s_setUnlocked_ForPack_Level__00382710,1,IVar3,
                 IVar2 + 1);
    }
  }
  return;
}



// ===== -[GameController getGiftHints] @ 0x17615 =====

/* Function Stack Size: 0x8 bytes */

void GameController::getGiftHints(ID param_1,SEL param_2)

{
  CTRPreferences::getHintsCount((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintsCount_0038253c);
  CTRPreferences::alterHintsCount_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_alterHintsCount__00382714,2);
  showHintButtonShine_(param_1,PTR_s_showHintButtonShine__00382718,1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_hintsCountChangedAnimated__0038271c,1);
  return;
}



// ===== -[GameController useHints] @ 0x17679 =====

/* Function Stack Size: 0x8 bytes */

void GameController::useHints(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_onButtonPressed__00382720,0xf);
  return;
}



// ===== -[GameController showHintButtonShine:] @ 0x1768d =====

/* Function Stack Size: 0xc bytes */

void GameController::showHintButtonShine_(ID param_1,SEL param_2,bool param_3)

{
  ID IVar1;
  ID self;
  
  if (*(char *)(param_1 + playHint) != '\0') {
    return;
  }
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,1);
  IVar1 = _objc_msgSend(IVar1,PTR_s_getChildWithName__00382258,&cf_hintButtonShine);
  *(char *)(IVar1 + *(int *)PTR_visible_003209d4) = (char)param_3;
  if (param_3 == 1) {
    self = _objc_msgSend(IVar1,PTR_s_getTimeline__00382284,0);
    _objc_msgSend(self,PTR_s_setTimelineLoopType__00382574,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_playTimeline__00382318,0);
    return;
  }
  return;
}



// ===== -[GameController showSuperpowersInfoPopup] @ 0x1773d =====

/* Function Stack Size: 0x8 bytes */

void GameController::showSuperpowersInfoPopup(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar2 = gameScene;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + gameScene),PTR_s_isForcedSPUsing_003824f4);
  if ((IVar3 & 0xff) != 0) {
    return;
  }
  IVar3 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar4 = _objc_msgSend(IVar3,PTR_s_getPack_003824ac);
  IVar3 = _objc_msgSend(IVar3,PTR_s_getLevel_003824b0);
  iVar5 = HintPopup::notifyRestartedPack_level_
                    ((ID)PTR_HintPopup_00387fb8,PTR_s_notifyRestartedPack_level__00382724,IVar4,
                     IVar3);
  if (iVar5 != 3) {
    if (iVar5 == 0) {
      uVar6 = 0;
      goto LAB_000178cc;
    }
    IVar3 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
    IVar4 = _objc_msgSend((ID)PTR_HintPopup_00387fb8,PTR_s_alloc_0038215c);
    IVar4 = HintPopup::initWithType_controller_
                      (IVar4,PTR_s_initWithType_controller__00382728,iVar5,param_1);
    IVar4 = _objc_msgSend(IVar4,PTR_s_autorelease_003822c0);
    iVar1 = popup;
    *(ID *)(param_1 + popup) = IVar4;
    _objc_msgSend(IVar3,PTR_s_addChild__00382194);
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_showPopup_00382350);
    CTRPreferences::showedHintPopup((ID)PTR_CTRPreferences_00387f18,PTR_s_showedHintPopup_0038272c);
    *(undefined1 *)(*(int *)(param_1 + iVar2) + *(int *)PTR_updateable_003209d0) = 0;
    if (iVar5 == 1) {
      getGiftHints(param_1,PTR_s_getGiftHints_00382730);
    }
  }
  uVar6 = 1;
LAB_000178cc:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_showHintButtonShine__00382718,uVar6);
  return;
}



// ===== -[GameController superpowersCountChangedAnimated:] @ 0x178d9 =====

/* Function Stack Size: 0xc bytes */

void GameController::superpowersCountChangedAnimated_(ID param_1,SEL param_2,char param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateSuperpowersCountAnimated__0038258c,(int)param_3);
  return;
}



// ===== -[GameController hintsCountChangedAnimated:] @ 0x178e9 =====

/* Function Stack Size: 0xc bytes */

void GameController::hintsCountChangedAnimated_(ID param_1,SEL param_2,char param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateHintsCountAnimated__00382590,(int)param_3);
  return;
}



// ===== -[GameController magnetsCountChangedAnimated:] @ 0x178f9 =====

/* Function Stack Size: 0xc bytes */

void GameController::magnetsCountChangedAnimated_(ID param_1,SEL param_2,char param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateCandyMagnetCountAnimate__00382594,param_3 != '\0');
  return;
}



// ===== -[GameController superpowersPopupClosed] @ 0x17911 =====

/* Function Stack Size: 0x8 bytes */

void GameController::superpowersPopupClosed(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
  puVar1 = PTR_touchable_003209cc;
  if (*(char *)(param_1 + isGamePaused) == '\0') {
    *(undefined1 *)(IVar2 + *(int *)PTR_updateable_003209d0) = 1;
    *(undefined1 *)(IVar2 + *(int *)puVar1) = 1;
  }
  *(undefined4 *)(param_1 + popup) = 0;
  return;
}



// ===== -[GameController startRecordHint:] @ 0x17981 =====

/* Function Stack Size: 0xc bytes */

void GameController::startRecordHint_(ID param_1,SEL param_2,char param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar3 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,0);
  *(undefined1 *)(param_1 + playHint) = 0;
  *(undefined1 *)(param_1 + recordHint) = 1;
  iVar2 = levelHint;
  _objc_msgSend(*(ID *)(param_1 + levelHint),PTR_s_release_00382168);
  *(undefined4 *)(param_1 + iVar2) = 0;
  IVar4 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar5 = _objc_msgSend((ID)PTR_LevelHint_00387fa4,PTR_s_alloc_0038215c);
  IVar6 = _objc_msgSend(IVar4,PTR_s_getLevel_003824b0);
  IVar4 = _objc_msgSend(IVar4,PTR_s_getPack_003824ac);
  IVar4 = LevelHint::initWithLevel_pack_(IVar5,PTR_s_initWithLevel_pack__00382658,IVar6,IVar4);
  *(ID *)(param_1 + iVar2) = IVar4;
  puVar1 = PTR_nightLevel_00320a18;
  *(char *)(IVar4 + *(int *)PTR_candyRecorded_00320a44) = param_3;
  if (*(char *)(IVar3 + *(int *)puVar1) != '\0') {
    *(char *)(*(int *)(param_1 + iVar2) + *(int *)PTR_lampRecorded_00320a48) = param_3;
  }
  IVar4 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
  puVar1 = PTR_animateRestartDim_003209fc;
  *(undefined1 *)(IVar4 + *(int *)PTR_touchable_003209cc) = 0;
  *(undefined1 *)(IVar3 + *(int *)puVar1) = 0;
  IVar4 = _objc_msgSend(IVar3,PTR_s_isEnabled_00382734);
  if (IVar4 == 0) {
    levelStart(param_1,PTR_s_levelStart_003825f8);
  }
  _objc_msgSend(IVar3,PTR_s_reload_00382738);
  levelStarted(param_1,PTR_s_levelStarted_003825fc);
  setPaused_(param_1,PTR_s_setPaused__00382520,0);
  hideCurtainBanner(param_1,PTR_s_hideCurtainBanner_0038273c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_levelRestart_00382740);
  return;
}



// ===== -[GameController onButtonPressed:] @ 0x17b75 =====

/* Function Stack Size: 0xc bytes */

void GameController::onButtonPressed_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  char cVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  ID IVar10;
  int iVar11;
  undefined **ppuVar12;
  ID IVar13;
  undefined4 uVar14;
  int *piVar15;
  bool bVar16;
  cfstringStruct *local_8c;
  cfstringStruct *local_88;
  cfstringStruct *local_84;
  ID local_80;
  cfstringStruct *local_7c;
  cfstringStruct *local_78;
  cfstringStruct *local_74;
  ID local_70;
  cfstringStruct *local_6c;
  cfstringStruct *local_68;
  cfstringStruct *local_64;
  cfstringStruct *local_60;
  cfstringStruct *local_5c;
  cfstringStruct *local_58;
  ID local_54;
  cfstringStruct *local_50;
  cfstringStruct *local_4c;
  cfstringStruct *local_48;
  cfstringStruct *local_44;
  ID local_40;
  ID local_3c;
  ID local_38;
  cfstringStruct *local_34;
  cfstringStruct *local_30;
  ID local_2c;
  cfstringStruct *local_28;
  int local_24;
  
  puVar4 = PTR_s_sharedRootController_003823dc;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  Application::sharedRootController
            ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  puVar3 = PTR_s_getView__003824e0;
  IVar7 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar2 = PTR_s_getChild__003822bc;
  IVar8 = ViewController::getChild_(IVar7,PTR_s_getChild__003822bc,1);
  puVar1 = PTR_touchable_003209cc;
  *(undefined1 *)(IVar8 + *(int *)PTR_touchable_003209cc) = 1;
  hideBanner(param_1,PTR_s_hideBanner_00382744);
  iVar9 = playHint;
  if (*(char *)(param_1 + playHint) == '\0') {
    clearGameSceneTouches(param_1,PTR_s_clearGameSceneTouches_00382748);
  }
  puVar5 = PTR_s_closeTutorialForMagnet_00382770;
  switch(param_3) {
  case 0:
    if (*(char *)(param_1 + isGamePaused) == '\0') {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameController.m"
                   ,0x820,"-[GameController onButtonPressed:]");
    }
    IVar7 = ViewController::getChild_(IVar7,puVar2,0);
    iVar9 = tmpDimTime;
    puVar1 = PTR_s_logEvent__0038263c;
    *(undefined4 *)(IVar7 + *(int *)PTR_dimTime_00320a04) = *(undefined4 *)(param_1 + tmpDimTime);
    *(undefined4 *)(param_1 + iVar9) = 0;
    CTRRootController::logEvent_((ID)PTR_CTRRootController_00387f6c,puVar1,0x32de28);
    setPaused_(param_1,PTR_s_setPaused__00382520,0);
    ppuVar12 = &PTR_s_hideCurtainBanner_0038273c;
    goto LAB_00018d04;
  case 2:
    IVar8 = ViewController::getView_(param_1,puVar3,0);
    IVar8 = ViewController::getChild_(IVar8,puVar2,2);
    *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
    IVar7 = ViewController::getChild_(IVar7,puVar2,1);
    *(undefined1 *)(IVar7 + *(int *)puVar1) = 0;
    postFlurryLevelEvent_withMask_(param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32def8,0)
    ;
    *(undefined4 *)(param_1 + exitCode) = 1;
    goto LAB_00017e2a;
  case 3:
    IVar8 = ViewController::getView_(param_1,puVar3,0);
    IVar8 = ViewController::getChild_(IVar8,puVar2,2);
    *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
    IVar7 = ViewController::getChild_(IVar7,puVar2,1);
    *(undefined1 *)(IVar7 + *(int *)puVar1) = 0;
    postFlurryLevelEvent_withMask_(param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32dee8,0)
    ;
    *(undefined4 *)(param_1 + exitCode) = 0;
LAB_00017e2a:
    CTRSoundMgr::stopAll((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopAll_003825dc);
    levelQuit(param_1,PTR_s_levelQuit_003825e0);
    ppuVar12 = &PTR_s_hideCurtainBanner_0038273c;
LAB_00018a1e:
    _objc_msgSend(param_1,*ppuVar12);
    break;
  case 4:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar7 = ViewController::getChild_(IVar7,puVar2,5);
    *(undefined1 *)(IVar7 + *(int *)puVar1) = 0;
    *(undefined4 *)(param_1 + exitCode) = 1;
    CTRSoundMgr::stopAll((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopAll_003825dc);
    cVar6 = boxCloseHandled(param_1,PTR_s_boxCloseHandled_00382524);
    if (cVar6 == '\0') {
      boxClosed(param_1,PTR_s_boxClosed_00382754);
    }
    postFlurryLevelEvent_withMask_(param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32ded8,1)
    ;
    _objc_msgSend(param_1,PTR_s_performSelector_withObject_after_003825f0,PTR_s_deactivate_00382234,
                  0,0x9999999a,0x3fb99999);
    break;
  case 5:
    IVar8 = ViewController::getChild_(IVar7,puVar2,0);
    IVar13 = _objc_msgSend(IVar8,PTR_s_isForcedSPUsing_003824f4);
    puVar3 = PTR_dimTime_00320a04;
    if (((IVar13 & 0xff) == 0) && (*(char *)(param_1 + show_tutorial_magnet) == '\0')) {
      uVar14 = *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar8);
      *(undefined4 *)(tmpDimTime + param_1) = uVar14;
      *(undefined4 *)(IVar8 + *(int *)puVar3) = 0;
      if (*(char *)(param_1 + isGamePaused) != '\0') {
        FUN_0006462c(uVar14,&cf_Assert,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameController.m"
                     ,0x96c,"-[GameController onButtonPressed:]");
      }
      setPaused_(param_1,PTR_s_setPaused__00382520,1);
      IVar7 = ViewController::getChild_(IVar7,puVar2,1);
      *(undefined1 *)(IVar7 + *(int *)puVar1) = 0;
      IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
      puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
      IVar8 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
      IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
      local_80 = NSString::stringWithFormat_
                           ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf__i__i,IVar8,IVar7);
      puVar1 = PTR_CTRRootController_00387f6c;
      local_84 = &cf_level;
      IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_80,&local_84,1);
      CTRRootController::logEvent_withParameters_
                ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32df08,IVar7);
    }
    break;
  case 6:
    goto switchD_00017c5c_caseD_6;
  case 7:
    cVar6 = boxCloseHandled(param_1,PTR_s_boxCloseHandled_00382524);
    if (cVar6 == '\0') {
      boxClosed(param_1,PTR_s_boxClosed_00382754);
    }
    postFlurryLevelEvent_withMask_(param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32de38,1)
    ;
  case 1:
    IVar7 = ViewController::getChild_(IVar7,puVar2,0);
    IVar8 = _objc_msgSend(IVar7,PTR_s_isForcedSPUsing_003824f4);
    if (((IVar8 & 0xff) == 0) && (*(char *)(param_1 + show_tutorial_magnet) == '\0')) {
      *(undefined1 *)(param_1 + iVar9) = 0;
      *(undefined1 *)(param_1 + recordHint) = 0;
      *(undefined1 *)(param_1 + lastHintUsed) = 0;
      IVar8 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
      *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
      IVar8 = getCandyMagnetButton(param_1,PTR_s_getCandyMagnetButton_0038275c);
      *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
      IVar8 = _objc_msgSend(IVar7,PTR_s_isEnabled_00382734);
      if (IVar8 == 0) {
        levelStart(param_1,PTR_s_levelStart_003825f8);
      }
      *(undefined1 *)(IVar7 + *(int *)PTR_animateRestartDim_003209fc) = 1;
      _objc_msgSend(IVar7,PTR_s_reload_00382738);
      levelStarted(param_1,PTR_s_levelStarted_003825fc);
      setPaused_(param_1,PTR_s_setPaused__00382520,0);
      if (param_3 == 1) {
        postFlurryLevelEvent_withMask_
                  (param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32de48,2);
      }
      hideCurtainBanner(param_1,PTR_s_hideCurtainBanner_0038273c);
      ppuVar12 = &PTR_s_levelRestart_00382740;
LAB_00018d04:
      _objc_msgSend(param_1,*ppuVar12);
    }
    break;
  case 8:
    CTRSoundMgr::stopSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_stopSound__00382794,0x3f);
    cVar6 = boxCloseHandled(param_1,PTR_s_boxCloseHandled_00382524);
    if (cVar6 == '\0') {
      boxClosed(param_1,PTR_s_boxClosed_00382754);
    }
    postFlurryLevelEvent_withMask_(param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32dec8,1)
    ;
switchD_00017c5c_caseD_6:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar7 = ViewController::getChild_(IVar7,puVar2,5);
    *(undefined1 *)(IVar7 + *(int *)puVar1) = 0;
    iVar9 = FUN_00010990();
    if (iVar9 == 1) {
      IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
      IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
      CTRPreferences::setAskedForNotificationOnLevel_
                ((ID)PTR_CTRPreferences_00387f18,PTR_s_setAskedForNotificationOnLevel__00382798,
                 IVar7);
      ppuVar12 = &PTR_s_showNotificationPermissionsPopup_0038279c;
      goto LAB_00018a1e;
    }
    cVar6 = showInterstitial(param_1,PTR_s_showInterstitial_003827a0);
    if (cVar6 != '\0') break;
    ppuVar12 = &PTR_s_startNextLevel_003827a4;
    goto LAB_00018d04;
  case 9:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar13 = ViewController::getChild_(IVar7,puVar2,0);
    IVar7 = ViewController::getChild_(IVar7,puVar2,1);
    IVar7 = _objc_msgSend(IVar7,PTR_s_getChildWithName__00382258,&cf_superpowersButton);
    if ((*(char *)(param_1 + iVar9) != '\0') || (*(char *)(param_1 + show_tutorial_magnet) != '\0'))
    {
      if (*(int *)PTR____stack_chk_guard_003208fc == local_24) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar7,PTR_s_toggle_0038274c);
        return;
      }
      goto LAB_000193f0;
    }
    cVar6 = CTRPreferences::isUnlimitedSuperpowersEnabled
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedSuperpowersEnabled_00382540)
    ;
    if ((cVar6 == '\0') &&
       (iVar11 = CTRPreferences::getSuperpowersCount
                           ((ID)PTR_CTRPreferences_00387f18,PTR_s_getSuperpowersCount_00382548),
       (int)iVar11 < 1)) {
      if (*(char *)(IVar13 + *(int *)PTR_superpowerUsed_00320a38) == '\0') {
        _objc_msgSend(IVar7,PTR_s_toggle_0038274c);
        IVar8 = Application::sharedPreferences
                          ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
        piVar15 = (int *)PTR_iap_0032096c;
        if ((*(char *)(IVar13 + *(int *)PTR_noCandy_00320a1c) == '\0') ||
           ((*(char *)(IVar13 + *(int *)PTR_noCandyL_00320a20) == '\0' &&
            (*(char *)(IVar13 + *(int *)PTR_noCandyR_00320a24) == '\0')))) {
          IVar7 = _objc_msgSend(*(ID *)(IVar8 + *(int *)PTR_iap_0032096c),
                                PTR_s_checkInAppPurchaseEnabled_00382264);
          puVar2 = PTR_dimTime_00320a04;
          if (IVar7 != 1) {
            onButtonPressed_(param_1,PTR_s_onButtonPressed__00382720,5);
            goto LAB_0001937c;
          }
          *(undefined4 *)(tmpDimTime + param_1) =
               *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar13);
          puVar3 = PTR_updateable_003209d0;
          *(undefined4 *)(IVar13 + *(int *)puVar2) = 0;
          *(undefined1 *)(IVar13 + *(int *)puVar3) = 0;
          *(undefined1 *)(IVar13 + *(int *)puVar1) = 0;
          IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
          IVar8 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
          IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
          puVar4 = PTR_CTRRootController_00387f6c;
          local_34 = &cf_level;
          local_2c = NSString::stringWithFormat_
                               ((ID)PTR__OBJC_CLASS___NSString_00387f00,
                                PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar8,IVar7);
          puVar1 = PTR_s_dictionaryWithObjects_forKeys_co_003824d8;
          local_30 = &cf_type;
          local_28 = &cf_sp;
          IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                            ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                             PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_2c,&local_34,2);
          puVar2 = PTR_s_logEvent_withParameters__003824dc;
          CTRRootController::logEvent_withParameters_
                    ((ID)puVar4,PTR_s_logEvent_withParameters__003824dc,0x32ddf8,IVar7);
          puVar4 = PTR_CTRRootController_00387f6c;
          local_64 = &cf_tab;
          local_60 = &cf_sp;
          IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                            ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,puVar1,&local_60,&local_64,
                             1);
          CTRRootController::logEvent_withParameters_((ID)puVar4,puVar2,0x32d588,IVar7);
          puVar1 = PTR_SuperpowersBuyPopup_00387f8c;
          IVar7 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
          IVar7 = SuperpowersBuyPopup::createAndShowWithView_andDelegate_
                            ((ID)puVar1,PTR_s_createAndShowWithView_andDelegat_003825bc,IVar7,
                             param_1);
          *(ID *)(param_1 + popup) = IVar7;
        }
      }
    }
    else {
      IVar8 = _objc_msgSend(IVar7,PTR_s_on_00382750);
      if (IVar8 != 1) {
        ppuVar12 = &PTR_s_toggle_0038274c;
        param_1 = IVar7;
        goto LAB_00018a1e;
      }
      onButtonPressed_(IVar13,PTR_s_onButtonPressed__00382720,2);
    }
    break;
  case 10:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar7 = ViewController::getChild_(IVar7,puVar2,0);
    IVar8 = Application::sharedPreferences
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
    piVar15 = (int *)PTR_iap_0032096c;
    IVar13 = _objc_msgSend(*(ID *)(IVar8 + *(int *)PTR_iap_0032096c),
                           PTR_s_checkInAppPurchaseEnabled_00382264);
    puVar1 = PTR_dimTime_00320a04;
    if (IVar13 == 1) {
      *(undefined4 *)(tmpDimTime + param_1) = *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar7);
      *(undefined4 *)(IVar7 + *(int *)puVar1) = 0;
      postFlurryLevelEvent_withMask_
                (param_1,PTR_s_postFlurryLevelEvent_withMask__00382758,0x32df18,0);
      puVar1 = PTR_CTRRootController_00387f6c;
      local_8c = &cf_tab;
      local_88 = &cf_sp;
      IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_88,&local_8c,1);
      CTRRootController::logEvent_withParameters_
                ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32d588,IVar7);
      puVar1 = PTR_SuperpowersBuyPopup_00387f8c;
      IVar7 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
      IVar7 = SuperpowersBuyPopup::createAndShowWithView_andDelegate_
                        ((ID)puVar1,PTR_s_createAndShowWithView_andDelegat_003825bc,IVar7,param_1);
      *(ID *)(param_1 + popup) = IVar7;
      break;
    }
LAB_0001937c:
    IVar7 = *(ID *)(IVar8 + *piVar15);
    goto LAB_00019398;
  case 0xb:
    IVar7 = Application::sharedPreferences
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
    iVar11 = CTRPreferences::getHintsCount
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintsCount_0038253c);
    if (((int)iVar11 < 1) &&
       (cVar6 = CTRPreferences::isUnlimitedHintsEnabled
                          ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedHintsEnabled_00382538),
       puVar1 = PTR_iap_0032096c, cVar6 == '\0')) {
      IVar8 = _objc_msgSend(*(ID *)(IVar7 + *(int *)PTR_iap_0032096c),
                            PTR_s_checkInAppPurchaseEnabled_00382264);
      puVar2 = PTR_SuperpowersBuyPopup_00387f8c;
      if (IVar8 == 1) {
        IVar7 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
        IVar7 = SuperpowersBuyPopup::showWithView_delegate_showHint_
                          ((ID)puVar2,PTR_s_showWithView_delegate_showHint__00382764,IVar7,param_1,
                           '\x01');
        *(ID *)(param_1 + popup) = IVar7;
        puVar1 = PTR_CTRRootController_00387f6c;
        local_68 = &cf_hint;
        local_6c = &cf_tab;
        IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                          ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                           PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_68,&local_6c,1);
        CTRRootController::logEvent_withParameters_
                  ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32d588,IVar7);
      }
      else {
        onButtonPressed_(param_1,PTR_s_onButtonPressed__00382720,5);
        IVar8 = *(ID *)(IVar7 + *(int *)puVar1);
        IVar7 = CTRResourceMgr::getString_
                          ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0098);
        _objc_msgSend(IVar8,PTR_s_showInAppPurchaseDisabledPopupWi_003825c0,IVar7);
      }
    }
    else {
      restartLevelWithHint(param_1,PTR_s_restartLevelWithHint_00382760);
    }
    IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
    IVar8 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
    IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
    puVar4 = PTR_CTRRootController_00387f6c;
    local_4c = &cf_level;
    local_40 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                          &cf__i__i,IVar8,IVar7);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_48 = &cf_times;
    iVar11 = CTRPreferences::getHintPromoTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoTimes_003826d4);
    puVar1 = PTR_s_numberWithInt__00382480;
    local_3c = NSNumber::numberWithInt_((ID)puVar2,PTR_s_numberWithInt__00382480,iVar11);
    puVar2 = PTR__OBJC_CLASS___NSNumber_00387f58;
    local_44 = &cf_times_session;
    iVar11 = CTRPreferences::getHintPromoSessionTimes
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintPromoSessionTimes_003826d8);
    local_38 = NSNumber::numberWithInt_((ID)puVar2,puVar1,iVar11);
    IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                      ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                       PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_40,&local_4c,3);
    CTRRootController::logEvent_withParameters_
              ((ID)puVar4,PTR_s_logEvent_withParameters__003824dc,0x32de58,IVar7);
    break;
  case 0xc:
    IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
    iVar9 = levelHint;
    if ((((*(int *)(param_1 + levelHint) != 0) &&
         (IVar13 = *(ID *)(*(int *)(param_1 + levelHint) + *(int *)PTR_level_00320a4c),
         IVar8 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0), IVar13 == IVar8)) &&
        (IVar8 = *(ID *)(*(int *)(param_1 + iVar9) + *(int *)PTR_pack_00320a50),
        IVar7 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac), IVar8 == IVar7)) &&
       (*(char *)(*(int *)(param_1 + iVar9) + *(int *)PTR_processed_00320a54) != '\0')) {
      IVar7 = UIAlertView::alloc((ID)PTR__OBJC_CLASS___UIAlertView_00387f04,PTR_s_alloc_0038215c);
      param_1 = UIAlertView::initWithTitle_message_delegate_cancelButtonTitle_otherButtonTitles_
                          (IVar7,PTR_s_initWithTitle_message_delegate_c_003822f0,&cf_Overridehint,
                           &cf_Reallyoverridehint_,param_1,&cf_NO,&cf_YES,0);
      uVar14 = 1;
LAB_000188ac:
      UIAlertView::setTag_(param_1,PTR_s_setTag__00382768,uVar14);
      ppuVar12 = &PTR_s_show_003822fc;
      goto LAB_00018d04;
    }
    onButtonPressed_(param_1,PTR_s_onButtonPressed__00382720,0xe);
    break;
  case 0xd:
    IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
    iVar9 = levelHint;
    if (((*(int *)(param_1 + levelHint) != 0) &&
        (IVar13 = *(ID *)(*(int *)(param_1 + levelHint) + *(int *)PTR_level_00320a4c),
        IVar8 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0), IVar13 == IVar8)) &&
       ((IVar8 = *(ID *)(*(int *)(param_1 + iVar9) + *(int *)PTR_pack_00320a50),
        IVar7 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac), IVar8 == IVar7 &&
        (*(char *)(*(int *)(param_1 + iVar9) + *(int *)PTR_processed_00320a54) != '\0')))) {
      IVar7 = UIAlertView::alloc((ID)PTR__OBJC_CLASS___UIAlertView_00387f04,PTR_s_alloc_0038215c);
      param_1 = UIAlertView::initWithTitle_message_delegate_cancelButtonTitle_otherButtonTitles_
                          (IVar7,PTR_s_initWithTitle_message_delegate_c_003822f0,&cf_Overridehint,
                           &cf_Reallyoverridehint_,param_1,&cf_NO,&cf_YES,0);
      uVar14 = 2;
      goto LAB_000188ac;
    }
    startRecordHint_(param_1,PTR_s_startRecordHint__0038276c,'\x01');
    break;
  case 0xe:
    *(undefined1 *)(param_1 + iVar9) = 0;
    iVar9 = levelHint;
    puVar3 = PTR_s_release_00382168;
    *(undefined1 *)(param_1 + recordHint) = 1;
    _objc_msgSend(*(ID *)(param_1 + iVar9),puVar3);
    *(undefined4 *)(param_1 + iVar9) = 0;
    IVar8 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
    IVar13 = _objc_msgSend((ID)PTR_LevelHint_00387fa4,PTR_s_alloc_0038215c);
    IVar10 = _objc_msgSend(IVar8,PTR_s_getLevel_003824b0);
    IVar8 = _objc_msgSend(IVar8,PTR_s_getPack_003824ac);
    IVar8 = LevelHint::initWithLevel_pack_(IVar13,PTR_s_initWithLevel_pack__00382658,IVar10,IVar8);
    *(ID *)(param_1 + iVar9) = IVar8;
    IVar8 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
    *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
    IVar7 = ViewController::getChild_(IVar7,puVar2,0);
    IVar8 = _objc_msgSend(IVar7,PTR_s_isEnabled_00382734);
    if (IVar8 == 0) {
      levelStart(param_1,PTR_s_levelStart_003825f8);
    }
    *(undefined1 *)(IVar7 + *(int *)PTR_animateRestartDim_003209fc) = 0;
    _objc_msgSend(IVar7,PTR_s_reload_00382738);
    levelStarted(param_1,PTR_s_levelStarted_003825fc);
    setPaused_(param_1,PTR_s_setPaused__00382520,0);
    hideCurtainBanner(param_1,PTR_s_hideCurtainBanner_0038273c);
    ppuVar12 = &PTR_s_levelRestart_00382740;
    goto LAB_00018a1e;
  case 0xf:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar7 = ViewController::getChild_(IVar7,puVar2,0);
    if (((*(char *)(param_1 + iVar9) == '\0') &&
        (IVar7 = _objc_msgSend(IVar7,PTR_s_isForcedSPUsing_003824f4), (IVar7 & 0xff) == 0)) &&
       (*(char *)(param_1 + show_tutorial_magnet) == '\0')) {
      IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
      puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
      IVar8 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
      IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
      local_70 = NSString::stringWithFormat_
                           ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf__i__i,IVar8,IVar7);
      puVar1 = PTR_CTRRootController_00387f6c;
      local_74 = &cf_level;
      IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_70,&local_74,1);
      CTRRootController::logEvent_withParameters_
                ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32dea8,IVar7);
      restartLevelWithHint(param_1,PTR_s_restartLevelWithHint_00382760);
      break;
    }
    goto LAB_000193d4;
  case 0x10:
    goto switchD_00017c5c_caseD_10;
  case 0x11:
    *(undefined1 *)(param_1 + restart_active_magnet) = 1;
    closeTutorialForMagnet(param_1,puVar5);
    playTutorialAfterActivateMagnet(param_1,PTR_s_playTutorialAfterActivateMagnet_00382774);
    iVar11 = CTRPreferences::getMagnetsCount
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getMagnetsCount_003824e8);
    CTRPreferences::setMagnetsCount_
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_setMagnetsCount__00382778,iVar11 + 3);
    CTRPreferences::setMagnetTutorialShowed
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_setMagnetTutorialShowed_0038277c);
switchD_00017c5c_caseD_10:
    IVar7 = ViewController::getView_(param_1,puVar3,0);
    IVar8 = ViewController::getChild_(IVar7,puVar2,0);
    IVar7 = _objc_msgSend(IVar8,PTR_s_isActiveCandyMagnet_00382780);
    bVar16 = IVar7 != 0;
    if (!bVar16) {
      IVar7 = (ID)*(byte *)(param_1 + iVar9);
    }
    if ((bVar16 || IVar7 != 0) ||
       (IVar7 = _objc_msgSend(IVar8,PTR_s_isForcedSPUsing_003824f4), (IVar7 & 0xff) != 0)) break;
    iVar11 = CTRPreferences::getMagnetsCount
                       ((ID)PTR_CTRPreferences_00387f18,PTR_s_getMagnetsCount_003824e8);
    if (((int)iVar11 < 1) &&
       (cVar6 = CTRPreferences::isUnlimitedMagnetsEnabled
                          ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedMagnetsEnabled_003824ec)
       , cVar6 == '\0')) {
      IVar7 = Application::sharedPreferences
                        ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
      puVar2 = PTR_iap_0032096c;
      IVar13 = _objc_msgSend(*(ID *)(IVar7 + *(int *)PTR_iap_0032096c),
                             PTR_s_checkInAppPurchaseEnabled_00382264);
      if (IVar13 == 1) {
        IVar7 = Application::sharedRootController((ID)PTR_Application_00387ed8,puVar4);
        IVar13 = _objc_msgSend(IVar7,PTR_s_getPack_003824ac);
        IVar7 = _objc_msgSend(IVar7,PTR_s_getLevel_003824b0);
        puVar3 = PTR_CTRRootController_00387f6c;
        local_5c = &cf_level;
        local_54 = NSString::stringWithFormat_
                             ((ID)PTR__OBJC_CLASS___NSString_00387f00,
                              PTR_s_stringWithFormat__003822e8,&cf__d__d,IVar13,IVar7);
        puVar2 = PTR_s_dictionaryWithObjects_forKeys_co_003824d8;
        local_58 = &cf_type;
        local_50 = &cf_magnet;
        IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                          ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                           PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_54,&local_5c,2);
        puVar4 = PTR_s_logEvent_withParameters__003824dc;
        CTRRootController::logEvent_withParameters_
                  ((ID)puVar3,PTR_s_logEvent_withParameters__003824dc,0x32ddf8,IVar7);
        puVar3 = PTR_CTRRootController_00387f6c;
        local_7c = &cf_tab;
        local_78 = &cf_magnet;
        IVar7 = NSDictionary::dictionaryWithObjects_forKeys_count_
                          ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,puVar2,&local_78,&local_7c,1)
        ;
        CTRRootController::logEvent_withParameters_((ID)puVar3,puVar4,0x32d588,IVar7);
        puVar4 = PTR_dimTime_00320a04;
        *(undefined4 *)(tmpDimTime + param_1) =
             *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar8);
        puVar2 = PTR_updateable_003209d0;
        *(undefined4 *)(IVar8 + *(int *)puVar4) = 0;
        *(undefined1 *)(IVar8 + *(int *)puVar2) = 0;
        *(undefined1 *)(IVar8 + *(int *)puVar1) = 0;
        puVar1 = PTR_SuperpowersBuyPopup_00387f8c;
        IVar7 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
        IVar7 = SuperpowersBuyPopup::createAndShowWithView_andDelegate_
                          ((ID)puVar1,PTR_s_createAndShowWithView_andDelegat_003825bc,IVar7,param_1)
        ;
        SuperpowersBuyPopup::showMagnets(IVar7,PTR_s_showMagnets_00382790);
      }
      else {
        IVar7 = *(ID *)(IVar7 + *(int *)puVar2);
LAB_00019398:
        IVar8 = CTRResourceMgr::getString_
                          ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0098);
        _objc_msgSend(IVar7,PTR_s_showInAppPurchaseDisabledPopupWi_003825c0,IVar8);
      }
      break;
    }
    if (((*(char *)(IVar8 + *(int *)PTR_noCandy_00320a1c) != '\0') &&
        (*(char *)(IVar8 + *(int *)PTR_noCandyL_00320a20) != '\0')) &&
       (*(char *)(IVar8 + *(int *)PTR_noCandyR_00320a24) != '\0')) break;
    _objc_msgSend(IVar8,PTR_s_activateCandyMagnet_00382784);
    CTRPreferences::setMagnetsCount_
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_setMagnetsCount__00382778,iVar11 - 1);
    CloudSupport::updateMagnetsCount
              ((ID)PTR_CloudSupport_00387fb4,PTR_s_updateMagnetsCount_00382788);
    ppuVar12 = &PTR_s_candyMagnetButtonActive_0038278c;
    goto LAB_00018d04;
  default:
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameController.m"
                 ,0x988,"-[GameController onButtonPressed:]");
  }
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x2f);
LAB_000193d4:
  if (*(int *)PTR____stack_chk_guard_003208fc == local_24) {
    return;
  }
LAB_000193f0:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ===== -[GameController restartLevelWithHint] @ 0x193f5 =====

/* Function Stack Size: 0x8 bytes */

void GameController::restartLevelWithHint(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *op;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  ID IVar9;
  ID IVar10;
  ID IVar11;
  int iVar12;
  undefined4 uVar13;
  cfstringStruct *local_30;
  cfstringStruct *local_2c;
  cfstringStruct *local_28;
  ID local_24;
  
  puVar3 = PTR_s_getView__003824e0;
  IVar9 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar2 = PTR_s_getChild__003822bc;
  IVar9 = ViewController::getChild_(IVar9,PTR_s_getChild__003822bc,1);
  IVar10 = Application::sharedRootController
                     ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar9 = _objc_msgSend(IVar9,PTR_s_getChildWithName__00382258,&cf_superpowersButton);
  IVar9 = _objc_msgSend(IVar9,PTR_s_on_00382750);
  if (IVar9 == 0) {
    IVar9 = ViewController::getView_(param_1,puVar3,0);
    IVar9 = ViewController::getChild_(IVar9,puVar2,0);
    iVar6 = playHint;
    if ((((*(char *)(param_1 + playHint) == '\0') &&
         (IVar11 = _objc_msgSend(IVar9,PTR_s_isForcedSPUsing_003824f4), (IVar11 & 0xff) == 0)) &&
        (IVar9 = _objc_msgSend(IVar9,PTR_s_isActiveCandyMagnet_00382780), IVar9 == 0)) &&
       (*(char *)(param_1 + show_tutorial_magnet) == '\0')) {
      showHintButtonShine_(param_1,PTR_s_showHintButtonShine__00382718,0);
      puVar1 = PTR_s_isUnlimitedHintsEnabled_00382538;
      cVar8 = CTRPreferences::isUnlimitedHintsEnabled
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedHintsEnabled_00382538);
      if ((cVar8 == '\0') &&
         (iVar12 = CTRPreferences::getHintsCount
                             ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintsCount_0038253c),
         puVar4 = PTR_CTRPreferences_00387f18, (int)iVar12 < 1)) {
        IVar9 = _objc_msgSend(IVar10,PTR_s_getPack_003824ac);
        IVar11 = _objc_msgSend(IVar10,PTR_s_getLevel_003824b0);
        cVar8 = CTRPreferences::getHintUsedForPack_level_
                          ((ID)puVar4,PTR_s_getHintUsedForPack_level__00382534,IVar9,IVar11);
        if (cVar8 == '\0') {
          IVar9 = Application::sharedPreferences
                            ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
          puVar1 = PTR_iap_0032096c;
          IVar10 = _objc_msgSend(*(ID *)(IVar9 + *(int *)PTR_iap_0032096c),
                                 PTR_s_checkInAppPurchaseEnabled_00382264);
          if (IVar10 == 1) {
            IVar9 = ViewController::getView_(param_1,puVar3,0);
            IVar9 = ViewController::getChild_(IVar9,puVar2,0);
            puVar2 = PTR_dimTime_00320a04;
            *(undefined4 *)(tmpDimTime + param_1) =
                 *(undefined4 *)(*(int *)PTR_dimTime_00320a04 + IVar9);
            puVar3 = PTR_updateable_003209d0;
            *(undefined4 *)(IVar9 + *(int *)puVar2) = 0;
            puVar2 = PTR_touchable_003209cc;
            *(undefined1 *)(IVar9 + *(int *)puVar3) = 0;
            *(undefined1 *)(IVar9 + *(int *)puVar2) = 0;
            puVar2 = PTR_SuperpowersBuyPopup_00387f8c;
            IVar9 = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
            IVar9 = SuperpowersBuyPopup::showWithView_delegate_showHint_
                              ((ID)puVar2,PTR_s_showWithView_delegate_showHint__00382764,IVar9,
                               param_1,'\x01');
            *(ID *)(param_1 + popup) = IVar9;
            puVar2 = PTR_CTRRootController_00387f6c;
            local_2c = &cf_hint;
            local_30 = &cf_tab;
            IVar9 = NSDictionary::dictionaryWithObjects_forKeys_count_
                              ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                               PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_2c,&local_30,1
                              );
            CTRRootController::logEvent_withParameters_
                      ((ID)puVar2,PTR_s_logEvent_withParameters__003824dc,0x32d588,IVar9);
            return;
          }
          onButtonPressed_(param_1,PTR_s_onButtonPressed__00382720,5);
          uVar13 = *(undefined4 *)(IVar9 + *(int *)puVar1);
          IVar9 = CTRResourceMgr::getString_
                            ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0098);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (uVar13,PTR_s_showInAppPurchaseDisabledPopupWi_003825c0,IVar9);
          return;
        }
      }
      puVar5 = PTR__OBJC_CLASS___NSString_00387f00;
      puVar4 = PTR_s_getPack_003824ac;
      IVar9 = _objc_msgSend(IVar10,PTR_s_getPack_003824ac);
      op = PTR_s_getLevel_003824b0;
      IVar11 = _objc_msgSend(IVar10,PTR_s_getLevel_003824b0);
      local_24 = NSString::stringWithFormat_
                           ((ID)puVar5,PTR_s_stringWithFormat__003822e8,&cf__i__i,IVar9,IVar11);
      puVar5 = PTR_CTRRootController_00387f6c;
      local_28 = &cf_level;
      IVar9 = NSDictionary::dictionaryWithObjects_forKeys_count_
                        ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                         PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_24,&local_28,1);
      CTRRootController::logEvent_withParameters_
                ((ID)puVar5,PTR_s_logEvent_withParameters__003824dc,0x32df28,IVar9);
      iVar7 = recordHint;
      *(undefined1 *)(param_1 + iVar6) = 1;
      *(undefined1 *)(param_1 + iVar7) = 0;
      puVar5 = PTR_CTRPreferences_00387f18;
      IVar9 = _objc_msgSend(IVar10,puVar4);
      IVar11 = _objc_msgSend(IVar10,op);
      cVar8 = CTRPreferences::getHintUsedForPack_level_
                        ((ID)puVar5,PTR_s_getHintUsedForPack_level__00382534,IVar9,IVar11);
      if (cVar8 == '\0') {
        CTRPreferences::alterHintsCount_
                  ((ID)PTR_CTRPreferences_00387f18,PTR_s_alterHintsCount__00382714,0xffffffff);
        cVar8 = CTRPreferences::isUnlimitedHintsEnabled((ID)PTR_CTRPreferences_00387f18,puVar1);
        if ((cVar8 == '\0') &&
           (iVar12 = CTRPreferences::getHintsCount
                               ((ID)PTR_CTRPreferences_00387f18,PTR_s_getHintsCount_0038253c),
           iVar12 == 0)) {
          *(undefined1 *)(param_1 + lastHintUsed) = 1;
        }
      }
      puVar1 = PTR_CTRPreferences_00387f18;
      IVar9 = _objc_msgSend(IVar10,puVar4);
      IVar10 = _objc_msgSend(IVar10,op);
      CTRPreferences::setHintUsed_pack_level_
                ((ID)puVar1,PTR_s_setHintUsed_pack_level__003827a8,'\x01',IVar9,IVar10);
      CloudSupport::updateHintsCount((ID)PTR_CloudSupport_00387fb4,PTR_s_updateHintsCount_003827ac);
      IVar9 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
      *(undefined1 *)(IVar9 + *(int *)PTR_touchable_003209cc) = 0;
      IVar9 = ViewController::getView_(param_1,puVar3,0);
      IVar9 = ViewController::getChild_(IVar9,puVar2,0);
      IVar10 = _objc_msgSend(IVar9,PTR_s_isEnabled_00382734);
      if (IVar10 == 0) {
        levelStart(param_1,PTR_s_levelStart_003825f8);
      }
      *(undefined1 *)(IVar9 + *(int *)PTR_animateRestartDim_003209fc) = 1;
      _objc_msgSend(IVar9,PTR_s_reload_00382738);
      levelStarted(param_1,PTR_s_levelStarted_003825fc);
      setPaused_(param_1,PTR_s_setPaused__00382520,0);
      hideCurtainBanner(param_1,PTR_s_hideCurtainBanner_0038273c);
      levelRestart(param_1,PTR_s_levelRestart_00382740);
    }
  }
  return;
}



// ===== -[GameController setPaused:] @ 0x199bd =====

/* Function Stack Size: 0xc bytes */

void GameController::setPaused_(ID param_1,SEL param_2,bool param_3)

{
  undefined1 uVar1;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  ID IVar5;
  int iVar6;
  undefined *puVar7;
  
  iVar3 = isGamePaused;
  *(char *)(param_1 + isGamePaused) = (char)param_3;
  IVar4 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar2 = PTR_s_getChild__003822bc;
  IVar5 = ViewController::getChild_(IVar4,PTR_s_getChild__003822bc,2);
  puVar7 = PTR_s_setEnabled__0038225c;
  _objc_msgSend(IVar5,PTR_s_setEnabled__0038225c,param_3);
  IVar5 = ViewController::getChild_(IVar4,puVar2,1);
  _objc_msgSend(IVar5,puVar7,param_3 ^ 1);
  IVar5 = ViewController::getChild_(IVar4,puVar2,0);
  uVar1 = (undefined1)(param_3 ^ 1);
  *(undefined1 *)(IVar5 + *(int *)PTR_touchable_003209cc) = uVar1;
  IVar4 = ViewController::getChild_(IVar4,puVar2,0);
  *(undefined1 *)(IVar4 + *(int *)PTR_updateable_003209d0) = uVar1;
  if (*(char *)(param_1 + iVar3) == '\0') {
    param_1 = (ID)PTR_CTRSoundMgr_00387f70;
    puVar7 = PTR_s_unpause_0038242c;
  }
  else {
    CTRSoundMgr::pause();
    IVar4 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar5 = _objc_msgSend(IVar4,PTR_s_isPicker_003825ec);
    puVar7 = PTR_CTRPreferences_00387f18;
    if (IVar5 == 1) {
      IVar5 = *(ID *)(param_1 + mapNameLabel);
      IVar4 = _objc_msgSend(IVar4,PTR_s_getMapName_003827b0);
    }
    else {
      IVar5 = _objc_msgSend(IVar4,PTR_s_getPack_003824ac);
      IVar4 = _objc_msgSend(IVar4,PTR_s_getLevel_003824b0);
      iVar6 = CTRPreferences::getScoreForPack_Level_
                        ((ID)puVar7,PTR_s_getScoreForPack_Level__0038257c,IVar5,IVar4);
      puVar7 = PTR__OBJC_CLASS___NSString_00387f00;
      IVar5 = *(ID *)(param_1 + mapNameLabel);
      IVar4 = CTRResourceMgr::getString_
                        ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getString__00382334,0x2e0017);
      IVar4 = NSString::stringWithFormat_
                        ((ID)puVar7,PTR_s_stringWithFormat__003822e8,&cf_____d,IVar4,iVar6);
    }
    _objc_msgSend(IVar5,PTR_s_setString__003822ec,IVar4);
    CTRPreferences::isBurstlyEnabled
              ((ID)PTR_CTRPreferences_00387f18,PTR_s_isBurstlyEnabled_003827b4);
    showCurtainBanner(param_1,PTR_s_showCurtainBanner_003827b8);
    puVar7 = PTR_s_showBanner_003827bc;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,puVar7);
  return;
}



// ===== -[GameController touchesBegan:withEvent:] @ 0x19c09 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::touchesBegan_withEvent_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar1;
  undefined *op_02;
  undefined *op_03;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *op_04;
  int iVar7;
  int iVar8;
  ID IVar9;
  bool bVar10;
  ID IVar11;
  int iVar12;
  ID IVar13;
  TouchRecord *this;
  int iVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  float extraout_s0;
  float extraout_s1;
  float extraout_s1_00;
  float fVar20;
  Vector VVar19;
  Vector extraout_d0;
  float fVar21;
  undefined *puVar22;
  SEL pcVar23;
  undefined4 uVar24;
  uint local_bc;
  SEL local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  ID local_6c;
  undefined *local_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  iVar15 = *(int *)PTR____stack_chk_guard_003208fc;
  local_24 = iVar15;
  IVar9 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar9 = ViewController::getChild_(IVar9,PTR_s_getChild__003822bc,0);
  if ((*(int *)(IVar9 + *(int *)PTR_drawingPoppedUp_00320a08) == 0) ||
     (*(char *)(*(int *)(IVar9 + *(int *)PTR_drawingPoppedUp_00320a08) +
               *(int *)PTR_drawingVisible_003209f8) == '\0')) {
    local_68 = PTR_GameController_003888f4;
    local_6c = param_1;
    bVar10 = ViewController::touchesBegan_withEvent_
                       ((ID)&local_6c,PTR_s_touchesBegan_withEvent__00382220,param_3,param_4);
    if (bVar10 == 0) goto LAB_00019ca2;
  }
  else {
LAB_00019ca2:
    op_02 = PTR_s_allocAndAutorelease_003822a4;
    if (*(char *)(IVar9 + *(int *)PTR_touchable_003209cc) == '\0') {
      bVar10 = 0;
      goto LAB_00019fa6;
    }
    IVar9 = NSMutableSet::allocAndAutorelease
                      ((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,
                       PTR_s_allocAndAutorelease_003822a4);
    IVar11 = _objc_msgSend(param_3,PTR_s_count_00382254);
    IVar9 = NSMutableSet::initWithCapacity_(IVar9,PTR_s_initWithCapacity__003827c0,IVar11);
    iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_7c = 0;
    local_8c = 0;
    iStack_78 = iStack_88;
    piStack_74 = local_84;
    uStack_70 = uStack_80;
    IVar11 = _objc_msgSend(param_3,PTR_s_allObjects_003827c4);
    op_01 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    fVar21 = 2.24208e-44;
    local_bc = _objc_msgSend(IVar11,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,
                             auStack_64,0x10);
    iVar8 = levelHint;
    iVar7 = recordHint;
    op_04 = PTR_s_addTouch__003827e0;
    puVar6 = PTR_s_setTouchTime__003827dc;
    puVar5 = PTR_s_setIndex__003827d4;
    puVar4 = PTR_s_uitouchAdress_003827d0;
    puVar3 = PTR_s_setUitouchAdress__003827cc;
    puVar2 = PTR_s_setPosition__003827c8;
    op_03 = PTR_s_locationInView__00382438;
    puVar1 = PTR_s_sharedCanvas_003821ec;
    op_00 = PTR_s_addObject__00382160;
    op = PTR_s_init_00382150;
    if (local_bc != 0) {
      iVar18 = param_1 + touchAddressMap;
      iVar12 = *local_84;
      puVar22 = PTR_levelTime_00320a14;
      pcVar23 = PTR_s_setType__003827d8;
      uVar24 = gameScene;
      do {
        uVar16 = 0;
        do {
          if (*local_84 != iVar12) {
            _objc_enumerationMutation(IVar11);
          }
          iVar17 = *(int *)(iStack_88 + uVar16 * 4);
          IVar13 = Application::sharedCanvas((ID)PTR_Application_00387ed8,puVar1);
          if (iVar17 == 0) {
            local_90 = 0.0;
            local_94 = 0;
            fVar20 = extraout_s1;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_94,iVar17,op_03,IVar13,fVar21,puVar22,pcVar23,
                                uVar24);
            fVar20 = extraout_s1_00;
          }
          if (param_1 == 0) {
            local_98 = 0;
            local_9c = (SEL)0x0;
          }
          else {
            VVar19.field1_0x4 = fVar20;
            VVar19.field0_0x0 = local_90;
            fVar21 = local_90;
            ViewController::convertTouchForLandscape_((ID)&local_9c,(SEL)param_1,VVar19);
          }
          IVar13 = _objc_msgSend((ID)PTR_TouchRecord_00387fc0,op_02);
          this = (TouchRecord *)_objc_msgSend(IVar13,op);
          TouchRecord::setPosition_(this,(ID)puVar2,local_9c,extraout_d0);
          TouchRecord::setUitouchAdress_((ID)this,puVar3,iVar17);
          iVar17 = 0;
          while (*(int *)(iVar18 + iVar17 * 4) != 0) {
            iVar17 = iVar17 + 1;
            if (4 < (int)iVar17) goto LAB_00019f92;
          }
          iVar14 = TouchRecord::uitouchAdress((ID)this,puVar4);
          *(int *)(iVar18 + iVar17 * 4) = iVar14;
          if (iVar17 == 0xffffffff) {
LAB_00019f92:
            bVar10 = 1;
            iVar15 = *(int *)PTR____stack_chk_guard_003208fc;
            goto LAB_00019fa6;
          }
          TouchRecord::setIndex_((ID)this,puVar5,iVar17);
          if (*(char *)(param_1 + iVar7) != '\0') {
            TouchRecord::setType_((ID)this,pcVar23,0);
            TouchRecord::setTouchTime_((ID)this,puVar6,extraout_s0);
            _objc_msgSend(*(ID *)(param_1 + iVar8),op_04,this);
          }
          NSMutableSet::addObject_(IVar9,op_00,this);
          uVar16 = uVar16 + 1;
        } while (uVar16 < local_bc);
        fVar21 = 2.24208e-44;
        local_bc = _objc_msgSend(IVar11,op_01,&local_8c,auStack_64);
        iVar15 = *(int *)PTR____stack_chk_guard_003208fc;
      } while (local_bc != 0);
    }
    processTouchesBegan_event_(param_1,PTR_s_processTouchesBegan_event__003827e4,IVar9,param_4);
  }
  bVar10 = 1;
LAB_00019fa6:
  if (iVar15 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar10;
}



// ===== -[GameController processTouchesBegan:event:] @ 0x19fb9 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::processTouchesBegan_event_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined4 uVar1;
  ID IVar2;
  ID IVar3;
  uint uVar4;
  ID IVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  undefined1 auStack_7c [64];
  int local_3c;
  
  local_3c = *(int *)PTR____stack_chk_guard_003208fc;
  if (((*(char *)(param_1 + playHint) == '\0') ||
      (*(char *)(*(int *)(param_1 + gameScene) + *(int *)PTR_pauseReplay_00320a28) != '\0')) ||
     (param_4 == 0)) {
    IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_98 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_94 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_90 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_8c = 0;
    local_9c = 0;
    iStack_88 = iStack_98;
    piStack_84 = local_94;
    uStack_80 = uStack_90;
    IVar3 = _objc_msgSend(param_3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                          auStack_7c,0x10);
    op_02 = PTR_s_touchDownX_Y_Index__003827f0;
    op_01 = PTR_s_index_003827ec;
    op_00 = PTR_s_position_003827e8;
    if (IVar3 != 0) {
      iVar6 = *local_94;
      do {
        uVar4 = 0;
        do {
          if (*local_94 != iVar6) {
            _objc_enumerationMutation(param_3);
          }
          IVar5 = *(ID *)(iStack_98 + uVar4 * 4);
          if (IVar5 == 0) {
            uVar7 = 0;
            local_a0 = 0;
            local_a8 = 0;
            local_a4 = 0;
            local_ac = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_a4,IVar5,op_00);
            uVar7 = local_a4;
            _objc_msgSend_stret((undefined *)&local_ac,IVar5,op_00);
          }
          uVar1 = local_a8;
          IVar5 = _objc_msgSend(IVar5,op_01);
          _objc_msgSend(IVar2,op_02,uVar7,uVar1,IVar5);
          uVar4 = uVar4 + 1;
        } while (uVar4 < IVar3);
        IVar3 = _objc_msgSend(param_3,op,&local_9c,auStack_7c,0x10);
      } while (IVar3 != 0);
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_3c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameController touchesMoved:withEvent:] @ 0x1a151 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::touchesMoved_withEvent_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar1;
  undefined *op_02;
  undefined *op_03;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *op_04;
  int iVar7;
  ID IVar8;
  bool bVar9;
  ID IVar10;
  int iVar11;
  ID IVar12;
  TouchRecord *this;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  float extraout_s0;
  float extraout_s1;
  float extraout_s1_00;
  float fVar20;
  Vector VVar19;
  Vector extraout_d0;
  float fVar21;
  undefined *puVar22;
  SEL pcVar23;
  undefined4 uVar24;
  uint local_c0;
  SEL local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  ID local_6c;
  undefined *local_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  iVar14 = *(int *)PTR____stack_chk_guard_003208fc;
  local_24 = iVar14;
  IVar8 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar8 = ViewController::getChild_(IVar8,PTR_s_getChild__003822bc,0);
  local_68 = PTR_GameController_003888f4;
  local_6c = param_1;
  bVar9 = ViewController::touchesMoved_withEvent_
                    ((ID)&local_6c,PTR_s_touchesMoved_withEvent__00382224,param_3,param_4);
  op_02 = PTR_s_allocAndAutorelease_003822a4;
  if (bVar9 == 0) {
    if (*(char *)(IVar8 + *(int *)PTR_touchable_003209cc) == '\0') {
      bVar9 = 0;
    }
    else {
      IVar8 = NSMutableSet::allocAndAutorelease
                        ((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,
                         PTR_s_allocAndAutorelease_003822a4);
      IVar10 = _objc_msgSend(param_3,PTR_s_count_00382254);
      IVar8 = NSMutableSet::initWithCapacity_(IVar8,PTR_s_initWithCapacity__003827c0,IVar10);
      iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_7c = 0;
      local_8c = 0;
      iStack_78 = iStack_88;
      piStack_74 = local_84;
      uStack_70 = uStack_80;
      IVar10 = _objc_msgSend(param_3,PTR_s_allObjects_003827c4);
      op_01 = PTR_s_countByEnumeratingWithState_obje_0038216c;
      fVar21 = 2.24208e-44;
      local_c0 = _objc_msgSend(IVar10,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,
                               auStack_64,0x10);
      iVar7 = levelHint;
      iVar14 = recordHint;
      op_04 = PTR_s_addTouch__003827e0;
      puVar6 = PTR_s_setTouchTime__003827dc;
      puVar5 = PTR_s_setIndex__003827d4;
      puVar4 = PTR_s_uitouchAdress_003827d0;
      puVar3 = PTR_s_setUitouchAdress__003827cc;
      puVar2 = PTR_s_setPosition__003827c8;
      op_03 = PTR_s_locationInView__00382438;
      puVar1 = PTR_s_sharedCanvas_003821ec;
      op_00 = PTR_s_addObject__00382160;
      op = PTR_s_init_00382150;
      if (local_c0 != 0) {
        iVar16 = param_1 + touchAddressMap;
        iVar11 = *local_84;
        puVar22 = PTR_levelTime_00320a14;
        pcVar23 = PTR_s_setType__003827d8;
        uVar24 = gameScene;
        do {
          uVar17 = 0;
          do {
            if (*local_84 != iVar11) {
              _objc_enumerationMutation(IVar10);
            }
            iVar18 = *(int *)(iStack_88 + uVar17 * 4);
            IVar12 = Application::sharedCanvas((ID)PTR_Application_00387ed8,puVar1);
            if (iVar18 == 0) {
              local_90 = 0.0;
              local_94 = 0;
              fVar20 = extraout_s1;
            }
            else {
              _objc_msgSend_stret((undefined *)&local_94,iVar18,op_03,IVar12,fVar21,puVar22,pcVar23,
                                  uVar24);
              fVar20 = extraout_s1_00;
            }
            if (param_1 == 0) {
              local_98 = 0;
              local_9c = (SEL)0x0;
            }
            else {
              VVar19.field1_0x4 = fVar20;
              VVar19.field0_0x0 = local_90;
              fVar21 = local_90;
              ViewController::convertTouchForLandscape_((ID)&local_9c,(SEL)param_1,VVar19);
            }
            IVar12 = _objc_msgSend((ID)PTR_TouchRecord_00387fc0,op_02);
            this = (TouchRecord *)_objc_msgSend(IVar12,op);
            TouchRecord::setPosition_(this,(ID)puVar2,local_9c,extraout_d0);
            TouchRecord::setUitouchAdress_((ID)this,puVar3,iVar18);
            iVar18 = 0;
            while (iVar15 = *(int *)(iVar16 + iVar18 * 4),
                  iVar13 = TouchRecord::uitouchAdress((ID)this,puVar4), iVar15 != iVar13) {
              iVar18 = iVar18 + 1;
              if (4 < (int)iVar18) goto LAB_0001a4aa;
            }
            if (iVar18 == 0xffffffff) goto LAB_0001a4aa;
            TouchRecord::setIndex_((ID)this,puVar5,iVar18);
            if (*(char *)(param_1 + iVar14) != '\0') {
              TouchRecord::setType_((ID)this,pcVar23,1);
              TouchRecord::setTouchTime_((ID)this,puVar6,extraout_s0);
              _objc_msgSend(*(ID *)(param_1 + iVar7),op_04,this);
            }
            NSMutableSet::addObject_(IVar8,op_00,this);
            uVar17 = uVar17 + 1;
          } while (uVar17 < local_c0);
          fVar21 = 2.24208e-44;
          local_c0 = _objc_msgSend(IVar10,op_01,&local_8c,auStack_64);
        } while (local_c0 != 0);
      }
      processTouchesMoved_event_(param_1,PTR_s_processTouchesMoved_event__003827f4,IVar8,param_4);
LAB_0001a4aa:
      bVar9 = 1;
      iVar14 = *(int *)PTR____stack_chk_guard_003208fc;
    }
  }
  else {
    bVar9 = 1;
  }
  if (iVar14 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar9;
}



// ===== -[GameController processTouchesMoved:event:] @ 0x1a4d1 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::processTouchesMoved_event_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined4 uVar1;
  ID IVar2;
  ID IVar3;
  uint uVar4;
  ID IVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  undefined1 auStack_7c [64];
  int local_3c;
  
  local_3c = *(int *)PTR____stack_chk_guard_003208fc;
  if (((*(char *)(param_1 + playHint) == '\0') ||
      (*(char *)(*(int *)(param_1 + gameScene) + *(int *)PTR_pauseReplay_00320a28) != '\0')) ||
     (param_4 == 0)) {
    IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_98 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_94 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_90 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_8c = 0;
    local_9c = 0;
    iStack_88 = iStack_98;
    piStack_84 = local_94;
    uStack_80 = uStack_90;
    IVar3 = _objc_msgSend(param_3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                          auStack_7c,0x10);
    op_02 = PTR_s_touchMoveX_Y_Index__003827f8;
    op_01 = PTR_s_index_003827ec;
    op_00 = PTR_s_position_003827e8;
    if (IVar3 != 0) {
      iVar6 = *local_94;
      do {
        uVar4 = 0;
        do {
          if (*local_94 != iVar6) {
            _objc_enumerationMutation(param_3);
          }
          IVar5 = *(ID *)(iStack_98 + uVar4 * 4);
          if (IVar5 == 0) {
            uVar7 = 0;
            local_a0 = 0;
            local_a8 = 0;
            local_a4 = 0;
            local_ac = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_a4,IVar5,op_00);
            uVar7 = local_a4;
            _objc_msgSend_stret((undefined *)&local_ac,IVar5,op_00);
          }
          uVar1 = local_a8;
          IVar5 = _objc_msgSend(IVar5,op_01);
          _objc_msgSend(IVar2,op_02,uVar7,uVar1,IVar5);
          uVar4 = uVar4 + 1;
        } while (uVar4 < IVar3);
        IVar3 = _objc_msgSend(param_3,op,&local_9c,auStack_7c,0x10);
      } while (IVar3 != 0);
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_3c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameController touchesEnded:withEvent:] @ 0x1a669 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::touchesEnded_withEvent_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar1;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op_06;
  int iVar8;
  int iVar9;
  ID IVar10;
  bool bVar11;
  ID IVar12;
  int iVar13;
  ID IVar14;
  TouchRecord *this;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint uVar19;
  undefined4 *puVar20;
  float extraout_s0;
  float extraout_s1;
  float extraout_s1_00;
  float fVar22;
  Vector VVar21;
  Vector extraout_d0;
  undefined4 uVar23;
  int *piVar24;
  undefined4 uVar25;
  uint local_b0;
  SEL local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  float local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  ID local_7c;
  undefined *local_78;
  undefined1 auStack_74 [64];
  int local_34;
  
  iVar17 = *(int *)PTR____stack_chk_guard_003208fc;
  local_34 = iVar17;
  IVar10 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar10 = ViewController::getChild_(IVar10,PTR_s_getChild__003822bc,0);
  local_78 = PTR_GameController_003888f4;
  local_7c = param_1;
  bVar11 = ViewController::touchesEnded_withEvent_
                     ((ID)&local_7c,PTR_s_touchesEnded_withEvent__00382228,param_3,param_4);
  op_03 = PTR_s_allocAndAutorelease_003822a4;
  if (bVar11 == 0) {
    if (*(char *)(IVar10 + *(int *)PTR_touchable_003209cc) == '\0') {
      bVar11 = 0;
    }
    else {
      IVar10 = NSMutableSet::allocAndAutorelease
                         ((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,
                          PTR_s_allocAndAutorelease_003822a4);
      op_02 = PTR_s_count_00382254;
      IVar12 = _objc_msgSend(param_3,PTR_s_count_00382254);
      IVar10 = NSMutableSet::initWithCapacity_(IVar10,PTR_s_initWithCapacity__003827c0,IVar12);
      uVar23 = 0;
      iVar17 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      piVar24 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uVar25 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_8c = 0;
      local_9c = 0;
      iStack_98 = iVar17;
      local_94 = piVar24;
      uStack_90 = uVar25;
      iStack_88 = iVar17;
      piStack_84 = piVar24;
      uStack_80 = uVar25;
      IVar12 = _objc_msgSend(param_3,PTR_s_allObjects_003827c4);
      op_01 = PTR_s_countByEnumeratingWithState_obje_0038216c;
      local_b0 = _objc_msgSend(IVar12,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                               auStack_74,0x10);
      iVar9 = levelHint;
      iVar8 = recordHint;
      op_06 = PTR_s_addTouch__003827e0;
      puVar7 = PTR_s_setTouchTime__003827dc;
      puVar6 = PTR_s_setType__003827d8;
      puVar5 = PTR_s_setIndex__003827d4;
      puVar4 = PTR_s_uitouchAdress_003827d0;
      puVar3 = PTR_s_setUitouchAdress__003827cc;
      puVar2 = PTR_s_setPosition__003827c8;
      op_05 = PTR_s_locationInView__00382438;
      op_04 = PTR_s_allTouches_00382434;
      puVar1 = PTR_s_sharedCanvas_003821ec;
      op_00 = PTR_s_addObject__00382160;
      op = PTR_s_init_00382150;
      if (local_b0 != 0) {
        puVar20 = (undefined4 *)(param_1 + touchAddressMap);
        iVar13 = *local_94;
        do {
          uVar19 = 0;
          do {
            if (*local_94 != iVar13) {
              _objc_enumerationMutation(IVar12);
            }
            iVar16 = *(int *)(iStack_98 + uVar19 * 4);
            IVar14 = Application::sharedCanvas((ID)PTR_Application_00387ed8,puVar1);
            if (iVar16 == 0) {
              local_a0 = 0.0;
              local_a4 = 0;
              fVar22 = extraout_s1;
            }
            else {
              _objc_msgSend_stret((undefined *)&local_a4,iVar16,op_05,IVar14);
              fVar22 = extraout_s1_00;
            }
            if (param_1 == 0) {
              local_a8 = 0;
              local_ac = (SEL)0x0;
            }
            else {
              VVar21.field1_0x4 = fVar22;
              VVar21.field0_0x0 = local_a0;
              ViewController::convertTouchForLandscape_((ID)&local_ac,(SEL)param_1,VVar21);
            }
            IVar14 = _objc_msgSend((ID)PTR_TouchRecord_00387fc0,op_03);
            this = (TouchRecord *)_objc_msgSend(IVar14,op);
            TouchRecord::setPosition_(this,(ID)puVar2,local_ac,extraout_d0);
            TouchRecord::setUitouchAdress_((ID)this,puVar3,iVar16);
            iVar16 = 0;
            do {
              iVar18 = puVar20[iVar16];
              iVar15 = TouchRecord::uitouchAdress((ID)this,puVar4);
              if (iVar18 == iVar15) {
                puVar20[iVar16] = 0;
                goto LAB_0001a952;
              }
              iVar16 = iVar16 + 1;
            } while ((int)iVar16 < 5);
            iVar16 = 0;
LAB_0001a952:
            TouchRecord::setIndex_((ID)this,puVar5,iVar16);
            NSMutableSet::addObject_(IVar10,op_00,this);
            if (*(char *)(param_1 + iVar8) != '\0') {
              TouchRecord::setType_((ID)this,puVar6,2);
              TouchRecord::setTouchTime_((ID)this,puVar7,extraout_s0);
              _objc_msgSend(*(ID *)(param_1 + iVar9),op_06,this);
            }
            IVar14 = _objc_msgSend(param_4,op_04);
            IVar14 = _objc_msgSend(IVar14,op_02);
            if (IVar14 == 1) {
              puVar20[4] = 0;
            }
            *puVar20 = uVar23;
            puVar20[1] = iVar17;
            puVar20[2] = piVar24;
            puVar20[3] = uVar25;
            uVar19 = uVar19 + 1;
          } while (uVar19 < local_b0);
          local_b0 = _objc_msgSend(IVar12,op_01,&local_9c,auStack_74,0x10);
        } while (local_b0 != 0);
      }
      processTouchesEnded_event_(param_1,PTR_s_processTouchesEnded_event__003827fc,IVar10,param_4);
      bVar11 = 1;
      iVar17 = *(int *)PTR____stack_chk_guard_003208fc;
    }
  }
  else {
    bVar11 = 1;
  }
  if (iVar17 != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar11;
}



// ===== -[GameController processTouchesEnded:event:] @ 0x1aa1d =====

/* Function Stack Size: 0x10 bytes */

bool GameController::processTouchesEnded_event_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined4 uVar1;
  ID IVar2;
  ID IVar3;
  uint uVar4;
  ID IVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  undefined1 auStack_7c [64];
  int local_3c;
  
  local_3c = *(int *)PTR____stack_chk_guard_003208fc;
  if (((*(char *)(param_1 + playHint) == '\0') ||
      (*(char *)(*(int *)(param_1 + gameScene) + *(int *)PTR_pauseReplay_00320a28) != '\0')) ||
     (param_4 == 0)) {
    IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_98 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_94 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_90 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_8c = 0;
    local_9c = 0;
    iStack_88 = iStack_98;
    piStack_84 = local_94;
    uStack_80 = uStack_90;
    IVar3 = _objc_msgSend(param_3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                          auStack_7c,0x10);
    op_02 = PTR_s_touchUpX_Y_Index__00382800;
    op_01 = PTR_s_index_003827ec;
    op_00 = PTR_s_position_003827e8;
    if (IVar3 != 0) {
      iVar6 = *local_94;
      do {
        uVar4 = 0;
        do {
          if (*local_94 != iVar6) {
            _objc_enumerationMutation(param_3);
          }
          IVar5 = *(ID *)(iStack_98 + uVar4 * 4);
          if (IVar5 == 0) {
            uVar7 = 0;
            local_a0 = 0;
            local_a8 = 0;
            local_a4 = 0;
            local_ac = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_a4,IVar5,op_00);
            uVar7 = local_a4;
            _objc_msgSend_stret((undefined *)&local_ac,IVar5,op_00);
          }
          uVar1 = local_a8;
          IVar5 = _objc_msgSend(IVar5,op_01);
          _objc_msgSend(IVar2,op_02,uVar7,uVar1,IVar5);
          uVar4 = uVar4 + 1;
        } while (uVar4 < IVar3);
        IVar3 = _objc_msgSend(param_3,op,&local_9c,auStack_7c,0x10);
      } while (IVar3 != 0);
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_3c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameController touchesCancelled:withEvent:] @ 0x1abb5 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::touchesCancelled_withEvent_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar1;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *op_06;
  int iVar7;
  int iVar8;
  ID IVar9;
  bool bVar10;
  ID IVar11;
  int iVar12;
  ID IVar13;
  TouchRecord *this;
  int iVar14;
  int iVar15;
  int self;
  undefined4 *puVar16;
  uint uVar17;
  float extraout_s0;
  float extraout_s1;
  float extraout_s1_00;
  float fVar19;
  Vector VVar18;
  Vector extraout_d0;
  undefined4 uVar20;
  int *piVar21;
  undefined4 uVar22;
  uint local_b0;
  SEL local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  float local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  ID local_7c;
  undefined *local_78;
  undefined1 auStack_74 [64];
  int local_34;
  
  iVar15 = *(int *)PTR____stack_chk_guard_003208fc;
  local_34 = iVar15;
  IVar9 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar9 = ViewController::getChild_(IVar9,PTR_s_getChild__003822bc,0);
  local_78 = PTR_GameController_003888f4;
  local_7c = param_1;
  bVar10 = ViewController::touchesCancelled_withEvent_
                     ((ID)&local_7c,PTR_s_touchesCancelled_withEvent__0038222c,param_3,param_4);
  op_03 = PTR_s_allocAndAutorelease_003822a4;
  if (bVar10 == 0) {
    if (*(char *)(IVar9 + *(int *)PTR_touchable_003209cc) == '\0') {
      bVar10 = 0;
    }
    else {
      IVar9 = NSMutableSet::allocAndAutorelease
                        ((ID)PTR__OBJC_CLASS___NSMutableSet_00387fbc,
                         PTR_s_allocAndAutorelease_003822a4);
      op_02 = PTR_s_count_00382254;
      IVar11 = _objc_msgSend(param_3,PTR_s_count_00382254);
      IVar9 = NSMutableSet::initWithCapacity_(IVar9,PTR_s_initWithCapacity__003827c0,IVar11);
      uVar20 = 0;
      iVar15 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
      piVar21 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
      uVar22 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
      local_8c = 0;
      local_9c = 0;
      iStack_98 = iVar15;
      local_94 = piVar21;
      uStack_90 = uVar22;
      iStack_88 = iVar15;
      piStack_84 = piVar21;
      uStack_80 = uVar22;
      IVar11 = _objc_msgSend(param_3,PTR_s_allObjects_003827c4);
      op_01 = PTR_s_countByEnumeratingWithState_obje_0038216c;
      local_b0 = _objc_msgSend(IVar11,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                               auStack_74,0x10);
      iVar8 = levelHint;
      iVar7 = recordHint;
      op_06 = PTR_s_addTouch__003827e0;
      puVar6 = PTR_s_setTouchTime__003827dc;
      puVar5 = PTR_s_setType__003827d8;
      puVar4 = PTR_s_setIndex__003827d4;
      puVar3 = PTR_s_setUitouchAdress__003827cc;
      puVar2 = PTR_s_setPosition__003827c8;
      op_05 = PTR_s_locationInView__00382438;
      op_04 = PTR_s_allTouches_00382434;
      puVar1 = PTR_s_sharedCanvas_003821ec;
      op_00 = PTR_s_addObject__00382160;
      op = PTR_s_init_00382150;
      if (local_b0 != 0) {
        puVar16 = (undefined4 *)(param_1 + touchAddressMap);
        iVar12 = *local_94;
        do {
          uVar17 = 0;
          do {
            if (*local_94 != iVar12) {
              _objc_enumerationMutation(IVar11);
            }
            self = *(int *)(iStack_98 + uVar17 * 4);
            IVar13 = Application::sharedCanvas((ID)PTR_Application_00387ed8,puVar1);
            if (self == 0) {
              local_a0 = 0.0;
              local_a4 = 0;
              fVar19 = extraout_s1;
            }
            else {
              _objc_msgSend_stret((undefined *)&local_a4,self,op_05,IVar13);
              fVar19 = extraout_s1_00;
            }
            if (param_1 == 0) {
              local_a8 = 0;
              local_ac = (SEL)0x0;
            }
            else {
              VVar18.field1_0x4 = fVar19;
              VVar18.field0_0x0 = local_a0;
              ViewController::convertTouchForLandscape_((ID)&local_ac,(SEL)param_1,VVar18);
            }
            IVar13 = _objc_msgSend((ID)PTR_TouchRecord_00387fc0,op_03);
            this = (TouchRecord *)_objc_msgSend(IVar13,op);
            TouchRecord::setPosition_(this,(ID)puVar2,local_ac,extraout_d0);
            TouchRecord::setUitouchAdress_((ID)this,puVar3,self);
            iVar14 = 0;
            do {
              if (puVar16[iVar14] == self) {
                puVar16[iVar14] = 0;
                goto LAB_0001ae80;
              }
              iVar14 = iVar14 + 1;
            } while ((int)iVar14 < 5);
            iVar14 = 0;
LAB_0001ae80:
            TouchRecord::setIndex_((ID)this,puVar4,iVar14);
            if (*(char *)(param_1 + iVar7) != '\0') {
              TouchRecord::setType_((ID)this,puVar5,3);
              TouchRecord::setTouchTime_((ID)this,puVar6,extraout_s0);
              _objc_msgSend(*(ID *)(param_1 + iVar8),op_06,this);
            }
            NSMutableSet::addObject_(IVar9,op_00,this);
            IVar13 = _objc_msgSend(param_4,op_04);
            IVar13 = _objc_msgSend(IVar13,op_02);
            if (IVar13 == 1) {
              puVar16[4] = 0;
            }
            *puVar16 = uVar20;
            puVar16[1] = iVar15;
            puVar16[2] = piVar21;
            puVar16[3] = uVar22;
            uVar17 = uVar17 + 1;
          } while (uVar17 < local_b0);
          local_b0 = _objc_msgSend(IVar11,op_01,&local_9c,auStack_74,0x10);
        } while (local_b0 != 0);
      }
      processTouchesCanceled_event_
                (param_1,PTR_s_processTouchesCanceled_event__00382804,IVar9,param_4);
      bVar10 = 1;
      iVar15 = *(int *)PTR____stack_chk_guard_003208fc;
    }
  }
  else {
    bVar10 = 1;
  }
  if (iVar15 != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar10;
}



// ===== -[GameController processTouchesCanceled:event:] @ 0x1af45 =====

/* Function Stack Size: 0x10 bytes */

bool GameController::processTouchesCanceled_event_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined4 uVar1;
  ID IVar2;
  ID IVar3;
  uint uVar4;
  ID IVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int iStack_98;
  int *local_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  undefined1 auStack_7c [64];
  int local_3c;
  
  local_3c = *(int *)PTR____stack_chk_guard_003208fc;
  if (((*(char *)(param_1 + playHint) == '\0') ||
      (*(char *)(*(int *)(param_1 + gameScene) + *(int *)PTR_pauseReplay_00320a28) != '\0')) ||
     (param_4 == 0)) {
    IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_98 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_94 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_90 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_8c = 0;
    local_9c = 0;
    iStack_88 = iStack_98;
    piStack_84 = local_94;
    uStack_80 = uStack_90;
    IVar3 = _objc_msgSend(param_3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,
                          auStack_7c,0x10);
    op_02 = PTR_s_touchUpX_Y_Index__00382800;
    op_01 = PTR_s_index_003827ec;
    op_00 = PTR_s_position_003827e8;
    if (IVar3 != 0) {
      iVar6 = *local_94;
      do {
        uVar4 = 0;
        do {
          if (*local_94 != iVar6) {
            _objc_enumerationMutation(param_3);
          }
          IVar5 = *(ID *)(iStack_98 + uVar4 * 4);
          if (IVar5 == 0) {
            uVar7 = 0;
            local_a0 = 0;
            local_a8 = 0;
            local_a4 = 0;
            local_ac = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_a4,IVar5,op_00);
            uVar7 = local_a4;
            _objc_msgSend_stret((undefined *)&local_ac,IVar5,op_00);
          }
          uVar1 = local_a8;
          IVar5 = _objc_msgSend(IVar5,op_01);
          _objc_msgSend(IVar2,op_02,uVar7,uVar1,IVar5);
          uVar4 = uVar4 + 1;
        } while (uVar4 < IVar3);
        IVar3 = _objc_msgSend(param_3,op,&local_9c,auStack_7c,0x10);
      } while (IVar3 != 0);
    }
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_3c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return 1;
}



// ===== -[GameController clearGameSceneTouches] @ 0x1b0dd =====

/* Function Stack Size: 0x8 bytes */

void GameController::clearGameSceneTouches(ID param_1,SEL param_2)

{
  undefined *op;
  ID IVar1;
  int iVar2;
  int iVar3;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,0);
  op = PTR_s_touchUpX_Y_Index__00382800;
  iVar2 = 0;
  iVar3 = param_1 + touchAddressMap;
  do {
    *(undefined4 *)(iVar3 + iVar2 * 4) = 0;
    _objc_msgSend(IVar1,op,0,0,iVar2);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 5);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_clearFingerCuts_00382808);
  return;
}



// ===== -[GameController dealloc] @ 0x1b169 =====

/* Function Stack Size: 0x8 bytes */

void GameController::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  ID IVar1;
  ID local_24;
  undefined *local_20;
  
  if (*(ID *)(param_1 + curtainBanner) != 0) {
    _objc_msgSend(*(ID *)(param_1 + curtainBanner),PTR_s_release_00382168);
  }
  _objc_msgSend(*(ID *)(param_1 + levelHint),PTR_s_release_00382168);
  op = PTR_s_defaultCenter_00382244;
  IVar1 = NSNotificationCenter::defaultCenter
                    ((ID)PTR__OBJC_CLASS___NSNotificationCenter_00387ee0,
                     PTR_s_defaultCenter_00382244);
  op_00 = PTR_s_removeObserver_name_object__0038280c;
  NSNotificationCenter::removeObserver_name_object_
            (IVar1,PTR_s_removeObserver_name_object__0038280c,param_1,
             *(undefined4 *)PTR__UIApplicationDidBecomeActiveNotification_00320a6c,0);
  IVar1 = NSNotificationCenter::defaultCenter
                    ((ID)PTR__OBJC_CLASS___NSNotificationCenter_00387ee0,op);
  NSNotificationCenter::removeObserver_name_object_
            (IVar1,op_00,param_1,
             *(undefined4 *)PTR__UIApplicationWillResignActiveNotification_00320a70,0);
  local_20 = PTR_GameController_003888f4;
  local_24 = param_1;
  ViewController::dealloc((ID)&local_24,PTR_s_dealloc_00382188);
  return;
}



// ===== -[GameController deactivate] @ 0x1b24d =====

/* Function Stack Size: 0x8 bytes */

void GameController::deactivate(ID param_1,SEL param_2)

{
  char cVar1;
  ID IVar2;
  ID local_18;
  undefined *local_14;
  
  cVar1 = CTRPreferences::isBurstlyEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isBurstlyEnabled_003827b4);
  if (cVar1 != '\0') {
    IVar2 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    _objc_msgSend(IVar2,PTR_s_showExternalBannerOnTop__00382810,0);
  }
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,5);
  if (IVar2 != 0) {
    *(undefined4 *)(IVar2 + *(int *)PTR_delegate_003209d8) = 0;
  }
  local_14 = PTR_GameController_003888f4;
  local_18 = param_1;
  ViewController::deactivate((ID)&local_18,PTR_s_deactivate_00382234);
  return;
}



// ===== -[GameController postFlurryLevelEvent:withMask:] @ 0x1b305 =====

/* Function Stack Size: 0x10 bytes */

void GameController::postFlurryLevelEvent_withMask_(ID param_1,SEL param_2,ID param_3,int param_4)

{
  undefined *self;
  ID IVar1;
  ID IVar2;
  ID IVar3;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,0);
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  self = PTR__OBJC_CLASS___NSMutableDictionary_00387f40;
  IVar2 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                     &cf__d__d,IVar3,IVar2);
  IVar2 = NSMutableDictionary::dictionaryWithObjectsAndKeys_
                    ((ID)self,PTR_s_dictionaryWithObjectsAndKeys__00382464,IVar2,&cf_level,0);
  if ((param_4 & 1) != 0) {
    IVar3 = NSNumber::numberWithInt_
                      ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,
                       *(undefined4 *)(IVar1 + *(int *)PTR_starsCollected_00320a34));
    NSMutableDictionary::setObject_forKey_(IVar2,PTR_s_setObject_forKey__00382484,IVar3,&cf_stars);
  }
  if ((param_4 & 2) != 0) {
    IVar3 = NSNumber::numberWithBool_
                      ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithBool__003826dc,
                       (int)*(char *)(IVar1 + *(int *)PTR_superpowerUsed_00320a38));
    NSMutableDictionary::setObject_forKey_
              (IVar2,PTR_s_setObject_forKey__00382484,IVar3,&cf_superpowers_enabled);
  }
  if ((param_4 & 4) != 0) {
    IVar1 = NSNumber::numberWithBool_
                      ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithBool__003826dc,
                       (int)*(char *)(IVar1 + *(int *)PTR_blueStarCollected_00320a00));
    NSMutableDictionary::setObject_forKey_
              (IVar2,PTR_s_setObject_forKey__00382484,IVar1,&cf_blue_star);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRRootController_00387f6c,PTR_s_logEvent_withParameters__003824dc,param_3,IVar2);
  return;
}



// ===== -[GameController activateSuperpowers] @ 0x1b4fd =====

/* Function Stack Size: 0x8 bytes */

void GameController::activateSuperpowers(ID param_1,SEL param_2)

{
  undefined *puVar1;
  char cVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  cfstringStruct *local_30;
  cfstringStruct *local_2c;
  ID local_28;
  cfstringStruct *local_24;
  int local_20;
  
  iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
  local_20 = iVar5;
  if (*(char *)(param_1 + superpowerCountDecreased) == '\0') {
    *(undefined1 *)(param_1 + superpowerCountDecreased) = 1;
    cVar2 = CTRPreferences::isUnlimitedSuperpowersEnabled
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_isUnlimitedSuperpowersEnabled_00382540)
    ;
    if (cVar2 == '\0') {
      CTRPreferences::alterSuperpowersCount_
                ((ID)PTR_CTRPreferences_00387f18,PTR_s_alterSuperpowersCount__00382814,0xffffffff);
      IVar3 = _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_getIntForKey__00382554,
                            &cf_PREFS_SUPERPOWERS_TOTAL_USED);
      _objc_msgSend((ID)PTR_CTRPreferences_00387f18,PTR_s_setInt_forKey__00382610,IVar3 + 1,
                    &cf_PREFS_SUPERPOWERS_TOTAL_USED);
    }
    updateSuperpowersCountAnimated_(param_1,PTR_s_updateSuperpowersCountAnimated__0038258c,'\x01');
    IVar3 = getCandyMagnetButton(param_1,PTR_s_getCandyMagnetButton_0038275c);
    *(undefined1 *)(IVar3 + *(int *)PTR_touchable_003209cc) = 0;
    CloudSupport::updateSuperpowersCount
              ((ID)PTR_CloudSupport_00387fb4,PTR_s_updateSuperpowersCount_00382818);
  }
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar3 = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,1);
  IVar3 = _objc_msgSend(IVar3,PTR_s_getChildWithName__00382258,&cf_buttonShine);
  *(undefined1 *)(IVar3 + *(int *)PTR_visible_003209d4) = 1;
  IVar3 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar4 = _objc_msgSend(IVar3,PTR_s_getPack_003824ac);
  IVar3 = _objc_msgSend(IVar3,PTR_s_getLevel_003824b0);
  puVar1 = PTR_CTRRootController_00387f6c;
  local_30 = &cf_level;
  local_28 = NSString::stringWithFormat_
                       ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                        &cf__d__d,IVar4,IVar3);
  local_24 = &cf_sp;
  local_2c = &cf_type;
  IVar3 = NSDictionary::dictionaryWithObjects_forKeys_count_
                    ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                     PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_28,&local_30,2);
  CTRRootController::logEvent_withParameters_
            ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32df78,IVar3);
  if (iVar5 != local_20) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameController deactivateSuperpowers] @ 0x1b741 =====

/* Function Stack Size: 0x8 bytes */

void GameController::deactivateSuperpowers(ID param_1,SEL param_2)

{
  undefined *op;
  ID IVar1;
  ID self;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,1);
  op = PTR_s_getChildWithName__00382258;
  self = _objc_msgSend(IVar1,PTR_s_getChildWithName__00382258,&cf_superpowersButton);
  IVar1 = _objc_msgSend(IVar1,op,&cf_buttonShine);
  *(undefined1 *)(IVar1 + *(int *)PTR_visible_003209d4) = 0;
  IVar1 = _objc_msgSend(self,PTR_s_on_00382750);
  if (IVar1 == 1) {
    _objc_msgSend(self,PTR_s_toggle_0038274c);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_updateSuperpowersCountAnimated__0038258c,
             *(char *)(param_1 + superpowerCountDecreased) == '\0');
  return;
}



// ===== -[GameController getSuperpowerButton] @ 0x1b811 =====

/* Function Stack Size: 0x8 bytes */

ID GameController::getSuperpowerButton(ID param_1,SEL param_2)

{
  ID IVar1;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (IVar1,PTR_s_getChildWithName__00382258,&cf_superpowersButton);
  return IVar1;
}



// ===== -[GameController candyMagnetButtonActive] @ 0x1b859 =====

/* Function Stack Size: 0x8 bytes */

void GameController::candyMagnetButtonActive(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID IVar3;
  int iVar4;
  cfstringStruct *local_2c;
  cfstringStruct *local_28;
  ID local_24;
  cfstringStruct *local_20;
  int local_1c;
  
  iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  local_1c = iVar4;
  IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,1);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getChildWithName__00382258,&cf_buttonShineMagnet);
  *(undefined1 *)(IVar2 + *(int *)PTR_visible_003209d4) = 1;
  IVar2 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
  *(undefined1 *)(IVar2 + *(int *)PTR_touchable_003209cc) = 0;
  updateCandyMagnetCountAnimate_(param_1,PTR_s_updateCandyMagnetCountAnimate__00382594,1);
  IVar2 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar3 = _objc_msgSend(IVar2,PTR_s_getPack_003824ac);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getLevel_003824b0);
  puVar1 = PTR_CTRRootController_00387f6c;
  local_2c = &cf_level;
  local_24 = NSString::stringWithFormat_
                       ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                        &cf__d__d,IVar3,IVar2);
  local_20 = &cf_magnet;
  local_28 = &cf_type;
  IVar2 = NSDictionary::dictionaryWithObjects_forKeys_count_
                    ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                     PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_24,&local_2c,2);
  CTRRootController::logEvent_withParameters_
            ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32df78,IVar2);
  if (iVar4 != local_1c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameController candyMagnetButtonDeactive] @ 0x1b9fd =====

/* Function Stack Size: 0x8 bytes */

void GameController::candyMagnetButtonDeactive(ID param_1,SEL param_2)

{
  ID IVar1;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,1);
  IVar1 = _objc_msgSend(IVar1,PTR_s_getChildWithName__00382258,&cf_buttonShineMagnet);
  *(undefined1 *)(IVar1 + *(int *)PTR_visible_003209d4) = 0;
  IVar1 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
  *(undefined1 *)(IVar1 + *(int *)PTR_touchable_003209cc) = 1;
  return;
}



// ===== -[GameController getCandyMagnetButton] @ 0x1ba7d =====

/* Function Stack Size: 0x8 bytes */

ID GameController::getCandyMagnetButton(ID param_1,SEL param_2)

{
  ID IVar1;
  
  IVar1 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  IVar1 = ViewController::getChild_(IVar1,PTR_s_getChild__003822bc,1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (IVar1,PTR_s_getChildWithName__00382258,&cf_candyMagnetButton);
  return IVar1;
}



// ===== -[GameController levelReload] @ 0x1bac5 =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelReload(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  undefined **ppuVar3;
  
  IVar2 = getSuperpowerButton(param_1,PTR_s_getSuperpowerButton_00382664);
  puVar1 = PTR_touchable_003209cc;
  *(undefined1 *)(IVar2 + *(int *)PTR_touchable_003209cc) = 1;
  IVar2 = getCandyMagnetButton(param_1,PTR_s_getCandyMagnetButton_0038275c);
  *(undefined1 *)(IVar2 + *(int *)puVar1) = 1;
  *(undefined1 *)(param_1 + superpowerCountDecreased) = 0;
  if (*(char *)(param_1 + restart_active_magnet) == '\0') {
    ppuVar3 = &PTR_s_candyMagnetButtonDeactive_003826e0;
  }
  else {
    IVar2 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    IVar2 = ViewController::getChild_(IVar2,PTR_s_getChild__003822bc,0);
    _objc_msgSend(IVar2,PTR_s_activateCandyMagnet_00382784);
    ppuVar3 = &PTR_s_candyMagnetButtonActive_0038278c;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,*ppuVar3);
  return;
}



// ===== -[GameController levelRestart] @ 0x1bb7d =====

/* Function Stack Size: 0x8 bytes */

void GameController::levelRestart(ID param_1,SEL param_2)

{
  return;
}



// ===== -[GameController showBanner] @ 0x1bb81 =====

/* Function Stack Size: 0x8 bytes */

void GameController::showBanner(ID param_1,SEL param_2)

{
  char cVar1;
  
  cVar1 = CTRPreferences::isBurstlyEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isBurstlyEnabled_003827b4);
  if (cVar1 == '\0') {
    return;
  }
  cVar1 = CTRPreferences::getCurtainInPauseMenuOpened
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_getCurtainInPauseMenuOpened_0038281c);
  if (cVar1 == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (PTR_CTRRootController_00387f6c,PTR_s_showBanner_003827bc);
    return;
  }
  return;
}



// ===== -[GameController hideBanner] @ 0x1bbe5 =====

/* Function Stack Size: 0x8 bytes */

void GameController::hideBanner(ID param_1,SEL param_2)

{
  char cVar1;
  
  cVar1 = CTRPreferences::isBurstlyEnabled
                    ((ID)PTR_CTRPreferences_00387f18,PTR_s_isBurstlyEnabled_003827b4);
  if (cVar1 == '\0') {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRRootController_00387f6c,PTR_s_hideBanner_00382744);
  return;
}



// ===== -[GameController showCurtainBanner] @ 0x1bc2d =====

/* Function Stack Size: 0x8 bytes */

void GameController::showCurtainBanner(ID param_1,SEL param_2)

{
  int iVar1;
  char cVar2;
  ID IVar3;
  
  iVar1 = curtainBanner;
  if (*(int *)(param_1 + curtainBanner) != 0) {
    IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
    ViewController::addChild_withID_
              (IVar3,PTR_s_addChild_withID__00382568,*(ID *)(param_1 + iVar1),4);
    *(undefined1 *)(*(int *)(param_1 + iVar1) + *(int *)PTR_touchable_003209cc) = 1;
    IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_getLocation_00382820);
    IVar3 = _objc_msgSend(IVar3,PTR_s_isEqualToString__00382170,&cf_pause_menu);
    if ((IVar3 & 0xff) == 0) {
      return;
    }
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_showBanner_003827bc);
    cVar2 = CTRPreferences::getCurtainInPauseMenuOpened
                      ((ID)PTR_CTRPreferences_00387f18,PTR_s_getCurtainInPauseMenuOpened_0038281c);
    if (cVar2 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))
                (*(undefined4 *)(param_1 + iVar1),PTR_s_openMainPromo_00382824);
      return;
    }
  }
  return;
}



// ===== -[GameController hideCurtainBanner] @ 0x1bd01 =====

/* Function Stack Size: 0x8 bytes */

void GameController::hideCurtainBanner(ID param_1,SEL param_2)

{
  if (*(int *)(param_1 + curtainBanner) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(*(int *)(param_1 + curtainBanner) + *(int *)PTR_parent_00320950),
             PTR_s_removeChild__00382294);
  return;
}



// ===== -[GameController curtainOpened:] @ 0x1bd35 =====

/* Function Stack Size: 0xc bytes */

void GameController::curtainOpened_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  ID self;
  ID IVar1;
  uint uVar2;
  int iVar3;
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
  CTRPreferences::setCurtainInPauseMenuOpened_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_setCurtainInPauseMenuOpened__00382828,'\x01');
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_74 = 0;
  local_84 = 0;
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  self = _objc_msgSend(*(ID *)(param_1 + pauseMenuButtonsBox),PTR_s_getChilds_0038282c);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_00 = PTR_s_playTimeline__00382318;
  if (IVar1 != 0) {
    iVar3 = *local_7c;
    do {
      uVar2 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        _objc_msgSend(*(ID *)(iStack_80 + uVar2 * 4),op_00,0);
        uVar2 = uVar2 + 1;
      } while (uVar2 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  hideBanner(param_1,PTR_s_hideBanner_00382744);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameController curtainClosed:] @ 0x1be49 =====

/* Function Stack Size: 0xc bytes */

void GameController::curtainClosed_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  ID self;
  ID IVar1;
  uint uVar2;
  int iVar3;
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
  CTRPreferences::setCurtainInPauseMenuOpened_
            ((ID)PTR_CTRPreferences_00387f18,PTR_s_setCurtainInPauseMenuOpened__00382828,'\0');
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_74 = 0;
  local_84 = 0;
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  self = _objc_msgSend(*(ID *)(param_1 + pauseMenuButtonsBox),PTR_s_getChilds_0038282c);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_00 = PTR_s_playTimeline__00382318;
  if (IVar1 != 0) {
    iVar3 = *local_7c;
    do {
      uVar2 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        _objc_msgSend(*(ID *)(iStack_80 + uVar2 * 4),op_00,1);
        uVar2 = uVar2 + 1;
      } while (uVar2 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  showBanner(param_1,PTR_s_showBanner_003827bc);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[GameController getCurrentPackAndLevel] @ 0x1bf5d =====

/* Function Stack Size: 0x8 bytes */

ID GameController::getCurrentPackAndLevel(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  
  IVar1 = Application::sharedRootController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
  IVar2 = _objc_msgSend(IVar1,PTR_s_getLevel_003824b0);
  IVar1 = _objc_msgSend(IVar1,PTR_s_getPack_003824ac);
  if (IVar2 == 0xffffffff || IVar1 == 0xffffffff) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                      (PTR_CTRPreferences_00387f18,PTR_s_getLastPackAndLevel_00382830);
    return IVar1;
  }
  IVar1 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                     &cf__d__d,IVar1,IVar2);
  return IVar1;
}



// ===== -[GameController vungleViewDidDisappear:] @ 0x1c005 =====

/* Function Stack Size: 0xc bytes */

void GameController::vungleViewDidDisappear_(ID param_1,SEL param_2,ID param_3)

{
  return;
}



// ===== -[GameController productViewControllerDidFinish:] @ 0x1c009 =====

/* Function Stack Size: 0xc bytes */

void GameController::productViewControllerDidFinish_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  IVar1 = UIApplication::sharedApplication
                    ((ID)PTR__OBJC_CLASS___UIApplication_00387f90,PTR_s_sharedApplication_003825c8);
  UIApplication::setStatusBarHidden_withAnimation_
            (IVar1,PTR_s_setStatusBarHidden_withAnimation_00382618,1,1);
  IVar1 = Application::sharedUIViewController
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedUIViewController_00382834);
  _objc_msgSend(IVar1,PTR_s_dismissViewControllerAnimated_co_00382838,1,&DAT_00321624);
  if (*(int *)(param_1 + interstitial) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_closeInterstitial_00382620);
  return;
}



// ===== -[GameController showNotificationPermissionsPopup] @ 0x1c0a5 =====

/* Function Stack Size: 0x8 bytes */

void GameController::showNotificationPermissionsPopup(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID self;
  ID IVar3;
  int iVar4;
  cfstringStruct *local_1c;
  ID local_18;
  
  IVar2 = _objc_msgSend((ID)PTR_NotificationPermissionsPopup_00387f68,
                        PTR_s_allocAndAutorelease_003822a4);
  IVar2 = NotificationPermissionsPopup::init(IVar2,PTR_s_init_00382150);
  BluePopup::setDelegate_(IVar2,PTR_s_setDelegate__00382240,param_1);
  BaseElement::setName_(IVar2,PTR_s_setName__00382298,0x32df88);
  self = ViewController::activeView(param_1,PTR_s_activeView_003821d8);
  IVar3 = _objc_msgSend(self,PTR_s_childsCount_00382608);
  ViewController::addChild_withID_(self,PTR_s_addChild_withID__00382568,IVar2,IVar3 + 1);
  Popup::showPopup(IVar2,PTR_s_showPopup_00382350);
  *(undefined1 *)(IVar2 + *(int *)PTR_visible_003209d4) = 1;
  iVar4 = NotificationPermissionsPopup::timesAskedForNotificationPermission
                    ((ID)PTR_NotificationPermissionsPopup_00387f68,
                     PTR_s_timesAskedForNotificationPermiss_003824d4);
  puVar1 = PTR_CTRRootController_00387f6c;
  local_1c = &cf_times_shown;
  local_18 = NSNumber::numberWithInt_
                       ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,iVar4)
  ;
  IVar2 = NSDictionary::dictionaryWithObjects_forKeys_count_
                    ((ID)PTR__OBJC_CLASS___NSDictionary_00387f44,
                     PTR_s_dictionaryWithObjects_forKeys_co_003824d8,&local_18,&local_1c,1);
  CTRRootController::logEvent_withParameters_
            ((ID)puVar1,PTR_s_logEvent_withParameters__003824dc,0x32df98,IVar2);
  return;
}



// ===== -[GameController popupDidFinish:] @ 0x1c1f9 =====

/* Function Stack Size: 0xc bytes */

void GameController::popupDidFinish_(ID param_1,SEL param_2,ID param_3)

{
  char cVar1;
  ID IVar2;
  
  IVar2 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_name_003209b8),PTR_s_isEqualToString__00382170
                        ,&cf_notificationPermissionsPopup);
  if ((IVar2 & 0xff) == 0) {
    return;
  }
  cVar1 = showInterstitial(param_1,PTR_s_showInterstitial_003827a0);
  if (cVar1 == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_startNextLevel_003827a4);
    return;
  }
  return;
}



// ===== -[GameController freezeScene:] @ 0x1c261 =====

/* Function Stack Size: 0xc bytes */

void GameController::freezeScene_(ID param_1,SEL param_2,char param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID self;
  bool bVar4;
  
  *(bool *)(param_1 + isGamePaused) = param_3 != '\0';
  IVar3 = ViewController::getView_(param_1,PTR_s_getView__003824e0,0);
  puVar1 = PTR_s_getChild__003822bc;
  self = ViewController::getChild_(IVar3,PTR_s_getChild__003822bc,0);
  IVar3 = ViewController::getChild_(IVar3,puVar1,1);
  puVar2 = PTR_updateable_003209d0;
  puVar1 = PTR_touchable_003209cc;
  bVar4 = param_3 == '\0';
  *(bool *)(IVar3 + *(int *)PTR_touchable_003209cc) = bVar4;
  *(bool *)(IVar3 + *(int *)puVar2) = bVar4;
  *(bool *)(self + *(int *)puVar1) = bVar4;
  *(bool *)(self + *(int *)puVar2) = bVar4;
  _objc_msgSend(self,PTR_s_setMainOmnomVisible__0038283c,(uint)bVar4);
  if (param_3 == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(PTR_CTRSoundMgr_00387f70,PTR_s_unpause_0038242c);
    return;
  }
  return;
}



// ===== -[GameController alertView:didDismissWithButtonIndex:] @ 0x1c335 =====

/* Function Stack Size: 0x10 bytes */

void GameController::alertView_didDismissWithButtonIndex_
               (ID param_1,SEL param_2,ID param_3,int param_4)

{
  ID IVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  puVar2 = PTR_s_tag_00382840;
  if (param_4 == 0) {
    return;
  }
  IVar1 = _objc_msgSend(param_3,PTR_s_tag_00382840);
  if (IVar1 == 1) {
    uVar3 = 0xe;
    puVar2 = PTR_s_onButtonPressed__00382720;
  }
  else {
    IVar1 = _objc_msgSend(param_3,puVar2);
    if (IVar1 != 2) {
      return;
    }
    uVar3 = 1;
    puVar2 = PTR_s_startRecordHint__0038276c;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,puVar2,uVar3);
  return;
}



// ===== -[GameController boxCloseHandled] @ 0x1c399 =====

/* Function Stack Size: 0x8 bytes */

char GameController::boxCloseHandled(ID param_1,SEL param_2)

{
  return *(char *)(param_1 + _boxCloseHandled);
}



// ===== -[GameController setBoxCloseHandled:] @ 0x1c3ad =====

/* Function Stack Size: 0xc bytes */

void GameController::setBoxCloseHandled_(ID param_1,SEL param_2,char param_3)

{
  *(char *)(param_1 + _boxCloseHandled) = param_3;
  return;
}



