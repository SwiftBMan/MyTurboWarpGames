// Cut the Rope 2.6 (iOS) -[ Sock ] decompiled by Ghidra

// ===== -[Sock createAnimations] @ 0x7cf01 =====

/* Function Stack Size: 0x8 bytes */

void Sock::createAnimations(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  
  IVar5 = Image::createWithResID_((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xa9);
  iVar4 = light;
  puVar1 = PTR_DAT_00320914;
  uVar7 = *(undefined4 *)PTR_DAT_0032093c;
  iVar9 = *(int *)PTR_anchor_00320948;
  uVar8 = *(undefined4 *)PTR_DAT_00320934;
  *(ID *)(param_1 + light) = IVar5;
  *(byte *)(IVar5 + iVar9) = (byte)uVar8 | (byte)uVar7;
  puVar3 = PTR_y_00320968;
  puVar2 = PTR_x_00320964;
  *(byte *)(*(int *)(param_1 + iVar4) + *(int *)PTR_parentAnchor_00320954) =
       (byte)*(undefined4 *)PTR_DAT_00320980 | (byte)uVar7;
  puVar6 = &DAT_0007d048;
  if (*puVar1 != '\0') {
    puVar6 = &DAT_0007d04c;
  }
  iVar9 = *(int *)puVar2;
  uVar7 = *puVar6;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + *(int *)puVar3) = uVar7;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar9) = 0;
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_addAnimationWithID_Delay_Loop_Co_003829e0,uVar7,0,
                0x3d4ccccd,0,4,2,3,4,4);
  _objc_msgSend(*(ID *)(param_1 + iVar4),PTR_s_doRestoreCutTransparency_0038262c);
  *(undefined1 *)(*(int *)(param_1 + iVar4) + *(int *)PTR_visible_003209d4) = 0;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_addChild__00382194,*(undefined4 *)(param_1 + iVar4));
  return;
}



// ===== -[Sock updateRotation] @ 0x7d051 =====

/* Function Stack Size: 0x8 bytes */

void Sock::updateRotation(ID param_1,SEL param_2)

{
  char cVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  float *pfVar8;
  double *pdVar9;
  float *pfVar10;
  float *pfVar11;
  float *pfVar12;
  float *pfVar13;
  float fVar14;
  double dVar15;
  undefined4 local_40;
  float local_3c;
  undefined4 local_38;
  float local_34;
  undefined4 local_30;
  float local_2c;
  undefined4 local_28;
  float local_24;
  
  iVar4 = t2;
  iVar3 = t1;
  fVar14 = 15.0;
  pfVar7 = (float *)(*(int *)PTR_x_00320964 + param_1);
  cVar1 = *PTR_DAT_00320914;
  if (cVar1 != '\0') {
    fVar14 = 30.0;
  }
  pfVar11 = (float *)(param_1 + t1);
  pfVar13 = (float *)(param_1 + t2);
  fVar2 = 1.0;
  *pfVar11 = *pfVar7 - fVar14;
  if (cVar1 != '\0') {
    fVar2 = 2.0;
  }
  pfVar12 = (float *)(param_1 + *(int *)PTR_y_00320968);
  *pfVar13 = fVar14 + *pfVar7;
  dVar15 = DAT_0007d270;
  fVar14 = *pfVar12;
  pfVar13[1] = fVar14;
  pfVar11[1] = fVar14;
  iVar5 = b1;
  pfVar10 = (float *)(param_1 + b1);
  *pfVar10 = *pfVar11;
  iVar6 = b2;
  pfVar8 = (float *)(param_1 + b2);
  *pfVar8 = *pfVar13;
  fVar14 = *pfVar12;
  pfVar8[1] = fVar14 + fVar2;
  pfVar10[1] = fVar14 + fVar2;
  pdVar9 = (double *)(param_1 + angle);
  dVar15 = ((double)*(float *)(*(int *)PTR_rotation_003209c0 + param_1) * dVar15) / DAT_0007d278;
  *pdVar9 = dVar15;
  FUN_0007b5ec(&local_28,*(undefined4 *)(param_1 + iVar3),pfVar11[1],SUB84(dVar15,0),
               (int)((ulonglong)dVar15 >> 0x20),*pfVar7,*pfVar12);
  *(undefined4 *)(param_1 + iVar3) = local_28;
  pfVar11[1] = local_24;
  FUN_0007b5ec(*pfVar7,&local_30,*(undefined4 *)(param_1 + iVar4),pfVar13[1],SUB84(*pdVar9,0),
               (int)((ulonglong)*pdVar9 >> 0x20),*pfVar7,*pfVar12);
  *(undefined4 *)(param_1 + iVar4) = local_30;
  pfVar13[1] = local_2c;
  FUN_0007b5ec(*pfVar7,&local_38,*(undefined4 *)(param_1 + iVar5),pfVar10[1],SUB84(*pdVar9,0),
               (int)((ulonglong)*pdVar9 >> 0x20),*pfVar7,*pfVar12);
  *(undefined4 *)(param_1 + iVar5) = local_38;
  pfVar10[1] = local_34;
  FUN_0007b5ec(*pfVar7,&local_40,*(undefined4 *)(param_1 + iVar6),pfVar8[1],SUB84(*pdVar9,0),
               (int)((ulonglong)*pdVar9 >> 0x20),*pfVar7,*pfVar12);
  *(undefined4 *)(param_1 + iVar6) = local_40;
  pfVar8[1] = local_3c;
  return;
}



