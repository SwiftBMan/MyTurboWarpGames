// Cut the Rope 2.6 (iOS) -[ Ghost ] decompiled by Ghidra

// ===== -[Ghost initWithPosition:PossibleStatesMask:GrabRadius:BouncerAngle:Bubbles:Bungees:Bouncers:] @ 0x958a1 =====

/* Function Stack Size: 0x28 bytes */

ID __thiscall
Ghost::initWithPosition_PossibleStatesMask_GrabRadius_BouncerAngle_Bubbles_Bungees_Bouncers_
          (Ghost *this,ID param_1,SEL param_2,Vector param_3,int param_4,float param_5,float param_6
          ,ID param_7,ID param_8,ID param_9)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  float fVar7;
  undefined1 auVar8 [28];
  undefined1 auVar9 [28];
  undefined1 auVar10 [16];
  undefined1 auVar11 [20];
  undefined1 auVar12 [20];
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *op;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined *op_00;
  undefined *puVar21;
  undefined *op_01;
  undefined *op_02;
  ID self;
  ID IVar22;
  undefined4 uVar23;
  ID IVar24;
  u_int32_t uVar25;
  int iVar26;
  undefined4 uVar27;
  int iVar28;
  undefined4 uVar29;
  int iVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  float *pfVar34;
  undefined4 *puVar35;
  uint in_fpscr;
  undefined4 extraout_s1;
  ulonglong uVar36;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined8 uVar37;
  double dVar38;
  undefined8 uVar39;
  undefined4 in_stack_0000000c;
  undefined4 in_stack_00000010;
  undefined4 in_stack_00000014;
  Ghost *local_48;
  undefined *local_44;
  
  puVar13 = PTR_s_init_00382150;
  local_44 = PTR_Ghost_00388a4c;
  local_48 = this;
  self = BaseElement::init((ID)&local_48,PTR_s_init_00382150);
  if (self != 0) {
    _objc_msgSend(self,PTR_s_setPossibleStatesMask__00383898,param_7 | 1);
    _objc_msgSend(self,PTR_s_setGhostState__0038389c,1);
    _objc_msgSend(self,PTR_s_setBouncerAngle__003838a0,param_9);
    _objc_msgSend(self,PTR_s_setGrabRadius__003838a4,param_8);
    _objc_msgSend(self,PTR_s_setGsBubbles__003838a8,in_stack_0000000c);
    _objc_msgSend(self,PTR_s_setGsBungees__003838ac,in_stack_00000010);
    _objc_msgSend(self,PTR_s_setGsBouncers__003838b0,in_stack_00000014);
    puVar14 = PTR_y_00320968;
    iVar28 = *(int *)PTR_x_00320964;
    *(SEL *)(self + iVar28) = param_2;
    iVar26 = *(int *)puVar14;
    *(int *)(self + iVar26) = param_4;
    op = PTR_s_allocAndAutorelease_003822a4;
    IVar22 = _objc_msgSend((ID)PTR_BaseElement_00387eec,PTR_s_allocAndAutorelease_003822a4);
    IVar22 = BaseElement::init(IVar22,puVar13);
    _objc_msgSend(self,PTR_s_setGhostImage__003838b4,IVar22);
    op_01 = PTR_s_ghostImage_003838b8;
    IVar22 = _objc_msgSend(self,PTR_s_ghostImage_003838b8);
    puVar15 = PTR_s_addChild__00382194;
    BaseElement::addChild_(self,PTR_s_addChild__00382194,IVar22);
    puVar13 = PTR_s_alloc_0038215c;
    IVar22 = _objc_msgSend((ID)PTR_GhostMorpingParticles_00388238,PTR_s_alloc_0038215c);
    IVar22 = GhostMorpingParticles::initWithTotalParticles_
                       (IVar22,PTR_s_initWithTotalParticles__003838bc,7);
    puVar14 = PTR_s_autorelease_003822c0;
    IVar22 = _objc_msgSend(IVar22,PTR_s_autorelease_003822c0);
    _objc_msgSend(self,PTR_s_setMorphingBubbles__003838c0,IVar22);
    puVar17 = PTR_s_morphingBubbles_003838c4;
    IVar22 = _objc_msgSend(self,PTR_s_morphingBubbles_003838c4);
    *(SEL *)(IVar22 + iVar28) = param_2;
    IVar22 = _objc_msgSend(self,puVar17);
    *(int *)(IVar22 + iVar26) = param_4;
    IVar22 = _objc_msgSend(self,puVar17);
    BaseElement::addChild_(self,puVar15,IVar22);
    IVar22 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar13);
    puVar17 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
    IVar22 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar22,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
    IVar22 = _objc_msgSend(IVar22,puVar14);
    puVar18 = PTR_s_addKeyFrame__00382310;
    uVar31 = *(undefined4 *)(PTR_DAT_00320990 + 8);
    uVar32 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
    auVar10 = *(undefined1 (*) [16])PTR_DAT_00320990;
    KVar1.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)PTR_DAT_00320990;
    KVar1.field2_0x8 = 1;
    KVar1.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(PTR_DAT_00320990 + 4);
    KVar1.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar31;
    KVar1.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
    KVar1.field0_0x0 = 0.0;
    KVar1.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar22,PTR_s_addKeyFrame__00382310,KVar1);
    uVar27 = *(undefined4 *)PTR_DAT_0032098c;
    uVar29 = *(undefined4 *)(PTR_DAT_0032098c + 4);
    uVar33 = *(undefined4 *)(PTR_DAT_0032098c + 8);
    uVar23 = *(undefined4 *)(PTR_DAT_0032098c + 0xc);
    auVar11._16_4_ = 0;
    auVar11._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
    KVar2.field2_0x8 = SUB204(auVar11 << 0x20,0);
    KVar2.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar11 << 0x20,4);
    KVar2.field0_0x0 = 0.36;
    KVar2.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar22,puVar18,KVar2);
    IVar24 = _objc_msgSend(self,op_01);
    puVar21 = PTR_s_addTimeline_withID__0038292c;
    BaseElement::addTimeline_withID_(IVar24,PTR_s_addTimeline_withID__0038292c,IVar22,10);
    IVar22 = _objc_msgSend(self,op_01);
    puVar19 = PTR_s_playTimeline__00382318;
    BaseElement::playTimeline_(IVar22,PTR_s_playTimeline__00382318,10);
    IVar22 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar13);
    IVar22 = Timeline::initWithMaxKeyFramesOnTrack_(IVar22,puVar17,2);
    IVar22 = _objc_msgSend(IVar22,puVar14);
    KVar3.field3_0xc.field0.field0_0x0 = (float)uVar27;
    KVar3.field2_0x8 = 1;
    KVar3.field3_0xc.field0.field1_0x4 = (float)uVar29;
    KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar33;
    KVar3.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar23;
    KVar3.field0_0x0 = 0.0;
    KVar3.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar22,puVar18,KVar3);
    auVar12._16_4_ = 0;
    auVar12._0_16_ = auVar10;
    KVar4.field2_0x8 = SUB204(auVar12 << 0x20,0);
    KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar12 << 0x20,4);
    KVar4.field0_0x0 = 0.16;
    KVar4.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar22,puVar18,KVar4);
    IVar24 = _objc_msgSend(self,op_01);
    BaseElement::addTimeline_withID_(IVar24,puVar21,IVar22,0xb);
    puVar20 = PTR_s_createWithResID_Quad__00382348;
    IVar22 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xae,0);
    _objc_msgSend(self,PTR_s_setGhostImageBody__003838c8,IVar22);
    op_02 = PTR_s_ghostImageBody_003838cc;
    IVar22 = _objc_msgSend(self,PTR_s_ghostImageBody_003838cc);
    *(SEL *)(IVar22 + iVar28) = param_2;
    IVar22 = _objc_msgSend(self,op_02);
    *(int *)(IVar22 + iVar26) = param_4;
    IVar22 = _objc_msgSend(self,op_02);
    iVar30 = *(int *)PTR_anchor_00320948;
    uVar23 = *(undefined4 *)PTR_DAT_00320938;
    *(char *)(IVar22 + iVar30) = (char)uVar23;
    IVar22 = _objc_msgSend(self,op_02);
    op_00 = PTR_s_doRestoreCutTransparency_0038262c;
    _objc_msgSend(IVar22,PTR_s_doRestoreCutTransparency_0038262c);
    IVar22 = _objc_msgSend(self,op_01);
    IVar24 = _objc_msgSend(self,op_02);
    BaseElement::addChild_(IVar22,puVar15,IVar24);
    uVar25 = _arc4random();
    IVar22 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
    IVar22 = Timeline::initWithMaxKeyFramesOnTrack_(IVar22,puVar17,2);
    pfVar34 = (float *)(iVar26 + self);
    puVar35 = (undefined4 *)(iVar28 + self);
    uVar39 = FPToFixed(CONCAT44(extraout_s1,*pfVar34),0,0,3,0x20);
    uVar37 = FPToFixed(CONCAT44(extraout_s3,*puVar35),0,0,3,0x20);
    uVar39 = FixedToFP(uVar39,0,0,0,0x20);
    uVar37 = FixedToFP(uVar37,0,0,0,0x20);
    auVar8._4_4_ = (int)uVar37;
    auVar8._0_4_ = 1;
    auVar8._8_4_ = (int)uVar39;
    auVar8._12_4_ = uVar31;
    auVar8._16_4_ = uVar32;
    auVar8._20_8_ = 0;
    Timeline::addKeyFrame_(IVar22,puVar18,(KeyFrame)(auVar8 << 0x40));
    puVar14 = PTR_DAT_00320944;
    puVar13 = PTR_DAT_00320914;
    dVar38 = (double)VectorUnsignedToFloat(uVar25,(byte)(in_fpscr >> 0x16) & 3);
    dVar38 = dVar38 * DAT_00096018;
    uVar36 = FPToFixed(CONCAT44(uVar25,*puVar35),0,0,3,0x20);
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      fVar7 = 3.0;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        fVar7 = 6.0;
      }
    }
    else {
      fVar7 = 12.0;
    }
    uVar39 = FixedToFP((uVar36 << 0x20) + (uVar36 & 0xffffffff),0,0,0,0x20);
    uVar37 = FixedToFP(CONCAT44((int)(uVar36 >> 0x20),(int)(longlong)(*pfVar34 - fVar7)),0,0,0,0x20)
    ;
    KVar5.field3_0xc.field0.field0_0x0 = (float)(int)uVar39;
    KVar5.field2_0x8 = 3;
    KVar5.field3_0xc.field0.field1_0x4 = (float)(int)uVar37;
    KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar31;
    KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
    KVar5.field1_0x4 = 0;
    KVar5.field0_0x0 = (float)dVar38;
    Timeline::addKeyFrame_(IVar22,puVar18,KVar5);
    puVar16 = PTR_s_setDelegate__00382240;
    Timeline::setDelegate_(IVar22,PTR_s_setDelegate__00382240,self);
    IVar24 = _objc_msgSend(self,op_02);
    BaseElement::addTimeline_withID_(IVar24,puVar21,IVar22,0xd);
    IVar22 = _objc_msgSend(self,op_02);
    BaseElement::playTimeline_(IVar22,puVar19,0xd);
    IVar22 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar20,0xae,1);
    _objc_msgSend(self,PTR_s_setGhostImageFace__003838d0,IVar22);
    puVar20 = PTR_s_ghostImageFace_003838d4;
    IVar22 = _objc_msgSend(self,PTR_s_ghostImageFace_003838d4);
    *(SEL *)(IVar22 + iVar28) = param_2;
    IVar22 = _objc_msgSend(self,puVar20);
    *(int *)(IVar22 + iVar26) = param_4;
    IVar22 = _objc_msgSend(self,puVar20);
    *(char *)(IVar22 + iVar30) = (char)uVar23;
    IVar22 = _objc_msgSend(self,puVar20);
    _objc_msgSend(IVar22,op_00);
    IVar22 = _objc_msgSend(self,op_01);
    IVar24 = _objc_msgSend(self,puVar20);
    BaseElement::addChild_(IVar22,puVar15,IVar24);
    IVar22 = _objc_msgSend((ID)PTR_Timeline_00387f08,op);
    IVar22 = Timeline::initWithMaxKeyFramesOnTrack_(IVar22,puVar17,2);
    uVar37 = FPToFixed(CONCAT44(extraout_s1_00,*puVar35),0,0,3,0x20);
    uVar39 = FPToFixed(CONCAT44(extraout_s3_00,*pfVar34),0,0,3,0x20);
    uVar37 = FixedToFP(uVar37,0,0,0,0x20);
    uVar39 = FixedToFP(uVar39,0,0,0,0x20);
    auVar9._4_4_ = (int)uVar37;
    auVar9._0_4_ = 1;
    auVar9._8_4_ = (int)uVar39;
    auVar9._12_4_ = uVar31;
    auVar9._16_4_ = uVar32;
    auVar9._20_8_ = 0;
    Timeline::addKeyFrame_(IVar22,puVar18,(KeyFrame)(auVar9 << 0x40));
    uVar36 = FPToFixed(CONCAT44(extraout_s1_01,*puVar35),0,0,3,0x20);
    if ((*puVar14 & *puVar13) == 0) {
      fVar7 = 2.0;
      if (*puVar14 != 0 || *puVar13 != 0) {
        fVar7 = 4.0;
      }
    }
    else {
      fVar7 = 8.0;
    }
    uVar39 = FixedToFP((uVar36 << 0x20) + (uVar36 & 0xffffffff),0,0,0,0x20);
    uVar37 = FixedToFP(CONCAT44((int)(uVar36 >> 0x20),(int)(longlong)(*pfVar34 - fVar7)),0,0,0,0x20)
    ;
    KVar6.field3_0xc.field0.field0_0x0 = (float)(int)uVar39;
    KVar6.field2_0x8 = 3;
    KVar6.field3_0xc.field0.field1_0x4 = (float)(int)uVar37;
    KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar31;
    KVar6.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar32;
    KVar6.field1_0x4 = 0;
    KVar6.field0_0x0 = (float)((double)(float)dVar38 + DAT_00096020);
    Timeline::addKeyFrame_(IVar22,puVar18,KVar6);
    Timeline::setDelegate_(IVar22,puVar16,self);
    IVar24 = _objc_msgSend(self,puVar20);
    BaseElement::addTimeline_withID_(IVar24,puVar21,IVar22,0xd);
    IVar22 = _objc_msgSend(self,puVar20);
    BaseElement::playTimeline_(IVar22,puVar19,0xd);
    _objc_msgSend(self,PTR_s_setBubble__00382b20,0);
    _objc_msgSend(self,PTR_s_setGrab__003838d8,0);
    _objc_msgSend(self,PTR_s_setBouncer__003838dc,0);
    _objc_msgSend(self,PTR_s_setCyclingEnabled__00382b24,1);
  }
  return self;
}



