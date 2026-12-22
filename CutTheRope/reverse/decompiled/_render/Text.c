// Cut the Rope 2.6 (iOS) -[ Text ] decompiled by Ghidra

// ===== -[Text initWithFont:] @ 0x78c89 =====

/* Function Stack Size: 0xc bytes */

ID Text::initWithFont_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  int iVar4;
  ID IVar5;
  ID IVar6;
  ID local_28;
  undefined *local_24;
  
  puVar3 = PTR_s_init_00382150;
  local_24 = PTR_Text_00388998;
  local_28 = param_1;
  IVar5 = BaseElement::init((ID)&local_28,PTR_s_init_00382150);
  if (IVar5 != 0) {
    IVar6 = _objc_msgSend(param_3,PTR_s_retain_00382158);
    iVar4 = font;
    *(ID *)(IVar5 + font) = IVar6;
    op = PTR_s_alloc_0038215c;
    IVar6 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar6 = DynamicArray::init(IVar6,puVar3);
    puVar2 = PTR_width_00320960;
    *(ID *)(IVar5 + formattedStrings) = IVar6;
    puVar1 = PTR_height_0032094c;
    *(undefined4 *)(IVar5 + *(int *)puVar2) = 0xbf800000;
    *(undefined4 *)(IVar5 + *(int *)puVar1) = 0xbf800000;
    *(undefined4 *)(IVar5 + align) = *(undefined4 *)PTR_DAT_003209a8;
    *(undefined4 *)(IVar5 + defScale) = 0x3f800000;
    IVar6 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    IVar6 = DynamicArray::init(IVar6,puVar3);
    *(ID *)(IVar5 + multiDrawers) = IVar6;
    *(undefined1 *)(IVar5 + wrapLongWords) = 0;
    *(undefined4 *)(IVar5 + maxHeight) = 0xbf800000;
    *(undefined4 *)(IVar5 + drawOffsetY) = 0;
    _objc_msgSend(*(ID *)(IVar5 + iVar4),PTR_s_notifyTextCreated__00383478,IVar5);
  }
  return IVar5;
}



// ===== -[Text setString:] @ 0x78de1 =====

/* Function Stack Size: 0xc bytes */

void Text::setString_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_setString_andWidth__00382364,param_3,0xbf800000);
  return;
}



// ===== -[Text string] @ 0x78df9 =====

/* Function Stack Size: 0x8 bytes */

ID Text::string(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + string);
}



// ===== -[Text setString:andWidth:] @ 0x78e09 =====

/* Function Stack Size: 0x10 bytes */

void Text::setString_andWidth_(ID param_1,SEL param_2,ID param_3,float param_4)

{
  int iVar1;
  
  _objc_msgSend(param_3,PTR_s_retain_00382158);
  iVar1 = string;
  _objc_msgSend(*(ID *)(param_1 + string),PTR_s_release_00382168);
  *(ID *)(param_1 + iVar1) = param_3;
  _objc_msgSend(*(ID *)(param_1 + font),PTR_s_notifyTextChanged__0038347c,param_1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setWidth__00382634);
  return;
}



// ===== -[Text setWidth:] @ 0x78e85 =====

/* Function Stack Size: 0xc bytes */

void Text::setWidth_(ID param_1,SEL param_2,float param_3)

{
  ID IVar1;
  float in_r2;
  
  if (in_r2 == -1.0) {
    IVar1 = _objc_msgSend(*(ID *)(param_1 + font),PTR_s_stringWidth__00382d5c,
                          *(undefined4 *)(param_1 + string));
    *(ID *)(param_1 + wrapWidth) = IVar1;
  }
  else {
    *(float *)(wrapWidth + param_1) = in_r2;
  }
  if (*(int *)(param_1 + string) == 0) {
    *(undefined4 *)(param_1 + stringLength) = 0;
    return;
  }
  formatText(param_1,PTR_s_formatText_00383480);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_updateDrawerValues_00383484);
  return;
}



// ===== -[Text getRealWidth] @ 0x78f39 =====

/* Function Stack Size: 0x8 bytes */

float Text::getRealWidth(ID param_1,SEL param_2)

