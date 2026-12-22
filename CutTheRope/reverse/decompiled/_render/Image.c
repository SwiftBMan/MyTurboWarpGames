// Cut the Rope 2.6 (iOS) -[ Image ] decompiled by Ghidra

// ===== -[Image initWithTexture:] @ 0x72405 =====

/* Function Stack Size: 0xc bytes */

ID Image::initWithTexture_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  int iVar2;
  ID self;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_Image_0038896c;
  local_1c = param_1;
  self = BaseElement::init((ID)&local_1c,PTR_s_init_00382150);
  if (self != 0) {
    if (param_3 == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Image.m"
                   ,0x98,"-[Image initWithTexture:]");
    }
    iVar2 = texture;
    *(ID *)(self + texture) = param_3;
    _objc_msgSend(param_3,PTR_s_retain_00382158);
    puVar1 = PTR_quadsCount_00320e84;
    *(undefined1 *)(self + restoreCutTransparency) = 0;
    if (*(int *)(*(int *)(self + iVar2) + *(int *)puVar1) < 1) {
      _objc_msgSend(self,PTR_s_setDrawFullImage_003833e4);
    }
    else {
      _objc_msgSend(self,PTR_s_setDrawQuad__0038269c,0);
    }
  }
  return self;
}



// ===== -[Image setDrawFullImage] @ 0x724d1 =====

/* Function Stack Size: 0x8 bytes */

void Image::setDrawFullImage(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  undefined8 uVar3;
  
  iVar1 = texture;
  op = PTR_s_realWidth_003833e8;
  *(undefined4 *)(param_1 + quadToDraw) = 0xffffffff;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),op);
  uVar3 = FixedToFP(CONCAT44(IVar2,IVar2),0,1,0,0x20);
  *(int *)(*(int *)PTR_width_00320960 + param_1) = (int)uVar3;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_realHeight_003833ec,(int)uVar3);
  uVar3 = FixedToFP(CONCAT44(IVar2,IVar2),0,1,0,0x20);
  *(int *)(*(int *)PTR_height_0032094c + param_1) = (int)uVar3;
  return;
}



// ===== -[Image setDrawQuad:] @ 0x7255d =====

/* Function Stack Size: 0xc bytes */

void Image::setDrawQuad_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  
  if (((int)param_3 < 0) ||
     (*(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quadsCount_00320e84) <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Image.m"
                 ,0xcc,"-[Image setDrawQuad:]");
  }
  *(int *)(param_1 + quadToDraw) = param_3;
  iVar2 = texture;
  puVar1 = PTR_quadRects_00320cb0;
  if (*(char *)(param_1 + restoreCutTransparency) == '\0') {
    *(undefined4 *)(param_1 + *(int *)PTR_width_00320960) =
         *(undefined4 *)
          (*(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quadRects_00320cb0) + param_3 * 0x10 +
          8);
    *(undefined4 *)(param_1 + *(int *)PTR_height_0032094c) =
         *(undefined4 *)
          (*(int *)(*(int *)(param_1 + iVar2) + *(int *)puVar1) + param_3 * 0x10 + 0xc);
    return;
  }
  return;
}



// ===== -[Image getDrawQuad] @ 0x72639 =====

/* Function Stack Size: 0x8 bytes */

int Image::getDrawQuad(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + quadToDraw);
}



// ===== -[Image doRestoreCutTransparency] @ 0x72649 =====

/* Function Stack Size: 0x8 bytes */

void Image::doRestoreCutTransparency(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = texture;
  puVar2 = PTR_preCutSize_00320d70;
  puVar1 = PTR_width_00320960;
  if (*(float *)(*(int *)PTR_preCutSize_00320d70 + *(int *)(param_1 + texture)) == 2.1474836e+09) {
    return;
  }
  *(undefined1 *)(param_1 + restoreCutTransparency) = 1;
  iVar4 = *(int *)PTR_height_0032094c;
  *(undefined4 *)(*(int *)puVar1 + param_1) =
       *(undefined4 *)(*(int *)puVar2 + *(int *)(param_1 + iVar3));
  *(undefined4 *)(param_1 + iVar4) = *(undefined4 *)(*(int *)(param_1 + iVar3) + *(int *)puVar2 + 4)
  ;
  return;
}



// ===== -[Image draw] @ 0x726dd =====

/* Function Stack Size: 0x8 bytes */

void Image::draw(ID param_1,SEL param_2)

