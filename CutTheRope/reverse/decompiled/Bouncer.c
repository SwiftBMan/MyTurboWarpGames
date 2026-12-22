// Cut the Rope 2.6 (iOS) -[ Bouncer ] decompiled by Ghidra

// ===== -[Bouncer initWithPosX:Y:Width:AndAngle:] @ 0x7ffb1 =====

/* WARNING: Heritage AFTER dead removal. Example location: s1 : 0x0008003a */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* Function Stack Size: 0x1c bytes */

ID Bouncer::initWithPosX_Y_Width_AndAngle_
             (ID param_1,SEL param_2,float param_3,float param_4,int param_5,double param_6)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  ID self;
  undefined4 uVar6;
  undefined4 in_r3;
  float extraout_s0;
  undefined4 uVar7;
  undefined4 extraout_s2;
  int in_stack_00000000;
  double in_stack_00000004;
  undefined4 local_44;
  undefined4 uStack_40;
  ID local_28;
  undefined *local_24;
  
  iVar3 = instantVelocity;
  uVar7 = SUB84(param_6,0);
  *(undefined4 *)(param_1 + timeElapsedFromLastMove) = 0xbf800000;
  *(undefined4 *)(param_1 + iVar3) = 0;
  *(undefined4 *)(iVar3 + param_1 + 4) = 0;
  if (in_stack_00000000 == 1) {
    uVar6 = 0xac;
  }
  else if (in_stack_00000000 == 2) {
    uVar6 = 0xad;
  }
  else {
    param_3 = (float)FUN_0006462c(&cf_Assert,
                                  "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Bouncer.m"
                                  ,0x27,"-[Bouncer initWithPosX:Y:Width:AndAngle:]");
    uVar6 = 0xffffffff;
    uVar7 = extraout_s2;
  }
  IVar4 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,param_3,param_4,
                        uVar7,uVar6);
  local_24 = PTR_Bouncer_003889c4;
  local_28 = param_1;
  IVar4 = GameObject::initWithTexture_((ID)&local_28,PTR_s_initWithTexture__003833dc,IVar4);
  puVar1 = PTR_x_00320964;
  if (IVar4 != 0) {
    *(float *)(*(int *)PTR_rotation_003209c0 + IVar4) = (float)in_stack_00000004;
    puVar2 = PTR_y_00320968;
    *(int *)(*(int *)puVar1 + IVar4) = param_5;
    puVar1 = PTR_s_setPrevPosition2__00382bb8;
    *(undefined4 *)(*(int *)puVar2 + IVar4) = in_r3;
    _objc_msgSend(IVar4,puVar1,param_5);
    _objc_msgSend(IVar4,PTR_s_updateRotation_00382a1c);
    iVar5 = Animation::addAnimationDelay_Loop_First_Last_
                      (IVar4,PTR_s_addAnimationDelay_Loop_First_Las_00382a14,extraout_s0,0x3d23d70a,
                       0,0);
    self = BaseElement::getTimeline_(IVar4,PTR_s_getTimeline__00382284,iVar5);
    FUN_00086f30(&local_44,IVar4,*(undefined4 *)PTR_DAT_00320a7c,0);
    _objc_msgSend(self,PTR_s_addKeyFrame__00382310,local_44,uStack_40);
  }
  return IVar4;
}



// ===== -[Bouncer updateRotation] @ 0x80179 =====

/* Function Stack Size: 0x8 bytes */

void Bouncer::updateRotation(ID param_1,SEL param_2)

