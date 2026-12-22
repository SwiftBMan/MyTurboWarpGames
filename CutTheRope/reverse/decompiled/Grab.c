// Cut the Rope 2.6 (iOS) -[ Grab ] decompiled by Ghidra

// ===== -[Grab init] @ 0x6b18d =====

/* Function Stack Size: 0x8 bytes */

ID Grab::init(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_Grab_0038893c;
  local_18 = param_1;
  IVar1 = BaseElement::init((ID)&local_18,PTR_s_init_00382150);
  if (IVar1 != 0) {
    *(undefined4 *)(IVar1 + rope) = 0;
    *(undefined4 *)(IVar1 + wheelOperating) = 0xffffffff;
    IVar2 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar2 = _objc_msgSend(IVar2,PTR_s_isSurvival_00383344);
    *(char *)(IVar1 + baloon) = (char)IVar2;
    *(undefined1 *)(IVar1 + invisible) = 0;
    *(undefined1 *)(IVar1 + kicked) = 0;
  }
  return IVar1;
}



// ===== -[Grab getRotateAngleForStart:End:Center:] @ 0x6b239 =====

/* Function Stack Size: 0x20 bytes */

float Grab::getRotateAngleForStart_End_Center_
                (ID param_1,SEL param_2,Vector param_3,Vector param_4,Vector param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 in_r2;
  undefined4 in_r3;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 unaff_d8;
  undefined8 uVar5;
  undefined8 unaff_d9;
  undefined8 uVar6;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  
  uVar5 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),in_stack_0000000c);
  uVar6 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),in_stack_00000008);
  uVar3 = FloatVectorSub(CONCAT44(param_3.field1_0x4,in_stack_00000004),uVar5,2,0x20);
  uVar4 = FloatVectorSub(CONCAT44(param_4.field1_0x4,in_stack_00000000),uVar6,2,0x20);
  uVar1 = _atan2f((int)uVar3,(int)uVar4);
  uVar3 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar5,2,0x20);
  uVar4 = FloatVectorSub(CONCAT44(in_r2,in_r2),uVar6,2,0x20);
  uVar2 = _atan2f((int)uVar3,(int)uVar4);
  uVar3 = FloatVectorSub(CONCAT44(uVar1,uVar1),CONCAT44(uVar2,uVar2),2,0x20);
  return (float)(((double)(float)uVar3 * DAT_0006b2c8) / DAT_0006b2d0);
}



// ===== -[Grab handleWheelTouch:] @ 0x6b2d9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Grab::handleWheelTouch_(Grab *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = lastWheelTouch;
  *(SEL *)(this + lastWheelTouch) = param_2;
  *(undefined4 *)(this + iVar1 + 4) = in_r3;
  return;
}



// ===== -[Grab handleWheelRotate:] @ 0x6b2f1 =====

/* WARNING: Removing unreachable block (ram,0x0006b576) */
/* WARNING: Removing unreachable block (ram,0x0006b59a) */
/* Function Stack Size: 0x10 bytes */

void __thiscall Grab::handleWheelRotate_(Grab *this,ID param_1,SEL param_2,Vector param_3)

{
  bool bVar1;
  bool bVar2;
  Vector VVar3;
  int iVar4;
  float extraout_r0;
  ID IVar5;
  int iVar6;
  double *pdVar7;
  undefined4 in_r3;
  float fVar8;
  float extraout_s1;
  float extraout_s1_00;
  float fVar11;
  Vector VVar9;
  undefined8 uVar10;
  float extraout_s2;
  undefined4 uVar12;
  Vector extraout_d1;
  float extraout_s3;
  Vector VVar13;
  undefined8 extraout_d1_00;
  undefined8 uVar14;
  float extraout_s5;
  float extraout_s5_00;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x47);
  VVar13 = extraout_d1;
  fVar8 = extraout_s5;
  fVar11 = extraout_s1;
  if (this[wheel] == (Grab)0x0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Grab.m",0x54,
                 "-[Grab handleWheelRotate:]");
    VVar13.field1_0x4 = extraout_s3;
    VVar13.field0_0x0 = extraout_s2;
    fVar8 = extraout_s5_00;
    fVar11 = extraout_s1_00;
  }
  iVar4 = lastWheelTouch;
  VVar9.field0_0x0 = *(float *)(this + *(int *)PTR_x_00320964);
  VVar9.field1_0x4 = fVar11;
  VVar3.field1_0x4 = fVar8;
  VVar3.field0_0x0 = *(float *)(this + *(int *)PTR_y_00320968);
  getRotateAngleForStart_End_Center_
            ((ID)this,PTR_s_getRotateAngleForStart_End_Cente_00383348,VVar9,VVar13,VVar3);
  uVar10 = CONCAT44(extraout_r0,extraout_r0);
  if (extraout_r0 <= DAT_0006b620) {
    uVar14 = extraout_d1_00;
    if (DAT_0006b624 <= extraout_r0) goto LAB_0006b3e8;
    uVar12 = DAT_0006b628;
  }
  else {
    uVar12 = DAT_0006b62c;
  }
  uVar14 = CONCAT44((int)((ulonglong)extraout_d1_00 >> 0x20),uVar12);
  uVar10 = FloatVectorAdd(uVar10,uVar14,2);
LAB_0006b3e8:
  fVar8 = (float)uVar10;
  dVar15 = (double)fVar8;
  iVar6 = *(int *)PTR_rotation_003209c0;
  uVar14 = FloatVectorAdd(uVar10,CONCAT44((int)((ulonglong)uVar14 >> 0x20),
                                          *(undefined4 *)(*(int *)(this + wheelImage2) + iVar6)),2);
  *(undefined4 *)(*(int *)(this + wheelImage2) + iVar6) = (int)uVar14;
  uVar14 = FloatVectorAdd(uVar10,CONCAT44((int)((ulonglong)uVar14 >> 0x20),
                                          *(undefined4 *)(*(int *)(this + wheelImage3) + iVar6)),2);
  *(undefined4 *)(*(int *)(this + wheelImage3) + iVar6) = (int)uVar14;
  uVar10 = FloatVectorAdd(uVar10,CONCAT44((int)((ulonglong)uVar14 >> 0x20),
                                          *(undefined4 *)(*(int *)(this + wheelHighlight) + iVar6)),
                          2);
  *(undefined4 *)(*(int *)(this + wheelHighlight) + iVar6) = (int)uVar10;
  iVar6 = rope;
  if (fVar8 <= 0.0) {
    dVar17 = -2.0;
    if (*PTR_DAT_00320914 != '\0') {
      dVar17 = -4.0;
    }
    bVar2 = false;
    dVar16 = dVar15;
    if (-1.0 < fVar8) {
      dVar16 = -1.0;
    }
    dVar18 = -1.0;
    if (dVar16 <= dVar17) {
      dVar18 = dVar17;
    }
    bVar1 = dVar16 <= dVar17;
    if (-1.0 < fVar8) {
      bVar2 = true;
    }
  }
  else {
    dVar17 = 2.0;
    if (*PTR_DAT_00320914 != '\0') {
      dVar17 = 4.0;
    }
    dVar16 = dVar15;
    if (fVar8 < 1.0) {
      dVar16 = 1.0;
    }
    bVar1 = dVar17 <= dVar16;
    bVar2 = fVar8 < 1.0;
    dVar18 = 1.0;
    if (bVar1) {
      dVar18 = dVar17;
    }
  }
  if (bVar2 || bVar1) {
    dVar15 = dVar18;
  }
  IVar5 = _objc_msgSend(*(ID *)(this + rope),PTR_s_getLength_0038334c);
  if (*(ID *)(this + iVar6) != 0) {
    if ((float)dVar15 != 0.0) {
      uVar10 = FixedToFP(CONCAT44(IVar5,IVar5),0,0,0,0x20);
      if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
        pdVar7 = (double *)&DAT_0006b610;
        if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
          pdVar7 = (double *)&DAT_0006b618;
        }
        dVar17 = *pdVar7;
      }
      else {
        dVar17 = DAT_0006b608;
      }
      if ((double)(float)uVar10 < dVar17) {
        _objc_msgSend(*(ID *)(this + iVar6),PTR_s_roll__00383350,(float)dVar15);
      }
    }
    this[wheelDirty] = (Grab)0x1;
  }
  *(SEL *)(this + iVar4) = param_2;
  *(undefined4 *)(this + iVar4 + 4) = in_r3;
  return;
}



