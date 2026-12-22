// Cut the Rope 2.6 (iOS) -[ GhostMorpingParticles ] decompiled by Ghidra

// ===== -[GhostMorpingParticles initParticle:] @ 0x993e9 =====

/* Function Stack Size: 0xc bytes */

void GhostMorpingParticles::initParticle_(ID param_1,SEL param_2,Particle *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  u_int32_t uVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  undefined4 extraout_s1;
  undefined8 uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined8 unaff_d10;
  undefined4 uVar12;
  undefined8 unaff_d11;
  float fVar13;
  undefined8 uVar14;
  double dVar15;
  undefined4 local_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  undefined4 local_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  ID local_58;
  undefined *local_54;
  
  local_54 = PTR_GhostMorpingParticles_00388a58;
  local_58 = param_1;
  RotateableMultiParticles::initParticle_((ID)&local_58,PTR_s_initParticle__003833cc,param_3);
  uVar3 = ___divsi3(0x168,*(undefined4 *)(param_1 + *(int *)PTR_totalParticles_00320e7c));
  puVar2 = PTR_imageGrid_00320e38;
  uVar14 = FixedToFP(CONCAT44(uVar3,uVar3),0,0,0,0x20);
  uVar14 = FloatVectorAdd(uVar14,CONCAT44(extraout_s1,
                                          *(undefined4 *)(*(int *)PTR_angle_00320bf8 + param_1)),2);
  *(undefined4 *)(*(int *)PTR_angle_00320bf8 + param_1) = (int)uVar14;
  uVar4 = _arc4random();
  puVar1 = PTR_texture_00320d18;
  iVar6 = *(int *)puVar2;
  fVar8 = 0.0;
  fVar9 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  fVar10 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  fVar11 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_68 = 0;
  local_78 = 0;
  iVar5 = uVar4 % 3 + 2;
  fStack_74 = fVar9;
  fStack_70 = fVar10;
  fStack_6c = fVar11;
  fStack_64 = fVar9;
  fStack_60 = fVar10;
  fStack_5c = fVar11;
  _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_drawer_00320e34),
                PTR_s_setTextureQuad_atVertexQuad_atIn_003833d0,
                *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)PTR_texture_00320d18) +
                        *(int *)PTR_quads_00320e80) + iVar5 * 0x20,&local_78,
                *(undefined4 *)(param_1 + *(int *)PTR_particleCount_00320e5c));
  iVar5 = *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar1) +
                  *(int *)PTR_quadRects_00320cb0) + iVar5 * 0x10;
  fVar13 = *(float *)(*(int *)PTR_size_00320d38 + param_1);
  uVar12 = *(undefined4 *)(iVar5 + 8);
  uVar3 = *(undefined4 *)(iVar5 + 0xc);
  uVar4 = _arc4random();
  dVar15 = (double)VectorUnsignedToFloat(uVar4 % 0x7d1,(byte)(in_fpscr >> 0x16) & 3);
  uVar14 = CONCAT44(uVar4 % 0x7d1,
                    (float)((double)fVar13 +
                           ((double)(float)(dVar15 + DAT_000995e0) / DAT_000995e8) *
                           (double)*(float *)(*(int *)PTR_sizeVar_00320d3c + param_1)));
  uVar7 = FloatVectorMult(CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),uVar12),uVar14,2,0x20);
  uVar14 = FloatVectorMult(CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),uVar3),uVar14,2,0x20);
  param_3->field12_0x54 = (float)uVar7;
  param_3->field13_0x58 = (float)uVar14;
  (param_3->field6_0x30).field0_0x0 = fVar8;
  (param_3->field6_0x30).field1_0x4 = fVar9;
  (param_3->field6_0x30).field2_0x8 = fVar10;
  (param_3->field6_0x30).field3_0xc = fVar11;
  return;
}



// ===== -[GhostMorpingParticles initWithTotalParticles:] @ 0x995f1 =====

/* Function Stack Size: 0xc bytes */

