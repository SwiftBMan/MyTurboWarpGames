// Cut the Rope 2.6 (iOS) -[ MaterialPoint ] decompiled by Ghidra

// ===== -[MaterialPoint init] @ 0x90171 =====

/* Function Stack Size: 0x8 bytes */

ID MaterialPoint::init(ID param_1,SEL param_2)

{
  int iVar1;
  ID self;
  void *pvVar2;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_MaterialPoint_00388a28;
  local_1c = param_1;
  self = NSObject::init((ID)&local_1c,PTR_s_init_00382150);
  if (self != 0) {
    if (*(int *)(self + forces) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/sfe/MaterialPoint.m"
                   ,0x1f,"-[MaterialPoint init]");
    }
    iVar1 = forces;
    pvVar2 = _malloc(0x50);
    *(void **)(self + iVar1) = pvVar2;
    NSObject::setWeight_(self,PTR_s_setWeight__003829d8,0x3f800000);
    NSObject::resetAll(self,PTR_s_resetAll_003836e4);
  }
  return self;
}



// ===== -[MaterialPoint setWeight:] @ 0x90209 =====

/* Function Stack Size: 0xc bytes */

void MaterialPoint::setWeight_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  int iVar2;
  float in_r2;
  undefined8 uVar3;
  
  iVar1 = weight;
  *(float *)(param_1 + weight) = in_r2;
  *(float *)(invWeight + param_1) = 1.0 / in_r2;
  iVar2 = gravity;
  uVar3 = FloatVectorMult(CONCAT44(0x3f800000,*(undefined4 *)(iVar1 + param_1)),
                          CONCAT44(in_r2,DAT_00090260),2,0x20);
  *(undefined4 *)(param_1 + gravity) = 0;
  *(int *)(param_1 + iVar2 + 4) = (int)uVar3;
  return;
}



// ===== -[MaterialPoint dealloc] @ 0x90265 =====

/* Function Stack Size: 0x8 bytes */

void MaterialPoint::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _free(*(void **)(param_1 + forces));
  local_10 = PTR_MaterialPoint_00388a28;
  local_14 = param_1;
  NSObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[MaterialPoint resetAll] @ 0x902a5 =====

/* Function Stack Size: 0x8 bytes */

void MaterialPoint::resetAll(ID param_1,SEL param_2)

{
  int iVar1;
  
  resetForces(param_1,PTR_s_resetForces_003836f8);
  iVar1 = v;
  *(undefined4 *)(param_1 + v) = 0;
  *(undefined4 *)(iVar1 + param_1 + 4) = 0;
  iVar1 = a;
  *(undefined4 *)(param_1 + a) = 0;
  *(undefined4 *)(iVar1 + param_1 + 4) = 0;
  iVar1 = pos;
  *(undefined4 *)(param_1 + pos) = 0;
  *(undefined4 *)(iVar1 + param_1 + 4) = 0;
  iVar1 = posDelta;
  *(undefined4 *)(param_1 + posDelta) = 0;
  *(undefined4 *)(iVar1 + param_1 + 4) = 0;
  iVar1 = totalForce;
  *(undefined4 *)(param_1 + totalForce) = 0;
  *(undefined4 *)(iVar1 + param_1 + 4) = 0;
  return;
}



// ===== -[MaterialPoint resetForces] @ 0x9031d =====

/* Function Stack Size: 0x8 bytes */

void MaterialPoint::resetForces(ID param_1,SEL param_2)

{
  _bzero(*(void **)(param_1 + forces),0x50);
  *(undefined4 *)(param_1 + highestForceIndex) = 0xffffffff;
  return;
}



// ===== -[MaterialPoint deleteForce:] @ 0x9034d =====

/* Function Stack Size: 0xc bytes */

void MaterialPoint::deleteForce_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + forces);
  *(undefined4 *)(iVar1 + param_3 * 8) = 0;
  *(undefined4 *)(iVar1 + param_3 * 8 + 4) = 0;
  return;
}



// ===== -[MaterialPoint getForce:] @ 0x90369 =====

/* Function Stack Size: 0xc bytes */

Vector __thiscall MaterialPoint::getForce_(MaterialPoint *this,ID param_1,SEL param_2,int param_3)

{
  undefined4 uVar1;
  Vector in_d0;
  
  uVar1 = *(undefined4 *)(*(int *)(param_1 + forces) + param_3 * 8 + 4);
  *(undefined4 *)this = *(undefined4 *)(*(int *)(param_1 + forces) + param_3 * 8);
  *(undefined4 *)(this + 4) = uVar1;
  return in_d0;
}



