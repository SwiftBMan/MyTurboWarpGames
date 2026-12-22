// Cut the Rope 2.6 (iOS) -[ FUN ] decompiled by Ghidra

// ===== -[FUN FUN_b9f54] @ 0xb9f54 =====

void FUN__FUN_b9f54(int param_1)

{
  undefined *puVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  longlong in_d0;
  uint extraout_s1;
  undefined4 uVar5;
  undefined4 in_s3;
  undefined4 extraout_s3;
  undefined4 in_s5;
  undefined4 extraout_s5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  puVar1 = PTR_DAT_00320980;
  cVar2 = *(char *)(param_1 + BaseElement::parentAnchor);
  if (cVar2 == -1) {
    *(undefined4 *)(BaseElement::drawX + param_1) = *(undefined4 *)(BaseElement::x + param_1);
    uVar3 = *(uint *)puVar1;
    in_d0 = CONCAT44((int)((ulonglong)in_d0 >> 0x20),*(undefined4 *)(BaseElement::y + param_1));
    *(undefined4 *)(param_1 + BaseElement::drawY) = *(undefined4 *)(BaseElement::y + param_1);
  }
  else {
    if (*(int *)(param_1 + BaseElement::parent) == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                   ,0x24,"void calculateTopLeft(BaseElement *)");
      in_d0 = (ulonglong)extraout_s1 << 0x20;
      cVar2 = *(char *)(param_1 + BaseElement::parentAnchor);
      in_s3 = extraout_s3;
      in_s5 = extraout_s5;
    }
    uVar3 = (uint)cVar2;
    uVar5 = (undefined4)((ulonglong)in_d0 >> 0x20);
    if ((uVar3 & *(uint *)PTR_DAT_003209a8) == 0) {
      if ((*(uint *)PTR_DAT_0032093c & uVar3) != 0) {
        uVar6 = FloatVectorMult(CONCAT44(in_s3,*(undefined4 *)
                                                (BaseElement::width +
                                                *(int *)(param_1 + BaseElement::parent))),
                                0x3f0000003f000000,2,0x20);
        uVar7 = FloatVectorAdd(CONCAT44(in_s5,*(undefined4 *)
                                               (*(int *)(param_1 + BaseElement::parent) +
                                               BaseElement::drawX)),
                               CONCAT44(uVar5,*(undefined4 *)(BaseElement::x + param_1)),2);
        in_d0 = FloatVectorAdd(uVar7,uVar6,2);
        goto LAB_000ba0a2;
      }
      if ((*(uint *)PTR_DAT_00320d9c & uVar3) != 0) {
        uVar6 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)
                                               (*(int *)(param_1 + BaseElement::parent) +
                                               BaseElement::drawX)),
                               CONCAT44(uVar5,*(undefined4 *)(BaseElement::x + param_1)),2);
        in_d0 = FloatVectorAdd(uVar6,CONCAT44(in_s5,*(undefined4 *)
                                                     (*(int *)(param_1 + BaseElement::parent) +
                                                     BaseElement::width)),2);
        goto LAB_000ba0a2;
      }
    }
    else {
      in_d0 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)
                                             (*(int *)(param_1 + BaseElement::parent) +
                                             BaseElement::drawX)),
                             CONCAT44(uVar5,*(undefined4 *)(BaseElement::x + param_1)),2);
LAB_000ba0a2:
      *(int *)(param_1 + BaseElement::drawX) = (int)in_d0;
    }
    uVar4 = (uint)*(char *)(param_1 + BaseElement::parentAnchor);
    uVar3 = *(uint *)PTR_DAT_00320980;
    uVar5 = (undefined4)((ulonglong)in_d0 >> 0x20);
    if ((uVar4 & uVar3) == 0) {
      if ((*(uint *)PTR_DAT_00320988 & uVar4) == 0) {
        if ((*(uint *)PTR_DAT_00320934 & uVar4) != 0) {
          uVar6 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)
                                                 (*(int *)(param_1 + BaseElement::parent) +
                                                 BaseElement::drawY)),
                                 CONCAT44(uVar5,*(undefined4 *)(BaseElement::y + param_1)),2);
          in_d0 = FloatVectorAdd(uVar6,CONCAT44(in_s5,*(undefined4 *)
                                                       (*(int *)(param_1 + BaseElement::parent) +
                                                       BaseElement::height)),2);
          *(int *)(param_1 + BaseElement::drawY) = (int)in_d0;
        }
        goto LAB_000ba156;
      }
      uVar6 = FloatVectorMult(CONCAT44(in_s3,*(undefined4 *)
                                              (BaseElement::height +
                                              *(int *)(param_1 + BaseElement::parent))),
                              0x3f0000003f000000,2,0x20);
      uVar7 = FloatVectorAdd(CONCAT44(in_s5,*(undefined4 *)
                                             (*(int *)(param_1 + BaseElement::parent) +
                                             BaseElement::drawY)),
                             CONCAT44(uVar5,*(undefined4 *)(BaseElement::y + param_1)),2);
      in_d0 = FloatVectorAdd(uVar7,uVar6,2);
    }
    else {
      in_d0 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)
                                             (*(int *)(param_1 + BaseElement::parent) +
                                             BaseElement::drawY)),
                             CONCAT44(uVar5,*(undefined4 *)(BaseElement::y + param_1)),2);
    }
    *(int *)(param_1 + BaseElement::drawY) = (int)in_d0;
  }