ID GhostMorpingParticles::initWithTotalParticles_(ID param_1,SEL param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  ID IVar6;
  u_int32_t uVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  ID local_18;
  undefined *local_14;
  
  IVar6 = Image::createWithResID_((ID)PTR_Image_00387f1c,PTR_s_createWithResID__0038229c,0xaf);
  local_14 = PTR_GhostMorpingParticles_00388a58;
  local_18 = param_1;
  IVar6 = MultiParticles::initWithTotalParticles_andImageGrid_
                    ((ID)&local_18,PTR_s_initWithTotalParticles_andImageG_00382b9c,param_3,IVar6);
  puVar3 = PTR_sizeVar_00320d3c;
  if (IVar6 != 0) {
    *(undefined4 *)(IVar6 + *(int *)PTR_size_00320d38) = 0x3f19999a;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x3e4ccccd;
    uVar7 = _arc4random();
    puVar5 = PTR_rotateSpeedVar_00320d50;
    puVar4 = PTR_life_00320d30;
    puVar3 = PTR_angleVar_00320d20;
    uVar11 = FixedToFP(CONCAT44(uVar7 % 0x169,uVar7 % 0x169),0,1,0,0x20);
    *(int *)(*(int *)PTR_angle_00320bf8 + IVar6) = (int)uVar11;
    iVar8 = *(int *)puVar4;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x41700000;
    puVar3 = PTR_lifeVar_00320e58;
    *(undefined4 *)(IVar6 + *(int *)puVar5) = 0x41f00000;
    *(undefined4 *)(IVar6 + iVar8) = 0x3f4ccccd;
    puVar5 = PTR_duration_00320d28;
    *(undefined4 *)(IVar6 + *(int *)puVar3) = 0x3e99999a;
    puVar4 = PTR_DAT_00320944;
    puVar3 = PTR_DAT_00320914;
    *(undefined4 *)(IVar6 + *(int *)puVar5) = 0x3fc00000;
    uVar10 = DAT_000997f4;
    bVar1 = *puVar4;
    bVar2 = *puVar3;
    if ((bVar1 & bVar2) == 0) {
      puVar9 = &DAT_000997f8;
      if (bVar1 != 0 || bVar2 != 0) {
        puVar9 = &DAT_000997fc;
      }
      uVar10 = *puVar9;
      puVar9 = &DAT_00099800;
      if (bVar1 != 0 || bVar2 != 0) {
        puVar9 = &DAT_00099804;
      }
      *(undefined4 *)(IVar6 + *(int *)PTR_speed_00320d40) = *puVar9;
    }
    else {
      *(undefined4 *)(IVar6 + *(int *)PTR_speed_00320d40) = 0x440c0000;
    }
    puVar5 = PTR_startColor_00320d48;
    uVar11 = *(undefined8 *)PTR_DAT_0032098c;
    uVar12 = *(undefined8 *)(PTR_DAT_0032098c + 8);
    *(undefined4 *)(*(int *)PTR_speedVar_00320d44 + IVar6) = uVar10;
    puVar4 = PTR_endColor_00320d2c;
    puVar3 = PTR_DAT_00320990;
    iVar8 = *(int *)puVar5;
    *(undefined8 *)(IVar6 + iVar8) = uVar11;
    ((undefined8 *)(IVar6 + iVar8))[1] = uVar12;
    iVar8 = *(int *)puVar4;
    uVar11 = *(undefined8 *)(puVar3 + 8);
    *(undefined8 *)(iVar8 + IVar6) = *(undefined8 *)puVar3;
    ((undefined8 *)(iVar8 + IVar6))[1] = uVar11;
  }
  return IVar6;
}



// ===== -[GhostMorpingParticles update:] @ 0x99809 =====

/* Function Stack Size: 0xc bytes */

void __thiscall
GhostMorpingParticles::update_(GhostMorpingParticles *this,ID param_1,SEL param_2,float param_3)

{
  double dVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  undefined4 extraout_s1;
  undefined8 uVar12;
  undefined4 extraout_s3;
  float fVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined1 auVar16 [16];
  GhostMorpingParticles *local_20;
  undefined *local_1c;
  
  local_1c = PTR_GhostMorpingParticles_00388a58;
  local_20 = this;
  RotateableMultiParticles::update_
            ((RotateableMultiParticles *)&local_20,(ID)PTR_s_update__0038240c,param_2,param_3);
  uVar2 = DAT_00099954;
  dVar1 = DAT_00099948;
  iVar11 = *(int *)PTR_particleCount_00320e5c;
  iVar10 = *(int *)(this + iVar11);
  if (0 < iVar10) {
    iVar7 = *(int *)PTR_life_00320d30;
    iVar3 = *(int *)PTR_startColor_00320d48;
    iVar5 = *(int *)PTR_endColor_00320d2c;
    iVar8 = *(int *)PTR_particles_00320e64;
    uVar12 = CONCAT44(extraout_s1,DAT_00099950);
    iVar6 = 0;
    iVar4 = 0x58;
    do {
      puVar9 = (undefined4 *)(*(int *)(this + iVar8) + iVar4);
      if (0.0 < (float)puVar9[-4]) {
        fVar13 = (float)((double)*(float *)(this + iVar7) * dVar1);
        if ((float)puVar9[-4] < fVar13) {
          auVar16 = FloatVectorSub(*(undefined1 (*) [16])(this + iVar5),
                                   *(undefined1 (*) [16])(this + iVar3),2,0x20);
          *(ulonglong *)(puVar9 + -10) = CONCAT44(auVar16._4_4_ / fVar13,auVar16._0_4_ / fVar13);
          *(ulonglong *)(puVar9 + -8) = CONCAT44(auVar16._12_4_ / fVar13,auVar16._8_4_ / fVar13);
        }
        uVar14 = FloatVectorMult(CONCAT44(puVar9[-0x11],puVar9[-0x11]),uVar12,2,0x20);
        uVar15 = FloatVectorMult(CONCAT44(puVar9[-0x12],puVar9[-0x12]),uVar12,2,0x20);
        puVar9[-0x11] = (int)uVar14;
        puVar9[-0x12] = (int)uVar15;
        uVar14 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar14 >> 0x20),puVar9[-1]),
                                 CONCAT44(extraout_s3,uVar2),2,0x20);
        puVar9[-1] = (int)uVar14;
        uVar14 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar14 >> 0x20),*puVar9),
                                 CONCAT44(extraout_s3,uVar2),2,0x20);
        *puVar9 = (int)uVar14;
        iVar10 = *(int *)(this + iVar11);
      }
      iVar6 = iVar6 + 1;
      iVar4 = iVar4 + 0x5c;
    } while (iVar6 < iVar10);
  }
  return;
}