// ===== -[MaterialPoint setForce:withID:] @ 0x90389 =====

/* Function Stack Size: 0x14 bytes */

void __thiscall
MaterialPoint::setForce_withID_
          (MaterialPoint *this,ID param_1,SEL param_2,Vector param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int in_stack_00000000;
  
  iVar2 = *(int *)(this + forces);
  *(SEL *)(iVar2 + in_stack_00000000 * 8) = param_2;
  iVar1 = highestForceIndex;
  *(int *)(iVar2 + in_stack_00000000 * 8 + 4) = param_4;
  if (*(int *)(this + iVar1) < in_stack_00000000) {
    *(int *)(this + iVar1) = in_stack_00000000;
  }
  return;
}



// ===== -[MaterialPoint update:withPrecision:] @ 0x903c1 =====

/* Function Stack Size: 0x10 bytes */

void MaterialPoint::update_withPrecision_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  float in_r2;
  float in_r3;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong extraout_d0;
  undefined8 uVar5;
  undefined8 uVar6;
  
  puVar1 = PTR_s_update__0038240c;
  uVar5 = FPToFixed(CONCAT44(in_r3,in_r2 / in_r3),0,0,3,0x20);
  iVar3 = (int)uVar5 + 1;
  if (iVar3 != 0) {
    uVar6 = FixedToFP(CONCAT44(iVar3,iVar3),0,0,0,0x20);
    in_r2 = in_r2 / (float)uVar6;
  }
  uVar4 = (ulonglong)(uint)in_r2;
  if (-1 < (int)uVar5) {
    iVar2 = 0;
    do {
      update_(param_1,puVar1,(float)uVar4);
      iVar2 = iVar2 + 1;
      uVar4 = extraout_d0;
    } while (iVar2 < iVar3);
  }
  return;
}



// ===== -[MaterialPoint update:] @ 0x9041d =====

/* Function Stack Size: 0xc bytes */

