// Cut the Rope 2.6 (iOS) -[ Spikes ] decompiled by Ghidra

// ===== -[Spikes initWithPosX:Y:Width:AndAngle:Toggled:] @ 0x74939 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[Spikes updateRotation] @ 0x74d51 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::updateRotation(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  double *pdVar11;
  float fVar12;
  undefined8 in_d0;
  undefined4 uVar14;
  undefined8 uVar13;
  undefined8 uVar15;
  double dVar16;
  double dVar17;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar2 = t2;
  iVar1 = t1;
  dVar16 = DAT_00074ff8;
  uVar14 = (undefined4)((ulonglong)in_d0 >> 0x20);
  if (*(char *)(param_1 + electro) == '\0') {
    fVar12 = *(float *)(*(int *)(*(int *)(param_1 + *(int *)PTR_texture_00320d18) +
                                *(int *)PTR_quadRects_00320cb0) +
                        *(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0) * 0x10 + 8);
  }
  else {
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar11 = (double *)&DAT_00074fe8;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar11 = (double *)&DAT_00074ff0;
      }
      dVar17 = *pdVar11;
    }
    else {
      dVar17 = DAT_00074fe0;
    }
    fVar12 = (float)((double)*(float *)(*(int *)PTR_width_00320960 + param_1) - dVar17);
  }
  uVar15 = FloatVectorMult(CONCAT44(uVar14,fVar12),0x3f0000003f000000,2,0x20);
  puVar10 = (undefined4 *)(param_1 + t1);
  puVar4 = (undefined4 *)(*(int *)PTR_x_00320964 + param_1);
  uVar13 = FloatVectorSub(CONCAT44(uVar14,*puVar4),uVar15,2,0x20);
  puVar8 = (undefined4 *)(param_1 + t2);
  *puVar10 = (int)uVar13;
  uVar13 = FloatVectorAdd(uVar15,CONCAT44((int)((ulonglong)uVar13 >> 0x20),*puVar4),2);
  iVar5 = *(int *)PTR_y_00320968;
  *puVar8 = (int)uVar13;
  iVar3 = b1;
  puVar9 = (undefined4 *)(param_1 + iVar5);
  uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*puVar9),0xc0a00000c0a00000,2);
  puVar6 = (undefined4 *)(param_1 + b1);
  puVar8[1] = (int)uVar13;
  puVar10[1] = (int)uVar13;
  *puVar6 = *puVar10;
  iVar5 = b2;
  puVar7 = (undefined4 *)(param_1 + b2);
  *puVar7 = *puVar8;
  uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*puVar9),0x40a0000040a00000,2);
  puVar7[1] = (int)uVar13;
  puVar6[1] = (int)uVar13;
  pdVar11 = (double *)(param_1 + angle);
  dVar16 = ((double)*(float *)(*(int *)PTR_rotation_003209c0 + param_1) * dVar16) / DAT_00075000;
  *pdVar11 = dVar16;
  FUN_0007b5ec(*puVar4,&local_28,*(undefined4 *)(param_1 + iVar1),puVar10[1],SUB84(dVar16,0),
               (int)((ulonglong)dVar16 >> 0x20),*puVar4,*puVar9);
  *(undefined4 *)(param_1 + iVar1) = local_28;
  puVar10[1] = local_24;
  FUN_0007b5ec(*puVar4,&local_30,*(undefined4 *)(param_1 + iVar2),puVar8[1],SUB84(*pdVar11,0),
               (int)((ulonglong)*pdVar11 >> 0x20),*puVar4,*puVar9);
  *(undefined4 *)(param_1 + iVar2) = local_30;
  puVar8[1] = local_2c;
  FUN_0007b5ec(*puVar4,&local_38,*(undefined4 *)(param_1 + iVar3),puVar6[1],SUB84(*pdVar11,0),
               (int)((ulonglong)*pdVar11 >> 0x20),*puVar4,*puVar9);
  *(undefined4 *)(param_1 + iVar3) = local_38;
  puVar6[1] = local_34;
  FUN_0007b5ec(*puVar4,&local_40,*(undefined4 *)(param_1 + iVar5),puVar7[1],SUB84(*pdVar11,0),
               (int)((ulonglong)*pdVar11 >> 0x20),*puVar4,*puVar9);
  *(undefined4 *)(param_1 + iVar5) = local_40;
  puVar7[1] = local_3c;
  return;
}