{
  int iVar1;
  undefined *op;
  ID IVar2;
  ID self;
  uint uVar3;
  int iVar4;
  float extraout_s0;
  float fVar5;
  float extraout_s0_00;
  float fVar6;
  undefined4 local_8c;
  int iStack_88;
  int *local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  int iStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined1 auStack_6c [64];
  int local_2c;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_88 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_84 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_80 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_2c = *(int *)PTR____stack_chk_guard_003208fc;
  local_7c = 0;
  local_8c = 0;
  self = *(ID *)(param_1 + formattedStrings);
  iStack_78 = iStack_88;
  piStack_74 = local_84;
  uStack_70 = uStack_80;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,auStack_6c,
                        0x10);
  fVar5 = extraout_s0;
  if (IVar2 != 0) {
    fVar6 = 0.0;
    iVar4 = *local_84;
    do {
      uVar3 = 0;
      do {
        if (*local_84 != iVar4) {
          _objc_enumerationMutation(self);
        }
        iVar1 = uVar3 * 4;
        uVar3 = uVar3 + 1;
        fVar5 = *(float *)(*(int *)(iStack_88 + iVar1) + FormattedString::width);
        if (fVar6 < fVar5) {
          fVar6 = fVar5;
        }
      } while (uVar3 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_8c,auStack_6c,0x10);
      fVar5 = extraout_s0_00;
    } while (IVar2 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_2c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return fVar5;
}



// ===== -[Text updateDrawerValues] @ 0x79029 =====

/* Function Stack Size: 0x8 bytes */

void Text::updateDrawerValues(ID param_1,SEL param_2)

{
  short sVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  code *pcVar5;
  SEL pcVar6;
  SEL pcVar7;
  SEL pcVar8;
  ID IVar9;
  void *pvVar10;
  ID IVar11;
  int iVar12;
  undefined4 uVar13;
  ID IVar14;
  SEL pcVar15;
  undefined4 uVar16;
  short *psVar17;
  float *pfVar18;
  int iVar19;
  size_t sVar20;
  int iVar21;
  short *psVar22;
  ulonglong uVar23;
  undefined8 uVar24;
  longlong extraout_d0;
  undefined4 extraout_s1;
  uint extraout_s1_00;
  uint extraout_s1_01;
  uint uVar26;
  longlong lVar25;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  float fVar27;
  undefined8 unaff_d9;
  float fVar28;
  undefined8 uVar29;
  undefined8 uVar30;
  undefined8 uVar31;
  undefined4 uStack_fc;
  SEL pcStack_f8;
  SEL pcStack_f4;
  float *pfStack_f0;
  int iStack_ec;
  int iStack_e8;
  ID IStack_e4;
  ID IStack_e0;
  int *piStack_dc;
  int iStack_d8;
  int iStack_d4;
  SEL pcStack_d0;
  SEL pcStack_cc;
  int iStack_c8;
  ID IStack_c4;
  int *piStack_c0;
  int iStack_bc;
  undefined1 *puStack_b8;
  float *pfStack_b4;
  ID IStack_b0;
  void *pvStack_ac;
  SEL pcStack_a8;
  int iStack_a4;
  int iStack_a0;
  int iStack_9c;
  ID IStack_98;
  ID IStack_94;
  ID IStack_90;
  ID IStack_8c;
  SEL pcStack_88;
  SEL pcStack_84;
  code *pcStack_80;
  undefined *puStack_7c;
  SEL pcStack_78;
  SEL pcStack_74;
  SEL pcStack_70;
  SEL pcStack_6c;
  int iStack_68;
  SEL pcStack_64;
  undefined1 auStack_60 [8];
  int iStack_58;
  
  iStack_58 = *(int *)PTR____stack_chk_guard_003208fc;
  iStack_68 = multiDrawers;
  _objc_msgSend(*(ID *)(param_1 + multiDrawers),PTR_s_removeAllObjects_00382918);
  iStack_9c = font;
  pcVar8 = (SEL)_objc_msgSend(*(ID *)(param_1 + font),PTR_s_totalCharmaps_00383488);
  iVar21 = string;
  pcStack_d0 = PTR_s_length_003822e0;
  pcStack_64 = pcVar8;
  IVar9 = _objc_msgSend(*(ID *)(param_1 + string),PTR_s_length_003822e0);
  iVar12 = -(IVar9 * 2 + 5 & 0xfffffffc);
  psVar22 = (short *)((int)&pcStack_f8 + iVar12);
  pcStack_cc = PTR_s_getCharacters__00382864;
  _objc_msgSend(*(ID *)(param_1 + iVar21),PTR_s_getCharacters__00382864,psVar22);
  sVar20 = (int)pcVar8 << 2;
  pcStack_80 = (code *)sVar20;
  pvVar10 = _malloc(sVar20);
  _bzero(pvVar10,sVar20);
  puVar4 = PTR_s_getCharmapIndex__0038348c;
  psVar17 = psVar22;
  if (0 < (int)IVar9) {
    do {
      sVar1 = *psVar17;
      if ((sVar1 != 10) && (sVar1 != 0x20 && sVar1 != 0x2a)) {
        IVar11 = _objc_msgSend(*(ID *)(param_1 + iStack_9c),puVar4);
        *(int *)((int)pvVar10 + IVar11 * 4) = *(int *)((int)pvVar10 + IVar11 * 4) + 1;
      }
      IVar9 = IVar9 - 1;
      psVar17 = psVar17 + 1;
    } while (IVar9 != 0);
  }
  puVar4 = PTR_s_setObject_At__00382414;
  if (0 < (int)pcStack_64) {
    pcVar8 = (SEL)0x0;
    pcStack_6c = PTR_s_release_00382168;
    pcStack_70 = PTR_s_initWithImage_andCapacity__003833d8;
    pcStack_74 = PTR_s_getCharmap__00383490;
    pcStack_78 = PTR_s_alloc_0038215c;
    do {
      iVar21 = *(int *)((int)pvVar10 + (int)pcVar8 * 4);
      if (iVar21 < 1) {
        _objc_msgSend(*(ID *)(param_1 + iStack_68),puVar4,0,pcVar8);
      }
      else {
        IVar9 = _objc_msgSend((ID)PTR_ImageMultiDrawer_003881a8,pcStack_78);
        IVar11 = _objc_msgSend(*(ID *)(param_1 + iStack_9c),pcStack_74,pcVar8);
        IVar9 = _objc_msgSend(IVar9,pcStack_70,IVar11,iVar21);
        _objc_msgSend(*(ID *)(param_1 + iStack_68),puVar4,IVar9,pcVar8);
        _objc_msgSend(IVar9,pcStack_6c);
      }
      pcVar8 = pcVar8 + 1;
    } while (pcStack_64 != pcVar8);
  }
  _free(pvVar10);
  iVar21 = iStack_9c;
  pcStack_f4 = PTR_s_fontHeight_00382d80;
  IVar9 = _objc_msgSend(*(ID *)(param_1 + iStack_9c),PTR_s_fontHeight_00382d80);
  _objc_msgSend(0x335d78,pcStack_cc,auStack_60);
  puStack_7c = PTR_s_getCharOffset_c_len__00382868;
  IVar11 = *(ID *)(param_1 + iVar21);
  *(undefined4 *)((int)&uStack_fc + iVar12) = 2;
  IVar11 = _objc_msgSend(IVar11,PTR_s_getCharOffset_c_len__00382868,auStack_60,0);
  puVar4 = PTR_s_count_00382254;
  uVar23 = FPToFixed(CONCAT44(IVar9,IVar9),0,0,3,0x20);
  iStack_c8 = formattedStrings;
  pfVar18 = (float *)(param_1 + maxHeight);
  fVar28 = *pfVar18;
  IVar9 = _objc_msgSend(*(ID *)(param_1 + formattedStrings),PTR_s_count_00382254);
  uVar24 = FixedToFP(CONCAT44(IVar9,IVar9),0,0,0,0x20);
  if (fVar28 == -1.0) {
    uVar29 = uVar24;
  }
  else {
    uVar29 = FixedToFP((uVar23 << 0x20) + (uVar23 & 0xffffffff),0,0,0,0x20);
    uVar29 = FloatVectorAdd(uVar29,CONCAT44(0xbf800000,
                                            *(undefined4 *)
                                             (*(int *)PTR_lineOffset_00320ea8 +
                                             *(int *)(param_1 + iVar21))),2);
    fVar28 = *pfVar18 / (float)uVar29;
    uVar29 = CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),fVar28);
    if ((float)uVar24 < fVar28) {
      IVar9 = _objc_msgSend(*(ID *)(param_1 + iStack_c8),puVar4);
      uVar29 = FixedToFP(CONCAT44(IVar9,IVar9),0,0,0,0x20);
    }
  }
  pcStack_f8 = puVar4;
  IStack_e0 = _objc_msgSend(*(ID *)(param_1 + iStack_c8),puVar4);
  pcVar5 = pcStack_80;
  pvStack_ac = _malloc((size_t)pcStack_80);
  _bzero(pvStack_ac,(size_t)pcVar5);
  uVar24 = FPToFixed(uVar29,0,0,3,0x20);
  IVar9 = (ID)uVar24;
  pcStack_80 = (code *)_objc_msgSend(*(ID *)(param_1 + iVar21),PTR_s_methodForSelector__0038286c,
                                     puStack_7c);
  pfStack_f0 = pfVar18;
  if ((int)IVar9 < 1) {
    pcStack_78 = (SEL)0x0;
  }
  else {
    uVar24 = FPToFixed(CONCAT44(IVar11,IVar11),0,0,3,0x20);
    uVar29 = FixedToFP((uVar23 << 0x20) + (uVar23 & 0xffffffff),0,0,0,0x20);
    iStack_bc = (int)uVar24;
    uVar24 = 0;
    pcStack_a8 = PTR_s_mapTextureQuad_AtX_Y_atIndex__00383498;
    pfStack_b4 = (float *)(wrapWidth + param_1);
    IStack_e4 = IVar9 - 1;
    pcStack_84 = PTR_s_getCharmapIndex__0038348c;
    pcStack_64 = PTR_s_getCharWidth__00382870;
    IVar11 = 0;
    pcStack_88 = PTR_s_getCharQuad__00383494;
    iStack_d4 = align;
    pcStack_6c = PTR_s_objectAtIndex__00382410;
    iStack_ec = *(int *)PTR_DAT_00320d9c;
    iStack_e8 = *(int *)PTR_DAT_0032093c;
    iStack_d8 = *(int *)PTR_DAT_003209a8;
    pcStack_78 = (SEL)0x0;
    piStack_c0 = (int *)PTR_spaceWidth_00320eac;
    piStack_dc = (int *)PTR_lineOffset_00320ea8;
    IStack_c4 = IVar9;
    IStack_8c = param_1;
    do {
      IStack_b0 = IVar11;
      IVar11 = _objc_msgSend(*(ID *)(param_1 + iStack_c8),pcStack_6c);
      IVar9 = _objc_msgSend(*(ID *)(IVar11 + FormattedString::string),pcStack_d0);
      pcVar8 = (SEL)((int)psVar22 - (IVar9 * 2 + 5 & 0xfffffffc));
      puStack_b8 = (undefined1 *)psVar22;
      IStack_98 = IVar9;
      pcStack_70 = pcVar8;
      _objc_msgSend(*(ID *)(IVar11 + FormattedString::string),pcStack_cc,pcVar8);
      uVar16 = (undefined4)((ulonglong)extraout_d0 >> 0x20);
      iVar12 = *(int *)(param_1 + iStack_d4);
      if (iVar12 == iStack_d8) {
        uVar30 = 0;
        lVar25 = extraout_d0;
      }
      else if (iVar12 == iStack_e8) {
        lVar25 = CONCAT44(uVar16,*pfStack_b4);
        uVar30 = FloatVectorSub(lVar25,CONCAT44(extraout_s3,
                                                *(undefined4 *)(FormattedString::width + IVar11)),2,
                                0x20);
        uVar30 = FloatVectorMult(uVar30,0x3f0000003f000000,2,0x20);
      }
      else {
        uVar13 = extraout_s3;
        if (iVar12 != iStack_ec) {
          FUN_0006462c(&cf_Assert,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                       ,0xc2,"-[Text updateDrawerValues]");
          uVar16 = extraout_s1;
          uVar13 = extraout_s3_00;
        }
        lVar25 = CONCAT44(uVar16,*pfStack_b4);
        uVar30 = FloatVectorSub(lVar25,CONCAT44(uVar13,*(undefined4 *)
                                                        (FormattedString::width + IVar11)),2,0x20);
      }
      uVar16 = (undefined4)((ulonglong)lVar25 >> 0x20);
      if (0 < (int)IVar9) {
        iVar12 = 0;
        pcStack_74 = (SEL)(uint)(IStack_b0 == IStack_e4 && IStack_c4 != IStack_e0);
        iStack_a4 = IVar9 - 2;
        iStack_a0 = IVar9 - 1;
        pcVar15 = pcVar8;
        do {
          if (*(short *)(pcVar15 + iVar12 * 2) != 0x2a) {
            if (*(short *)(pcVar15 + iVar12 * 2) == 0x20) {
              IVar11 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_64,0x20);
              uVar16 = *(undefined4 *)(param_1 + iVar21);
              *(ID *)(pcVar8 + -4) = IVar9;
              uVar16 = (*pcStack_80)(uVar16,puStack_7c,pcVar15,iVar12);
              uVar31 = FloatVectorAdd(CONCAT44(IVar11,IVar11),CONCAT44(uVar16,uVar16),2);
              uVar26 = extraout_s1_00;
            }
            else {
              IVar9 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_84);
              IStack_90 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_88,
                                        (uint)*(ushort *)(pcVar15 + iVar12 * 2));
              IStack_94 = _objc_msgSend(*(ID *)(param_1 + iStack_68),pcStack_6c,IVar9);
              iVar21 = *(int *)((int)pvStack_ac + IVar9 * 4);
              *(int *)((int)pvStack_ac + IVar9 * 4) = iVar21 + 1;
              uVar16 = _roundf((int)uVar24);
              uVar13 = _roundf((int)uVar30);
              *(undefined4 *)(pcVar8 + -8) = uVar16;
              *(int *)(pcVar8 + -4) = iVar21;
              IVar9 = IStack_98;
              iVar21 = iStack_9c;
              _objc_msgSend(IStack_94,pcStack_a8,IStack_90,uVar13);
              IVar11 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_64,
                                     (uint)*(ushort *)(pcVar15 + iVar12 * 2));
              uVar16 = *(undefined4 *)(param_1 + iVar21);
              *(ID *)(pcVar8 + -4) = IVar9;
              uVar16 = (*pcStack_80)(uVar16,puStack_7c,pcVar15,iVar12);
              uVar31 = FloatVectorAdd(CONCAT44(IVar11,IVar11),CONCAT44(uVar16,uVar16),2);
              pcStack_78 = (SEL)((int)pcStack_78 + 1);
              uVar26 = extraout_s1_01;
            }
            param_1 = IStack_8c;
            lVar25 = (ulonglong)uVar26 << 0x20;
            uVar30 = FloatVectorAdd(uVar30,uVar31,2);
            if (pcStack_74 == (SEL)0x1) {
              IVar11 = _objc_msgSend(*(ID *)(IStack_8c + iVar21),pcStack_84,0x2e);
              IStack_90 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_88,0x2e);
              IVar11 = _objc_msgSend(*(ID *)(param_1 + iStack_68),pcStack_6c,IVar11);
              IVar14 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_64,0x2e);
              lVar25 = FPToFixed(CONCAT44(IVar14,IVar14),0,0,3,0x20);
              iVar19 = (int)lVar25;
              if (iStack_a0 == iVar12) {
LAB_00079782:
                iVar19 = iVar19 + iStack_bc;
                pcVar15 = (SEL)_roundf((int)uVar24);
                pcStack_70 = pcVar15;
                uVar16 = _roundf((int)uVar30);
                pcVar6 = pcStack_78;
                *(SEL *)(pcVar8 + -8) = pcVar15;
                *(SEL *)(pcVar8 + -4) = pcVar6;
                pcVar15 = pcStack_a8;
                _objc_msgSend(IVar11,pcStack_a8,IStack_90,uVar16);
                uVar31 = FixedToFP(CONCAT44(iVar19,iVar19),0,0,0,0x20);
                uVar30 = FloatVectorAdd(uVar30,uVar31,2);
                uVar16 = _roundf((int)uVar30);
                pcVar7 = pcStack_70;
                *(SEL *)(pcVar8 + -8) = pcStack_70;
                *(int *)(pcVar8 + -4) = (int)pcVar6 + 1;
                IVar9 = IStack_90;
                _objc_msgSend(IVar11,pcVar15,IStack_90,uVar16);
                uVar30 = FloatVectorAdd(uVar31,uVar30,2);
                uVar16 = _roundf((int)uVar30);
                *(SEL *)(pcVar8 + -8) = pcVar7;
                *(int *)(pcVar8 + -4) = (int)pcVar6 + 2;
                _objc_msgSend(IVar11,pcStack_a8,IVar9,uVar16);
                pcStack_78 = (SEL)((int)pcVar6 + 3);
                uVar16 = extraout_s1_02;
                break;
              }
              if (iStack_a4 == iVar12) {
                iVar2 = (iVar19 + iStack_bc) * 3;
                lVar25 = CONCAT44((int)((ulonglong)lVar25 >> 0x20),*pfStack_b4);
                uVar31 = FixedToFP(CONCAT44(iVar2,iVar2),0,0,0,0x20);
                uVar31 = FloatVectorAdd(uVar30,uVar31,2);
                uVar31 = FloatVectorAdd(uVar31,CONCAT44(extraout_s3_01,
                                                        *(undefined4 *)
                                                         (*(int *)(param_1 + iVar21) + *piStack_c0))
                                        ,2);
                if (*pfStack_b4 < (float)uVar31) goto LAB_00079782;
              }
              pcVar15 = pcStack_70;
            }
            else {
              pcVar15 = pcStack_70;
            }
          }
          uVar16 = (undefined4)((ulonglong)lVar25 >> 0x20);
          iVar12 = iVar12 + 1;
        } while (iVar12 < (int)IVar9);
      }
      IVar11 = IStack_b0 + 1;
      uVar30 = FloatVectorAdd(uVar29,CONCAT44(uVar16,*(undefined4 *)
                                                      (*(int *)(param_1 + iVar21) + *piStack_dc)),2)
      ;
      uVar24 = FloatVectorAdd(uVar24,uVar30,2);
      psVar22 = (short *)puStack_b8;
    } while (IVar11 != IStack_c4);
  }
  _free(pvStack_ac);
  iVar12 = iStack_c8;
  pcVar8 = pcStack_f8;
  *(SEL *)(param_1 + stringLength) = pcStack_78;
  IVar9 = _objc_msgSend(*(ID *)(param_1 + iStack_c8),pcStack_f8);
  IVar11 = _objc_msgSend(*(ID *)(param_1 + iVar21),pcStack_f4);
  puVar4 = PTR_lineOffset_00320ea8;
  if ((int)IVar9 < 2) {
    iVar21 = *(int *)PTR_width_00320960;
    *(ID *)(*(int *)PTR_height_0032094c + param_1) = IVar11;
    iVar12 = wrapWidth;
  }
  else {
    uVar24 = FloatVectorAdd(CONCAT44(IVar11,IVar11),
                            CONCAT44(extraout_s3_02,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + iVar21) + *(int *)PTR_lineOffset_00320ea8)
                                    ),2);
    IVar9 = _objc_msgSend(*(ID *)(param_1 + iVar12),pcVar8);
    iVar12 = wrapWidth;
    puVar3 = PTR_width_00320960;
    uVar29 = FixedToFP(CONCAT44(IVar9,IVar9),0,0,0,0x20);
    uVar24 = FloatVectorMult(uVar24,uVar29,2,0x20);
    uVar24 = FloatVectorSub(uVar24,CONCAT44(extraout_s1_03,
                                            *(undefined4 *)
                                             (*(int *)puVar4 + *(int *)(param_1 + iVar21))),2,0x20);
    *(int *)(*(int *)PTR_height_0032094c + param_1) = (int)uVar24;
    iVar21 = *(int *)puVar3;
  }
  *(undefined4 *)(param_1 + iVar21) = *(undefined4 *)(iVar12 + param_1);
  fVar28 = *pfStack_f0;
  if (fVar28 != -1.0) {
    fVar27 = *(float *)(*(int *)PTR_height_0032094c + param_1);
    if (fVar27 < fVar28) {
      fVar28 = fVar27;
    }
    *(float *)(*(int *)PTR_height_0032094c + param_1) = fVar28;
  }
  if (*(char *)(param_1 + shouldSetLineOffsetHeight) != '\0') {
    _objc_msgSend(param_1,PTR_s_setLineOffsetHeight_0038349c);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != iStack_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Text setLineOffsetHeight] @ 0x799e5 =====

