// Cut the Rope 2.6 (iOS) -[ Bungee ] decompiled by Ghidra

// ===== -[Bungee initWithHead:AtX:Y:Tail:AtTX:TY:andLength:] @ 0x73459 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[Bungee getLength] @ 0x737bd =====

/* Function Stack Size: 0x8 bytes */

int Bungee::getLength(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  ID IVar2;
  ID IVar3;
  int iVar4;
  int iVar5;
  ID IVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  
  iVar5 = *(int *)PTR_parts_00320b3c;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar5),PTR_s_count_00382254);
  op = PTR_s_objectAtIndex__00382410;
  puVar1 = PTR_pos_00320bdc;
  if ((int)IVar2 < 1) {
    iVar7 = 0;
  }
  else {
    iVar7 = 0;
    IVar6 = 0;
    uVar8 = 0;
    uVar9 = 0;
    do {
      IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar5),op,IVar6);
      if (0 < (int)IVar6) {
        iVar4 = *(int *)puVar1;
        uVar8 = FUN_0007b54c(uVar9,uVar8,*(undefined4 *)(IVar3 + iVar4),
                             *(undefined4 *)(iVar4 + IVar3 + 4));
        uVar10 = FixedToFP(CONCAT44(iVar7,iVar7),0,0,0,0x20);
        uVar10 = FloatVectorAdd(uVar10,CONCAT44(uVar8,uVar8),2);
        uVar10 = FPToFixed(uVar10,0,0,3,0x20);
        iVar7 = (int)uVar10;
      }
      iVar4 = *(int *)puVar1;
      IVar6 = IVar6 + 1;
      uVar9 = *(undefined4 *)(IVar3 + iVar4);
      uVar8 = *(undefined4 *)(iVar4 + IVar3 + 4);
    } while (IVar2 != IVar6);
  }
  return iVar7;
}



// ===== -[Bungee roll:] @ 0x7387d =====

/* Function Stack Size: 0xc bytes */

void Bungee::roll_(ID param_1,SEL param_2,float param_3)

{
  SEL in_r2;
  float in_s1;
  float in_s2;
  Vector VVar1;
  
  VVar1.field1_0x4 = in_s2;
  VVar1.field0_0x0 = in_s1;
  roll_placingWithOffset_
            ((Bungee *)param_1,(ID)PTR_s_roll_placingWithOffset__003833fc,in_r2,param_3,VVar1);
  return;
}



// ===== -[Bungee roll:placingWithOffset:] @ 0x738a1 =====
// decompile failed: Low-level Error: Overlapping input varnodes

// ===== -[Bungee rollBack:] @ 0x73b89 =====

/* Function Stack Size: 0xc bytes */