// ===== -[Grab update:] @ 0x6b631 =====

/* Function Stack Size: 0xc bytes */

void __thiscall Grab::update_(Grab *this,ID param_1,SEL param_2,float param_3)

{
  uint uVar1;
  char cVar2;
  undefined *puVar3;
  undefined *puVar4;
  Grab GVar5;
  int iVar6;
  ID IVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  uint in_fpscr;
  float fVar12;
  ID extraout_s1;
  ID extraout_s1_00;
  undefined8 uVar13;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined8 uVar14;
  double dVar15;
  Grab *local_28;
  undefined *local_24;
  
  local_24 = PTR_Grab_0038893c;
  local_28 = this;
  GameObject::update_((GameObject *)&local_28,(ID)PTR_s_update__0038240c,param_2,param_3);
  iVar6 = rope;
  puVar4 = PTR_pos_00320bdc;
  puVar3 = PTR_bungeeAnchor_00320b0c;
  if ((this[isDrawnByTransporter] != (Grab)0x0) && (*(int *)(this + rope) != 0)) {
    uVar11 = *(undefined4 *)(this + *(int *)PTR_y_00320968);
    iVar9 = *(int *)PTR_pos_00320bdc;
    iVar8 = *(int *)(*(int *)(this + rope) + *(int *)PTR_bungeeAnchor_00320b0c);
    *(undefined4 *)(iVar8 + iVar9) = *(undefined4 *)(this + *(int *)PTR_x_00320964);
    *(undefined4 *)(iVar8 + iVar9 + 4) = uVar11;
    iVar6 = *(int *)(*(int *)(this + iVar6) + *(int *)puVar3);
    iVar8 = *(int *)PTR_pin_00320b40;
    uVar11 = *(undefined4 *)(*(int *)puVar4 + iVar6 + 4);
    *(undefined4 *)(iVar6 + iVar8) = *(undefined4 *)(iVar6 + *(int *)puVar4);
    *(undefined4 *)(iVar6 + iVar8 + 4) = uVar11;
  }
  iVar6 = rope;
  puVar4 = PTR_pos_00320bdc;
  puVar3 = PTR_bungeeAnchor_00320b0c;
  IVar7 = extraout_s1;
  uVar11 = extraout_s3;
  if ((this[launcher] != (Grab)0x0) && (*(int *)(this + rope) != 0)) {
    uVar11 = *(undefined4 *)(this + *(int *)PTR_y_00320968);
    iVar9 = *(int *)PTR_pos_00320bdc;
    iVar8 = *(int *)(*(int *)(this + rope) + *(int *)PTR_bungeeAnchor_00320b0c);
    *(undefined4 *)(iVar8 + iVar9) = *(undefined4 *)(this + *(int *)PTR_x_00320964);
    *(undefined4 *)(iVar8 + iVar9 + 4) = uVar11;
    iVar8 = launcherIncreaseSpeed;
    iVar9 = *(int *)(*(int *)(this + iVar6) + *(int *)puVar3);
    iVar10 = *(int *)PTR_pin_00320b40;
    uVar11 = *(undefined4 *)(*(int *)puVar4 + iVar9 + 4);
    *(undefined4 *)(iVar9 + iVar10) = *(undefined4 *)(iVar9 + *(int *)puVar4);
    iVar6 = launcherSpeed;
    *(undefined4 *)(iVar9 + iVar10 + 4) = uVar11;
    if (this[iVar8] == (Grab)0x0) {
      iVar9 = FUN_0008297c(this + iVar6,0x43020000,0x41f00000,param_2);
      if (iVar9 == 1) {
        GVar5 = (Grab)0x1;
        goto LAB_0006b7e0;
      }
    }
    else {
      iVar9 = FUN_0008297c(this + iVar6,0x43480000,0x41f00000,param_2);
      if (iVar9 == 1) {
        GVar5 = (Grab)0x0;
LAB_0006b7e0:
        this[iVar8] = GVar5;
      }
    }
    _objc_msgSend(*(ID *)(this + *(int *)PTR_mover_00320b64),PTR_s_setMoveSpeed__00383358,
                  *(undefined4 *)(this + iVar6));
    IVar7 = extraout_s1_00;
    uVar11 = extraout_s3_00;
  }
  iVar6 = hideRadius;
  if (this[hideRadius] != (Grab)0x0) {
    fVar12 = *(float *)(this + radiusAlpha) + (float)param_2 * -1.5;
    uVar1 = in_fpscr & 0xfffffff | (uint)(fVar12 == 0.0) << 0x1e;
    in_fpscr = uVar1 | (uint)(0.0 <= fVar12) << 0x1d;
    *(float *)(this + radiusAlpha) = fVar12;
    if (!(bool)((byte)(in_fpscr >> 0x1d) & 1) || SUB41(uVar1 >> 0x1e,0)) {
      *(undefined4 *)(this + radius) = 0xbf800000;
      this[iVar6] = (Grab)0x0;
    }
  }
  if ((this[wheel] == (Grab)0x0) || (this[wheelDirty] == (Grab)0x0)) goto LAB_0006b9fc;
  IVar7 = _objc_msgSend(*(ID *)(this + rope),PTR_s_getLength_0038334c);
  iVar6 = wheelImage2;
  puVar3 = PTR_scaleX_00320958;
  dVar15 = (double)VectorSignedToFloat(IVar7,(byte)(in_fpscr >> 0x16) & 3);
  fVar12 = (float)(dVar15 * DAT_0006bac8);
  uVar11 = extraout_s3_01;
  if (fVar12 == 0.0) {
    *(undefined4 *)(*(int *)(this + wheelImage2) + *(int *)PTR_scaleY_0032095c) = 0;
    *(undefined4 *)(*(int *)(this + iVar6) + *(int *)puVar3) = 0;
    goto LAB_0006b9fc;
  }
  cVar2 = *PTR_DAT_00320914;
  if (cVar2 == '\0') {
    dVar15 = (double)fVar12 / DAT_0006bad0;
  }
  else {
    dVar15 = (double)(fVar12 / DAT_0006bae0);
  }
  if (DAT_0006bad8 < 1.0 - dVar15) {
LAB_0006b96c:
    if (cVar2 == '\0') {
      dVar15 = (double)fVar12 / DAT_0006bad0;
    }
    else {
      dVar15 = (double)(fVar12 / DAT_0006bae0);
    }
    if (1.0 - dVar15 <= DAT_0006bad8) {
      if (cVar2 == '\0') {
        dVar15 = (double)fVar12 / DAT_0006bad0;
      }
      else {
        dVar15 = (double)(fVar12 / DAT_0006bae0);
      }
      fVar12 = (float)(1.0 - dVar15);
    }
    else {
      fVar12 = DAT_0006bae4;
    }
  }
  else {
    if (cVar2 == '\0') {
      dVar15 = (double)fVar12 / DAT_0006bad0;
    }
    else {
      dVar15 = (double)(fVar12 / DAT_0006bae0);
    }
    if (0.0 <= 1.0 - dVar15) goto LAB_0006b96c;
    IVar7 = 0;
    fVar12 = 0.0;
  }
  *(float *)(*(int *)PTR_scaleY_0032095c + *(int *)(this + wheelImage2)) = fVar12;
  *(float *)(*(int *)(this + iVar6) + *(int *)puVar3) = fVar12;
LAB_0006b9fc:
  if (*(int *)(this + bee) != 0) {
    iVar6 = *(int *)(this + *(int *)PTR_mover_00320b64);
    uVar13 = FloatVectorSub(CONCAT44(uVar11,*(undefined4 *)
                                             (*(int *)(iVar6 + *(int *)PTR_path_00320e1c) +
                                             *(int *)(iVar6 + *(int *)PTR_targetPoint_00320e20) * 8)
                                    ),
                            CONCAT44(IVar7,*(undefined4 *)(iVar6 + *(int *)PTR_pos_00320bf4)),2,0x20
                           );
    uVar14 = FloatVectorNeg(uVar13,2,2);
    if ((float)uVar14 <= 15.0) {
      uVar11 = 0;
    }
    else {
      uVar11 = 0xc1200000;
      if (0.0 < (float)uVar13) {
        uVar11 = 0x41200000;
      }
    }
    FUN_0008297c(*(int *)(this + bee) + *(int *)PTR_rotation_003209c0,uVar11,0x42700000,param_2);
  }
  return;
}



