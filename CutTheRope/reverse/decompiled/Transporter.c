// Cut the Rope 2.6 (iOS) -[ Transporter ] decompiled by Ghidra

// ===== -[Transporter initWithId:x:y:width:length:rotation:velocity:manual:] @ 0xe5621 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[Transporter isManual] @ 0xe5dc1 =====

/* Function Stack Size: 0x8 bytes */

bool Transporter::isManual(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + manual);
}



// ===== -[Transporter isActive] @ 0xe5dd1 =====

/* Function Stack Size: 0x8 bytes */

bool Transporter::isActive(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + active);
}



// ===== -[Transporter draw] @ 0xe5de1 =====

/* Function Stack Size: 0x8 bytes */

void Transporter::draw(ID param_1,SEL param_2)

{
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[Transporter drawWithBoundObjects] @ 0xe5e11 =====

/* Function Stack Size: 0x8 bytes */

void Transporter::drawWithBoundObjects(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  ID self;
  ID IVar1;
  ID self_00;
  int iVar2;
  uint uVar3;
  undefined4 local_8c;
  undefined4 local_88;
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
  
  op_00 = PTR_s_draw_003821dc;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  draw(param_1,PTR_s_draw_003821dc);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + boundObjects);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_02 = PTR_s_position_003827e8;
  op_01 = PTR_s_setPosition__003827c8;
  if (IVar1 != 0) {
    iVar2 = *local_7c;
    do {
      uVar3 = 0;
      do {
        if (*local_7c != iVar2) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_80 + uVar3 * 4);
        if (self_00 == 0) {
          local_88 = 0;
          local_8c = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_8c,self_00,op_02);
        }
        _objc_msgSend(self_00,op_00);
        _objc_msgSend(self_00,op_01,local_8c,local_88);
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



// ===== -[Transporter update:] @ 0xe5f29 =====

/* Function Stack Size: 0xc bytes */

void Transporter::update_(ID param_1,SEL param_2,float param_3)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *op;
  undefined *op_00;
  int iVar7;
  int iVar8;
  u_int32_t uVar9;
  ID self;
  ID IVar10;
  double *pdVar11;
  float in_r2;
  uint uVar12;
  int iVar13;
  float *pfVar14;
  ID self_00;
  bool bVar15;
  uint in_fpscr;
  uint uVar16;
  uint uVar17;
  float fVar18;
  float fVar19;
  undefined4 in_s1;
  undefined8 uVar20;
  undefined4 extraout_s1;
  undefined8 extraout_d0;
  Vector extraout_d0_00;
  float extraout_s1_00;
  Vector extraout_d0_01;
  Vector VVar21;
  Vector extraout_d0_02;
  Vector extraout_d0_03;
  undefined8 in_d1;
  undefined4 extraout_s3;
  undefined8 uVar22;
  undefined8 unaff_d12;
  double dVar23;
  double dVar24;
  undefined4 uVar25;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  float local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  int iStack_b0;
  int *local_ac;
  undefined4 uStack_a8;
  undefined4 local_a4;
  int iStack_a0;
  int *piStack_9c;
  undefined4 uStack_98;
  undefined1 auStack_94 [64];
  int local_54;
  
  iVar13 = manual;
  puVar4 = PTR_s_moveBoundObjects__003844c4;
  uVar25 = (undefined4)((ulonglong)in_d1 >> 0x20);
  local_54 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(char *)(param_1 + manual) == '\0') {
    uVar20 = FloatVectorMult(CONCAT44(in_s1,*(undefined4 *)(velocity + param_1)),
                             CONCAT44(in_r2,in_r2),2,0x20);
    *(float *)(deltaOffset + param_1) = (float)uVar20;
    moveBoundObjects_(param_1,puVar4,(float)uVar20);
    in_s1 = extraout_s1;
    uVar25 = extraout_s3;
  }
  iVar7 = active;
  puVar5 = PTR_DAT_00320944;
  puVar4 = PTR_DAT_00320914;
  pfVar14 = (float *)(param_1 + deltaOffset);
  uVar20 = FloatVectorAbsolute(CONCAT44(in_s1,*pfVar14),4);
  fVar18 = (float)uVar20;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar19 = 1.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar19 = 2.0;
    }
  }
  else {
    fVar19 = 4.0;
  }
  uVar12 = in_fpscr & 0xfffffff | (uint)(fVar18 < fVar19) << 0x1f | (uint)(fVar18 == fVar19) << 0x1e
  ;
  uVar16 = uVar12 | (uint)(NAN(fVar18) || NAN(fVar19)) << 0x1c;
  bVar3 = (byte)(uVar12 >> 0x18);
  *(bool *)(param_1 + active) =
       !(bool)(bVar3 >> 6 & 1) && bVar3 >> 7 == ((byte)(uVar16 >> 0x1c) & 1);
  iVar8 = offsetCounter;
  bVar15 = *(char *)(param_1 + iVar13) != '\0';
  cVar2 = '\0';
  if (bVar15) {
    cVar2 = *(char *)(param_1 + iVar7);
  }
  if (bVar15 && cVar2 != '\0') {
    uVar20 = FloatVectorAbsolute(CONCAT44((int)((ulonglong)uVar20 >> 0x20),*pfVar14),4);
    uVar20 = FloatVectorAdd(uVar20,CONCAT44(uVar25,*(float *)(param_1 + offsetCounter)),2);
    fVar18 = 15.0;
    fVar19 = (float)uVar20;
    *(float *)(param_1 + offsetCounter) = fVar19;
    puVar6 = PTR_CTRSoundMgr_00387f70;
    if (*puVar4 != '\0' || *puVar5 != '\0') {
      fVar18 = 30.0;
    }
    uVar12 = in_fpscr & 0xfffffff | (uint)(fVar19 < fVar18) << 0x1f;
    uVar16 = uVar12 | (uint)(NAN(fVar19) || NAN(fVar18)) << 0x1c;
    if ((byte)(uVar12 >> 0x1f) == ((byte)(uVar16 >> 0x1c) & 1)) {
      uVar9 = _arc4random();
      CTRSoundMgr::playSound_
                ((ID)puVar6,PTR_s_playSound__00382698,*(int *)(&DAT_003173e0 + (uVar9 & 3) * 4));
      *(undefined4 *)(param_1 + iVar8) = 0;
      uVar20 = extraout_d0;
    }
  }
  if ((*(char *)(param_1 + iVar13) != '\0') && (*(int *)(param_1 + movingFinger) == -1)) {
    uVar20 = CONCAT44((int)((ulonglong)uVar20 >> 0x20),*pfVar14);
    uVar22 = FloatVectorAbsolute(uVar20,4);
    fVar18 = (float)uVar22;
    if ((*puVar5 & *puVar4) == 0) {
      fVar19 = 1.0;
      if (*puVar5 != 0 || *puVar4 != 0) {
        fVar19 = 2.0;
      }
    }
    else {
      fVar19 = 4.0;
    }
    uVar12 = uVar16 & 0xfffffff | (uint)(fVar18 < fVar19) << 0x1f | (uint)(fVar18 == fVar19) << 0x1e
    ;
    uVar16 = uVar12 | (uint)(NAN(fVar18) || NAN(fVar19)) << 0x1c;
    bVar3 = (byte)(uVar12 >> 0x18);
    if ((bool)(bVar3 >> 6 & 1) || bVar3 >> 7 != ((byte)(uVar16 >> 0x1c) & 1)) {
      *pfVar14 = 0.0;
      if (*(char *)(param_1 + needsAlignment) == '\0') {
        startAlignmentIfNeeded(param_1,PTR_s_startAlignmentIfNeeded_003844c8);
      }
    }
    else {
      uVar20 = FloatVectorMult(uVar20,0x3f4000003f400000,2,0x20);
      *pfVar14 = (float)uVar20;
      if (*(char *)(param_1 + iVar7) != '\0') {
        moveBoundObjects_(param_1,PTR_s_moveBoundObjects__003844c4,(float)uVar20);
      }
    }
  }
  puVar6 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_b0 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_ac = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_a8 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_a4 = 0;
  local_b4 = 0;
  self = *(ID *)(param_1 + boundObjects);
  uVar25 = 0x10;
  iStack_a0 = iStack_b0;
  piStack_9c = local_ac;
  uStack_98 = uStack_a8;
  IVar10 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_b4,auStack_94,
                         0x10);
  op_00 = PTR_s_setBindPoint__003844d4;
  op = PTR_s_bindPoint_00382ac0;
  fVar18 = DAT_000e6390;
  VVar21 = extraout_d0_00;
  if (IVar10 != 0) {
    iVar13 = *local_ac;
    uVar20 = CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),DAT_000e6394);
    do {
      uVar12 = 0;
      do {
        if (*local_ac != iVar13) {
          VVar21.field0_0x0 = (float)_objc_enumerationMutation(self);
          VVar21.field1_0x4 = extraout_s1_00;
        }
        self_00 = *(ID *)(iStack_b0 + uVar12 * 4);
        if (self_00 == 0) {
          local_c0 = 0;
          local_c4 = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_c4,self_00,op);
          VVar21 = extraout_d0_01;
        }
        if (param_1 == 0) {
          VVar21.field0_0x0 = 0.0;
          VVar21.field1_0x4 = 0.0;
          local_b8 = 0;
          local_bc = 0.0;
        }
        else {
          uVar25 = local_c0;
          VVar21 = vecToLocalSpace_((ID)&local_bc,(SEL)param_1,VVar21);
          VVar21.field0_0x0 = local_bc;
        }
        uVar22 = FloatVectorAbsolute(VVar21,4);
        fVar19 = (float)uVar22;
        uVar17 = uVar16 & 0xfffffff;
        uVar1 = uVar17 | (uint)(fVar19 < fVar18) << 0x1f | (uint)(fVar19 == fVar18) << 0x1e;
        uVar16 = uVar1 | (uint)(NAN(fVar19) || NAN(fVar18)) << 0x1c;
        bVar3 = (byte)(uVar1 >> 0x18);
        if (!(bool)(bVar3 >> 6 & 1) && bVar3 >> 7 == ((byte)(uVar16 >> 0x1c) & 1)) {
          FloatVectorMult(VVar21,uVar20,2,0x20);
          local_bc = 0.0;
          if (param_1 == 0) {
            local_c8 = 0;
            local_cc = 0;
            uVar16 = uVar17;
          }
          else {
            uVar25 = local_b8;
            vecToWorldSpace_((ID)&local_cc,(SEL)param_1,(Vector)0x0);
            uVar16 = uVar17;
          }
          _objc_msgSend(self_00,op_00,local_cc,local_c8,uVar25);
          VVar21 = extraout_d0_02;
        }
        uVar12 = uVar12 + 1;
      } while (uVar12 < IVar10);
      uVar25 = 0x10;
      IVar10 = _objc_msgSend(self,puVar6,&local_b4,auStack_94,0x10);
      VVar21 = extraout_d0_03;
    } while (IVar10 != 0);
  }
  distributeObjects_(param_1,PTR_s_distributeObjects__003844d8,VVar21.field0_0x0);
  iVar13 = needsAlignment;
  if (*(char *)(param_1 + needsAlignment) != '\0') {
    if ((*puVar5 & *puVar4) == 0) {
      pdVar11 = (double *)&DAT_000e6380;
      if (*puVar5 != 0 || *puVar4 != 0) {
        pdVar11 = (double *)&DAT_000e6388;
      }
      dVar23 = *pdVar11;
    }
    else {
      dVar23 = DAT_000e6378;
    }
    dVar24 = (double)VectorSignedToFloat(*(undefined4 *)(alignmentSign + param_1),
                                         (byte)(uVar16 >> 0x16) & 3);
    moveBoundObjects_(param_1,PTR_s_moveBoundObjects__003844c4,
                      (float)((double)in_r2 * dVar23 * dVar24));
    *(undefined1 *)(param_1 + iVar13) = 0;
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_54) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Transporter touchDownX:Y:Index:] @ 0xe6399 =====

