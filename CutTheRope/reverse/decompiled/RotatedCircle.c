// Cut the Rope 2.6 (iOS) -[ RotatedCircle ] decompiled by Ghidra

// ===== -[RotatedCircle init] @ 0x8c599 =====

/* Function Stack Size: 0x8 bytes */

ID RotatedCircle::init(ID param_1,SEL param_2)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ID IVar10;
  ID IVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  undefined4 uVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  undefined4 extraout_s1;
  undefined8 uVar21;
  undefined4 extraout_s1_00;
  ID local_30;
  undefined *local_2c;
  
  puVar5 = PTR_s_init_00382150;
  local_2c = PTR_RotatedCircle_00388a18;
  local_30 = param_1;
  IVar10 = BaseElement::init((ID)&local_30,PTR_s_init_00382150);
  if (IVar10 != 0) {
    IVar11 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar11 = DynamicArray::init(IVar11,puVar5);
    *(ID *)(IVar10 + containedObjects) = IVar11;
    *(undefined4 *)(IVar10 + soundPlaying) = 0xffffffff;
    puVar6 = PTR_s_createWithResID_Quad__00382348;
    IVar11 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xab,2);
    iVar7 = vinilStickerL;
    bVar4 = (byte)*(undefined4 *)PTR_DAT_00320d9c;
    bVar2 = (byte)*(undefined4 *)PTR_DAT_00320988 | bVar4;
    iVar20 = *(int *)PTR_anchor_00320948;
    *(ID *)(IVar10 + vinilStickerL) = IVar11;
    *(byte *)(IVar11 + iVar20) = bVar2;
    uVar1 = *PTR_DAT_00320938;
    iVar12 = *(int *)PTR_parentAnchor_00320954;
    *(undefined1 *)(*(int *)(IVar10 + iVar7) + iVar12) = uVar1;
    iVar13 = *(int *)PTR_rotationCenterX_003209c4;
    iVar18 = *(int *)PTR_width_00320960;
    uVar21 = FloatVectorMult(CONCAT44(extraout_s1,*(undefined4 *)(*(int *)(IVar10 + iVar7) + iVar18)
                                     ),0x3f0000003f000000,2,0x20);
    *(int *)(iVar13 + *(int *)(IVar10 + iVar7)) = (int)uVar21;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,2);
    iVar8 = vinilStickerR;
    iVar14 = *(int *)PTR_scaleX_00320958;
    *(ID *)(IVar10 + vinilStickerR) = IVar11;
    *(undefined4 *)(IVar11 + iVar14) = 0xbf800000;
    *(byte *)(*(int *)(IVar10 + iVar8) + iVar20) = bVar2;
    *(undefined1 *)(*(int *)(IVar10 + iVar8) + iVar12) = uVar1;
    uVar21 = FloatVectorMult(CONCAT44(extraout_s1_00,
                                      *(undefined4 *)(*(int *)(IVar10 + iVar8) + iVar18)),
                             0x3f0000003f000000,2,0x20);
    *(int *)(iVar13 + *(int *)(IVar10 + iVar8)) = (int)uVar21;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,3);
    puVar5 = PTR_s_retain_00382158;
    IVar11 = _objc_msgSend(IVar11,PTR_s_retain_00382158);
    *(ID *)(IVar10 + vinilCenter) = IVar11;
    *(undefined1 *)(IVar11 + iVar20) = uVar1;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,1);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    *(ID *)(IVar10 + vinilHighlightL) = IVar11;
    uVar17 = *(undefined4 *)PTR_DAT_00320980;
    bVar2 = bVar4 | (byte)uVar17;
    *(byte *)(IVar11 + iVar20) = bVar2;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,1);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    iVar12 = vinilHighlightR;
    *(ID *)(IVar10 + vinilHighlightR) = IVar11;
    *(undefined4 *)(IVar11 + iVar14) = 0xbf800000;
    uVar15 = *(undefined4 *)PTR_DAT_003209a8;
    bVar3 = (byte)uVar15 | (byte)uVar17;
    *(byte *)(*(int *)(IVar10 + iVar12) + iVar20) = bVar3;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,5);
    iVar12 = vinilControllerL;
    *(ID *)(IVar10 + vinilControllerL) = IVar11;
    *(undefined1 *)(IVar11 + iVar20) = uVar1;
    iVar19 = *(int *)PTR_rotation_003209c0;
    *(undefined4 *)(*(int *)(IVar10 + iVar12) + iVar19) = 0x42b40000;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,5);
    iVar13 = vinilControllerR;
    *(ID *)(IVar10 + vinilControllerR) = IVar11;
    *(undefined1 *)(IVar11 + iVar20) = uVar1;
    *(undefined4 *)(*(int *)(IVar10 + iVar13) + iVar19) = 0xc2b40000;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,4);
    iVar18 = vinilActiveControllerL;
    *(ID *)(IVar10 + vinilActiveControllerL) = IVar11;
    *(undefined1 *)(IVar11 + iVar20) = *(undefined1 *)(*(int *)(IVar10 + iVar12) + iVar20);
    *(undefined4 *)(*(int *)(IVar10 + iVar18) + iVar19) =
         *(undefined4 *)(*(int *)(IVar10 + iVar12) + iVar19);
    iVar16 = *(int *)PTR_visible_003209d4;
    *(undefined1 *)(*(int *)(IVar10 + iVar18) + iVar16) = 0;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,4);
    iVar9 = vinilActiveControllerR;
    *(ID *)(IVar10 + vinilActiveControllerR) = IVar11;
    *(undefined1 *)(IVar11 + iVar20) = *(undefined1 *)(*(int *)(IVar10 + iVar13) + iVar20);
    *(undefined4 *)(*(int *)(IVar10 + iVar9) + iVar19) =
         *(undefined4 *)(*(int *)(IVar10 + iVar13) + iVar19);
    *(undefined1 *)(*(int *)(IVar10 + iVar9) + iVar16) = 0;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,0);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    *(ID *)(IVar10 + vinilBL) = IVar11;
    *(byte *)(IVar11 + iVar20) = bVar2;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,0);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    iVar16 = vinilBR;
    *(ID *)(IVar10 + vinilBR) = IVar11;
    *(undefined4 *)(IVar11 + iVar14) = 0xbf800000;
    *(byte *)(*(int *)(IVar10 + iVar16) + iVar20) = bVar3;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,0);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    iVar16 = vinilTL;
    iVar19 = *(int *)PTR_scaleY_0032095c;
    *(ID *)(IVar10 + vinilTL) = IVar11;
    *(undefined4 *)(IVar11 + iVar19) = 0xbf800000;
    uVar17 = *(undefined4 *)PTR_DAT_00320934;
    *(byte *)(*(int *)(IVar10 + iVar16) + iVar20) = bVar4 | (byte)uVar17;
    IVar11 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar6,0xab,0);
    IVar11 = _objc_msgSend(IVar11,puVar5);
    iVar16 = vinilTR;
    *(ID *)(IVar10 + vinilTR) = IVar11;
    *(undefined4 *)(IVar11 + iVar19) = 0xbf800000;
    *(undefined4 *)(*(int *)(IVar10 + iVar16) + iVar14) = 0xbf800000;
    *(byte *)(*(int *)(IVar10 + iVar16) + iVar20) = (byte)uVar15 | (byte)uVar17;
    *(undefined1 *)(IVar10 + *(int *)PTR_passColorToChilds_00320a84) = 0;
    puVar5 = PTR_s_addChild__00382194;
    BaseElement::addChild_(IVar10,PTR_s_addChild__00382194,*(ID *)(IVar10 + iVar7));
    BaseElement::addChild_(IVar10,puVar5,*(ID *)(IVar10 + iVar8));
    BaseElement::addChild_(IVar10,puVar5,*(ID *)(IVar10 + iVar18));
    BaseElement::addChild_(IVar10,puVar5,*(ID *)(IVar10 + iVar9));
    BaseElement::addChild_(IVar10,puVar5,*(ID *)(IVar10 + iVar12));
    BaseElement::addChild_(IVar10,puVar5,*(ID *)(IVar10 + iVar13));
  }
  return IVar10;
}



