// Cut the Rope 2.6 (iOS) -[ SteamTube ] decompiled by Ghidra

// ===== -[SteamTube initWithPosition:Angle:] @ 0xcb109 =====

/* Function Stack Size: 0x14 bytes */

ID __thiscall
SteamTube::initWithPosition_Angle_
          (SteamTube *this,ID param_1,SEL param_2,Vector param_3,float param_4)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  undefined1 auVar5 [20];
  undefined1 auVar6 [20];
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *op;
  undefined *op_00;
  ID self;
  ID IVar12;
  undefined4 uVar13;
  ID IVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  float in_r3;
  int iVar17;
  int iVar18;
  int iVar19;
  double dVar20;
  undefined4 in_stack_00000000;
  undefined1 in_stack_ffffff9c [12];
  undefined4 local_38;
  undefined4 local_34;
  SteamTube *local_30;
  undefined *local_2c;
  
  local_2c = PTR_SteamTube_00388b38;
  local_30 = this;
  self = BaseElement::init((ID)&local_30,PTR_s_init_00382150);
  puVar9 = PTR_s_create_00382148;
  if (self != 0) {
    IVar12 = _objc_msgSend((ID)PTR_DelayedDispatcher_00387fe0,PTR_s_create_00382148);
    _objc_msgSend(self,PTR_s_setDelayedDispatcher__00384144,IVar12);
    iVar17 = *(int *)PTR_x_00320964;
    iVar18 = *(int *)PTR_y_00320968;
    *(SEL *)(self + iVar17) = param_2;
    puVar7 = PTR_DAT_00320938;
    *(float *)(self + iVar18) = in_r3;
    uVar16 = *(undefined4 *)puVar7;
    iVar19 = *(int *)PTR_anchor_00320948;
    *(undefined4 *)(*(int *)PTR_rotation_003209c0 + self) = in_stack_00000000;
    *(char *)(self + iVar19) = (char)uVar16;
    puVar11 = PTR_s_setSteamBack__00384148;
    _objc_msgSend(self,PTR_s_setSteamBack__00384148,0);
    op = PTR_s_setSteamFront__0038414c;
    _objc_msgSend(self,PTR_s_setSteamFront__0038414c,0);
    _objc_msgSend(self,PTR_s_setPhase__003839fc,0);
    _objc_msgSend(self,PTR_s_setSteamState__00384150,0);
    puVar7 = PTR_s_createWithResID_Quad__00382348;
    IVar12 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xb0,0);
    _objc_msgSend(self,PTR_s_setTube__00384154,IVar12);
    puVar8 = PTR_s_tube_00384158;
    IVar12 = _objc_msgSend(self,PTR_s_tube_00384158);
    *(SEL *)(IVar12 + iVar17) = param_2;
    IVar12 = _objc_msgSend(self,puVar8);
    *(float *)(IVar12 + iVar18) = in_r3;
    uVar13 = *(undefined4 *)PTR_DAT_00320980;
    uVar15 = *(undefined4 *)PTR_DAT_0032093c;
    IVar12 = _objc_msgSend(self,puVar8);
    *(byte *)(IVar12 + iVar19) = (byte)uVar15 | (byte)uVar13;
    IVar12 = _objc_msgSend(self,puVar8);
    puVar10 = PTR_s_addChild__00382194;
    BaseElement::addChild_(self,PTR_s_addChild__00382194,IVar12);
    FUN_00071ad4(&local_38,0xb0,0);
    *(undefined4 *)(*(int *)PTR_width_00320960 + self) = local_38;
    *(undefined4 *)(*(int *)PTR_height_0032094c + self) = local_34;
    IVar12 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar7,0xb0,1);
    _objc_msgSend(self,PTR_s_setValve__0038415c,IVar12);
    op_00 = PTR_s_valve_00384160;
    IVar12 = _objc_msgSend(self,PTR_s_valve_00384160);
    puVar8 = PTR_DAT_00320944;
    puVar7 = PTR_DAT_00320914;
    *(SEL *)(IVar12 + iVar17) = param_2;
    if ((*puVar8 & *puVar7) == 0) {
      dVar20 = 27.0;
      if (*puVar8 != 0 || *puVar7 != 0) {
        dVar20 = DAT_000cb580;
      }
    }
    else {
      dVar20 = DAT_000cb578;
    }
    IVar12 = _objc_msgSend(self,op_00);
    *(float *)(IVar12 + iVar18) = (float)((double)in_r3 + dVar20);
    IVar12 = _objc_msgSend(self,op_00);
    *(char *)(IVar12 + iVar19) = (char)uVar16;
    IVar12 = _objc_msgSend(self,op_00);
    BaseElement::addChild_(self,puVar10,IVar12);
    IVar12 = _objc_msgSend((ID)PTR_BaseElement_00387eec,puVar9);
    _objc_msgSend(self,puVar11,IVar12);
    IVar12 = _objc_msgSend((ID)PTR_BaseElement_00387eec,puVar9);
    _objc_msgSend(self,op,IVar12);
    IVar12 = _objc_msgSend(self,PTR_s_steamBack_00384164);
    BaseElement::addChild_(self,puVar10,IVar12);
    IVar12 = _objc_msgSend(self,PTR_s_steamFront_00384168);
    BaseElement::addChild_(self,puVar10,IVar12);
    _objc_msgSend(self,PTR_s_adjustSteam_0038416c);
    puVar9 = PTR_s_alloc_0038215c;
    IVar12 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_alloc_0038215c);
    puVar8 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
    IVar12 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar12,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
    puVar7 = PTR_s_autorelease_003822c0;
    IVar12 = _objc_msgSend(IVar12,PTR_s_autorelease_003822c0);
    puVar10 = PTR_s_addKeyFrame__00382310;
    auVar5._12_8_ = 0;
    auVar5._0_12_ = in_stack_ffffff9c;
    KVar1.field2_0x8 = SUB204(auVar5 << 0x40,0);
    KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar5 << 0x40,4);
    KVar1.field0_0x0 = 0.0;
    KVar1.field1_0x4 = 3;
    Timeline::addKeyFrame_(IVar12,PTR_s_addKeyFrame__00382310,KVar1);
    KVar2.field3_0xc._4_12_ = in_stack_ffffff9c;
    KVar2._8_8_ = 0x4334000000000000;
    KVar2.field0_0x0 = 0.55;
    KVar2.field1_0x4 = 3;
    Timeline::addKeyFrame_(IVar12,puVar10,KVar2);
    IVar14 = _objc_msgSend(self,op_00);
    puVar11 = PTR_s_addTimeline_withID__0038292c;
    BaseElement::addTimeline_withID_(IVar14,PTR_s_addTimeline_withID__0038292c,IVar12,0);
    IVar12 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar9);
    IVar12 = Timeline::initWithMaxKeyFramesOnTrack_(IVar12,puVar8,2);
    IVar12 = _objc_msgSend(IVar12,puVar7);
    auVar6._12_8_ = 0;
    auVar6._0_12_ = in_stack_ffffff9c;
    KVar3.field2_0x8 = SUB204(auVar6 << 0x40,0);
    KVar3.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar6 << 0x40,4);
    KVar3.field0_0x0 = 0.0;
    KVar3.field1_0x4 = 3;
    Timeline::addKeyFrame_(IVar12,puVar10,KVar3);
    KVar4.field3_0xc._4_12_ = in_stack_ffffff9c;
    KVar4._8_8_ = 0xc334000000000000;
    KVar4.field0_0x0 = 0.55;
    KVar4.field1_0x4 = 3;
    Timeline::addKeyFrame_(IVar12,puVar10,KVar4);
    IVar14 = _objc_msgSend(self,op_00);
    BaseElement::addTimeline_withID_(IVar14,puVar11,IVar12,1);
  }
  return self;
}