{
  float fVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  float *pfVar11;
  double *pdVar12;
  undefined4 *puVar13;
  float fVar14;
  undefined8 in_d0;
  undefined4 in_s3;
  double dVar15;
  undefined8 uVar16;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar4 = t2;
  iVar3 = t1;
  iVar6 = *(int *)PTR_width_00320960;
  puVar7 = (undefined4 *)(*(int *)PTR_x_00320964 + param_1);
  puVar13 = (undefined4 *)(param_1 + t1);
  uVar16 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d0 >> 0x20),*(undefined4 *)(iVar6 + param_1)
                                   ),0x3f0000003f000000,2,0x20);
  uVar16 = FloatVectorSub(CONCAT44(in_s3,*puVar7),uVar16,2,0x20);
  fVar1 = 5.0;
  puVar10 = (undefined4 *)(param_1 + t2);
  *puVar13 = (int)uVar16;
  puVar2 = PTR_DAT_00320914;
  uVar16 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar16 >> 0x20),
                                    *(undefined4 *)(iVar6 + param_1)),0x3f0000003f000000,2,0x20);
  uVar16 = FloatVectorAdd(CONCAT44(in_s3,*puVar7),uVar16,2);
  *puVar10 = (int)uVar16;
  iVar6 = b1;
  if ((*puVar2 & *PTR_DAT_00320944) != 0) {
    fVar1 = 20.0;
  }
  pfVar11 = (float *)(param_1 + *(int *)PTR_y_00320968);
  fVar14 = *pfVar11;
  puVar9 = (undefined4 *)(param_1 + b1);
  puVar10[1] = fVar14 - fVar1;
  puVar13[1] = fVar14 - fVar1;
  *puVar9 = *puVar13;
  iVar5 = b2;
  puVar8 = (undefined4 *)(param_1 + b2);
  *puVar8 = *puVar10;
  fVar14 = *pfVar11;
  puVar8[1] = fVar14 + fVar1;
  puVar9[1] = fVar14 + fVar1;
  pdVar12 = (double *)(param_1 + angle);
  dVar15 = ((double)*(float *)(*(int *)PTR_rotation_003209c0 + param_1) * DAT_000803b0) /
           DAT_000803b8;
  *pdVar12 = dVar15;
  FUN_0007b5ec(&local_28,*(undefined4 *)(param_1 + iVar3),puVar13[1],SUB84(dVar15,0),
               (int)((ulonglong)dVar15 >> 0x20),*puVar7,*pfVar11);
  *(undefined4 *)(param_1 + iVar3) = local_28;
  puVar13[1] = local_24;
  FUN_0007b5ec(*puVar7,&local_30,*(undefined4 *)(param_1 + iVar4),puVar10[1],SUB84(*pdVar12,0),
               (int)((ulonglong)*pdVar12 >> 0x20),*puVar7,*pfVar11);
  *(undefined4 *)(param_1 + iVar4) = local_30;
  puVar10[1] = local_2c;
  FUN_0007b5ec(*puVar7,&local_38,*(undefined4 *)(param_1 + iVar6),puVar9[1],SUB84(*pdVar12,0),
               (int)((ulonglong)*pdVar12 >> 0x20),*puVar7,*pfVar11);
  *(undefined4 *)(param_1 + iVar6) = local_38;
  puVar9[1] = local_34;
  FUN_0007b5ec(*puVar7,&local_40,*(undefined4 *)(param_1 + iVar5),puVar8[1],SUB84(*pdVar12,0),
               (int)((ulonglong)*pdVar12 >> 0x20),*puVar7,*pfVar11);
  *(undefined4 *)(param_1 + iVar5) = local_40;
  puVar8[1] = local_3c;
  return;
}



// ===== -[Bouncer update:] @ 0x803c1 =====

/* Function Stack Size: 0xc bytes */

void Bouncer::update_(ID param_1,SEL param_2,float param_3)

{
  SEL in_r2;
  float extraout_s0;
  Vector VVar1;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 uVar3;
  undefined8 uVar2;
  undefined4 extraout_s3;
  undefined8 uVar4;
  undefined4 extraout_s5;
  undefined8 uVar5;
  undefined4 extraout_s7;
  undefined8 uVar6;
  ID local_30;
  undefined *local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  if (param_1 == 0) {
    uVar2 = 0;
    local_1c = 0;
    uVar4 = 0;
    local_24 = 0;
    uVar5 = 0;
    local_20 = 0;
    uVar6 = 0;
    local_28 = 0;
  }
  else {
    BaseElement::position((ID)&local_20,(SEL)param_1);
    VVar1 = prevPosition2((ID)&local_28,(SEL)param_1);
    uVar4 = CONCAT44(extraout_s3,local_28);
    uVar2 = CONCAT44(VVar1.field1_0x4,local_24);
    uVar6 = CONCAT44(extraout_s7,local_20);
    uVar5 = CONCAT44(extraout_s5,local_1c);
  }
  uVar4 = FloatVectorSub(uVar6,uVar4,2,0x20);
  VVar1 = (Vector)FloatVectorSub(uVar5,uVar2,2,0x20);
  setDeltaPosition_((Bouncer *)param_1,(ID)PTR_s_setDeltaPosition__0038354c,(SEL)uVar4,VVar1);
  local_2c = PTR_Bouncer_003889c4;
  local_30 = param_1;
  GameObject::update_((GameObject *)&local_30,(ID)PTR_s_update__0038240c,in_r2,extraout_s0);
  uVar3 = extraout_s1;
  if (*(int *)(param_1 + *(int *)PTR_mover_00320b64) != 0) {
    updateRotation(param_1,PTR_s_updateRotation_00382a1c);
    uVar3 = extraout_s1_00;
  }
  uVar2 = FloatVectorAdd(CONCAT44(uVar3,*(undefined4 *)(timeElapsedFromLastMove + param_1)),
                         CONCAT44(in_r2,in_r2),2);
  *(undefined4 *)(timeElapsedFromLastMove + param_1) = (int)uVar2;
  return;
}



// ===== -[Bouncer deltaLength] @ 0x804c5 =====