// ===== -[Grab updateSpider:] @ 0x6bae9 =====

/* Function Stack Size: 0xc bytes */

void Grab::updateSpider_(ID param_1,SEL param_2,float param_3)

{
  char cVar1;
  double dVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *op;
  int iVar6;
  int iVar7;
  ID IVar8;
  int iVar9;
  undefined4 *puVar10;
  float fVar11;
  float *pfVar12;
  int iVar13;
  int iVar14;
  float in_r2;
  double *pdVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  float fVar21;
  undefined4 uVar22;
  undefined8 unaff_d9;
  undefined4 uVar23;
  undefined8 unaff_d11;
  undefined4 uVar24;
  undefined8 unaff_d13;
  undefined4 uVar25;
  undefined8 unaff_d14;
  double dVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  
  if (*(char *)(param_1 + hasSpider) != '\0') {
    if (*(char *)(param_1 + shouldActivate) != '\0') {
      *(undefined1 *)(param_1 + shouldActivate) = 0;
      *(undefined1 *)(param_1 + spiderActive) = 1;
      CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x44);
      _objc_msgSend(*(ID *)(param_1 + spider),PTR_s_playTimeline__00382318,0);
      if (*(char *)(param_1 + hasSpider) == '\0') {
        return;
      }
    }
    iVar6 = spider;
    op = PTR_s_getCurrentTimelineIndex_00382b4c;
    if (*(char *)(param_1 + spiderActive) != '\0') {
      IVar8 = _objc_msgSend(*(ID *)(param_1 + spider),PTR_s_getCurrentTimelineIndex_00382b4c);
      if (IVar8 != 0) {
        pdVar15 = (double *)&DAT_0006be48;
        if (*PTR_DAT_00320914 != '\0') {
          pdVar15 = (double *)&DAT_0006be50;
        }
        *(float *)(spiderPos + param_1) =
             (float)((double)*(float *)(spiderPos + param_1) + (double)in_r2 * *pdVar15);
      }
      iVar7 = spiderPos;
      iVar14 = rope;
      puVar5 = PTR_drawPtsCount_00320e18;
      puVar4 = PTR_drawPts_00320e14;
      puVar3 = PTR_DAT_00320914;
      dVar2 = DAT_0006be58;
      iVar9 = *(int *)(param_1 + rope);
      if ((iVar9 != 0) && (0 < *(int *)(iVar9 + *(int *)PTR_drawPtsCount_00320e18))) {
        iVar17 = 8;
        pfVar12 = (float *)(spiderPos + param_1);
        iVar16 = 0;
        uVar20 = 0;
        do {
          cVar1 = *puVar3;
          puVar10 = (undefined4 *)(iVar9 + *(int *)puVar4 + iVar17);
          uVar23 = puVar10[-2];
          unaff_d11 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),uVar23);
          uVar22 = puVar10[-1];
          unaff_d9 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar22);
          uVar25 = *puVar10;
          unaff_d14 = CONCAT44((int)((ulonglong)unaff_d14 >> 0x20),uVar25);
          uVar24 = puVar10[1];
          unaff_d13 = CONCAT44((int)((ulonglong)unaff_d13 >> 0x20),uVar24);
          fVar11 = (float)FUN_0007b54c(uVar23,uVar22,uVar25,uVar24);
          dVar26 = 20.0;
          if (cVar1 != '\0') {
            dVar26 = dVar2;
          }
          iVar18 = iVar16 + 2;
          if (dVar26 <= (double)fVar11) {
            fVar11 = (float)FUN_0007b54c(uVar23,uVar22,uVar25,uVar24);
            dVar26 = (double)fVar11;
          }
          else {
            dVar26 = 20.0;
            if (*puVar3 != '\0') {
              dVar26 = dVar2;
            }
          }
          uVar19 = CONCAT44(fVar11,(float)dVar26);
          fVar21 = *pfVar12;
          if ((float)uVar20 <= fVar21) {
            uVar19 = FloatVectorAdd(uVar20,uVar19,2);
            if (fVar21 < (float)uVar19) {
LAB_0006bd66:
              uVar27 = FloatVectorSub(unaff_d14,unaff_d11,2,0x20);
              uVar20 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar19 >> 0x20),*pfVar12),uVar20,2,
                                      0x20);
              uVar20 = CONCAT44(fVar11,(float)uVar20 / (float)dVar26);
              iVar9 = *(int *)PTR_y_00320968;
              uVar27 = FloatVectorMult(uVar27,uVar20,2,0x20);
              uVar28 = FloatVectorSub(unaff_d13,unaff_d9,2,0x20);
              uVar19 = FloatVectorAdd(unaff_d11,uVar27,2);
              uVar28 = FloatVectorMult(uVar28,uVar20,2,0x20);
              *(int *)(*(int *)PTR_x_00320964 + *(int *)(param_1 + iVar6)) = (int)uVar19;
              uVar20 = FloatVectorAdd(unaff_d9,uVar28,2);
              *(int *)(*(int *)(param_1 + iVar6) + iVar9) = (int)uVar20;
              iVar14 = *(int *)(*(int *)(param_1 + iVar14) + *(int *)puVar5);
              IVar8 = _objc_msgSend(*(ID *)(param_1 + iVar6),op,(int)uVar20);
              if (IVar8 != 0) {
                fVar11 = (float)_atan2f((int)uVar28,(int)uVar27);
                *(float *)(*(int *)PTR_rotation_003209c0 + *(int *)(param_1 + iVar6)) =
                     (float)(((double)fVar11 * DAT_0006be60) / DAT_0006be68 + DAT_0006be70);
              }
              if (iVar14 + -3 < iVar16) {
                *(undefined4 *)(param_1 + iVar7) = 0xbf800000;
                return;
              }
              return;
            }
            iVar9 = *(int *)(param_1 + iVar14);
            iVar13 = *(int *)(iVar9 + *(int *)puVar5);
            if (iVar13 + -3 < iVar16) goto LAB_0006bd66;
          }
          else {
            uVar19 = FloatVectorAdd(uVar20,uVar19,2);
            iVar9 = *(int *)(param_1 + iVar14);
            iVar13 = *(int *)(iVar9 + *(int *)puVar5);
          }
          iVar17 = iVar17 + 8;
          iVar16 = iVar18;
          uVar20 = uVar19;
        } while (iVar18 < iVar13);
      }
    }
  }
  return;
}