{
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  if (*(int *)(param_1 + quadToDraw) == 0xffffffff) {
    thunk_FUN_0000c998(*(undefined4 *)(param_1 + texture),
                       *(undefined4 *)(param_1 + *(int *)PTR_drawX_00320ab8),
                       *(undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc));
  }
  else {
    drawQuad_(param_1,PTR_s_drawQuad__003833f0,*(int *)(param_1 + quadToDraw));
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[Image drawQuad:] @ 0x72765 =====

/* Function Stack Size: 0xc bytes */

void Image::drawQuad_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 extraout_s1;
  undefined8 uVar5;
  undefined4 extraout_s3;
  undefined8 uVar6;
  uint extraout_s5;
  longlong lVar7;
  undefined8 uVar8;
  uint extraout_s7;
  longlong lVar9;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  
  iVar4 = *(int *)PTR____stack_chk_guard_003208fc;
  local_20 = iVar4;
  if (-1 < (int)param_3) {
    if ((int)param_3 < *(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quadsCount_00320e84))
    goto LAB_000727e2;
  }
  FUN_0006462c(&cf_Assert,
               "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Image.m"
               ,0x115,"-[Image drawQuad:]");
LAB_000727e2:
  IVar1 = _objc_msgSend(*(ID *)(param_1 + texture),PTR_s_getName_00382384);
  _glBindTexture(0xde1,IVar1);
  lVar9 = (ulonglong)extraout_s7 << 0x20;
  lVar7 = (ulonglong)extraout_s5 << 0x20;
  uVar5 = CONCAT44(extraout_s1,*(undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc));
  uVar6 = CONCAT44(extraout_s3,*(undefined4 *)(*(int *)PTR_drawX_00320ab8 + param_1));
  if (*(char *)(param_1 + restoreCutTransparency) != '\0') {
    puVar3 = (undefined4 *)
             (*(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quadOffsets_00320cac) + param_3 * 8
             );
    lVar7 = CONCAT44(extraout_s5,*puVar3);
    lVar9 = CONCAT44(extraout_s7,puVar3[1]);
    uVar6 = FloatVectorAdd(uVar6,lVar7,2);
    uVar5 = FloatVectorAdd(uVar5,lVar9,2);
  }
  iVar2 = *(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quadRects_00320cb0) + param_3 * 0x10;
  uVar8 = FloatVectorAdd(uVar6,CONCAT44((int)((ulonglong)lVar7 >> 0x20),*(undefined4 *)(iVar2 + 8)),
                         2);
  local_40 = (undefined4)uVar6;
  uVar6 = FloatVectorAdd(uVar5,CONCAT44((int)((ulonglong)lVar9 >> 0x20),*(undefined4 *)(iVar2 + 0xc)
                                       ),2);
  local_3c = (undefined4)uVar5;
  local_38 = (undefined4)uVar8;
  local_2c = (undefined4)uVar6;
  local_34 = local_3c;
  local_30 = local_40;
  local_28 = local_38;
  local_24 = local_2c;
  _glVertexPointer(local_3c,2,0x1406,0,&local_40);
  _glTexCoordPointer(2,0x1406,0,
                     *(int *)(*(int *)(param_1 + texture) + *(int *)PTR_quads_00320e80) +
                     param_3 * 0x20);
  _glDrawArrays(5,0,4);
  if (iVar4 != local_20) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Image handleAction:] @ 0x72905 =====

/* Function Stack Size: 0x14 bytes */

bool Image::handleAction_(ID param_1,SEL param_2,ActionData param_3)

{
  ActionData AVar1;
  bool bVar2;
  ID IVar3;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_Image_0038896c;
  AVar1.field1_0x4 = param_3.field1_0x4;
  AVar1.field0_0x0 = param_3.field0_0x0;
  AVar1.field2_0x8 = param_3.field2_0x8;
  local_1c = param_1;
  bVar2 = BaseElement::handleAction_((ID)&local_1c,PTR_s_handleAction__003833f4,AVar1);
  if (bVar2 == 0) {
    IVar3 = _objc_msgSend(param_3.field0_0x0,PTR_s_isEqualToString__00382170,DAT_00391754);
    if ((IVar3 & 0xff) == 0) {
      return 0;
    }
    setDrawQuad_(param_1,PTR_s_setDrawQuad__0038269c,param_3.field1_0x4);
  }
  return 1;
}



// ===== -[Image dealloc] @ 0x72ab5 =====

/* Function Stack Size: 0x8 bytes */

void Image::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + texture),PTR_s_release_00382168);
  local_10 = PTR_Image_0038896c;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Image texture] @ 0x72b01 =====

/* Function Stack Size: 0x8 bytes */

ID Image::texture(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + texture);
}



