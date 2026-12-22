// Cut the Rope 2.6 (iOS) -[ ConstraintSystem ] decompiled by Ghidra

// ===== -[ConstraintSystem init] @ 0x8fbb9 =====

/* Function Stack Size: 0x8 bytes */

ID ConstraintSystem::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID local_1c;
  undefined *local_18;
  
  puVar1 = PTR_s_init_00382150;
  local_18 = PTR_ConstraintSystem_00388a24;
  local_1c = param_1;
  IVar3 = NSObject::init((ID)&local_1c,PTR_s_init_00382150);
  iVar2 = parts;
  if (IVar3 != 0) {
    *(undefined4 *)(IVar3 + relaxationTimes) = 1;
    if (*(int *)(IVar3 + iVar2) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/sfe/ConstraintSystem.m"
                   ,0x15,"-[ConstraintSystem init]");
    }
    IVar4 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar4 = DynamicArray::init(IVar4,puVar1);
    *(ID *)(IVar3 + iVar2) = IVar4;
  }
  return IVar3;
}



// ===== -[ConstraintSystem addPart:At:] @ 0x8fc55 =====

/* Function Stack Size: 0x10 bytes */

void ConstraintSystem::addPart_At_(ID param_1,SEL param_2,ID param_3,int param_4)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + parts),PTR_s_insertObject_atIndex__003836f0);
  return;
}



// ===== -[ConstraintSystem debugOutput] @ 0x8fc75 =====

/* Function Stack Size: 0x8 bytes */

void ConstraintSystem::debugOutput(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  ID self;
  int iVar1;
  ID self_00;
  ID IVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  undefined4 uVar9;
  uint local_fc;
  undefined4 local_f4;
  int iStack_f0;
  int *local_ec;
  undefined4 uStack_e8;
  undefined4 local_e4;
  int iStack_e0;
  int *piStack_dc;
  undefined4 uStack_d8;
  undefined4 local_d4;
  int iStack_d0;
  int *local_cc;
  undefined4 uStack_c8;
  undefined4 local_c4;
  int iStack_c0;
  int *piStack_bc;
  undefined4 uStack_b8;
  undefined1 auStack_b4 [64];
  undefined1 auStack_74 [64];
  int local_34;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  uVar6 = 0;
  iVar7 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar8 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar9 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  local_c4 = 0;
  local_d4 = 0;
  self = *(ID *)(param_1 + parts);
  iStack_d0 = iVar7;
  local_cc = piVar8;
  uStack_c8 = uVar9;
  iStack_c0 = iVar7;
  piStack_bc = piVar8;
  uStack_b8 = uVar9;
  local_fc = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_d4,auStack_74
                           ,0x10);
  op_00 = PTR_s_constraints_003836f4;
  if (local_fc != 0) {
    iVar1 = *local_cc;
    do {
      uVar3 = 0;
      do {
        if (*local_cc != iVar1) {
          _objc_enumerationMutation(self);
        }
        local_f4 = uVar6;
        iStack_f0 = iVar7;
        local_ec = piVar8;
        uStack_e8 = uVar9;
        local_e4 = uVar6;
        iStack_e0 = iVar7;
        piStack_dc = piVar8;
        uStack_d8 = uVar9;
        self_00 = _objc_msgSend(*(ID *)(iStack_d0 + uVar3 * 4),op_00);
        IVar2 = _objc_msgSend(self_00,op,&local_f4,auStack_b4,0x10);
        if (IVar2 != 0) {
          iVar5 = *local_ec;
          do {
            uVar4 = 0;
            do {
              if (*local_ec != iVar5) {
                _objc_enumerationMutation(self_00);
              }
              uVar4 = uVar4 + 1;
            } while (uVar4 < IVar2);
            IVar2 = _objc_msgSend(self_00,op,&local_f4,auStack_b4,0x10);
          } while (IVar2 != 0);
        }
        uVar3 = uVar3 + 1;
      } while (uVar3 < local_fc);
      local_fc = _objc_msgSend(self,op,&local_d4,auStack_74,0x10);
    } while (local_fc != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintSystem addPart:] @ 0x8fdb9 =====

/* Function Stack Size: 0xc bytes */

void ConstraintSystem::addPart_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + parts),PTR_s_addObject__00382160);
  return;
}



// ===== -[ConstraintSystem update:] @ 0x8fdd9 =====

/* Function Stack Size: 0xc bytes */

