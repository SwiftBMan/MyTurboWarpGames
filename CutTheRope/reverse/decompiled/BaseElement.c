// Cut the Rope 2.6 (iOS) -[ BaseElement ] decompiled by Ghidra

// ===== -[BaseElement init] @ 0xba4ad =====

/* Function Stack Size: 0x8 bytes */

ID BaseElement::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  int iVar4;
  ID IVar5;
  undefined8 *puVar6;
  ID IVar7;
  undefined8 uVar8;
  ID local_28;
  undefined *local_24;
  
  puVar3 = PTR_s_init_00382150;
  local_24 = PTR_BaseElement_00388af0;
  local_28 = param_1;
  IVar5 = NSObject::init((ID)&local_28,PTR_s_init_00382150);
  iVar4 = childs;
  if (IVar5 != 0) {
    if (*(int *)(IVar5 + childs) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                   ,0x78,"-[BaseElement init]");
    }
    *(undefined1 *)(IVar5 + visible) = 1;
    *(undefined1 *)(IVar5 + touchable) = 1;
    *(undefined1 *)(IVar5 + updateable) = 1;
    *(undefined4 *)(IVar5 + name) = 0;
    *(undefined4 *)(IVar5 + x) = 0;
    *(undefined4 *)(IVar5 + y) = 0;
    *(undefined4 *)(IVar5 + drawX) = 0;
    *(undefined4 *)(IVar5 + drawY) = 0;
    *(undefined4 *)(IVar5 + width) = 0;
    *(undefined4 *)(IVar5 + height) = 0;
    *(undefined4 *)(IVar5 + rotation) = 0;
    *(undefined4 *)(IVar5 + rotationCenterX) = 0;
    *(undefined4 *)(IVar5 + rotationCenterY) = 0;
    *(undefined1 *)(IVar5 + scaleInRotationCenter) = 1;
    *(undefined4 *)(IVar5 + scaleX) = 0x3f800000;
    puVar1 = PTR_DAT_0032098c;
    *(undefined4 *)(IVar5 + scaleY) = 0x3f800000;
    uVar8 = *(undefined8 *)(puVar1 + 8);
    puVar6 = (undefined8 *)(color + IVar5);
    *puVar6 = *(undefined8 *)puVar1;
    puVar6[1] = uVar8;
    *(undefined4 *)(IVar5 + translateX) = 0;
    *(undefined4 *)(IVar5 + translateY) = 0;
    puVar2 = PTR_DAT_003209a8;
    puVar1 = PTR_DAT_00320980;
    *(undefined1 *)(IVar5 + parentAnchor) = 0xff;
    *(undefined4 *)(IVar5 + parent) = 0;
    op = PTR_s_alloc_0038215c;
    *(byte *)(IVar5 + anchor) = (byte)*(undefined4 *)puVar2 | (byte)*(undefined4 *)puVar1;
    IVar7 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    IVar7 = DynamicArray::init(IVar7,puVar3);
    *(ID *)(IVar5 + iVar4) = IVar7;
    IVar7 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    IVar7 = DynamicArray::init(IVar7,puVar3);
    *(ID *)(IVar5 + timelines) = IVar7;
    *(undefined4 *)(IVar5 + currentTimeline) = 0;
    *(undefined4 *)(IVar5 + currentTimelineIndex) = 0xffffffff;
    *(undefined1 *)(IVar5 + passTransformationsToChilds) = 1;
    *(undefined1 *)(IVar5 + passColorToChilds) = 1;
    *(undefined1 *)(IVar5 + passTouchEventsToAllChilds) = 0;
    *(undefined4 *)(IVar5 + blendingMode) = 0xffffffff;
    *(undefined1 *)(IVar5 + removalScheduled) = 0;
  }
  return IVar5;
}



