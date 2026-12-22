// Cut the Rope 2.6 (iOS) -[ StarsBreak ] decompiled by Ghidra

// ===== -[StarsBreak initWithTotalParticles:andImageGrid:] @ 0x6fda9 =====

/* Function Stack Size: 0x10 bytes */

ID StarsBreak::initWithTotalParticles_andImageGrid_(ID param_1,SEL param_2,int param_3,ID param_4)

{
  undefined1 auVar1 [16];
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  ID IVar6;
  undefined4 *puVar7;
  int iVar8;
  ID IVar9;
  undefined4 extraout_s1;
  undefined8 uVar10;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_StarsBreak_00388954;
  local_18 = param_1;
  IVar6 = MultiParticles::initWithTotalParticles_andImageGrid_
                    ((ID)&local_18,PTR_s_initWithTotalParticles_andImageG_00382b9c,param_3,param_4);
  puVar2 = PTR_gravity_00320bfc;
  IVar9 = 0;
  if (IVar6 != 0) {
    *(undefined4 *)(IVar6 + *(int *)PTR_duration_00320d28) = 0x40000000;
    puVar3 = PTR_angle_00320bf8;
    iVar8 = *(int *)puVar2;
    *(undefined4 *)(IVar6 + iVar8) = 0;
    *(undefined4 *)(iVar8 + IVar6 + 4) = 0x43480000;
    puVar2 = PTR_angleVar_00320d20;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0xc2b40000;
    puVar3 = PTR_speed_00320d40;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0x42480000;
    puVar2 = PTR_speedVar_00320d44;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x43160000;
    puVar3 = PTR_radialAccel_00320e68;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0x428c0000;
    puVar4 = PTR_tangentialAccel_00320e74;
    puVar2 = PTR_radialAccelVar_00320e6c;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0x3f800000;
    puVar2 = PTR_tangentialAccelVar_00320e78;
    puVar3 = PTR_DAT_00320928;
    *(undefined4 *)(IVar6 + *(int *)puVar4) = 0;
    puVar4 = PTR_x_00320964;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0x3f800000;
    puVar5 = PTR_y_00320968;
    puVar2 = PTR_DAT_00320924;
    uVar10 = FloatVectorMult(CONCAT44(extraout_s1,*(undefined4 *)puVar3),0x3f0000003f000000,2,0x20);
    *(int *)(*(int *)puVar4 + IVar6) = (int)uVar10;
    puVar4 = PTR_posVar_00320d34;
    uVar10 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar10 >> 0x20),*(undefined4 *)puVar2),
                             0x3f0000003f000000,2,0x20);
    *(int *)(*(int *)puVar5 + IVar6) = (int)uVar10;
    iVar8 = *(int *)puVar4;
    uVar10 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar10 >> 0x20),*(undefined4 *)puVar3),
                             0x3f0000003f000000,2,0x20);
    *(undefined4 *)(iVar8 + IVar6) = (int)uVar10;
    puVar4 = PTR_lifeVar_00320e58;
    puVar3 = PTR_life_00320d30;
    uVar10 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar10 >> 0x20),*(undefined4 *)puVar2),
                             0x3f0000003f000000,2,0x20);
    auVar1._8_8_ = SUB168((undefined1  [16])0x0,8);
    auVar1._0_8_ = 0x3f8000003f800000;
    auVar1 = auVar1 << 0x40 | auVar1;
    ((undefined4 *)(iVar8 + IVar6))[1] = (int)uVar10;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x40800000;
    puVar2 = PTR_size_00320d38;
    *(undefined4 *)(IVar6 + *(int *)puVar4) = 0;
    puVar3 = PTR_sizeVar_00320d3c;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0x3f800000;
    puVar4 = PTR_emissionRate_00320e4c;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0;
    puVar2 = PTR_startColor_00320d48;
    *(undefined4 *)(IVar6 + *(int *)puVar4) = 0x42c80000;
    puVar3 = PTR_startColorVar_00320e70;
    puVar7 = (undefined4 *)(*(int *)puVar2 + IVar6);
    *puVar7 = *(undefined4 *)auVar1;
    puVar7[1] = *(undefined4 *)(auVar1 + (undefined1  [16])0x4);
    puVar7[2] = *(undefined4 *)(auVar1 + (undefined1  [16])0x8);
    puVar7[3] = *(undefined4 *)(auVar1 + (undefined1  [16])0xc);
    puVar2 = PTR_endColor_00320d2c;
    puVar7 = (undefined4 *)(*(int *)puVar3 + IVar6);
    *puVar7 = 0;
    puVar7[1] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    puVar7[2] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    puVar7[3] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    puVar3 = PTR_endColorVar_00320e54;
    puVar7 = (undefined4 *)(*(int *)puVar2 + IVar6);
    *puVar7 = *(undefined4 *)auVar1;
    puVar7[1] = *(undefined4 *)(auVar1 + (undefined1  [16])0x4);
    puVar7[2] = *(undefined4 *)(auVar1 + (undefined1  [16])0x8);
    puVar7[3] = *(undefined4 *)(auVar1 + (undefined1  [16])0xc);
    puVar2 = PTR_rotateSpeed_00320d4c;
    puVar7 = (undefined4 *)(*(int *)puVar3 + IVar6);
    *puVar7 = 0;
    puVar7[1] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    puVar7[2] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    puVar7[3] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    puVar3 = PTR_rotateSpeedVar_00320d50;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0;
    puVar2 = PTR_blendAdditive_00320d24;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x44160000;
    *(undefined1 *)(IVar6 + *(int *)puVar2) = 1;
    IVar9 = IVar6;
  }
  return IVar9;
}



// ===== -[StarsBreak draw] @ 0x70035 =====

/* Function Stack Size: 0x8 bytes */

void StarsBreak::draw(ID param_1,SEL param_2)

{
  ID IVar1;
  int iVar2;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  _glBlendFunc(0x302,1);
  iVar2 = *(int *)PTR_drawer_00320e34;
  IVar1 = _objc_msgSend(*(ID *)(*(int *)(*(int *)(param_1 + iVar2) + *(int *)PTR_image_00320e24) +
                               *(int *)PTR_texture_00320d18),PTR_s_getName_00382384);
  _glBindTexture(0xde1,IVar1);
  _glVertexPointer(2,0x1406,0,
                   *(undefined4 *)(*(int *)(param_1 + iVar2) + *(int *)PTR_vertices_00320e30));
  _glTexCoordPointer(2,0x1406,0,
                     *(undefined4 *)
                      (*(int *)(param_1 + iVar2) + *(int *)PTR_texCoordinates_00320e2c));
  _glEnableClientState(&DAT_00008076);
  _glBindBuffer(0x8892,*(undefined4 *)(param_1 + *(int *)PTR_colorsID_00320e44));
  _glColorPointer(4,0x1406,0,0);
  _glDrawElements(4,*(int *)(param_1 + *(int *)PTR_particleIdx_00320e60) * 6,0x1403,
                  *(undefined4 *)(*(int *)(param_1 + iVar2) + *(int *)PTR_indices_00320e28));
  _glBindBuffer(0x8892,0);
  _glDisableClientState(&DAT_00008076);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