// ===== -[Sock draw] @ 0x7d281 =====

/* Function Stack Size: 0x8 bytes */

void Sock::draw(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  ID local_18;
  undefined *local_14;
  
  iVar1 = light;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + light),PTR_s_getCurrentTimeline_003829e4);
  if ((IVar2 != 0) && (*(int *)(IVar2 + *(int *)PTR_state_00320cbc) == 0)) {
    *(undefined1 *)(*(int *)(param_1 + iVar1) + *(int *)PTR_visible_003209d4) = 0;
  }
  local_14 = PTR_Sock_003889bc;
  local_18 = param_1;
  GameObject::draw((ID)&local_18,PTR_s_draw_003821dc);
  return;
}



// ===== -[Sock update:] @ 0x7d2f5 =====

/* Function Stack Size: 0xc bytes */

void __thiscall Sock::update_(Sock *this,ID param_1,SEL param_2,float param_3)

{
  Sock *local_14;
  undefined *local_10;
  
  local_10 = PTR_Sock_003889bc;
  local_14 = this;
  GameObject::update_((GameObject *)&local_14,(ID)PTR_s_update__0038240c,param_2,param_3);
  if (*(int *)(this + *(int *)PTR_mover_00320b64) != 0) {
    updateRotation((ID)this,PTR_s_updateRotation_00382a1c);
  }
  return;
}



// ===== -[Sock collisionRadius] @ 0x7d349 =====

/* Function Stack Size: 0x8 bytes */

float Sock::collisionRadius(ID param_1,SEL param_2)

{
  float fVar1;
  
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar1 = 30.0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar1 = DAT_0007d388;
    }
  }
  else {
    fVar1 = DAT_0007d384;
  }
  return fVar1;
}



// ===== -[Sock maxScale] @ 0x7d38d =====

/* Function Stack Size: 0x8 bytes */

float Sock::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Sock minScale] @ 0x7d399 =====

/* Function Stack Size: 0x8 bytes */

float Sock::minScale(ID param_1,SEL param_2)

{
  undefined4 extraout_r0;
  undefined8 uVar1;
  
  maxScale(param_1,PTR_s_maxScale_00383518);
  uVar1 = FloatVectorMult(CONCAT44(extraout_r0,extraout_r0),0x3f0000003f000000,2,0x20);
  return (float)uVar1;
}



// ===== -[Sock bindPoint] @ 0x7d3c1 =====

/* Function Stack Size: 0x8 bytes */

Vector Sock::bindPoint(ID param_1,SEL param_2)