// ===== -[BaseElement preDraw] @ 0xba751 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::preDraw(ID param_1,SEL param_2)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  float fVar16;
  undefined4 extraout_s1;
  longlong lVar17;
  uint extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s3;
  longlong lVar18;
  uint extraout_s3_00;
  undefined4 extraout_s3_01;
  float fVar19;
  uint uVar20;
  uint uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  
  iVar13 = *(int *)PTR____stack_chk_guard_003208fc;
  FUN_000b9f54();
  iVar5 = translateX;
  iVar4 = scaleX;
  iVar8 = rotation;
  if (*(float *)(param_1 + scaleX) == 1.0) {
    bVar3 = false;
    if (*(float *)(scaleY + param_1) != 1.0) {
      bVar3 = true;
    }
  }
  else {
    bVar3 = true;
  }
  fVar19 = *(float *)(param_1 + rotation);
  if (*(float *)(translateX + param_1) == 0.0) {
    bVar2 = false;
    if (*(float *)(translateY + param_1) != 0.0) {
      bVar2 = true;
    }
  }
  else {
    bVar2 = true;
  }
  pfVar6 = (float *)(skewX + param_1);
  if (*pfVar6 == 0.0) {
    fVar16 = *(float *)(skewY + param_1);
    bVar1 = fVar16 != 0.0;
    iVar12 = iVar13;
    if (((bVar3 || fVar19 != 0.0) || bVar2) || fVar16 != 0.0) {
      _glPushMatrix();
      uVar9 = extraout_s1_03;
      uVar11 = extraout_s3_01;
      if ((bVar3 || fVar19 != 0.0) || fVar16 != 0.0) goto LAB_000ba85e;
      goto LAB_000baa90;
    }
  }
  else {
    _glPushMatrix();
    bVar1 = true;
    uVar9 = extraout_s1;
    uVar11 = extraout_s3;
LAB_000ba85e:
    puVar15 = (undefined4 *)(param_1 + width);
    puVar14 = (undefined4 *)(param_1 + height);
    puVar7 = (undefined4 *)(param_1 + drawY);
    uVar23 = FloatVectorMult(CONCAT44(uVar9,*puVar14),0x3f0000003f000000,2,0x20);
    puVar10 = (undefined4 *)(param_1 + drawX);
    uVar22 = FloatVectorMult(CONCAT44(uVar11,*puVar15),0x3f0000003f000000,2,0x20);
    uVar24 = FloatVectorAdd(CONCAT44(uVar11,*puVar7),uVar23,2);
    lVar18 = CONCAT44(uVar11,*(undefined4 *)(param_1 + rotationCenterX));
    uVar23 = FloatVectorAdd(CONCAT44(uVar9,*puVar10),uVar22,2);
    lVar17 = CONCAT44(uVar9,*(undefined4 *)(rotationCenterY + param_1));
    uVar22 = FloatVectorAdd(uVar24,lVar17,2);
    uVar20 = (uint)uVar22;
    uVar22 = FloatVectorAdd(uVar23,lVar18,2);
    uVar21 = (uint)uVar22;
    if (fVar19 != 0.0) {
      _glTranslatef(uVar21,uVar20,0);
      _glRotatef(*(undefined4 *)(param_1 + iVar8),0,0,0x3f800000);
      _glTranslatef(uVar21 ^ 0x80000000,uVar20 ^ 0x80000000,0);
      lVar18 = (ulonglong)extraout_s3_00 << 0x20;
      lVar17 = (ulonglong)extraout_s1_00 << 0x20;
    }
    if ((bool)(bVar3 | bVar1)) {
      if (*(char *)(param_1 + scaleInRotationCenter) == '\0') {
        uVar9 = (undefined4)((ulonglong)lVar17 >> 0x20);
        uVar11 = (undefined4)((ulonglong)lVar18 >> 0x20);
        uVar23 = FloatVectorMult(CONCAT44(uVar9,*puVar15),0x3f0000003f000000,2,0x20);
        uVar22 = FloatVectorMult(CONCAT44(uVar11,*puVar14),0x3f0000003f000000,2,0x20);
        uVar22 = FloatVectorAdd(CONCAT44(uVar9,*puVar7),uVar22,2);
        uVar20 = (uint)uVar22;
        uVar22 = FloatVectorAdd(CONCAT44(uVar11,*puVar10),uVar23,2);
        uVar21 = (uint)uVar22;
      }
      _glTranslatef(uVar21,uVar20,0);
      uVar9 = extraout_s1_01;
      if (bVar3) {
        _glScalef(*(undefined4 *)(param_1 + iVar4),*(undefined4 *)(param_1 + scaleY),0x3f800000);
        uVar9 = extraout_s1_02;
      }
      if (bVar1) {
        uVar22 = FloatVectorNeg(CONCAT44(uVar9,*(undefined4 *)(skewY + param_1)),2,2);
        FloatVectorNeg(CONCAT44((int)((ulonglong)uVar22 >> 0x20),*pfVar6),2,2);
        _glMultMatrixf();
      }
      _glTranslatef(uVar21 ^ 0x80000000,uVar20 ^ 0x80000000,0);
    }
LAB_000baa90:
    iVar12 = *(int *)PTR____stack_chk_guard_003208fc;
    if (bVar2) {
      _glTranslatef(*(undefined4 *)(param_1 + iVar5),*(undefined4 *)(param_1 + translateY),0);
    }
  }
  puVar7 = (undefined4 *)(param_1 + color);
  if ((((*(float *)(param_1 + color) != *(float *)PTR_DAT_0032098c) ||
       ((float)puVar7[1] != *(float *)(PTR_DAT_0032098c + 4))) ||
      ((float)puVar7[2] != *(float *)(PTR_DAT_0032098c + 8))) ||
     ((float)puVar7[3] != *(float *)(PTR_DAT_0032098c + 0xc))) {
    _glColor4f(*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  }
  iVar8 = *(int *)(param_1 + blendingMode);
  if (iVar8 == 2) {
    uVar9 = 0x302;
    uVar11 = 1;
  }
  else {
    if (iVar8 == 1) {
      uVar9 = 1;
    }
    else {
      if (iVar8 != 0) goto LAB_000bab66;
      uVar9 = 0x302;
    }
    uVar11 = 0x303;
  }
  _glBlendFunc(uVar9,uVar11);
LAB_000bab66:
  if (iVar12 != iVar13) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[BaseElement draw] @ 0xbab89 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::draw(ID param_1,SEL param_2)

{
  preDraw(param_1,PTR_s_preDraw_00382c6c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[BaseElement postDraw] @ 0xbabb9 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::postDraw(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  ID IVar6;
  ID self;
  int iVar7;
  
  if (*(char *)(param_1 + drawBound) != '\0') {
    drawBounds(param_1,PTR_s_drawBounds_00383de0);
  }
  iVar4 = passTransformationsToChilds;
  if (*(char *)(param_1 + passTransformationsToChilds) == '\0') {
    FUN_000ba34c(param_1);
  }
  iVar5 = passColorToChilds;
  if (*(char *)(param_1 + passColorToChilds) == '\0') {
    FUN_000ba424(param_1);
  }
  iVar2 = childs;
  IVar6 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar3 = visible;
  op = PTR_s_draw_003821dc;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar6) {
    iVar7 = 0;
    do {
      if (*(int *)(param_1 + iVar2) == 0) break;
      self = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + iVar7 * 4);
      if ((self != 0) && (*(char *)(self + iVar3) != '\0')) {
        _objc_msgSend(self,op);
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < (int)IVar6);
  }
  if (*(char *)(param_1 + iVar4) != '\0') {
    FUN_000ba34c(param_1);
  }
  if (*(char *)(param_1 + iVar5) == '\0') {
    return;
  }
  FUN_000ba424(param_1);
  return;
}



// ===== -[BaseElement drawBounds] @ 0xbacbd =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::drawBounds(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  char local_3c [4];
  char local_38 [4];
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int local_24;
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  _glGetBooleanv(0xde1,local_38);
  _glGetBooleanv(0xbe2,local_3c);
  _glGetFloatv(0xb00,&local_34);
  _glDisable(0xde1);
  _glDisable(0xbe2);
  iVar4 = height;
  iVar3 = drawY;
  iVar2 = width;
  iVar1 = drawX;
  uVar8 = *(undefined4 *)(PTR_DAT_00320ce4 + 8);
  uVar6 = *(undefined4 *)PTR_DAT_00320ce4;
  uVar5 = *(undefined4 *)(PTR_DAT_00320ce4 + 4);
  uVar7 = *(undefined4 *)(PTR_DAT_00320ce4 + 0xc);
  FUN_0009f0a4(*(undefined4 *)(param_1 + drawX),*(undefined4 *)(param_1 + drawY),
               *(undefined4 *)(param_1 + width),*(undefined4 *)(param_1 + height),uVar6,uVar5,uVar8,
               uVar7);
  FUN_0009fb20(*(float *)(param_1 + iVar1) + *(float *)(param_1 + iVar2) * 0.5,
               *(float *)(iVar3 + param_1) + *(float *)(iVar4 + param_1) * 0.5,0x40400000,uVar6,
               uVar5,uVar8,uVar7);
  if (local_38[0] != '\0') {
    _glEnable(0xde1);
  }
  if (local_3c[0] != '\0') {
    _glEnable(0xbe2);
  }
  _glColor4f(local_34,uStack_30,uStack_2c,uStack_28);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[BaseElement update:] @ 0xbae25 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::update_(ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ID IVar7;
  ID self;
  SEL op;
  ID in_r2;
  ID IVar8;
  int iVar9;
  
  iVar4 = childs;
  IVar7 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar6 = removalScheduled;
  iVar5 = updateable;
  puVar3 = PTR_s_update__0038240c;
  puVar2 = PTR_s_removeChild__00382294;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar7) {
    iVar9 = 0;
    do {
      if (*(int *)(param_1 + iVar4) == 0) break;
      IVar8 = *(ID *)(*(int *)(*(int *)(param_1 + iVar4) + *(int *)puVar1) + iVar9 * 4);
      if (IVar8 != 0) {
        if (*(char *)(IVar8 + iVar6) == '\0') {
          if (*(char *)(IVar8 + iVar5) == '\0') goto LAB_000baecc;
          self = IVar8;
          op = puVar3;
          IVar8 = in_r2;
        }
        else {
          self = param_1;
          op = puVar2;
        }
        _objc_msgSend(self,op,IVar8);
      }
LAB_000baecc:
      iVar9 = iVar9 + 1;
    } while (iVar9 < (int)IVar7);
  }
  if (*(int *)(param_1 + currentTimeline) == 0) {
    return;
  }
  FUN_00086af8(*(int *)(param_1 + currentTimeline),in_r2);
  return;
}



// ===== -[BaseElement getChildWithName:] @ 0xbaf01 =====

/* Function Stack Size: 0xc bytes */

ID BaseElement::getChildWithName_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *op;
  undefined *op_00;
  int iVar2;
  int iVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  int iVar7;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x152,"-[BaseElement getChildWithName:]");
  }
  iVar2 = childs;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar3 = name;
  op_00 = PTR_s_getChildWithName__00382258;
  op = PTR_s_isEqualToString__00382170;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar4) {
    iVar7 = 0;
    do {
      if (*(int *)(param_1 + iVar2) == 0) {
        return 0;
      }
      IVar6 = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + iVar7 * 4);
      if ((IVar6 != 0) &&
         (IVar5 = _objc_msgSend(*(ID *)(IVar6 + iVar3),op,param_3), (IVar5 & 0xff) != 0)) {
        return IVar6;
      }
      IVar6 = _objc_msgSend(IVar6,op_00,param_3);
      if (IVar6 != 0) {
        return IVar6;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < (int)IVar4);
  }
  return 0;
}