LAB_000ba156:
  uVar4 = (uint)*(char *)(param_1 + BaseElement::anchor);
  if ((uVar4 & uVar3) == 0) {
    uVar5 = (undefined4)((ulonglong)in_d0 >> 0x20);
    if ((*(uint *)PTR_DAT_00320988 & uVar4) == 0) {
      if ((*(uint *)PTR_DAT_00320934 & uVar4) == 0) goto LAB_000ba1ee;
      in_d0 = FloatVectorSub(CONCAT44(in_s3,*(undefined4 *)(param_1 + BaseElement::drawY)),
                             CONCAT44(uVar5,*(undefined4 *)(BaseElement::height + param_1)),2,0x20);
    }
    else {
      uVar6 = FloatVectorMult(CONCAT44(uVar5,*(undefined4 *)(BaseElement::height + param_1)),
                              0xbf000000bf000000,2,0x20);
      in_d0 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)(BaseElement::drawY + param_1)),uVar6,2);
    }
    *(int *)(BaseElement::drawY + param_1) = (int)in_d0;
  }
LAB_000ba1ee:
  uVar3 = (uint)*(char *)(param_1 + BaseElement::anchor);
  if ((uVar3 & *(uint *)PTR_DAT_003209a8) == 0) {
    uVar5 = (undefined4)((ulonglong)in_d0 >> 0x20);
    if ((*(uint *)PTR_DAT_0032093c & uVar3) == 0) {
      if ((*(uint *)PTR_DAT_00320d9c & uVar3) == 0) {
        return;
      }
      uVar6 = FloatVectorSub(CONCAT44(in_s3,*(undefined4 *)(param_1 + BaseElement::drawX)),
                             CONCAT44(uVar5,*(undefined4 *)(BaseElement::width + param_1)),2,0x20);
      uVar5 = (undefined4)uVar6;
    }
    else {
      uVar6 = FloatVectorMult(CONCAT44(uVar5,*(undefined4 *)(BaseElement::width + param_1)),
                              0xbf000000bf000000,2,0x20);
      uVar6 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)(BaseElement::drawX + param_1)),uVar6,2);
      uVar5 = (undefined4)uVar6;
    }
    *(undefined4 *)(BaseElement::drawX + param_1) = uVar5;
  }
  return;
}



// ===== -[FUN FUN_9f1dc] @ 0x9f1dc =====

undefined4
FUN__FUN_9f1dc(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  undefined8 in_d0;
  undefined8 uVar2;
  undefined8 in_d1;
  undefined8 uVar3;
  undefined8 in_d2;
  undefined8 uVar4;
  undefined8 in_d3;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar4 = CONCAT44((int)((ulonglong)in_d2 >> 0x20),
                   *(undefined4 *)(param_2 + *(int *)PTR__invWidth_00320fa8));
  uVar3 = CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                   *(undefined4 *)(param_2 + *(int *)PTR__invHeight_00320fa4));
  uVar6 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d0 >> 0x20),param_6),uVar3,2,0x20);
  uVar2 = FloatVectorMult(CONCAT44(param_3,param_3),uVar4,2,0x20);
  uVar3 = FloatVectorMult(CONCAT44(param_4,param_4),uVar3,2,0x20);
  uVar5 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d3 >> 0x20),param_5),uVar4,2,0x20);
  uVar4 = FloatVectorAdd(uVar3,uVar6,2);
  uVar1 = (undefined4)uVar2;
  *param_1 = uVar1;
  uVar2 = FloatVectorAdd(uVar2,uVar5,2);
  param_1[1] = (int)uVar3;
  param_1[2] = (int)uVar2;
  param_1[3] = (int)uVar3;
  param_1[4] = uVar1;
  param_1[5] = (int)uVar4;
  param_1[6] = (int)uVar2;
  param_1[7] = (int)uVar4;
  return uVar1;
}