/* Function Stack Size: 0x14 bytes */

bool Transporter::touchDownX_Y_Index_
               (ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  int iVar1;
  bool bVar2;
  float in_r3;
  Vector VVar3;
  undefined8 in_d1;
  undefined4 uVar5;
  undefined4 extraout_s3;
  undefined8 uVar4;
  undefined8 uVar6;
  undefined4 in_stack_00000000;
  float local_20;
  float local_1c;
  
  iVar1 = movingFinger;
  uVar5 = (undefined4)((ulonglong)in_d1 >> 0x20);
  if ((*(char *)(param_1 + manual) == '\0') || (*(int *)(param_1 + movingFinger) != -1)) {
    return 0;
  }
  if (param_1 == 0) {
    local_1c = 0.0;
    local_20 = 0.0;
  }
  else {
    VVar3.field1_0x4 = in_r3;
    VVar3.field0_0x0 = in_r3;
    vecToLocalSpace_((ID)&local_20,(SEL)param_1,VVar3);
    uVar5 = extraout_s3;
  }
  uVar4 = CONCAT44(uVar5,*(undefined4 *)(*(int *)PTR_width_00320960 + param_1));
  uVar6 = FloatVectorMult(uVar4,0xbf000000bf000000,2,0x20);
  if ((float)uVar6 <= local_20) {
    uVar4 = FloatVectorMult(uVar4,0x3f0000003f000000,2,0x20);
    bVar2 = 0;
    if ((float)uVar4 < local_20) goto LAB_000e64b6;
    if (0.0 <= local_1c) {
      bVar2 = 0;
      if (local_1c <= *(float *)(*(int *)PTR_height_0032094c + param_1)) {
        *(undefined4 *)(param_1 + iVar1) = in_stack_00000000;
        iVar1 = prevPos;
        *(float *)(param_1 + prevPos) = local_20;
        *(float *)(iVar1 + param_1 + 4) = local_1c;
        *(undefined4 *)(param_1 + deltaOffset) = 0;
        uVar4 = _CACurrentMediaTime();
        iVar1 = _activeSetTime;
        *(int *)(param_1 + _activeSetTime) = (int)uVar4;
        *(int *)(param_1 + iVar1 + 4) = (int)((ulonglong)uVar4 >> 0x20);
        bVar2 = 1;
      }
      goto LAB_000e64b6;
    }
  }
  bVar2 = 0;
LAB_000e64b6:
  *(undefined1 *)(param_1 + needsAlignment) = 0;
  *(undefined1 *)(param_1 + firstTouch) = 1;
  return bVar2;
}



