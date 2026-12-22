// Cut the Rope 2.6 (iOS) -[ HorizontallyTiledImage ] decompiled by Ghidra

// ===== -[HorizontallyTiledImage initWithTexture:] @ 0x7816d =====

/* Function Stack Size: 0xc bytes */

ID HorizontallyTiledImage::initWithTexture_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_HorizontallyTiledImage_0038898c;
  local_10 = param_1;
  IVar3 = Image::initWithTexture_((ID)&local_10,PTR_s_initWithTexture__003833dc,param_3);
  iVar2 = tiles;
  puVar1 = PTR_DAT_00320938;
  if (IVar3 != 0) {
    *(undefined4 *)(IVar3 + tiles) = 0xffffffff;
    *(undefined4 *)(iVar2 + IVar3 + 4) = 0xffffffff;
    *(undefined4 *)(iVar2 + IVar3 + 8) = 0xffffffff;
    *(undefined4 *)(IVar3 + align) = *(undefined4 *)puVar1;
  }
  return IVar3;
}



// ===== -[HorizontallyTiledImage setTileHorizontallyLeft:Center:Right:] @ 0x781d1 =====

/* Function Stack Size: 0x14 bytes */

void HorizontallyTiledImage::setTileHorizontallyLeft_Center_Right_
               (ID param_1,SEL param_2,int param_3,int param_4,int param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  bool bVar6;
  float fVar7;
  undefined8 in_d0;
  undefined4 uVar8;
  undefined4 extraout_s1;
  float fVar9;
  undefined8 in_d1;
  undefined4 uVar10;
  undefined4 extraout_s3;
  float fVar11;
  undefined8 in_d2;
  undefined4 uVar12;
  undefined4 extraout_s5;
  undefined4 in_s7;
  undefined4 extraout_s7;
  undefined8 uVar13;
  
  uVar8 = (undefined4)((ulonglong)in_d0 >> 0x20);
  uVar12 = (undefined4)((ulonglong)in_d2 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_d1 >> 0x20);
  if ((param_3 == 0xffffffff || param_4 == 0xffffffff) || (param_5 == 0xffffffff)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/TiledImage.m"
                 ,0x1f,"-[HorizontallyTiledImage setTileHorizontallyLeft:Center:Right:]");
    in_s7 = extraout_s7;
    uVar10 = extraout_s3;
    uVar12 = extraout_s5;
    uVar8 = extraout_s1;
  }
  iVar3 = tiles;
  puVar2 = PTR_texture_00320d18;
  puVar1 = PTR_quadRects_00320cb0;
  *(int *)(param_1 + tiles) = param_3;
  *(int *)(iVar3 + param_1 + 4) = param_4;
  *(int *)(iVar3 + param_1 + 8) = param_5;
  iVar3 = *(int *)(*(int *)(param_1 + *(int *)puVar2) + *(int *)puVar1);
  fVar9 = *(float *)(iVar3 + param_4 * 0x10 + 0xc);
  fVar11 = *(float *)(iVar3 + param_3 * 0x10 + 0xc);
  fVar7 = *(float *)(iVar3 + param_5 * 0x10 + 0xc);
  bVar6 = NAN(fVar11) || NAN(fVar9);
  if (fVar11 >= fVar9) {
    bVar6 = NAN(fVar11) || NAN(fVar7);
  }
  if ((fVar11 < fVar9 || fVar11 < fVar7) == bVar6) {
    *(float *)(*(int *)PTR_height_0032094c + param_1) = fVar11;
  }
  else {
    bVar6 = NAN(fVar9) || NAN(fVar11);
    if (fVar9 >= fVar11) {
      bVar6 = NAN(fVar9) || NAN(fVar7);
    }
    if ((fVar9 < fVar11 || fVar9 < fVar7) == bVar6) {
      *(float *)(*(int *)PTR_height_0032094c + param_1) = fVar9;
    }
    else {
      *(float *)(*(int *)PTR_height_0032094c + param_1) = fVar7;
    }
  }
  puVar5 = (undefined4 *)(offsets + param_1);
  puVar4 = (undefined4 *)(*(int *)PTR_height_0032094c + param_1);
  uVar13 = FloatVectorSub(CONCAT44(in_s7,*puVar4),CONCAT44(uVar12,fVar11),2,0x20);
  uVar13 = FloatVectorMult(uVar13,0x3f0000003f000000,2,0x20);
  *puVar5 = (int)uVar13;
  uVar13 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*puVar4),CONCAT44(uVar10,fVar9),
                          2,0x20);
  uVar13 = FloatVectorMult(uVar13,0x3f0000003f000000,2,0x20);
  puVar5[1] = (int)uVar13;
  iVar3 = rightIsInvertedLeft;
  uVar13 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*puVar4),CONCAT44(uVar8,fVar7),2
                          ,0x20);
  uVar13 = FloatVectorMult(uVar13,0x3f0000003f000000,2,0x20);
  puVar5[2] = (int)uVar13;
  *(undefined1 *)(param_1 + iVar3) = 0;
  return;
}