// ===== -[SteamTube setPosition:] @ 0xcb589 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall SteamTube::setPosition_(SteamTube *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  float in_r3;
  int iVar5;
  int iVar6;
  double dVar7;
  
  puVar1 = PTR_y_00320968;
  iVar6 = *(int *)PTR_x_00320964;
  *(SEL *)(this + iVar6) = param_2;
  iVar5 = *(int *)puVar1;
  *(float *)(this + iVar5) = in_r3;
  puVar1 = PTR_s_tube_00384158;
  IVar4 = tube((ID)this,PTR_s_tube_00384158);
  *(SEL *)(IVar4 + iVar6) = param_2;
  IVar4 = tube((ID)this,puVar1);
  *(float *)(IVar4 + iVar5) = in_r3;
  puVar3 = PTR_s_valve_00384160;
  IVar4 = valve((ID)this,PTR_s_valve_00384160);
  puVar2 = PTR_DAT_00320944;
  puVar1 = PTR_DAT_00320914;
  *(SEL *)(IVar4 + iVar6) = param_2;
  if ((*puVar2 & *puVar1) == 0) {
    dVar7 = 27.0;
    if (*puVar2 != 0 || *puVar1 != 0) {
      dVar7 = DAT_000cb668;
    }
  }
  else {
    dVar7 = DAT_000cb660;
  }
  IVar4 = valve((ID)this,puVar3);
  *(float *)(IVar4 + iVar5) = (float)((double)in_r3 + dVar7);
  return;
}



// ===== -[SteamTube setScale:] @ 0xcb671 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setScale_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  ID IVar2;
  undefined4 in_r2;
  int iVar3;
  int iVar4;
  
  puVar1 = PTR_scaleY_0032095c;
  iVar4 = *(int *)PTR_scaleX_00320958;
  *(undefined4 *)(param_1 + iVar4) = in_r2;
  iVar3 = *(int *)puVar1;
  *(undefined4 *)(param_1 + iVar3) = in_r2;
  puVar1 = PTR_s_tube_00384158;
  IVar2 = tube(param_1,PTR_s_tube_00384158);
  *(undefined4 *)(IVar2 + iVar4) = in_r2;
  IVar2 = tube(param_1,puVar1);
  *(undefined4 *)(IVar2 + iVar3) = in_r2;
  puVar1 = PTR_s_valve_00384160;
  IVar2 = valve(param_1,PTR_s_valve_00384160);
  *(undefined4 *)(IVar2 + iVar4) = in_r2;
  IVar2 = valve(param_1,puVar1);
  *(undefined4 *)(IVar2 + iVar3) = in_r2;
  return;
}