// ===== -[BaseElement setSizeToChildsBounds] @ 0xbafe5 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::setSizeToChildsBounds(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ID IVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  float fVar12;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  float fVar15;
  undefined4 extraout_s5;
  undefined8 unaff_d8;
  undefined8 unaff_d9;
  undefined8 uVar16;
  undefined8 uVar17;
  
  FUN_000b9f54();
  iVar6 = childs;
  iVar5 = height;
  iVar4 = drawY;
  iVar3 = width;
  iVar2 = drawX;
  puVar10 = (undefined4 *)(param_1 + width);
  puVar8 = (undefined4 *)(param_1 + height);
  uVar14 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),*(undefined4 *)(drawY + param_1));
  uVar13 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),*(undefined4 *)(param_1 + drawX));
  uVar16 = FloatVectorAdd(uVar14,CONCAT44(extraout_s1,*puVar8),2);
  uVar17 = FloatVectorAdd(uVar13,CONCAT44(extraout_s3,*puVar10),2);
  IVar7 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar7) {
    iVar11 = 0;
    do {
      if (*(int *)(param_1 + iVar6) == 0) break;
      iVar9 = *(int *)(*(int *)(*(int *)(param_1 + iVar6) + *(int *)puVar1) + iVar11 * 4);
      FUN_000b9f54(iVar9);
      iVar11 = iVar11 + 1;
      fVar12 = *(float *)(iVar4 + iVar9);
      fVar15 = *(float *)(iVar2 + iVar9);
      uVar16 = FloatVectorAdd(CONCAT44(extraout_s5,fVar15),
                              CONCAT44(extraout_s3_00,*(undefined4 *)(iVar3 + iVar9)),2);
      if ((float)uVar17 < (float)uVar16) {
        uVar17 = CONCAT44((int)((ulonglong)uVar17 >> 0x20),(float)uVar16);
      }
      if (fVar12 < (float)uVar14) {
        uVar14 = CONCAT44((int)((ulonglong)uVar14 >> 0x20),fVar12);
      }
      if (fVar15 < (float)uVar13) {
        uVar13 = CONCAT44((int)((ulonglong)uVar13 >> 0x20),fVar15);
      }
      uVar16 = CONCAT44((int)((ulonglong)uVar16 >> 0x20),*(undefined4 *)(iVar5 + iVar9));
      FloatVectorAdd(CONCAT44(extraout_s5,fVar15),uVar16,2);
      uVar16 = FloatVectorAdd(CONCAT44(extraout_s1_00,fVar12),uVar16,2);
    } while (iVar11 < (int)IVar7);
  }
  uVar13 = FloatVectorSub(uVar17,uVar13,2,0x20);
  *puVar10 = (int)uVar13;
  uVar14 = FloatVectorSub(uVar16,uVar14,2,0x20);
  *puVar8 = (int)uVar14;
  return;
}



