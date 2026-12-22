// Cut the Rope 2.6 (iOS) -[ ColoredText ] decompiled by Ghidra

// ===== -[ColoredText initWithFont:] @ 0xc7879 =====

/* Function Stack Size: 0xc bytes */

ID ColoredText::initWithFont_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  ID IVar2;
  ID local_14;
  undefined *local_10;
  
  local_10 = PTR_ColoredText_00388b20;
  local_14 = param_1;
  IVar1 = Text::initWithFont_((ID)&local_14,PTR_s_initWithFont__00382330,param_3);
  if (IVar1 != 0) {
    IVar2 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar2 = DynamicArray::init(IVar2,PTR_s_init_00382150);
    *(ID *)(IVar1 + colorChanges) = IVar2;
  }
  return IVar1;
}



// ===== -[ColoredText formatText] @ 0xc78e9 =====

/* Function Stack Size: 0x8 bytes */

void ColoredText::formatText(ID param_1,SEL param_2)

{
  int iVar1;
  double dVar2;
  undefined *puVar3;
  SEL op;
  ID IVar4;
  float *pfVar5;
  SEL pcVar6;
  int iVar7;
  short *psVar8;
  ID IVar9;
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  uint uVar13;
  uint in_fpscr;
  double dVar14;
  double dVar15;
  double dVar16;
  undefined4 uStack_e0;
  ID IStack_dc;
  undefined1 *puStack_d8;
  int iStack_d4;
  SEL pcStack_d0;
  SEL pcStack_cc;
  SEL pcStack_c8;
  SEL pcStack_c4;
  int iStack_c0;
  SEL pcStack_bc;
  SEL pcStack_b8;
  ID IStack_b4;
  ID IStack_b0;
  SEL pcStack_ac;
  ID IStack_a8;
  ID IStack_a4;
  undefined *puStack_a0;
  undefined4 local_9c;
  int iStack_98;
  int *piStack_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  int iStack_88;
  int *piStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined1 auStack_70 [64];
  int iStack_30;
  
  puVar3 = PTR_s_length_003822e0;
  iVar10 = *(int *)PTR_string_003210cc;
  iStack_30 = *(int *)PTR____stack_chk_guard_003208fc;
  iStack_d4 = iVar10;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),PTR_s_length_003822e0);
  iVar1 = -(IVar4 * 2 + 5 & 0xfffffffc);
  puVar12 = auStack_70 + iVar1 + -0x6c;
  pcStack_b8 = PTR_s_getCharacters__00382864;
  puStack_d8 = puVar12;
  _objc_msgSend(*(ID *)(param_1 + iVar10),PTR_s_getCharacters__00382864,puVar12);
  IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar10),puVar3);
  puVar3 = PTR_s_scannerWithString__00383a90;
  dVar2 = DAT_000c7cb0;
  IStack_a8 = IVar4;
  if (0 < (int)IVar4) {
    pcStack_bc = PTR_s_addObject__00382160;
    iStack_c0 = colorChanges;
    pcStack_c4 = PTR_s_init_00382150;
    pcStack_c8 = PTR_s_allocAndAutorelease_003822a4;
    iVar10 = 0;
    pcStack_cc = PTR_s_scanHexInt__00383b94;
    pcStack_d0 = PTR_s_substringWithRange__003834a4;
    do {
      pcVar6 = pcStack_d0;
      iVar11 = iStack_d4;
      if ((*(short *)(puVar12 + iVar10 * 2) == 0x5b) &&
         (*(short *)(puVar12 + iVar10 * 2 + 2) == 0x23)) {
        if (*(short *)(puVar12 + iVar10 * 2 + 0x10) == 0x5d) {
          IStack_b4 = _objc_msgSend(*(ID *)(param_1 + iStack_d4),pcStack_d0,iVar10 + 2,2);
          IStack_b0 = _objc_msgSend(*(ID *)(param_1 + iVar11),pcVar6,iVar10 + 4,2);
          pcStack_ac = (SEL)_objc_msgSend(*(ID *)(param_1 + iVar11),pcVar6,iVar10 + 6,2);
          IVar4 = NSScanner::scannerWithString_
                            ((ID)PTR__OBJC_CLASS___NSScanner_00388274,puVar3,IStack_b4);
          pcVar6 = pcStack_cc;
          _objc_msgSend(IVar4,pcStack_cc,&uStack_74);
          puVar12 = puStack_d8;
          IVar4 = NSScanner::scannerWithString_
                            ((ID)PTR__OBJC_CLASS___NSScanner_00388274,puVar3,IStack_b0);
          _objc_msgSend(IVar4,pcVar6,&uStack_78);
          IVar4 = NSScanner::scannerWithString_
                            ((ID)PTR__OBJC_CLASS___NSScanner_00388274,puVar3,pcStack_ac);
          _objc_msgSend(IVar4,pcVar6,&uStack_7c);
          IVar4 = _objc_msgSend((ID)PTR_ColorChange_00388300,pcStack_c8);
          IVar4 = _objc_msgSend(IVar4,pcStack_c4);
          dVar14 = (double)VectorUnsignedToFloat(uStack_74,(byte)(in_fpscr >> 0x16) & 3);
          pfVar5 = (float *)(ColorChange::color + IVar4);
          pfVar5[3] = 1.0;
          dVar15 = (double)VectorUnsignedToFloat(uStack_78,(byte)(in_fpscr >> 0x16) & 3);
          dVar16 = (double)VectorUnsignedToFloat(uStack_7c,(byte)(in_fpscr >> 0x16) & 3);
          *pfVar5 = (float)(dVar14 / dVar2);
          pfVar5[1] = (float)(dVar15 / dVar2);
          pfVar5[2] = (float)(dVar16 / dVar2);
          *(int *)(IVar4 + ColorChange::charIndex) = iVar10;
          _objc_msgSend(*(ID *)(param_1 + iStack_c0),pcStack_bc);
          iVar10 = iVar10 + 9;
        }
        IVar4 = IStack_a8;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < (int)IVar4);
  }
  IVar4 = NSMutableString::allocAndAutorelease
                    ((ID)PTR__OBJC_CLASS___NSMutableString_00387ec4,
                     PTR_s_allocAndAutorelease_003822a4);
  IStack_b4 = NSMutableString::initWithString_
                        (IVar4,PTR_s_initWithString__00384048,*(undefined4 *)(param_1 + iStack_d4));
  iStack_98 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piStack_94 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_90 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_8c = 0;
  local_9c = 0;
  IVar4 = *(ID *)(param_1 + colorChanges);
  pcStack_d0 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  IStack_dc = param_1;
  pcStack_c4 = (SEL)IVar4;
  iStack_88 = iStack_98;
  piStack_84 = piStack_94;
  uStack_80 = uStack_90;
  *(undefined4 *)(auStack_70 + iVar1 + -0x70) = 0x10;
  IVar4 = _objc_msgSend(IVar4,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_9c,auStack_70);
  if (IVar4 != 0) {
    IVar9 = 0;
    iVar10 = 0;
    pcStack_bc = PTR_s_deleteCharactersInRange__0038404c;
    iStack_c0 = *piStack_94;
    pcVar6 = (SEL)0x0;
    do {
      pcStack_cc = (SEL)0x9;
      if (1 < IVar4) {
        pcStack_cc = (SEL)(IVar4 * 9);
      }
      uVar13 = 0;
      pcStack_c8 = pcVar6;
      IStack_b0 = IVar4;
      do {
        IStack_a8 = IVar9;
        if (*piStack_94 != iStack_c0) {
          _objc_enumerationMutation(pcStack_c4);
        }
        IVar4 = IStack_b4;
        iVar11 = *(int *)(iStack_98 + uVar13 * 4);
        *(int *)(iVar11 + ColorChange::charIndex) =
             *(int *)(iVar11 + ColorChange::charIndex) - (int)pcVar6;
        pcStack_ac = pcVar6;
        _objc_msgSend(IStack_b4,pcStack_bc,*(undefined4 *)(iVar11 + ColorChange::charIndex),9);
        _objc_msgSend(IVar4,pcStack_b8,puVar12);
        op = pcStack_d0;
        IVar9 = *(ID *)(iVar11 + ColorChange::charIndex);
        *(ID *)(iVar11 + ColorChange::charIndex) = IVar9 - iVar10;
        if ((int)IStack_a8 < (int)IVar9) {
          iVar7 = IVar9 - IStack_a8;
          psVar8 = (short *)(puVar12 + IStack_a8 * 2);
          do {
            if (*psVar8 == 0x20) {
              iVar10 = iVar10 + 1;
              *(int *)(iVar11 + ColorChange::charIndex) =
                   *(int *)(iVar11 + ColorChange::charIndex) + -1;
            }
            iVar7 = iVar7 + -1;
            psVar8 = psVar8 + 1;
          } while (iVar7 != 0);
        }
        uVar13 = uVar13 + 1;
        pcVar6 = pcStack_ac + 9;
      } while (uVar13 < IStack_b0);
      *(undefined4 *)(auStack_70 + iVar1 + -0x70) = 0x10;
      IVar4 = _objc_msgSend((ID)pcStack_c4,op,&local_9c,auStack_70);
      pcVar6 = pcStack_c8 + (int)pcStack_cc;
    } while (IVar4 != 0);
  }
  IVar9 = IStack_b4;
  _objc_msgSend(IStack_b4,PTR_s_retain_00382158);
  iVar1 = iStack_d4;
  IVar4 = IStack_dc;
  _objc_msgSend(*(ID *)(IStack_dc + iStack_d4),PTR_s_release_00382168);
  *(ID *)(IVar4 + iVar1) = IVar9;
  IStack_a4 = IVar4;
  puStack_a0 = PTR_ColoredText_00388b20;
  Text::formatText((ID)&IStack_a4,PTR_s_formatText_00383480);
  if (*(int *)PTR____stack_chk_guard_003208fc != iStack_30) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ColoredText draw] @ 0xc7d85 =====