// ===== -[SteamTube dealloc] @ 0xcb6f5 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setTube_(param_1,PTR_s_setTube__00384154,0);
  setValve_(param_1,PTR_s_setValve__0038415c,0);
  setSteamBack_(param_1,PTR_s_setSteamBack__00384148,0);
  setSteamFront_(param_1,PTR_s_setSteamFront__0038414c,0);
  setDelayedDispatcher_(param_1,PTR_s_setDelayedDispatcher__00384144,0);
  local_10 = PTR_SteamTube_00388b38;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[SteamTube getCurrentHeight] @ 0xcb789 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::getCurrentHeight(ID param_1,SEL param_2)

{
  int iVar1;
  double *pdVar2;
  double dVar3;
  
  iVar1 = steamState(param_1,PTR_s_steamState_00382b60);
  if (iVar1 == 2) {
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar2 = (double *)&DAT_000cb8a0;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar2 = (double *)&DAT_000cb8a8;
      }
      dVar3 = *pdVar2;
    }
    else {
      dVar3 = DAT_000cb898;
    }
  }
  else if (iVar1 == 1) {
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar2 = (double *)&DAT_000cb8b8;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar2 = (double *)&DAT_000cb8c0;
      }
      dVar3 = *pdVar2;
    }
    else {
      dVar3 = DAT_000cb8b0;
    }
  }
  else {
    if (iVar1 != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/SteamTube.m",
                   0x82,"-[SteamTube getCurrentHeight]");
      return 0.0;
    }
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar2 = (double *)&DAT_000cb8d0;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar2 = (double *)&DAT_000cb8d8;
      }
      dVar3 = *pdVar2;
    }
    else {
      dVar3 = DAT_000cb8c8;
    }
  }
  return (float)(dVar3 * (double)*(float *)(*(int *)PTR_scaleY_0032095c + param_1));
}



// ===== -[SteamTube getCurrentHeightModulated] @ 0xcb8e1 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::getCurrentHeightModulated(ID param_1,SEL param_2)

{
  float fVar1;
  float extraout_r0;
  undefined4 extraout_r0_00;
  float fVar2;
  undefined8 uVar3;
  
  getCurrentHeight(param_1,PTR_s_getCurrentHeight_00384170);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar1 = 1.0;
    if (*PTR_DAT_00320914 != 0 || *PTR_DAT_00320944 != 0) {
      fVar1 = 2.0;
    }
  }
  else {
    fVar1 = 4.0;
  }
  phase(param_1,PTR_s_phase_003839f8);
  uVar3 = FloatVectorMult(CONCAT44(extraout_r0_00,extraout_r0_00),0x40c0000040c00000,2,0x20);
  fVar2 = (float)_sinf((int)uVar3);
  return extraout_r0 + fVar1 * fVar2;
}



// ===== -[SteamTube drawBack] @ 0xcb989 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::drawBack(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  IVar2 = tube(param_1,PTR_s_tube_00384158);
  puVar1 = PTR_s_draw_003821dc;
  BaseElement::draw(IVar2,PTR_s_draw_003821dc);
  IVar2 = valve(param_1,PTR_s_valve_00384160);
  BaseElement::draw(IVar2,puVar1);
  IVar2 = steamBack(param_1,PTR_s_steamBack_00384164);
  BaseElement::draw(IVar2,puVar1);
  FUN_000ba34c(param_1);
  return;
}



// ===== -[SteamTube drawFront] @ 0xcba01 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::drawFront(ID param_1,SEL param_2)

{
  ID IVar1;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  IVar1 = steamFront(param_1,PTR_s_steamFront_00384168);
  BaseElement::draw(IVar1,PTR_s_draw_003821dc);
  FUN_000ba34c(param_1);
  return;
}



// ===== -[SteamTube update:] @ 0xcba45 =====

/* Function Stack Size: 0xc bytes */

void __thiscall SteamTube::update_(SteamTube *this,ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  SteamTube *this_00;
  undefined4 extraout_r0;
  float extraout_s0;
  undefined8 uVar2;
  SteamTube *local_1c;
  undefined *local_18;
  
  puVar1 = PTR_s_update__0038240c;
  local_18 = PTR_SteamTube_00388b38;
  local_1c = this;
  BaseElement::update_((ID)&local_1c,PTR_s_update__0038240c,param_3);
  this_00 = (SteamTube *)delayedDispatcher((ID)this,PTR_s_delayedDispatcher_00384174);
  update_(this_00,(ID)puVar1,param_2,extraout_s0);
  phase((ID)this,PTR_s_phase_003839f8);
  uVar2 = FloatVectorAdd(CONCAT44(extraout_r0,extraout_r0),CONCAT44(param_2,param_2),2);
  setPhase_((ID)this,PTR_s_setPhase__003839fc,(float)uVar2);
  return;
}



