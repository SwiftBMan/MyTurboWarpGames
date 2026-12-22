// Cut the Rope 2.6 (iOS) -[ Pump ] decompiled by Ghidra

// ===== -[Pump updateRotation] @ 0x7bd39 =====

/* Function Stack Size: 0x8 bytes */

void Pump::updateRotation(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  double *pdVar7;
  float *pfVar8;
  float fVar9;
  double dVar10;
  undefined4 local_30;
  float local_2c;
  undefined4 local_28;
  float local_24;
  
  iVar2 = t2;
  iVar1 = t1;
  iVar3 = *(int *)PTR_bb_00320b60;
  pfVar4 = (float *)(param_1 + *(int *)PTR_x_00320964);
  pfVar5 = (float *)(param_1 + t1);
  pfVar8 = (float *)(param_1 + t2);
  *pfVar5 = *pfVar4 - *(float *)(iVar3 + param_1 + 8) * 0.5;
  pfVar6 = (float *)(param_1 + *(int *)PTR_y_00320968);
  *pfVar8 = *pfVar4 + *(float *)(iVar3 + param_1 + 8) * 0.5;
  dVar10 = DAT_0007be90;
  fVar9 = *pfVar6;
  pfVar8[1] = fVar9;
  pfVar5[1] = fVar9;
  pdVar7 = (double *)(param_1 + angle);
  dVar10 = ((double)*(float *)(*(int *)PTR_rotation_003209c0 + param_1) * dVar10) / DAT_0007be98;
  *pdVar7 = dVar10;
  FUN_0007b5ec(&local_28,*(undefined4 *)(param_1 + iVar1),pfVar5[1],SUB84(dVar10,0),
               (int)((ulonglong)dVar10 >> 0x20),*pfVar4,*pfVar6);
  *(undefined4 *)(param_1 + iVar1) = local_28;
  pfVar5[1] = local_24;
  dVar10 = *pdVar7;
  FUN_0007b5ec(*pfVar4,&local_30,*(undefined4 *)(param_1 + iVar2),pfVar8[1],SUB84(dVar10,0),
               (int)((ulonglong)dVar10 >> 0x20),*pfVar4,*pfVar6);
  *(undefined4 *)(param_1 + iVar2) = local_30;
  pfVar8[1] = local_2c;
  return;
}



// ===== -[Pump minScale] @ 0x7bea1 =====

/* Function Stack Size: 0x8 bytes */

float Pump::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Pump maxScale] @ 0x7bea9 =====

/* Function Stack Size: 0x8 bytes */

float Pump::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Pump collisionRadius] @ 0x7beb1 =====

/* Function Stack Size: 0x8 bytes */

float Pump::collisionRadius(ID param_1,SEL param_2)

{
  return (float)((double)*(float *)(param_1 + *(int *)PTR_width_00320960) * DAT_0007bee0);
}



// ===== -[Pump bindPoint] @ 0x7bee9 =====

/* Function Stack Size: 0x8 bytes */

Vector Pump::bindPoint(ID param_1,SEL param_2)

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
  dVar3 = ((double)*(float *)(param_2 + *(int *)PTR_rotation_003209c0) * DAT_0007bfb8) /
          DAT_0007bfc8;
  FUN_0007b57c(&local_20,
               (float)((double)*(float *)(param_2 + *(int *)PTR_width_00320960) * DAT_0007bfc0 *
                      (double)*(float *)(param_2 + *(int *)PTR_scaleX_00320958)),0,SUB84(dVar3,0),
               (int)((ulonglong)dVar3 >> 0x20));
  VVar1 = (Vector)FloatVectorAdd(CONCAT44(extraout_s5,local_18),CONCAT44(extraout_s1,local_20),2);
  uVar2 = FloatVectorAdd(CONCAT44(extraout_s7,local_14),CONCAT44(extraout_s3,local_1c),2);
  *(float *)param_1 = VVar1.field0_0x0;
  *(int *)(param_1 + 4) = (int)uVar2;
  return VVar1;
}



// ===== -[Pump setBindPoint:] @ 0x7bfd1 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Pump::setBindPoint_(Pump *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined4 in_r3;
  undefined4 extraout_s1;
  Vector VVar1;
  undefined4 extraout_s3;
  double dVar2;
  undefined4 local_1c;
  undefined4 local_18;
  
  dVar2 = ((double)*(float *)(this + *(int *)PTR_rotation_003209c0) * DAT_0007c090) / DAT_0007c0a0;
  FUN_0007b57c(&local_1c,
               (float)((double)*(float *)(this + *(int *)PTR_width_00320960) * DAT_0007c098 *
                      (double)*(float *)(this + *(int *)PTR_scaleX_00320958)),0,SUB84(dVar2,0),
               (int)((ulonglong)dVar2 >> 0x20));
  VVar1 = (Vector)FloatVectorSub(CONCAT44(param_2,param_2),CONCAT44(extraout_s1,local_1c),2,0x20);
  FloatVectorSub(CONCAT44(in_r3,in_r3),CONCAT44(extraout_s3,local_18),2,0x20);
  BaseElement::setPosition_
            ((BaseElement *)this,(ID)PTR_s_setPosition__003827c8,(SEL)VVar1.field0_0x0,VVar1);
  return;
}



// ===== -[Pump willBind] @ 0x7c0a9 =====

/* Function Stack Size: 0x8 bytes */

void Pump::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Pump isDrawnByTransporter] @ 0x7c0bd =====

/* Function Stack Size: 0x8 bytes */

bool Pump::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Pump positionOnTransporter] @ 0x7c0cd =====

/* Function Stack Size: 0x8 bytes */

float Pump::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Pump setPositionOnTransporter:] @ 0x7c0dd =====

/* Function Stack Size: 0xc bytes */

void Pump::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