// ===== -[Spikes turnElectroOn] @ 0x75009 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::turnElectroOn(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  puVar1 = PTR_s_playTimeline__00382318;
  *(undefined1 *)(param_1 + electroOn) = 1;
  BaseElement::playTimeline_(param_1,puVar1,1);
  puVar1 = PTR_s_playSoundLooped__003832cc;
  *(undefined4 *)(electroTimer + param_1) = *(undefined4 *)(onTime + param_1);
  CTRSoundMgr::playSoundLooped_((ID)PTR_CTRSoundMgr_00387f70,puVar1,0x3f);
  IVar2 = _objc_msgSend(*(ID *)(param_1 + delegate),PTR_s_isSuperpowerActive_00383418);
  if (IVar2 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playBoundsAnim__00382d00,3);
    return;
  }
  return;
}



// ===== -[Spikes turnElectroOff] @ 0x750b5 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::turnElectroOff(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  puVar1 = PTR_s_playTimeline__00382318;
  *(undefined1 *)(param_1 + electroOn) = 0;
  BaseElement::playTimeline_(param_1,puVar1,0);
  puVar1 = PTR_s_stopSound__00382794;
  *(undefined4 *)(electroTimer + param_1) = *(undefined4 *)(offTime + param_1);
  CTRSoundMgr::stopSound_((ID)PTR_CTRSoundMgr_00387f70,puVar1,0x3f);
  IVar2 = _objc_msgSend(*(ID *)(param_1 + delegate),PTR_s_isSuperpowerActive_00383418);
  if (IVar2 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_stopBoundsAnim_00382d14);
    return;
  }
  return;
}



// ===== -[Spikes update:] @ 0x75161 =====

/* Function Stack Size: 0xc bytes */

void __thiscall Spikes::update_(Spikes *this,ID param_1,SEL param_2,float param_3)

{
  bool bVar1;
  Spikes SVar2;
  int iVar3;
  undefined **ppuVar4;
  int iVar5;
  Spikes *pSVar6;
  Spikes *local_24;
  undefined *local_20;
  
  local_20 = PTR_Spikes_00388974;
  local_24 = this;
  GameObject::update_((GameObject *)&local_24,(ID)PTR_s_update__0038240c,param_2,param_3);
  if ((*(int *)(this + *(int *)PTR_mover_00320b64) != 0) || (this[updateRotation] != (Spikes)0x0)) {
    _objc_msgSend((ID)this,PTR_s_updateRotation_00382a1c);
  }
  if (this[electro] != (Spikes)0x0) {
    pSVar6 = this + electroTimer;
    SVar2 = this[electroOn];
    FUN_0008297c(pSVar6,0,0x3f800000,param_2);
    bVar1 = *(float *)pSVar6 != 0.0;
    if (SVar2 == (Spikes)0x0) {
      if (bVar1) goto LAB_00075234;
      ppuVar4 = &PTR_s_turnElectroOn_0038341c;
    }
    else {
      if (bVar1) goto LAB_00075234;
      ppuVar4 = &PTR_s_turnElectroOff_00382a24;
    }
    turnElectroOn((ID)this,*ppuVar4);
  }
LAB_00075234:
  iVar3 = hitTimer;
  iVar5 = FUN_0008297c(this + hitTimer,0,0x3f800000,param_2);
  if (iVar5 == 1) {
    *(undefined4 *)(this + iVar3) = 0x3f000000;
    *(undefined4 *)(this + hitTimes) = 0;
  }
  return;
}



// ===== -[Spikes setToggled:] @ 0x75275 =====

/* Function Stack Size: 0xc bytes */

void Spikes::setToggled_(ID param_1,SEL param_2,int param_3)

{
  if ((4 < param_3 + 1) || (param_3 + 1 == 1)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Spikes.m",0xb2,
                 "-[Spikes setToggled:]");
  }
  *(int *)(param_1 + toggled) = param_3;
  return;
}



// ===== -[Spikes getToggled] @ 0x752bd =====