/* Function Stack Size: 0x8 bytes */

float Bouncer::deltaLength(ID param_1,SEL param_2)

{
  float fVar1;
  
  fVar1 = (float)FUN_0007b494(*(undefined4 *)(param_1 + _deltaPosition),
                              *(undefined4 *)(param_1 + _deltaPosition + 4));
  return fVar1;
}



// ===== -[Bouncer minScale] @ 0x804dd =====

/* Function Stack Size: 0x8 bytes */

float Bouncer::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bouncer maxScale] @ 0x804e5 =====

/* Function Stack Size: 0x8 bytes */

float Bouncer::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bouncer collisionRadius] @ 0x804ed =====

/* Function Stack Size: 0x8 bytes */

float Bouncer::collisionRadius(ID param_1,SEL param_2)

{
  undefined8 in_d0;
  undefined8 uVar1;
  
  uVar1 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d0 >> 0x20),
                                   *(undefined4 *)(param_1 + *(int *)PTR_width_00320960)),
                          0x3f0000003f000000,2,0x20);
  return (float)uVar1;
}



// ===== -[Bouncer bindPoint] @ 0x80511 =====

/* Function Stack Size: 0x8 bytes */

Vector Bouncer::bindPoint(ID param_1,SEL param_2)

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



// ===== -[Bouncer setBindPoint:] @ 0x80531 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Bouncer::setBindPoint_(Bouncer *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  int iVar2;
  float fVar3;
  Bouncer *pBVar4;
  Bouncer *pBVar5;
  undefined4 in_r3;
  float fVar6;
  Vector VVar7;
  undefined8 uVar8;
  float extraout_s1;
  undefined4 extraout_s1_00;
  Vector extraout_d0;
  undefined4 extraout_s3;
  undefined8 uVar9;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s5;
  SEL local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  if (this == (Bouncer *)0x0) {
    uVar8 = 0;
    local_34 = 0;
    uVar9 = 0;
    local_38 = 0;
  }
  else {
    VVar7 = BaseElement::position((ID)&local_38,(SEL)this);
    uVar9 = CONCAT44(extraout_s3,local_38);
    uVar8 = CONCAT44(VVar7.field1_0x4,local_34);
  }
  uVar9 = FloatVectorSub(CONCAT44(param_2,param_2),uVar9,2,0x20);
  uVar8 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar8,2,0x20);
  fVar3 = (float)FUN_0007b4b4((int)uVar9,(int)uVar8);
  iVar1 = instantVelocity;
  if (DAT_00080728 <= (double)fVar3) {
    VVar7.field0_0x0 = *(float *)(this + timeElapsedFromLastMove);
    VVar7.field1_0x4 = fVar3;
    if ((VVar7.field0_0x0 < DAT_00080730) || (DAT_00080734 < VVar7.field0_0x0)) {
      *(undefined4 *)(this + instantVelocity) = 0;
      *(undefined4 *)(this + iVar1 + 4) = 0;
    }
    else {
      if (this == (Bouncer *)0x0) {
        uVar8 = 0;
        local_3c = 0;
        uVar9 = 0;
        local_40 = 0;
      }
      else {
        VVar7 = BaseElement::position((ID)&local_40,(SEL)this);
        uVar9 = CONCAT44(extraout_s3_00,local_40);
        uVar8 = CONCAT44(VVar7.field1_0x4,local_3c);
      }
      iVar2 = instantVelocity;
      uVar9 = FloatVectorSub(CONCAT44(param_2,param_2),uVar9,2,0x20);
      uVar8 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar8,2,0x20);
      pBVar4 = this + timeElapsedFromLastMove;
      *(int *)(this + iVar1) = (int)uVar9;
      *(int *)(this + iVar1 + 4) = (int)uVar8;
      pBVar5 = this + iVar2;
      fVar3 = *(float *)pBVar4;
      fVar6 = *(float *)(this + iVar2) / fVar3;
      *(float *)pBVar5 = fVar6;
      *(float *)(pBVar5 + 4) = *(float *)(pBVar5 + 4) / fVar3;
      fVar3 = (float)FUN_0007b4b4(fVar6,*(undefined4 *)(this + iVar2),*(undefined4 *)(pBVar5 + 4));
      VVar7.field1_0x4 = extraout_s1;
      VVar7.field0_0x0 = DAT_00080738;
      if (DAT_00080738 < fVar3) {
        pBVar4 = this + instantVelocity;
        FUN_0007b4d0(&local_48,*(undefined4 *)(this + instantVelocity),*(undefined4 *)(pBVar4 + 4));
        VVar7 = (Vector)FloatVectorMult(CONCAT44(extraout_s1_00,local_48),
                                        CONCAT44(extraout_s5,DAT_0008073c),2,0x20);
        uVar8 = FloatVectorMult(CONCAT44(extraout_s3_01,local_44),CONCAT44(extraout_s5,DAT_0008073c)
                                ,2,0x20);
        *(float *)pBVar4 = VVar7.field0_0x0;
        *(int *)(pBVar4 + 4) = (int)uVar8;
      }
    }
    *(undefined4 *)(this + timeElapsedFromLastMove) = 0;
    if (this == (Bouncer *)0x0) {
      local_4c = 0;
      local_50 = (SEL)0x0;
    }
    else {
      VVar7 = BaseElement::position((ID)&local_50,(SEL)this);
    }
    setPrevPosition2_(this,(ID)PTR_s_setPrevPosition2__00382bb8,local_50,VVar7);
    BaseElement::setPosition_
              ((BaseElement *)this,(ID)PTR_s_setPosition__003827c8,param_2,extraout_d0);
    updateRotation((ID)this,PTR_s_updateRotation_00382a1c);
  }
  return;
}



