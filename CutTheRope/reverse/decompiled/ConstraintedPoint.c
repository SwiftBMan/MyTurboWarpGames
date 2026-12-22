// Cut the Rope 2.6 (iOS) -[ ConstraintedPoint ] decompiled by Ghidra

// ===== -[ConstraintedPoint init] @ 0x8ebc1 =====

/* Function Stack Size: 0x8 bytes */

ID ConstraintedPoint::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID local_18;
  undefined *local_14;
  
  puVar1 = PTR_s_init_00382150;
  local_14 = PTR_ConstraintedPoint_00388a1c;
  local_18 = param_1;
  IVar3 = MaterialPoint::init((ID)&local_18,PTR_s_init_00382150);
  iVar2 = prevPos;
  if (IVar3 != 0) {
    *(undefined4 *)(IVar3 + prevPos) = 0x4f000000;
    *(undefined4 *)(iVar2 + IVar3 + 4) = 0x4f000000;
    iVar2 = pin;
    *(undefined4 *)(IVar3 + pin) = 0xbf800000;
    *(undefined4 *)(iVar2 + IVar3 + 4) = 0xbf800000;
    IVar4 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar4 = DynamicArray::init(IVar4,puVar1);
    *(ID *)(IVar3 + constraints) = IVar4;
  }
  return IVar3;
}



// ===== -[ConstraintedPoint dealloc] @ 0x8ec55 =====

/* Function Stack Size: 0x8 bytes */

void ConstraintedPoint::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + constraints),PTR_s_release_00382168);
  local_10 = PTR_ConstraintedPoint_00388a1c;
  local_14 = param_1;
  MaterialPoint::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[ConstraintedPoint resetAll] @ 0x8eca1 =====

/* Function Stack Size: 0x8 bytes */

void ConstraintedPoint::resetAll(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  ID local_14;
  undefined *local_10;
  
  local_10 = PTR_ConstraintedPoint_00388a1c;
  local_14 = param_1;
  MaterialPoint::resetAll((ID)&local_14,PTR_s_resetAll_003836e4);
  iVar2 = prevPos;
  puVar1 = PTR_s_removeConstraints_00383408;
  *(undefined4 *)(param_1 + prevPos) = 0x4f000000;
  *(undefined4 *)(iVar2 + param_1 + 4) = 0x4f000000;
  removeConstraints(param_1,puVar1);
  return;
}



// ===== -[ConstraintedPoint removeConstraints] @ 0x8ecf9 =====

/* Function Stack Size: 0x8 bytes */

void ConstraintedPoint::removeConstraints(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + constraints),PTR_s_removeAllObjects_00382918);
  return;
}



// ===== -[ConstraintedPoint addConstraint:withRestLength:ofType:] @ 0x8ed19 =====

/* Function Stack Size: 0x14 bytes */

void ConstraintedPoint::addConstraint_withRestLength_ofType_
               (ID param_1,SEL param_2,ID param_3,float param_4,int param_5)

{
  ID IVar1;
  undefined4 in_stack_00000000;
  
  IVar1 = _objc_msgSend((ID)PTR_Constraint_00388204,PTR_s_alloc_0038215c);
  IVar1 = _objc_msgSend(IVar1,PTR_s_init_00382150);
  IVar1 = _objc_msgSend(IVar1,PTR_s_autorelease_003822c0);
  *(ID *)(IVar1 + Constraint::cp) = param_3;
  *(int *)(IVar1 + Constraint::restLength) = param_5;
  *(undefined4 *)(IVar1 + Constraint::type) = in_stack_00000000;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + constraints),PTR_s_addObject__00382160);
  return;
}



// ===== -[ConstraintedPoint removeConstraint:] @ 0x8edb1 =====

/* Function Stack Size: 0xc bytes */