void ConstraintSystem::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  ID IVar3;
  int iVar4;
  int iVar5;
  ID self;
  uint uVar6;
  int iVar7;
  int iVar8;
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
  
  iVar2 = parts;
  puVar1 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + parts);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op = PTR_s_update__0038240c;
  if (IVar3 != 0) {
    iVar8 = *local_7c;
    do {
      uVar6 = 0;
      do {
        if (*local_7c != iVar8) {
          _objc_enumerationMutation(self);
        }
        _objc_msgSend(*(ID *)(iStack_80 + uVar6 * 4),op);
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar3);
      IVar3 = _objc_msgSend(self,puVar1,&local_84,auStack_64,0x10);
    } while (IVar3 != 0);
  }
  iVar8 = relaxationTimes;
  puVar1 = PTR_map_00320e9c;
  iVar4 = *(int *)(param_1 + relaxationTimes);
  if (0 < iVar4) {
    iVar7 = 0;
    iVar5 = *(int *)(*(int *)(param_1 + iVar2) + *(int *)PTR_highestIndex_00320f1c);
    do {
      if (-1 < iVar5) {
        iVar4 = 0;
        do {
          FUN_0008e634(*(undefined4 *)
                        (*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + iVar4 * 4));
          iVar4 = iVar4 + 1;
        } while (iVar5 + 1 != iVar4);
        iVar4 = *(int *)(param_1 + iVar8);
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < iVar4);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintSystem draw] @ 0x8ff1d =====

/* Function Stack Size: 0x8 bytes */

void ConstraintSystem::draw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *op_00;
  int iVar4;
  ID IVar5;
  undefined4 *puVar6;
  ID IVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  _glColor4f(0x3f000000,0x3dcccccd,0x3f000000,0x3f800000);
  _glLineWidth(0x3f800000);
  iVar4 = parts;
  op = PTR_s_count_00382254;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + parts),PTR_s_count_00382254);
  op_00 = PTR_s_objectAtIndex__00382410;
  puVar3 = PTR_constraints_00320e98;
  puVar2 = PTR_cp_00320e88;
  puVar1 = PTR_pos_00320bdc;
  if (0 < (int)IVar5) {
    iVar8 = 0;
    do {
      IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar4),op_00);
      puVar6 = (undefined4 *)(*(int *)puVar1 + IVar5);
      local_34 = *puVar6;
      local_30 = puVar6[1];
      IVar7 = _objc_msgSend(*(ID *)(IVar5 + *(int *)puVar3),op,local_34);
      if (0 < (int)IVar7) {
        iVar10 = 0;
        do {
          IVar7 = _objc_msgSend(*(ID *)(IVar5 + *(int *)puVar3),op_00,iVar10);
          iVar9 = *(int *)puVar1;
          local_2c = *(undefined4 *)(*(int *)(IVar7 + *(int *)puVar2) + iVar9);
          local_28 = *(undefined4 *)(*(int *)(IVar7 + *(int *)puVar2) + iVar9 + 4);
          _glVertexPointer(local_28,2,0x1406,0,&local_34);
          _glDrawArrays(3,0,2);
          IVar7 = _objc_msgSend(*(ID *)(IVar5 + *(int *)puVar3),op);
          iVar10 = iVar10 + 1;
        } while (iVar10 < (int)IVar7);
      }
      IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar4),op);
      iVar8 = iVar8 + 1;
    } while (iVar8 < (int)IVar5);
  }
  IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar4),op);
  puVar2 = PTR_s_objectAtIndex__00382410;
  puVar1 = PTR_pos_00320bdc;
  if (0 < (int)IVar5) {
    iVar8 = 0;
    do {
      IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar4),puVar2,iVar8);
      FUN_0009f300(*(undefined4 *)(IVar5 + *(int *)puVar1),
                   *(undefined4 *)(IVar5 + *(int *)puVar1 + 4),0x40400000,0xf,0x3f800000,0x3f800000,
                   0,0x3f000000);
      IVar5 = _objc_msgSend(*(ID *)(param_1 + iVar4),op);
      iVar8 = iVar8 + 1;
    } while (iVar8 < (int)IVar5);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ConstraintSystem dealloc] @ 0x90105 =====

/* Function Stack Size: 0x8 bytes */

void ConstraintSystem::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + parts),PTR_s_release_00382168);
  local_10 = PTR_ConstraintSystem_00388a24;
  local_14 = param_1;
  NSObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[ConstraintSystem parts] @ 0x90151 =====

/* Function Stack Size: 0x8 bytes */

ID ConstraintSystem::parts(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + parts);
}



// ===== -[ConstraintSystem setParts:] @ 0x90161 =====

/* Function Stack Size: 0xc bytes */

void ConstraintSystem::setParts_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + parts) = param_3;
  return;
}