float Bungee::rollBack_(ID param_1,SEL param_2,float param_3)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op;
  undefined *op_00;
  ID IVar8;
  ID IVar9;
  double *pdVar10;
  float in_r2;
  int iVar11;
  ID IVar12;
  uint uVar13;
  undefined4 uVar14;
  int iVar15;
  uint in_fpscr;
  uint uVar16;
  float extraout_s0;
  float extraout_s0_00;
  undefined8 uVar17;
  ulonglong uVar18;
  float fVar19;
  undefined8 uVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  undefined8 local_c4;
  undefined8 local_bc;
  undefined8 local_b4;
  undefined8 uStack_ac;
  undefined1 auStack_a4 [64];
  int local_64;
  
  puVar5 = PTR_s_count_00382254;
  iVar11 = *(int *)PTR_parts_00320b3c;
  local_64 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar12 = *(ID *)(param_1 + iVar11);
  IVar8 = _objc_msgSend(IVar12,PTR_s_count_00382254,param_3);
  puVar6 = PTR_s_objectAtIndex__00382410;
  IVar8 = _objc_msgSend(IVar12,PTR_s_objectAtIndex__00382410,IVar8 - 2);
  iVar15 = tail;
  IVar8 = _objc_msgSend(*(ID *)(param_1 + tail),PTR_s_restLengthFor__00382b2c,IVar8);
  IVar12 = _objc_msgSend(*(ID *)(param_1 + iVar11),puVar5);
  op_00 = PTR_s_changeConstraintFrom_To_withRest_00383404;
  op = PTR_s_removeObjectAtIndex__00382d54;
  puVar7 = PTR_s_changeRestLengthTo_For__00382b34;
  puVar4 = PTR_DAT_00320914;
  uVar3 = DAT_00073ec0;
  dVar21 = DAT_00073ea8;
  uVar20 = CONCAT44(in_r2,in_r2);
  uVar13 = in_fpscr & 0xfffffff | (uint)(in_r2 < 0.0) << 0x1f | (uint)(in_r2 == 0.0) << 0x1e;
  uVar16 = uVar13 | (uint)NAN(in_r2) << 0x1c;
  bVar2 = (byte)(uVar13 >> 0x18);
  if (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar16 >> 0x1c) & 1)) {
    uVar17 = FPToFixed(CONCAT44(IVar8,IVar8),0,0,3,0x20);
    uVar14 = (undefined4)uVar17;
    do {
      while( true ) {
        cVar1 = *puVar4;
        dVar23 = 30.0;
        if (cVar1 != '\0') {
          dVar23 = dVar21;
        }
        dVar22 = (double)(float)uVar20;
        uVar17 = FixedToFP(CONCAT44(uVar14,uVar14),0,0,0,0x20);
        uVar13 = uVar16 & 0xfffffff | (uint)(dVar22 < dVar23) << 0x1f;
        uVar16 = uVar13 | (uint)(NAN(dVar22) || NAN(dVar23)) << 0x1c;
        if ((byte)(uVar13 >> 0x1f) == ((byte)(uVar16 >> 0x1c) & 1)) break;
        uVar20 = FloatVectorSub(uVar17,uVar20,2,0x20);
        uVar18 = FPToFixed(uVar20,0,0,3,0x20);
        if (0 < (int)uVar18) {
          IVar8 = _objc_msgSend(*(ID *)(param_1 + iVar11),puVar6,IVar12 - 2);
          uVar20 = FixedToFP((uVar18 << 0x20) + (uVar18 & 0xffffffff),0,0,0,0x20);
          _objc_msgSend(*(ID *)(param_1 + iVar15),puVar7,(int)uVar20,IVar8);
          goto LAB_00073d92;
        }
        dVar22 = (double)VectorSignedToFloat((int)uVar18,(byte)(uVar16 >> 0x16) & 3);
        uVar20 = 0x41f0000041f00000;
        if (cVar1 != '\0') {
          uVar20 = CONCAT44(0x41f00000,uVar3);
        }
        uVar14 = (undefined4)(longlong)(dVar22 + dVar23 + 1.0);
      }
      IVar8 = _objc_msgSend(*(ID *)(param_1 + iVar11),puVar6,IVar12 - 2);
      IVar9 = _objc_msgSend(*(ID *)(param_1 + iVar11),puVar6,IVar12 - 3);
      _objc_msgSend(*(ID *)(param_1 + iVar15),op_00,IVar8,IVar9,(int)uVar17);
      IVar9 = *(ID *)(param_1 + iVar11);
      IVar8 = _objc_msgSend(IVar9,puVar5);
      _objc_msgSend(IVar9,op,IVar8 - 2);
      IVar12 = IVar12 - 1;
      dVar23 = 30.0;
      if (*puVar4 != '\0') {
        dVar23 = dVar21;
      }
      fVar19 = (float)(dVar22 - dVar23);
      uVar20 = CONCAT44((int)((ulonglong)uVar20 >> 0x20),fVar19);
      uVar13 = uVar16 & 0xfffffff | (uint)(fVar19 < 0.0) << 0x1f | (uint)(fVar19 == 0.0) << 0x1e;
      uVar16 = uVar13 | (uint)NAN(fVar19) << 0x1c;
      bVar2 = (byte)(uVar13 >> 0x18);
    } while (!(bool)(bVar2 >> 6 & 1) && bVar2 >> 7 == ((byte)(uVar16 >> 0x1c) & 1));
  }