/* Function Stack Size: 0x8 bytes */

int Spikes::getToggled(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + toggled);
}



// ===== -[Spikes rotateSpikes] @ 0x752d1 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::rotateSpikes(ID param_1,SEL param_2)

{
  char cVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  undefined1 auVar4 [20];
  undefined *puVar5;
  ID IVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  ulonglong uVar9;
  undefined8 uVar10;
  undefined4 extraout_s1_01;
  undefined4 uVar11;
  undefined8 unaff_d8;
  undefined8 uVar12;
  undefined1 in_stack_ffffffcc [12];
  
  iVar7 = spikesNormal;
  *(byte *)(param_1 + spikesNormal) = *(byte *)(param_1 + spikesNormal) ^ 1;
  BaseElement::removeTimeline_(param_1,PTR_s_removeTimeline__00382b74,2);
  cVar1 = *(char *)(param_1 + iVar7);
  uVar11 = *(undefined4 *)(param_1 + origRotation);
  IVar6 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_alloc_0038215c);
  IVar6 = Timeline::initWithMaxKeyFramesOnTrack_
                    (IVar6,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,2);
  IVar6 = _objc_msgSend(IVar6,PTR_s_autorelease_003822c0);
  puVar5 = PTR_s_addKeyFrame__00382310;
  iVar7 = *(int *)PTR_rotation_003209c0;
  uVar12 = FPToFixed(CONCAT44(extraout_s1,*(undefined4 *)(param_1 + iVar7)),0,0,3,0x20);
  uVar12 = FixedToFP(uVar12,0,0,0,0x20);
  auVar4._4_12_ = in_stack_ffffffcc;
  auVar4._0_4_ = (int)uVar12;
  auVar4._16_4_ = 0;
  KVar2.field2_0x8 = SUB204(auVar4 << 0x20,0);
  KVar2.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar4 << 0x20,4);
  KVar2.field0_0x0 = 0.0;
  KVar2.field1_0x4 = 3;
  Timeline::addKeyFrame_(IVar6,PTR_s_addKeyFrame__00382310,KVar2);
  puVar8 = &DAT_000754a0;
  if (cVar1 != '\0') {
    puVar8 = &DAT_000754a4;
  }
  uVar12 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),uVar11),
                          CONCAT44(extraout_s1_00,*puVar8),2);
  uVar9 = FPToFixed(uVar12,0,0,3,0x20);
  uVar12 = FloatVectorSub(uVar12,CONCAT44((int)(uVar9 >> 0x20),*(undefined4 *)(param_1 + iVar7)),2,
                          0x20);
  uVar12 = FloatVectorNeg(uVar12,2,2);
  uVar10 = FixedToFP((uVar9 << 0x20) + (uVar9 & 0xffffffff),0,0,0,0x20);
  KVar3.field3_0xc.field0.field0_0x0 = (float)(int)uVar10;
  KVar3.field2_0x8 = 3;
  KVar3.field3_0xc._4_12_ = in_stack_ffffffcc;
  KVar3.field1_0x4 = 3;
  KVar3.field0_0x0 = (float)((double)((float)uVar12 / DAT_000754a8) * DAT_00075498);
  Timeline::addKeyFrame_(IVar6,puVar5,KVar3);
  Timeline::setDelegate_(IVar6,PTR_s_setDelegate__00382240,param_1);
  BaseElement::addTimeline_withID_(param_1,PTR_s_addTimeline_withID__0038292c,IVar6,2);
  BaseElement::playTimeline_(param_1,PTR_s_playTimeline__00382318,2);
  puVar5 = PTR_scaleX_00320958;
  *(undefined1 *)(param_1 + updateRotation) = 1;
  puVar8 = (undefined4 *)(*(int *)(param_1 + rotateButton) + *(int *)puVar5);
  uVar12 = FloatVectorNeg(CONCAT44(extraout_s1_01,*puVar8),2,2);
  *puVar8 = (int)uVar12;
  return;
}



// ===== -[Spikes timelineFinished:] @ 0x754ad =====

/* Function Stack Size: 0xc bytes */

void Spikes::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  *(undefined1 *)(param_1 + updateRotation) = 0;
  return;
}