// ===== -[SteamTube onTouchDownX:Y:] @ 0xcbac9 =====

/* Function Stack Size: 0x10 bytes */

bool SteamTube::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  float fVar3;
  undefined4 in_r2;
  undefined4 uVar4;
  undefined4 in_r3;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined4 uVar5;
  undefined8 unaff_d9;
  undefined4 uVar6;
  undefined8 unaff_d11;
  double dVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined4 local_48;
  undefined4 local_44;
  
  puVar2 = PTR_DAT_00320944;
  puVar1 = PTR_DAT_00320914;
  uVar6 = *(undefined4 *)(param_1 + *(int *)PTR_x_00320964);
  uVar5 = *(undefined4 *)(*(int *)PTR_y_00320968 + param_1);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    uVar4 = 0x41e00000;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      uVar4 = 0x42600000;
    }
  }
  else {
    uVar4 = 0x42e00000;
  }
  dVar7 = ((double)*(float *)(*(int *)PTR_rotation_003209c0 + param_1) * DAT_000cbc10) /
          DAT_000cbc18;
  FUN_0007b57c(&local_48,0,uVar4,SUB84(dVar7,0),(int)((ulonglong)dVar7 >> 0x20));
  uVar8 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),uVar6),
                         CONCAT44(extraout_s1,local_48),2);
  uVar9 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar5),
                         CONCAT44(extraout_s3,local_44),2);
  uVar8 = FloatVectorSub(CONCAT44(in_r2,in_r2),uVar8,2,0x20);
  uVar9 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar9,2,0x20);
  fVar3 = (float)FUN_0007b494((int)uVar8,(int)uVar9);
  if ((*puVar2 & *puVar1) == 0) {
    dVar7 = 30.0;
    if (*puVar2 != 0 || *puVar1 != 0) {
      dVar7 = DAT_000cbc28;
    }
  }
  else {
    dVar7 = DAT_000cbc20;
  }
  if ((double)fVar3 < dVar7) {
    operateTube(param_1,PTR_s_operateTube_00382b68);
  }
  return (uint)((double)fVar3 < dVar7);
}



// ===== -[SteamTube operateTube] @ 0xcbc31 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::operateTube(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  undefined4 unaff_r8;
  
  puVar1 = PTR_s_steamState_00382b60;
  iVar4 = steamState(param_1,PTR_s_steamState_00382b60);
  if (iVar4 == 2) {
    setSteamState_(param_1,PTR_s_setSteamState__00384150,0);
    CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5a);
    unaff_r8 = 1;
  }
  else {
    if (iVar4 == 1) {
      iVar4 = steamState(param_1,puVar1);
      setSteamState_(param_1,PTR_s_setSteamState__00384150,iVar4 + 1);
      iVar4 = 0x58;
    }
    else {
      if (iVar4 != 0) goto LAB_000cbd06;
      iVar4 = steamState(param_1,puVar1);
      setSteamState_(param_1,PTR_s_setSteamState__00384150,iVar4 + 1);
      iVar4 = 0x59;
    }
    CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,iVar4);
    unaff_r8 = 0;
  }
LAB_000cbd06:
  adjustSteam(param_1,PTR_s_adjustSteam_0038416c);
  puVar3 = PTR_s_valve_00384160;
  IVar5 = valve(param_1,PTR_s_valve_00384160);
  puVar2 = PTR_s_getTimeline__00382284;
  IVar5 = BaseElement::getTimeline_(IVar5,PTR_s_getTimeline__00382284,0);
  puVar1 = PTR_state_00320cbc;
  if (*(int *)(IVar5 + *(int *)PTR_state_00320cbc) != 1) {
    IVar5 = valve(param_1,puVar3);
    IVar5 = BaseElement::getTimeline_(IVar5,puVar2,1);
    if (*(int *)(IVar5 + *(int *)puVar1) != 1) {
      IVar5 = valve(param_1,puVar3);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar5,PTR_s_playTimeline__00382318,unaff_r8);
      return;
    }
  }
  return;
}



// ===== -[SteamTube isTouchInside:] @ 0xcbd99 =====

/* Function Stack Size: 0x10 bytes */

bool __thiscall SteamTube::isTouchInside_(SteamTube *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  float fVar3;
  undefined4 uVar4;
  undefined4 in_r3;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined4 uVar5;
  undefined8 unaff_d8;
  undefined4 uVar6;
  undefined8 unaff_d9;
  double dVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined4 local_38;
  undefined4 local_34;
  
  puVar2 = PTR_DAT_00320944;
  puVar1 = PTR_DAT_00320914;
  uVar5 = *(undefined4 *)(this + *(int *)PTR_y_00320968);
  uVar6 = *(undefined4 *)(this + *(int *)PTR_x_00320964);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    uVar4 = 0x41e00000;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      uVar4 = 0x42600000;
    }
  }
  else {
    uVar4 = 0x42e00000;
  }
  dVar7 = ((double)*(float *)(this + *(int *)PTR_rotation_003209c0) * DAT_000cbec0) / DAT_000cbec8;
  FUN_0007b57c(&local_38,0,uVar4,SUB84(dVar7,0),(int)((ulonglong)dVar7 >> 0x20));
  uVar8 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar6),
                         CONCAT44(extraout_s1,local_38),2);
  uVar9 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),uVar5),
                         CONCAT44(extraout_s3,local_34),2);
  uVar8 = FloatVectorSub(CONCAT44(param_2,param_2),uVar8,2,0x20);
  uVar9 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar9,2,0x20);
  fVar3 = (float)FUN_0007b494((int)uVar8,(int)uVar9);
  if ((*puVar2 & *puVar1) == 0) {
    dVar7 = 30.0;
    if (*puVar2 != 0 || *puVar1 != 0) {
      dVar7 = DAT_000cbed8;
    }
  }
  else {
    dVar7 = DAT_000cbed0;
  }
  return (uint)((double)fVar3 < dVar7);
}