// ===== -[BaseElement handleAction:] @ 0xbb151 =====

/* Function Stack Size: 0x14 bytes */

bool BaseElement::handleAction_(ID param_1,SEL param_2,ActionData param_3)

{
  undefined *op;
  ID IVar1;
  int *piVar2;
  undefined **ppuVar3;
  
  op = PTR_s_isEqualToString__00382170;
  IVar1 = _objc_msgSend(param_3.field0_0x0,PTR_s_isEqualToString__00382170,DAT_00391bb8);
  if ((IVar1 & 0xff) == 0) {
    IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bc0);
    if ((IVar1 & 0xff) == 0) {
      IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bbc);
      if ((IVar1 & 0xff) == 0) {
        IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bc4);
        if ((IVar1 & 0xff) != 0) {
          playTimeline_(param_1,PTR_s_playTimeline__00382318,param_3.field2_0x8);
          return 1;
        }
        IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bc8);
        if ((IVar1 & 0xff) == 0) {
          IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bcc);
          if ((IVar1 & 0xff) == 0) {
            IVar1 = _objc_msgSend(param_3.field0_0x0,op,DAT_00391bd0);
            if ((IVar1 & 0xff) == 0) {
              return 0;
            }
            IVar1 = getCurrentTimeline(param_1,PTR_s_getCurrentTimeline_003829e4);
            _objc_msgSend(IVar1,PTR_s_jumpToTrack_KeyFrame__00382b7c);
            return 1;
          }
          ppuVar3 = &PTR_s_stopCurrentTimeline_00382ae0;
        }
        else {
          ppuVar3 = &PTR_s_pauseCurrentTimeline_00383de4;
        }
        stopCurrentTimeline(param_1,*ppuVar3);
        return 1;
      }
      piVar2 = &touchable;
    }
    else {
      piVar2 = &updateable;
    }
  }
  else {
    piVar2 = &visible;
  }
  *(bool *)(param_1 + *piVar2) = param_3.field2_0x8 != 0;
  return 1;
}



// ===== -[BaseElement addChild:] @ 0xbb491 =====

/* Function Stack Size: 0xc bytes */

int BaseElement::addChild_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x1cb,"-[BaseElement addChild:]");
  }
  IVar1 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_getFirstEmptyIndex_003836e8);
  addChild_withID_(param_1,PTR_s_addChild_withID__00382568,param_3,IVar1);
  return IVar1;
}



// ===== -[BaseElement addChild:withID:] @ 0xbb4fd =====

/* Function Stack Size: 0x10 bytes */

void BaseElement::addChild_withID_(ID param_1,SEL param_2,ID param_3,int param_4)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = childs;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  if (((int)param_4 < (int)IVar2) &&
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_objectAtIndex__00382410,param_4),
     IVar2 != 0)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x1d3,"-[BaseElement addChild:withID:]");
  }
  _objc_msgSend(param_3,PTR_s_setParent__00383de8,param_1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar1),PTR_s_setObject_At__00382414,param_3,param_4);
  return;
}



// ===== -[BaseElement removeChildWithID:] @ 0xbb59d =====

/* Function Stack Size: 0xc bytes */

void BaseElement::removeChildWithID_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  ID self;
  ID IVar2;
  
  iVar1 = childs;
  self = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_objectAtIndex__00382410);
  if (self == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x1db,"-[BaseElement removeChildWithID:]");
  }
  IVar2 = _objc_msgSend(self,PTR_s_parent_00382d2c);
  if (IVar2 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x1dc,"-[BaseElement removeChildWithID:]");
  }
  _objc_msgSend(self,PTR_s_setParent__00383de8,0);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar1),PTR_s_setObject_At__00382414,0,param_3);
  return;
}