// ===== -[HorizontallyTiledImage setTileHorizontallyLeft:Center:] @ 0x7832d =====

/* Function Stack Size: 0x10 bytes */

void HorizontallyTiledImage::setTileHorizontallyLeft_Center_
               (ID param_1,SEL param_2,int param_3,int param_4)

{
  setTileHorizontallyLeft_Center_Right_
            (param_1,PTR_s_setTileHorizontallyLeft_Center_R_00383360,param_3,param_4,param_3);
  *(undefined1 *)(param_1 + rightIsInvertedLeft) = 1;
  return;
}



// ===== -[HorizontallyTiledImage draw] @ 0x7835d =====

/* Function Stack Size: 0x8 bytes */

void HorizontallyTiledImage::draw(ID param_1,SEL param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 *puVar13;
  undefined4 uVar14;
  undefined4 extraout_s1;
  undefined8 uVar15;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s3;
  undefined8 uVar16;
  undefined4 extraout_s3_00;
  undefined8 uVar17;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 extraout_s5_02;
  float fVar18;
  undefined8 unaff_d8;
  float fVar19;
  undefined8 unaff_d9;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined8 unaff_d11;
  undefined8 uVar22;
  undefined8 uVar23;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  iVar2 = *(int *)PTR_texture_00320d18;
  iVar11 = param_1 + tiles;
  iVar3 = *(int *)(param_1 + iVar2);
  iVar4 = *(int *)(param_1 + tiles);
  iVar5 = *(int *)(iVar3 + *(int *)PTR_quadRects_00320cb0);
  puVar6 = (undefined4 *)(iVar5 + *(int *)(iVar11 + 8) * 0x10);
  iVar8 = iVar5 + iVar4 * 0x10;
  fVar18 = (float)puVar6[2];
  uVar15 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),fVar18);
  uVar20 = (undefined4)((ulonglong)unaff_d9 >> 0x20);
  fVar19 = *(float *)(iVar8 + 8);
  uVar16 = CONCAT44(uVar20,fVar19);
  uVar23 = CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),
                    *(float *)(param_1 + *(int *)PTR_width_00320960));
  uVar22 = FloatVectorAdd(uVar16,uVar15,2);
  uVar22 = FloatVectorSub(uVar23,uVar22,2,0x20);
  if (0.0 <= (float)uVar22) {
    puVar6 = (undefined4 *)(param_1 + offsets);
    puVar13 = (undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc);
    uVar23 = FloatVectorAdd(CONCAT44(extraout_s3,*puVar13),CONCAT44(extraout_s1,*puVar6),2);
    iVar5 = *(int *)PTR_drawX_00320ab8;
    FUN_0009ef50(iVar3,iVar4,*(undefined4 *)(param_1 + iVar5),(int)uVar23);
    puVar10 = (undefined4 *)(param_1 + iVar5);
    uVar23 = FloatVectorAdd(CONCAT44(extraout_s5_01,*puVar13),CONCAT44(extraout_s1_00,puVar6[1]),2);
    uVar17 = FloatVectorAdd(uVar16,CONCAT44(extraout_s3_00,*puVar10),2);
    FUN_0009ef64(*(undefined4 *)(*(int *)PTR_height_0032094c + param_1),
                 *(undefined4 *)(param_1 + iVar2),*(undefined4 *)(iVar11 + 4),(int)uVar17,
                 (int)uVar23,(float)uVar22,*(undefined4 *)(*(int *)PTR_height_0032094c + param_1));
    if (*(char *)(param_1 + rightIsInvertedLeft) == '\0') {
      uVar16 = FloatVectorAdd(uVar16,CONCAT44(extraout_s3_01,*puVar10),2);
      uVar15 = FloatVectorAdd(CONCAT44(extraout_s5_02,*puVar13),CONCAT44(extraout_s1_01,puVar6[2]),2
                             );
      uVar16 = FloatVectorAdd(uVar22,uVar16,2);
      FUN_0009ef50(*(undefined4 *)(param_1 + iVar2),*(undefined4 *)(iVar11 + 8),(int)uVar16,
                   (int)uVar15);
    }
    else {
      _glPushMatrix();
      uVar16 = FloatVectorAdd(uVar16,CONCAT44(extraout_s1_02,*puVar10),2);
      uVar16 = FloatVectorAdd(uVar22,uVar16,2);
      uVar15 = FloatVectorAdd(uVar15,uVar16,2);
      _glTranslatef((int)uVar15,0,0);
      _glScalef(0xbf800000,0x3f800000,0x3f800000);
      uVar15 = FloatVectorAdd(CONCAT44(extraout_s3_02,*puVar13),CONCAT44(extraout_s1_03,*puVar6),2);
      FUN_0009ef50(*(undefined4 *)(param_1 + iVar2),*(undefined4 *)(iVar11 + 8),0,(int)uVar15);
      _glPopMatrix();
    }
  }
  else {
    uVar12 = puVar6[3];
    iVar9 = *(int *)PTR_drawX_00320ab8;
    uVar7 = puVar6[1];
    fVar1 = *(float *)(param_1 + *(int *)PTR_width_00320960) * 0.5;
    uVar21 = *puVar6;
    uVar14 = *(undefined4 *)(param_1 + iVar9);
    puVar6 = (undefined4 *)(param_1 + offsets);
    iVar11 = *(int *)PTR_drawY_00320abc;
    uVar16 = FloatVectorAdd(CONCAT44(extraout_s5,*(undefined4 *)(param_1 + iVar11)),
                            CONCAT44(extraout_s3,*puVar6),2);
    if (fVar19 < fVar1) {
      fVar1 = fVar19;
    }
    uVar17 = CONCAT44(uVar20,fVar1);
    FUN_0009ef24(uVar14,iVar3,*(undefined4 *)(iVar5 + iVar4 * 0x10),*(undefined4 *)(iVar8 + 4),fVar1
                 ,*(undefined4 *)(iVar8 + 0xc),uVar14,(int)uVar16);
    uVar16 = FloatVectorSub(uVar23,uVar17,2,0x20);
    if (fVar18 < (float)uVar16) {
      uVar16 = CONCAT44((int)((ulonglong)uVar16 >> 0x20),fVar18);
    }
    uVar23 = FloatVectorSub(uVar15,uVar16,2,0x20);
    uVar15 = FloatVectorAdd(CONCAT44(extraout_s5_00,*(undefined4 *)(param_1 + iVar11)),
                            CONCAT44((int)((ulonglong)uVar16 >> 0x20),puVar6[2]),2);
    uVar22 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar22 >> 0x20),uVar21),uVar23,2);
    uVar23 = FloatVectorAdd(uVar17,CONCAT44((int)((ulonglong)uVar22 >> 0x20),
                                            *(undefined4 *)(param_1 + iVar9)),2);
    FUN_0009ef24((int)uVar15,*(undefined4 *)(param_1 + iVar2),(int)uVar22,uVar7,(int)uVar16,uVar12,
                 (int)uVar23,(int)uVar15);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



