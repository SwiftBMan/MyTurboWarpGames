// Cut the Rope 2.6 (iOS) -[ sfe ] decompiled by Ghidra

// ===== -[sfe FUN_0008e634] @ 0x8e634 =====

undefined4 sfe__FUN_0008e634(int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  float *pfVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  float fVar12;
  float fVar13;
  int iVar14;
  float fVar15;
  undefined8 uVar16;
  undefined4 extraout_s1;
  undefined8 in_d1;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 in_d2;
  undefined4 extraout_s5;
  longlong in_d3;
  uint extraout_s7;
  undefined8 uVar19;
  
  puVar3 = PTR_invWeight_00320f2c;
  puVar2 = PTR_map_00320e9c;
  puVar1 = PTR_pos_00320bdc;
  uVar16 = 0xbf800000bf800000;
  pfVar4 = (float *)(ConstraintedPoint::pin + param_1);
  uVar10 = (undefined4)((ulonglong)in_d2 >> 0x20);
  if (*pfVar4 == -1.0) {
    iVar6 = *(int *)(param_1 + ConstraintedPoint::constraints);
    iVar7 = *(int *)(iVar6 + *(int *)PTR_highestIndex_00320f1c);
    if (-1 < iVar7) {
      iVar14 = 0;
      do {
        iVar8 = *(int *)puVar1;
        iVar6 = *(int *)(*(int *)(iVar6 + *(int *)puVar2) + iVar14 * 4);
        uVar17 = FloatVectorSub(CONCAT44(uVar10,*(undefined4 *)
                                                 (*(int *)(iVar6 + Constraint::cp) + iVar8 + 4)),
                                CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                         *(undefined4 *)(param_1 + iVar8 + 4)),2,0x20);
        uVar16 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d3 >> 0x20),
                                         *(undefined4 *)(iVar8 + *(int *)(iVar6 + Constraint::cp))),
                                CONCAT44((int)((ulonglong)uVar16 >> 0x20),
                                         *(undefined4 *)(param_1 + iVar8)),2,0x20);
        fVar13 = (float)uVar17;
        fVar12 = (float)uVar16;
        if (fVar13 == 0.0 && fVar12 == 0.0) {
          fVar12 = 1.0;
          fVar13 = 1.0;
        }
        fVar5 = (float)FUN_0007b494(fVar12,fVar13);
        iVar8 = Constraint::cp;
        in_d3 = (ulonglong)extraout_s7 << 0x20;
        in_d1 = CONCAT44(fVar5,fVar5);
        fVar15 = *(float *)(iVar6 + Constraint::restLength);
        uVar16 = CONCAT44(extraout_s1,fVar15);
        uVar10 = extraout_s5;
        if (*(int *)(iVar6 + Constraint::type) == 2) {
          if (fVar5 < fVar15) {
LAB_0008e7bc:
            uVar17 = FloatVectorSub(in_d1,uVar16,2,0x20);
            uVar16 = CONCAT44((int)((ulonglong)uVar17 >> 0x20),
                              *(undefined4 *)(*(int *)(iVar6 + Constraint::cp) + *(int *)puVar3));
            fVar15 = 1.0;
            if (1.0 <= fVar5) {
              fVar15 = fVar5;
            }
            uVar19 = CONCAT44(extraout_s5,*(undefined4 *)(*(int *)puVar3 + param_1));
            uVar18 = FloatVectorAdd(uVar16,uVar19,2);
            uVar10 = *(undefined4 *)(param_1 + *(int *)puVar1);
            puVar9 = (undefined4 *)(*(int *)puVar1 + param_1);
            in_d1 = CONCAT44((int)((ulonglong)uVar18 >> 0x20),
                             (float)uVar17 / (fVar15 * (float)uVar18));
            uVar17 = FloatVectorMult(uVar19,in_d1,2,0x20);
            uVar19 = FloatVectorMult(CONCAT44(fVar13,fVar13),uVar17,2,0x20);
            uVar18 = FloatVectorMult(CONCAT44(fVar12,fVar12),uVar17,2,0x20);
            uVar17 = FloatVectorAdd(uVar19,CONCAT44(puVar9[1],puVar9[1]),2);
            in_d3 = FloatVectorAdd(uVar18,CONCAT44(uVar10,uVar10),2);
            *puVar9 = (int)in_d3;
            puVar9[1] = (int)uVar17;
            iVar6 = *(int *)(iVar6 + iVar8);
            uVar10 = (undefined4)((ulonglong)uVar17 >> 0x20);
            if (*(float *)(ConstraintedPoint::pin + iVar6) == -1.0) {
              uVar17 = FloatVectorMult(uVar16,in_d1,2,0x20);
              uVar11 = *(undefined4 *)(iVar6 + *(int *)puVar1);
              puVar9 = (undefined4 *)(iVar6 + *(int *)puVar1);
              uVar16 = FloatVectorMult(CONCAT44(fVar13,fVar13),uVar17,2,0x20);
              uVar17 = FloatVectorMult(CONCAT44(fVar12,fVar12),uVar17,2,0x20);
              in_d1 = FloatVectorSub(CONCAT44(puVar9[1],puVar9[1]),uVar16,2,0x20);
              uVar16 = FloatVectorSub(CONCAT44(uVar11,uVar11),uVar17,2,0x20);
              *puVar9 = (int)uVar16;
              puVar9[1] = (int)in_d1;
            }
          }
        }
        else if ((*(int *)(iVar6 + Constraint::type) != 1) || (fVar15 < fVar5)) goto LAB_0008e7bc;
        iVar14 = iVar14 + 1;
        if (iVar7 + 1 == iVar14) break;
        iVar6 = *(int *)(param_1 + ConstraintedPoint::constraints);
      } while( true );
    }
  }
  else {
    iVar6 = *(int *)PTR_pos_00320bdc;
    fVar12 = pfVar4[1];
    *(float *)(param_1 + iVar6) = *pfVar4;
    *(float *)(param_1 + iVar6 + 4) = fVar12;
  }
  return (int)uVar16;
}