/* Function Stack Size: 0x8 bytes */

ID Text::setLineOffsetHeight(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  int iVar2;
  ID IVar3;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined8 uVar4;
  
  iVar2 = font;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + font),PTR_s_fontHeight_00382d80);
  op = PTR_s_getLineOffset_00382d84;
  puVar1 = PTR_height_0032094c;
  uVar4 = FloatVectorMult(CONCAT44(IVar3,IVar3),
                          CONCAT44(extraout_s1,
                                   *(undefined4 *)(*(int *)PTR_scaleY_0032095c + param_1)),2,0x20);
  IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_getLineOffset_00382d84);
  uVar4 = FloatVectorAdd(uVar4,CONCAT44(IVar3,IVar3),2);
  *(int *)(*(int *)puVar1 + param_1) = (int)uVar4;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + iVar2),op,(int)uVar4);
  uVar4 = FloatVectorMult(CONCAT44(IVar3,IVar3),CONCAT44(extraout_s1_00,DAT_00079a9c),2,0x20);
  *(int *)(drawOffsetY + param_1) = (int)uVar4;
  return param_1;
}



// ===== -[Text setShouldSetLineOffsetHeight:] @ 0x79aa1 =====

/* Function Stack Size: 0xc bytes */

void Text::setShouldSetLineOffsetHeight_(ID param_1,SEL param_2,bool param_3)