// ===== -[Spikes onButtonPressed:] @ 0x754c1 =====

/* Function Stack Size: 0xc bytes */

void Spikes::onButtonPressed_(ID param_1,SEL param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_3 != 0) {
    return;
  }
  _objc_msgSend(*(ID *)(param_1 + delegate),PTR_s_rotateAllSpikesWithID__00383420,
                *(undefined4 *)(param_1 + toggled));
  if (*(char *)(param_1 + spikesNormal) == '\0') {
    uVar1 = 0x4f;
  }
  else {
    uVar1 = 0x4e;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,uVar1);
  return;
}



// ===== -[Spikes drawBB] @ 0x75539 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::drawBB(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  _glDisable(0xde1);
  uVar2 = *(undefined4 *)PTR_DAT_00320ce4;
  uVar3 = *(undefined4 *)(PTR_DAT_00320ce4 + 4);
  uVar4 = *(undefined4 *)(PTR_DAT_00320ce4 + 8);
  uVar1 = *(undefined4 *)(PTR_DAT_00320ce4 + 0xc);
  FUN_0009f9a0(*(undefined4 *)(param_1 + t1),*(undefined4 *)(t1 + param_1 + 4),
               *(undefined4 *)(param_1 + t2),*(undefined4 *)(t2 + param_1 + 4),uVar2,uVar3,uVar4,
               uVar1);
  FUN_0009f9a0(*(undefined4 *)(param_1 + b1),*(undefined4 *)(b1 + param_1 + 4),
               *(undefined4 *)(param_1 + b2),*(undefined4 *)(b2 + param_1 + 4),uVar2,uVar3,uVar4,
               uVar1);
  _glEnable(0xde1);
                    /* WARNING: Could not recover jumptable at 0x002876e6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876e8 + DAT_002876e8))(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  return;
}



// ===== -[Spikes isHittingRectWithCenter:Size:] @ 0x755e1 =====

/* Function Stack Size: 0x14 bytes */

char __thiscall
Spikes::isHittingRectWithCenter_Size_
          (Spikes *this,ID param_1,SEL param_2,Vector param_3,float param_4)

{
  float fVar1;
  float fVar2;
  char cVar3;
  int iVar4;
  float in_r3;
  undefined4 extraout_s0;
  float in_stack_00000000;
  
  fVar1 = (float)param_2 - in_stack_00000000 * 0.5;
  fVar2 = in_r3 - in_stack_00000000 * 0.5;
  iVar4 = FUN_000b85bc(*(undefined4 *)(this + t1),*(undefined4 *)(this + t1 + 4),
                       *(undefined4 *)(this + t2),*(undefined4 *)(this + t2 + 4),fVar1,fVar2);
  if (iVar4 == 0) {
    cVar3 = FUN_000b85bc(extraout_s0,*(undefined4 *)(this + b1),*(undefined4 *)(this + b1 + 4),
                         *(undefined4 *)(this + b2),*(undefined4 *)(this + b2 + 4),fVar1,fVar2);
  }
  else {
    cVar3 = '\x01';
  }
  return cVar3;
}



// ===== -[Spikes isHittingRectWithPos:PrevPos:Size:] @ 0x756b1 =====

/* Function Stack Size: 0x1c bytes */

char Spikes::isHittingRectWithPos_PrevPos_Size_
               (ID param_1,SEL param_2,Vector param_3,Vector param_4,float param_5)

{
  char cVar1;
  int iVar2;
  SEL in_r2;
  Vector VVar3;
  undefined4 in_stack_00000000;
  float in_stack_00000008;
  
  VVar3.field1_0x4 = param_3.field1_0x4;
  VVar3.field0_0x0 = in_stack_00000008;
  cVar1 = isHittingRectWithCenter_Size_
                    ((Spikes *)param_1,(ID)PTR_s_isHittingRectWithCenter_Size__00382b90,in_r2,VVar3,
                     param_4.field0_0x0);
  if ((cVar1 == '\0') &&
     (iVar2 = FUN_000b82f0(*(undefined4 *)(param_1 + t1),*(undefined4 *)(t1 + param_1 + 4),
                           *(undefined4 *)(param_1 + t2),*(undefined4 *)(t2 + param_1 + 4)),
     iVar2 == 0)) {
    cVar1 = FUN_000b82f0(in_stack_00000000,*(undefined4 *)(param_1 + b1),
                         *(undefined4 *)(b1 + param_1 + 4),*(undefined4 *)(param_1 + b2),
                         *(undefined4 *)(b2 + param_1 + 4));
    return cVar1;
  }
  return '\x01';
}