// ===== -[Grab drawBack] @ 0x6be79 =====

/* Function Stack Size: 0x8 bytes */

void Grab::drawBack(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  ID IVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  iVar3 = rope;
  puVar2 = PTR_pos_00320bdc;
  puVar1 = PTR_bungeeAnchor_00320b0c;
  if (*(char *)(param_1 + invisible) != '\0') {
    return;
  }
  if (((*(char *)(param_1 + kickable) != '\0') && (*(char *)(param_1 + kicked) != '\0')) &&
     (*(int *)(param_1 + rope) != 0)) {
    *(undefined4 *)(param_1 + *(int *)PTR_x_00320964) =
         *(undefined4 *)
          (*(int *)(*(int *)(param_1 + rope) + *(int *)PTR_bungeeAnchor_00320b0c) +
          *(int *)PTR_pos_00320bdc);
    *(undefined4 *)(param_1 + *(int *)PTR_y_00320968) =
         *(undefined4 *)(*(int *)(*(int *)(param_1 + iVar3) + *(int *)puVar1) + *(int *)puVar2 + 4);
  }
  if (*(float *)(moveLength + param_1) <= 0.0) {
    piVar4 = &back;
  }
  else {
    piVar4 = &moveBackground;
  }
  _objc_msgSend(*(ID *)(param_1 + *piVar4),PTR_s_draw_003821dc);
  _glDisable(0xde1);
  if ((*(float *)(radius + param_1) != -1.0) || (*(char *)(param_1 + hideRadius) != '\0')) {
    IVar5 = Application::sharedRootController
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedRootController_003823dc);
    IVar5 = _objc_msgSend(IVar5,PTR_s_getPack_003824ac);
    uVar9 = *(undefined4 *)(radiusAlpha + param_1);
    if (IVar5 == 6) {
      uStack_10 = 0x3ecccccd;
      uStack_14 = 0x3f333333;
      puVar7 = &uStack_10;
      uStack_18 = 0x3f800000;
      puVar8 = &uStack_14;
      uStack_1c = uVar9;
      puVar6 = &uStack_1c;
    }
    else {
      uStack_24 = 0x3f000000;
      uStack_20 = 0x3e4ccccd;
      puVar7 = &uStack_20;
      uStack_28 = 0x3f666666;
      puVar8 = &uStack_24;
      puVar6 = &uStack_2c;
      uStack_2c = uVar9;
    }
    FUN_0006b0e8(uVar9,param_1,*puVar6,*puVar7,*puVar8);
  }
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
                    /* WARNING: Could not recover jumptable at 0x002876ce. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876d0 + DAT_002876d0))(0xde1);
  return;
}



// ===== -[Grab draw] @ 0x6c085 =====

/* Function Stack Size: 0x8 bytes */

void Grab::draw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  ID self;
  bool bVar6;
  ID local_2c;
  undefined *local_28;
  ID local_24;
  undefined *local_20;
  
  iVar3 = rope;
  puVar2 = PTR_pos_00320bdc;
  puVar1 = PTR_bungeeAnchor_00320b0c;
  if (*(char *)(param_1 + invisible) == '\0') {
    if (((*(char *)(param_1 + kickable) != '\0') && (*(char *)(param_1 + kicked) != '\0')) &&
       (*(int *)(param_1 + rope) != 0)) {
      *(undefined4 *)(param_1 + *(int *)PTR_x_00320964) =
           *(undefined4 *)
            (*(int *)(*(int *)(param_1 + rope) + *(int *)PTR_bungeeAnchor_00320b0c) +
            *(int *)PTR_pos_00320bdc);
      *(undefined4 *)(param_1 + *(int *)PTR_y_00320968) =
           *(undefined4 *)
            (*(int *)(*(int *)(param_1 + iVar3) + *(int *)puVar1) + *(int *)puVar2 + 4);
    }
    local_20 = PTR_Grab_0038893c;
    local_24 = param_1;
    BaseElement::preDraw((ID)&local_24,PTR_s_preDraw_00382c6c);
    _glEnable(0xde1);
    iVar3 = wheel;
    self = *(ID *)(param_1 + rope);
    if (*(char *)(param_1 + wheel) != '\0') {
      iVar5 = *(int *)PTR_visible_003209d4;
      bVar6 = *(int *)(param_1 + wheelOperating) != -1;
      *(bool *)(*(int *)(param_1 + wheelHighlight) + iVar5) = bVar6;
      *(bool *)(*(int *)(param_1 + wheelImage3) + iVar5) = !bVar6;
      _glBlendFunc(1,0x303);
      _objc_msgSend(*(ID *)(param_1 + wheelImage),PTR_s_draw_003821dc);
      _glBlendFunc(0x302,0x303);
    }
    _glDisable(0xde1);
    if (self != 0) {
      _objc_msgSend(self,PTR_s_draw_003821dc);
    }
    _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
    _glEnable(0xde1);
    if (*(float *)(moveLength + param_1) <= 0.0) {
      piVar4 = &front;
    }
    else if (*(int *)(param_1 + moverDragging) == -1) {
      piVar4 = &grabMover;
    }
    else {
      piVar4 = &grabMoverHighlight;
    }
    _objc_msgSend(*(ID *)(param_1 + *piVar4),PTR_s_draw_003821dc);
    if (*(char *)(param_1 + iVar3) != '\0') {
      _objc_msgSend(*(ID *)(param_1 + wheelImage2),PTR_s_draw_003821dc);
    }
    local_28 = PTR_Grab_0038893c;
    local_2c = param_1;
    BaseElement::postDraw((ID)&local_2c,PTR_s_postDraw_00382ca0);
    _glBlendFunc(0x302,0x303);
  }
  return;
}