void ConstraintedPoint::removeConstraint_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  int iVar1;
  ID IVar2;
  int iVar3;
  
  iVar1 = constraints;
  op = PTR_s_count_00382254;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + constraints),PTR_s_count_00382254);
  op_00 = PTR_s_objectAtIndex__00382410;
  if (0 < (int)IVar2) {
    iVar3 = 0;
    do {
      IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),op_00,iVar3);
      if (*(ID *)(IVar2 + Constraint::cp) == param_3) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int)&DAT_00287634 + DAT_00287634))
                  (*(undefined4 *)(param_1 + iVar1),PTR_s_removeObject__00382af0);
        return;
      }
      iVar3 = iVar3 + 1;
      IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),op);
    } while (iVar3 < (int)IVar2);
  }
  return;
}



// ===== -[ConstraintedPoint changeConstraintFrom:To:] @ 0x8ee41 =====

/* Function Stack Size: 0x10 bytes */

void ConstraintedPoint::changeConstraintFrom_To_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *op;
  ID IVar1;
  int iVar2;
  ID self;
  uint uVar3;
  int iVar4;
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
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + constraints);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  if (IVar1 != 0) {
    iVar4 = *local_7c;
    do {
      uVar3 = 0;
      do {
        if (*local_7c != iVar4) {
          _objc_enumerationMutation(self);
        }
        iVar2 = *(int *)(iStack_80 + uVar3 * 4);
        if (*(ID *)(iVar2 + Constraint::cp) == param_3) {
          *(ID *)(iVar2 + Constraint::cp) = param_4;
          goto LAB_0008eef4;
        }
        uVar3 = uVar3 + 1;
      } while (uVar3 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
LAB_0008eef4:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintedPoint hasConstraintTo:] @ 0x8ef15 =====

/* Function Stack Size: 0xc bytes */

bool ConstraintedPoint::hasConstraintTo_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  ID IVar1;
  bool bVar2;
  ID self;
  int iVar3;
  uint uVar4;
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
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + constraints);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  local_24 = iVar3;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  if (IVar1 == 0) {
    bVar2 = 0;
  }
  else {
    iVar3 = *local_7c;
    do {
      uVar4 = 0;
      do {
        if (*local_7c != iVar3) {
          _objc_enumerationMutation(self);
        }
        if (*(ID *)(*(int *)(iStack_80 + uVar4 * 4) + Constraint::cp) == param_3) {
          bVar2 = 1;
          goto LAB_0008efcc;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
    bVar2 = 0;
LAB_0008efcc:
    iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar3 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return bVar2;
}



// ===== -[ConstraintedPoint changeRestLengthTo:For:] @ 0x8eff9 =====

/* Function Stack Size: 0x10 bytes */

void ConstraintedPoint::changeRestLengthTo_For_(ID param_1,SEL param_2,float param_3,ID param_4)

{
  undefined *op;
  ID IVar1;
  int iVar2;
  int in_r3;
  ID self;
  uint uVar3;
  int iVar4;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined1 auStack_6c [64];
  int local_2c;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_2c = *(int *)PTR____stack_chk_guard_003208fc;
  local_7c = 0;
  local_8c = 0;
  self = *(ID *)(param_1 + constraints);
  iStack_78 = iStack_88;
  piStack_74 = local_84;
  uStack_70 = uStack_80;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,param_3,&local_8c,
                        auStack_6c,0x10);
  if (IVar1 != 0) {
    iVar4 = *local_84;
    do {
      uVar3 = 0;
      do {
        if (*local_84 != iVar4) {
          _objc_enumerationMutation(self);
        }
        iVar2 = *(int *)(iStack_88 + uVar3 * 4);
        if (*(int *)(iVar2 + Constraint::cp) == in_r3) {
          *(ID *)(iVar2 + Constraint::restLength) = param_4;
          goto LAB_0008f0c4;
        }
        uVar3 = uVar3 + 1;
      } while (uVar3 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_8c,auStack_6c,0x10);
    } while (IVar1 != 0);
  }
LAB_0008f0c4:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_2c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintedPoint changeConstraintFrom:To:withRestLength:] @ 0x8f0e9 =====

/* Function Stack Size: 0x14 bytes */

void ConstraintedPoint::changeConstraintFrom_To_withRestLength_
               (ID param_1,SEL param_2,ID param_3,ID param_4,float param_5)

{
  undefined *op;
  ID IVar1;
  int iVar2;
  ID self;
  int iVar3;
  uint uVar4;
  undefined4 in_stack_00000000;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined1 auStack_6c [64];
  int local_2c;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_2c = *(int *)PTR____stack_chk_guard_003208fc;
  local_7c = 0;
  local_8c = 0;
  self = *(ID *)(param_1 + constraints);
  iStack_78 = iStack_88;
  piStack_74 = local_84;
  uStack_70 = uStack_80;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,param_5,&local_8c,
                        auStack_6c,0x10);
  if (IVar1 != 0) {
    iVar3 = *local_84;
    do {
      uVar4 = 0;
      do {
        if (*local_84 != iVar3) {
          _objc_enumerationMutation(self);
        }
        iVar2 = *(int *)(iStack_88 + uVar4 * 4);
        if (*(ID *)(iVar2 + Constraint::cp) == param_3) {
          *(ID *)(iVar2 + Constraint::cp) = param_4;
          *(undefined4 *)(iVar2 + Constraint::restLength) = in_stack_00000000;
          goto LAB_0008f1b8;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_8c,auStack_6c,0x10);
    } while (IVar1 != 0);
  }
LAB_0008f1b8:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_2c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintedPoint restLengthFor:] @ 0x8f1dd =====

/* Function Stack Size: 0xc bytes */

float ConstraintedPoint::restLengthFor_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  ID IVar1;
  ID self;
  int iVar2;
  uint uVar3;
  float extraout_s0;
  float fVar4;
  float extraout_s0_00;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined1 auStack_6c [64];
  int local_2c;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  iVar2 = *(int *)PTR____stack_chk_guard_003208fc;
  local_7c = 0;
  local_8c = 0;
  self = *(ID *)(param_1 + constraints);
  iStack_78 = iStack_88;
  piStack_74 = local_84;
  uStack_70 = uStack_80;
  local_2c = iVar2;
  IVar1 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,auStack_6c,
                        0x10);
  fVar4 = extraout_s0;
  if (IVar1 != 0) {
    iVar2 = *local_84;
    do {
      uVar3 = 0;
      do {
        if (*local_84 != iVar2) {
          fVar4 = (float)_objc_enumerationMutation(self);
        }
        if (*(ID *)(*(int *)(iStack_88 + uVar3 * 4) + Constraint::cp) == param_3) goto LAB_0008f2aa;
        uVar3 = uVar3 + 1;
      } while (uVar3 < IVar1);
      IVar1 = _objc_msgSend(self,op,&local_8c,auStack_6c,0x10);
      fVar4 = extraout_s0_00;
    } while (IVar1 != 0);
LAB_0008f2aa:
    iVar2 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar2 != local_2c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return fVar4;
}



// ===== -[ConstraintedPoint update:] @ 0x8f2e1 =====

/* Function Stack Size: 0xc bytes */

void ConstraintedPoint::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  float fVar2;
  int iVar3;
  float in_r2;
  undefined4 *puVar4;
  float fVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  float *pfVar13;
  int iVar14;
  undefined8 uVar15;
  undefined8 in_d1;
  undefined8 in_d2;
  undefined4 in_s7;
  undefined8 uVar16;
  undefined8 uVar17;
  
  puVar1 = PTR_disableGravity_00320bd4;
  iVar11 = *(int *)PTR_totalForce_00320f30;
  puVar10 = (undefined4 *)(param_1 + iVar11);
  *(undefined4 *)(param_1 + iVar11) = 0;
  puVar10[1] = 0;
  if (*(char *)(param_1 + *(int *)puVar1) == '\0') {
    fVar5 = *(float *)PTR_DAT_00320cdc;
    fVar2 = *(float *)(PTR_DAT_00320cdc + 4);
    if (fVar5 == 0.0 && (fVar5 == 0.0 && fVar2 == 0.0)) {
      uVar9 = *(undefined4 *)(param_1 + *(int *)PTR_gravity_00320bd8);
      uVar8 = *(undefined4 *)(*(int *)PTR_gravity_00320bd8 + param_1 + 4);
      uVar15 = FloatVectorAdd(CONCAT44(*puVar10,*puVar10),CONCAT44(uVar9,uVar9),2);
      in_d1 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(uVar8,uVar8),2);
      *puVar10 = (int)uVar15;
      puVar10[1] = (int)in_d1;
    }
    else {
      uVar15 = CONCAT44((int)((ulonglong)in_d2 >> 0x20),
                        *(undefined4 *)(*(int *)PTR_weight_00320be8 + param_1));
      uVar16 = FloatVectorMult(uVar15,CONCAT44(fVar2,fVar2),2,0x20);
      uVar17 = FloatVectorMult(uVar15,CONCAT44(fVar5,fVar5),2,0x20);
      uVar15 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),uVar16,2);
      in_d1 = FloatVectorAdd(CONCAT44(*puVar10,*puVar10),uVar17,2);
      *puVar10 = (int)in_d1;
      puVar10[1] = (int)uVar15;
    }
  }
  iVar12 = *(int *)PTR_highestForceIndex_00320f28;
  if (-1 < *(int *)(param_1 + iVar12)) {
    iVar3 = -1;
    iVar14 = *(int *)PTR_forces_00320f24;
    iVar6 = 0;
    do {
      iVar3 = iVar3 + 1;
      uVar9 = *(undefined4 *)(*(int *)(param_1 + iVar14) + iVar6);
      uVar8 = *(undefined4 *)(*(int *)(param_1 + iVar14) + iVar6 + 4);
      iVar6 = iVar6 + 8;
      uVar15 = FloatVectorAdd(CONCAT44(*puVar10,*puVar10),CONCAT44(uVar9,uVar9),2);
      in_d1 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(uVar8,uVar8),2);
      *puVar10 = (int)uVar15;
      puVar10[1] = (int)in_d1;
    } while (iVar3 < *(int *)(param_1 + iVar12));
  }
  uVar15 = CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                    *(undefined4 *)(*(int *)PTR_invWeight_00320f2c + param_1));
  uVar16 = FloatVectorMult(uVar15,CONCAT44(*(undefined4 *)(param_1 + iVar11),
                                           *(undefined4 *)(param_1 + iVar11)),2,0x20);
  uVar15 = FloatVectorMult(uVar15,CONCAT44(puVar10[1],puVar10[1]),2,0x20);
  uVar17 = FloatVectorMult(CONCAT44(in_r2,in_r2),CONCAT44(in_r2,in_r2),2,0x20);
  iVar3 = *(int *)PTR_a_00320f20;
  *puVar10 = (int)uVar16;
  puVar10[1] = (int)uVar15;
  iVar12 = prevPos;
  uVar16 = FloatVectorMult(uVar17,CONCAT44(*(undefined4 *)(param_1 + iVar11),
                                           *(undefined4 *)(param_1 + iVar11)),2,0x20);
  puVar4 = (undefined4 *)(param_1 + iVar3);
  uVar15 = FloatVectorMult(uVar17,CONCAT44(puVar10[1],puVar10[1]),2,0x20);
  pfVar13 = (float *)(param_1 + prevPos);
  *puVar4 = (int)uVar16;
  puVar4[1] = (int)uVar15;
  uVar15 = CONCAT44((int)((ulonglong)uVar15 >> 0x20),*pfVar13);
  if (*pfVar13 == 2.1474836e+09) {
    fVar2 = *(float *)(param_1 + *(int *)PTR_pos_00320bdc);
    fVar5 = *(float *)(*(int *)PTR_pos_00320bdc + param_1 + 4);
    uVar15 = CONCAT44(fVar2,fVar2);
    *pfVar13 = fVar2;
    pfVar13[1] = fVar5;
  }
  puVar1 = PTR_v_00320be4;
  iVar6 = *(int *)PTR_pos_00320bdc;
  iVar11 = *(int *)PTR_posDelta_00320be0;
  puVar10 = (undefined4 *)(param_1 + iVar6);
  puVar7 = (undefined4 *)(param_1 + iVar11);
  uVar15 = FloatVectorSub(CONCAT44(0x4f000000,*puVar10),uVar15,2,0x20);
  uVar15 = FloatVectorAdd(uVar15,CONCAT44(in_s7,*puVar4),2);
  *puVar7 = (int)uVar15;
  uVar16 = FloatVectorSub(CONCAT44(in_s7,puVar10[1]),CONCAT44(0x4f000000,pfVar13[1]),2,0x20);
  iVar3 = *(int *)puVar1;
  uVar15 = FloatVectorAdd(uVar16,CONCAT44((int)((ulonglong)uVar15 >> 0x20),puVar4[1]),2);
  puVar7[1] = (int)uVar15;
  uVar15 = CONCAT44(in_r2,1.0 / in_r2);
  uVar16 = FloatVectorMult(uVar15,CONCAT44(puVar7[1],puVar7[1]),2,0x20);
  uVar15 = FloatVectorMult(uVar15,CONCAT44(*(undefined4 *)(param_1 + iVar11),
                                           *(undefined4 *)(param_1 + iVar11)),2,0x20);
  *(undefined4 *)(iVar3 + param_1) = (int)uVar15;
  ((undefined4 *)(iVar3 + param_1))[1] = (int)uVar16;
  fVar2 = (float)puVar10[1];
  *(undefined4 *)(param_1 + iVar12) = *(undefined4 *)(param_1 + iVar6);
  pfVar13[1] = fVar2;
  uVar16 = FloatVectorAdd(CONCAT44(*(undefined4 *)(param_1 + iVar6),*(undefined4 *)(param_1 + iVar6)
                                  ),
                          CONCAT44(*(undefined4 *)(param_1 + iVar11),
                                   *(undefined4 *)(param_1 + iVar11)),2);
  uVar15 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(puVar7[1],puVar7[1]),2);
  *puVar10 = (int)uVar16;
  puVar10[1] = (int)uVar15;
  return;
}