LAB_00073d92:
  puVar7 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_b4 = 0;
  uStack_ac = 0;
  local_c4 = 0;
  local_bc = 0;
  IVar8 = *(ID *)(*(int *)(param_1 + iVar15) + *(int *)PTR_constraints_00320e98);
  IVar9 = _objc_msgSend(IVar8,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_c4,auStack_a4,
                        0x10);
  puVar6 = PTR_type_00320e90;
  puVar5 = PTR_restLength_00320e8c;
  puVar4 = PTR_DAT_00320914;
  fVar19 = extraout_s0;
  if (IVar9 != 0) {
    dVar21 = (double)VectorSignedToFloat(IVar12 - 1,(byte)(uVar16 >> 0x16) & 3);
    iVar15 = *(int *)local_bc;
    do {
      uVar13 = 0;
      do {
        if (*(int *)local_bc != iVar15) {
          _objc_enumerationMutation(IVar8);
        }
        iVar11 = *(int *)(local_c4._4_4_ + uVar13 * 4);
        if (*(int *)(iVar11 + *(int *)puVar6) == 1) {
          pdVar10 = (double *)&DAT_00073eb0;
          if (*puVar4 != '\0') {
            pdVar10 = (double *)&DAT_00073eb8;
          }
          *(float *)(iVar11 + *(int *)puVar5) = (float)(dVar21 * *pdVar10);
        }
        uVar13 = uVar13 + 1;
      } while (uVar13 < IVar9);
      IVar9 = _objc_msgSend(IVar8,puVar7,&local_c4,auStack_a4,0x10);
      fVar19 = extraout_s0_00;
    } while (IVar9 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_64) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return fVar19;
}



// ===== -[Bungee strengthen] @ 0x73ec9 =====

/* Function Stack Size: 0x8 bytes */

void Bungee::strengthen(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  int iVar3;
  int iVar4;
  ID self;
  ID IVar5;
  int iVar6;
  double *pdVar7;
  uint uVar8;
  ID self_00;
  undefined8 uVar9;
  undefined8 local_a4;
  undefined8 local_9c;
  undefined8 local_94;
  undefined8 uStack_8c;
  undefined1 auStack_84 [64];
  int local_44;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  local_94 = 0;
  uStack_8c = 0;
  local_a4 = 0;
  local_9c = 0;
  self = *(ID *)(param_1 + *(int *)PTR_parts_00320b3c);
  IVar5 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_a4,auStack_84,
                        0x10);
  iVar4 = tail;
  iVar3 = bungeeAnchor;
  op_01 = PTR_s_addConstraint_withRestLength_ofT_00382b30;
  op_00 = PTR_s_setWeight__003829d8;
  puVar2 = PTR_pin_00320b40;
  puVar1 = PTR_DAT_00320914;
  if (IVar5 != 0) {
    uVar9 = 0;
    iVar6 = *(int *)local_9c;
    do {
      uVar8 = 0;
      do {
        if (*(int *)local_9c != iVar6) {
          _objc_enumerationMutation(self);
        }
        if (*(float *)(*(int *)(param_1 + iVar3) + *(int *)puVar2) != -1.0) {
          self_00 = *(ID *)(local_a4._4_4_ + uVar8 * 4);
          if (self_00 != *(ID *)(param_1 + iVar4)) {
            _objc_msgSend(self_00,op_00,0x3f000000);
          }
          if ((float)uVar9 != 0.0) {
            pdVar7 = (double *)&DAT_00074070;
            if (*puVar1 != '\0') {
              pdVar7 = (double *)&DAT_00074078;
            }
            _objc_msgSend(self_00,op_01,*(undefined4 *)(param_1 + iVar3),
                          (float)((double)(float)uVar9 * *pdVar7),1);
          }
        }
        uVar9 = FloatVectorAdd(uVar9,0x3f8000003f800000,2);
        uVar8 = uVar8 + 1;
      } while (uVar8 < IVar5);
      IVar5 = _objc_msgSend(self,op,&local_a4,auStack_84,0x10);
    } while (IVar5 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Bungee update:] @ 0x74081 =====

/* Function Stack Size: 0xc bytes */

void Bungee::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *op;
  ID IVar2;
  int iVar3;
  int iVar4;
  undefined4 in_r2;
  float *pfVar5;
  int iVar6;
  ID IVar7;
  
  pfVar5 = (float *)(param_1 + cutTime);
  if (((0.0 < *pfVar5) && (FUN_0008297c(pfVar5,0,0x3f800000,in_r2), (double)*pfVar5 < DAT_000741d0))
     && (*(char *)(param_1 + forceWhite) != '\0')) {
    removePart_(param_1,PTR_s_removePart__00382cbc,*(int *)(param_1 + cut));
  }
  op = PTR_s_count_00382254;
  iVar6 = *(int *)PTR_parts_00320b3c;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar6),PTR_s_count_00382254);
  iVar4 = tail;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar2) {
    IVar7 = 0;
    do {
      iVar3 = *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar1) + IVar7 * 4);
      if (iVar3 != *(int *)(param_1 + iVar4)) {
        FUN_0008e8b4(iVar3,in_r2);
      }
      IVar7 = IVar7 + 1;
    } while (IVar2 != IVar7);
  }
  puVar1 = PTR_map_00320e9c;
  iVar4 = *(int *)PTR_relaxationTimes_00320e94;
  if (0 < *(int *)(param_1 + iVar4)) {
    iVar3 = 0;
    do {
      IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar6),op);
      if (0 < (int)IVar2) {
        IVar7 = 0;
        do {
          FUN_0008e634(*(undefined4 *)
                        (*(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar1) + IVar7 * 4));
          IVar7 = IVar7 + 1;
        } while (IVar2 != IVar7);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(param_1 + iVar4));
  }
  return;
}



