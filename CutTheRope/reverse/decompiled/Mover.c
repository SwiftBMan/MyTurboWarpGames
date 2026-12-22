// Cut the Rope 2.6 (iOS) -[ Mover ] decompiled by Ghidra

// ===== -[Mover initWithPathCapacity:MoveSpeed:RotateSpeed:] @ 0x82031 =====

/* Function Stack Size: 0x14 bytes */

ID Mover::initWithPathCapacity_MoveSpeed_RotateSpeed_
             (ID param_1,SEL param_2,int param_3,int param_4,int param_5)

{
  ID IVar1;
  void *pvVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined8 uVar6;
  ID local_24;
  undefined *local_20;
  
  local_20 = PTR_Mover_003889d4;
  local_24 = param_1;
  IVar1 = NSObject::init((ID)&local_24,PTR_s_init_00382150);
  iVar3 = pathCapacity;
  if (IVar1 != 0) {
    uVar6 = FixedToFP(CONCAT44(param_5,param_5),0,0,0,0x20);
    *(undefined4 *)(IVar1 + pathLen) = 0;
    *(int *)(IVar1 + iVar3) = param_3;
    *(int *)(rotateSpeed + IVar1) = (int)uVar6;
    if (0 < *(int *)(IVar1 + iVar3)) {
      pvVar2 = _malloc(*(int *)(IVar1 + iVar3) << 3);
      *(void **)(IVar1 + path) = pvVar2;
      pvVar2 = _malloc(*(int *)(IVar1 + iVar3) << 2);
      iVar5 = moveSpeed;
      *(void **)(IVar1 + moveSpeed) = pvVar2;
      if (0 < *(int *)(IVar1 + iVar3)) {
        iVar3 = *(int *)(IVar1 + iVar3);
        uVar6 = FixedToFP(CONCAT44(param_4,param_4),0,0,0,0x20);
        puVar4 = *(undefined4 **)(IVar1 + iVar5);
        iVar5 = 0;
        do {
          iVar5 = iVar5 + 1;
          *puVar4 = (int)uVar6;
          puVar4 = puVar4 + 1;
        } while (iVar5 < iVar3);
      }
    }
    *(undefined1 *)(IVar1 + paused) = 0;
  }
  return IVar1;
}



// ===== -[Mover setMoveSpeed:] @ 0x82111 =====

/* Function Stack Size: 0xc bytes */

void Mover::setMoveSpeed_(ID param_1,SEL param_2,float param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 in_r2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + pathCapacity);
  if (iVar2 < 1) {
    return;
  }
  puVar1 = *(undefined4 **)(param_1 + moveSpeed);
  iVar3 = 0;
  do {
    iVar3 = iVar3 + 1;
    *puVar1 = in_r2;
    puVar1 = puVar1 + 1;
  } while (iVar3 < iVar2);
  return;
}



// ===== -[Mover setPathFromString:andStart:] @ 0x82149 =====

/* Function Stack Size: 0x14 bytes */