// ===== -[RotatedCircle setSize:] @ 0x8ca69 =====

/* Function Stack Size: 0xc bytes */

void RotatedCircle::setSize_(ID param_1,SEL param_2,float param_3)

{
  double dVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  float in_r2;
  int iVar5;
  int iVar6;
  int iVar7;
  float fVar8;
  undefined4 uVar9;
  undefined4 in_s1;
  undefined8 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  
  iVar3 = vinilHighlightR;
  puVar2 = PTR_scaleY_0032095c;
  dVar1 = DAT_0008cce0;
  fVar8 = in_r2 / DAT_0008cce8;
  uVar10 = CONCAT44(in_s1,fVar8);
  *(float *)(param_1 + size) = in_r2;
  iVar4 = vinilHighlightL;
  iVar7 = *(int *)puVar2;
  *(float *)(*(int *)(param_1 + iVar3) + iVar7) = fVar8;
  uVar12 = FloatVectorNeg(uVar10,2,2);
  *(float *)(*(int *)(param_1 + iVar4) + iVar7) = fVar8;
  uVar9 = DAT_0008ccec;
  iVar6 = *(int *)PTR_scaleX_00320958;
  *(float *)(*(int *)(param_1 + iVar4) + iVar6) = fVar8;
  iVar5 = vinilBR;
  uVar11 = (undefined4)uVar12;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar11;
  *(float *)(*(int *)(param_1 + iVar5) + iVar7) = fVar8;
  iVar3 = vinilBL;
  *(float *)(*(int *)(param_1 + vinilBL) + iVar7) = fVar8;
  *(float *)(*(int *)(param_1 + iVar3) + iVar6) = fVar8;
  *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar6) = uVar11;
  iVar3 = vinilTL;
  *(float *)(*(int *)(param_1 + vinilTL) + iVar6) = fVar8;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar7) = uVar11;
  iVar3 = vinilTR;
  *(undefined4 *)(*(int *)(param_1 + vinilTR) + iVar7) = uVar11;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar11;
  iVar3 = vinilStickerR;
  uVar12 = uVar10;
  if ((double)fVar8 < dVar1) {
    uVar12 = CONCAT44(in_s1,uVar9);
  }
  uVar9 = (undefined4)uVar12;
  *(undefined4 *)(*(int *)(param_1 + vinilStickerR) + iVar7) = uVar9;
  iVar5 = vinilStickerL;
  *(undefined4 *)(*(int *)(param_1 + vinilStickerL) + iVar7) = uVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar6) = uVar9;
  uVar12 = FloatVectorNeg(uVar12,2,2);
  if (fVar8 < 0.75) {
    uVar10 = CONCAT44(in_s1,0x3f400000);
  }
  *(int *)(*(int *)(param_1 + iVar3) + iVar6) = (int)uVar12;
  iVar3 = vinilControllerR;
  uVar9 = (undefined4)uVar10;
  *(undefined4 *)(*(int *)(param_1 + vinilControllerR) + iVar7) = uVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar9;
  iVar3 = vinilControllerL;
  *(undefined4 *)(*(int *)(param_1 + vinilControllerL) + iVar7) = uVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar9;
  iVar3 = vinilActiveControllerR;
  *(undefined4 *)(*(int *)(param_1 + vinilActiveControllerR) + iVar7) = uVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar9;
  iVar3 = vinilActiveControllerL;
  *(undefined4 *)(*(int *)(param_1 + vinilActiveControllerL) + iVar7) = uVar9;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6) = uVar9;
  iVar3 = vinilCenter;
  puVar2 = PTR_width_00320960;
  *(float *)(*(int *)(param_1 + vinilCenter) + iVar6) =
       (1.0 - *(float *)(*(int *)(param_1 + iVar5) + iVar6)) * -0.5 + 1.0;
  iVar5 = *(int *)puVar2;
  *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar7) =
       *(undefined4 *)(*(int *)(param_1 + iVar3) + iVar6);
  uVar12 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar12 >> 0x20),
                                    *(undefined4 *)(iVar5 + *(int *)(param_1 + iVar4))),
                           CONCAT44((int)((ulonglong)uVar10 >> 0x20),
                                    *(undefined4 *)(iVar6 + *(int *)(param_1 + iVar4))),2,0x20);
  *(int *)(sizeInPixels + param_1) = (int)uVar12;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            ((int)uVar12,param_1,PTR_s_updateChildPositions_003836a4);
  return;
}