// ===== -[SteamTube adjustSteam] @ 0xcbee1 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::adjustSteam(ID param_1,SEL param_2)

{
  undefined1 uVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  undefined1 auVar5 [28];
  float fVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *op;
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
  undefined *puVar19;
  undefined *puVar20;
  undefined *op_00;
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  ID IVar25;
  ID IVar26;
  ID IVar27;
  int iVar28;
  float extraout_r0;
  u_int32_t uVar29;
  int iVar30;
  SEL pcVar31;
  int iVar32;
  int iVar33;
  int iVar34;
  uint uVar35;
  int iVar36;
  int iVar37;
  uint in_fpscr;
  float in_s0;
  float extraout_s0;
  undefined8 uVar38;
  undefined8 uVar39;
  undefined8 unaff_d11;
  undefined8 uVar40;
  undefined8 uVar41;
  float fVar42;
  undefined8 unaff_d15;
  undefined4 uVar43;
  double dVar44;
  undefined8 uVar45;
  undefined8 in_stack_fffffe5c;
  undefined4 local_124;
  int iStack_120;
  int *local_11c;
  undefined4 uStack_118;
  undefined4 local_114;
  int iStack_110;
  int *piStack_10c;
  undefined4 uStack_108;
  undefined4 local_104;
  int iStack_100;
  int *local_fc;
  undefined4 uStack_f8;
  undefined4 local_f4;
  int iStack_f0;
  int *piStack_ec;
  undefined4 uStack_e8;
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [64];
  int local_64;
  
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  setPhase_(param_1,PTR_s_setPhase__003839fc,in_s0);
  puVar21 = PTR_s_steamBack_00384164;
  IVar25 = steamBack(param_1,PTR_s_steamBack_00384164);
  if (IVar25 != 0) {
    iStack_100 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_fc = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_f8 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_f4 = 0;
    local_104 = 0;
    iStack_f0 = iStack_100;
    piStack_ec = local_fc;
    uStack_e8 = uStack_f8;
    IVar25 = steamBack(param_1,puVar21);
    IVar25 = BaseElement::getChilds(IVar25,PTR_s_getChilds_0038282c);
    puVar9 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    IVar26 = _objc_msgSend(IVar25,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_104,
                           auStack_a4,0x10);
    puVar7 = PTR_s_setTimelineLoopType__00382574;
    puVar10 = PTR_s_getTimeline__00382284;
    if (IVar26 != 0) {
      iVar37 = *local_fc;
      do {
        uVar35 = 0;
        do {
          if (*local_fc != iVar37) {
            _objc_enumerationMutation(IVar25);
          }
          IVar27 = _objc_msgSend(*(ID *)(iStack_100 + uVar35 * 4),puVar10,0);
          _objc_msgSend(IVar27,puVar7,0);
          uVar35 = uVar35 + 1;
        } while (uVar35 < IVar26);
        IVar26 = _objc_msgSend(IVar25,puVar9,&local_104,auStack_a4,0x10);
      } while (IVar26 != 0);
    }
  }
  puVar9 = PTR_s_steamFront_00384168;
  IVar25 = steamFront(param_1,PTR_s_steamFront_00384168);
  if (IVar25 != 0) {
    iStack_120 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_11c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_118 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_114 = 0;
    local_124 = 0;
    iStack_110 = iStack_120;
    piStack_10c = local_11c;
    uStack_108 = uStack_118;
    IVar25 = steamFront(param_1,puVar9);
    IVar25 = BaseElement::getChilds(IVar25,PTR_s_getChilds_0038282c);
    puVar10 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    IVar26 = _objc_msgSend(IVar25,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_124,
                           auStack_e4,0x10);
    puVar8 = PTR_s_setTimelineLoopType__00382574;
    puVar7 = PTR_s_getTimeline__00382284;
    if (IVar26 != 0) {
      iVar37 = *local_11c;
      do {
        uVar35 = 0;
        do {
          if (*local_11c != iVar37) {
            _objc_enumerationMutation(IVar25);
          }
          IVar27 = _objc_msgSend(*(ID *)(iStack_120 + uVar35 * 4),puVar7,0);
          _objc_msgSend(IVar27,puVar8,0);
          uVar35 = uVar35 + 1;
        } while (uVar35 < IVar26);
        IVar26 = _objc_msgSend(IVar25,puVar10,&local_124,auStack_e4,0x10);
      } while (IVar26 != 0);
    }
  }
  puVar10 = PTR_s_steamState_00382b60;
  iVar28 = steamState(param_1,PTR_s_steamState_00382b60);
  if (iVar28 != 3) {
    IVar25 = steamBack(param_1,puVar21);
    iVar36 = *(int *)PTR_parentAnchor_00320954;
    uVar1 = (undefined1)*(undefined4 *)PTR_DAT_00320938;
    *(undefined1 *)(IVar25 + iVar36) = uVar1;
    IVar25 = steamBack(param_1,puVar21);
    iVar37 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(IVar25 + iVar37) = uVar1;
    IVar25 = steamFront(param_1,puVar9);
    *(undefined1 *)(IVar25 + iVar36) = uVar1;
    IVar25 = steamFront(param_1,puVar9);
    *(undefined1 *)(IVar25 + iVar37) = uVar1;
    iVar28 = steamState(param_1,puVar10);
    iVar34 = 7;
    if (iVar28 == 1) {
      iVar34 = 0xe;
    }
    iVar28 = steamState(param_1,puVar10);
    puVar24 = PTR_s_startPuffFloatingAndAnimation__00384178;
    puVar23 = PTR_s_delayedDispatcher_00384174;
    puVar22 = PTR_s_getCurrentHeight_00384170;
    op_00 = PTR_s_callObject_Selector_Param_afterD_00382a78;
    puVar20 = PTR_s_addAnimationDelay_Loop_First_Las_00382a14;
    puVar19 = PTR_s_addTimeline_withID__0038292c;
    puVar18 = PTR_s_doRestoreCutTransparency_0038262c;
    puVar17 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
    puVar16 = PTR_s_setTimelineLoopType__00382574;
    puVar15 = PTR_s_addKeyFrame__00382310;
    puVar14 = PTR_s_createWithResID__0038229c;
    puVar13 = PTR_s_setEnabled__0038225c;
    puVar12 = PTR_s_setDelegate__00382240;
    puVar11 = PTR_s_addChild__00382194;
    op = PTR_s_create_00382148;
    puVar8 = PTR_DAT_00320944;
    puVar7 = PTR_DAT_00320914;
    fVar6 = DAT_000cc510;
    if (iVar28 == 2) {
      iVar34 = 0x14;
    }
    uVar38 = FixedToFP(CONCAT44(iVar34,iVar34),0,0,0,0x20);
    uVar40 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),DAT_000cc510);
    iVar32 = 0;
    do {
      uVar35 = iVar32 % 3;
      if (uVar35 < 3) {
        iVar28 = (&DAT_003173a4)[uVar35];
        iVar33 = (&DAT_00317398)[uVar35];
      }
      else {
        iVar33 = 0;
        iVar28 = 0;
      }
      getCurrentHeight(param_1,puVar22);
      uVar29 = _arc4random();
      dVar44 = (double)VectorUnsignedToFloat(uVar29,(byte)(in_fpscr >> 0x16) & 3);
      iVar33 = (iVar33 + 1) - iVar28;
      uVar43 = (undefined4)((ulonglong)unaff_d15 >> 0x20);
      fVar42 = (float)((double)-extraout_r0 *
                      ((dVar44 * DAT_000cc568 + dVar44 * DAT_000cc568 + -1.0) * DAT_000cc570 + 1.0))
      ;
      unaff_d15 = CONCAT44(uVar43,fVar42);
      iVar30 = steamState(param_1,puVar10);
      if ((iVar30 == 1) && (uVar35 - 1 < 2)) {
        unaff_d15 = CONCAT44(uVar43,(float)((double)fVar42 * DAT_000cc578));
      }
      iVar30 = steamState(param_1,puVar10);
      if ((iVar30 == 2) && (uVar35 - 1 < 2)) {
        unaff_d15 = CONCAT44((int)((ulonglong)unaff_d15 >> 0x20),
                             (float)((double)(float)unaff_d15 * DAT_000cc580));
      }
      uVar39 = FixedToFP(CONCAT44(iVar33,iVar33),0,0,0,0x20);
      if ((*puVar8 & *puVar7) == 0) {
        uVar41 = 0x3f8000003f800000;
        if (*puVar8 != 0 || *puVar7 != 0) {
          uVar41 = 0x3f80000000000000;
        }
      }
      else {
        uVar41 = 0x4080000040800000;
      }
      if (uVar35 == 0) {
        uVar41 = 0;
      }
      else {
        if (uVar35 == 2) {
          iVar30 = steamState(param_1,puVar10);
          iVar30 = -iVar30;
        }
        else {
          if (uVar35 != 1) goto LAB_000cc39e;
          iVar30 = steamState(param_1,puVar10);
        }
        uVar45 = FixedToFP(CONCAT44(iVar30,iVar30),0,0,0,0x20);
        uVar41 = FloatVectorMult(uVar41,uVar45,2,0x20);
      }
LAB_000cc39e:
      IVar25 = Image::createWithResID_((ID)PTR_Animation_00388018,puVar14,0xb0);
      Image::doRestoreCutTransparency(IVar25,puVar18);
      Animation::addAnimationDelay_Loop_First_Last_
                (IVar25,puVar20,extraout_s0,(int)(fVar6 / (float)uVar39),1,iVar28);
      *(undefined1 *)(IVar25 + iVar36) = uVar1;
      *(undefined1 *)(IVar25 + iVar37) = uVar1;
      IVar26 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar17,2);
      auVar5._12_8_ = in_stack_fffffe5c;
      auVar5._0_12_ = ZEXT812(1);
      auVar5._20_8_ = 0;
      Timeline::addKeyFrame_(IVar26,puVar15,(KeyFrame)(auVar5 << 0x40));
      uVar39 = FPToFixed(uVar41,0,0,3,0x20);
      uVar41 = FPToFixed(unaff_d15,0,0,3,0x20);
      uVar39 = FixedToFP(uVar39,0,0,0,0x20);
      uVar41 = FixedToFP(uVar41,0,0,0,0x20);
      KVar2.field3_0xc.field0.field0_0x0 = (float)(int)uVar39;
      KVar2.field2_0x8 = 3;
      KVar2.field3_0xc.field0.field1_0x4 = (float)(int)uVar41;
      KVar2.field3_0xc._8_8_ = in_stack_fffffe5c;
      KVar2.field0_0x0 = 0.6;
      KVar2.field1_0x4 = 0;
      Timeline::addKeyFrame_(IVar26,puVar15,KVar2);
      KVar3.field3_0xc.field0.field1_0x4 = 1.0;
      KVar3._8_8_ = 0x3f80000000000001;
      KVar3.field3_0xc._8_8_ = in_stack_fffffe5c;
      KVar3.field0_0x0 = 0.0;
      KVar3.field1_0x4 = 2;
      Timeline::addKeyFrame_(IVar26,puVar15,KVar3);
      KVar4.field3_0xc.field0.field1_0x4 = 1.5;
      KVar4._8_8_ = 0x3fc0000000000000;
      KVar4.field3_0xc._8_8_ = in_stack_fffffe5c;
      KVar4.field0_0x0 = 0.6;
      KVar4.field1_0x4 = 2;
      Timeline::addKeyFrame_(IVar26,puVar15,KVar4);
      Timeline::setTimelineLoopType_(IVar26,puVar16,1);
      Timeline::setDelegate_(IVar26,puVar12,param_1);
      IVar27 = _objc_msgSend((ID)PTR_BaseElement_00387eec,op);
      BaseElement::addTimeline_withID_(IVar27,puVar19,IVar26,0);
      uVar39 = FixedToFP(CONCAT44(iVar32,iVar32),0,0,0,0x20);
      uVar39 = FloatVectorMult(uVar39,uVar40,2,0x20);
      IVar26 = delayedDispatcher(param_1,puVar23);
      _objc_msgSend(IVar26,op_00,param_1,puVar24,IVar27,(float)uVar39 / (float)uVar38);
      BaseElement::addChild_(IVar27,puVar11,IVar25);
      *(undefined1 *)(IVar27 + iVar36) = uVar1;
      *(undefined1 *)(IVar27 + iVar37) = uVar1;
      BaseElement::setEnabled_(IVar27,puVar13,0);
      if (uVar35 == 0) {
        pcVar31 = puVar21;
      }
      else {
        pcVar31 = puVar9;
      }
      IVar25 = steamBack(param_1,pcVar31);
      BaseElement::addChild_(IVar25,puVar11,IVar27);
      iVar32 = iVar32 + 1;
    } while (iVar32 < iVar34);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[SteamTube startPuffFloatingAndAnimation:] @ 0xcc589 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::startPuffFloatingAndAnimation_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  ID IVar2;
  
  _objc_msgSend(param_3,PTR_s_setEnabled__0038225c,1);
  puVar1 = PTR_s_playTimeline__00382318;
  _objc_msgSend(param_3,PTR_s_playTimeline__00382318,0);
  IVar2 = _objc_msgSend(param_3,PTR_s_getChilds_0038282c);
  IVar2 = _objc_msgSend(IVar2,PTR_s_lastObject_00382490);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar2,puVar1,0);
  return;
}