// ===== -[Bouncer willBind] @ 0x80741 =====

/* Function Stack Size: 0x8 bytes */

void Bouncer::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Bouncer didMoveToOtherSide] @ 0x80755 =====

/* Function Stack Size: 0x8 bytes */

void Bouncer::didMoveToOtherSide(ID param_1,SEL param_2)

{
  Vector in_d0;
  SEL local_14;
  undefined4 local_10;
  
  if (param_1 == 0) {
    local_10 = 0;
    local_14 = (SEL)0x0;
  }
  else {
    in_d0 = BaseElement::position((ID)&local_14,(SEL)param_1);
  }
  setPrevPosition2_((Bouncer *)param_1,(ID)PTR_s_setPrevPosition2__00382bb8,local_14,in_d0);
  return;
}



// ===== -[Bouncer getInstantVelocity] @ 0x80799 =====

/* Function Stack Size: 0x8 bytes */

Vector Bouncer::getInstantVelocity(ID param_1,SEL param_2)

{
  Vector VVar1;
  Vector VVar2;
  float fVar3;
  undefined4 uVar4;
  float in_s1;
  
  fVar3 = DAT_000807dc;
  if (*(float *)(param_2 + timeElapsedFromLastMove) < DAT_000807dc) {
    uVar4 = *(undefined4 *)(param_2 + instantVelocity + 4);
    *(undefined4 *)param_1 = *(undefined4 *)(param_2 + instantVelocity);
    *(undefined4 *)(param_1 + 4) = uVar4;
    VVar1.field1_0x4 = in_s1;
    VVar1.field0_0x0 = fVar3;
    return VVar1;
  }
  *(undefined4 *)param_1 = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  VVar2.field1_0x4 = in_s1;
  VVar2.field0_0x0 = fVar3;
  return VVar2;
}



// ===== -[Bouncer isDrawnByTransporter] @ 0x807e1 =====

/* Function Stack Size: 0x8 bytes */

bool Bouncer::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Bouncer positionOnTransporter] @ 0x807f1 =====

/* Function Stack Size: 0x8 bytes */

float Bouncer::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bouncer setPositionOnTransporter:] @ 0x80801 =====

/* Function Stack Size: 0xc bytes */

void Bouncer::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



// ===== -[Bouncer deltaPosition] @ 0x80811 =====

/* Function Stack Size: 0x8 bytes */

Vector Bouncer::deltaPosition(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  Vector in_d0;
  
  uVar1 = *(undefined4 *)(param_2 + _deltaPosition + 4);
  *(undefined4 *)param_1 = *(undefined4 *)(param_2 + _deltaPosition);
  *(undefined4 *)(param_1 + 4) = uVar1;
  return in_d0;
}



// ===== -[Bouncer setDeltaPosition:] @ 0x8082d =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Bouncer::setDeltaPosition_(Bouncer *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = _deltaPosition;
  *(SEL *)(this + _deltaPosition) = param_2;
  *(undefined4 *)(this + iVar1 + 4) = in_r3;
  return;
}



// ===== -[Bouncer prevPosition2] @ 0x80841 =====

/* Function Stack Size: 0x8 bytes */

Vector Bouncer::prevPosition2(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  Vector in_d0;
  
  uVar1 = *(undefined4 *)(param_2 + _prevPosition2 + 4);
  *(undefined4 *)param_1 = *(undefined4 *)(param_2 + _prevPosition2);
  *(undefined4 *)(param_1 + 4) = uVar1;
  return in_d0;
}



// ===== -[Bouncer setPrevPosition2:] @ 0x8085d =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Bouncer::setPrevPosition2_(Bouncer *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = _prevPosition2;
  *(SEL *)(this + _prevPosition2) = param_2;
  *(undefined4 *)(this + iVar1 + 4) = in_r3;
  return;
}