// ===== -[Grab drawSpider] @ 0x6c2f9 =====

/* Function Stack Size: 0x8 bytes */

void Grab::drawSpider(ID param_1,SEL param_2)

{
  if (*(char *)(param_1 + hasSpider) == '\0') {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + spider),PTR_s_draw_003821dc);
  return;
}



// ===== -[Grab setRope:] @ 0x6c32d =====

/* Function Stack Size: 0xc bytes */

void Grab::setRope_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = rope;
  _objc_msgSend(*(ID *)(param_1 + rope),PTR_s_release_00382168);
  IVar2 = _objc_msgSend(param_3,PTR_s_retain_00382158);
  *(ID *)(param_1 + iVar1) = IVar2;
  *(undefined4 *)(param_1 + radius) = 0xbf800000;
  if (*(char *)(param_1 + hasSpider) == '\0') {
    return;
  }
  *(undefined1 *)(param_1 + shouldActivate) = 1;
  return;
}



// ===== -[Grab cutTheRope] @ 0x6c3a1 =====

/* Function Stack Size: 0x8 bytes */

void Grab::cutTheRope(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  int iVar1;
  ID IVar2;
  ID IVar3;
  
  iVar1 = rope;
  op_00 = PTR_s_parts_0038335c;
  IVar3 = *(ID *)(param_1 + rope);
  IVar2 = _objc_msgSend(IVar3,PTR_s_parts_0038335c);
  op = PTR_s_count_00382254;
  IVar2 = _objc_msgSend(IVar2,PTR_s_count_00382254);
  _objc_msgSend(IVar3,PTR_s_setCut__00382c58,IVar2 - 2);
  IVar3 = *(ID *)(param_1 + iVar1);
  IVar2 = _objc_msgSend(IVar3,op_00);
  IVar2 = _objc_msgSend(IVar2,op);
  _objc_msgSend(IVar3,PTR_s_removePart__00382cbc,IVar2 - 2);
  *(undefined4 *)(param_1 + candyNumber) = 0xffffffff;
  return;
}



// ===== -[Grab setLauncher] @ 0x6c439 =====

/* Function Stack Size: 0x8 bytes */

void Grab::setLauncher(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  Mover *this;
  undefined4 extraout_s1;
  undefined8 uVar3;
  float extraout_s1_00;
  Vector VVar4;
  
  *(undefined1 *)(param_1 + launcher) = 1;
  *(undefined1 *)(param_1 + launcherIncreaseSpeed) = 1;
  iVar1 = launcherSpeed;
  *(undefined4 *)(param_1 + launcherSpeed) = 0x43020000;
  IVar2 = _objc_msgSend((ID)PTR_Mover_00388198,PTR_s_alloc_0038215c);
  uVar3 = FPToFixed(CONCAT44(extraout_s1,*(undefined4 *)(param_1 + iVar1)),0,0,3,0x20);
  IVar2 = Mover::initWithPathCapacity_MoveSpeed_RotateSpeed_
                    (IVar2,PTR_s_initWithPathCapacity_MoveSpeed_R_003832b8,100,(int)uVar3,0);
  this = (Mover *)_objc_msgSend(IVar2,PTR_s_autorelease_003822c0);
  VVar4.field0_0x0 = *(float *)(param_1 + *(int *)PTR_y_00320968);
  VVar4.field1_0x4 = extraout_s1_00;
  Mover::setPathFromString_andStart_
            (this,(ID)PTR_s_setPathFromString_andStart__003832bc,(SEL)&cf_RC30,
             *(ID *)(param_1 + *(int *)PTR_x_00320964),VVar4);
  GameObject::setMover_(param_1,PTR_s_setMover__003832c0,(ID)this);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(this,PTR_s_start_003830fc);
  return;
}



// ===== -[Grab reCalcCircle] @ 0x6c539 =====

/* Function Stack Size: 0x8 bytes */

void Grab::reCalcCircle(ID param_1,SEL param_2)

{
  FUN_0009f260(*(undefined4 *)(param_1 + *(int *)PTR_x_00320964),
               *(undefined4 *)(param_1 + *(int *)PTR_y_00320968),*(undefined4 *)(param_1 + radius),
               *(undefined4 *)(param_1 + vertexCount),*(undefined4 *)(param_1 + vertices));
  return;
}



// ===== -[Grab setRadius:] @ 0x6c59d =====

/* Function Stack Size: 0xc bytes */

