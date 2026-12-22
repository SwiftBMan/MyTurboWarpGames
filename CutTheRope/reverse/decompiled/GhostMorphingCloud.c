// Cut the Rope 2.6 (iOS) -[ GhostMorphingCloud ] decompiled by Ghidra

// ===== -[GhostMorphingCloud init] @ 0x99959 =====

/* Function Stack Size: 0x8 bytes */

ID GhostMorphingCloud::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  ID IVar5;
  u_int32_t uVar6;
  int iVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  ID local_14;
  undefined *local_10;
  
  IVar5 = Image::createWithResID_((ID)PTR_Image_00387f1c,PTR_s_createWithResID__0038229c,0xaf);
  local_10 = PTR_GhostMorphingCloud_00388a5c;
  local_14 = param_1;
  IVar5 = MultiParticles::initWithTotalParticles_andImageGrid_
                    ((ID)&local_14,PTR_s_initWithTotalParticles_andImageG_00382b9c,5,IVar5);
  if (IVar5 != 0) {
    uVar6 = _arc4random();
    puVar2 = PTR_size_00320d38;
    puVar1 = PTR_angleVar_00320d20;
    uVar9 = FixedToFP(CONCAT44(uVar6 % 0x169,uVar6 % 0x169),0,1,0,0x20);
    *(int *)(*(int *)PTR_angle_00320bf8 + IVar5) = (int)uVar9;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0x3fcccccd;
    puVar4 = PTR_life_00320d30;
    *(undefined4 *)(IVar5 + *(int *)puVar1) = 0x43b40000;
    puVar3 = PTR_duration_00320d28;
    puVar2 = PTR_DAT_00320944;
    *(undefined4 *)(IVar5 + *(int *)puVar4) = 0x3f000000;
    puVar1 = PTR_DAT_00320914;
    *(undefined4 *)(IVar5 + *(int *)puVar3) = 0x3fc00000;
    puVar4 = PTR_startColor_00320d48;
    puVar3 = PTR_endColor_00320d2c;
    if ((*puVar2 & *puVar1) == 0) {
      uVar8 = 0x41f00000;
      if (*puVar2 != 0 || *puVar1 != 0) {
        uVar8 = DAT_00099ae8;
      }
    }
    else {
      uVar8 = DAT_00099ae4;
    }
    uVar9 = *(undefined8 *)PTR_DAT_0032098c;
    uVar10 = *(undefined8 *)(PTR_DAT_0032098c + 8);
    *(undefined4 *)(*(int *)PTR_speed_00320d40 + IVar5) = uVar8;
    puVar1 = PTR_DAT_00320990;
    iVar7 = *(int *)puVar4;
    *(undefined8 *)(IVar5 + iVar7) = uVar9;
    ((undefined8 *)(IVar5 + iVar7))[1] = uVar10;
    iVar7 = *(int *)puVar3;
    uVar9 = *(undefined8 *)(puVar1 + 8);
    *(undefined8 *)(iVar7 + IVar5) = *(undefined8 *)puVar1;
    ((undefined8 *)(iVar7 + IVar5))[1] = uVar9;
  }
  return IVar5;
}



// ===== -[GhostMorphingCloud initParticle:] @ 0x99af1 =====

/* Function Stack Size: 0xc bytes */

void GhostMorphingCloud::initParticle_(ID param_1,SEL param_2,Particle *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  u_int32_t uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  undefined4 extraout_s1;
  undefined8 uVar7;
  undefined4 uVar8;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  double dVar13;
  undefined4 local_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  undefined4 local_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  ID local_38;
  undefined *local_34;
  
  dVar13 = (double)VectorSignedToFloat(*(undefined4 *)
                                        (*(int *)PTR_totalParticles_00320e7c + param_1),
                                       (byte)(in_fpscr >> 0x16) & 3);
  *(float *)(*(int *)PTR_angle_00320bf8 + param_1) =
       (float)(DAT_00099c80 / dVar13 + (double)*(float *)(*(int *)PTR_angle_00320bf8 + param_1));
  local_34 = PTR_GhostMorphingCloud_00388a5c;
  local_38 = param_1;
  MultiParticles::initParticle_((ID)&local_38,PTR_s_initParticle__003833cc,param_3);
  puVar2 = PTR_imageGrid_00320e38;
  uVar3 = _arc4random();
  puVar1 = PTR_texture_00320d18;
  iVar6 = *(int *)puVar2;
  fVar9 = 0.0;
  fVar10 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  fVar11 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  fVar12 = *(float *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_48 = 0;
  local_58 = 0;
  iVar5 = uVar3 % 3 + 2;
  fStack_54 = fVar10;
  fStack_50 = fVar11;
  fStack_4c = fVar12;
  fStack_44 = fVar10;
  fStack_40 = fVar11;
  fStack_3c = fVar12;
  _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_drawer_00320e34),
                PTR_s_setTextureQuad_atVertexQuad_atIn_003833d0,
                *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)PTR_texture_00320d18) +
                        *(int *)PTR_quads_00320e80) + iVar5 * 0x20,&local_58,
                *(undefined4 *)(param_1 + *(int *)PTR_particleCount_00320e5c));
  iVar4 = *(int *)PTR_size_00320d38;
  iVar5 = *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar1) +
                  *(int *)PTR_quadRects_00320cb0) + iVar5 * 0x10;
  uVar8 = *(undefined4 *)(iVar5 + 0xc);
  uVar7 = FloatVectorMult(CONCAT44(extraout_s1,*(undefined4 *)(iVar5 + 8)),
                          CONCAT44(extraout_s5,*(undefined4 *)(param_1 + iVar4)),2,0x20);
  param_3->field12_0x54 = (float)uVar7;
  uVar7 = FloatVectorMult(CONCAT44(extraout_s3,uVar8),
                          CONCAT44((int)((ulonglong)uVar7 >> 0x20),*(undefined4 *)(param_1 + iVar4))
                          ,2,0x20);
  param_3->field13_0x58 = (float)uVar7;
  (param_3->field6_0x30).field0_0x0 = fVar9;
  (param_3->field6_0x30).field1_0x4 = fVar10;
  (param_3->field6_0x30).field2_0x8 = fVar11;
  (param_3->field6_0x30).field3_0xc = fVar12;
  return;
}



