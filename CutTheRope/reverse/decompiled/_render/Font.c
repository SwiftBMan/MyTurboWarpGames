// Cut the Rope 2.6 (iOS) -[ Font ] decompiled by Ghidra

// ===== -[Font initWithVariableSizeChars:charMapFile:Kerning:] @ 0x9a549 =====

/* Function Stack Size: 0x14 bytes */

ID Font::initWithVariableSizeChars_charMapFile_Kerning_
             (ID param_1,SEL param_2,ID param_3,ID param_4,ID param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  ID IVar6;
  ID IVar7;
  void *pvVar8;
  ID IVar9;
  undefined4 uVar10;
  objc_super local_28;
  
  local_28.super_class = (class_t *)PTR_Font_00388a64;
  local_28.receiver = param_1;
  IVar6 = _objc_msgSendSuper2(&local_28,PTR_s_init_00382150);
  iVar3 = quadsCount;
  puVar1 = PTR_quadRects_00320cb0;
  if (IVar6 != 0) {
    *(undefined4 *)(IVar6 + quadsCount) = *(undefined4 *)(param_4 + *(int *)PTR_quadsCount_00320e84)
    ;
    puVar2 = PTR_s_length_003822e0;
    uVar10 = *(undefined4 *)(*(int *)(param_4 + *(int *)puVar1) + 0xc);
    *(undefined4 *)(IVar6 + height) = uVar10;
    IVar9 = *(ID *)(IVar6 + iVar3);
    IVar7 = _objc_msgSend(param_3,puVar2,uVar10);
    if (IVar9 != IVar7) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/font/Font.m"
                   ,0x1f,"-[Font initWithVariableSizeChars:charMapFile:Kerning:]");
    }
    IVar7 = _objc_msgSend((ID)PTR_Image_00387f1c,PTR_s_alloc_0038215c);
    IVar7 = Image::initWithTexture_(IVar7,PTR_s_initWithTexture__003833dc,param_4);
    *(ID *)(IVar6 + charmap) = IVar7;
    IVar7 = _objc_msgSend(param_3,PTR_s_copy_00382154);
    iVar4 = chars;
    *(ID *)(IVar6 + chars) = IVar7;
    pvVar8 = _malloc(*(int *)(IVar6 + iVar3) * 2 + 2);
    iVar5 = sortedChars;
    puVar1 = PTR_s_getCharacters__00382864;
    *(void **)(IVar6 + sortedChars) = pvVar8;
    _objc_msgSend(*(ID *)(IVar6 + iVar4),puVar1);
    _qsort(*(void **)(IVar6 + iVar5),*(size_t *)(IVar6 + iVar3),2,(int *)&LAB_0009a540_1);
    IVar7 = _objc_msgSend(param_5,PTR_s_count_00382254);
    IVar9 = 0;
    if (IVar7 != 0) {
      IVar9 = _objc_msgSend(param_5,PTR_s_retain_00382158);
    }
    puVar2 = PTR_charOffset_00320ed4;
    *(ID *)(IVar6 + *(int *)PTR_kerning_00320fa0) = IVar9;
    puVar1 = PTR_lineOffset_00320ea8;
    *(undefined4 *)(IVar6 + *(int *)puVar2) = 0;
    *(undefined4 *)(IVar6 + *(int *)puVar1) = 0;
  }
  return IVar6;
}



// ===== -[Font dealloc] @ 0x9a71d =====

/* Function Stack Size: 0x8 bytes */

void Font::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  objc_super local_18;
  
  _free(*(void **)(param_1 + sortedChars));
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + charmap),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + chars),op);
  _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_kerning_00320fa0),op);
  local_18.super_class = (class_t *)PTR_Font_00388a64;
  local_18.receiver = param_1;
  _objc_msgSendSuper2(&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Font getCharQuad:] @ 0x9a7a9 =====

/* Function Stack Size: 0xc bytes */

int Font::getCharQuad_(ID param_1,SEL param_2,unsigned_short param_3)

