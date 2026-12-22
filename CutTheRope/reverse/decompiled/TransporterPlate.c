// Cut the Rope 2.6 (iOS) -[ TransporterPlate ] decompiled by Ghidra

// ===== -[TransporterPlate initWithWidth:height:arrow:] @ 0xa6a59 =====

/* Function Stack Size: 0x14 bytes */

ID TransporterPlate::initWithWidth_height_arrow_
             (ID param_1,SEL param_2,float param_3,float param_4,int param_5)

{
  undefined *puVar1;
  undefined *op;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  ID IVar5;
  int iVar6;
  int iVar7;
  undefined4 in_r3;
  int iVar8;
  float *pfVar9;
  undefined4 in_stack_00000000;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_TransporterPlate_00388aac;
  local_28 = param_1;
  IVar4 = BaseElement::init((ID)&local_28,PTR_s_init_00382150);
  IVar5 = 0;
  if (IVar4 != 0) {
    iVar8 = *(int *)PTR_width_00320960;
    pfVar9 = (float *)(IVar4 + iVar8);
    iVar6 = *(int *)PTR_height_0032094c;
    *pfVar9 = (float)param_5;
    *(undefined4 *)(iVar6 + IVar4) = in_r3;
    iVar6 = arrow;
    *(undefined4 *)(IVar4 + arrow) = in_stack_00000000;
    *(undefined4 *)(IVar4 + offset) = 0;
    puVar2 = PTR_s_createWithResID_Quad__00382348;
    IVar5 = Image::createWithResID_Quad_
                      ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xa7,4);
    op = PTR_s_retain_00382158;
    IVar5 = _objc_msgSend(IVar5,PTR_s_retain_00382158);
    iVar3 = plateSection;
    puVar1 = PTR_parent_00320950;
    *(ID *)(IVar4 + plateSection) = IVar5;
    *(ID *)(IVar5 + *(int *)puVar1) = IVar4;
    iVar7 = *(int *)PTR_scaleInRotationCenter_00320ac0;
    *(float *)(*(int *)(IVar4 + iVar3) + *(int *)PTR_scaleX_00320958) =
         *pfVar9 / *(float *)(*(int *)(IVar4 + iVar3) + iVar8);
    *(undefined1 *)(*(int *)(IVar4 + iVar3) + iVar7) = 0;
    if (*(int *)(IVar4 + iVar6) != 0) {
      IVar5 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xa7,5);
      IVar5 = _objc_msgSend(IVar5,op);
      iVar7 = plateArrow;
      puVar1 = PTR_DAT_00320938;
      *(ID *)(IVar4 + plateArrow) = IVar5;
      BaseElement::setAnchors_(IVar5,PTR_s_setAnchors__00382d94,*(int *)puVar1);
      if (*(int *)(IVar4 + iVar6) < 1) {
        *(undefined4 *)(*(int *)(IVar4 + iVar7) + *(int *)PTR_rotation_003209c0) = 0x43340000;
      }
      _objc_msgSend(*(ID *)(IVar4 + iVar3),PTR_s_addChild__00382194,*(undefined4 *)(IVar4 + iVar7));
    }
    IVar5 = IVar4;
  }
  return IVar5;
}



// ===== -[TransporterPlate setOffset:] @ 0xa6c05 =====

/* Function Stack Size: 0xc bytes */

void TransporterPlate::setOffset_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + offset) = in_r2;
  return;
}



// ===== -[TransporterPlate move:] @ 0xa6c15 =====

/* Function Stack Size: 0xc bytes */

void TransporterPlate::move_(ID param_1,SEL param_2,float param_3)

{
  int iVar1;
  float *pfVar2;
  undefined4 in_r2;
  int iVar3;
  undefined4 in_s1;
  undefined8 uVar4;
  undefined4 in_s3;
  
  pfVar2 = (float *)(offset + param_1);
  iVar3 = *(int *)PTR_height_0032094c;
  uVar4 = FloatVectorAdd(CONCAT44(in_s1,*pfVar2),CONCAT44(in_r2,in_r2),2);
  *pfVar2 = (float)uVar4;
  iVar1 = plateSection;
  if (*(float *)(param_1 + iVar3) < (float)uVar4) {
    do {
      uVar4 = FloatVectorSub(uVar4,CONCAT44(in_s3,*(undefined4 *)(*(int *)(param_1 + iVar1) + iVar3)
                                           ),2,0x20);
      *pfVar2 = (float)uVar4;
      uVar4 = CONCAT44((int)((ulonglong)uVar4 >> 0x20),*pfVar2);
    } while (*(float *)(param_1 + iVar3) < *pfVar2);
  }
  iVar1 = plateSection;
  uVar4 = CONCAT44((int)((ulonglong)uVar4 >> 0x20),*pfVar2);
  if (*pfVar2 < 0.0) {
    do {
      uVar4 = FloatVectorAdd(uVar4,CONCAT44(in_s3,*(undefined4 *)(*(int *)(param_1 + iVar1) + iVar3)
                                           ),2);
      *pfVar2 = (float)uVar4;
    } while ((float)uVar4 < 0.0);
    return;
  }
  return;
}