// ===== -[SteamTube timelineFinished:] @ 0xcc5e9 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)
              (*(int *)(param_3 + *(int *)PTR_element_00320974) + *(int *)PTR_parent_00320950),
             PTR_s_removeChild__00382294);
  return;
}



// ===== -[SteamTube minScale] @ 0xcc619 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[SteamTube maxScale] @ 0xcc625 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[SteamTube collisionRadius] @ 0xcc62d =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::collisionRadius(ID param_1,SEL param_2)

{
  float fVar1;
  
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar1 = 20.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar1 = DAT_000cc66c;
    }
  }
  else {
    fVar1 = DAT_000cc668;
  }
  return fVar1;
}



// ===== -[SteamTube bindPoint] @ 0xcc671 =====

/* Function Stack Size: 0x8 bytes */

Vector SteamTube::bindPoint(ID param_1,SEL param_2)

{
  undefined4 extraout_s1;
  Vector VVar1;
  undefined4 extraout_s3;
  undefined8 uVar2;
  undefined4 extraout_s5;
  undefined4 extraout_s7;
  double dVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  if (param_2 == (SEL)0x0) {
    local_14 = 0;
    local_18 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_18,(ID)param_2,PTR_s_position_003827e8);
  }
  dVar3 = ((double)*(float *)(param_2 + *(int *)PTR_rotation_003209c0) * DAT_000cc740) /
          DAT_000cc750;
  FUN_0007b57c(&local_20,0,
               (float)((double)*(float *)(param_2 + *(int *)PTR_height_0032094c) * DAT_000cc748 *
                      (double)*(float *)(param_2 + *(int *)PTR_scaleY_0032095c)),SUB84(dVar3,0),
               (int)((ulonglong)dVar3 >> 0x20));
  VVar1 = (Vector)FloatVectorAdd(CONCAT44(extraout_s5,local_18),CONCAT44(extraout_s1,local_20),2);
  uVar2 = FloatVectorAdd(CONCAT44(extraout_s7,local_14),CONCAT44(extraout_s3,local_1c),2);
  *(float *)param_1 = VVar1.field0_0x0;
  *(int *)(param_1 + 4) = (int)uVar2;
  return VVar1;
}