// ===== -[RotatedCircle hasOneHandle] @ 0x8ccf1 =====

/* Function Stack Size: 0x8 bytes */

char RotatedCircle::hasOneHandle(ID param_1,SEL param_2)

{
  return *(byte *)(*(int *)(param_1 + vinilControllerL) + *(int *)PTR_visible_003209d4) ^ 1;
}



// ===== -[RotatedCircle setHasOneHandle:] @ 0x8cd15 =====

/* Function Stack Size: 0xc bytes */

void RotatedCircle::setHasOneHandle_(ID param_1,SEL param_2,char param_3)

{
  *(bool *)(*(int *)(param_1 + vinilControllerL) + *(int *)PTR_visible_003209d4) = param_3 == '\0';
  return;
}



// ===== -[RotatedCircle isLeftControllerActive] @ 0x8cd41 =====

/* Function Stack Size: 0x8 bytes */

char RotatedCircle::isLeftControllerActive(ID param_1,SEL param_2)

{
  return *(char *)(*(int *)(param_1 + vinilActiveControllerL) + *(int *)PTR_visible_003209d4);
}



// ===== -[RotatedCircle setIsLeftControllerActive:] @ 0x8cd61 =====

/* Function Stack Size: 0xc bytes */

void RotatedCircle::setIsLeftControllerActive_(ID param_1,SEL param_2,char param_3)

{
  *(bool *)(*(int *)(param_1 + vinilActiveControllerL) + *(int *)PTR_visible_003209d4) =
       param_3 != '\0';
  return;
}



// ===== -[RotatedCircle isRightControllerActive] @ 0x8cd89 =====

/* Function Stack Size: 0x8 bytes */

char RotatedCircle::isRightControllerActive(ID param_1,SEL param_2)

{
  return *(char *)(*(int *)(param_1 + vinilActiveControllerR) + *(int *)PTR_visible_003209d4);
}



// ===== -[RotatedCircle setIsRightControllerActive:] @ 0x8cda9 =====

/* Function Stack Size: 0xc bytes */

