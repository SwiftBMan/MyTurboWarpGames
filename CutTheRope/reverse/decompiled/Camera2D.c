// Cut the Rope 2.6 (iOS) -[ Camera2D ] decompiled by Ghidra

// ===== -[Camera2D initWithSpeed:andType:] @ 0x80871 =====

/* Function Stack Size: 0x10 bytes */

ID Camera2D::initWithSpeed_andType_(ID param_1,SEL param_2,float param_3,int param_4)

{
  ID IVar1;
  undefined4 in_r3;
  ID local_24;
  undefined *local_20;
  
  local_20 = PTR_Camera2D_003889c8;
  local_24 = param_1;
  IVar1 = NSObject::init((ID)&local_24,PTR_s_init_00382150,param_3);
  if (IVar1 != 0) {
    if ((float)param_4 <= 0.0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/Camera2D.m"
                   ,0x18,"-[Camera2D initWithSpeed:andType:]");
    }
    *(int *)(speed + IVar1) = param_4;
    *(undefined4 *)(IVar1 + type) = in_r3;
  }
  return IVar1;
}



// ===== -[Camera2D moveToX:Y:Immediate:] @ 0x80905 =====

/* Function Stack Size: 0x14 bytes */

void Camera2D::moveToX_Y_Immediate_(ID param_1,SEL param_2,float param_3,float param_4,bool param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 in_r3;
  undefined8 uVar7;
  undefined4 extraout_s1;
  undefined8 uVar8;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  undefined8 uVar9;
  int in_stack_00000000;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar1 = target;
  iVar4 = param_1 + target;
  *(bool *)(param_1 + target) = param_5;
  *(undefined4 *)(iVar4 + 4) = in_r3;
  iVar3 = offset;
  iVar2 = pos;
  if (in_stack_00000000 == 0) {
    if (*(int *)(param_1 + type) == 0) {
      uVar5 = *(undefined4 *)(pos + param_1 + 4);
      uVar7 = FloatVectorSub(CONCAT44(*(undefined4 *)(param_1 + iVar1),
                                      *(undefined4 *)(param_1 + iVar1)),
                             CONCAT44(*(undefined4 *)(param_1 + pos),*(undefined4 *)(param_1 + pos))
                             ,2,0x20);
      uVar8 = FloatVectorSub(CONCAT44(*(undefined4 *)(iVar4 + 4),*(undefined4 *)(iVar4 + 4)),
                             CONCAT44(uVar5,uVar5),2,0x20);
      FUN_0007b4d0(&local_18,(int)uVar7,(int)uVar8);
      uVar7 = FloatVectorMult(CONCAT44(extraout_s5,*(undefined4 *)(speed + param_1)),
                              CONCAT44(extraout_s1,local_18),2,0x20);
      uVar8 = FloatVectorMult(CONCAT44(extraout_s5,*(undefined4 *)(speed + param_1)),
                              CONCAT44(extraout_s3,local_14),2,0x20);
      *(undefined4 *)(param_1 + iVar3) = (int)uVar7;
      ((undefined4 *)(param_1 + iVar3))[1] = (int)uVar8;
    }
    else if (*(int *)(param_1 + type) == 1) {
      uVar5 = *(undefined4 *)(pos + param_1 + 4);
      uVar8 = FloatVectorSub(CONCAT44(*(undefined4 *)(param_1 + iVar1),
                                      *(undefined4 *)(param_1 + iVar1)),
                             CONCAT44(*(undefined4 *)(param_1 + pos),*(undefined4 *)(param_1 + pos))
                             ,2,0x20);
      uVar7 = CONCAT44(param_4,*(undefined4 *)(param_1 + speed));
      uVar9 = FloatVectorSub(CONCAT44(*(undefined4 *)(iVar4 + 4),*(undefined4 *)(iVar4 + 4)),
                             CONCAT44(uVar5,uVar5),2,0x20);
      puVar6 = (undefined4 *)(param_1 + offset);
      uVar8 = FloatVectorMult(uVar7,uVar8,2,0x20);
      uVar7 = FloatVectorMult(uVar7,uVar9,2,0x20);
      *puVar6 = (int)uVar8;
      puVar6[1] = (int)uVar7;
    }
  }
  else {
    uVar5 = *(undefined4 *)(iVar4 + 4);
    *(undefined4 *)(param_1 + pos) = *(undefined4 *)(param_1 + iVar1);
    *(undefined4 *)(param_1 + iVar2 + 4) = uVar5;
  }
  return;
}