// ===== -[Ghost dealloc] @ 0x96029 =====

/* Function Stack Size: 0x8 bytes */

void Ghost::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setBubble_(param_1,PTR_s_setBubble__00382b20,0);
  setGrab_(param_1,PTR_s_setGrab__003838d8,0);
  setBouncer_(param_1,PTR_s_setBouncer__003838dc,0);
  setGhostImageBody_(param_1,PTR_s_setGhostImageBody__003838c8,0);
  setGhostImageFace_(param_1,PTR_s_setGhostImageFace__003838d0,0);
  setGhostImage_(param_1,PTR_s_setGhostImage__003838b4,0);
  setMorphingBubbles_(param_1,PTR_s_setMorphingBubbles__003838c0,0);
  setMorphingCloud_(param_1,PTR_s_setMorphingCloud__003838e0,0);
  local_10 = PTR_Ghost_00388a4c;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Ghost update:] @ 0x960f9 =====

/* Function Stack Size: 0xc bytes */

void Ghost::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  int iVar5;
  ID IVar6;
  float extraout_s0;
  float extraout_s0_00;
  float extraout_s0_01;
  float fVar7;
  ID local_28;
  undefined *local_24;
  
  puVar2 = PTR_s_bubble_00382b1c;
  IVar4 = bubble(param_1,PTR_s_bubble_00382b1c);
  puVar3 = PTR_s_getCurrentTimelineIndex_00382b4c;
  iVar5 = BaseElement::getCurrentTimelineIndex(IVar4,PTR_s_getCurrentTimelineIndex_00382b4c);
  if (iVar5 == 0xb) {
    IVar4 = bubble(param_1,puVar2);
    IVar4 = BaseElement::getCurrentTimeline(IVar4,PTR_s_getCurrentTimeline_003829e4);
    if (*(int *)(IVar4 + *(int *)PTR_state_00320cbc) == 0) {
      IVar4 = gsBubbles(param_1,PTR_s_gsBubbles_003838e4);
      IVar6 = bubble(param_1,puVar2);
      _objc_msgSend(IVar4,PTR_s_removeObject__00382af0,IVar6);
      setBubble_(param_1,PTR_s_setBubble__00382b20,0);
    }
  }
  puVar2 = PTR_s_bouncer_003838e8;
  IVar4 = bouncer(param_1,PTR_s_bouncer_003838e8);
  iVar5 = BaseElement::getCurrentTimelineIndex(IVar4,puVar3);
  if (iVar5 == 0xb) {
    IVar4 = bouncer(param_1,puVar2);
    IVar4 = BaseElement::getCurrentTimeline(IVar4,PTR_s_getCurrentTimeline_003829e4);
    if (*(int *)(IVar4 + *(int *)PTR_state_00320cbc) == 0) {
      IVar4 = gsBouncers(param_1,PTR_s_gsBouncers_003838ec);
      IVar6 = bouncer(param_1,puVar2);
      _objc_msgSend(IVar4,PTR_s_removeObject__00382af0,IVar6);
      setBouncer_(param_1,PTR_s_setBouncer__003838dc,0);
    }
  }
  puVar2 = PTR_s_grab_003838f0;
  IVar4 = grab(param_1,PTR_s_grab_003838f0);
  iVar5 = BaseElement::getCurrentTimelineIndex(IVar4,puVar3);
  fVar7 = extraout_s0;
  if (iVar5 == 0xb) {
    IVar4 = grab(param_1,puVar2);
    IVar4 = BaseElement::getCurrentTimeline(IVar4,PTR_s_getCurrentTimeline_003829e4);
    fVar7 = extraout_s0_00;
    if (*(int *)(IVar4 + *(int *)PTR_state_00320cbc) == 0) {
      IVar4 = grab(param_1,puVar2);
      _objc_msgSend(IVar4,PTR_s_destroyRope_00382b0c);
      IVar4 = gsBungees(param_1,PTR_s_gsBungees_003838f4);
      IVar6 = grab(param_1,puVar2);
      _objc_msgSend(IVar4,PTR_s_removeObject__00382af0,IVar6);
      setGrab_(param_1,PTR_s_setGrab__003838d8,0);
      fVar7 = extraout_s0_01;
    }
  }
  local_24 = PTR_Ghost_00388a4c;
  local_28 = param_1;
  BaseElement::update_((ID)&local_28,PTR_s_update__0038240c,fVar7);
  IVar4 = grab(param_1,puVar2);
  if (IVar4 != 0) {
    IVar4 = grab(param_1,puVar2);
    puVar1 = PTR_rope_00320ba8;
    if ((*(int *)(IVar4 + *(int *)PTR_rope_00320ba8) != 0) &&
       (IVar4 = grab(param_1,puVar2),
       *(int *)(*(int *)(IVar4 + *(int *)puVar1) + *(int *)PTR_cut_00320b14) != -1)) {
      IVar4 = grab(param_1,puVar2);
      iVar5 = BaseElement::getCurrentTimelineIndex(IVar4,puVar3);
      if (iVar5 == 10) {
        setCyclingEnabled_(param_1,PTR_s_setCyclingEnabled__00382b24,'\x01');
        resetToState_(param_1,PTR_s_resetToState__00382b28,1);
      }
    }
  }
  return;
}