// ===== -[SteamTube setBindPoint:] @ 0xcc759 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall SteamTube::setBindPoint_(SteamTube *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined4 in_r3;
  undefined4 extraout_s1;
  Vector VVar1;
  undefined4 extraout_s3;
  double dVar2;
  undefined4 local_1c;
  undefined4 local_18;
  
  dVar2 = ((double)*(float *)(this + *(int *)PTR_rotation_003209c0) * DAT_000cc818) / DAT_000cc828;
  FUN_0007b57c(&local_1c,0,
               (float)((double)*(float *)(this + *(int *)PTR_height_0032094c) * DAT_000cc820 *
                      (double)*(float *)(this + *(int *)PTR_scaleY_0032095c)),SUB84(dVar2,0),
               (int)((ulonglong)dVar2 >> 0x20));
  VVar1 = (Vector)FloatVectorSub(CONCAT44(param_2,param_2),CONCAT44(extraout_s1,local_1c),2,0x20);
  FloatVectorSub(CONCAT44(in_r3,in_r3),CONCAT44(extraout_s3,local_18),2,0x20);
  setPosition_(this,(ID)PTR_s_setPosition__003827c8,(SEL)VVar1.field0_0x0,VVar1);
  return;
}



// ===== -[SteamTube willBind] @ 0xcc831 =====