// ===== -[Camera2D update:] @ 0x80a41 =====

/* Function Stack Size: 0xc bytes */

void Camera2D::update_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  float fVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  float fVar5;
  undefined4 in_r2;
  undefined4 *puVar6;
  undefined4 *puVar7;
  float *pfVar8;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  float fVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  
  iVar1 = pos;
  puVar7 = (undefined4 *)(param_1 + pos);
  fVar5 = *(float *)(param_1 + pos);
  puVar6 = (undefined4 *)(param_1 + target);
  fVar2 = (float)puVar7[1];
  if ((fVar5 != *(float *)(param_1 + target)) || (fVar2 != (float)puVar6[1])) {
    pfVar8 = (float *)(param_1 + offset);
    uVar11 = FloatVectorMult(CONCAT44(*(undefined4 *)(param_1 + offset),
                                      *(undefined4 *)(param_1 + offset)),CONCAT44(in_r2,in_r2),2,
                             0x20);
    uVar11 = FloatVectorAdd(CONCAT44(fVar5,fVar5),uVar11,2);
    uVar10 = FloatVectorMult(CONCAT44(pfVar8[1],pfVar8[1]),CONCAT44(in_r2,in_r2),2,0x20);
    uVar3 = (undefined4)uVar11;
    *puVar7 = uVar3;
    uVar11 = FloatVectorAdd(CONCAT44(fVar2,fVar2),uVar10,2);
    puVar7[1] = (int)uVar11;
    uVar3 = _roundf(uVar3,uVar3);
    uVar4 = puVar7[1];
    *(undefined4 *)(param_1 + iVar1) = uVar3;
    uVar4 = _roundf(uVar4);
    puVar7[1] = uVar4;
    fVar9 = *pfVar8;
    uVar11 = FloatVectorSub(CONCAT44(extraout_s1,*puVar6),CONCAT44(uVar3,uVar3),2,0x20);
    fVar5 = (float)uVar11;
    fVar2 = fVar9;
    if (fVar9 >= 0.0) {
      fVar2 = fVar5;
    }
    if (((fVar9 < 0.0 || fVar5 < 0.0) == NAN(fVar2)) ||
       (fVar9 < 0.0 && (fVar9 < 0.0 && fVar5 < 0.0))) {
      fVar9 = pfVar8[1];
      uVar11 = FloatVectorSub(CONCAT44(extraout_s3,puVar6[1]),
                              CONCAT44((int)((ulonglong)uVar11 >> 0x20),puVar7[1]),2,0x20);
      fVar5 = (float)uVar11;
      fVar2 = fVar9;
      if (fVar9 >= 0.0) {
        fVar2 = fVar5;
      }
      if ((fVar9 < 0.0 || fVar5 < 0.0) == NAN(fVar2)) {
        return;
      }
      if (fVar9 < 0.0 && (fVar9 < 0.0 && fVar5 < 0.0)) {
        return;
      }
    }
    uVar3 = puVar6[1];
    *puVar7 = *puVar6;
    puVar7[1] = uVar3;
  }
  return;
}



// ===== -[Camera2D applyCameraTransformation] @ 0x80b79 =====

/* Function Stack Size: 0x8 bytes */

void Camera2D::applyCameraTransformation(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287656. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287658 + DAT_00287658))
            (*(uint *)(param_1 + pos) ^ 0x80000000,*(uint *)(param_1 + pos + 4) ^ 0x80000000,0);
  return;
}



// ===== -[Camera2D cancelCameraTransformation] @ 0x80b99 =====

/* Function Stack Size: 0x8 bytes */

void Camera2D::cancelCameraTransformation(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287656. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287658 + DAT_00287658))
            (*(undefined4 *)(param_1 + pos),*(undefined4 *)(param_1 + pos + 4),0);
  return;
}