void __thiscall
Mover::setPathFromString_andStart_(Mover *this,ID param_1,SEL param_2,ID param_3,Vector param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  undefined *puVar3;
  ID IVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  uint uVar10;
  uint in_fpscr;
  Vector extraout_d0;
  Vector VVar11;
  undefined8 unaff_d8;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  double dVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined4 in_stack_00000000;
  
  puVar2 = PTR_s_characterAtIndex__003832b4;
  IVar4 = _objc_msgSend((ID)param_2,PTR_s_characterAtIndex__003832b4,param_4.field0_0x0,0);
  puVar3 = PTR_s_addPathPoint__003832c4;
  if (IVar4 == 0x52) {
    _objc_msgSend((ID)param_2,puVar2,1,in_stack_00000000);
    IVar4 = _objc_msgSend((ID)param_2,PTR_s_substringFromIndex__00382a08,2);
    IVar4 = _objc_msgSend(IVar4,PTR_s_intValue_00382180);
    puVar2 = PTR_s_addPathPoint__003832c4;
    dVar15 = (double)VectorSignedToFloat((int)IVar4 / 2,(byte)(in_fpscr >> 0x16) & 3);
    uVar12 = FloatVectorNeg(CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                                     (float)(DAT_000823c0 / dVar15)),2,2);
    if (1 < (int)IVar4) {
      uVar14 = FixedToFP(CONCAT44(IVar4,IVar4),0,0,0,0x20);
      uVar13 = 0;
      iVar9 = 0;
      do {
        uVar5 = _cosf((int)uVar13);
        uVar6 = _sinf((int)uVar13);
        uVar17 = FloatVectorMult(uVar14,CONCAT44(uVar5,uVar5),2,0x20);
        uVar16 = FloatVectorMult(uVar14,CONCAT44(uVar6,uVar6),2,0x20);
        VVar11 = (Vector)FloatVectorAdd(CONCAT44(param_3,param_3),uVar17,2);
        FloatVectorAdd(CONCAT44(in_stack_00000000,in_stack_00000000),uVar16,2);
        addPathPoint_(this,(ID)puVar2,(SEL)VVar11.field0_0x0,VVar11);
        uVar13 = FloatVectorAdd(uVar12,uVar13,2);
        iVar9 = iVar9 + 1;
      } while (iVar9 < (int)IVar4 / 2);
    }
  }
  else {
    addPathPoint_(this,(ID)PTR_s_addPathPoint__003832c4,(SEL)param_3,extraout_d0);
    puVar1 = PTR_s_length_003822e0;
    IVar4 = _objc_msgSend((ID)param_2,PTR_s_length_003822e0);
    IVar4 = _objc_msgSend((ID)param_2,puVar2,IVar4 - 1);
    if (IVar4 == 0x2c) {
      IVar4 = _objc_msgSend((ID)param_2,puVar1);
      param_2 = (SEL)_objc_msgSend((ID)param_2,PTR_s_substringToIndex__00382338,IVar4 - 1);
    }
    IVar4 = _objc_msgSend((ID)param_2,PTR_s_componentsSeparatedByString__00382930,&cf__);
    puVar2 = PTR_s_count_00382254;
    IVar7 = _objc_msgSend(IVar4,PTR_s_count_00382254);
    if ((IVar7 & 1) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/Mover.m"
                   ,0x4e,"-[Mover setPathFromString:andStart:]");
    }
    IVar7 = _objc_msgSend(IVar4,puVar2);
    op = PTR_s_objectAtIndex__00382410;
    puVar1 = PTR_s_floatValue_00382184;
    if (IVar7 != 0) {
      uVar10 = 0;
      do {
        IVar7 = _objc_msgSend(IVar4,op,uVar10);
        IVar8 = _objc_msgSend(IVar4,op,uVar10 + 1);
        IVar7 = _objc_msgSend(IVar7,puVar1);
        IVar8 = _objc_msgSend(IVar8,puVar1);
        VVar11 = (Vector)FloatVectorAdd(CONCAT44(param_3,param_3),CONCAT44(IVar7,IVar7),2);
        FloatVectorAdd(CONCAT44(in_stack_00000000,in_stack_00000000),CONCAT44(IVar8,IVar8),2);
        addPathPoint_(this,(ID)puVar3,(SEL)VVar11.field0_0x0,VVar11);
        IVar7 = _objc_msgSend(IVar4,puVar2);
        uVar10 = uVar10 + 2;
      } while (uVar10 < IVar7);
    }
  }
  return;
}



// ===== -[Mover addPathPoint:] @ 0x823c9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Mover::addPathPoint_(Mover *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  int iVar3;
  
  iVar1 = pathLen;
  iVar3 = *(int *)(this + pathLen);
  *(int *)(this + pathLen) = iVar3 + 1;
  iVar2 = *(int *)(this + path);
  *(SEL *)(iVar2 + iVar3 * 8) = param_2;
  *(undefined4 *)(iVar2 + iVar3 * 8 + 4) = in_r3;
  if (*(int *)(this + pathCapacity) < *(int *)(this + iVar1)) {
    FUN_0006462c(param_3.field0_0x0,&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/Mover.m"
                 ,0x5b,"-[Mover addPathPoint:]");
    return;
  }
  return;
}



// ===== -[Mover start] @ 0x82445 =====

/* Function Stack Size: 0x8 bytes */

void Mover::start(ID param_1,SEL param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = pos;
  if (*(int *)(param_1 + pathLen) < 1) {
    return;
  }
  uVar2 = (*(undefined4 **)(param_1 + path))[1];
  *(undefined4 *)(param_1 + pos) = **(undefined4 **)(param_1 + path);
  *(undefined4 *)(iVar1 + param_1 + 4) = uVar2;
  *(undefined4 *)(param_1 + targetPoint) = 1;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_calculateOffset_003835a4);
  return;
}



// ===== -[Mover pause] @ 0x824a5 =====

/* Function Stack Size: 0x8 bytes */

int __thiscall Mover::pause(Mover *this)

{
  this[paused] = (Mover)0x1;
  return (int)this;
}



// ===== -[Mover unpause] @ 0x824b9 =====

/* Function Stack Size: 0x8 bytes */

void Mover::unpause(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + paused) = 0;
  return;
}



// ===== -[Mover setRotateSpeed:] @ 0x824cd =====

/* Function Stack Size: 0xc bytes */

void Mover::setRotateSpeed_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + rotateSpeed) = in_r2;
  return;
}



// ===== -[Mover jumpToPoint:] @ 0x824dd =====