// ===== -[BaseElement removeAllChilds] @ 0xbb65d =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::removeAllChilds(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  int iVar2;
  ID IVar3;
  int iVar4;
  ID self;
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
  
  iVar2 = childs;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + childs);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  iVar1 = parent;
  if (IVar3 != 0) {
    iVar6 = *local_7c;
    do {
      uVar5 = 0;
      do {
        if (*local_7c != iVar6) {
          _objc_enumerationMutation(self);
        }
        iVar4 = *(int *)(iStack_80 + uVar5 * 4);
        if ((iVar4 != 0) && (*(ID *)(iVar4 + iVar1) == param_1)) {
          *(undefined4 *)(iVar4 + iVar1) = 0;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < IVar3);
      IVar3 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar3 != 0);
  }
  _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_release_00382168);
  IVar3 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
  IVar3 = DynamicArray::init(IVar3,PTR_s_init_00382150);
  *(ID *)(param_1 + iVar2) = IVar3;
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[BaseElement removeChild:] @ 0xbb775 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::removeChild_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  IVar1 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_getObjectIndex__00382abc);
  if (IVar1 == 0xffffffff) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x1ee,"-[BaseElement removeChild:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_removeChildWithID__00382b54,IVar1);
  return;
}



// ===== -[BaseElement removeChildWithName:] @ 0xbb7e1 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::removeChildWithName_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,500,"-[BaseElement removeChildWithName:]");
  }
  IVar1 = getChildWithName_(param_1,PTR_s_getChildWithName__00382258,param_3);
  if (IVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_removeChild__00382294);
  return;
}



// ===== -[BaseElement getChild:] @ 0xbb845 =====

/* Function Stack Size: 0xc bytes */

ID BaseElement::getChild_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + childs),PTR_s_objectAtIndex__00382410);
  return IVar1;
}



// ===== -[BaseElement childsCount] @ 0xbb865 =====

/* Function Stack Size: 0x8 bytes */

int BaseElement::childsCount(ID param_1,SEL param_2)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + childs),PTR_s_count_00382254);
  return iVar1;
}



// ===== -[BaseElement getChilds] @ 0xbb885 =====

/* Function Stack Size: 0x8 bytes */

ID BaseElement::getChilds(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + childs);
}



// ===== -[BaseElement addTimeline:] @ 0xbb895 =====

/* Function Stack Size: 0xc bytes */

int BaseElement::addTimeline_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x20d,"-[BaseElement addTimeline:]");
  }
  IVar1 = _objc_msgSend(*(ID *)(param_1 + timelines),PTR_s_getFirstEmptyIndex_003836e8);
  addTimeline_withID_(param_1,PTR_s_addTimeline_withID__0038292c,param_3,IVar1);
  return IVar1;
}



// ===== -[BaseElement addTimeline:withID:] @ 0xbb901 =====

/* Function Stack Size: 0x10 bytes */

void BaseElement::addTimeline_withID_(ID param_1,SEL param_2,ID param_3,int param_4)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = timelines;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + timelines),PTR_s_count_00382254);
  if (((int)param_4 < (int)IVar2) &&
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_objectAtIndex__00382410,param_4),
     IVar2 != 0)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x215,"-[BaseElement addTimeline:withID:]");
  }
  *(ID *)(param_3 + *(int *)PTR_element_00320974) = param_1;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + iVar1),PTR_s_setObject_At__00382414,param_3,param_4);
  return;
}



// ===== -[BaseElement removeTimeline:] @ 0xbb99d =====

/* Function Stack Size: 0xc bytes */

void BaseElement::removeTimeline_(ID param_1,SEL param_2,int param_3)

{
  if (*(int *)(param_1 + currentTimelineIndex) == param_3) {
    stopCurrentTimeline(param_1,PTR_s_stopCurrentTimeline_00382ae0);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + timelines),PTR_s_setObject_At__00382414,0,param_3);
  return;
}



// ===== -[BaseElement playTimeline:] @ 0xbb9f1 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::playTimeline_(ID param_1,SEL param_2,int param_3)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  
  if (((int)param_3 < 0) ||
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + timelines),PTR_s_count_00382254),
     (int)IVar2 <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x223,"-[BaseElement playTimeline:]");
  }
  iVar1 = currentTimeline;
  IVar2 = *(ID *)(param_1 + currentTimeline);
  if ((IVar2 != 0) && (*(int *)(IVar2 + *(int *)PTR_state_00320cbc) != 0)) {
    _objc_msgSend(IVar2,PTR_s_stopTimeline_003829e8);
  }
  op = PTR_s_objectAtIndex__00382410;
  *(int *)(param_1 + currentTimelineIndex) = param_3;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + timelines),op,param_3);
  *(ID *)(param_1 + iVar1) = IVar2;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar2,PTR_s_playTimeline_00383284);
  return;
}



// ===== -[BaseElement tryToPlayTimeline:] @ 0xbbabd =====

/* Function Stack Size: 0xc bytes */

void BaseElement::tryToPlayTimeline_(ID param_1,SEL param_2,int param_3)

{
  if ((*(int *)(param_1 + currentTimeline) == 0) ||
     (*(int *)(*(int *)(param_1 + currentTimeline) + *(int *)PTR_state_00320cbc) == 0)) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playTimeline__00382318);
    return;
  }
  return;
}



// ===== -[BaseElement tryToPauseCurrentTimeline] @ 0xbbaf5 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::tryToPauseCurrentTimeline(ID param_1,SEL param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + currentTimeline);
  if (iVar1 == 0) {
    return;
  }
  if (*(int *)(iVar1 + *(int *)PTR_state_00320cbc) == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(iVar1,PTR_s_pauseTimeline_00383dec);
    return;
  }
  return;
}



// ===== -[BaseElement pauseCurrentTimeline] @ 0xbbb31 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::pauseCurrentTimeline(ID param_1,SEL param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + currentTimeline);
  if (iVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x243,"-[BaseElement pauseCurrentTimeline]");
    iVar1 = *(int *)(param_1 + currentTimeline);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(iVar1,PTR_s_pauseTimeline_00383dec);
  return;
}