/* Function Stack Size: 0x8 bytes */

void ColoredText::draw(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  int iVar1;
  ID IVar2;
  undefined4 *puVar3;
  ID IVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  ID IVar9;
  ID IVar10;
  
  op_00 = PTR_s_objectAtIndex__00382410;
  self = _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_multiDrawers_003210c8),
                       PTR_s_objectAtIndex__00382410,0);
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  iVar1 = *(int *)PTR_drawY_00320abc;
  iVar6 = *(int *)PTR_drawX_00320ab8;
  _glTranslatef(*(undefined4 *)(param_1 + iVar6),*(undefined4 *)(param_1 + iVar1),0);
  iVar8 = colorChanges;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + colorChanges),PTR_s_count_00382254);
  op_01 = PTR_s_drawNumberOfQuads_StartingFrom__00384050;
  op = PTR_s_length_003822e0;
  if (0 < (int)IVar2) {
    IVar9 = 0;
    iVar5 = *(int *)PTR_string_003210cc;
    puVar3 = (undefined4 *)(*(int *)PTR_color_003209b4 + param_1);
    do {
      IVar4 = _objc_msgSend(*(ID *)(param_1 + iVar8),op_00,IVar9);
      if (IVar2 - 1 == IVar9) {
        IVar10 = 0;
      }
      else {
        IVar10 = _objc_msgSend(*(ID *)(param_1 + iVar8),op_00,IVar9 + 1);
      }
      if ((IVar9 == 0) && (0 < *(int *)(IVar4 + ColorChange::charIndex))) {
        _glColor4f(*puVar3,puVar3[1],puVar3[2],puVar3[3]);
        _objc_msgSend(self,op_01,*(undefined4 *)(IVar4 + ColorChange::charIndex),0);
      }
      iVar7 = IVar4 + ColorChange::color;
      _glColor4f(*(undefined4 *)(IVar4 + ColorChange::color),*(undefined4 *)(iVar7 + 4),
                 *(undefined4 *)(iVar7 + 8),*(undefined4 *)(iVar7 + 0xc));
      if (IVar2 - 1 == IVar9) {
        IVar10 = _objc_msgSend(*(ID *)(param_1 + iVar5),op);
        iVar7 = *(int *)(IVar4 + ColorChange::charIndex);
      }
      else {
        iVar7 = *(int *)(IVar4 + ColorChange::charIndex);
        IVar10 = *(ID *)(IVar10 + ColorChange::charIndex);
      }
      _objc_msgSend(self,op_01,IVar10 - iVar7);
      IVar9 = IVar9 + 1;
    } while (IVar2 != IVar9);
  }
  if (IVar2 == 0) {
    IVar2 = _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_string_003210cc),PTR_s_length_003822e0);
    _objc_msgSend(self,PTR_s_drawNumberOfQuads_StartingFrom__00384050,IVar2,0);
  }
  _glTranslatef(*(uint *)(param_1 + iVar6) ^ 0x80000000,*(uint *)(param_1 + iVar1) ^ 0x80000000,0);
  iVar8 = param_1 + *(int *)PTR_color_003209b4;
  _glColor4f(*(undefined4 *)(param_1 + *(int *)PTR_color_003209b4),*(undefined4 *)(iVar8 + 4),
             *(undefined4 *)(iVar8 + 8),*(undefined4 *)(iVar8 + 0xc));
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[ColoredText dealloc] @ 0xc7fcd =====

/* Function Stack Size: 0x8 bytes */

void ColoredText::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + colorChanges),PTR_s_release_00382168);
  local_10 = PTR_ColoredText_00388b20;
  local_14 = param_1;
  Text::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