/* Function Stack Size: 0x8 bytes */

void SteamTube::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[SteamTube isDrawnByTransporter] @ 0xcc845 =====

/* Function Stack Size: 0x8 bytes */

bool SteamTube::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[SteamTube positionOnTransporter] @ 0xcc855 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[SteamTube setPositionOnTransporter:] @ 0xcc865 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



// ===== -[SteamTube steamState] @ 0xcc875 =====

/* Function Stack Size: 0x8 bytes */

int SteamTube::steamState(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _steamState);
}



// ===== -[SteamTube setSteamState:] @ 0xcc885 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setSteamState_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _steamState) = param_3;
  return;
}



// ===== -[SteamTube delayedDispatcher] @ 0xcc895 =====

/* Function Stack Size: 0x8 bytes */

ID SteamTube::delayedDispatcher(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _delayedDispatcher);
}



// ===== -[SteamTube setDelayedDispatcher:] @ 0xcc8a5 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setDelayedDispatcher_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_delayedDispatcher);
  return;
}



// ===== -[SteamTube tube] @ 0xcc8b5 =====

/* Function Stack Size: 0x8 bytes */

ID SteamTube::tube(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _tube);
}



// ===== -[SteamTube setTube:] @ 0xcc8c5 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setTube_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_tube);
  return;
}



// ===== -[SteamTube valve] @ 0xcc8d5 =====

/* Function Stack Size: 0x8 bytes */

ID SteamTube::valve(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _valve);
}



// ===== -[SteamTube setValve:] @ 0xcc8e5 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setValve_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_valve);
  return;
}



// ===== -[SteamTube steamBack] @ 0xcc8f5 =====

/* Function Stack Size: 0x8 bytes */

ID SteamTube::steamBack(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _steamBack);
}



// ===== -[SteamTube setSteamBack:] @ 0xcc905 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setSteamBack_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_steamBack);
  return;
}



// ===== -[SteamTube steamFront] @ 0xcc915 =====

/* Function Stack Size: 0x8 bytes */

ID SteamTube::steamFront(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _steamFront);
}



// ===== -[SteamTube setSteamFront:] @ 0xcc925 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setSteamFront_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_steamFront);
  return;
}



// ===== -[SteamTube phase] @ 0xcc935 =====

/* Function Stack Size: 0x8 bytes */

float SteamTube::phase(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[SteamTube setPhase:] @ 0xcc945 =====

/* Function Stack Size: 0xc bytes */

void SteamTube::setPhase_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _phase) = in_r2;
  return;
}



