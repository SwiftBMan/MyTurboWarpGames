// Cut the Rope 2.6 (iOS) -[ CandyBreak ] decompiled by Ghidra

// ===== -[CandyBreak initWithTotalParticles:andImageGrid:] @ 0x6f019 =====

/* Function Stack Size: 0x10 bytes */

ID CandyBreak::initWithTotalParticles_andImageGrid_(ID param_1,SEL param_2,int param_3,ID param_4)

{
  undefined1 auVar1 [16];
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  ID IVar5;
  ID IVar6;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  ID local_14;
  undefined *local_10;
  
  local_10 = PTR_CandyBreak_00388948;
  local_14 = param_1;
  IVar5 = MultiParticles::initWithTotalParticles_andImageGrid_
                    ((ID)&local_14,PTR_s_initWithTotalParticles_andImageG_00382b9c,param_3,param_4);
  puVar3 = PTR_gravity_00320bfc;
  puVar2 = PTR_angle_00320bf8;
  IVar6 = 0;
  if (IVar5 != 0) {
    auVar1._8_8_ = SUB168((undefined1  [16])0x0,8);
    auVar1._0_8_ = 0x3f8000003f800000;
    auVar1 = auVar1 << 0x40 | auVar1;
    *(undefined4 *)(IVar5 + *(int *)PTR_duration_00320d28) = 0x40000000;
    iVar7 = *(int *)puVar3;
    iVar9 = *(int *)puVar2;
    *(undefined4 *)(IVar5 + iVar7) = 0;
    *(undefined4 *)(iVar7 + IVar5 + 4) = 0x43fa0000;
    puVar2 = PTR_angleVar_00320d20;
    *(undefined4 *)(IVar5 + iVar9) = 0xc2b40000;
    puVar3 = PTR_speed_00320d40;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x42480000;
    puVar2 = PTR_speedVar_00320d44;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0x43160000;
    puVar3 = PTR_radialAccel_00320e68;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x428c0000;
    puVar2 = PTR_radialAccelVar_00320e6c;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0;
    puVar3 = PTR_tangentialAccel_00320e74;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x3f800000;
    puVar2 = PTR_tangentialAccelVar_00320e78;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0;
    puVar3 = PTR_posVar_00320d34;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x3f800000;
    puVar2 = PTR_life_00320d30;
    iVar7 = *(int *)puVar3;
    *(undefined4 *)(IVar5 + iVar7) = 0;
    *(undefined4 *)(iVar7 + IVar5 + 4) = 0;
    puVar3 = PTR_lifeVar_00320e58;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x40000000;
    puVar2 = PTR_size_00320d38;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0;
    puVar3 = PTR_sizeVar_00320d3c;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x3dcccccd;
    puVar2 = PTR_emissionRate_00320e4c;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0;
    puVar3 = PTR_startColor_00320d48;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x42c80000;
    puVar4 = PTR_startColorVar_00320e70;
    puVar2 = PTR_endColor_00320d2c;
    puVar8 = (undefined4 *)(*(int *)puVar3 + IVar5);
    *puVar8 = *(undefined4 *)auVar1;
    puVar8[1] = *(undefined4 *)(auVar1 + (undefined1  [16])0x4);
    puVar8[2] = *(undefined4 *)(auVar1 + (undefined1  [16])0x8);
    puVar8[3] = *(undefined4 *)(auVar1 + (undefined1  [16])0xc);
    puVar8 = (undefined4 *)(*(int *)puVar4 + IVar5);
    *puVar8 = 0;
    puVar8[1] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    puVar8[2] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    puVar8[3] = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    puVar3 = PTR_endColorVar_00320e54;
    puVar8 = (undefined4 *)(*(int *)puVar2 + IVar5);
    *puVar8 = *(undefined4 *)auVar1;
    puVar8[1] = *(undefined4 *)(auVar1 + (undefined1  [16])0x4);
    puVar8[2] = *(undefined4 *)(auVar1 + (undefined1  [16])0x8);
    puVar8[3] = *(undefined4 *)(auVar1 + (undefined1  [16])0xc);
    puVar2 = PTR_rotateSpeed_00320d4c;
    iVar7 = *(int *)puVar3;
    *(undefined4 *)(IVar5 + iVar7) = 0;
    iVar7 = iVar7 + IVar5;
    *(undefined4 *)(iVar7 + 4) = 0;
    *(undefined4 *)(iVar7 + 8) = 0;
    *(undefined4 *)(iVar7 + 0xc) = 0;
    puVar3 = PTR_rotateSpeedVar_00320d50;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0;
    puVar2 = PTR_blendAdditive_00320d24;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0x44160000;
    *(undefined1 *)(IVar5 + *(int *)puVar2) = 0;
    IVar6 = IVar5;
  }
  return IVar6;
}



// ===== -[CandyBreak initParticle:] @ 0x6f23d =====

/* Function Stack Size: 0xc bytes */

void CandyBreak::initParticle_(ID param_1,SEL param_2,Particle *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  u_int32_t uVar3;
  float fVar4;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  ID local_24;
  undefined *local_20;
  
  local_20 = PTR_CandyBreak_00388948;
  local_24 = param_1;
  RotateableMultiParticles::initParticle_((ID)&local_24,PTR_s_initParticle__003833cc,param_3);
  puVar2 = PTR_imageGrid_00320e38;
  puVar1 = PTR_texture_00320d18;
  uVar3 = _arc4random();
  uStack_40 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  uStack_3c = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_38 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = 0;
  local_44 = 0;
  uStack_30 = uStack_40;
  uStack_2c = uStack_3c;
  uStack_28 = uStack_38;
  _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_drawer_00320e34),
                PTR_s_setTextureQuad_atVertexQuad_atIn_003833d0,
                *(int *)(*(int *)(*(int *)(param_1 + *(int *)puVar2) + *(int *)puVar1) +
                        *(int *)PTR_quads_00320e80) + (uVar3 % 5) * 0x20 + 0x60,&local_44,
                *(undefined4 *)(param_1 + *(int *)PTR_particleCount_00320e5c));
  fVar4 = 16.0;
  if (*PTR_DAT_00320914 != '\0') {
    fVar4 = 32.0;
  }
  param_3->field12_0x54 = fVar4;
  param_3->field13_0x58 = fVar4;
  return;
}



// ===== -[CandyBreak draw] @ 0x6f335 =====

/* Function Stack Size: 0x8 bytes */

void CandyBreak::draw(ID param_1,SEL param_2)

{
  ID IVar1;
  int iVar2;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  _glBlendFunc(1,0x303);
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