void Grab::setRadius_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  u_int32_t uVar5;
  ID IVar6;
  void *pvVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  float in_r2;
  uint uVar11;
  int iVar12;
  bool bVar13;
  undefined4 extraout_s1;
  undefined1 local_2c;
  
  iVar1 = back;
  if ((*(int *)(param_1 + back) != 0) || (*(int *)(param_1 + front) != 0)) {
    FUN_0006462c(param_3,&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Grab.m",399,
                 "-[Grab setRadius:]");
  }
  iVar4 = radius;
  pfVar8 = (float *)(param_1 + radius);
  *pfVar8 = in_r2;
  puVar2 = PTR_s_createWithResID_Quad__00382348;
  if (in_r2 == -1.0) {
    uVar5 = _arc4random();
    puVar2 = PTR_s_createWithResID_Quad__00382348;
    uVar11 = uVar5 & 1 | 0xd4;
    IVar6 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,uVar11,0);
    *(ID *)(param_1 + iVar1) = IVar6;
    Image::doRestoreCutTransparency(IVar6,PTR_s_doRestoreCutTransparency_0038262c);
    iVar9 = *(int *)PTR_parentAnchor_00320954;
    local_2c = (undefined1)*(undefined4 *)PTR_DAT_00320938;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar9) = local_2c;
    iVar12 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar12) = local_2c;
    IVar6 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,uVar11,1);
    iVar4 = front;
    *(ID *)(param_1 + front) = IVar6;
    *(undefined1 *)(IVar6 + iVar9) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar12) = local_2c;
    puVar2 = PTR_s_addChild__00382194;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar1));
    BaseElement::addChild_(param_1,puVar2,*(ID *)(param_1 + iVar4));
    iVar9 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar9) = 0;
    *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar9) = 0;
  }
  else {
    IVar6 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xd6,0);
    *(ID *)(param_1 + iVar1) = IVar6;
    Image::doRestoreCutTransparency(IVar6,PTR_s_doRestoreCutTransparency_0038262c);
    iVar10 = *(int *)PTR_parentAnchor_00320954;
    local_2c = (undefined1)*(undefined4 *)PTR_DAT_00320938;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar10) = local_2c;
    iVar12 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar12) = local_2c;
    IVar6 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xd6,1);
    iVar9 = front;
    *(ID *)(param_1 + front) = IVar6;
    *(undefined1 *)(IVar6 + iVar10) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar9) + iVar12) = local_2c;
    puVar2 = PTR_s_addChild__00382194;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar1));
    BaseElement::addChild_(param_1,puVar2,*(ID *)(param_1 + iVar9));
    iVar12 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar12) = 0;
    *(undefined1 *)(*(int *)(param_1 + iVar9) + iVar12) = 0;
    *(undefined4 *)(param_1 + radiusAlpha) = 0x3ecccccd;
    *(undefined1 *)(param_1 + hideRadius) = 0;
    iVar1 = vertexCount;
    puVar2 = PTR_DAT_00320914;
    FPToFixed(CONCAT44(extraout_s1,*pfVar8),0,0,3,0x20);
    *(undefined4 *)(param_1 + vertexCount) = 0x10;
    iVar9 = 0;
    if (*puVar2 != '\0') {
      iVar9 = *(int *)(param_1 + iVar1) / 2;
    }
    if (*puVar2 != '\0') {
      *(int *)(param_1 + iVar1) = iVar9;
    }
    uVar11 = *(uint *)(param_1 + iVar1);
    bVar13 = (uVar11 & 1) != 0;
    if (bVar13) {
      uVar11 = uVar11 + 1;
    }
    if (bVar13) {
      *(uint *)(param_1 + iVar1) = uVar11;
      uVar11 = *(uint *)(param_1 + vertexCount);
      iVar1 = vertexCount;
    }
    pvVar7 = _malloc(uVar11 << 3);
    puVar3 = PTR_y_00320968;
    puVar2 = PTR_x_00320964;
    *(void **)(param_1 + vertices) = pvVar7;
    FUN_0009f260(*(undefined4 *)(param_1 + *(int *)puVar2),*(undefined4 *)(param_1 + *(int *)puVar3)
                 ,*(undefined4 *)(param_1 + iVar4),*(undefined4 *)(param_1 + iVar1),pvVar7);
  }
  puVar2 = PTR_s_createWithResID_Quad__00382348;
  if (*(char *)(param_1 + wheel) != '\0') {
    IVar6 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xa4,0);
    iVar1 = wheelImage;
    iVar12 = *(int *)PTR_parentAnchor_00320954;
    *(ID *)(param_1 + wheelImage) = IVar6;
    *(undefined1 *)(IVar6 + iVar12) = local_2c;
    iVar9 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar9) = local_2c;
    puVar3 = PTR_s_addChild__00382194;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar1));
    iVar10 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar10) = 0;
    IVar6 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xa4,1);
    iVar1 = wheelImage2;
    *(ID *)(param_1 + wheelImage2) = IVar6;
    *(undefined1 *)(IVar6 + *(int *)PTR_passTransformationsToChilds_003209bc) = 0;
    IVar6 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xa4,2);
    iVar4 = wheelHighlight;
    *(ID *)(param_1 + wheelHighlight) = IVar6;
    *(undefined1 *)(IVar6 + iVar12) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar9) = local_2c;
    _objc_msgSend(*(ID *)(param_1 + iVar1),puVar3,*(undefined4 *)(param_1 + iVar4));
    IVar6 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xa4,3);
    iVar4 = wheelImage3;
    *(ID *)(param_1 + wheelImage3) = IVar6;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar12) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar9) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar12) = local_2c;
    *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar9) = local_2c;
    _objc_msgSend(*(ID *)(param_1 + iVar1),puVar3,*(undefined4 *)(param_1 + iVar4));
    BaseElement::addChild_(param_1,puVar3,*(ID *)(param_1 + iVar1));
    *(undefined1 *)(*(int *)(param_1 + iVar1) + iVar10) = 0;
    *(undefined1 *)(param_1 + wheelDirty) = 1;
  }
  return;
}



// ===== -[Grab setMoveLength:Vertical:Offset:] @ 0x6ca41 =====

/* Function Stack Size: 0x14 bytes */