// ===== -[sfe FUN_0008e8b4] @ 0x8e8b4 =====

undefined4 sfe__FUN_0008e8b4(int param_1,float param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  float *pfVar5;
  float fVar6;
  undefined4 uVar7;
  int iVar8;
  float fVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined8 uVar14;
  undefined8 in_d1;
  undefined8 in_d2;
  undefined8 uVar15;
  undefined4 in_s7;
  undefined4 in_s9;
  undefined8 uVar16;
  
  puVar2 = PTR_totalForce_00320f30;
  puVar1 = PTR_disableGravity_00320bd4;
  iVar8 = *(int *)PTR_totalForce_00320f30;
  *(undefined4 *)(param_1 + iVar8) = 0;
  *(undefined4 *)(iVar8 + param_1 + 4) = 0;
  if (*(char *)(param_1 + *(int *)puVar1) == '\0') {
    fVar6 = *(float *)PTR_DAT_00320cdc;
    fVar9 = *(float *)(PTR_DAT_00320cdc + 4);
    if (fVar6 == 0.0) {
      puVar10 = (undefined4 *)(param_1 + *(int *)puVar2);
      if (fVar9 == 0.0) {
        uVar12 = *(undefined4 *)(param_1 + *(int *)PTR_gravity_00320bd8);
        uVar7 = *(undefined4 *)(*(int *)PTR_gravity_00320bd8 + param_1 + 4);
        uVar14 = FloatVectorAdd(CONCAT44(*puVar10,*puVar10),CONCAT44(uVar12,uVar12),2);
        in_d1 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(uVar7,uVar7),2);
        *puVar10 = (int)uVar14;
        puVar10[1] = (int)in_d1;
        goto LAB_0008e9b0;
      }
    }
    else {
      puVar10 = (undefined4 *)(param_1 + *(int *)puVar2);
    }
    uVar14 = CONCAT44((int)((ulonglong)in_d2 >> 0x20),
                      *(undefined4 *)(*(int *)PTR_weight_00320be8 + param_1));
    uVar15 = FloatVectorMult(uVar14,CONCAT44(fVar9,fVar9),2,0x20);
    uVar16 = FloatVectorMult(uVar14,CONCAT44(fVar6,fVar6),2,0x20);
    uVar14 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),uVar15,2);
    in_d1 = FloatVectorAdd(CONCAT44(*puVar10,*puVar10),uVar16,2);
    *puVar10 = (int)in_d1;
    puVar10[1] = (int)uVar14;
  }