void MaterialPoint::update_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 in_r2;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  float fVar9;
  uint in_s1;
  longlong lVar10;
  undefined8 in_d1;
  undefined4 in_s5;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  
  lVar10 = (ulonglong)in_s1 << 0x20;
  puVar8 = (undefined4 *)(param_1 + totalForce);
  *(undefined4 *)(param_1 + totalForce) = 0;
  iVar1 = disableGravity;
  puVar8[1] = 0;
  if (*(char *)(param_1 + iVar1) == '\0') {
    fVar9 = *(float *)PTR_DAT_00320cdc;
    if (fVar9 == 0.0 && (fVar9 == 0.0 && *(float *)(PTR_DAT_00320cdc + 4) == 0.0)) {
      uVar6 = *(undefined4 *)(gravity + param_1 + 4);
      lVar10 = FloatVectorAdd(CONCAT44(*puVar8,*puVar8),
                              CONCAT44(*(undefined4 *)(param_1 + gravity),
                                       *(undefined4 *)(param_1 + gravity)),2);
      uVar12 = FloatVectorAdd(CONCAT44(puVar8[1],puVar8[1]),CONCAT44(uVar6,uVar6),2);
      *puVar8 = (int)lVar10;
      puVar8[1] = (int)uVar12;
    }
    else {
      uVar12 = FloatVectorMult(CONCAT44(in_s5,*(undefined4 *)(weight + param_1)),
                               CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                        *(float *)(PTR_DAT_00320cdc + 4)),2,0x20);
      uVar13 = FloatVectorMult(CONCAT44(in_s5,*(undefined4 *)(weight + param_1)),
                               CONCAT44(in_s1,fVar9),2,0x20);
      lVar10 = FloatVectorAdd(CONCAT44(puVar8[1],puVar8[1]),uVar12,2);
      uVar12 = FloatVectorAdd(CONCAT44(*puVar8,*puVar8),uVar13,2);
      *puVar8 = (int)uVar12;
      puVar8[1] = (int)lVar10;
    }
  }
  iVar2 = highestForceIndex;
  iVar1 = forces;
  if (-1 < *(int *)(param_1 + highestForceIndex)) {
    iVar5 = -1;
    iVar3 = 0;
    do {
      iVar5 = iVar5 + 1;
      uVar7 = *(undefined4 *)(*(int *)(param_1 + iVar1) + iVar3);
      uVar6 = *(undefined4 *)(*(int *)(param_1 + iVar1) + iVar3 + 4);
      iVar3 = iVar3 + 8;
      lVar10 = FloatVectorAdd(CONCAT44(*puVar8,*puVar8),CONCAT44(uVar7,uVar7),2);
      uVar12 = FloatVectorAdd(CONCAT44(puVar8[1],puVar8[1]),CONCAT44(uVar6,uVar6),2);
      *puVar8 = (int)lVar10;
      puVar8[1] = (int)uVar12;
    } while (iVar5 < *(int *)(param_1 + iVar2));
  }
  iVar2 = a;
  uVar11 = CONCAT44(in_r2,in_r2);
  uVar12 = CONCAT44((int)((ulonglong)lVar10 >> 0x20),*(undefined4 *)(invWeight + param_1));
  uVar13 = FloatVectorMult(uVar12,CONCAT44(puVar8[1],puVar8[1]),2,0x20);
  uVar12 = FloatVectorMult(uVar12,CONCAT44(*puVar8,*puVar8),2,0x20);
  *puVar8 = (int)uVar12;
  puVar8[1] = (int)uVar13;
  iVar1 = v;
  puVar4 = (undefined4 *)(param_1 + iVar2);
  uVar13 = FloatVectorMult(CONCAT44(*puVar8,*puVar8),uVar11,2,0x20);
  uVar12 = FloatVectorMult(CONCAT44(puVar8[1],puVar8[1]),uVar11,2,0x20);
  puVar8 = (undefined4 *)(param_1 + v);
  *puVar4 = (int)uVar13;
  puVar4[1] = (int)uVar12;
  iVar3 = posDelta;
  uVar6 = *(undefined4 *)(param_1 + iVar2);
  uVar7 = *(undefined4 *)(param_1 + iVar1);
  uVar12 = FloatVectorAdd(CONCAT44(uVar7,uVar7),CONCAT44(uVar6,uVar6),2);
  uVar13 = FloatVectorAdd(CONCAT44(puVar8[1],puVar8[1]),CONCAT44(puVar4[1],puVar4[1]),2);
  *puVar8 = (int)uVar12;
  puVar8[1] = (int)uVar13;
  iVar2 = pos;
  uVar6 = *(undefined4 *)(param_1 + iVar1);
  uVar12 = FloatVectorMult(CONCAT44(puVar8[1],puVar8[1]),uVar11,2,0x20);
  puVar4 = (undefined4 *)(param_1 + iVar3);
  uVar13 = FloatVectorMult(CONCAT44(uVar6,uVar6),uVar11,2,0x20);
  *puVar4 = (int)uVar13;
  puVar4[1] = (int)uVar12;
  uVar6 = *(undefined4 *)(param_1 + iVar3);
  uVar7 = *(undefined4 *)(param_1 + iVar2);
  puVar8 = (undefined4 *)(param_1 + iVar2);
  uVar12 = FloatVectorAdd(CONCAT44(uVar7,uVar7),CONCAT44(uVar6,uVar6),2);
  uVar13 = FloatVectorAdd(CONCAT44(puVar8[1],puVar8[1]),CONCAT44(puVar4[1],puVar4[1]),2);
  *puVar8 = (int)uVar12;
  puVar8[1] = (int)uVar13;
  return;
}



// ===== -[MaterialPoint applyImpulse:Delta:] @ 0x9066d =====

/* Function Stack Size: 0x14 bytes */

void __thiscall
MaterialPoint::applyImpulse_Delta_
          (MaterialPoint *this,ID param_1,SEL param_2,Vector param_3,float param_4)

{
  MaterialPoint *pMVar1;
  float in_r3;
  undefined4 in_s5;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 in_stack_00000000;
  
  if ((float)param_2 == 0.0 && ((float)param_2 == 0.0 && in_r3 == 0.0)) {
    return;
  }
  uVar2 = FloatVectorMult(CONCAT44(in_r3,in_r3),CONCAT44(in_s5,in_stack_00000000),2,0x20);
  uVar3 = FloatVectorMult(CONCAT44(param_2,param_2),CONCAT44(in_s5,in_stack_00000000),2,0x20);
  pMVar1 = this + pos;
  uVar3 = FloatVectorAdd(uVar3,CONCAT44(*(undefined4 *)(this + pos),*(undefined4 *)(this + pos)),2);
  uVar2 = FloatVectorAdd(uVar2,CONCAT44(*(undefined4 *)(pMVar1 + 4),*(undefined4 *)(pMVar1 + 4)),2);
  *(int *)pMVar1 = (int)uVar3;
  *(int *)(pMVar1 + 4) = (int)uVar2;
  return;
}