void Grab::setMoveLength_Vertical_Offset_
               (ID param_1,SEL param_2,float param_3,bool param_4,float param_5)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined *op;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  ID IVar9;
  double *pdVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  int iVar15;
  undefined4 *puVar16;
  undefined1 in_r3;
  int iVar17;
  int iVar18;
  undefined4 uVar19;
  undefined4 extraout_s1;
  undefined8 uVar20;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  double dVar21;
  double dVar22;
  undefined4 in_stack_00000000;
  
  iVar13 = moveVertical;
  iVar6 = moveLength;
  *(bool *)(param_1 + moveLength) = param_4;
  pfVar8 = (float *)(iVar6 + param_1);
  *(undefined1 *)(param_1 + iVar13) = in_r3;
  puVar14 = (undefined4 *)(moveOffset + param_1);
  *puVar14 = in_stack_00000000;
  if (0.0 < *pfVar8) {
    IVar9 = Image::createWithResID_
                      ((ID)PTR_HorizontallyTiledImage_0038819c,PTR_s_createWithResID__0038229c,0xa5)
    ;
    iVar6 = moveBackground;
    *(ID *)(param_1 + moveBackground) = IVar9;
    HorizontallyTiledImage::setTileHorizontallyLeft_Center_Right_
              (IVar9,PTR_s_setTileHorizontallyLeft_Center_R_00383360,0,2,1);
    bVar1 = *PTR_DAT_00320914;
    bVar2 = *PTR_DAT_00320944;
    bVar4 = bVar2 & bVar1;
    if (bVar4 == 0) {
      pdVar10 = (double *)&DAT_0006ce60;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar10 = (double *)&DAT_0006ce68;
      }
      dVar21 = *pdVar10;
    }
    else {
      dVar21 = DAT_0006ce58;
    }
    iVar11 = *(int *)PTR_width_00320960;
    *(float *)(*(int *)(param_1 + iVar6) + iVar11) = (float)((double)(float)param_4 + dVar21);
    dVar21 = (double)*(float *)(iVar11 + *(int *)(param_1 + iVar6)) * 0.5;
    dVar21 = (double)_round(SUB84(dVar21,0),(int)((ulonglong)dVar21 >> 0x20));
    if (bVar4 == 0) {
      dVar22 = 17.0;
      if (bVar2 != 0 || bVar1 != 0) {
        dVar22 = DAT_0006ce78;
      }
    }
    else {
      dVar22 = DAT_0006ce70;
    }
    *(float *)(*(int *)PTR_rotationCenterX_003209c4 + *(int *)(param_1 + iVar6)) =
         (float)(dVar22 - dVar21);
    if (bVar4 == 0) {
      uVar19 = 0xc1880000;
      if (bVar2 != 0 || bVar1 != 0) {
        uVar19 = DAT_0006ce84;
      }
    }
    else {
      uVar19 = DAT_0006ce80;
    }
    iVar15 = *(int *)PTR_x_00320964;
    *(undefined4 *)(*(int *)(param_1 + iVar6) + iVar15) = uVar19;
    puVar5 = PTR_s_createWithResID_Quad__00382348;
    IVar9 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xa5,3);
    iVar11 = grabMoverHighlight;
    iVar18 = *(int *)PTR_visible_003209d4;
    *(ID *)(param_1 + grabMoverHighlight) = IVar9;
    *(undefined1 *)(IVar9 + iVar18) = 0;
    uVar3 = *PTR_DAT_00320938;
    iVar12 = *(int *)PTR_parentAnchor_00320954;
    *(undefined1 *)(*(int *)(param_1 + iVar11) + iVar12) = uVar3;
    iVar17 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(*(int *)(param_1 + iVar11) + iVar17) = uVar3;
    op = PTR_s_addChild__00382194;
    BaseElement::addChild_(param_1,PTR_s_addChild__00382194,*(ID *)(param_1 + iVar11));
    IVar9 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar5,0xa5,4);
    iVar7 = grabMover;
    *(ID *)(param_1 + grabMover) = IVar9;
    *(undefined1 *)(IVar9 + iVar18) = 0;
    *(undefined1 *)(*(int *)(param_1 + iVar7) + iVar12) = uVar3;
    *(undefined1 *)(*(int *)(param_1 + iVar7) + iVar17) = uVar3;
    BaseElement::addChild_(param_1,op,*(ID *)(param_1 + iVar7));
    _objc_msgSend(*(ID *)(param_1 + iVar7),op,*(undefined4 *)(param_1 + iVar6));
    if (*(char *)(param_1 + iVar13) == '\0') {
      uVar20 = FloatVectorSub(CONCAT44(extraout_s3,*(undefined4 *)(param_1 + iVar15)),
                              CONCAT44(extraout_s1,*puVar14),2,0x20);
      *(int *)(minMoveValue + param_1) = (int)uVar20;
      uVar20 = FloatVectorSub(CONCAT44(extraout_s3,*pfVar8),
                              CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2,0x20);
      uVar20 = FloatVectorAdd(CONCAT44(extraout_s5,*(undefined4 *)(param_1 + iVar15)),uVar20,2);
      *(int *)(maxMoveValue + param_1) = (int)uVar20;
      puVar16 = (undefined4 *)(*(int *)(param_1 + iVar6) + iVar15);
      uVar20 = FloatVectorSub(CONCAT44(extraout_s3,*puVar16),
                              CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2,0x20);
      *puVar16 = (int)uVar20;
    }
    else {
      iVar13 = *(int *)PTR_rotation_003209c0;
      iVar12 = *(int *)PTR_y_00320968;
      *(undefined4 *)(*(int *)(param_1 + iVar6) + iVar13) = 0x42b40000;
      uVar20 = FloatVectorNeg(CONCAT44(extraout_s1,*puVar14),2,2);
      *(int *)(*(int *)(param_1 + iVar6) + iVar12) = (int)uVar20;
      puVar16 = (undefined4 *)(param_1 + iVar12);
      uVar20 = FloatVectorSub(CONCAT44(extraout_s3,*puVar16),
                              CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2,0x20);
      *(int *)(minMoveValue + param_1) = (int)uVar20;
      uVar20 = FloatVectorSub(CONCAT44(extraout_s3,*pfVar8),
                              CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2,0x20);
      uVar20 = FloatVectorAdd(CONCAT44(extraout_s5,*puVar16),uVar20,2);
      *(int *)(maxMoveValue + param_1) = (int)uVar20;
      *(undefined4 *)(*(int *)(param_1 + iVar7) + iVar13) = 0x42b40000;
      *(undefined4 *)(*(int *)(param_1 + iVar11) + iVar13) = 0x42b40000;
    }
    *(byte *)(*(int *)(param_1 + iVar6) + iVar17) =
         (byte)*(undefined4 *)PTR_DAT_00320988 | (byte)*(undefined4 *)PTR_DAT_003209a8;
    puVar14 = (undefined4 *)(*(int *)(param_1 + iVar6) + iVar15);
    uVar20 = FloatVectorAdd(CONCAT44(extraout_s3,*(undefined4 *)(param_1 + iVar15)),
                            CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2);
    iVar13 = *(int *)PTR_y_00320968;
    *puVar14 = (int)uVar20;
    puVar14 = (undefined4 *)(*(int *)(param_1 + iVar6) + iVar13);
    uVar20 = FloatVectorAdd(CONCAT44(extraout_s3,*(undefined4 *)(iVar13 + param_1)),
                            CONCAT44((int)((ulonglong)uVar20 >> 0x20),*puVar14),2);
    *puVar14 = (int)uVar20;
    *(undefined1 *)(*(int *)(param_1 + iVar6) + iVar18) = 0;
  }
  *(undefined4 *)(param_1 + moverDragging) = 0xffffffff;
  return;
}



// ===== -[Grab setBee] @ 0x6ce89 =====

/* Function Stack Size: 0x8 bytes */

void Grab::setBee(ID param_1,SEL param_2)

{
  byte bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  ID IVar7;
  u_int32_t uVar8;
  int iVar9;
  int iVar10;
  float extraout_s0;
  undefined4 extraout_s1;
  undefined8 uVar11;
  undefined4 extraout_s3;
  undefined4 local_24;
  undefined4 local_20;
  
  IVar7 = Image::createWithResID_Quad_
                    ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xaa,1);
  iVar6 = bee;
  puVar2 = PTR_blendingMode_003209b0;
  *(ID *)(param_1 + bee) = IVar7;
  puVar3 = PTR_s_doRestoreCutTransparency_0038262c;
  *(undefined4 *)(IVar7 + *(int *)puVar2) = 1;
  _objc_msgSend(*(ID *)(param_1 + iVar6),puVar3);
  iVar10 = *(int *)PTR_parentAnchor_00320954;
  *(char *)(*(int *)(param_1 + iVar6) + iVar10) = (char)*(undefined4 *)PTR_DAT_00320938;
  IVar7 = Image::createWithResID_((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xaa);
  bVar1 = (byte)*(undefined4 *)PTR_DAT_00320980 | (byte)*(undefined4 *)PTR_DAT_003209a8;
  *(byte *)(IVar7 + *(int *)PTR_anchor_00320948) = bVar1;
  *(byte *)(IVar7 + iVar10) = bVar1;
  Image::doRestoreCutTransparency(IVar7,puVar3);
  Animation::addAnimationDelay_Loop_First_Last_
            (IVar7,PTR_s_addAnimationDelay_Loop_First_Las_00382a14,extraout_s0,0x3cf5c28f,2,2);
  BaseElement::playTimeline_(IVar7,PTR_s_playTimeline__00382318,0);
  uVar8 = _arc4random();
  Animation::jumpTo_(IVar7,PTR_s_jumpTo__00383364,uVar8 % 3);
  puVar5 = PTR_s_addChild__00382194;
  _objc_msgSend(*(ID *)(param_1 + iVar6),PTR_s_addChild__00382194,IVar7);
  FUN_00071b90(&local_24,0xaa,0);
  puVar3 = PTR_y_00320968;
  puVar2 = PTR_width_00320960;
  uVar11 = FloatVectorNeg(CONCAT44(extraout_s1,local_24),2,2);
  *(int *)(*(int *)PTR_x_00320964 + *(int *)(param_1 + iVar6)) = (int)uVar11;
  puVar4 = PTR_rotationCenterX_003209c4;
  uVar11 = FloatVectorNeg(CONCAT44((int)((ulonglong)uVar11 >> 0x20),local_20),2,2);
  iVar10 = *(int *)puVar2;
  *(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar3) = (int)uVar11;
  uVar11 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar11 >> 0x20),
                                    *(undefined4 *)(iVar10 + *(int *)(param_1 + iVar6))),
                           0x3f0000003f000000,2,0x20);
  iVar10 = *(int *)PTR_height_0032094c;
  uVar11 = FloatVectorSub(CONCAT44(extraout_s3,local_24),uVar11,2,0x20);
  iVar9 = *(int *)PTR_rotationCenterY_003209c8;
  *(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar4) = (int)uVar11;
  puVar2 = PTR_scaleX_00320958;
  uVar11 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar11 >> 0x20),
                                    *(undefined4 *)(iVar10 + *(int *)(param_1 + iVar6))),
                           0x3f0000003f000000,2,0x20);
  uVar11 = FloatVectorSub(CONCAT44(extraout_s3,local_20),uVar11,2,0x20);
  iVar10 = *(int *)PTR_scaleY_0032095c;
  *(int *)(*(int *)(param_1 + iVar6) + iVar9) = (int)uVar11;
  *(undefined4 *)(*(int *)(param_1 + iVar6) + iVar10) = 0x3f44ec4f;
  *(undefined4 *)(*(int *)(param_1 + iVar6) + *(int *)puVar2) = 0x3f44ec4f;
  BaseElement::addChild_(param_1,puVar5,*(ID *)(param_1 + iVar6));
  return;
}