// ===== -[Ghost resetToState:] @ 0x9637d =====

/* Function Stack Size: 0xc bytes */

void Ghost::resetToState_(ID param_1,SEL param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  float fVar8;
  undefined1 auVar9 [16];
  undefined1 auVar10 [20];
  undefined1 auVar11 [20];
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *op;
  undefined *puVar15;
  char cVar16;
  int iVar17;
  ID IVar18;
  undefined4 uVar19;
  ID IVar20;
  int iVar21;
  u_int32_t uVar22;
  undefined4 *puVar23;
  float extraout_r0;
  float extraout_r0_00;
  float extraout_r0_01;
  undefined4 uVar24;
  SEL pcVar25;
  undefined4 uVar26;
  int iVar27;
  ID IVar28;
  undefined4 uVar29;
  bool bVar30;
  undefined8 extraout_d0;
  double extraout_d1;
  
  iVar17 = possibleStatesMask(param_1,PTR_s_possibleStatesMask_003838f8);
  if ((iVar17 & param_3) == 0) {
    return;
  }
  setGhostState_(param_1,PTR_s_setGhostState__0038389c,param_3);
  IVar18 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  puVar14 = PTR_s_initWithMaxKeyFramesOnTrack__0038230c;
  IVar18 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar18,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
  puVar15 = PTR_s_addKeyFrame__00382310;
  auVar9 = *(undefined1 (*) [16])PTR_DAT_0032098c;
  KVar4.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)PTR_DAT_0032098c;
  KVar4.field2_0x8 = 1;
  KVar4.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(PTR_DAT_0032098c + 4);
  KVar4.field3_0xc.field4.field0_0x0.field2_0x8 = (float)*(undefined4 *)(PTR_DAT_0032098c + 8);
  KVar4.field3_0xc.field4.field0_0x0.field3_0xc = (float)*(undefined4 *)(PTR_DAT_0032098c + 0xc);
  KVar4.field0_0x0 = 0.0;
  KVar4.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar18,PTR_s_addKeyFrame__00382310,KVar4);
  uVar24 = *(undefined4 *)PTR_DAT_00320990;
  uVar26 = *(undefined4 *)(PTR_DAT_00320990 + 4);
  uVar29 = *(undefined4 *)(PTR_DAT_00320990 + 8);
  uVar19 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
  auVar10._16_4_ = 0;
  auVar10._0_16_ = *(undefined1 (*) [16])PTR_DAT_00320990;
  KVar5.field2_0x8 = SUB204(auVar10 << 0x20,0);
  KVar5.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar10 << 0x20,4);
  KVar5.field0_0x0 = 0.16;
  KVar5.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar18,puVar15,KVar5);
  *(ID *)(IVar18 + *(int *)PTR_delegate_00320cb4) = param_1;
  puVar12 = PTR_s_bubble_00382b1c;
  IVar20 = bubble(param_1,PTR_s_bubble_00382b1c);
  if (IVar20 != 0) {
    IVar20 = bubble(param_1,puVar12);
    puVar13 = PTR_s_getCurrentTimelineIndex_00382b4c;
    iVar17 = BaseElement::getCurrentTimelineIndex(IVar20,PTR_s_getCurrentTimelineIndex_00382b4c);
    IVar20 = bubble(param_1,puVar12);
    if (iVar17 == 10) {
      BaseElement::addTimeline_withID_(IVar20,PTR_s_addTimeline_withID__0038292c,IVar18,0xb);
      IVar20 = bubble(param_1,puVar12);
      BaseElement::playTimeline_(IVar20,PTR_s_playTimeline__00382318,0xb);
      IVar20 = bubble(param_1,puVar12);
      *(undefined1 *)(IVar20 + *(int *)PTR_popped_00320b04) = 1;
    }
    else {
      iVar17 = BaseElement::getCurrentTimelineIndex(IVar20,puVar13);
      if (iVar17 == 0xb) {
        IVar20 = gsBubbles(param_1,PTR_s_gsBubbles_003838e4);
        IVar28 = bubble(param_1,puVar12);
        _objc_msgSend(IVar20,PTR_s_removeObject__00382af0,IVar28);
        setBubble_(param_1,PTR_s_setBubble__00382b20,0);
      }
    }
  }
  puVar12 = PTR_s_grab_003838f0;
  IVar20 = grab(param_1,PTR_s_grab_003838f0);
  if (IVar20 != 0) {
    IVar20 = grab(param_1,puVar12);
    puVar13 = PTR_cut_00320b14;
    iVar21 = *(int *)(IVar20 + *(int *)PTR_rope_00320ba8);
    if (iVar21 != 0) {
      *(undefined4 *)(iVar21 + *(int *)PTR_cutTime_00320b18) = 0x3eb851ec;
      iVar27 = *(int *)(iVar21 + *(int *)puVar13);
      bVar30 = iVar27 == -1;
      if (bVar30) {
        iVar27 = 0;
      }
      if (bVar30) {
        *(int *)(iVar21 + *(int *)puVar13) = iVar27;
      }
    }
    IVar20 = grab(param_1,puVar12);
    puVar13 = PTR_s_getCurrentTimelineIndex_00382b4c;
    iVar17 = BaseElement::getCurrentTimelineIndex(IVar20,PTR_s_getCurrentTimelineIndex_00382b4c);
    IVar20 = grab(param_1,puVar12);
    if (iVar17 == 10) {
      BaseElement::addTimeline_withID_(IVar20,PTR_s_addTimeline_withID__0038292c,IVar18,0xb);
      IVar20 = grab(param_1,puVar12);
      IVar28 = 0xb;
      pcVar25 = PTR_s_playTimeline__00382318;
    }
    else {
      iVar17 = BaseElement::getCurrentTimelineIndex(IVar20,puVar13);
      if (iVar17 != 0xb) goto LAB_00096672;
      IVar20 = grab(param_1,puVar12);
      _objc_msgSend(IVar20,PTR_s_destroyRope_00382b0c);
      IVar20 = gsBungees(param_1,PTR_s_gsBungees_003838f4);
      IVar28 = grab(param_1,puVar12);
      _objc_msgSend(IVar20,PTR_s_removeObject__00382af0,IVar28);
      IVar28 = 0;
      IVar20 = param_1;
      pcVar25 = PTR_s_setGrab__003838d8;
    }
    setGrab_(IVar20,pcVar25,IVar28);
  }