void RotatedCircle::setIsRightControllerActive_(ID param_1,SEL param_2,char param_3)

{
  *(bool *)(*(int *)(param_1 + vinilActiveControllerR) + *(int *)PTR_visible_003209d4) =
       param_3 != '\0';
  return;
}



// ===== -[RotatedCircle containsSameObjectWithAnotherCircle] @ 0x8cdd1 =====

/* Function Stack Size: 0x8 bytes */

char RotatedCircle::containsSameObjectWithAnotherCircle(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *puVar1;
  char cVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  ID self;
  uint uVar6;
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
  iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + circlesArray);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  local_24 = iVar5;
  IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  puVar1 = PTR_s_containsSameObjectWithCircle__003836a8;
  if (IVar3 == 0) {
    cVar2 = '\0';
  }
  else {
    iVar5 = *local_7c;
    do {
      uVar6 = 0;
      do {
        if (*local_7c != iVar5) {
          _objc_enumerationMutation(self);
        }
        IVar4 = *(ID *)(iStack_80 + uVar6 * 4);
        if ((IVar4 != param_1) &&
           (cVar2 = containsSameObjectWithCircle_(param_1,puVar1,IVar4), cVar2 != '\0')) {
          cVar2 = '\x01';
          goto LAB_0008ce90;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar3);
      IVar3 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar3 != 0);
    cVar2 = '\0';
LAB_0008ce90:
    iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
  }
  if (iVar5 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return cVar2;
}



// ===== -[RotatedCircle draw] @ 0x8ceb5 =====

/* Function Stack Size: 0x8 bytes */

void RotatedCircle::draw(ID param_1,SEL param_2)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  char cVar11;
  int iVar12;
  ID self;
  ID IVar13;
  int iVar14;
  ID IVar15;
  ID IVar16;
  undefined4 *puVar17;
  int iVar18;
  undefined4 *puVar19;
  undefined4 uVar20;
  int iVar21;
  undefined4 *puVar22;
  float fVar23;
  uint uVar24;
  ID self_00;
  float fVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  ID local_ac;
  undefined *local_a8;
  undefined8 local_a4;
  undefined8 local_9c;
  undefined8 local_94;
  undefined8 uStack_8c;
  undefined1 auStack_84 [64];
  int local_44;
  
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  cVar11 = isRightControllerActive(param_1,PTR_s_isRightControllerActive_003836ac);
  if ((cVar11 != '\0') ||
     (cVar11 = isLeftControllerActive(param_1,PTR_s_isLeftControllerActive_003836b0), cVar11 != '\0'
     )) {
    _glDisable(0xde1);
    _glBlendFunc(1,0x303);
    fVar25 = *(float *)(*(int *)PTR_color_003209b4 + param_1 + 0xc);
    bVar1 = *PTR_DAT_00320914;
    bVar2 = *PTR_DAT_00320944;
    fVar23 = *(float *)(PTR_DAT_00320cec + 0xc);
    if (fVar25 != 1.0) {
      fVar23 = fVar25;
    }
    if ((bVar2 & bVar1) == 0) {
      dVar28 = 2.0;
      if (bVar1 != 0 || bVar2 != 0) {
        dVar28 = 4.0;
      }
    }
    else {
      dVar28 = 8.0;
    }
    uVar20 = 0x33;
    if (bVar1 != 0 || bVar2 != 0) {
      uVar20 = 0x51;
    }
    dVar27 = (double)*(float *)(*(int *)(param_1 + vinilControllerL) + *(int *)PTR_scaleX_00320958);
    if ((bVar2 & bVar1) == 0) {
      dVar26 = 2.0;
      dVar29 = 1.0;
      if (bVar1 != 0 || bVar2 != 0) {
        dVar29 = 2.0;
        dVar26 = 4.0;
      }
    }
    else {
      dVar29 = 4.0;
      dVar26 = 8.0;
    }
    FUN_0009f4c8(*(undefined4 *)(*(int *)PTR_x_00320964 + param_1),
                 *(undefined4 *)(param_1 + *(int *)PTR_y_00320968),
                 (float)((double)*(float *)(param_1 + sizeInPixels) + dVar28 * dVar27),0,0x40c90fdb,
                 uVar20,(float)((dVar26 + dVar29) * dVar27),*(undefined4 *)PTR_DAT_00320cec,
                 *(undefined4 *)(PTR_DAT_00320cec + 4),*(undefined4 *)(PTR_DAT_00320cec + 8),fVar23)
    ;
    _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
    _glEnable(0xde1);
  }
  iVar7 = vinilHighlightL;
  iVar12 = *(int *)PTR_color_003209b4;
  puVar17 = (undefined4 *)(param_1 + iVar12);
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  puVar19 = (undefined4 *)(*(int *)(param_1 + vinilHighlightL) + iVar12);
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  iVar8 = vinilHighlightR;
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  puVar19 = (undefined4 *)(*(int *)(param_1 + vinilHighlightR) + iVar12);
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  puVar19 = (undefined4 *)(*(int *)(param_1 + vinilControllerL) + iVar12);
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  iVar10 = vinilBR;
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  puVar19 = (undefined4 *)(*(int *)(param_1 + vinilControllerR) + iVar12);
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  iVar9 = vinilBL;
  puVar19 = (undefined4 *)(*(int *)(param_1 + iVar10) + iVar12);
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  iVar21 = *(int *)(param_1 + vinilBL);
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  puVar19 = (undefined4 *)(iVar21 + iVar12);
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  iVar14 = vinilTR;
  iVar21 = vinilTL;
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  puVar22 = (undefined4 *)(*(int *)(param_1 + vinilTR) + iVar12);
  puVar19 = (undefined4 *)(iVar12 + *(int *)(param_1 + vinilTL));
  *puVar22 = *puVar17;
  puVar22[1] = uVar20;
  puVar22[2] = uVar3;
  puVar22[3] = uVar4;
  uVar20 = puVar17[1];
  uVar3 = puVar17[2];
  uVar4 = puVar17[3];
  *puVar19 = *puVar17;
  puVar19[1] = uVar20;
  puVar19[2] = uVar3;
  puVar19[3] = uVar4;
  op_00 = PTR_s_draw_003821dc;
  _objc_msgSend(*(ID *)(param_1 + iVar21),PTR_s_draw_003821dc);
  _objc_msgSend(*(ID *)(param_1 + iVar14),op_00);
  _objc_msgSend(*(ID *)(param_1 + iVar9),op_00);
  _objc_msgSend(*(ID *)(param_1 + iVar10),op_00);
  _glDisable(0xde1);
  _glBlendFunc(0x302,0x303);
  iVar10 = circlesArray;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_94 = 0;
  uStack_8c = 0;
  local_a4 = 0;
  local_9c = 0;
  self = *(ID *)(param_1 + circlesArray);
  IVar13 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_a4,auStack_84,
                         0x10);
  iVar9 = sizeInPixels;
  op_02 = PTR_s_containsSameObjectWithAnotherCir_003836b4;
  op_01 = PTR_s_getObjectIndex__00382abc;
  puVar6 = PTR_DAT_00320944;
  puVar5 = PTR_DAT_00320914;
  if (IVar13 != 0) {
    iVar21 = *(int *)PTR_y_00320968;
    iVar18 = *(int *)PTR_x_00320964;
    puVar19 = (undefined4 *)(sizeInPixels + param_1);
    iVar14 = *(int *)local_9c;
    iVar12 = *(int *)PTR_scaleX_00320958;
    do {
      uVar24 = 0;
      do {
        if (*(int *)local_9c != iVar14) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(local_a4._4_4_ + uVar24 * 4);
        if ((self_00 != param_1) && (IVar15 = _objc_msgSend(self_00,op_02), (IVar15 & 0xff) != 0)) {
          IVar15 = _objc_msgSend(*(ID *)(param_1 + iVar10),op_01,self_00);
          IVar16 = _objc_msgSend(*(ID *)(param_1 + iVar10),op_01,param_1);
          if ((int)IVar15 < (int)IVar16) {
            fVar23 = 28.0;
            uVar20 = 0x33;
            bVar1 = *puVar6;
            bVar2 = *puVar5;
            if (bVar2 != 0 || bVar1 != 0) {
              uVar20 = 0x51;
            }
            if (((bVar1 & bVar2) == 0) && (fVar23 = 7.0, bVar2 != 0 || bVar1 != 0)) {
              fVar23 = 14.0;
            }
            FUN_0009f860(*(undefined4 *)(param_1 + iVar18),*(undefined4 *)(iVar21 + param_1),
                         *puVar19,*(undefined4 *)(iVar18 + self_00),
                         *(undefined4 *)(iVar21 + self_00),*(undefined4 *)(iVar9 + self_00),uVar20,
                         fVar23 * *(float *)(*(int *)(self_00 + iVar7) + iVar12) * 0.5,0x3f800000,
                         0x3f800000,0x3f800000,0x3e4ccccd);
          }
        }
        uVar24 = uVar24 + 1;
      } while (uVar24 < IVar13);
      IVar13 = _objc_msgSend(self,op,&local_a4,auStack_84,0x10);
    } while (IVar13 != 0);
  }
  _glBlendFunc(1,0x303);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _objc_msgSend(*(ID *)(param_1 + iVar7),op_00);
  _objc_msgSend(*(ID *)(param_1 + iVar8),op_00);
  local_a8 = PTR_RotatedCircle_00388a18;
  local_ac = param_1;
  BaseElement::draw((ID)&local_ac,op_00);
  _objc_msgSend(*(ID *)(param_1 + vinilCenter),op_00);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[RotatedCircle updateChildPositions] @ 0x8d461 =====