/* Function Stack Size: 0xc bytes */

void Mover::jumpToPoint_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (((int)param_3 < 0) || (*(int *)(param_1 + pathLen) <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/Mover.m"
                 ,0x79,"-[Mover jumpToPoint:]");
  }
  *(int *)(param_1 + targetPoint) = param_3;
  iVar1 = pos;
  uVar2 = *(undefined4 *)(*(int *)(param_1 + path) + param_3 * 8 + 4);
  *(undefined4 *)(param_1 + pos) = *(undefined4 *)(*(int *)(param_1 + path) + param_3 * 8);
  *(undefined4 *)(iVar1 + param_1 + 4) = uVar2;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_calculateOffset_003835a4);
  return;
}



// ===== -[Mover calculateOffset] @ 0x82571 =====

/* Function Stack Size: 0x8 bytes */

void Mover::calculateOffset(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined8 in_d0;
  undefined8 uVar5;
  undefined4 extraout_s1;
  undefined8 in_d1;
  undefined8 uVar6;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  undefined4 local_1c;
  undefined4 local_18;
  
  iVar2 = offset;
  iVar1 = targetPoint;
  puVar4 = (undefined4 *)(*(int *)(param_1 + path) + *(int *)(param_1 + targetPoint) * 8);
  uVar3 = *(undefined4 *)(pos + param_1 + 4);
  uVar5 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d0 >> 0x20),*puVar4),
                         CONCAT44(*(undefined4 *)(param_1 + pos),*(undefined4 *)(param_1 + pos)),2,
                         0x20);
  uVar6 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d1 >> 0x20),puVar4[1]),CONCAT44(uVar3,uVar3),2
                         ,0x20);
  FUN_0007b4d0(&local_1c,(int)uVar5,(int)uVar6);
  uVar3 = *(undefined4 *)(*(int *)(param_1 + moveSpeed) + *(int *)(param_1 + iVar1) * 4);
  uVar5 = FloatVectorMult(CONCAT44(extraout_s5,uVar3),CONCAT44(extraout_s1,local_1c),2,0x20);
  uVar6 = FloatVectorMult(CONCAT44(extraout_s5,uVar3),CONCAT44(extraout_s3,local_18),2,0x20);
  *(undefined4 *)(param_1 + iVar2) = (int)uVar5;
  ((undefined4 *)(param_1 + iVar2))[1] = (int)uVar6;
  return;
}



// ===== -[Mover setMoveSpeed:forPoint:] @ 0x82619 =====

/* Function Stack Size: 0x10 bytes */

void Mover::setMoveSpeed_forPoint_(ID param_1,SEL param_2,float param_3,int param_4)

{
  int in_r3;
  
  if ((in_r3 < 0) || (*(int *)(param_1 + pathCapacity) <= in_r3)) {
    FUN_0006462c(param_3,&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/Mover.m"
                 ,0x88,"-[Mover setMoveSpeed:forPoint:]");
  }
  *(int *)(*(int *)(param_1 + moveSpeed) + in_r3 * 4) = param_4;
  return;
}



// ===== -[Mover setMoveReverse:] @ 0x82685 =====

/* Function Stack Size: 0xc bytes */

void Mover::setMoveReverse_(ID param_1,SEL param_2,bool param_3)

{
  *(char *)(param_1 + reverse) = (char)param_3;
  return;
}



// ===== -[Mover update:] @ 0x82695 =====

/* Function Stack Size: 0xc bytes */