// ===== -[Spikes createBoundsAnim:] @ 0x7577d =====

/* Function Stack Size: 0xc bytes */

ID Spikes::createBoundsAnim_(ID param_1,SEL param_2,int param_3)

{
  undefined1 uVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [20];
  undefined1 auVar11 [20];
  undefined *puVar12;
  undefined *op;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  ID IVar19;
  ID IVar20;
  ID IVar21;
  int iVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  int iVar27;
  int iVar28;
  undefined4 *puVar29;
  int iVar30;
  int iVar31;
  undefined8 extraout_d0;
  undefined8 unaff_d8;
  undefined4 uVar32;
  undefined8 unaff_d9;
  float fVar33;
  undefined8 uVar34;
  undefined8 uVar35;
  undefined8 uVar36;
  undefined8 uVar37;
  undefined4 uVar38;
  undefined4 uVar39;
  int local_78;
  undefined8 local_6c;
  undefined4 local_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  undefined1 auStack_50 [4];
  undefined4 local_4c;
  undefined1 auStack_48 [4];
  undefined4 local_44;
  
  FUN_00071ad4(auStack_48,0x16,3);
  uVar32 = (undefined4)((ulonglong)unaff_d8 >> 0x20);
  uVar36 = CONCAT44(uVar32,local_44);
  FUN_00071b90(auStack_50,0x16,3);
  op = PTR_s_create_00382148;
  uVar37 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),local_4c);
  fVar33 = *(float *)(boundsHeight + param_1);
  IVar19 = _objc_msgSend((ID)PTR_BaseElement_00387eec,PTR_s_create_00382148);
  iVar30 = *(int *)PTR_anchor_00320948;
  iVar22 = *(int *)PTR_parentAnchor_00320954;
  uVar1 = (undefined1)*(undefined4 *)PTR_DAT_00320938;
  *(undefined1 *)(IVar19 + iVar30) = uVar1;
  *(undefined1 *)(IVar19 + iVar22) = uVar1;
  BaseElement::setName_(IVar19,PTR_s_setName__00382298,0x32ecb8);
  puVar12 = PTR_height_0032094c;
  uVar36 = FloatVectorAdd(uVar36,uVar36,2);
  uVar37 = FloatVectorAdd(uVar37,uVar37,2);
  uVar36 = FloatVectorAdd(uVar36,uVar37,2);
  puVar29 = (undefined4 *)(param_1 + boundsWidth);
  if ((float)uVar36 < fVar33) {
    uVar36 = CONCAT44((int)((ulonglong)uVar36 >> 0x20),fVar33);
  }
  *(undefined4 *)(*(int *)PTR_width_00320960 + IVar19) = *puVar29;
  *(int *)(*(int *)puVar12 + IVar19) = (int)uVar36;
  puVar18 = PTR_s_createWithWidth_Height__003829c0;
  puVar17 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
  puVar16 = PTR_s_setTimelineLoopType__00382574;
  puVar15 = PTR_s_addTimeline__00382314;
  puVar14 = PTR_s_addKeyFrame__00382310;
  puVar13 = PTR_s_addChild__00382194;
  puVar12 = PTR_DAT_00320aac;
  if (0 < (int)param_3) {
    uVar36 = FPToFixed(uVar36,0,0,3,0x20);
    auVar8 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    uVar34 = *(undefined8 *)PTR_DAT_00320990;
    uVar35 = *(undefined8 *)(PTR_DAT_00320990 + 8);
    uVar23 = *(undefined4 *)PTR_DAT_00320990;
    uVar24 = *(undefined4 *)(PTR_DAT_00320990 + 4);
    uVar25 = *(undefined4 *)(PTR_DAT_00320990 + 8);
    uVar26 = *(undefined4 *)(PTR_DAT_00320990 + 0xc);
    auVar9 = *(undefined1 (*) [16])PTR_DAT_00320990;
    iVar27 = *(int *)PTR_color_003209b4;
    iVar28 = *(int *)PTR_blendingMode_003209b0;
    uVar37 = FixedToFP(CONCAT44(param_3,param_3),0,0,0,0x20);
    iVar31 = (int)uVar36;
    local_78 = 0;
    do {
      uVar36 = FPToFixed(CONCAT44((int)((ulonglong)uVar36 >> 0x20),*puVar29),0,0,3,0x20);
      IVar20 = BoundsAnimations::createWithWidth_Height_
                         ((ID)PTR_BoundsAnimations_00388000,puVar18,(int)uVar36,iVar31);
      *(undefined1 *)(IVar20 + iVar30) = uVar1;
      *(undefined1 *)(IVar20 + iVar22) = uVar1;
      *(undefined4 *)(IVar20 + iVar28) = 2;
      *(undefined8 *)(iVar27 + IVar20) = uVar34;
      ((undefined8 *)(iVar27 + IVar20))[1] = uVar35;
      IVar21 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar17,3);
      KVar2.field3_0xc.field0.field0_0x0 = (float)uVar23;
      KVar2.field2_0x8 = 1;
      KVar2.field3_0xc.field0.field1_0x4 = (float)uVar24;
      KVar2.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar25;
      KVar2.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar26;
      KVar2.field0_0x0 = 0.0;
      KVar2.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar2);
      auVar10._16_4_ = 0;
      auVar10._0_16_ = auVar8;
      KVar3.field2_0x8 = SUB204(auVar10 << 0x20,0);
      KVar3.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar10 << 0x20,4);
      KVar3.field0_0x0 = 0.25;
      KVar3.field1_0x4 = 4;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar3);
      auVar11._16_4_ = 0;
      auVar11._0_16_ = auVar9;
      KVar4.field2_0x8 = SUB204(auVar11 << 0x20,0);
      KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar11 << 0x20,4);
      KVar4.field0_0x0 = 0.75;
      KVar4.field1_0x4 = 4;
      uVar38 = uVar25;
      uVar39 = uVar26;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar4);
      KVar5.field3_0xc.field0.field1_0x4 = 1.0;
      KVar5._8_8_ = 0x3f80000000000001;
      KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar38;
      KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar39;
      KVar5.field0_0x0 = 0.0;
      KVar5.field1_0x4 = 2;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar5);
      KVar6.field3_0xc.field0.field1_0x4 = 1.5;
      KVar6._8_8_ = 0x3fc0000000000000;
      KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar38;
      KVar6.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar39;
      KVar6.field0_0x0 = 1.0;
      KVar6.field1_0x4 = 2;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar6);
      Timeline::setTimelineLoopType_(IVar21,puVar16,1);
      BaseElement::addTimeline_(IVar20,puVar15,IVar21);
      uVar36 = FixedToFP(CONCAT44(local_78,local_78),0,0,0,0x20);
      uVar36 = FloatVectorMult(uVar36,CONCAT44(uVar32,1.0 / (float)uVar37),2,0x20);
      IVar21 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar17,2);
      FUN_00086f30(&local_6c,IVar20,*(undefined4 *)puVar12,0,0,(int)uVar36);
      KVar7.field3_0xc.field0.field0_0x0 = (float)uStack_60;
      KVar7.field2_0x8 = local_64;
      KVar7.field3_0xc.field0.field1_0x4 = (float)uStack_5c;
      KVar7.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uStack_58;
      KVar7.field3_0xc.field4.field0_0x0.field3_0xc = (float)local_54;
      KVar7.field0_0x0 = (float)(undefined4)local_6c;
      KVar7.field1_0x4 = local_6c._4_4_;
      Timeline::addKeyFrame_(IVar21,puVar14,KVar7);
      BaseElement::addTimeline_(IVar20,puVar15,IVar21);
      BaseElement::addChild_(IVar19,puVar13,IVar20);
      local_78 = local_78 + 1;
      uVar36 = extraout_d0;
    } while (param_3 != local_78);
  }
  BaseElement::setEnabled_(IVar19,PTR_s_setEnabled__0038225c,0);
  puVar12 = PTR_s_addChild__00382194;
  BaseElement::addChild_(param_1,PTR_s_addChild__00382194,IVar19);
  IVar20 = _objc_msgSend((ID)PTR_BaseElement_00387eec,op);
  *(undefined4 *)(IVar20 + *(int *)PTR_blendingMode_003209b0) = 1;
  BaseElement::addChild_(param_1,puVar12,IVar20);
  return IVar19;
}