/* Function Stack Size: 0x8 bytes */

void RotatedCircle::updateChildPositions(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  int iVar13;
  undefined4 *puVar14;
  undefined4 uVar15;
  undefined8 uVar16;
  undefined8 in_d1;
  undefined8 uVar17;
  float fVar18;
  float fVar19;
  undefined4 uVar20;
  undefined8 in_d3;
  undefined8 uVar21;
  float fVar22;
  undefined8 in_d5;
  undefined8 uVar23;
  float fVar24;
  undefined8 in_d6;
  undefined8 uVar25;
  double dVar26;
  
  iVar4 = vinilCenter;
  puVar3 = PTR_width_00320960;
  iVar7 = *(int *)PTR_x_00320964;
  puVar14 = (undefined4 *)(param_1 + iVar7);
  iVar8 = *(int *)PTR_y_00320968;
  *(undefined4 *)(*(int *)(param_1 + vinilCenter) + iVar7) = *puVar14;
  puVar2 = PTR_scaleX_00320958;
  puVar1 = PTR_height_0032094c;
  puVar12 = (undefined4 *)(param_1 + iVar8);
  iVar13 = *(int *)puVar3;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar8) = *puVar12;
  iVar6 = vinilBL;
  iVar5 = vinilControllerL;
  iVar4 = vinilHighlightL;
  iVar9 = *(int *)(param_1 + vinilBL);
  iVar11 = *(int *)puVar2;
  iVar10 = *(int *)(param_1 + vinilHighlightL);
  uVar17 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d1 >> 0x20),*(undefined4 *)(iVar10 + iVar13)
                                   ),0x3f0000003f000000,2,0x20);
  uVar21 = FloatVectorMult(CONCAT44((int)((ulonglong)in_d3 >> 0x20),
                                    *(undefined4 *)(iVar10 + *(int *)puVar1)),0x3f0000003f000000,2,
                           0x20);
  fVar24 = *(float *)(*(int *)PTR_scaleY_0032095c + iVar10);
  fVar18 = *(float *)(iVar9 + iVar13);
  fVar19 = *(float *)(sizeInPixels + param_1);
  uVar16 = CONCAT44((int)((ulonglong)(double)(float)uVar17 >> 0x20),
                    *(float *)(iVar9 + *(int *)puVar1) * 0.5 *
                    (1.0 - *(float *)(iVar9 + *(int *)PTR_scaleY_0032095c)));
  uVar23 = CONCAT44((int)((ulonglong)in_d5 >> 0x20),
                    (float)((double)(float)uVar17 * (1.0 - (double)*(float *)(iVar10 + iVar11))));
  uVar17 = CONCAT44((int)((ulonglong)uVar17 >> 0x20),
                    (float)((double)fVar18 * 0.5 * (1.0 - (double)*(float *)(iVar9 + iVar11))));
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    dVar26 = (double)*(float *)(size + param_1) * DAT_0008d810 + DAT_0008d818;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      dVar26 = dVar26 + dVar26;
    }
  }
  else {
    dVar26 = ((double)*(float *)(size + param_1) * DAT_0008d810 + DAT_0008d818) * 4.0;
  }
  uVar25 = FloatVectorAdd(uVar23,CONCAT44((int)((ulonglong)in_d6 >> 0x20),*puVar14),2);
  uVar20 = *(undefined4 *)(*(int *)(param_1 + vinilControllerL) + iVar13);
  fVar22 = *(float *)(*(int *)(param_1 + vinilControllerL) + iVar11);
  *(int *)(iVar10 + iVar7) = (int)uVar25;
  iVar9 = vinilHighlightR;
  uVar23 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar25 >> 0x20),*puVar14),uVar23,2,0x20);
  *(int *)(*(int *)(param_1 + vinilHighlightR) + iVar7) = (int)uVar23;
  uVar21 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar23 >> 0x20),*puVar12),
                          CONCAT44((int)((ulonglong)uVar21 >> 0x20),(float)uVar21 * (1.0 - fVar24)),
                          2,0x20);
  *(int *)(*(int *)(param_1 + iVar9) + iVar8) = (int)uVar21;
  *(int *)(*(int *)(param_1 + iVar4) + iVar8) = (int)uVar21;
  iVar9 = vinilTL;
  uVar21 = FloatVectorAdd(uVar17,CONCAT44((int)((ulonglong)uVar21 >> 0x20),*puVar14),2);
  *(int *)(*(int *)(param_1 + vinilTL) + iVar7) = (int)uVar21;
  *(int *)(*(int *)(param_1 + iVar6) + iVar7) = (int)uVar21;
  iVar10 = vinilTR;
  uVar17 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar21 >> 0x20),*puVar14),uVar17,2,0x20);
  *(int *)(*(int *)(param_1 + vinilTR) + iVar7) = (int)uVar17;
  iVar4 = vinilBR;
  *(int *)(*(int *)(param_1 + vinilBR) + iVar7) = (int)uVar17;
  uVar17 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar17 >> 0x20),*puVar12),uVar16,2,0x20);
  *(int *)(*(int *)(param_1 + iVar4) + iVar8) = (int)uVar17;
  *(int *)(*(int *)(param_1 + iVar6) + iVar8) = (int)uVar17;
  uVar15 = (undefined4)((ulonglong)uVar17 >> 0x20);
  uVar16 = FloatVectorAdd(uVar16,CONCAT44(uVar15,*puVar12),2);
  *(int *)(*(int *)(param_1 + iVar10) + iVar8) = (int)uVar16;
  *(int *)(*(int *)(param_1 + iVar9) + iVar8) = (int)uVar16;
  iVar4 = vinilControllerR;
  uVar16 = FloatVectorMult(CONCAT44((int)((ulonglong)(double)fVar18 >> 0x20),uVar20),
                           0x3f0000003f000000,2,0x20);
  uVar16 = CONCAT44((int)((ulonglong)uVar16 >> 0x20),
                    (float)(((double)fVar19 - dVar26) +
                           (1.0 - (double)fVar22) * (double)(float)uVar16));
  uVar17 = FloatVectorSub(CONCAT44(uVar15,*puVar14),uVar16,2,0x20);
  *(int *)(*(int *)(param_1 + iVar5) + iVar7) = (int)uVar17;
  uVar16 = FloatVectorAdd(uVar16,CONCAT44((int)((ulonglong)uVar17 >> 0x20),*puVar14),2);
  *(int *)(*(int *)(param_1 + iVar4) + iVar7) = (int)uVar16;
  uVar15 = *puVar12;
  *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar8) = uVar15;
  *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar8) = uVar15;
  iVar6 = vinilActiveControllerL;
  *(undefined4 *)(*(int *)(param_1 + vinilActiveControllerL) + iVar7) =
       *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar7);
  *(undefined4 *)(*(int *)(param_1 + iVar6) + iVar8) =
       *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar8);
  iVar5 = vinilActiveControllerR;
  *(undefined4 *)(iVar7 + *(int *)(param_1 + vinilActiveControllerR)) =
       *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar7);
  *(undefined4 *)(*(int *)(param_1 + iVar5) + iVar8) =
       *(undefined4 *)(*(int *)(param_1 + iVar4) + iVar8);
  return;
}