{
  *(char *)(param_1 + shouldSetLineOffsetHeight) = (char)param_3;
  return;
}



// ===== -[Text getString] @ 0x79ab1 =====

/* Function Stack Size: 0x8 bytes */

ID Text::getString(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + string);
}



// ===== -[Text getLines] @ 0x79ac1 =====

/* Function Stack Size: 0x8 bytes */

ID Text::getLines(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID IVar1;
  ID self;
  ID IVar2;
  ID IVar3;
  int iVar4;
  uint uVar5;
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
  
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar1 = NSMutableArray::allocAndAutorelease
                    ((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,
                     PTR_s_allocAndAutorelease_003822a4);
  IVar1 = NSMutableArray::init(IVar1,PTR_s_init_00382150);
  op_00 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + formattedStrings);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_01 = PTR_s_stringWithString__00383204;
  op = PTR_s_addObject__00382160;
  if (IVar2 != 0) {
    iVar4 = *local_7c;
    do {
      uVar5 = 0;
      do {
        if (*local_7c != iVar4) {
          _objc_enumerationMutation(self);
        }
        IVar3 = NSString::stringWithString_
                          ((ID)PTR__OBJC_CLASS___NSString_00387f00,op_01,
                           *(undefined4 *)
                            (*(int *)(iStack_80 + uVar5 * 4) + FormattedString::string));
        NSMutableArray::addObject_(IVar1,op,IVar3);
        uVar5 = uVar5 + 1;
      } while (uVar5 < IVar2);
      IVar2 = _objc_msgSend(self,op_00,&local_84,auStack_64,0x10);
    } while (IVar2 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return IVar1;
}



// ===== -[Text setAlignment:] @ 0x79bed =====

/* Function Stack Size: 0xc bytes */

void Text::setAlignment_(ID param_1,SEL param_2,int param_3)

{
  if (((*(int *)PTR_DAT_003209a8 != param_3) && (*(int *)PTR_DAT_0032093c != param_3)) &&
     (*(int *)PTR_DAT_00320d9c != param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                 ,0x129,"-[Text setAlignment:]");
  }
  *(int *)(param_1 + align) = param_3;
  return;
}



// ===== -[Text draw] @ 0x79c61 =====

/* Function Stack Size: 0x8 bytes */

void Text::draw(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  int iVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  ID self;
  undefined4 *puVar5;
  ID IVar6;
  undefined4 extraout_s1;
  undefined8 uVar7;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 uVar8;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 uVar9;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  if (0 < *(int *)(param_1 + stringLength)) {
    iVar2 = *(int *)PTR_drawY_00320abc;
    puVar5 = (undefined4 *)(drawOffsetY + param_1);
    uVar7 = FloatVectorAdd(CONCAT44(extraout_s3,*(undefined4 *)(iVar2 + param_1)),
                           CONCAT44(extraout_s1,*puVar5),2);
    iVar3 = *(int *)PTR_drawX_00320ab8;
    _glTranslatef(*(undefined4 *)(param_1 + iVar3),(int)uVar7,0);
    iVar1 = multiDrawers;
    IVar4 = _objc_msgSend(*(ID *)(param_1 + multiDrawers),PTR_s_count_00382254);
    op_00 = PTR_s_drawAllQuads_003834a0;
    op = PTR_s_objectAtIndex__00382410;
    uVar9 = extraout_s3_00;
    uVar8 = extraout_s1_00;
    if (0 < (int)IVar4) {
      IVar6 = 0;
      do {
        self = _objc_msgSend(*(ID *)(param_1 + iVar1),op,IVar6);
        uVar9 = extraout_s3_01;
        uVar8 = extraout_s1_01;
        if (self != 0) {
          _objc_msgSend(self,op_00);
          uVar9 = extraout_s3_02;
          uVar8 = extraout_s1_02;
        }
        IVar6 = IVar6 + 1;
      } while (IVar4 != IVar6);
    }
    uVar7 = FloatVectorNeg(CONCAT44(uVar8,*(undefined4 *)(iVar2 + param_1)),2,2);
    uVar7 = FloatVectorSub(uVar7,CONCAT44(uVar9,*puVar5),2,0x20);
    _glTranslatef(*(uint *)(param_1 + iVar3) ^ 0x80000000,(int)uVar7,0);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[Text formatText] @ 0x79d85 =====

/* Function Stack Size: 0x8 bytes */

void Text::formatText(ID param_1,SEL param_2)

{
  int iVar1;
  undefined *op;
  void *pvVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  ID IVar6;
  undefined4 uVar7;
  int iVar8;
  SEL pcVar9;
  SEL pcVar10;
  int iVar11;
  SEL pcVar12;
  uint uVar13;
  SEL pcVar14;
  float fVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  ID IStack_78;
  int iStack_74;
  void *pvStack_70;
  uint uStack_6c;
  SEL pcStack_68;
  code *pcStack_64;
  undefined *puStack_60;
  SEL pcStack_5c;
  SEL pcStack_58;
  float *pfStack_54;
  SEL pcStack_50;
  SEL pcStack_4c;
  SEL pcStack_48;
  int iStack_44;
  SEL pcStack_40;
  ID IStack_3c;
  int iStack_38;
  
  iStack_38 = *(int *)PTR____stack_chk_guard_003208fc;
  pvStack_70 = _malloc(0x400);
  iVar8 = string;
  op = PTR_s_length_003822e0;
  iStack_74 = string;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + string),PTR_s_length_003822e0);
  iVar1 = -(IVar4 * 2 + 5 & 0xfffffffc);
  pcStack_40 = (SEL)((int)&iStack_74 + iVar1);
  _objc_msgSend(*(ID *)(param_1 + iVar8),PTR_s_getCharacters__00382864);
  IStack_3c = _objc_msgSend(*(ID *)(param_1 + iVar8),op);
  iStack_44 = font;
  puStack_60 = PTR_s_getCharOffset_c_len__00382868;
  pcStack_64 = (code *)_objc_msgSend(*(ID *)(param_1 + font),PTR_s_methodForSelector__0038286c);
  pcVar12 = (SEL)0x0;
  pcVar10 = (SEL)0x0;
  iVar8 = 0;
  pfStack_54 = (float *)(wrapWidth + param_1);
  pcStack_58 = wrapLongWords;
  pcStack_5c = PTR_s_getCharWidth__00382870;
  uStack_6c = 0;
  do {
    do {
      iVar11 = 0;
      pcVar9 = pcVar10;
      pcStack_50 = pcVar10;
      do {
        iVar3 = iStack_44;
        pvVar2 = pvStack_70;
        if ((int)IStack_3c <= (int)pcVar12) {
          if (iVar8 == 0) {
            uVar13 = uStack_6c;
          }
          else {
            *(short *)((int)pvStack_70 + uStack_6c * 2) = (short)pcStack_50;
            *(short *)((int)pvStack_70 + (uStack_6c | 1) * 2) = (short)pcVar12;
            uVar13 = uStack_6c + 2;
          }
          IStack_3c = formattedStrings;
          _objc_msgSend(*(ID *)(param_1 + formattedStrings),PTR_s_removeAllObjects_00382918);
          iVar1 = iStack_74;
          if (0 < (int)uVar13 >> 1) {
            iVar8 = 0;
            pcStack_48 = PTR_s_autorelease_003822c0;
            pcStack_4c = PTR_s_initWithString_AndWidth__003834a8;
            pcStack_50 = PTR_s_alloc_0038215c;
            pcStack_40 = PTR_s_setObject_At__00382414;
            pfStack_54 = (float *)PTR_s_stringWidth__00382d5c;
            pcStack_58 = PTR_s_substringWithRange__003834a4;
            do {
              iVar11 = (int)*(short *)((int)pvVar2 + iVar8 * 4);
              IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar1),pcStack_58,iVar11,
                                    *(short *)((int)pvVar2 + iVar8 * 4 + 2) - iVar11);
              IVar6 = _objc_msgSend(*(ID *)(param_1 + iStack_44),(SEL)pfStack_54,IVar4);
              uVar16 = FPToFixed(CONCAT44(IVar6,IVar6),0,0,3,0x20);
              uVar16 = FixedToFP(uVar16,0,0,0,0x20);
              IVar6 = _objc_msgSend((ID)PTR_FormattedString_003881c8,pcStack_50);
              IVar4 = _objc_msgSend(IVar6,pcStack_4c,IVar4,(int)uVar16);
              IVar4 = _objc_msgSend(IVar4,pcStack_48);
              _objc_msgSend(*(ID *)(param_1 + IStack_3c),pcStack_40,IVar4,iVar8);
              iVar8 = iVar8 + 1;
            } while ((int)uVar13 >> 1 != iVar8);
          }
          _free(pvVar2);
          if (*(int *)PTR____stack_chk_guard_003208fc != iStack_38) {
                    /* WARNING: Subroutine does not return */
            ___stack_chk_fail();
          }
          return;
        }
        pcVar14 = pcVar12 + 1;
        uVar13 = (uint)*(ushort *)(pcStack_40 + (int)pcVar12 * 2);
        pcStack_4c = pcVar9;
        pcStack_48 = pcVar10;
        if ((uVar13 == 10 || uVar13 == 0x20) || (uVar13 == 0x2a)) {
          iVar11 = iVar11 + iVar8;
          pcVar9 = pcVar12;
          if (uVar13 == 0x20) {
            IVar4 = _objc_msgSend(*(ID *)(param_1 + iStack_44),pcStack_5c,0x20);
            uVar7 = *(undefined4 *)(param_1 + iVar3);
            *(ID *)((int)&IStack_78 + iVar1) = IStack_3c;
            uVar7 = (*pcStack_64)(uVar7,puStack_60,pcStack_40,pcVar12);
            uVar16 = FloatVectorAdd(CONCAT44(IVar4,IVar4),CONCAT44(uVar7,uVar7),2);
            uVar16 = FPToFixed(uVar16,0,0,3,0x20);
            iVar8 = (int)uVar16;
            pcVar10 = pcVar12;
            pcVar12 = pcVar14;
          }
          else {
            iVar8 = 0;
            pcVar10 = pcVar14;
            pcVar12 = pcVar14;
          }
        }
        else {
          pcStack_68 = pcVar14;
          IVar4 = _objc_msgSend(*(ID *)(param_1 + iStack_44),pcStack_5c,uVar13);
          uVar7 = *(undefined4 *)(param_1 + iVar3);
          *(ID *)((int)&IStack_78 + iVar1) = IStack_3c;
          uVar7 = (*pcStack_64)(uVar7,puStack_60,pcStack_40,pcVar12);
          uVar17 = FixedToFP(CONCAT44(iVar8,iVar8),0,0,0,0x20);
          uVar16 = FloatVectorAdd(CONCAT44(IVar4,IVar4),CONCAT44(uVar7,uVar7),2);
          uVar16 = FloatVectorAdd(uVar17,uVar16,2);
          uVar16 = FPToFixed(uVar16,0,0,3,0x20);
          iVar8 = (int)uVar16;
          pcVar10 = pcStack_48;
          pcVar9 = pcStack_4c;
          pcVar12 = pcStack_68;
        }
        iVar3 = iStack_44;
        if (pcStack_58[param_1] == '\0') {
          fVar15 = *pfStack_54;
        }
        else {
          iVar5 = iVar8 + iVar11;
          uVar16 = FixedToFP(CONCAT44(iVar5,iVar5),0,0,0,0x20);
          fVar15 = *pfStack_54;
          if (pcVar9 == pcStack_50 && fVar15 < (float)uVar16) {
            iVar8 = 0;
            pcVar10 = pcVar12;
            iVar11 = iVar5;
            pcVar9 = pcVar12;
          }
        }
        uVar16 = FixedToFP(CONCAT44(iVar8 + iVar11,iVar8 + iVar11),0,0,0,0x20);
      } while ((pcVar9 == pcStack_50 || (float)uVar16 <= fVar15) && (uVar13 != 10));
      uVar13 = uStack_6c | 1;
      *(short *)((int)pvStack_70 + uStack_6c * 2) = (short)pcStack_50;
      uStack_6c = uStack_6c + 2;
      *(short *)((int)pvStack_70 + uVar13 * 2) = (short)pcVar9;
    } while ((int)IStack_3c <= (int)pcVar10);
    do {
      if (*(short *)(pcStack_40 + (int)pcVar10 * 2) != 0x20) break;
      IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar3),pcStack_5c,0x20);
      uVar16 = FixedToFP(CONCAT44(iVar8,iVar8),0,0,0,0x20);
      pcVar10 = pcVar10 + 1;
      uVar16 = FloatVectorSub(uVar16,CONCAT44(IVar4,IVar4),2,0x20);
      uVar16 = FPToFixed(uVar16,0,0,3,0x20);
      iVar8 = (int)uVar16;
    } while ((int)pcVar10 < (int)IStack_3c);
  } while( true );
}