LAB_0008e9b0:
  puVar3 = PTR_highestForceIndex_00320f28;
  puVar1 = PTR_forces_00320f24;
  if (-1 < *(int *)(param_1 + *(int *)PTR_highestForceIndex_00320f28)) {
    iVar8 = -1;
    iVar11 = 0;
    do {
      iVar8 = iVar8 + 1;
      uVar12 = *(undefined4 *)(param_1 + *(int *)puVar2);
      puVar10 = (undefined4 *)(*(int *)puVar2 + param_1);
      uVar13 = *(undefined4 *)(*(int *)(param_1 + *(int *)puVar1) + iVar11);
      uVar7 = *(undefined4 *)(*(int *)(param_1 + *(int *)puVar1) + iVar11 + 4);
      iVar11 = iVar11 + 8;
      uVar14 = FloatVectorAdd(CONCAT44(uVar12,uVar12),CONCAT44(uVar13,uVar13),2);
      in_d1 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(uVar7,uVar7),2);
      *puVar10 = (int)uVar14;
      puVar10[1] = (int)in_d1;
    } while (iVar8 < *(int *)(param_1 + *(int *)puVar3));
  }
  puVar1 = PTR_a_00320f20;
  uVar7 = *(undefined4 *)(param_1 + *(int *)puVar2);
  puVar10 = (undefined4 *)(*(int *)puVar2 + param_1);
  uVar14 = CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                    *(undefined4 *)(*(int *)PTR_invWeight_00320f2c + param_1));
  uVar15 = FloatVectorMult(uVar14,CONCAT44(uVar7,uVar7),2,0x20);
  uVar14 = FloatVectorMult(uVar14,CONCAT44(puVar10[1],puVar10[1]),2,0x20);
  uVar16 = FloatVectorMult(CONCAT44(param_2,param_2),CONCAT44(param_2,param_2),2,0x20);
  *puVar10 = (int)uVar15;
  puVar10[1] = (int)uVar14;
  iVar8 = *(int *)puVar1;
  uVar12 = *(undefined4 *)(param_1 + *(int *)puVar2);
  uVar7 = *(undefined4 *)(*(int *)puVar2 + param_1 + 4);
  uVar14 = FloatVectorMult(uVar16,CONCAT44(uVar12,uVar12),2,0x20);
  uVar15 = FloatVectorMult(uVar16,CONCAT44(uVar7,uVar7),2,0x20);
  *(undefined4 *)(param_1 + iVar8) = (int)uVar14;
  ((undefined4 *)(param_1 + iVar8))[1] = (int)uVar15;
  pfVar5 = (float *)(ConstraintedPoint::prevPos + param_1);
  uVar14 = CONCAT44((int)((ulonglong)uVar14 >> 0x20),*pfVar5);
  if (*pfVar5 == 2.1474836e+09) {
    fVar6 = *(float *)(param_1 + *(int *)PTR_pos_00320bdc);
    fVar9 = *(float *)(*(int *)PTR_pos_00320bdc + param_1 + 4);
    uVar14 = CONCAT44(fVar6,fVar6);
    *pfVar5 = fVar6;
    pfVar5[1] = fVar9;
  }
  puVar3 = PTR_posDelta_00320be0;
  puVar2 = PTR_pos_00320bdc;
  uVar15 = CONCAT44(param_2,1.0 / param_2);
  uVar14 = FloatVectorSub(CONCAT44(in_s7,*(undefined4 *)(*(int *)PTR_pos_00320bdc + param_1)),uVar14
                          ,2,0x20);
  uVar14 = FloatVectorAdd(uVar14,CONCAT44(in_s9,*(undefined4 *)(param_1 + *(int *)puVar1)),2);
  *(int *)(param_1 + *(int *)PTR_posDelta_00320be0) = (int)uVar14;
  puVar4 = PTR_v_00320be4;
  uVar14 = FloatVectorSub(CONCAT44(0x3f800000,*(undefined4 *)(*(int *)puVar2 + param_1 + 4)),
                          CONCAT44((int)((ulonglong)uVar14 >> 0x20),
                                   *(undefined4 *)(ConstraintedPoint::prevPos + param_1 + 4)),2,0x20
                         );
  uVar14 = FloatVectorAdd(uVar14,CONCAT44(in_s7,*(undefined4 *)(*(int *)puVar1 + param_1 + 4)),2);
  *(int *)(*(int *)puVar3 + param_1 + 4) = (int)uVar14;
  iVar8 = *(int *)puVar4;
  uVar7 = *(undefined4 *)(param_1 + *(int *)puVar3);
  uVar12 = *(undefined4 *)(*(int *)puVar3 + param_1 + 4);
  uVar16 = FloatVectorMult(uVar15,CONCAT44(uVar7,uVar7),2,0x20);
  uVar14 = FloatVectorMult(uVar15,CONCAT44(uVar12,uVar12),2,0x20);
  *(undefined4 *)(iVar8 + param_1) = (int)uVar16;
  ((undefined4 *)(iVar8 + param_1))[1] = (int)uVar14;
  iVar8 = ConstraintedPoint::prevPos;
  uVar7 = *(undefined4 *)(*(int *)puVar2 + param_1 + 4);
  *(undefined4 *)(param_1 + ConstraintedPoint::prevPos) = *(undefined4 *)(param_1 + *(int *)puVar2);
  *(undefined4 *)(iVar8 + param_1 + 4) = uVar7;
  uVar12 = *(undefined4 *)(param_1 + *(int *)puVar2);
  puVar10 = (undefined4 *)(*(int *)puVar2 + param_1);
  uVar13 = *(undefined4 *)(param_1 + *(int *)puVar3);
  uVar7 = *(undefined4 *)(param_1 + *(int *)puVar3 + 4);
  uVar14 = FloatVectorAdd(CONCAT44(uVar12,uVar12),CONCAT44(uVar13,uVar13),2);
  uVar15 = FloatVectorAdd(CONCAT44(puVar10[1],puVar10[1]),CONCAT44(uVar7,uVar7),2);
  *puVar10 = (int)uVar14;
  puVar10[1] = (int)uVar15;
  return (int)uVar14;
}