// ===== -[RotatedCircle containsSameObjectWithCircle:] @ 0x8d821 =====

/* Function Stack Size: 0xc bytes */

char RotatedCircle::containsSameObjectWithCircle_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  int iVar1;
  char cVar2;
  ID self;
  ID IVar3;
  ID IVar4;
  uint uVar5;
  int iVar6;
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
  
  iVar1 = containedObjects;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  if (((*(float *)(*(int *)PTR_x_00320964 + param_1) != *(float *)(param_3 + *(int *)PTR_x_00320964)
       ) || (*(float *)(*(int *)PTR_y_00320968 + param_1) !=
             *(float *)(param_3 + *(int *)PTR_y_00320968))) ||
     (*(float *)(param_1 + size) != *(float *)(size + param_3))) {
    iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_74 = 0;
    local_84 = 0;
    self = *(ID *)(param_1 + containedObjects);
    iStack_70 = iStack_80;
    piStack_6c = local_7c;
    uStack_68 = uStack_78;
    IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                          0x10);
    op_00 = PTR_s_getObjectIndex__00382abc;
    if (IVar3 != 0) {
      iVar6 = *local_7c;
      do {
        uVar5 = 0;
        do {
          if (*local_7c != iVar6) {
            _objc_enumerationMutation(self);
          }
          IVar4 = _objc_msgSend(*(ID *)(param_3 + iVar1),op_00,
                                *(undefined4 *)(iStack_80 + uVar5 * 4));
          if (IVar4 != 0xffffffff) {
            cVar2 = '\x01';
            goto LAB_0008d94c;
          }
          uVar5 = uVar5 + 1;
        } while (uVar5 < IVar3);
        IVar3 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
        cVar2 = '\0';
      } while (IVar3 != 0);
      goto LAB_0008d94c;
    }
  }
  cVar2 = '\0';