// ===== -[Transporter touchMoveX:Y:Index:] @ 0xe64dd =====

/* Function Stack Size: 0x14 bytes */

bool Transporter::touchMoveX_Y_Index_
               (ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  int iVar1;
  int iVar2;
  float in_r3;
  Vector VVar3;
  undefined8 uVar4;
  undefined4 extraout_s3;
  int in_stack_00000000;
  undefined4 local_18;
  undefined4 local_14;
  
  if ((*(char *)(param_1 + manual) == '\0') ||
     (VVar3.field1_0x4 = in_r3, VVar3.field0_0x0 = in_r3,
     VVar3 = vecToLocalSpace_((ID)&local_18,(SEL)param_1,VVar3), iVar1 = prevPos,
     *(int *)(param_1 + movingFinger) != in_stack_00000000)) {
    return 0;
  }
  iVar2 = param_1 + prevPos;
  uVar4 = FloatVectorSub(CONCAT44(extraout_s3,*(undefined4 *)(iVar2 + 4)),
                         CONCAT44(VVar3.field1_0x4,local_14),2,0x20);
  *(float *)(param_1 + deltaOffset) = (float)uVar4;
  *(undefined4 *)(param_1 + iVar1) = local_18;
  *(undefined4 *)(iVar2 + 4) = local_14;
  moveBoundObjects_(param_1,PTR_s_moveBoundObjects__003844c4,(float)uVar4);
  return 1;
}



// ===== -[Transporter touchUpX:Y:Index:] @ 0xe6589 =====

/* Function Stack Size: 0x14 bytes */