// ===== -[TransporterPlate draw] @ 0xa6ccd =====

/* Function Stack Size: 0x8 bytes */

void TransporterPlate::draw(ID param_1,SEL param_2)

{
  byte bVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float fVar9;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s3;
  ulonglong uVar10;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s5;
  undefined8 uVar11;
  ulonglong uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  iVar4 = plateSection;
  puVar2 = PTR_anchor_00320948;
  uVar12 = 0;
  bVar1 = (byte)*(undefined4 *)PTR_DAT_00320980 | (byte)*(undefined4 *)PTR_DAT_0032093c;
  *(byte *)(*(int *)(param_1 + plateSection) + *(int *)PTR_parentAnchor_00320954) = bVar1;
  puVar3 = PTR_height_0032094c;
  iVar6 = *(int *)PTR_height_0032094c;
  *(byte *)(*(int *)(param_1 + iVar4) + *(int *)puVar2) = bVar1;
  fVar9 = *(float *)(*(int *)(param_1 + iVar4) + iVar6);
  uVar14 = CONCAT44(extraout_s1,fVar9);
  iVar7 = *(int *)PTR_y_00320968;
  uVar13 = FPToFixed(CONCAT44(extraout_s5,*(float *)(offset + param_1) / fVar9),0,0,3,0x20);
  uVar13 = FixedToFP(uVar13,0,0,0,0x20);
  uVar13 = FloatVectorMult(uVar14,uVar13,2,0x20);
  uVar10 = FloatVectorSub(CONCAT44(extraout_s3,*(float *)(offset + param_1)),uVar13,2,0x20);
  if (0.0 < (float)uVar10) {
    uVar12 = uVar10 & 0xffffffff;
  }
  uVar14 = FloatVectorSub(uVar14,uVar12,2,0x20);
  uVar14 = FloatVectorMult(uVar14,0xbf000000bf000000,2,0x20);
  *(int *)(*(int *)(param_1 + iVar4) + iVar7) = (int)uVar14;
  puVar2 = PTR_s_draw_003821dc;
  fVar9 = (float)uVar12 / *(float *)(*(int *)(param_1 + iVar4) + iVar6);
  iVar8 = *(int *)PTR_scaleY_0032095c;
  *(float *)(*(int *)(param_1 + iVar4) + iVar8) = fVar9;
  _objc_msgSend(*(ID *)(param_1 + iVar4),puVar2,fVar9);
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar8) = 0x3f800000;
  iVar5 = *(int *)(param_1 + iVar4);
  fVar9 = *(float *)(param_1 + iVar6);
  uVar14 = CONCAT44(extraout_s1_00,fVar9);
  uVar13 = CONCAT44(extraout_s3_00,*(undefined4 *)(iVar5 + iVar6));
  uVar11 = FloatVectorAdd(uVar12,uVar13,2);
  if ((float)uVar11 <= fVar9) {
    do {
      *(int *)(iVar5 + iVar7) = (int)uVar12;
      _objc_msgSend(*(ID *)(param_1 + iVar4),puVar2);
      iVar5 = *(int *)(param_1 + iVar4);
      fVar9 = *(float *)(param_1 + iVar6);
      uVar14 = CONCAT44(extraout_s1_01,fVar9);
      uVar13 = CONCAT44(extraout_s3_01,*(undefined4 *)(iVar5 + iVar6));
      uVar12 = FloatVectorAdd(uVar12,uVar13,2);
      uVar11 = FloatVectorAdd(uVar12,uVar13,2);
    } while ((float)uVar11 <= fVar9);
    iVar6 = *(int *)puVar3;
  }
  uVar11 = FloatVectorSub(uVar14,uVar12,2,0x20);
  uVar13 = FloatVectorSub(uVar13,uVar11,2,0x20);
  uVar15 = FloatVectorSub(uVar14,uVar11,2,0x20);
  uVar14 = FloatVectorMult(uVar13,0xbf000000bf000000,2,0x20);
  uVar14 = FloatVectorAdd(uVar15,uVar14,2);
  *(int *)(iVar5 + iVar7) = (int)uVar14;
  fVar9 = (float)uVar11 / *(float *)(*(int *)(param_1 + iVar4) + iVar6);
  *(float *)(*(int *)(param_1 + iVar4) + iVar8) = fVar9;
  _objc_msgSend(*(ID *)(param_1 + iVar4),puVar2,fVar9);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[TransporterPlate dealloc] @ 0xa6eb1 =====

/* Function Stack Size: 0x8 bytes */

void TransporterPlate::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  ID local_18;
  undefined *local_14;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + plateSection),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + plateArrow),op);
  local_14 = PTR_TransporterPlate_00388aac;
  local_18 = param_1;
  BaseElement::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