// ===== -[BaseElement tryToUnpauseCurrentTimeline] @ 0xbbb85 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::tryToUnpauseCurrentTimeline(ID param_1,SEL param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + currentTimeline);
  if (iVar1 == 0) {
    return;
  }
  if (*(int *)(iVar1 + *(int *)PTR_state_00320cbc) == 2) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))(iVar1,PTR_s_playTimeline_00383284);
    return;
  }
  return;
}



// ===== -[BaseElement stopCurrentTimeline] @ 0xbbbc1 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::stopCurrentTimeline(ID param_1,SEL param_2)

{
  int iVar1;
  ID self;
  
  iVar1 = currentTimeline;
  self = *(ID *)(param_1 + currentTimeline);
  if (self == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x253,"-[BaseElement stopCurrentTimeline]");
    self = *(ID *)(param_1 + currentTimeline);
  }
  _objc_msgSend(self,PTR_s_stopTimeline_003829e8);
  *(undefined4 *)(param_1 + iVar1) = 0;
  *(undefined4 *)(param_1 + currentTimelineIndex) = 0xffffffff;
  return;
}



// ===== -[BaseElement getCurrentTimeline] @ 0xbbc29 =====

/* Function Stack Size: 0x8 bytes */

ID BaseElement::getCurrentTimeline(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + currentTimeline);
}



// ===== -[BaseElement getCurrentTimelineIndex] @ 0xbbc39 =====

/* Function Stack Size: 0x8 bytes */

int BaseElement::getCurrentTimelineIndex(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + currentTimelineIndex);
}



// ===== -[BaseElement getTimeline:] @ 0xbbc49 =====

/* Function Stack Size: 0xc bytes */

ID BaseElement::getTimeline_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
  if (((int)param_3 < 0) ||
     (IVar1 = _objc_msgSend(*(ID *)(param_1 + timelines),PTR_s_count_00382254),
     (int)IVar1 <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/BaseElement.m"
                 ,0x265,"-[BaseElement getTimeline:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + timelines),PTR_s_objectAtIndex__00382410,param_3);
  return IVar1;
}



// ===== -[BaseElement hasTimeline:] @ 0xbbcc5 =====

/* Function Stack Size: 0xc bytes */

char BaseElement::hasTimeline_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = timelines;
  if (((int)param_3 < 0) ||
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + timelines),PTR_s_count_00382254),
     (int)IVar2 <= (int)param_3)) {
    return '\0';
  }
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_objectAtIndex__00382410,param_3);
  return IVar2 != 0;
}



// ===== -[BaseElement onTouchDownX:Y:] @ 0xbbd15 =====

/* Function Stack Size: 0x10 bytes */

bool BaseElement::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  uint uVar7;
  undefined4 in_r2;
  undefined4 in_r3;
  bool bVar8;
  
  iVar2 = childs;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar4 = passTouchEventsToAllChilds;
  iVar3 = touchable;
  op = PTR_s_onTouchDownX_Y__00382440;
  puVar1 = PTR_map_00320e9c;
  bVar8 = 0;
  do {
    if ((int)IVar5 < 1) {
      return bVar8;
    }
    while( true ) {
      IVar5 = IVar5 - 1;
      if (*(int *)(param_1 + iVar2) == 0) {
        return bVar8;
      }
      uVar7 = *(uint *)puVar1;
      IVar6 = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + uVar7) + IVar5 * 4);
      if (IVar6 != 0) {
        uVar7 = (uint)*(byte *)(IVar6 + iVar3);
      }
      if ((IVar6 != 0 && uVar7 != 0) &&
         (IVar6 = _objc_msgSend(IVar6,op,in_r2,in_r3), bVar8 == 0 && (~IVar6 & 1) == 0)) break;
      if ((int)IVar5 < 1) {
        return bVar8;
      }
    }
    bVar8 = 1;
    if (*(char *)(param_1 + iVar4) == '\0') {
      return 1;
    }
  } while( true );
}



// ===== -[BaseElement onTouchUpX:Y:] @ 0xbbdd5 =====

/* Function Stack Size: 0x10 bytes */

bool BaseElement::onTouchUpX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  uint uVar7;
  undefined4 in_r2;
  undefined4 in_r3;
  bool bVar8;
  
  iVar2 = childs;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar4 = passTouchEventsToAllChilds;
  iVar3 = touchable;
  op = PTR_s_onTouchUpX_Y__00382444;
  puVar1 = PTR_map_00320e9c;
  bVar8 = 0;
  do {
    if ((int)IVar5 < 1) {
      return bVar8;
    }
    while( true ) {
      IVar5 = IVar5 - 1;
      if (*(int *)(param_1 + iVar2) == 0) {
        return bVar8;
      }
      uVar7 = *(uint *)puVar1;
      IVar6 = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + uVar7) + IVar5 * 4);
      if (IVar6 != 0) {
        uVar7 = (uint)*(byte *)(IVar6 + iVar3);
      }
      if ((IVar6 != 0 && uVar7 != 0) &&
         (IVar6 = _objc_msgSend(IVar6,op,in_r2,in_r3), bVar8 == 0 && (~IVar6 & 1) == 0)) break;
      if ((int)IVar5 < 1) {
        return bVar8;
      }
    }
    bVar8 = 1;
    if (*(char *)(param_1 + iVar4) == '\0') {
      return 1;
    }
  } while( true );
}



// ===== -[BaseElement onTouchMoveX:Y:] @ 0xbbe95 =====

/* Function Stack Size: 0x10 bytes */