bool Transporter::touchUpX_Y_Index_(ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  float fVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  bool bVar5;
  float in_r3;
  Vector VVar6;
  undefined8 uVar7;
  undefined8 in_d1;
  undefined4 uVar9;
  undefined4 extraout_s3;
  undefined8 uVar8;
  int in_stack_00000000;
  undefined4 local_14;
  undefined4 local_10;
  
  uVar9 = (undefined4)((ulonglong)in_d1 >> 0x20);
  if ((*(char *)(param_1 + manual) == '\0') ||
     (*(int *)(param_1 + movingFinger) != in_stack_00000000)) {
    bVar5 = 0;
  }
  else {
    *(undefined4 *)(param_1 + movingFinger) = 0xffffffff;
    if (param_1 == 0) {
      uVar7 = 0;
      local_10 = 0;
      local_14 = 0;
    }
    else {
      VVar6.field1_0x4 = in_r3;
      VVar6.field0_0x0 = in_r3;
      VVar6 = vecToLocalSpace_((ID)&local_14,(SEL)param_1,VVar6);
      uVar7 = CONCAT44(VVar6.field1_0x4,local_10);
      uVar9 = extraout_s3;
    }
    iVar4 = deltaOffset;
    puVar3 = PTR_DAT_00320944;
    puVar2 = PTR_DAT_00320914;
    uVar7 = FloatVectorSub(CONCAT44(uVar9,*(undefined4 *)(prevPos + param_1 + 4)),uVar7,2,0x20);
    uVar8 = FloatVectorAbsolute(uVar7,4);
    *(int *)(param_1 + deltaOffset) = (int)uVar7;
    if ((*puVar3 & *puVar2) == 0) {
      fVar1 = 1.0;
      if (*puVar3 != 0 || *puVar2 != 0) {
        fVar1 = 2.0;
      }
    }
    else {
      fVar1 = 4.0;
    }
    if (((float)uVar8 <= fVar1) &&
       (*(undefined4 *)(param_1 + iVar4) = 0, *(char *)(param_1 + needsAlignment) == '\0')) {
      startAlignmentIfNeeded(param_1,PTR_s_startAlignmentIfNeeded_003844c8);
    }
    bVar5 = 1;
  }
  return bVar5;
}



// ===== -[Transporter collidesWithCircle:radius:] @ 0xe6699 =====

/* Function Stack Size: 0x14 bytes */

bool Transporter::collidesWithCircle_radius_(ID param_1,SEL param_2,Vector param_3,float param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 unaff_d8;
  float in_stack_00000000;
  float local_1c;
  float local_18;
  
  uVar2 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),in_stack_00000000);
  if (param_1 == 0) {
    local_1c = 0.0;
    local_18 = 0.0;
  }
  else {
    vecToLocalSpace_((ID)&local_1c,(SEL)param_1,param_3);
  }
  if ((((*(float *)(*(int *)PTR_width_00320960 + param_1) * -0.5 - in_stack_00000000 <= local_1c) &&
       (local_1c <= in_stack_00000000 + *(float *)(*(int *)PTR_width_00320960 + param_1) * 0.5)) &&
      (uVar1 = FloatVectorNeg(uVar2,2,2), (float)uVar1 <= local_18)) &&
     (uVar2 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar1 >> 0x20),
                                      *(undefined4 *)(*(int *)PTR_height_0032094c + param_1)),uVar2,
                             2), local_18 <= (float)uVar2)) {
    return 1;
  }
  return 0;
}



// ===== -[Transporter vecToLocalSpace:] @ 0xe6769 =====

/* Function Stack Size: 0x10 bytes */

Vector Transporter::vecToLocalSpace_(ID param_1,SEL param_2,Vector param_3)

{
  undefined4 in_r3;
  undefined8 uVar1;
  float extraout_s1;
  Vector VVar2;
  undefined8 in_d1;
  undefined8 uVar3;
  undefined4 in_s5;
  undefined4 in_stack_00000000;
  
  uVar1 = FloatVectorSub(CONCAT44(param_3.field1_0x4,in_stack_00000000),
                         CONCAT44(in_s5,*(undefined4 *)(param_2 + *(int *)PTR_y_00320968)),2,0x20);
  uVar3 = FloatVectorSub(CONCAT44(in_r3,in_r3),
                         CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                  *(undefined4 *)(param_2 + *(int *)PTR_x_00320964)),2,0x20);
  VVar2.field0_0x0 =
       (float)FUN_0007b57c(param_1,(int)uVar3,(int)uVar1,
                           SUB84(DAT_000e67e8 - (double)*(float *)(param_2 + rotationRads),0),
                           (int)((ulonglong)
                                 (DAT_000e67e8 - (double)*(float *)(param_2 + rotationRads)) >> 0x20
                                ));
  VVar2.field1_0x4 = extraout_s1;
  return VVar2;
}



// ===== -[Transporter vecToWorldSpace:] @ 0xe67f1 =====

/* Function Stack Size: 0x10 bytes */

Vector Transporter::vecToWorldSpace_(ID param_1,SEL param_2,Vector param_3)

{
  undefined4 extraout_s1;
  Vector VVar1;
  undefined4 extraout_s3;
  undefined8 uVar2;
  undefined4 extraout_s5;
  undefined4 extraout_s7;
  undefined4 local_1c;
  undefined4 local_18;
  
  FUN_0007b57c(&local_1c);
  VVar1 = (Vector)FloatVectorAdd(CONCAT44(extraout_s1,local_1c),
                                 CONCAT44(extraout_s5,
                                          *(undefined4 *)(param_2 + *(int *)PTR_x_00320964)),2);
  uVar2 = FloatVectorAdd(CONCAT44(extraout_s3,local_18),
                         CONCAT44(extraout_s7,*(undefined4 *)(param_2 + *(int *)PTR_y_00320968)),2);
  *(float *)param_1 = VVar1.field0_0x0;
  *(int *)(param_1 + 4) = (int)uVar2;
  return VVar1;
}



// ===== -[Transporter bindObject:] @ 0xe6881 =====

/* WARNING: Removing unreachable block (ram,0x000e69ce) */
/* Function Stack Size: 0xc bytes */