{
  byte bVar1;
  float fVar2;
  undefined *puVar3;
  byte bVar4;
  char cVar5;
  double *pdVar6;
  undefined8 in_d0;
  undefined4 extraout_s1;
  undefined8 uVar7;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  Vector VVar8;
  undefined4 extraout_s3;
  undefined8 uVar9;
  undefined4 extraout_s3_00;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 uVar10;
  undefined4 extraout_s7;
  undefined4 extraout_s7_00;
  undefined4 uVar11;
  double dVar12;
  double dVar13;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  puVar3 = PTR_DAT_00320944;
  uVar10 = (undefined4)((ulonglong)in_d0 >> 0x20);
  bVar4 = *PTR_DAT_00320944;
  if (bVar4 == 0) {
    if (param_2 == (SEL)0x0) {
      cVar5 = '\0';
      local_28 = 0;
      local_2c = 0;
    }
    else {
      _objc_msgSend_stret((undefined *)&local_2c,(ID)param_2,PTR_s_position_003827e8);
      cVar5 = *puVar3;
    }
    fVar2 = -3.0;
    dVar13 = ((double)*(float *)(param_2 + *(int *)PTR_rotation_003209c0) * DAT_0007d5d0) /
             DAT_0007d5d8;
    dVar12 = 25.0;
    if (cVar5 != '\0' || *PTR_DAT_00320914 != '\0') {
      fVar2 = -6.0;
      dVar12 = DAT_0007d5e0;
    }
    FUN_0007b57c(&local_34,fVar2 * *(float *)(param_2 + *(int *)PTR_scaleX_00320958),
                 (float)(dVar12 * (double)*(float *)(param_2 + *(int *)PTR_scaleY_0032095c)),
                 SUB84(dVar13,0),(int)((ulonglong)dVar13 >> 0x20));
    uVar7 = CONCAT44(extraout_s1_01,local_34);
    uVar9 = CONCAT44(extraout_s3_00,local_30);
    local_1c = local_2c;
    uVar10 = extraout_s5_00;
    local_18 = local_28;
    uVar11 = extraout_s7_00;
  }
  else {
    if (param_2 == (SEL)0x0) {
      local_18 = 0;
      local_1c = 0;
    }
    else {
      _objc_msgSend_stret((undefined *)&local_1c,(ID)param_2,PTR_s_position_003827e8);
      bVar4 = *puVar3;
      uVar10 = extraout_s1;
    }
    bVar1 = *PTR_DAT_00320914;
    if ((bVar4 & bVar1) == 0) {
      fVar2 = 3.0;
      if (bVar4 != 0 || bVar1 != 0) {
        fVar2 = 6.0;
      }
    }
    else {
      fVar2 = 12.0;
    }
    uVar7 = FloatVectorNeg(CONCAT44(uVar10,fVar2 * *(float *)(param_2 + *(int *)PTR_scaleX_00320958)
                                   ),2,2);
    if ((bVar4 & bVar1) == 0) {
      pdVar6 = (double *)&DAT_0007d5c0;
      if (bVar4 != 0 || bVar1 != 0) {
        pdVar6 = (double *)&DAT_0007d5c8;
      }
      dVar12 = *pdVar6;
    }
    else {
      dVar12 = DAT_0007d5b8;
    }
    dVar13 = ((double)*(float *)(param_2 + *(int *)PTR_rotation_003209c0) * DAT_0007d5d0) /
             DAT_0007d5d8;
    FUN_0007b57c(&local_24,(int)uVar7,
                 (float)(dVar12 * (double)*(float *)(param_2 + *(int *)PTR_scaleY_0032095c)),
                 SUB84(dVar13,0),(int)((ulonglong)dVar13 >> 0x20));
    uVar7 = CONCAT44(extraout_s1_00,local_24);
    uVar9 = CONCAT44(extraout_s3,local_20);
    uVar10 = extraout_s5;
    uVar11 = extraout_s7;
  }
  VVar8 = (Vector)FloatVectorAdd(CONCAT44(uVar10,local_1c),uVar7,2);
  uVar7 = FloatVectorAdd(CONCAT44(uVar11,local_18),uVar9,2);
  *(float *)param_1 = VVar8.field0_0x0;
  *(int *)(param_1 + 4) = (int)uVar7;
  return VVar8;
}