bool BaseElement::onTouchMoveX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  int iVar4;
  ID IVar5;
  ID IVar6;
  uint uVar7;
  undefined4 in_r2;
  undefined4 in_r3;
  bool bVar8;
  
  iVar2 = childs;
  IVar5 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar4 = passTouchEventsToAllChilds;
  iVar3 = touchable;
  op = PTR_s_onTouchMoveX_Y__00382448;
  puVar1 = PTR_map_00320e9c;
  bVar8 = 0;
  do {
    if ((int)IVar5 < 1) {
      return bVar8;
    }
    while( true ) {
      IVar5 = IVar5 - 1;
      if (*(int *)(param_1 + iVar2) == 0) {
        return bVar8;
      }
      uVar7 = *(uint *)puVar1;
      IVar6 = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + uVar7) + IVar5 * 4);
      if (IVar6 != 0) {
        uVar7 = (uint)*(byte *)(IVar6 + iVar3);
      }
      if ((IVar6 != 0 && uVar7 != 0) &&
         (IVar6 = _objc_msgSend(IVar6,op,in_r2,in_r3), bVar8 == 0 && (~IVar6 & 1) == 0)) break;
      if ((int)IVar5 < 1) {
        return bVar8;
      }
    }
    bVar8 = 1;
    if (*(char *)(param_1 + iVar4) == '\0') {
      return 1;
    }
  } while( true );
}



// ===== -[BaseElement setEnabled:] @ 0xbbf55 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::setEnabled_(ID param_1,SEL param_2,bool param_3)

{
  undefined1 uVar1;
  
  uVar1 = (undefined1)param_3;
  *(undefined1 *)(param_1 + visible) = uVar1;
  *(undefined1 *)(param_1 + touchable) = uVar1;
  *(undefined1 *)(param_1 + updateable) = uVar1;
  return;
}



// ===== -[BaseElement isEnabled] @ 0xbbf81 =====

/* Function Stack Size: 0x8 bytes */

bool BaseElement::isEnabled(ID param_1,SEL param_2)

{
  if ((*(char *)(param_1 + visible) == '\0') || (*(char *)(param_1 + touchable) == '\0')) {
    return 0;
  }
  return (uint)(*(char *)(param_1 + updateable) != '\0');
}



// ===== -[BaseElement setName:] @ 0xbbfbd =====

/* Function Stack Size: 0xc bytes */

void BaseElement::setName_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = name;
  _objc_msgSend(*(ID *)(param_1 + name),PTR_s_release_00382168);
  IVar2 = NSString::stringWithString_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithString__00383204,
                     param_3);
  IVar2 = NSString::retain(IVar2,PTR_s_retain_00382158);
  *(ID *)(param_1 + iVar1) = IVar2;
  return;
}



// ===== -[BaseElement name] @ 0xbc015 =====

/* Function Stack Size: 0x8 bytes */

ID BaseElement::name(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + name);
}



// ===== -[BaseElement position] @ 0xbc025 =====

/* Function Stack Size: 0x8 bytes */

Vector BaseElement::position(ID param_1,SEL param_2)

{
  undefined8 in_d0;
  Vector VVar1;
  undefined4 uVar2;
  
  VVar1.field1_0x4 = (float)((ulonglong)in_d0 >> 0x20);
  VVar1.field0_0x0 = *(float *)(param_2 + x);
  uVar2 = *(undefined4 *)(param_2 + y);
  *(float *)param_1 = VVar1.field0_0x0;
  *(undefined4 *)(param_1 + 4) = uVar2;
  return VVar1;
}



// ===== -[BaseElement setPosition:] @ 0xbc059 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall BaseElement::setPosition_(BaseElement *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined4 in_r3;
  
  *(SEL *)(this + x) = param_2;
  *(undefined4 *)(this + y) = in_r3;
  return;
}



// ===== -[BaseElement setSize:] @ 0xbc079 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall BaseElement::setSize_(BaseElement *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined4 in_r3;
  
  *(SEL *)(this + width) = param_2;
  *(undefined4 *)(this + height) = in_r3;
  return;
}



// ===== -[BaseElement size] @ 0xbc099 =====

/* Function Stack Size: 0x8 bytes */

Vector BaseElement::size(ID param_1,SEL param_2)

{
  undefined8 in_d0;
  Vector VVar1;
  undefined4 uVar2;
  
  VVar1.field1_0x4 = (float)((ulonglong)in_d0 >> 0x20);
  VVar1.field0_0x0 = *(float *)(param_2 + width);
  uVar2 = *(undefined4 *)(param_2 + height);
  *(float *)param_1 = VVar1.field0_0x0;
  *(undefined4 *)(param_1 + 4) = uVar2;
  return VVar1;
}



// ===== -[BaseElement setScale:] @ 0xbc0cd =====

/* Function Stack Size: 0xc bytes */

void BaseElement::setScale_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + scaleX) = in_r2;
  *(undefined4 *)(param_1 + scaleY) = in_r2;
  return;
}



// ===== -[BaseElement scaleToWidth:] @ 0xbc0ed =====

/* Function Stack Size: 0xc bytes */

void BaseElement::scaleToWidth_(ID param_1,SEL param_2,float param_3)

{
  float in_r2;
  float fVar1;
  undefined4 in_s3;
  undefined8 in_d2;
  undefined8 uVar2;
  
  uVar2 = FloatVectorMult(CONCAT44(in_s3,*(float *)(param_1 + width)),
                          CONCAT44((int)((ulonglong)in_d2 >> 0x20),*(undefined4 *)(scaleX + param_1)
                                  ),2,0x20);
  if ((float)uVar2 <= in_r2) {
    fVar1 = 1.0;
  }
  else {
    fVar1 = in_r2 / *(float *)(param_1 + width);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setScale__003824c8,fVar1);
  return;
}