LAB_0008d94c:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return cVar2;
}



// ===== -[RotatedCircle copyWithZone:] @ 0x8d971 =====

/* Function Stack Size: 0xc bytes */

ID RotatedCircle::copyWithZone_(ID param_1,SEL param_2,_NSZone *param_3)

{
  double dVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  int iVar6;
  ID IVar7;
  undefined4 *puVar8;
  float *pfVar9;
  float *pfVar10;
  float *pfVar11;
  float *pfVar12;
  int iVar13;
  float fVar14;
  float fVar15;
  double dVar16;
  double dVar17;
  undefined4 local_40;
  float local_3c;
  float local_38;
  float local_34;
  
  IVar5 = _objc_msgSend((ID)PTR_RotatedCircle_00388048,PTR_s_allocWithZone__003836b8);
  IVar5 = init(IVar5,PTR_s_init_00382150);
  puVar2 = PTR_rotation_003209c0;
  iVar13 = *(int *)PTR_y_00320968;
  pfVar10 = (float *)(IVar5 + *(int *)PTR_x_00320964);
  *pfVar10 = *(float *)(param_1 + *(int *)PTR_x_00320964);
  iVar6 = *(int *)puVar2;
  puVar8 = (undefined4 *)(IVar5 + iVar13);
  *puVar8 = *(undefined4 *)(param_1 + iVar13);
  fVar14 = *(float *)(param_1 + iVar6);
  pfVar12 = (float *)(IVar5 + iVar6);
  *pfVar12 = fVar14;
  iVar6 = containedObjects;
  *(undefined4 *)(IVar5 + circlesArray) = *(undefined4 *)(param_1 + circlesArray);
  _objc_msgSend(*(ID *)(IVar5 + iVar6),PTR_s_release_00382168,fVar14);
  IVar7 = _objc_msgSend(*(ID *)(param_1 + iVar6),PTR_s_retain_00382158);
  *(ID *)(IVar5 + iVar6) = IVar7;
  *(undefined4 *)(IVar5 + operating) = 0xffffffff;
  iVar6 = size;
  puVar3 = PTR_DAT_00320944;
  puVar2 = PTR_DAT_00320914;
  fVar14 = *pfVar10;
  pfVar11 = (float *)(IVar5 + handle1);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    fVar15 = *(float *)(param_1 + size);
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      fVar15 = fVar15 + fVar15;
    }
  }
  else {
    fVar15 = *(float *)(param_1 + size) * 4.0;
  }
  pfVar11[1] = *(float *)(IVar5 + iVar13);
  iVar4 = handle2;
  *pfVar11 = fVar14 - fVar15;
  fVar14 = *pfVar10;
  if ((*puVar3 & *puVar2) == 0) {
    fVar15 = *(float *)(iVar6 + param_1);
    if (*puVar2 != 0 || *puVar3 != 0) {
      fVar15 = fVar15 + fVar15;
    }
  }
  else {
    fVar15 = *(float *)(param_1 + iVar6) * 4.0;
  }
  pfVar9 = (float *)(IVar5 + iVar4);
  pfVar9[1] = *(float *)(IVar5 + iVar13);
  *pfVar9 = fVar14 + fVar15;
  dVar17 = DAT_0008dc68;
  dVar1 = DAT_0008dc60;
  dVar16 = ((double)*pfVar12 * DAT_0008dc60) / DAT_0008dc68;
  FUN_0007b5ec(&local_38,*pfVar11,pfVar11[1],SUB84(dVar16,0),(int)((ulonglong)dVar16 >> 0x20),
               *pfVar10,*puVar8);
  *pfVar11 = local_38;
  pfVar11[1] = local_34;
  dVar17 = ((double)*pfVar12 * dVar1) / dVar17;
  fVar14 = (float)FUN_0007b5ec(&local_40,*(undefined4 *)(IVar5 + iVar4),pfVar9[1],SUB84(dVar17,0),
                               (int)((ulonglong)dVar17 >> 0x20),*pfVar10,*puVar8);
  *(undefined4 *)(IVar5 + iVar4) = local_40;
  pfVar9[1] = local_3c;
  setSize_(IVar5,PTR_s_setSize__00382628,fVar14);
  IVar7 = _objc_msgSend(param_1,PTR_s_hasOneHandle_00382ce0);
  setHasOneHandle_(IVar5,PTR_s_setHasOneHandle__00382a34,(char)IVar7);
  iVar6 = *(int *)PTR_visible_003209d4;
  *(undefined1 *)(*(int *)(IVar5 + vinilControllerL) + iVar6) = 0;
  *(undefined1 *)(*(int *)(IVar5 + vinilControllerR) + iVar6) = 0;
  return IVar5;
}



// ===== -[RotatedCircle dealloc] @ 0x8dc71 =====

/* Function Stack Size: 0x8 bytes */

void RotatedCircle::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  ID local_18;
  undefined *local_14;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + vinilCenter),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + vinilHighlightL),op);
  _objc_msgSend(*(ID *)(param_1 + vinilHighlightR),op);
  _objc_msgSend(*(ID *)(param_1 + vinilBL),op);
  _objc_msgSend(*(ID *)(param_1 + vinilBR),op);
  _objc_msgSend(*(ID *)(param_1 + vinilTL),op);
  _objc_msgSend(*(ID *)(param_1 + vinilTR),op);
  _objc_msgSend(*(ID *)(param_1 + containedObjects),op);
  local_14 = PTR_RotatedCircle_00388a18;
  local_18 = param_1;
  BaseElement::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[RotatedCircle size] @ 0x8dd4d =====

/* Function Stack Size: 0x8 bytes */

float RotatedCircle::size(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