// ===== -[Grab setSpider:] @ 0x6d0ed =====

/* Function Stack Size: 0xc bytes */

void Grab::setSpider_(ID param_1,SEL param_2,bool param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar6 = shouldActivate;
  iVar4 = hasSpider;
  *(char *)(param_1 + hasSpider) = (char)param_3;
  *(undefined1 *)(param_1 + iVar6) = 0;
  *(undefined1 *)(param_1 + spiderActive) = 0;
  if (*(char *)(param_1 + iVar4) == '\0') {
    return;
  }
  IVar5 = Image::createWithResID_((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xa6);
  iVar4 = spider;
  *(ID *)(param_1 + spider) = IVar5;
  Image::doRestoreCutTransparency(IVar5,PTR_s_doRestoreCutTransparency_0038262c);
  puVar1 = PTR_x_00320964;
  *(char *)(*(int *)(param_1 + iVar4) + *(int *)PTR_anchor_00320948) =
       (char)*(undefined4 *)PTR_DAT_00320938;
  puVar3 = PTR_visible_003209d4;
  puVar2 = PTR_y_00320968;
  *(undefined4 *)(*(int *)puVar1 + *(int *)(param_1 + iVar4)) =
       *(undefined4 *)(param_1 + *(int *)puVar1);
  iVar6 = *(int *)puVar3;
  uVar7 = *(undefined4 *)(param_1 + *(int *)puVar2);
  *(undefined4 *)(*(int *)puVar2 + *(int *)(param_1 + iVar4)) = uVar7;
  *(undefined1 *)(*(int *)(param_1 + iVar4) + iVar6) = 0;
  puVar1 = PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc;
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc,uVar7,0,
                0x3d4ccccd,0,0,6);
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_setDelay_atIndex_forAnimation__00383368,0x3ecccccd,5,
                0);
  _objc_msgSend(*(ID *)(param_1 + iVar4),puVar1,1,0x3dcccccd,1,7,10);
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_switchToAnimation_atEndOfAnimati_00382a6c,1,0,
                0x3d4ccccd);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_addChild__00382194,*(undefined4 *)(param_1 + iVar4));
  return;
}



// ===== -[Grab destroyRope] @ 0x6d289 =====

/* Function Stack Size: 0x8 bytes */

void Grab::destroyRope(ID param_1,SEL param_2)

{
  int iVar1;
  
  iVar1 = rope;
  _objc_msgSend(*(ID *)(param_1 + rope),PTR_s_release_00382168);
  *(undefined4 *)(param_1 + iVar1) = 0;
  return;
}



// ===== -[Grab dealloc] @ 0x6d2b5 =====

/* Function Stack Size: 0x8 bytes */

void Grab::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  if (*(void **)(param_1 + vertices) != (void *)0x0) {
    _free(*(void **)(param_1 + vertices));
  }
  destroyRope(param_1,PTR_s_destroyRope_00382b0c);
  local_10 = PTR_Grab_0038893c;
  local_14 = param_1;
  GameObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Grab setScale:] @ 0x6d30d =====

/* Function Stack Size: 0xc bytes */

void Grab::setScale_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined4 in_r2;
  int iVar3;
  int iVar4;
  
  iVar2 = back;
  puVar1 = PTR_scaleX_00320958;
  iVar4 = *(int *)PTR_scaleY_0032095c;
  *(undefined4 *)(*(int *)(param_1 + back) + iVar4) = in_r2;
  iVar3 = *(int *)puVar1;
  *(undefined4 *)(*(int *)(param_1 + iVar2) + iVar3) = in_r2;
  iVar2 = front;
  *(undefined4 *)(*(int *)(param_1 + front) + iVar4) = in_r2;
  *(undefined4 *)(*(int *)(param_1 + iVar2) + iVar3) = in_r2;
  return;
}



// ===== -[Grab minScale] @ 0x6d369 =====

/* Function Stack Size: 0x8 bytes */

float Grab::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Grab maxScale] @ 0x6d371 =====

/* Function Stack Size: 0x8 bytes */

float Grab::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Grab collisionRadius] @ 0x6d379 =====

/* Function Stack Size: 0x8 bytes */

float Grab::collisionRadius(ID param_1,SEL param_2)

{
  float fVar1;
  
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar1 = 10.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar1 = 20.0;
    }
  }
  else {
    fVar1 = DAT_0006d3b4;
  }
  return fVar1;
}



// ===== -[Grab bindPoint] @ 0x6d3b9 =====

/* Function Stack Size: 0x8 bytes */

Vector Grab::bindPoint(ID param_1,SEL param_2)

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



// ===== -[Grab setBindPoint:] @ 0x6d3d9 =====

/* Function Stack Size: 0x10 bytes */

void Grab::setBindPoint_(ID param_1,SEL param_2,Vector param_3)

{
  SEL in_r2;
  
  BaseElement::setPosition_((BaseElement *)param_1,(ID)PTR_s_setPosition__003827c8,in_r2,param_3);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_reCalcCircle_00382b08);
  return;
}



// ===== -[Grab willBind] @ 0x6d409 =====

/* Function Stack Size: 0x8 bytes */

void Grab::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Grab didMoveToOtherSide] @ 0x6d41d =====

/* Function Stack Size: 0x8 bytes */

void Grab::didMoveToOtherSide(ID param_1,SEL param_2)

{
  ID self;
  undefined4 local_14;
  undefined4 local_10;
  
  if (((*(int *)(param_1 + candyNumber) != -1) && (self = *(ID *)(param_1 + rope), self != 0)) &&
     (*(int *)(self + *(int *)PTR_cut_00320b14) == -1)) {
    if (param_1 == 0) {
      local_10 = 0;
      local_14 = 0;
    }
    else {
      BaseElement::position((ID)&local_14,(SEL)param_1);
    }
    _objc_msgSend(self,PTR_s_moveAnchor__0038336c,local_14,local_10);
  }
  return;
}



// ===== -[Grab isDrawnByTransporter] @ 0x6d499 =====

/* Function Stack Size: 0x8 bytes */

bool Grab::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Grab positionOnTransporter] @ 0x6d4a9 =====

/* Function Stack Size: 0x8 bytes */

float Grab::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Grab setPositionOnTransporter:] @ 0x6d4b9 =====

/* Function Stack Size: 0xc bytes */

void Grab::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