// ===== -[Sock setBindPoint:] @ 0x7d5e9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Sock::setBindPoint_(Sock *this,ID param_1,SEL param_2,Vector param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  float fVar4;
  double *pdVar5;
  undefined4 in_r3;
  undefined8 uVar6;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  Vector VVar7;
  undefined4 extraout_s3;
  undefined8 uVar8;
  undefined4 extraout_s3_00;
  double dVar9;
  double dVar10;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  bVar1 = *PTR_DAT_00320944;
  bVar2 = *PTR_DAT_00320914;
  bVar3 = bVar2 & bVar1;
  if (bVar1 == 0) {
    if (bVar3 == 0) {
      fVar4 = 3.0;
      if (bVar2 != 0) {
        fVar4 = 6.0;
      }
    }
    else {
      fVar4 = 12.0;
    }
    uVar6 = FloatVectorNeg(CONCAT44(param_3.field1_0x4,
                                    fVar4 * *(float *)(this + *(int *)PTR_scaleX_00320958)),2,2);
    if (bVar3 == 0) {
      dVar9 = 25.0;
      if (bVar2 != 0) {
        dVar9 = DAT_0007d7f0;
      }
    }
    else {
      dVar9 = DAT_0007d7e8;
    }
    dVar10 = ((double)*(float *)(this + *(int *)PTR_rotation_003209c0) * DAT_0007d7d8) /
             DAT_0007d7e0;
    FUN_0007b57c(&local_24,(int)uVar6,
                 (float)(dVar9 * (double)*(float *)(this + *(int *)PTR_scaleY_0032095c)),
                 SUB84(dVar10,0),(int)((ulonglong)dVar10 >> 0x20));
    uVar6 = CONCAT44(extraout_s1_00,local_24);
    uVar8 = CONCAT44(extraout_s3_00,local_20);
  }
  else {
    if (bVar3 == 0) {
      fVar4 = 3.0;
      if (bVar2 != 0 || bVar1 != 0) {
        fVar4 = 6.0;
      }
    }
    else {
      fVar4 = 12.0;
    }
    uVar6 = FloatVectorNeg(CONCAT44(param_3.field1_0x4,
                                    fVar4 * *(float *)(this + *(int *)PTR_scaleX_00320958)),2,2);
    if (bVar3 == 0) {
      pdVar5 = (double *)&DAT_0007d7c8;
      if (bVar2 != 0 || bVar1 != 0) {
        pdVar5 = (double *)&DAT_0007d7d0;
      }
      dVar9 = *pdVar5;
    }
    else {
      dVar9 = DAT_0007d7c0;
    }
    dVar10 = ((double)*(float *)(this + *(int *)PTR_rotation_003209c0) * DAT_0007d7d8) /
             DAT_0007d7e0;
    FUN_0007b57c(&local_1c,(int)uVar6,
                 (float)(dVar9 * (double)*(float *)(this + *(int *)PTR_scaleY_0032095c)),
                 SUB84(dVar10,0),(int)((ulonglong)dVar10 >> 0x20));
    uVar6 = CONCAT44(extraout_s1,local_1c);
    uVar8 = CONCAT44(extraout_s3,local_18);
  }
  VVar7 = (Vector)FloatVectorSub(CONCAT44(param_2,param_2),uVar6,2,0x20);
  FloatVectorSub(CONCAT44(in_r3,in_r3),uVar8,2,0x20);
  BaseElement::setPosition_
            ((BaseElement *)this,(ID)PTR_s_setPosition__003827c8,(SEL)VVar7.field0_0x0,VVar7);
  return;
}



// ===== -[Sock willBind] @ 0x7d7f9 =====

/* Function Stack Size: 0x8 bytes */

void Sock::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Sock isDrawnByTransporter] @ 0x7d80d =====

/* Function Stack Size: 0x8 bytes */

bool Sock::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Sock positionOnTransporter] @ 0x7d81d =====

/* Function Stack Size: 0x8 bytes */

float Sock::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Sock setPositionOnTransporter:] @ 0x7d82d =====

/* Function Stack Size: 0xc bytes */

void Sock::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