// ===== -[ConstraintedPoint prevPos] @ 0x8f5b1 =====

/* Function Stack Size: 0x8 bytes */

Vector ConstraintedPoint::prevPos(ID param_1,SEL param_2)

{
  float extraout_s1;
  Vector VVar1;
  
  VVar1.field0_0x0 = (float)_objc_copyStruct(param_1,param_2 + prevPos,8,1,0);
  VVar1.field1_0x4 = extraout_s1;
  return VVar1;
}



// ===== -[ConstraintedPoint setPrevPos:] @ 0x8f5d5 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall
ConstraintedPoint::setPrevPos_(ConstraintedPoint *this,ID param_1,SEL param_2,Vector param_3)

{
  SEL local_10 [2];
  
  local_10[0] = param_2;
  _objc_copyStruct(param_3.field0_0x0,this + prevPos,local_10,8,1,0);
  return;
}



// ===== -[ConstraintedPoint constraints] @ 0x8f601 =====

/* Function Stack Size: 0x8 bytes */

ID ConstraintedPoint::constraints(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + constraints);
}



// ===== -[ConstraintedPoint setConstraints:] @ 0x8f611 =====

/* Function Stack Size: 0xc bytes */

void ConstraintedPoint::setConstraints_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + constraints) = param_3;
  return;
}