void Transporter::bindObject_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  ID IVar3;
  float fVar4;
  Vector extraout_d0;
  Vector extraout_d0_00;
  Vector extraout_d0_01;
  undefined8 uVar5;
  Vector VVar6;
  undefined8 unaff_d8;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  iVar2 = boundObjects;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + boundObjects),PTR_s_getObjectIndex__00382abc);
  if (IVar3 == 0xffffffff) {
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_addObject__00382160,param_3);
    puVar1 = PTR_s_willBind_003844dc;
    IVar3 = _objc_msgSend(param_3,PTR_s_respondsToSelector__00382ad8,PTR_s_willBind_003844dc);
    VVar6 = extraout_d0;
    if ((IVar3 & 0xff) != 0) {
      _objc_msgSend(param_3,puVar1);
      VVar6 = extraout_d0_00;
    }
    if (param_3 == 0) {
      local_4c = 0;
      local_50 = 0;
    }
    else {
      _objc_msgSend_stret((undefined *)&local_50,param_3,PTR_s_bindPoint_00382ac0);
      VVar6 = extraout_d0_01;
    }
    if (param_1 == 0) {
      local_44 = 0;
      local_48 = 0;
    }
    else {
      vecToLocalSpace_((ID)&local_48,(SEL)param_1,VVar6);
    }
    puVar1 = PTR_s_setPositionOnTransporter__003844e0;
    _objc_msgSend(param_3,PTR_s_setPositionOnTransporter__003844e0,local_44);
    op = PTR_s_positionOnTransporter_003844e4;
    _objc_msgSend(param_3,PTR_s_positionOnTransporter_003844e4);
    uVar5 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                     *(undefined4 *)(param_1 + *(int *)PTR_height_0032094c));
    FloatVectorMult(uVar5,0x3f0000003f000000,2,0x20);
    IVar3 = _objc_msgSend(param_3,op);
    uVar5 = FloatVectorSub(uVar5,CONCAT44(IVar3,IVar3),2,0x20);
    if ((float)uVar5 < 0.0) {
      _objc_msgSend(param_3,puVar1,*(undefined4 *)(transitionDist + param_1));
      fVar4 = (float)_objc_msgSend(param_3,op);
      if (param_1 == 0) {
        local_54 = 0;
        local_58 = 0;
      }
      else {
        VVar6.field1_0x4 = fVar4;
        VVar6.field0_0x0 = fVar4;
        vecToWorldSpace_((ID)&local_58,(SEL)param_1,VVar6);
      }
      _objc_msgSend(param_3,PTR_s_setBindPoint__003844d4,local_58,local_54);
    }
    *(undefined1 *)(param_1 + objectsDistributed) = 0;
  }
  return;
}



// ===== -[Transporter dealloc] @ 0xe6a7d =====

/* Function Stack Size: 0x8 bytes */

void Transporter::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID local_1c;
  undefined *local_18;
  
  iVar1 = boundObjects;
  _objc_msgSend(*(ID *)(param_1 + boundObjects),PTR_s_removeAllObjects_00382918);
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + transporterPlate),op);
  local_18 = PTR_Transporter_00388bc4;
  local_1c = param_1;
  GameObject::dealloc((ID)&local_1c,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Transporter moveBoundObjects:] @ 0xe6af1 =====

/* Function Stack Size: 0xc bytes */