// ===== -[Text scaleToFitWidth:] @ 0x7a469 =====

/* Function Stack Size: 0xc bytes */

void __thiscall Text::scaleToFitWidth_(Text *this,ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  ID IVar2;
  float fVar3;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 uVar6;
  undefined8 uVar7;
  
  IVar2 = *(ID *)(this + string);
  if (IVar2 == 0) {
    param_3 = (float)FUN_0006462c(&cf_Assert,
                                  "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                                  ,0x1bf,"-[Text scaleToFitWidth:]");
    IVar2 = *(ID *)(this + string);
  }
  setString_andWidth_((ID)this,PTR_s_setString_andWidth__00382364,IVar2,param_3);
  puVar1 = PTR_width_00320960;
  fVar3 = *(float *)(this + *(int *)PTR_width_00320960);
  uVar4 = extraout_s1;
  uVar6 = extraout_s3;
  if (fVar3 == 0.0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                 ,0x1c2,"-[Text scaleToFitWidth:]");
    fVar3 = *(float *)(this + *(int *)puVar1);
    uVar4 = extraout_s1_00;
    uVar6 = extraout_s3_00;
  }
  puVar1 = PTR_scaleX_00320958;
  uVar5 = *(undefined4 *)(this + defScale);
  uVar7 = FloatVectorMult(CONCAT44(uVar4,fVar3),CONCAT44(uVar6,uVar5),2,0x20);
  if ((float)uVar7 <= (float)param_2) {
    *(undefined4 *)(this + *(int *)PTR_scaleY_0032095c) = uVar5;
    *(undefined4 *)(this + *(int *)puVar1) = uVar5;
  }
  else {
    *(float *)(this + *(int *)PTR_scaleY_0032095c) = (float)param_2 / fVar3;
    *(float *)(this + *(int *)puVar1) = (float)param_2 / fVar3;
  }
  return;
}