// ===== -[Spikes playBoundsAnim:] @ 0x75b71 =====

/* Function Stack Size: 0xc bytes */

void Spikes::playBoundsAnim_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  int iVar5;
  ID IVar6;
  int iVar7;
  
  IVar4 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x32ecb8);
  if (IVar4 == 0) {
    IVar4 = createBoundsAnim_(param_1,PTR_s_createBoundsAnim__00383424,param_3);
  }
  BaseElement::setEnabled_(IVar4,PTR_s_setEnabled__0038225c,1);
  puVar3 = PTR_s_childsCount_00382608;
  iVar5 = BaseElement::childsCount(IVar4,PTR_s_childsCount_00382608);
  puVar2 = PTR_s_playTimeline__00382318;
  puVar1 = PTR_s_getChild__003822bc;
  if (0 < (int)iVar5) {
    iVar5 = 0;
    do {
      IVar6 = BaseElement::getChild_(IVar4,puVar1,iVar5);
      BaseElement::playTimeline_(IVar6,puVar2,1);
      iVar7 = BaseElement::childsCount(IVar4,puVar3);
      iVar5 = iVar5 + 1;
    } while ((int)iVar5 < (int)iVar7);
  }
  return;
}



// ===== -[Spikes stopBoundsAnim] @ 0x75c25 =====