LAB_00096672:
  puVar13 = PTR_s_bouncer_003838e8;
  IVar20 = bouncer(param_1,PTR_s_bouncer_003838e8);
  if (IVar20 != 0) {
    IVar20 = bouncer(param_1,puVar13);
    cVar16 = BaseElement::hasTimeline_(IVar20,PTR_s_hasTimeline__00382b18,0xb);
    if (cVar16 == '\0') {
      IVar20 = bouncer(param_1,puVar13);
      BaseElement::addTimeline_withID_(IVar20,PTR_s_addTimeline_withID__0038292c,IVar18,0xb);
      IVar18 = bouncer(param_1,puVar13);
      iVar17 = 0xb;
      pcVar25 = PTR_s_playTimeline__00382318;
    }
    else {
      IVar18 = gsBouncers(param_1,PTR_s_gsBouncers_003838ec);
      IVar20 = bouncer(param_1,puVar13);
      _objc_msgSend(IVar18,PTR_s_removeObject__00382af0,IVar20);
      iVar17 = 0;
      IVar18 = param_1;
      pcVar25 = PTR_s_setBouncer__003838dc;
    }
    BaseElement::playTimeline_(IVar18,pcVar25,iVar17);
  }
  pcVar25 = PTR_s_ghostImage_003838b8;
  IVar18 = ghostImage(param_1,PTR_s_ghostImage_003838b8);
  iVar17 = BaseElement::getCurrentTimelineIndex(IVar18,PTR_s_getCurrentTimelineIndex_00382b4c);
  if (iVar17 == 10) {
    IVar18 = ghostImage(param_1,pcVar25);
    BaseElement::playTimeline_(IVar18,PTR_s_playTimeline__00382318,0xb);
  }
  op = PTR_s_alloc_0038215c;
  IVar18 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_alloc_0038215c);
  IVar18 = Timeline::initWithMaxKeyFramesOnTrack_(IVar18,puVar14,2);
  puVar14 = PTR_s_autorelease_003822c0;
  IVar18 = _objc_msgSend(IVar18,PTR_s_autorelease_003822c0);
  KVar6.field3_0xc.field0.field0_0x0 = (float)uVar24;
  KVar6.field2_0x8 = 1;
  KVar6.field3_0xc.field0.field1_0x4 = (float)uVar26;
  KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar29;
  KVar6.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar19;
  KVar6.field0_0x0 = 0.0;
  KVar6.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar18,puVar15,KVar6);
  auVar11._16_4_ = 0;
  auVar11._0_16_ = auVar9;
  KVar7.field2_0x8 = SUB204(auVar11 << 0x20,0);
  KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar11 << 0x20,4);
  KVar7.field0_0x0 = 0.36;
  KVar7.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar18,puVar15,KVar7);
  iVar17 = ghostState(param_1,PTR_s_ghostState_003838fc);
  puVar15 = PTR_GhostBubble_0038823c;
  switch(iVar17) {
  case 1:
    goto LAB_00096b2c;
  case 2:
    uVar22 = _arc4random();
    puVar14 = PTR_s_createWithResID_Quad__00382348;
    IVar20 = Image::createWithResID_Quad_
                       ((ID)puVar15,PTR_s_createWithResID_Quad__00382348,0xd3,uVar22 % 3 + 1);
    puVar15 = PTR_s_doRestoreCutTransparency_0038262c;
    Image::doRestoreCutTransparency(IVar20,PTR_s_doRestoreCutTransparency_0038262c);
    if (*PTR_DAT_00320944 == '\0') {
      puVar23 = (undefined4 *)(*(int *)PTR_bb_00320b60 + IVar20);
      if (*PTR_DAT_00320914 == '\0') {
        uVar19 = 0;
        uVar24 = 0x42640000;
        *puVar23 = 0;
      }
      else {
        uVar19 = 0x41f00000;
        uVar24 = 0x42c80000;
        *puVar23 = 0x41f00000;
      }
      puVar23[1] = uVar19;
      puVar23[2] = uVar24;
      puVar23[3] = uVar24;
    }
    else {
      uVar19 = 0x41f00000;
      if (*PTR_DAT_00320914 != '\0') {
        uVar19 = DAT_00096b44;
      }
      puVar23 = &DAT_00096d78;
      if (*PTR_DAT_00320914 != '\0') {
        puVar23 = &DAT_00096d7c;
      }
      uVar24 = *puVar23;
      puVar23 = (undefined4 *)(IVar20 + *(int *)PTR_bb_00320b60);
      *puVar23 = uVar19;
      puVar23[1] = uVar19;
      puVar23[2] = uVar24;
      puVar23[3] = uVar24;
    }
    puVar13 = PTR_y_00320968;
    puVar12 = PTR_anchor_00320948;
    uVar3 = *PTR_DAT_00320938;
    *(undefined4 *)(*(int *)PTR_x_00320964 + IVar20) =
         *(undefined4 *)(param_1 + *(int *)PTR_x_00320964);
    iVar27 = *(int *)puVar12;
    *(undefined4 *)(*(int *)puVar13 + IVar20) = *(undefined4 *)(param_1 + *(int *)puVar13);
    puVar12 = PTR_popped_00320b04;
    *(undefined1 *)(IVar20 + iVar27) = uVar3;
    *(undefined1 *)(IVar20 + *(int *)puVar12) = 0;
    IVar28 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar14,0xd3,0);
    Image::doRestoreCutTransparency(IVar28,puVar15);
    *(undefined1 *)(IVar28 + iVar27) = uVar3;
    iVar21 = *(int *)PTR_parentAnchor_00320954;
    *(undefined1 *)(IVar28 + iVar21) = uVar3;
    BaseElement::addChild_(IVar20,PTR_s_addChild__00382194,IVar28);
    IVar28 = Image::createWithResID_
                       ((ID)PTR_CandyInGhostBubbleAnimation_00388240,PTR_s_createWithResID__0038229c
                        ,0xd1);
    IVar28 = _objc_msgSend(IVar28,PTR_s_retain_00382158);
    puVar14 = PTR_animation_00320afc;
    *(ID *)(IVar20 + *(int *)PTR_animation_00320afc) = IVar28;
    *(undefined1 *)(*(int *)(IVar20 + *(int *)puVar14) + iVar27) = uVar3;
    *(undefined1 *)(*(int *)(IVar20 + *(int *)puVar14) + iVar21) = uVar3;
    _objc_msgSend(*(ID *)(IVar20 + *(int *)puVar14),PTR_s_addAnimationDelay_Loop_First_Las_00382a14,
                  0x3d4ccccd,1,0,0xc);
    puVar15 = PTR_s_playTimeline__00382318;
    _objc_msgSend(*(ID *)(IVar20 + *(int *)puVar14),PTR_s_playTimeline__00382318,0);
    puVar12 = PTR_s_addSupportingCloudsTimelines_00383900;
    _objc_msgSend(*(ID *)(IVar20 + *(int *)puVar14),PTR_s_addSupportingCloudsTimelines_00383900);
    setBubble_(param_1,PTR_s_setBubble__00382b20,IVar20);
    IVar28 = gsBubbles(param_1,PTR_s_gsBubbles_003838e4);
    _objc_msgSend(IVar28,PTR_s_addObject__00382160,IVar20);
    puVar14 = PTR_s_addTimeline_withID__0038292c;
    *(undefined1 *)(IVar20 + *(int *)PTR_passColorToChilds_00320a84) = 1;
    BaseElement::addTimeline_withID_(IVar20,puVar14,IVar18,10);
    BaseElement::playTimeline_(IVar20,puVar15,10);
    GhostBubble::addSupportingCloudsTimelines(IVar20,puVar12);
    goto LAB_00096d2c;
  default:
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Ghost.m",0x129,
                 "-[Ghost resetToState:]");
    goto LAB_00096d2c;
  case 4:
    IVar20 = _objc_msgSend((ID)PTR_GhostGrab_00388244,op);
    IVar20 = GhostGrab::initWithPositionX_PositionY_
                       (IVar20,PTR_s_initWithPositionX_PositionY__00383904,(float)extraout_d0,
                        (float)((ulonglong)extraout_d0 >> 0x20));
    IVar20 = _objc_msgSend(IVar20,puVar14);
    setGrab_(param_1,PTR_s_setGrab__003838d8,IVar20);
    IVar20 = grab(param_1,puVar12);
    *(undefined1 *)(IVar20 + *(int *)PTR_wheel_00320bbc) = 0;
    IVar20 = grab(param_1,puVar12);
    *(undefined4 *)(IVar20 + *(int *)PTR_spider_00320bb0) = 0;
    IVar20 = grab(param_1,puVar12);
    bVar1 = *PTR_DAT_00320944;
    bVar2 = *PTR_DAT_00320914;
    if ((bVar1 & bVar2) == 0) {
      grabRadius(param_1,PTR_s_grabRadius_00383908);
      fVar8 = extraout_r0_01;
      if (bVar1 != 0 || bVar2 != 0) {
        fVar8 = extraout_r0_01 + extraout_r0_01;
      }
    }
    else {
      grabRadius(param_1,PTR_s_grabRadius_00383908);
      fVar8 = extraout_r0 * 4.0;
    }
    _objc_msgSend(IVar20,PTR_s_setRadius__00382a64,fVar8);
    IVar20 = gsBungees(param_1,PTR_s_gsBungees_003838f4);
    pcVar25 = puVar12;
    break;
  case 8:
    IVar20 = _objc_msgSend((ID)PTR_GhostBouncer_00388248,op);
    iVar17 = *(int *)(param_1 + *(int *)PTR_x_00320964);
    bouncerAngle(param_1,PTR_s_bouncerAngle_0038390c);
    IVar20 = GhostBouncer::initWithPosX_Y_Width_AndAngle_
                       (IVar20,PTR_s_initWithPosX_Y_Width_AndAngle__00382a4c,extraout_r0_00,
                        extraout_r0_00,iVar17,extraout_d1);
    IVar20 = _objc_msgSend(IVar20,puVar14);
    setBouncer_(param_1,PTR_s_setBouncer__003838dc,IVar20);
    IVar20 = gsBouncers(param_1,PTR_s_gsBouncers_003838ec);
    pcVar25 = puVar13;
  }
  IVar28 = grab(param_1,pcVar25);
  _objc_msgSend(IVar20,PTR_s_addObject__00382160,IVar28);
  IVar20 = grab(param_1,pcVar25);
  BaseElement::addTimeline_withID_(IVar20,PTR_s_addTimeline_withID__0038292c,IVar18,10);