void Mover::update_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  float fVar5;
  undefined4 in_r2;
  float fVar6;
  float fVar7;
  float *pfVar8;
  int iVar9;
  float *pfVar10;
  float fVar11;
  float fVar12;
  uint in_s1;
  longlong lVar13;
  longlong extraout_d0;
  undefined8 uVar14;
  undefined8 in_d2;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  
  iVar2 = overrun;
  iVar1 = pathLen;
  lVar13 = (ulonglong)in_s1 << 0x20;
  if (*(char *)(param_1 + paused) != '\0') {
    return;
  }
  uVar15 = CONCAT44(in_r2,in_r2);
  if (*(int *)(param_1 + pathLen) < 1) goto LAB_000828d4;
  iVar9 = *(int *)(param_1 + targetPoint);
  fVar11 = *(float *)(*(int *)(param_1 + path) + iVar9 * 8);
  fVar6 = *(float *)(param_1 + pos);
  fVar7 = *(float *)(param_1 + pos + 4);
  fVar12 = *(float *)(*(int *)(param_1 + path) + iVar9 * 8 + 4);
  lVar13 = CONCAT44(fVar11,fVar11);
  fVar5 = (float)((ulonglong)in_d2 >> 0x20);
  if ((fVar6 != fVar11) || (fVar5 = fVar7, fVar7 != fVar12)) {
    pfVar8 = (float *)(param_1 + overrun);
    uVar14 = uVar15;
    if (*pfVar8 != 0.0) {
      uVar14 = FloatVectorAdd(CONCAT44(fVar5,*pfVar8),uVar15,2);
      *pfVar8 = 0.0;
      fVar6 = *(float *)(param_1 + pos);
      fVar7 = *(float *)(param_1 + pos + 4);
    }
    iVar9 = offset;
    puVar3 = (undefined4 *)(pos + param_1);
    pfVar10 = (float *)(param_1 + offset);
    uVar16 = FloatVectorMult(uVar14,CONCAT44(*(undefined4 *)(param_1 + offset),
                                             *(undefined4 *)(param_1 + offset)),2,0x20);
    uVar16 = FloatVectorAdd(CONCAT44(fVar6,fVar6),uVar16,2);
    uVar17 = FloatVectorMult(uVar14,CONCAT44(pfVar10[1],pfVar10[1]),2,0x20);
    uVar14 = FloatVectorSub(lVar13,uVar16,2,0x20);
    uVar17 = FloatVectorAdd(CONCAT44(fVar7,fVar7),uVar17,2);
    *puVar3 = (int)uVar16;
    puVar3[1] = (int)uVar17;
    fVar7 = *pfVar10;
    fVar6 = (float)uVar14;
    fVar5 = fVar7;
    if (fVar7 >= 0.0) {
      fVar5 = fVar6;
    }
    if (((fVar7 < 0.0 || fVar6 < 0.0) == NAN(fVar5)) ||
       (fVar7 < 0.0 && (fVar7 < 0.0 && fVar6 < 0.0))) {
      fVar7 = pfVar10[1];
      uVar14 = FloatVectorSub(CONCAT44(fVar12,fVar12),
                              CONCAT44((int)((ulonglong)uVar14 >> 0x20),puVar3[1]),2,0x20);
      fVar6 = (float)uVar14;
      fVar5 = fVar7;
      if (fVar7 >= 0.0) {
        fVar5 = fVar6;
      }
      if (((fVar7 < 0.0 || fVar6 < 0.0) == NAN(fVar5)) ||
         (fVar7 < 0.0 && (fVar7 < 0.0 && fVar6 < 0.0))) goto LAB_000828d4;
    }
    uVar14 = FloatVectorSub(CONCAT44(*puVar3,*puVar3),lVar13,2,0x20);
    uVar16 = FloatVectorSub(CONCAT44(puVar3[1],puVar3[1]),CONCAT44(fVar12,fVar12),2,0x20);
    uVar4 = FUN_0007b494((int)uVar14,(int)uVar16);
    *(undefined4 *)(param_1 + iVar2) = uVar4;
    fVar5 = (float)FUN_0007b494(*(undefined4 *)(param_1 + iVar9),pfVar10[1]);
    *pfVar8 = *pfVar8 / fVar5;
    iVar2 = pos;
    *(float *)(param_1 + pos) = fVar11;
    *(float *)(iVar2 + param_1 + 4) = fVar12;
    iVar9 = *(int *)(param_1 + targetPoint);
  }
  iVar2 = targetPoint;
  if (*(char *)(param_1 + reverse) == '\0') {
    iVar9 = iVar9 + 1;
    *(int *)(param_1 + targetPoint) = iVar9;
    if (*(int *)(param_1 + iVar1) <= iVar9) {
      iVar9 = 0;
    }
LAB_000828c0:
    *(int *)(param_1 + iVar2) = iVar9;
  }
  else {
    *(int *)(param_1 + targetPoint) = iVar9 + -1;
    if (iVar9 < 1) {
      iVar9 = *(int *)(param_1 + iVar1) + -1;
      goto LAB_000828c0;
    }
  }
  calculateOffset(param_1,PTR_s_calculateOffset_003835a4);
  lVar13 = extraout_d0;
LAB_000828d4:
  if (*(float *)(rotateSpeed + param_1) != 0.0) {
    uVar15 = FloatVectorMult(CONCAT44((int)((ulonglong)lVar13 >> 0x20),
                                      *(float *)(rotateSpeed + param_1)),uVar15,2,0x20);
    *(double *)(angle + param_1) = (double)(float)uVar15 + *(double *)(angle + param_1);
  }
  return;
}



// ===== -[Mover dealloc] @ 0x82921 =====

/* Function Stack Size: 0x8 bytes */

void Mover::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  if (*(void **)(param_1 + path) != (void *)0x0) {
    _free(*(void **)(param_1 + path));
  }
  if (*(void **)(param_1 + moveSpeed) != (void *)0x0) {
    _free(*(void **)(param_1 + moveSpeed));
  }
  local_10 = PTR_Mover_003889d4;
  local_14 = param_1;
  NSObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