// ===== -[Bungee removePart:] @ 0x741d9 =====

/* Function Stack Size: 0xc bytes */

void Bungee::removePart_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  ID self;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  float extraout_s0;
  float fVar11;
  
  puVar1 = PTR_parts_00320b3c;
  *(undefined1 *)(param_1 + forceWhite) = 0;
  op = PTR_s_objectAtIndex__00382410;
  iVar10 = *(int *)puVar1;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),PTR_s_objectAtIndex__00382410,param_3);
  IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar10),op,param_3 + 1);
  puVar3 = PTR_s_count_00382254;
  puVar1 = PTR_constraints_00320e98;
  if (IVar5 == 0) {
    _objc_msgSend(IVar4,PTR_s_removeConstraints_00383408);
  }
  else {
    IVar6 = _objc_msgSend(*(ID *)(IVar5 + *(int *)PTR_constraints_00320e98),PTR_s_count_00382254);
    puVar2 = PTR_cp_00320e88;
    if (0 < (int)IVar6) {
      iVar8 = 0;
      do {
        IVar6 = _objc_msgSend(*(ID *)(IVar5 + *(int *)puVar1),op,iVar8);
        self = *(ID *)(IVar5 + *(int *)puVar1);
        if (*(ID *)(IVar6 + *(int *)puVar2) == IVar4) {
          _objc_msgSend(self,PTR_s_removeObject__00382af0);
          IVar6 = _objc_msgSend((ID)PTR_ConstraintedPoint_0038800c,
                                PTR_s_allocAndAutorelease_003822a4);
          IVar6 = ConstraintedPoint::init(IVar6,PTR_s_init_00382150);
          MaterialPoint::setWeight_(IVar6,PTR_s_setWeight__003829d8,extraout_s0);
          iVar8 = *(int *)PTR_pos_00320bdc;
          uVar7 = *(undefined4 *)(IVar5 + iVar8 + 4);
          *(undefined4 *)(IVar6 + iVar8) = *(undefined4 *)(IVar5 + iVar8);
          puVar1 = PTR_prevPos_00320b44;
          *(undefined4 *)(iVar8 + IVar6 + 4) = uVar7;
          iVar8 = *(int *)puVar1;
          uVar7 = *(undefined4 *)(IVar5 + iVar8 + 4);
          *(undefined4 *)(IVar6 + iVar8) = *(undefined4 *)(IVar5 + iVar8);
          puVar1 = PTR_s_addPart_At__00383400;
          *(undefined4 *)(iVar8 + IVar6 + 4) = uVar7;
          ConstraintSystem::addPart_At_(param_1,puVar1,IVar6,param_3 + 1);
          fVar11 = 30.0;
          if (*PTR_DAT_00320914 != '\0') {
            fVar11 = DAT_00074408;
          }
          ConstraintedPoint::addConstraint_withRestLength_ofType_
                    (IVar6,PTR_s_addConstraint_withRestLength_ofT_00382b30,IVar4,fVar11,(int)fVar11)
          ;
          break;
        }
        iVar8 = iVar8 + 1;
        IVar6 = _objc_msgSend(self,puVar3);
      } while (iVar8 < (int)IVar6);
    }
  }
  puVar1 = PTR_s_count_00382254;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),PTR_s_count_00382254);
  iVar8 = tail;
  puVar3 = PTR_s_setWeight__003829d8;
  if (0 < (int)IVar4) {
    iVar9 = 0;
    do {
      IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),op,iVar9);
      if (IVar4 != *(ID *)(param_1 + iVar8)) {
        _objc_msgSend(IVar4,puVar3,0x3727c5ac);
      }
      IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),puVar1);
      iVar9 = iVar9 + 1;
    } while (iVar9 < (int)IVar4);
  }
  return;
}