LAB_00096b2c:
  IVar18 = ghostImage(param_1,pcVar25);
  BaseElement::playTimeline_(IVar18,PTR_s_playTimeline__00382318,10);
LAB_00096d2c:
  IVar18 = morphingBubbles(param_1,PTR_s_morphingBubbles_003838c4);
  _objc_msgSend(IVar18,PTR_s_startSystem__00382a30,7);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x57);
  return;
}



// ===== -[Ghost duplicateGrabAndHideOldGrab] @ 0x96d81 =====

/* Function Stack Size: 0x8 bytes */

void Ghost::duplicateGrabAndHideOldGrab(ID param_1,SEL param_2)

{
  byte bVar1;
  byte bVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  float fVar5;
  undefined1 auVar6 [20];
  undefined *puVar7;
  undefined *op;
  undefined *puVar8;
  ID IVar9;
  float extraout_r0;
  float extraout_r0_00;
  ID IVar10;
  int iVar11;
  undefined4 uVar12;
  
  puVar8 = PTR_s_grab_003838f0;
  IVar9 = grab(param_1,PTR_s_grab_003838f0);
  BaseElement::setEnabled_(IVar9,PTR_s_setEnabled__0038225c,0);
  puVar7 = PTR_s_alloc_0038215c;
  IVar9 = _objc_msgSend((ID)PTR_GhostGrab_00388244,PTR_s_alloc_0038215c);
  IVar9 = Grab::init(IVar9,PTR_s_init_00382150);
  op = PTR_s_autorelease_003822c0;
  IVar9 = _objc_msgSend(IVar9,PTR_s_autorelease_003822c0);
  setGrab_(param_1,PTR_s_setGrab__003838d8,IVar9);
  iVar11 = *(int *)PTR_x_00320964;
  uVar12 = *(undefined4 *)(param_1 + iVar11);
  IVar9 = grab(param_1,puVar8);
  *(undefined4 *)(IVar9 + iVar11) = uVar12;
  iVar11 = *(int *)PTR_y_00320968;
  uVar12 = *(undefined4 *)(param_1 + iVar11);
  IVar9 = grab(param_1,puVar8);
  *(undefined4 *)(IVar9 + iVar11) = uVar12;
  IVar9 = grab(param_1,puVar8);
  *(undefined1 *)(IVar9 + *(int *)PTR_wheel_00320bbc) = 0;
  IVar9 = grab(param_1,puVar8);
  *(undefined4 *)(IVar9 + *(int *)PTR_spider_00320bb0) = 0;
  IVar9 = grab(param_1,puVar8);
  bVar1 = *PTR_DAT_00320944;
  bVar2 = *PTR_DAT_00320914;
  if ((bVar1 & bVar2) == 0) {
    grabRadius(param_1,PTR_s_grabRadius_00383908);
    fVar5 = extraout_r0_00;
    if (bVar1 != 0 || bVar2 != 0) {
      fVar5 = extraout_r0_00 + extraout_r0_00;
    }
  }
  else {
    grabRadius(param_1,PTR_s_grabRadius_00383908);
    fVar5 = extraout_r0 * 4.0;
  }
  _objc_msgSend(IVar9,PTR_s_setRadius__00382a64,fVar5);
  IVar9 = gsBungees(param_1,PTR_s_gsBungees_003838f4);
  IVar10 = grab(param_1,puVar8);
  _objc_msgSend(IVar9,PTR_s_addObject__00382160,IVar10);
  IVar9 = _objc_msgSend((ID)PTR_Timeline_00387f08,puVar7);
  IVar9 = Timeline::initWithMaxKeyFramesOnTrack_
                    (IVar9,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
  IVar9 = _objc_msgSend(IVar9,op);
  puVar7 = PTR_s_addKeyFrame__00382310;
  KVar3.field3_0xc.field0.field0_0x0 = (float)*(undefined4 *)PTR_DAT_00320990;
  KVar3.field2_0x8 = 1;
  KVar3.field3_0xc.field0.field1_0x4 = (float)*(undefined4 *)(PTR_DAT_00320990 + 4);
  KVar3.field3_0xc.field4.field0_0x0.field2_0x8 = (float)*(undefined4 *)(PTR_DAT_00320990 + 8);
  KVar3.field3_0xc.field4.field0_0x0.field3_0xc = (float)*(undefined4 *)(PTR_DAT_00320990 + 0xc);
  KVar3.field0_0x0 = 0.0;
  KVar3.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar9,PTR_s_addKeyFrame__00382310,KVar3);
  auVar6._16_4_ = 0;
  auVar6._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
  KVar4.field2_0x8 = SUB204(auVar6 << 0x20,0);
  KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar6 << 0x20,4);
  KVar4.field0_0x0 = 0.36;
  KVar4.field1_0x4 = 4;
  Timeline::addKeyFrame_(IVar9,puVar7,KVar4);
  IVar10 = grab(param_1,puVar8);
  BaseElement::addTimeline_withID_(IVar10,PTR_s_addTimeline_withID__0038292c,IVar9,10);
  IVar9 = grab(param_1,puVar8);
  BaseElement::playTimeline_(IVar9,PTR_s_playTimeline__00382318,10);
  IVar9 = morphingBubbles(param_1,PTR_s_morphingBubbles_003838c4);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar9,PTR_s_startSystem__00382a30,7);
  return;
}



