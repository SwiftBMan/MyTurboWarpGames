// Cut the Rope 2.6 (iOS) -[ CTRMover ] decompiled by Ghidra

// ===== -[CTRMover setPathFromString:andStart:] @ 0x68eb9 =====

/* Function Stack Size: 0x14 bytes */

void __thiscall
CTRMover::setPathFromString_andStart_
          (CTRMover *this,ID param_1,SEL param_2,ID param_3,Vector param_4)

{
  char cVar1;
  int iVar2;
  float fVar3;
  undefined *puVar4;
  undefined *op;
  undefined *puVar5;
  undefined *op_00;
  undefined *puVar6;
  ID IVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  ID IVar10;
  ID self;
  float fVar11;
  float fVar12;
  uint uVar13;
  int iVar14;
  uint in_fpscr;
  Vector extraout_d0;
  Vector VVar15;
  undefined8 unaff_d8;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  double dVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  float in_stack_00000000;
  
  puVar5 = PTR_s_characterAtIndex__003832b4;
  IVar7 = _objc_msgSend((ID)param_2,PTR_s_characterAtIndex__003832b4,param_4.field0_0x0,0);
  puVar6 = PTR_s_addPathPoint__003832c4;
  if (IVar7 == 0x52) {
    _objc_msgSend((ID)param_2,puVar5,1);
    IVar7 = _objc_msgSend((ID)param_2,PTR_s_substringFromIndex__00382a08,2);
    cVar1 = *PTR_DAT_00320914;
    IVar7 = _objc_msgSend(IVar7,PTR_s_intValue_00382180);
    puVar5 = PTR_s_addPathPoint__003832c4;
    dVar19 = (double)VectorSignedToFloat(IVar7,(byte)(in_fpscr >> 0x16) & 3);
    if (cVar1 != '\0') {
      dVar19 = dVar19 + dVar19;
    }
    iVar2 = (int)(longlong)dVar19;
    dVar19 = (double)VectorSignedToFloat(iVar2 / 2,(byte)(in_fpscr >> 0x16) & 3);
    uVar16 = FloatVectorNeg(CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                                     (float)(DAT_00069190 / dVar19)),2,2);
    if (1 < iVar2) {
      uVar18 = FixedToFP(CONCAT44(iVar2,iVar2),0,0,0,0x20);
      uVar17 = 0;
      iVar14 = 0;
      do {
        uVar8 = _cosf((int)uVar17);
        uVar9 = _sinf((int)uVar17);
        uVar21 = FloatVectorMult(uVar18,CONCAT44(uVar8,uVar8),2,0x20);
        uVar20 = FloatVectorMult(uVar18,CONCAT44(uVar9,uVar9),2,0x20);
        VVar15 = (Vector)FloatVectorAdd(CONCAT44(param_3,param_3),uVar21,2);
        FloatVectorAdd(CONCAT44(in_stack_00000000,in_stack_00000000),uVar20,2);
        Mover::addPathPoint_((Mover *)this,(ID)puVar5,(SEL)VVar15.field0_0x0,VVar15);
        uVar17 = FloatVectorAdd(uVar16,uVar17,2);
        iVar14 = iVar14 + 1;
      } while (iVar14 < iVar2 / 2);
    }
  }
  else {
    Mover::addPathPoint_((Mover *)this,(ID)PTR_s_addPathPoint__003832c4,(SEL)param_3,extraout_d0);
    puVar4 = PTR_s_length_003822e0;
    IVar7 = _objc_msgSend((ID)param_2,PTR_s_length_003822e0);
    IVar7 = _objc_msgSend((ID)param_2,puVar5,IVar7 - 1);
    if (IVar7 == 0x2c) {
      IVar7 = _objc_msgSend((ID)param_2,puVar4);
      param_2 = (SEL)_objc_msgSend((ID)param_2,PTR_s_substringToIndex__00382338,IVar7 - 1);
    }
    IVar7 = _objc_msgSend((ID)param_2,PTR_s_componentsSeparatedByString__00382930,&cf__);
    puVar5 = PTR_s_count_00382254;
    IVar10 = _objc_msgSend(IVar7,PTR_s_count_00382254);
    if ((IVar10 & 1) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRGameObject.m"
                   ,0x57,"-[CTRMover setPathFromString:andStart:]");
    }
    IVar10 = _objc_msgSend(IVar7,puVar5);
    op_00 = PTR_s_objectAtIndex__00382410;
    op = PTR_s_floatValue_00382184;
    puVar4 = PTR_DAT_00320914;
    if (IVar10 != 0) {
      uVar13 = 0;
      do {
        IVar10 = _objc_msgSend(IVar7,op_00,uVar13);
        self = _objc_msgSend(IVar7,op_00);
        cVar1 = *puVar4;
        fVar11 = (float)_objc_msgSend(IVar10,op);
        if (cVar1 != '\0') {
          fVar11 = fVar11 + fVar11;
        }
        cVar1 = *puVar4;
        fVar12 = (float)_objc_msgSend(self,op);
        fVar3 = fVar12;
        if (cVar1 != '\0') {
          fVar3 = fVar12 + fVar12;
        }
        VVar15.field1_0x4 = fVar12;
        VVar15.field0_0x0 = in_stack_00000000 + fVar3;
        Mover::addPathPoint_((Mover *)this,(ID)puVar6,(SEL)((float)param_3 + fVar11),VVar15);
        IVar10 = _objc_msgSend(IVar7,puVar5);
        uVar13 = uVar13 + 2;
      } while (uVar13 < IVar10);
    }
  }
  return;
}