void Transporter::moveBoundObjects_(ID param_1,SEL param_2,float param_3)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *puVar4;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar5;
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
  int iVar6;
  ID IVar7;
  float *pfVar8;
  undefined4 *puVar9;
  int iVar10;
  ID IVar11;
  ID IVar12;
  float fVar13;
  undefined4 in_r2;
  ID self;
  uint uVar14;
  Vector extraout_d0;
  float extraout_s1;
  Vector extraout_d0_00;
  undefined8 uVar15;
  undefined4 extraout_s1_00;
  Vector VVar16;
  Vector extraout_d0_01;
  Vector extraout_d0_02;
  Vector extraout_d0_03;
  Vector extraout_d0_04;
  Vector extraout_d0_05;
  Vector extraout_d0_06;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 unaff_d11;
  uint local_fc;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined1 local_cc [4];
  float local_c8;
  undefined8 local_c4;
  undefined8 local_bc;
  undefined8 local_b4;
  undefined8 uStack_ac;
  undefined1 auStack_a4 [64];
  int local_64;
  
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  _objc_msgSend(*(ID *)(param_1 + transporterPlate),PTR_s_move__003844e8,param_3);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_b4 = 0;
  uStack_ac = 0;
  local_c4 = 0;
  local_bc = 0;
  IVar7 = *(ID *)(param_1 + boundObjects);
  local_fc = _objc_msgSend(IVar7,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_c4,
                           auStack_a4,0x10);
  iVar6 = objectsDistributed;
  op_12 = PTR_s_didMoveToOtherSide_003844f4;
  op_11 = PTR_s_destroyRopesForCandy_except__003844f0;
  op_10 = PTR_s_minScale_003844ec;
  op_09 = PTR_s_positionOnTransporter_003844e4;
  op_08 = PTR_s_setPositionOnTransporter__003844e0;
  op_07 = PTR_s_setBindPoint__003844d4;
  op_06 = PTR_s_maxScale_00383518;
  op_05 = PTR_s_respondsToSelector__00382ad8;
  op_04 = PTR_s_isMemberOfClass__00382ad0;
  op_03 = PTR_s_collisionRadius_00382ac4;
  op_02 = PTR_s_bindPoint_00382ac0;
  puVar5 = PTR_s_playSound__00382698;
  op_01 = PTR_s_setScale__003824c8;
  op_00 = PTR_s_class_00382398;
  puVar4 = PTR_s_delegate_0038223c;
  puVar3 = PTR_rope_00320ba8;
  puVar2 = PTR_candyNumber_00320b70;
  if (local_fc != 0) {
    pfVar8 = (float *)(transitionDist + param_1);
    puVar9 = (undefined4 *)(*(int *)PTR_height_0032094c + param_1);
    iVar10 = *(int *)local_bc;
    VVar16 = extraout_d0;
    do {
      uVar14 = 0;
      do {
        if (*(int *)local_bc != iVar10) {
          VVar16.field0_0x0 = (float)_objc_enumerationMutation(IVar7);
          VVar16.field1_0x4 = extraout_s1;
        }
        self = *(ID *)(local_c4._4_4_ + uVar14 * 4);
        if (self == 0) {
          local_d0 = 0;
          local_d4 = 0;
        }
        else {
          _objc_msgSend_stret((undefined *)&local_d4,self,op_02);
          VVar16 = extraout_d0_00;
        }
        vecToLocalSpace_((ID)local_cc,(SEL)param_1,VVar16);
        IVar11 = _objc_msgSend(self,op_09);
        uVar15 = FloatVectorSub(CONCAT44(IVar11,IVar11),CONCAT44(in_r2,in_r2),2,0x20);
        _objc_msgSend(self,op_08,(int)uVar15);
        _objc_msgSend(self,op_09);
        uVar15 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),*puVar9);
        FloatVectorMult(uVar15,0x3f0000003f000000,2,0x20);
        IVar11 = _objc_msgSend(self,op_09);
        uVar18 = FloatVectorSub(uVar15,CONCAT44(IVar11,IVar11),2,0x20);
        uVar15 = CONCAT44(extraout_s1_00,*pfVar8);
        bVar1 = *pfVar8 <= (float)uVar18;
        if (!bVar1) {
          uVar15 = FloatVectorAdd(uVar15,uVar15,2);
          uVar18 = FloatVectorSub(uVar15,uVar18,2,0x20);
          uVar15 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar18 >> 0x20),*puVar9),uVar18,2,0x20);
          _objc_msgSend(self,op_08,(int)uVar15);
          *(undefined1 *)(param_1 + iVar6) = 0;
          CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,puVar5,0x6a);
        }
        IVar11 = _objc_msgSend(self,op_03);
        IVar12 = _objc_msgSend(self,op_06);
        unaff_d11 = FloatVectorMult(CONCAT44(IVar11,IVar11),CONCAT44(IVar12,IVar12),2,0x20);
        IVar11 = _objc_msgSend(self,op_06);
        if ((float)unaff_d11 <= (float)uVar18) {
          _objc_msgSend(self,op_01);
          fVar13 = (float)_objc_msgSend(self,op_09);
          local_c8 = fVar13;
          vecToWorldSpace_((ID)&local_dc,(SEL)param_1,extraout_d0_01);
          _objc_msgSend(self,op_07,local_dc,local_d8,fVar13);
          VVar16 = extraout_d0_02;
        }
        else {
          IVar12 = _objc_msgSend(self,op_10);
          uVar15 = FloatVectorSub(CONCAT44(IVar11,IVar11),CONCAT44(IVar12,IVar12),2,0x20);
          IVar11 = _objc_msgSend(self,op_03);
          IVar12 = _objc_msgSend(self,op_06);
          uVar15 = FloatVectorMult(uVar18,uVar15,2,0x20);
          uVar17 = FloatVectorMult(CONCAT44(IVar11,IVar11),CONCAT44(IVar12,IVar12),2,0x20);
          IVar11 = _objc_msgSend(self,op_10);
          uVar15 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar18 >> 0x20),
                                           (float)uVar15 / (float)uVar17),CONCAT44(IVar11,IVar11),2)
          ;
          _objc_msgSend(self,op_01,(int)uVar15);
          if (bVar1) {
            IVar11 = _objc_msgSend(self,op_03);
            VVar16 = (Vector)FloatVectorMult(uVar15,CONCAT44(IVar11,IVar11),2,0x20);
          }
          else {
            unaff_d11 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),*puVar9);
            IVar11 = _objc_msgSend(self,op_03);
            uVar15 = FloatVectorMult(uVar15,CONCAT44(IVar11,IVar11),2,0x20);
            VVar16 = (Vector)FloatVectorSub(unaff_d11,uVar15,2,0x20);
          }
          fVar13 = VVar16.field0_0x0;
          local_c8 = fVar13;
          vecToWorldSpace_((ID)&local_e4,(SEL)param_1,VVar16);
          _objc_msgSend(self,op_07,local_e4,local_e0,fVar13);
          VVar16 = extraout_d0_03;
        }
        if (!bVar1) {
          IVar11 = _objc_msgSend((ID)PTR_Grab_00388060,op_00);
          IVar11 = _objc_msgSend(self,op_04,IVar11);
          if (((((IVar11 & 0xff) != 0) && (*(int *)(self + *(int *)puVar3) != 0)) &&
              (*(int *)(self + *(int *)puVar2) != -1)) &&
             (IVar11 = delegate(param_1,puVar4), IVar11 != 0)) {
            IVar11 = delegate(param_1,puVar4);
            _objc_msgSend(IVar11,op_11,*(undefined4 *)(self + *(int *)puVar2),self);
          }
          IVar11 = _objc_msgSend(self,op_05,op_12);
          VVar16 = extraout_d0_04;
          if ((IVar11 & 0xff) != 0) {
            _objc_msgSend(self,op_12);
            VVar16 = extraout_d0_05;
          }
        }
        uVar14 = uVar14 + 1;
      } while (uVar14 < local_fc);
      local_fc = _objc_msgSend(IVar7,op,&local_c4,auStack_a4,0x10);
      VVar16 = extraout_d0_06;
    } while (local_fc != 0);
  }
  IVar7 = delegate(param_1,PTR_s_delegate_0038223c);
  _objc_msgSend(IVar7,PTR_s_transporterMoves__003844f8,param_1);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Transporter boundObjects] @ 0xe6fb1 =====