// ===== -[Ghost resetToNextState] @ 0x9703d =====

/* Function Stack Size: 0x8 bytes */

void Ghost::resetToNextState(ID param_1,SEL param_2)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = ghostState(param_1,PTR_s_ghostState_003838fc);
  puVar2 = PTR_s_possibleStatesMask_003838f8;
  do {
    iVar1 = uVar3 * -2;
    uVar3 = uVar3 << 1;
    if (iVar1 == -0x10) {
      uVar3 = 2;
    }
    iVar4 = possibleStatesMask(param_1,puVar2);
  } while ((uVar3 & iVar4) == 0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_resetToState__00382b28,uVar3);
  return;
}



// ===== -[Ghost onTouchDownX:Y:] @ 0x970a1 =====

/* Function Stack Size: 0x10 bytes */

bool Ghost::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  char cVar1;
  float fVar2;
  double *pdVar3;
  undefined4 in_r2;
  undefined4 in_r3;
  undefined8 uVar4;
  undefined8 in_d1;
  undefined8 uVar5;
  double dVar6;
  
  uVar5 = FloatVectorSub(CONCAT44(in_r3,in_r3),
                         CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                  *(undefined4 *)(*(int *)PTR_y_00320968 + param_1)),2,0x20);
  uVar4 = FloatVectorSub(CONCAT44(in_r2,in_r2),
                         CONCAT44(param_4,*(undefined4 *)(*(int *)PTR_x_00320964 + param_1)),2,0x20)
  ;
  fVar2 = (float)FUN_0007b494((int)uVar4,(int)uVar5);
  cVar1 = cyclingEnabled(param_1,PTR_s_cyclingEnabled_00383910);
  if (cVar1 != '\0') {
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar3 = (double *)&DAT_00097170;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar3 = (double *)&DAT_00097178;
      }
      dVar6 = *pdVar3;
    }
    else {
      dVar6 = DAT_00097168;
    }
    if ((double)fVar2 < dVar6) {
      resetToNextState(param_1,PTR_s_resetToNextState_00383914);
      return 1;
    }
  }
  return 0;
}