// ===== -[Bungee setCut:] @ 0x7440d =====

/* Function Stack Size: 0xc bytes */

void Bungee::setCut_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + cut) = param_3;
  *(undefined4 *)(param_1 + cutTime) = 0x40000000;
  *(undefined1 *)(param_1 + forceWhite) = 1;
  return;
}



// ===== -[Bungee draw] @ 0x74441 =====

/* Function Stack Size: 0x8 bytes */

void Bungee::draw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  uint uVar6;
  int ***pppiVar7;
  int iVar8;
  int ****ppppiVar9;
  int ****appppiStack_54 [2];
  int *piStack_4c;
  SEL pcStack_48;
  int ****ppppiStack_44;
  int *piStack_40;
  int iStack_3c;
  uint uStack_38;
  ID IStack_34;
  int iStack_30;
  
  iVar8 = *(int *)PTR_parts_00320b3c;
  iStack_30 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar8),PTR_s_count_00382254);
  _glColor4f(0,0,0x3ecccccd,0x3f800000);
  op = PTR_s_objectAtIndex__00382410;
  puVar1 = PTR_pos_00320bdc;
  ppppiVar9 = (int ****)(appppiStack_54 + IVar3 * -2);
  appppiStack_54[0] = ppppiVar9;
  IStack_34 = IVar3;
  if (*(int *)(param_1 + cut) == -1) {
    appppiStack_54[1] = (int ****)appppiStack_54;
    if (0 < (int)IVar3) {
      IVar3 = 0;
      appppiStack_54[1] = (int ****)appppiStack_54;
      do {
        IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar8),op,IVar3);
        IVar3 = IVar3 + 1;
        pppiVar7 = *(int ****)(IVar4 + *(int *)puVar1 + 4);
        *ppppiVar9 = *(int ****)(IVar4 + *(int *)puVar1);
        ppppiVar9[1] = pppiVar7;
        ppppiVar9 = ppppiVar9 + 2;
      } while (IStack_34 != IVar3);
    }
    _glLineWidth(*(undefined4 *)(param_1 + lineWidth));
    FUN_00072cd8(param_1,appppiStack_54[0],IStack_34,3);
    _glLineWidth(0x3f800000);
    iVar8 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  else {
    ppppiStack_44 = ppppiVar9 + IVar3 * -2;
    if ((int)IVar3 < 1) {
      iStack_3c = 0;
      appppiStack_54[1] = (int ****)appppiStack_54;
    }
    else {
      pcStack_48 = PTR_s_hasConstraintTo__0038340c;
      uVar6 = 0;
      IVar3 = 0;
      piStack_4c = (int *)PTR_pin_00320b40;
      piStack_40 = (int *)PTR_pos_00320bdc;
      iStack_3c = 0;
      appppiStack_54[1] = (int ****)appppiStack_54;
      do {
        uStack_38 = uVar6;
        IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar8),op,IVar3);
        if ((int)IVar3 < 1) {
LAB_00074582:
          if ((uStack_38 & 1) != 0) goto LAB_0007458c;
          uVar6 = 0;
          pppiVar7 = *(int ****)(*piStack_40 + IVar4 + 4);
          *ppppiVar9 = *(int ****)(IVar4 + *piStack_40);
          ppppiVar9[1] = pppiVar7;
        }
        else {
          IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar8),op,IVar3 - 1);
          IVar5 = _objc_msgSend(IVar4,pcStack_48,IVar5);
          if (*(float *)(*piStack_4c + IVar4) != -1.0 || IVar5 != 0) goto LAB_00074582;
          pppiVar7 = *(int ****)(*piStack_40 + IVar4 + 4);
          *ppppiVar9 = *(int ****)(IVar4 + *piStack_40);
          ppppiVar9[1] = pppiVar7;