// ===== -[Text scaleToFitRect:] @ 0x7a591 =====

/* Function Stack Size: 0x10 bytes */

void Text::scaleToFitRect_(ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  float in_r2;
  ID IVar4;
  float in_r3;
  float *pfVar5;
  float *pfVar6;
  float fVar7;
  undefined4 uVar8;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined8 uVar9;
  undefined8 uVar10;
  
  iVar3 = string;
  fVar7 = param_3.field0_0x0;
  IVar4 = *(ID *)(param_1 + string);
  if (IVar4 == 0) {
    fVar7 = (float)FUN_0006462c(&cf_Assert,
                                "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                                ,0x1cc,"-[Text scaleToFitRect:]");
    IVar4 = *(ID *)(param_1 + string);
  }
  puVar2 = PTR_s_setString_andWidth__00382364;
  setString_andWidth_(param_1,PTR_s_setString_andWidth__00382364,IVar4,fVar7);
  puVar1 = PTR_scaleX_00320958;
  if (*(float *)(*(int *)PTR_height_0032094c + param_1) <= in_r3) {
    uVar8 = *(undefined4 *)(defScale + param_1);
    *(undefined4 *)(*(int *)PTR_scaleY_0032095c + param_1) = uVar8;
    *(undefined4 *)(*(int *)puVar1 + param_1) = uVar8;
  }
  else {
    fVar7 = in_r3 / *(float *)(*(int *)PTR_height_0032094c + param_1);
    pfVar6 = (float *)(param_1 + *(int *)PTR_scaleY_0032095c);
    pfVar5 = (float *)(param_1 + *(int *)PTR_scaleX_00320958);
    *pfVar6 = fVar7;
    *pfVar5 = fVar7;
    setString_andWidth_(param_1,puVar2,*(ID *)(param_1 + iVar3),fVar7);
    uVar9 = FloatVectorMult(CONCAT44(extraout_s3,
                                     *(undefined4 *)(*(int *)PTR_width_00320960 + param_1)),
                            CONCAT44(extraout_s1,*pfVar5),2,0x20);
    if (in_r2 < (float)uVar9) {
      uVar10 = CONCAT44((int)((ulonglong)uVar9 >> 0x20),in_r2 / (float)uVar9);
      uVar9 = FloatVectorMult(CONCAT44(extraout_s1,*pfVar5),uVar10,2,0x20);
      *pfVar5 = (float)uVar9;
      uVar9 = FloatVectorMult(uVar10,CONCAT44((int)((ulonglong)uVar9 >> 0x20),*pfVar6),2,0x20);
      *pfVar6 = (float)uVar9;
    }
  }
  return;
}



// ===== -[Text scaleToFitRect2:] @ 0x7a6e9 =====

/* Function Stack Size: 0x10 bytes */

void Text::scaleToFitRect2_(ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  float extraout_r0;
  float extraout_r0_00;
  float extraout_r0_01;
  float in_r2;
  ID IVar4;
  float in_r3;
  float fVar5;
  
  fVar5 = param_3.field0_0x0;
  IVar4 = *(ID *)(param_1 + string);
  if (IVar4 == 0) {
    fVar5 = (float)FUN_0006462c(&cf_Assert,
                                "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Text.m"
                                ,0x1e2,"-[Text scaleToFitRect2:]");
    IVar4 = *(ID *)(param_1 + string);
  }
  setString_andWidth_(param_1,PTR_s_setString_andWidth__00382364,IVar4,fVar5);
  puVar1 = PTR_height_0032094c;
  iVar3 = *(int *)PTR_height_0032094c;
  fVar5 = *(float *)(param_1 + iVar3);
  if (fVar5 <= in_r3) {
    getRealWidth(param_1,PTR_s_getRealWidth_003834ac);
    puVar2 = PTR_scaleX_00320958;
    if (extraout_r0 <= in_r2) {
      fVar5 = *(float *)(defScale + param_1);
      *(float *)(*(int *)PTR_scaleY_0032095c + param_1) = fVar5;
      iVar3 = *(int *)puVar2;
      goto LAB_0007a842;
    }
    fVar5 = *(float *)(*(int *)puVar1 + param_1);
  }
  puVar1 = PTR_s_getRealWidth_003834ac;
  getRealWidth(param_1,PTR_s_getRealWidth_003834ac);
  if (in_r2 / extraout_r0_00 <= in_r3 / fVar5) {
    getRealWidth(param_1,puVar1);
    fVar5 = in_r2 / extraout_r0_01;
  }
  else {
    fVar5 = in_r3 / *(float *)(param_1 + iVar3);
  }
  puVar1 = PTR_scaleX_00320958;
  *(float *)(*(int *)PTR_scaleY_0032095c + param_1) = fVar5;
  iVar3 = *(int *)puVar1;
LAB_0007a842:
  *(float *)(iVar3 + param_1) = fVar5;
  return;
}



// ===== -[Text dealloc] @ 0x7a861 =====

/* Function Stack Size: 0x8 bytes */

void Text::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID local_1c;
  undefined *local_18;
  
  iVar1 = font;
  _objc_msgSend(*(ID *)(param_1 + font),PTR_s_notifyTextDeleted__003834b0,param_1);
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + multiDrawers),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + string),op);
  _objc_msgSend(*(ID *)(param_1 + iVar1),op);
  _objc_msgSend(*(ID *)(param_1 + formattedStrings),op);
  local_18 = PTR_Text_00388998;
  local_1c = param_1;
  BaseElement::dealloc((ID)&local_1c,PTR_s_dealloc_00382188);
  return;
}