// ===== -[Ghost timelineFinished:] @ 0x97181 =====

/* Function Stack Size: 0xc bytes */

void Ghost::timelineFinished_(ID param_1,SEL param_2,ID param_3)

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
  float fVar11;
  float fVar12;
  undefined1 auVar13 [28];
  undefined1 auVar14 [28];
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  ID IVar20;
  float *pfVar21;
  ID IVar22;
  undefined4 *puVar23;
  undefined4 extraout_s1;
  ulonglong uVar24;
  undefined8 uVar25;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  undefined4 extraout_s1_07;
  undefined4 extraout_s1_08;
  undefined8 uVar26;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined8 in_stack_ffffffbc;
  
  puVar19 = PTR_s_ghostImageFace_003838d4;
  puVar16 = PTR_element_00320974;
  IVar22 = *(ID *)(param_3 + *(int *)PTR_element_00320974);
  IVar20 = ghostImageFace(param_1,PTR_s_ghostImageFace_003838d4);
  if (IVar22 == IVar20) {
    IVar20 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
    IVar20 = Timeline::initWithMaxKeyFramesOnTrack_
                       (IVar20,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
    fVar12 = 8.0;
    fVar11 = 8.0;
    puVar23 = (undefined4 *)(param_1 + *(int *)PTR_x_00320964);
    *(undefined4 *)(IVar20 + *(int *)PTR_timelineLoopType_00320a58) = 1;
    puVar18 = PTR_s_addKeyFrame__00382310;
    puVar17 = PTR_DAT_00320944;
    puVar15 = PTR_DAT_00320914;
    uVar24 = FPToFixed(CONCAT44(extraout_s1,*puVar23),0,0,3,0x20);
    pfVar21 = (float *)(param_1 + *(int *)PTR_y_00320968);
    if (((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) &&
       (fVar11 = 2.0, *PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0)) {
      fVar11 = 4.0;
    }
    uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
    uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 - fVar11)),0,0,0,0x20
                      );
    auVar13._4_4_ = (int)uVar26;
    auVar13._0_4_ = 1;
    auVar13._8_4_ = (int)uVar25;
    auVar13._12_8_ = in_stack_ffffffbc;
    auVar13._20_8_ = 0;
    Timeline::addKeyFrame_(IVar20,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar13 << 0x40));
    uVar25 = FPToFixed(CONCAT44(extraout_s1_00,*pfVar21),0,0,3,0x20);
    uVar26 = FPToFixed(CONCAT44(extraout_s3,*puVar23),0,0,3,0x20);
    uVar25 = FixedToFP(uVar25,0,0,0,0x20);
    uVar26 = FixedToFP(uVar26,0,0,0,0x20);
    KVar3.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
    KVar3.field2_0x8 = 2;
    KVar3.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
    KVar3.field3_0xc._8_8_ = in_stack_ffffffbc;
    KVar3.field0_0x0 = 0.38;
    KVar3.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar20,puVar18,KVar3);
    fVar11 = 8.0;
    bVar1 = *puVar15;
    bVar2 = *puVar17;
    uVar24 = FPToFixed(CONCAT44(extraout_s1_01,*puVar23),0,0,3,0x20);
    if (((bVar2 & bVar1) == 0) && (fVar11 = 2.0, bVar2 != 0 || bVar1 != 0)) {
      fVar11 = 4.0;
    }
    uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
    uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 + fVar11)),0,0,0,0x20
                      );
    KVar4.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
    KVar4.field2_0x8 = 3;
    KVar4.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
    KVar4.field3_0xc._8_8_ = in_stack_ffffffbc;
    KVar4.field0_0x0 = 0.38;
    KVar4.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar20,puVar18,KVar4);
    uVar25 = FPToFixed(CONCAT44(extraout_s1_02,*pfVar21),0,0,3,0x20);
    uVar26 = FPToFixed(CONCAT44(extraout_s3_00,*puVar23),0,0,3,0x20);
    uVar25 = FixedToFP(uVar25,0,0,0,0x20);
    uVar26 = FixedToFP(uVar26,0,0,0,0x20);
    KVar5.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
    KVar5.field2_0x8 = 2;
    KVar5.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
    KVar5.field3_0xc._8_8_ = in_stack_ffffffbc;
    KVar5.field0_0x0 = 0.38;
    KVar5.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar20,puVar18,KVar5);
    uVar24 = FPToFixed(CONCAT44(extraout_s1_03,*puVar23),0,0,3,0x20);
    bVar1 = *puVar17;
    bVar2 = *puVar15;
    if (((bVar1 & bVar2) == 0) && (fVar12 = 2.0, bVar1 != 0 || bVar2 != 0)) {
      fVar12 = 4.0;
    }
    uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
    uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 - fVar12)),0,0,0,0x20
                      );
    KVar6.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
    KVar6.field2_0x8 = 3;
    KVar6.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
    KVar6.field3_0xc._8_8_ = in_stack_ffffffbc;
    KVar6.field0_0x0 = 0.38;
    KVar6.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar20,puVar18,KVar6);
    IVar22 = ghostImageFace(param_1,puVar19);
    BaseElement::addTimeline_withID_(IVar22,PTR_s_addTimeline_withID__0038292c,IVar20,0xc);
    IVar20 = ghostImageFace(param_1,puVar19);
    BaseElement::playTimeline_(IVar20,PTR_s_playTimeline__00382318,0xc);
  }
  puVar19 = PTR_s_ghostImageBody_003838cc;
  IVar22 = *(ID *)(param_3 + *(int *)puVar16);
  IVar20 = ghostImageBody(param_1,PTR_s_ghostImageBody_003838cc);
  if (IVar22 != IVar20) {
    return;
  }
  IVar20 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar20 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar20,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,5);
  puVar17 = PTR_s_addKeyFrame__00382310;
  puVar15 = PTR_DAT_00320944;
  puVar16 = PTR_DAT_00320914;
  fVar12 = 12.0;
  fVar11 = 12.0;
  puVar23 = (undefined4 *)(param_1 + *(int *)PTR_x_00320964);
  pfVar21 = (float *)(param_1 + *(int *)PTR_y_00320968);
  uVar24 = FPToFixed(CONCAT44(extraout_s1_04,*puVar23),0,0,3,0x20);
  if (((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) &&
     (fVar11 = 3.0, *PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0)) {
    fVar11 = 6.0;
  }
  uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
  uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 - fVar11)),0,0,0,0x20);
  auVar14._4_4_ = (int)uVar26;
  auVar14._0_4_ = 1;
  auVar14._8_4_ = (int)uVar25;
  auVar14._12_8_ = in_stack_ffffffbc;
  auVar14._20_8_ = 0;
  Timeline::addKeyFrame_(IVar20,PTR_s_addKeyFrame__00382310,(KeyFrame)(auVar14 << 0x40));
  uVar25 = FPToFixed(CONCAT44(extraout_s1_05,*pfVar21),0,0,3,0x20);
  uVar26 = FPToFixed(CONCAT44(extraout_s3_01,*puVar23),0,0,3,0x20);
  uVar25 = FixedToFP(uVar25,0,0,0,0x20);
  uVar26 = FixedToFP(uVar26,0,0,0,0x20);
  KVar7.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
  KVar7.field2_0x8 = 2;
  KVar7.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
  KVar7.field3_0xc._8_8_ = in_stack_ffffffbc;
  KVar7.field0_0x0 = 0.38;
  KVar7.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar20,puVar17,KVar7);
  fVar11 = 12.0;
  bVar1 = *puVar16;
  bVar2 = *puVar15;
  uVar24 = FPToFixed(CONCAT44(extraout_s1_06,*puVar23),0,0,3,0x20);
  if (((bVar2 & bVar1) == 0) && (fVar11 = 3.0, bVar2 != 0 || bVar1 != 0)) {
    fVar11 = 6.0;
  }
  uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
  uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 + fVar11)),0,0,0,0x20);
  KVar8.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
  KVar8.field2_0x8 = 3;
  KVar8.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
  KVar8.field3_0xc._8_8_ = in_stack_ffffffbc;
  KVar8.field0_0x0 = 0.38;
  KVar8.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar20,puVar17,KVar8);
  uVar25 = FPToFixed(CONCAT44(extraout_s1_07,*pfVar21),0,0,3,0x20);
  uVar26 = FPToFixed(CONCAT44(extraout_s3_02,*puVar23),0,0,3,0x20);
  uVar25 = FixedToFP(uVar25,0,0,0,0x20);
  uVar26 = FixedToFP(uVar26,0,0,0,0x20);
  KVar9.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
  KVar9.field2_0x8 = 2;
  KVar9.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
  KVar9.field3_0xc._8_8_ = in_stack_ffffffbc;
  KVar9.field0_0x0 = 0.38;
  KVar9.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar20,puVar17,KVar9);
  uVar24 = FPToFixed(CONCAT44(extraout_s1_08,*puVar23),0,0,3,0x20);
  bVar1 = *puVar15;
  bVar2 = *puVar16;
  if (((bVar1 & bVar2) == 0) && (fVar12 = 3.0, bVar1 != 0 || bVar2 != 0)) {
    fVar12 = 6.0;
  }
  uVar26 = FixedToFP((uVar24 << 0x20) + (uVar24 & 0xffffffff),0,0,0,0x20);
  uVar25 = FixedToFP(CONCAT44((int)(uVar24 >> 0x20),(int)(longlong)(*pfVar21 - fVar12)),0,0,0,0x20);
  KVar10.field3_0xc.field0.field0_0x0 = (float)(int)uVar26;
  KVar10.field2_0x8 = 3;
  KVar10.field3_0xc.field0.field1_0x4 = (float)(int)uVar25;
  KVar10.field3_0xc._8_8_ = in_stack_ffffffbc;
  KVar10.field0_0x0 = 0.38;
  KVar10.field1_0x4 = 0;
  Timeline::addKeyFrame_(IVar20,puVar17,KVar10);
  *(undefined4 *)(IVar20 + *(int *)PTR_timelineLoopType_00320a58) = 1;
  IVar22 = ghostImageBody(param_1,puVar19);
  BaseElement::addTimeline_withID_(IVar22,PTR_s_addTimeline_withID__0038292c,IVar20,0xc);
  IVar20 = ghostImageBody(param_1,puVar19);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar20,PTR_s_playTimeline__00382318,0xc);
  return;
}