{
  undefined *self;
  int iVar1;
  ID IVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  unsigned_short auStack_28 [2];
  int iStack_24;
  
  iVar1 = chars;
  iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
  auStack_28[0] = param_3;
  iStack_24 = iVar5;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + chars),PTR_s_length_003822e0);
  iVar4 = (int)auStack_28 - (IVar2 * 2 + 5 & 0xfffffffc);
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_getCharacters__00382864,iVar4);
  self = PTR__OBJC_CLASS___NSString_00387f00;
  if (0 < *(int *)(param_1 + quadsCount)) {
    iVar3 = 0;
    do {
      if (*(unsigned_short *)(iVar4 + iVar3 * 2) == param_3) goto LAB_0009a89e;
      iVar3 = iVar3 + 1;
    } while ((int)iVar3 < *(int *)(param_1 + quadsCount));
  }
  IVar2 = NSString::stringWithCharacters_length_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,
                     PTR_s_stringWithCharacters_length__00383574,auStack_28,1);
  IVar2 = NSString::stringWithFormat_
                    ((ID)self,PTR_s_stringWithFormat__003822e8,&cf_Char__notfoundinfont,IVar2);
  if (IVar2 == 0) {
    FUN_0006462c(0,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/font/Font.m"
                 ,0x49,"-[Font getCharQuad:]");
  }
  iVar3 = 0xffffffff;
LAB_0009a89e:
  if (iVar5 != iStack_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return iVar3;
}



// ===== -[Font draw] @ 0x9a8b9 =====

/* Function Stack Size: 0x8 bytes */

void Font::draw(ID param_1,SEL param_2)

{
  return;
}



// ===== -[Font drawQuadWOBind:AtX:Y:] @ 0x9a8bd =====

/* Function Stack Size: 0x14 bytes */

void Font::drawQuadWOBind_AtX_Y_(ID param_1,SEL param_2,int param_3,float param_4,float param_5)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  float extraout_s1;
  undefined8 uVar3;
  undefined8 in_d1;
  undefined4 uVar5;
  undefined4 extraout_s3;
  undefined8 uVar4;
  undefined8 unaff_d8;
  undefined4 in_stack_00000000;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  
  uVar5 = (undefined4)((ulonglong)in_d1 >> 0x20);
  iVar2 = *(int *)PTR____stack_chk_guard_003208fc;
  local_34 = iVar2;
  if (-1 < (int)param_3) {
    iVar1 = *(int *)PTR_texture_00320d18;
    if ((int)param_3 <
        *(int *)(*(int *)(*(int *)(param_1 + charmap) + iVar1) + *(int *)PTR_quadsCount_00320e84))
    goto LAB_0009a962;
  }
  FUN_0006462c(param_4,&cf_Assert,
               "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/font/Font.m"
               ,0x54,"-[Font drawQuadWOBind:AtX:Y:]");
  iVar1 = *(int *)PTR_texture_00320d18;
  param_5 = extraout_s1;
  uVar5 = extraout_s3;
LAB_0009a962:
  iVar1 = *(int *)(*(int *)(*(int *)(param_1 + charmap) + iVar1) + *(int *)PTR_quadRects_00320cb0) +
          param_3 * 0x10;
  uVar3 = FloatVectorAdd(CONCAT44(param_5,*(undefined4 *)(iVar1 + 8)),CONCAT44(in_r3,in_r3),2);
  uVar4 = FloatVectorAdd(CONCAT44(uVar5,*(undefined4 *)(iVar1 + 0xc)),
                         CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),in_stack_00000000),2);
  local_4c = (undefined4)uVar3;
  local_40 = (undefined4)uVar4;
  local_3c = local_4c;
  local_38 = local_40;
  _glVertexPointer(local_4c,2,0x1406,0,local_54);
  _glTexCoordPointer(2,0x1406,0,
                     *(int *)(*(int *)(*(int *)(param_1 + charmap) + *(int *)PTR_texture_00320d18) +
                             *(int *)PTR_quads_00320e80) + param_3 * 0x20);
  _glDrawArrays(5,0,4);
  if (iVar2 != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Font stringWidth:] @ 0x9aa1d =====

/* Function Stack Size: 0xc bytes */