// ===== -[MaterialPoint drawForces] @ 0x906c1 =====

/* Function Stack Size: 0x8 bytes */

void MaterialPoint::drawForces(ID param_1,SEL param_2)

{
  return;
}



// ===== -[MaterialPoint pos] @ 0x906c5 =====

/* Function Stack Size: 0x8 bytes */

Vector MaterialPoint::pos(ID param_1,SEL param_2)

{
  float extraout_s1;
  Vector VVar1;
  
  VVar1.field0_0x0 = (float)_objc_copyStruct(param_1,param_2 + pos,8,1,0);
  VVar1.field1_0x4 = extraout_s1;
  return VVar1;
}



// ===== -[MaterialPoint setPos:] @ 0x906e9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall MaterialPoint::setPos_(MaterialPoint *this,ID param_1,SEL param_2,Vector param_3)

{
  SEL local_10 [2];
  
  local_10[0] = param_2;
  _objc_copyStruct(param_3.field0_0x0,this + pos,local_10,8,1,0);
  return;
}



// ===== -[MaterialPoint posDelta] @ 0x90715 =====

/* Function Stack Size: 0x8 bytes */

Vector MaterialPoint::posDelta(ID param_1,SEL param_2)

{
  float extraout_s1;
  Vector VVar1;
  
  VVar1.field0_0x0 = (float)_objc_copyStruct(param_1,param_2 + posDelta,8,1,0);
  VVar1.field1_0x4 = extraout_s1;
  return VVar1;
}



// ===== -[MaterialPoint setPosDelta:] @ 0x90739 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall
MaterialPoint::setPosDelta_(MaterialPoint *this,ID param_1,SEL param_2,Vector param_3)

{
  SEL local_10 [2];
  
  local_10[0] = param_2;
  _objc_copyStruct(param_3.field0_0x0,this + posDelta,local_10,8,1,0);
  return;
}



// ===== -[MaterialPoint v] @ 0x90765 =====

/* Function Stack Size: 0x8 bytes */

Vector MaterialPoint::v(ID param_1,SEL param_2)

{
  float extraout_s1;
  Vector VVar1;
  
  VVar1.field0_0x0 = (float)_objc_copyStruct(param_1,param_2 + v,8,1,0);
  VVar1.field1_0x4 = extraout_s1;
  return VVar1;
}



// ===== -[MaterialPoint setV:] @ 0x90789 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall MaterialPoint::setV_(MaterialPoint *this,ID param_1,SEL param_2,Vector param_3)

{
  SEL local_10 [2];
  
  local_10[0] = param_2;
  _objc_copyStruct(param_3.field0_0x0,this + v,local_10,8,1,0);
  return;
}



// ===== -[MaterialPoint a] @ 0x907b5 =====

/* Function Stack Size: 0x8 bytes */

Vector MaterialPoint::a(ID param_1,SEL param_2)

{
  float extraout_s1;
  Vector VVar1;
  
  VVar1.field0_0x0 = (float)_objc_copyStruct(param_1,param_2 + a,8,1,0);
  VVar1.field1_0x4 = extraout_s1;
  return VVar1;
}



// ===== -[MaterialPoint setA:] @ 0x907d9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall MaterialPoint::setA_(MaterialPoint *this,ID param_1,SEL param_2,Vector param_3)

{
  SEL local_10 [2];
  
  local_10[0] = param_2;
  _objc_copyStruct(param_3.field0_0x0,this + a,local_10,8,1,0);
  return;
}



// ===== -[MaterialPoint weight] @ 0x90805 =====

/* Function Stack Size: 0x8 bytes */

float MaterialPoint::weight(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[MaterialPoint invWeight] @ 0x90815 =====

/* Function Stack Size: 0x8 bytes */

float MaterialPoint::invWeight(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[MaterialPoint setInvWeight:] @ 0x90825 =====

/* Function Stack Size: 0xc bytes */

void MaterialPoint::setInvWeight_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + invWeight) = in_r2;
  return;
}



// ===== -[MaterialPoint disableGravity] @ 0x90835 =====

/* Function Stack Size: 0x8 bytes */

bool MaterialPoint::disableGravity(ID param_1,SEL param_2)

{
  return *(byte *)(param_1 + disableGravity) & 1;
}



// ===== -[MaterialPoint setDisableGravity:] @ 0x90849 =====

/* Function Stack Size: 0xc bytes */

void MaterialPoint::setDisableGravity_(ID param_1,SEL param_2,bool param_3)

{
  *(char *)(param_1 + disableGravity) = (char)param_3;
  return;
}