// ===== -[Ghost possibleStatesMask] @ 0x976d5 =====

/* Function Stack Size: 0x8 bytes */

int Ghost::possibleStatesMask(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _possibleStatesMask);
}



// ===== -[Ghost setPossibleStatesMask:] @ 0x976e5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setPossibleStatesMask_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _possibleStatesMask) = param_3;
  return;
}



// ===== -[Ghost bouncerAngle] @ 0x976f5 =====

/* Function Stack Size: 0x8 bytes */

float Ghost::bouncerAngle(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Ghost setBouncerAngle:] @ 0x97705 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setBouncerAngle_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _bouncerAngle) = in_r2;
  return;
}



// ===== -[Ghost ghostImage] @ 0x97715 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::ghostImage(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _ghostImage);
}



// ===== -[Ghost setGhostImage:] @ 0x97725 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGhostImage_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_ghostImage);
  return;
}



// ===== -[Ghost ghostImageBody] @ 0x97735 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::ghostImageBody(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _ghostImageBody);
}



// ===== -[Ghost setGhostImageBody:] @ 0x97745 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGhostImageBody_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_ghostImageBody);
  return;
}



// ===== -[Ghost ghostImageFace] @ 0x97755 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::ghostImageFace(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _ghostImageFace);
}



// ===== -[Ghost setGhostImageFace:] @ 0x97765 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGhostImageFace_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_ghostImageFace);
  return;
}



// ===== -[Ghost gsBouncers] @ 0x97775 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::gsBouncers(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _gsBouncers);
}



// ===== -[Ghost setGsBouncers:] @ 0x97785 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGsBouncers_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + _gsBouncers) = param_3;
  return;
}



// ===== -[Ghost gsBubbles] @ 0x97795 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::gsBubbles(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _gsBubbles);
}



// ===== -[Ghost setGsBubbles:] @ 0x977a5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGsBubbles_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + _gsBubbles) = param_3;
  return;
}



// ===== -[Ghost gsBungees] @ 0x977b5 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::gsBungees(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _gsBungees);
}



// ===== -[Ghost setGsBungees:] @ 0x977c5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGsBungees_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + _gsBungees) = param_3;
  return;
}



// ===== -[Ghost morphingBubbles] @ 0x977d5 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::morphingBubbles(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _morphingBubbles);
}



// ===== -[Ghost setMorphingBubbles:] @ 0x977e5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setMorphingBubbles_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_morphingBubbles);
  return;
}



// ===== -[Ghost morphingCloud] @ 0x977f5 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::morphingCloud(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _morphingCloud);
}



// ===== -[Ghost setMorphingCloud:] @ 0x97805 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setMorphingCloud_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_morphingCloud);
  return;
}



// ===== -[Ghost ghostState] @ 0x97815 =====

/* Function Stack Size: 0x8 bytes */

int Ghost::ghostState(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _ghostState);
}



// ===== -[Ghost setGhostState:] @ 0x97825 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGhostState_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _ghostState) = param_3;
  return;
}



// ===== -[Ghost bubble] @ 0x97835 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::bubble(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _bubble);
}



// ===== -[Ghost setBubble:] @ 0x97845 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setBubble_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_bubble);
  return;
}



// ===== -[Ghost grab] @ 0x97855 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::grab(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _grab);
}



// ===== -[Ghost setGrab:] @ 0x97865 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGrab_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_grab);
  return;
}



// ===== -[Ghost bouncer] @ 0x97875 =====

/* Function Stack Size: 0x8 bytes */

ID Ghost::bouncer(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _bouncer);
}



// ===== -[Ghost setBouncer:] @ 0x97885 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setBouncer_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_bouncer);
  return;
}



// ===== -[Ghost cyclingEnabled] @ 0x97895 =====

/* Function Stack Size: 0x8 bytes */

char Ghost::cyclingEnabled(ID param_1,SEL param_2)

{
  return *(char *)(param_1 + _cyclingEnabled);
}



// ===== -[Ghost setCyclingEnabled:] @ 0x978a5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setCyclingEnabled_(ID param_1,SEL param_2,char param_3)

{
  *(char *)(param_1 + _cyclingEnabled) = param_3;
  return;
}



// ===== -[Ghost grabRadius] @ 0x978b5 =====

/* Function Stack Size: 0x8 bytes */

float Ghost::grabRadius(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Ghost setGrabRadius:] @ 0x978c5 =====

/* Function Stack Size: 0xc bytes */

void Ghost::setGrabRadius_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _grabRadius) = in_r2;
  return;
}