LAB_0007458c:
          pppiVar7 = *(int ****)(*piStack_40 + IVar4 + 4);
          ppppiStack_44[iStack_3c * 2] = *(int ****)(IVar4 + *piStack_40);
          ppppiStack_44[iStack_3c * 2 + 1] = pppiVar7;
          uVar6 = 1;
          iStack_3c = iStack_3c + 1;
        }
        ppppiVar9 = ppppiVar9 + 2;
        IVar3 = IVar3 + 1;
      } while (IStack_34 != IVar3);
    }
    _glLineWidth(*(undefined4 *)(param_1 + lineWidth));
    iVar2 = iStack_3c;
    if (0 < (int)(IStack_34 - iStack_3c)) {
      FUN_00072cd8(param_1,appppiStack_54[0],IStack_34 - iStack_3c,3);
    }
    iVar8 = *(int *)PTR____stack_chk_guard_003208fc;
    if ((0 < iVar2) && (*(char *)(param_1 + hideTailParts) == '\0')) {
      FUN_00072cd8(param_1,ppppiStack_44,iVar2,3);
    }
    _glLineWidth(0x3f800000);
  }
  if (iVar8 != iStack_30) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Bungee dealloc] @ 0x74719 =====

/* Function Stack Size: 0x8 bytes */

void Bungee::dealloc(ID param_1,SEL param_2)

{
  ID IVar1;
  ID self;
  ID self_00;
  ID local_1c;
  undefined *local_18;
  
  self = *(ID *)(param_1 + tail);
  self_00 = *(ID *)(param_1 + *(int *)PTR_parts_00320b3c);
  IVar1 = _objc_msgSend(self_00,PTR_s_count_00382254);
  IVar1 = _objc_msgSend(self_00,PTR_s_objectAtIndex__00382410,IVar1 - 2);
  _objc_msgSend(self,PTR_s_removeConstraint__00383410,IVar1);
  local_18 = PTR_Bungee_00388970;
  local_1c = param_1;
  ConstraintSystem::dealloc((ID)&local_1c,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Bungee moveAnchor:] @ 0x747a1 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Bungee::moveAnchor_(Bungee *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  ID IVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 in_r3;
  uint uVar7;
  ID self;
  int iVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 unaff_d8;
  undefined8 uVar11;
  undefined8 unaff_d9;
  undefined8 uVar12;
  undefined8 local_ac;
  undefined8 local_a4;
  undefined8 local_9c;
  undefined8 uStack_94;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 auStack_84 [64];
  int local_44;
  
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  if (*(ID *)(this + bungeeAnchor) == 0) {
    uVar12 = 0;
    local_88 = 0;
    uVar11 = 0;
    local_8c = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_8c,*(ID *)(this + bungeeAnchor),PTR_s_pos_00382afc);
    uVar11 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),local_8c);
    uVar12 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),local_88);
  }
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_9c = 0;
  uStack_94 = 0;
  local_ac = 0;
  local_a4 = 0;
  self = *(ID *)(this + *(int *)PTR_parts_00320b3c);
  IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_ac,auStack_84,
                        0x10);
  puVar2 = PTR_pos_00320bdc;
  puVar1 = PTR_prevPos_00320b44;
  if (IVar3 != 0) {
    uVar11 = FloatVectorSub(CONCAT44(param_2,param_2),uVar11,2,0x20);
    uVar12 = FloatVectorSub(CONCAT44(in_r3,in_r3),uVar12,2,0x20);
    iVar8 = *(int *)local_a4;
    do {
      uVar7 = 0;
      do {
        if (*(int *)local_a4 != iVar8) {
          _objc_enumerationMutation(self);
        }
        iVar4 = *(int *)(local_ac._4_4_ + uVar7 * 4);
        uVar7 = uVar7 + 1;
        uVar6 = *(undefined4 *)(iVar4 + *(int *)puVar2);
        puVar5 = (undefined4 *)(*(int *)puVar2 + iVar4);
        uVar9 = FloatVectorAdd(uVar11,CONCAT44(uVar6,uVar6),2);
        uVar10 = FloatVectorAdd(uVar12,CONCAT44(puVar5[1],puVar5[1]),2);
        *puVar5 = (int)uVar9;
        puVar5[1] = (int)uVar10;
        uVar6 = *(undefined4 *)(iVar4 + *(int *)puVar1);
        puVar5 = (undefined4 *)(iVar4 + *(int *)puVar1);
        uVar9 = FloatVectorAdd(uVar11,CONCAT44(uVar6,uVar6),2);
        uVar10 = FloatVectorAdd(uVar12,CONCAT44(puVar5[1],puVar5[1]),2);
        *puVar5 = (int)uVar9;
        puVar5[1] = (int)uVar10;
      } while (uVar7 < IVar3);
      IVar3 = _objc_msgSend(self,op,&local_ac,auStack_84,0x10);
    } while (IVar3 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