// ===== -[GhostMorphingCloud startSystem] @ 0x99c89 =====

/* Function Stack Size: 0x8 bytes */

void GhostMorphingCloud::startSystem(ID param_1,SEL param_2)

{
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GhostMorphingCloud_00388a5c;
  local_10 = param_1;
  Particles::startSystem_((ID)&local_10,PTR_s_startSystem__00382a30,5);
  return;
}



// ===== -[GhostMorphingCloud update:] @ 0x99cb9 =====

/* Function Stack Size: 0xc bytes */

void __thiscall
GhostMorphingCloud::update_(GhostMorphingCloud *this,ID param_1,SEL param_2,float param_3)

{
  double dVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined4 extraout_s1;
  undefined8 uVar9;
  undefined4 extraout_s3;
  float fVar10;
  undefined8 extraout_d2;
  undefined4 uVar12;
  undefined8 uVar11;
  undefined8 extraout_d3;
  undefined8 uVar13;
  undefined1 auVar14 [16];
  GhostMorphingCloud *local_14;
  undefined *local_10;
  
  local_10 = PTR_GhostMorphingCloud_00388a5c;
  local_14 = this;
  MultiParticles::update_((MultiParticles *)&local_14,(ID)PTR_s_update__0038240c,param_2,param_3);
  uVar2 = DAT_00099df8;
  dVar1 = DAT_00099df0;
  iVar3 = *(int *)(this + *(int *)PTR_particleCount_00320e5c);
  if (0 < iVar3) {
    iVar8 = *(int *)PTR_endColor_00320d2c;
    iVar6 = *(int *)PTR_life_00320d30;
    iVar4 = *(int *)PTR_startColor_00320d48;
    puVar7 = (undefined4 *)(*(int *)(this + *(int *)PTR_particles_00320e64) + 0x58);
    uVar9 = CONCAT44(extraout_s1,DAT_00099dfc);
    iVar5 = 0;
    uVar11 = extraout_d2;
    uVar13 = extraout_d3;
    do {
      if (0.0 < (float)puVar7[-4]) {
        uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
        fVar10 = (float)((double)*(float *)(this + iVar6) * dVar1);
        uVar13 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*(float *)(this + iVar6)),
                                CONCAT44(uVar12,fVar10),2,0x20);
        if ((float)puVar7[-4] <= (float)uVar13) {
          auVar14 = FloatVectorSub(*(undefined1 (*) [16])(this + iVar8),
                                   *(undefined1 (*) [16])(this + iVar4),2,0x20);
          *(ulonglong *)(puVar7 + -10) = CONCAT44(auVar14._4_4_ / fVar10,auVar14._0_4_ / fVar10);
          *(ulonglong *)(puVar7 + -8) = CONCAT44(auVar14._12_4_ / fVar10,auVar14._8_4_ / fVar10);
          uVar11 = FloatVectorMult(CONCAT44(uVar12,puVar7[-1]),CONCAT44(extraout_s3,uVar2),2,0x20);
          puVar7[-1] = (int)uVar11;
          uVar11 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar11 >> 0x20),*puVar7),
                                   CONCAT44(extraout_s3,uVar2),2,0x20);
        }
        else {
          uVar11 = FloatVectorMult(CONCAT44(uVar12,puVar7[-1]),uVar9,2,0x20);
          puVar7[-1] = (int)uVar11;
          uVar11 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar11 >> 0x20),*puVar7),uVar9,2,0x20);
        }
        *puVar7 = (int)uVar11;
      }
      iVar5 = iVar5 + 1;
      puVar7 = puVar7 + 0x17;
    } while (iVar5 < iVar3);
  }
  return;
}