float Font::stringWidth_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  undefined *puVar2;
  ID IVar3;
  undefined4 extraout_r0;
  ID IVar4;
  unsigned_short *puVar5;
  int iVar6;
  undefined4 extraout_s1;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  ID IStack_44;
  undefined4 *puStack_40;
  SEL pcStack_3c;
  int iStack_38;
  
  iStack_38 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar3 = _objc_msgSend(param_3,PTR_s_length_003822e0);
  iVar1 = -(IVar3 * 2 + 5 & 0xfffffffc);
  puVar5 = (unsigned_short *)((int)&puStack_40 + iVar1);
  _objc_msgSend(param_3,PTR_s_getCharacters__00382864,puVar5);
  puVar2 = PTR_s_getCharOffset_c_len__00382868;
  _objc_msgSend(param_1,PTR_s_methodForSelector__0038286c,PTR_s_getCharOffset_c_len__00382868);
  if ((int)IVar3 < 1) {
    uVar7 = 0;
    uVar8 = 0;
  }
  else {
    uVar7 = 0;
    iVar6 = 0;
    pcStack_3c = PTR_s_getCharWidth__00382870;
    puStack_40 = (undefined4 *)(*(int *)PTR_spaceWidth_00320eac + param_1);
    do {
      *(ID *)((int)&IStack_44 + iVar1) = IVar3;
      FontGeneric::getCharOffset_c_len_
                (param_1,puVar2,puVar5,iVar6,*(int *)((int)&IStack_44 + iVar1));
      uVar8 = CONCAT44(extraout_r0,extraout_r0);
      if (puVar5[iVar6] == 0x20) {
        uVar9 = CONCAT44(extraout_s1,*puStack_40);
      }
      else {
        IVar4 = _objc_msgSend(param_1,pcStack_3c);
        uVar9 = FPToFixed(CONCAT44(IVar4,IVar4),0,0,3,0x20);
        uVar9 = FixedToFP(uVar9,0,0,0,0x20);
      }
      uVar9 = FloatVectorAdd(uVar8,uVar9,2);
      iVar6 = iVar6 + 1;
      uVar7 = FloatVectorAdd(uVar7,uVar9,2);
    } while (IVar3 != iVar6);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != iStack_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  uVar7 = FloatVectorSub(uVar7,uVar8,2,0x20);
  return (float)uVar7;
}



// ===== -[Font fontHeight] @ 0x9ab55 =====

/* Function Stack Size: 0x8 bytes */

float Font::fontHeight(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Font canDraw:] @ 0x9ab65 =====

/* Function Stack Size: 0xc bytes */

char Font::canDraw_(ID param_1,SEL param_2,unsigned_short param_3)

{
  char cVar1;
  void *pvVar2;
  unsigned_short local_c [2];
  
  if (param_3 == 0x20) {
    cVar1 = '\x01';
  }
  else {
    local_c[0] = param_3;
    pvVar2 = _bsearch(local_c,*(void **)(param_1 + sortedChars),*(size_t *)(param_1 + quadsCount),2,
                      (int *)&LAB_0009a540_1);
    cVar1 = '\0';
    if (pvVar2 != (void *)0x0) {
      cVar1 = '\x01';
    }
  }
  return cVar1;
}



// ===== -[Font getCharWidth:] @ 0x9abb1 =====

/* Function Stack Size: 0xc bytes */

float Font::getCharWidth_(ID param_1,SEL param_2,unsigned_short param_3)

{
  int iVar1;
  float fVar2;
  
  fVar2 = 0.0;
  if (param_3 != 10 && param_3 != 0x2a) {
    if (param_3 == 0x20) {
      fVar2 = *(float *)(*(int *)PTR_spaceWidth_00320eac + param_1);
    }
    else {
      iVar1 = getCharQuad_(param_1,PTR_s_getCharQuad__00383494,param_3);
      fVar2 = *(float *)(*(int *)(*(int *)(*(int *)(param_1 + charmap) +
                                          *(int *)PTR_texture_00320d18) +
                                 *(int *)PTR_quadRects_00320cb0) + iVar1 * 0x10 + 8);
    }
  }
  return fVar2;
}



// ===== -[Font totalCharmaps] @ 0x9ac2d =====

/* Function Stack Size: 0x8 bytes */

int Font::totalCharmaps(ID param_1,SEL param_2)

{
  return 1;
}



// ===== -[Font getCharmap:] @ 0x9ac31 =====

/* Function Stack Size: 0xc bytes */

ID Font::getCharmap_(ID param_1,SEL param_2,int param_3)

{
  return *(ID *)(param_1 + charmap);
}