// ===== -[BaseElement scaleToHeight:] @ 0xbc151 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::scaleToHeight_(ID param_1,SEL param_2,float param_3)

{
  float in_r2;
  float fVar1;
  undefined4 in_s3;
  undefined8 in_d2;
  undefined8 uVar2;
  
  uVar2 = FloatVectorMult(CONCAT44(in_s3,*(float *)(param_1 + height)),
                          CONCAT44((int)((ulonglong)in_d2 >> 0x20),*(undefined4 *)(scaleY + param_1)
                                  ),2,0x20);
  if ((float)uVar2 <= in_r2) {
    fVar1 = 1.0;
  }
  else {
    fVar1 = in_r2 / *(float *)(param_1 + height);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setScale__003824c8,fVar1);
  return;
}



// ===== -[BaseElement scaleToFitSize:apply:] @ 0xbc1b5 =====

/* Function Stack Size: 0x14 bytes */

void __thiscall
BaseElement::scaleToFitSize_apply_
          (BaseElement *this,ID param_1,SEL param_2,Vector param_3,char param_4)

{
  BaseElement *pBVar1;
  BaseElement *pBVar2;
  BaseElement *pBVar3;
  BaseElement *pBVar4;
  float fVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 in_s5;
  undefined4 in_s7;
  char in_stack_00000000;
  
  pBVar4 = this + width;
  fVar5 = *(float *)pBVar4;
  if (fVar5 != 0.0) {
    pBVar3 = this + height;
    if (*(float *)pBVar3 == 0.0) {
      return;
    }
    pBVar1 = this + scaleX;
    *(float *)pBVar1 = (float)param_2 / fVar5;
    pBVar2 = this + scaleY;
    *(float *)pBVar2 = (float)(int)param_4 / *(float *)pBVar3;
    if (in_stack_00000000 != '\0') {
      uVar6 = FloatVectorMult(CONCAT44(in_s7,*(undefined4 *)pBVar3),
                              CONCAT44(param_3.field1_0x4,*(undefined4 *)pBVar2),2,0x20);
      uVar7 = FloatVectorMult(CONCAT44(in_s5,*(undefined4 *)pBVar4),
                              CONCAT44((int)param_4,*(undefined4 *)pBVar1),2,0x20);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))
                (this,PTR_s_setSize__00382628,(int)uVar7,(int)uVar6);
      return;
    }
  }
  return;
}



// ===== -[BaseElement setAnchors:] @ 0xbc265 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::setAnchors_(ID param_1,SEL param_2,int param_3)

{
  *(char *)(param_1 + parentAnchor) = (char)param_3;
  *(char *)(param_1 + anchor) = (char)param_3;
  return;
}



// ===== -[BaseElement show] @ 0xbc285 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::show(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  ID IVar4;
  ID self;
  int iVar5;
  
  iVar2 = childs;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar3 = visible;
  op = PTR_s_show_003822fc;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar4) {
    iVar5 = 0;
    do {
      if (*(int *)(param_1 + iVar2) == 0) {
        return;
      }
      self = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + iVar5 * 4);
      if ((self != 0) && (*(char *)(self + iVar3) != '\0')) {
        _objc_msgSend(self,op);
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (int)IVar4);
  }
  return;
}



// ===== -[BaseElement hide] @ 0xbc311 =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::hide(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  int iVar3;
  ID IVar4;
  ID self;
  int iVar5;
  
  iVar2 = childs;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + childs),PTR_s_count_00382254);
  iVar3 = visible;
  op = PTR_s_hide_0038241c;
  puVar1 = PTR_map_00320e9c;
  if (0 < (int)IVar4) {
    iVar5 = 0;
    do {
      if (*(int *)(param_1 + iVar2) == 0) {
        return;
      }
      self = *(ID *)(*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + iVar5 * 4);
      if ((self != 0) && (*(char *)(self + iVar3) != '\0')) {
        _objc_msgSend(self,op);
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (int)IVar4);
  }
  return;
}



// ===== -[BaseElement dealloc] @ 0xbc39d =====

/* Function Stack Size: 0x8 bytes */

void BaseElement::dealloc(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  ID self;
  uint uVar6;
  int iVar7;
  ID local_8c;
  undefined *local_88;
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
  
  iVar3 = childs;
  puVar1 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + childs);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar4 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  iVar2 = parent;
  if (IVar4 != 0) {
    iVar7 = *local_7c;
    do {
      uVar6 = 0;
      do {
        if (*local_7c != iVar7) {
          _objc_enumerationMutation(self);
        }
        iVar5 = *(int *)(iStack_80 + uVar6 * 4);
        if ((iVar5 != 0) && (*(ID *)(iVar5 + iVar2) == param_1)) {
          *(undefined4 *)(iVar5 + iVar2) = 0;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar4);
      IVar4 = _objc_msgSend(self,puVar1,&local_84,auStack_64,0x10);
    } while (IVar4 != 0);
  }
  puVar1 = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iVar3),PTR_s_release_00382168);
  *(undefined4 *)(param_1 + iVar3) = 0;
  _objc_msgSend(*(ID *)(param_1 + timelines),puVar1);
  _objc_msgSend(*(ID *)(param_1 + name),puVar1);
  local_88 = PTR_BaseElement_00388af0;
  local_8c = param_1;
  NSObject::dealloc((ID)&local_8c,PTR_s_dealloc_00382188);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[BaseElement parent] @ 0xbc4d9 =====

/* Function Stack Size: 0x8 bytes */

ID BaseElement::parent(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + parent);
}



// ===== -[BaseElement setParent:] @ 0xbc4e9 =====

/* Function Stack Size: 0xc bytes */

void BaseElement::setParent_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + parent) = param_3;
  return;
}