/* Function Stack Size: 0x8 bytes */

void Spikes::stopBoundsAnim(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  ID IVar5;
  int iVar6;
  int iVar7;
  ID IVar8;
  ID IVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  
  IVar5 = BaseElement::getChildWithName_(param_1,PTR_s_getChildWithName__00382258,0x32ecb8);
  BaseElement::setEnabled_(IVar5,PTR_s_setEnabled__0038225c,0);
  puVar2 = PTR_s_childsCount_00382608;
  iVar6 = BaseElement::childsCount(IVar5,PTR_s_childsCount_00382608);
  puVar4 = PTR_s_stopCurrentTimeline_00382ae0;
  puVar3 = PTR_s_getCurrentTimeline_003829e4;
  puVar1 = PTR_s_getChild__003822bc;
  if (0 < (int)iVar6) {
    iVar6 = 0;
    iVar7 = *(int *)PTR_color_003209b4;
    iVar12 = *(int *)PTR_scaleX_00320958;
    iVar11 = *(int *)PTR_scaleY_0032095c;
    uVar13 = *(undefined8 *)PTR_DAT_00320990;
    uVar14 = *(undefined8 *)(PTR_DAT_00320990 + 8);
    do {
      IVar8 = BaseElement::getChild_(IVar5,puVar1,iVar6);
      if ((IVar8 != 0) && (IVar9 = BaseElement::getCurrentTimeline(IVar8,puVar3), IVar9 != 0)) {
        BaseElement::stopCurrentTimeline(IVar8,puVar4);
      }
      *(undefined4 *)(IVar8 + iVar11) = 0x3f800000;
      *(undefined4 *)(IVar8 + iVar12) = 0x3f800000;
      *(undefined8 *)(iVar7 + IVar8) = uVar13;
      ((undefined8 *)(iVar7 + IVar8))[1] = uVar14;
      iVar10 = BaseElement::childsCount(IVar5,puVar2);
      iVar6 = iVar6 + 1;
    } while ((int)iVar6 < (int)iVar10);
  }
  return;
}



// ===== -[Spikes delegate] @ 0x75d49 =====

/* Function Stack Size: 0x8 bytes */

ID Spikes::delegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + delegate);
}



// ===== -[Spikes setDelegate:] @ 0x75d59 =====

/* Function Stack Size: 0xc bytes */

void Spikes::setDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + delegate) = param_3;
  return;
}