/* Function Stack Size: 0x8 bytes */

ID Transporter::boundObjects(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + boundObjects);
}



// ===== -[Transporter distributeObjects:] @ 0xe6fc1 =====

/* Function Stack Size: 0xc bytes */

void Transporter::distributeObjects_(ID param_1,SEL param_2,float param_3)

{
  float fVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  ID IVar7;
  ID self;
  ID IVar8;
  ID IVar9;
  ID IVar10;
  ID IVar11;
  int iVar12;
  undefined4 in_r2;
  int iVar13;
  int iVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined4 extraout_s5;
  undefined8 uVar18;
  
  iVar6 = objectsDistributed;
  if (*(char *)(param_1 + objectsDistributed) == '\0') {
    *(undefined1 *)(param_1 + objectsDistributed) = 1;
    iVar5 = boundObjects;
    op = PTR_s_count_00382254;
    IVar7 = _objc_msgSend(*(ID *)(param_1 + boundObjects),PTR_s_count_00382254,param_3);
    puVar4 = PTR_s_pushObject_withLocalCoordinate_d_003844fc;
    op_02 = PTR_s_positionOnTransporter_003844e4;
    op_01 = PTR_s_collisionRadius_00382ac4;
    op_00 = PTR_s_objectAtIndex__00382410;
    puVar3 = PTR_DAT_00320944;
    puVar2 = PTR_DAT_00320914;
    if (0 < (int)IVar7) {
      iVar12 = 0;
      do {
        IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar5),op);
        iVar14 = iVar12 + 1;
        iVar13 = iVar14;
        if (iVar14 < (int)IVar7) {
          do {
            IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar5),op_00,iVar12);
            self = _objc_msgSend(*(ID *)(param_1 + iVar5),op_00,iVar13);
            IVar8 = _objc_msgSend(IVar7,op_02);
            IVar9 = _objc_msgSend(self,op_02);
            IVar10 = _objc_msgSend(IVar7,op_01);
            IVar11 = _objc_msgSend(self,op_01);
            uVar15 = FloatVectorAdd(CONCAT44(IVar10,IVar10),CONCAT44(IVar11,IVar11),2);
            uVar16 = FloatVectorSub(CONCAT44(IVar8,IVar8),CONCAT44(IVar9,IVar9),2,0x20);
            fVar1 = 8.0;
            uVar17 = FloatVectorAbsolute(uVar16,4);
            if (((*puVar3 & *puVar2) == 0) && (fVar1 = 2.0, *puVar3 != 0 || *puVar2 != 0)) {
              fVar1 = 4.0;
            }
            fVar1 = (float)uVar15 + fVar1;
            uVar18 = FloatVectorSub(CONCAT44(extraout_s5,fVar1),uVar17,2,0x20);
            uVar15 = FloatVectorAbsolute(uVar18,4);
            if ((1.0 <= (float)uVar15) && ((float)uVar17 < fVar1)) {
              uVar15 = FloatVectorMult(uVar18,CONCAT44((int)((ulonglong)uVar16 >> 0x20),
                                                       (float)uVar16 / (float)uVar17),2,0x20);
              uVar16 = FloatVectorMult(uVar15,CONCAT44(in_r2,in_r2),2,0x20);
              uVar15 = FloatVectorMult(uVar16,0x4120000041200000,2,0x20);
              pushObject_withLocalCoordinate_distance_
                        (param_1,puVar4,IVar7,(float)uVar15,(float)((ulonglong)uVar15 >> 0x20));
              uVar15 = FloatVectorMult(uVar16,0xc1200000c1200000,2,0x20);
              pushObject_withLocalCoordinate_distance_
                        (param_1,puVar4,self,(float)uVar15,(float)((ulonglong)uVar15 >> 0x20));
              *(undefined1 *)(param_1 + iVar6) = 0;
            }
            IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar5),op);
            iVar13 = iVar13 + 1;
          } while (iVar13 < (int)IVar7);
        }
        IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar5),op);
        iVar12 = iVar14;
      } while (iVar14 < (int)IVar7);
    }
    if (*(char *)(param_1 + iVar6) == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_moveBoundObjects__003844c4,0);
      return;
    }
  }
  return;
}



// ===== -[Transporter objectsTooCloseToEnd] @ 0xe722d =====

/* Function Stack Size: 0x8 bytes */

bool Transporter::objectsTooCloseToEnd(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  ID IVar1;
  int iVar2;
  ID IVar3;
  float fVar4;
  bool bVar5;
  uint uVar6;
  ID self_00;
  int iVar7;
  undefined4 extraout_s1;
  undefined8 uVar8;
  undefined4 local_94;
  int iStack_90;
  int *local_8c;
  undefined4 uStack_88;
  undefined4 local_84;
  int iStack_80;
  int *piStack_7c;
  undefined4 uStack_78;
  undefined1 auStack_74 [64];
  int local_34;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_90 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_8c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_88 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  local_84 = 0;
  local_94 = 0;
  self = *(ID *)(param_1 + boundObjects);
  iStack_80 = iStack_90;
  piStack_7c = local_8c;
  uStack_78 = uStack_88;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_94,auStack_74,
                        0x10);
  op_01 = PTR_s_positionOnTransporter_003844e4;
  op_00 = PTR_s_collisionRadius_00382ac4;
  if (IVar1 != 0) {
    iVar7 = *local_8c;
    iVar2 = *(int *)PTR_height_0032094c;
    do {
      uVar6 = 0;
      do {
        if (*local_8c != iVar7) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_90 + uVar6 * 4);
        IVar3 = _objc_msgSend(self_00,op_01);
        uVar8 = CONCAT44(extraout_s1,*(undefined4 *)(param_1 + iVar2));
        FloatVectorMult(uVar8,0x3f0000003f000000,2,0x20);
        uVar8 = FloatVectorSub(uVar8,CONCAT44(IVar3,IVar3),2,0x20);
        fVar4 = (float)_objc_msgSend(self_00,op_00);
        if ((float)uVar8 < fVar4) {
          bVar5 = 1;
          goto LAB_000e734e;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_94,auStack_74,0x10);
    } while (IVar1 != 0);
  }
  bVar5 = 0;
  *(undefined1 *)(param_1 + needsAlignment) = 0;