// ===== -[FUN FUN_9f0a4] @ 0x9f0a4 =====

void FUN__FUN_9f0a4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                   undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  
  uVar2 = FloatVectorAdd(CONCAT44(param_2,param_2),CONCAT44(param_4,param_4),2);
  uVar3 = FloatVectorAdd(CONCAT44(param_1,param_1),CONCAT44(param_3,param_3),2);
  iVar1 = *(int *)PTR____stack_chk_guard_003208fc;
  local_30 = (undefined4)uVar3;
  local_24 = (undefined4)uVar2;
  local_38 = param_1;
  local_34 = param_2;
  local_2c = param_2;
  local_28 = local_30;
  local_20 = param_1;
  local_1c = local_24;
  local_18 = iVar1;
  FUN_0009f120(local_24,&local_38,4,param_5,param_6,param_7,param_8);
  if (iVar1 != local_18) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[FUN FUN_9f260] @ 0x9f260 =====

undefined4
FUN__FUN_9f260(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  float fVar4;
  uint extraout_s0;
  undefined8 uVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  
  uVar5 = FixedToFP(CONCAT44(param_4,param_4),0,0,0,0x20);
  fVar4 = (float)(DAT_0009f2f8 / (double)(float)uVar5);
  uVar1 = _cosf(fVar4);
  uVar2 = _sinf(fVar4);
  uVar6 = (ulonglong)extraout_s0;
  if (0 < param_4) {
    uVar10 = 0;
    uVar5 = CONCAT44(param_3,param_3);
    puVar3 = (undefined4 *)(param_5 + 4);
    do {
      uVar11 = FloatVectorMult(CONCAT44(uVar1,uVar1),uVar10,2,0x20);
      param_4 = param_4 + -1;
      uVar12 = FloatVectorMult(CONCAT44(uVar2,uVar2),uVar5,2,0x20);
      uVar6 = FloatVectorMult(CONCAT44(uVar2,uVar2),uVar10,2,0x20);
      uVar8 = FloatVectorMult(CONCAT44(uVar1,uVar1),uVar5,2,0x20);
      uVar7 = FloatVectorAdd(uVar5,CONCAT44(param_1,param_1),2);
      uVar9 = FloatVectorAdd(uVar10,CONCAT44(param_2,param_2),2);
      uVar10 = FloatVectorAdd(uVar12,uVar11,2);
      uVar5 = FloatVectorSub(uVar8,uVar6,2,0x20);
      puVar3[-1] = (int)uVar7;
      *puVar3 = (int)uVar9;
      puVar3 = puVar3 + 2;
    } while (param_4 != 0);
  }
  return (int)uVar6;
}



// ===== -[FUN FUN_8297c] @ 0x8297c =====

undefined4 FUN__FUN_8297c(float *param_1,float param_2,undefined4 param_3,undefined4 param_4)

{
  float fVar1;
  undefined8 in_d1;
  undefined8 uVar2;
  undefined8 uVar3;
  
  fVar1 = *param_1;
  uVar2 = CONCAT44((int)((ulonglong)in_d1 >> 0x20),fVar1);
  if (fVar1 == param_2) {
    return 0;
  }
  uVar3 = FloatVectorMult(CONCAT44(param_3,param_3),CONCAT44(param_4,param_4),2,0x20);
  if (param_2 <= fVar1) {
    uVar2 = FloatVectorSub(uVar2,uVar3,2,0x20);
    fVar1 = (float)uVar2;
    *param_1 = fVar1;
    if (param_2 <= fVar1) goto LAB_000829d6;
  }
  else {
    uVar2 = FloatVectorAdd(uVar3,uVar2,2);
    fVar1 = (float)uVar2;
    *param_1 = fVar1;
    if (fVar1 <= param_2) goto LAB_000829d6;
  }
  *param_1 = param_2;
  fVar1 = param_2;
LAB_000829d6:
  if (fVar1 == param_2) {
    return 1;
  }
  return 0;
}