LAB_000e734e:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar5;
}



// ===== -[Transporter startAlignmentIfNeeded] @ 0xe7379 =====

/* WARNING: Removing unreachable block (ram,0x000e74e4) */
/* Function Stack Size: 0x8 bytes */

void Transporter::startAlignmentIfNeeded(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  int iVar1;
  ID self;
  ID IVar2;
  ID IVar3;
  float fVar4;
  int iVar5;
  ID self_00;
  uint uVar6;
  int iVar7;
  undefined4 extraout_s1;
  float fVar8;
  float fVar9;
  undefined8 uVar10;
  undefined4 local_a4;
  int iStack_a0;
  int *local_9c;
  undefined4 uStack_98;
  undefined4 local_94;
  int iStack_90;
  int *piStack_8c;
  undefined4 uStack_88;
  undefined1 auStack_84 [64];
  int local_44;
  
  iVar1 = needsAlignment;
  iStack_a0 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_9c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_98 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar5 = *(int *)PTR_height_0032094c;
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  *(undefined1 *)(param_1 + needsAlignment) = 0;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  fVar8 = *(float *)(param_1 + iVar5);
  local_94 = 0;
  local_a4 = 0;
  self = *(ID *)(param_1 + boundObjects);
  iStack_90 = iStack_a0;
  piStack_8c = local_9c;
  uStack_88 = uStack_98;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_a4,auStack_84,
                        0x10);
  op_01 = PTR_s_positionOnTransporter_003844e4;
  op_00 = PTR_s_collisionRadius_00382ac4;
  if (IVar2 != 0) {
    iVar7 = *local_9c;
    do {
      uVar6 = 0;
      do {
        if (*local_9c != iVar7) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_a0 + uVar6 * 4);
        IVar3 = _objc_msgSend(self_00,op_01);
        uVar10 = CONCAT44(extraout_s1,*(float *)(param_1 + iVar5));
        FloatVectorMult(uVar10,0x3f0000003f000000,2,0x20);
        uVar10 = FloatVectorSub(uVar10,CONCAT44(IVar3,IVar3),2,0x20);
        fVar4 = (float)_objc_msgSend(self_00,op_00);
        fVar9 = (float)uVar10;
        if ((fVar9 < fVar4) && (fVar9 < fVar8)) {
          *(undefined1 *)(param_1 + iVar1) = 1;
          fVar8 = fVar9;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_a4,auStack_84,0x10);
    } while (IVar2 != 0);
  }
  if (*(char *)(param_1 + iVar1) != '\0') {
    *(undefined4 *)(param_1 + alignmentSign) = 0xffffffff;
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Transporter pushObject:withLocalCoordinate:distance:] @ 0xe7519 =====

/* Function Stack Size: 0x14 bytes */

void Transporter::pushObject_withLocalCoordinate_distance_
               (ID param_1,SEL param_2,ID param_3,float param_4,float param_5)

{
  undefined4 in_r3;
  float fVar1;
  undefined4 uVar2;
  undefined4 in_s5;
  float fVar3;
  undefined8 in_d3;
  undefined8 uVar4;
  undefined4 in_stack_00000000;
  
  uVar4 = FloatVectorAdd(CONCAT44(in_r3,in_r3),
                         CONCAT44((int)((ulonglong)in_d3 >> 0x20),in_stack_00000000),2);
  fVar1 = *(float *)(transitionDist + param_1);
  uVar2 = *(undefined4 *)(param_1 + *(int *)PTR_height_0032094c);
  fVar3 = (float)uVar4;
  if ((fVar3 <= fVar1) ||
     (uVar4 = FloatVectorSub(CONCAT44(in_s5,uVar2),CONCAT44(param_5,fVar1),2,0x20),
     (float)uVar4 <= fVar3)) {
    FloatVectorMult(CONCAT44(in_s5,uVar2),0x3f0000003f000000,2,0x20);
    FloatVectorSub(CONCAT44(in_s5,uVar2),CONCAT44(param_5,fVar1),2,0x20);
    fVar3 = fVar1;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_3,PTR_s_setPositionOnTransporter__003844e0,fVar3);
  return;
}



// ===== -[Transporter activeSetTime] @ 0xe7599 =====

/* Function Stack Size: 0x8 bytes */

double Transporter::activeSetTime(ID param_1,SEL param_2)

{
  double in_d0;
  
  return in_d0;
}



// ===== -[Transporter setActiveSetTime:] @ 0xe75b1 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall
Transporter::setActiveSetTime_(Transporter *this,ID param_1,SEL param_2,double param_3)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = _activeSetTime;
  *(SEL *)(this + _activeSetTime) = param_2;
  *(undefined4 *)(this + iVar1 + 4) = in_r3;
  return;
}



// ===== -[Transporter delegate] @ 0xe75c5 =====

/* Function Stack Size: 0x8 bytes */

ID Transporter::delegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _delegate);
}



// ===== -[Transporter setDelegate:] @ 0xe75d5 =====

/* Function Stack Size: 0xc bytes */

void Transporter::setDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + _delegate) = param_3;
  return;
}



