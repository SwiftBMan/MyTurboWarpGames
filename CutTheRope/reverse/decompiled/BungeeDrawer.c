// Cut the Rope 2.6 (iOS) -[ BungeeDrawer ] decompiled by Ghidra

// ===== -[BungeeDrawer draw] @ 0x85101 =====

/* Function Stack Size: 0x8 bytes */

void BungeeDrawer::draw(ID param_1,SEL param_2)

{
  ID local_20;
  undefined *local_1c;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_BungeeDrawer_003889ec;
  local_18 = param_1;
  BaseElement::preDraw((ID)&local_18,PTR_s_preDraw_00382c6c);
  _glDisable(0xde1);
  _glBlendFunc(0x302,0x303);
  _objc_msgSend(*(ID *)(param_1 + bungee),PTR_s_draw_003821dc);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glBlendFunc(1,0x303);
  _glEnable(0xde1);
  local_1c = PTR_BungeeDrawer_003889ec;
  local_20 = param_1;
  BaseElement::postDraw((ID)&local_20,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[BungeeDrawer update:] @ 0x851a1 =====

/* Function Stack Size: 0xc bytes */

void BungeeDrawer::update_(ID param_1,SEL param_2,float param_3)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *op;
  undefined4 *puVar16;
  int iVar17;
  ID IVar18;
  ID IVar19;
  float fVar20;
  double *pdVar21;
  int iVar22;
  undefined4 uVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  int iVar27;
  float fVar28;
  undefined4 extraout_s1;
  undefined8 uVar29;
  undefined4 extraout_s1_00;
  undefined4 extraout_s3;
  undefined8 uVar30;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s5;
  undefined8 uVar31;
  undefined4 extraout_s5_00;
  undefined4 extraout_s7;
  undefined4 uVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  undefined4 local_50;
  undefined4 local_4c;
  ID local_48;
  undefined *local_44;
  
  puVar7 = PTR_s_update__0038240c;
  local_44 = PTR_BungeeDrawer_003889ec;
  local_48 = param_1;
  BaseElement::update_((ID)&local_48,PTR_s_update__0038240c,param_3);
  puVar8 = PTR_DAT_00320944;
  puVar6 = PTR_DAT_00320914;
  cVar3 = *PTR_DAT_00320914;
  cVar4 = *PTR_DAT_00320944;
  FUN_00071c4c(&local_50,0x11,9);
  iVar24 = bungee;
  puVar15 = PTR_pos_00320bdc;
  puVar11 = PTR_bungeeAnchor_00320b0c;
  puVar9 = PTR_parent_00320950;
  puVar16 = (undefined4 *)
            (*(int *)(*(int *)(param_1 + bungee) + *(int *)PTR_bungeeAnchor_00320b0c) +
            *(int *)PTR_pos_00320bdc);
  iVar27 = *(int *)PTR_parent_00320950;
  uVar31 = CONCAT44(extraout_s5,local_50);
  uVar29 = FloatVectorAdd(CONCAT44(extraout_s1,
                                   *(undefined4 *)
                                    (*(int *)PTR_drawY_00320abc + *(int *)(param_1 + iVar27))),
                          CONCAT44(extraout_s7,local_4c),2);
  uVar30 = FloatVectorAdd(CONCAT44(extraout_s3,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + iVar27) + *(int *)PTR_drawX_00320ab8)),
                          uVar31,2);
  *puVar16 = (int)uVar30;
  puVar16[1] = (int)uVar29;
  iVar17 = *(int *)(*(int *)(param_1 + iVar24) + *(int *)puVar11);
  puVar16 = &DAT_00085910;
  if (cVar3 == '\0' && cVar4 == '\0') {
    puVar16 = &DAT_00085914;
  }
  uVar32 = *puVar16;
  uVar23 = *(undefined4 *)(*(int *)puVar15 + iVar17 + 4);
  iVar25 = *(int *)PTR_pin_00320b40;
  *(undefined4 *)(iVar17 + iVar25) = *(undefined4 *)(iVar17 + *(int *)puVar15);
  *(undefined4 *)(iVar17 + iVar25 + 4) = uVar23;
  puVar13 = PTR_tail_00320b2c;
  if ((*puVar8 & *puVar6) == 0) {
    fVar20 = 25.0;
    uVar31 = CONCAT44(extraout_s5,DAT_000856ac);
    if (*puVar8 != 0 || *puVar6 != 0) {
      fVar20 = DAT_000856ac;
    }
  }
  else {
    fVar20 = DAT_000856a8;
  }
  IVar18 = *(ID *)(*(int *)(param_1 + iVar24) + *(int *)PTR_tail_00320b2c);
  puVar16 = (undefined4 *)(IVar18 + *(int *)PTR_v_00320be4);
  uVar29 = FloatVectorNeg(CONCAT44((int)((ulonglong)uVar30 >> 0x20),*puVar16),2,2);
  uVar30 = FloatVectorNeg(CONCAT44((int)((ulonglong)uVar31 >> 0x20),puVar16[1]),2,2);
  fVar28 = (float)uVar30 / fVar20;
  _objc_msgSend(IVar18,PTR_s_applyImpulse_Delta__00382b80,fVar28,(float)uVar29 / fVar20,fVar28,
                uVar32);
  _objc_msgSend(*(ID *)(param_1 + iVar24),puVar7,uVar32);
  _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar24) + *(int *)puVar13),puVar7,uVar32);
  puVar7 = PTR_DAT_00320924;
  bVar1 = *puVar8;
  uVar29 = FloatVectorMult(CONCAT44(extraout_s1_00,*(undefined4 *)PTR_DAT_00320924),
                           0xc0000000c0000000,2,0x20);
  if (*PTR_DAT_003209a4 == '\0') {
    if (bVar1 == 0) {
      dVar33 = 15.0;
      if (*puVar6 != '\0') {
        dVar33 = 30.0;
      }
      dVar33 = (double)((float)uVar29 / 3.0) + dVar33;
    }
    else {
      uVar29 = FloatVectorMult(uVar29,0x3e8000003e800000,2,0x20);
      if ((*puVar6 & bVar1) == 0) {
        dVar33 = 30.0;
        if (bVar1 != 0 || *puVar6 != 0) {
          dVar33 = DAT_000856b8;
        }
      }
      else {
        dVar33 = DAT_000856b0;
      }
      dVar33 = (double)(float)uVar29 - dVar33;
    }
    dVar33 = (double)_floor(SUB84(dVar33,0),(int)((ulonglong)dVar33 >> 0x20));
    uVar23 = extraout_s3_01;
  }
  else {
    if (bVar1 == 0) {
      dVar33 = 15.0;
      if (*puVar6 != '\0') {
        dVar33 = 30.0;
      }
      dVar33 = (double)((float)uVar29 / 3.0) + dVar33;
    }
    else {
      uVar29 = FloatVectorMult(uVar29,0x3e8000003e800000,2,0x20);
      if ((*puVar6 & bVar1) == 0) {
        dVar33 = 30.0;
        if (bVar1 != 0 || *puVar6 != 0) {
          dVar33 = DAT_000856b8;
        }
      }
      else {
        dVar33 = DAT_000856b0;
      }
      dVar33 = (double)(float)uVar29 - dVar33;
    }
    dVar33 = (double)_floor(SUB84(dVar33,0),(int)((ulonglong)dVar33 >> 0x20));
    dVar33 = dVar33 + DAT_000856c0;
    uVar23 = extraout_s3_00;
  }
  iVar17 = fadeElement;
  puVar10 = PTR_y_00320968;
  iVar25 = *(int *)PTR_y_00320968;
  uVar29 = FloatVectorSub(0x3f8000003f800000,
                          CONCAT44(uVar23,*(float *)(*(int *)(param_1 + iVar27) + iVar25) /
                                          (float)dVar33),2,0x20);
  *(float *)(*(int *)PTR_color_003209b4 + *(int *)(param_1 + fadeElement) + 0xc) =
       (float)((double)(float)uVar29 * DAT_000856c8);
  _objc_msgSend(*(ID *)(param_1 + iVar17),PTR_s_setEnabled__0038225c,
                (uint)(*(float *)(*(int *)(param_1 + iVar27) + iVar25) != (float)dVar33));
  iVar17 = down;
  puVar12 = PTR_relaxed_00320b28;
  if (*(char *)(param_1 + down) != '\0') {
    iVar22 = *(int *)(*(int *)(param_1 + iVar24) + *(int *)puVar13);
    iVar26 = *(int *)puVar15;
    uVar23 = *(undefined4 *)(param_1 + tailPos + 4);
    *(undefined4 *)(iVar22 + iVar26) = *(undefined4 *)(param_1 + tailPos);
    *(undefined4 *)(iVar22 + iVar26 + 4) = uVar23;
    op = PTR_s_objectAtIndex__00382410;
    puVar14 = PTR_parts_00320b3c;
    if (*(int *)(*(int *)(param_1 + iVar24) + *(int *)puVar12) != 0) {
      IVar18 = _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar24) + *(int *)PTR_parts_00320b3c),
                             PTR_s_objectAtIndex__00382410,0);
      IVar19 = _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar24) + *(int *)puVar14),op,1);
      iVar22 = *(int *)puVar15;
      fVar20 = (float)FUN_0007b54c(*(undefined4 *)(IVar18 + iVar22),
                                   *(undefined4 *)(iVar22 + IVar18 + 4),
                                   *(undefined4 *)(IVar19 + iVar22),
                                   *(undefined4 *)(IVar19 + iVar22 + 4));
      dVar33 = DAT_000858e0;
      bVar1 = *puVar6;
      dVar35 = 30.0;
      if (bVar1 != 0) {
        dVar35 = DAT_000858e0;
      }
      uVar29 = FloatVectorSub(CONCAT44(extraout_s3_02,
                                       *(undefined4 *)
                                        (*(int *)(*(int *)(param_1 + iVar24) + *(int *)puVar13) +
                                        *(int *)puVar15 + 4)),
                              CONCAT44(fVar20,*(undefined4 *)
                                               (*(int *)(*(int *)(param_1 + iVar24) +
                                                        *(int *)puVar11) + *(int *)puVar15 + 4)),2,
                              0x20);
      uVar29 = FloatVectorNeg(uVar29,2,2);
      bVar2 = *puVar8;
      bVar5 = bVar2 & bVar1;
      if (bVar5 == 0) {
        dVar34 = 20.0;
        if (bVar2 != 0 || bVar1 != 0) {
          dVar34 = DAT_000858f0;
        }
      }
      else {
        dVar34 = DAT_000858e8;
      }
      if ((double)(float)uVar29 <= dVar34) {
        if (dVar35 + dVar35 * 0.5 < (double)fVar20) {
          *(undefined1 *)(param_1 + iVar17) = 0;
          iVar24 = delegate;
          puVar6 = PTR_s_onButtonPressed__00382720;
          if ((*(ID *)(param_1 + delegate) != 0) &&
             (IVar18 = _objc_msgSend(*(ID *)(param_1 + delegate),PTR_s_respondsToSelector__00382ad8,
                                     PTR_s_onButtonPressed__00382720), (IVar18 & 0xff) != 0)) {
            _objc_msgSend(*(ID *)(param_1 + iVar24),puVar6,*(undefined4 *)(param_1 + bid));
          }
        }
      }
      else {
        uVar29 = CONCAT44((int)((ulonglong)uVar29 >> 0x20),(float)((double)fVar20 - dVar35));
        puVar16 = (undefined4 *)(*(int *)(param_1 + iVar27) + iVar25);
        uVar30 = CONCAT44(extraout_s5_00,*puVar16);
        FloatVectorSub(uVar30,uVar29,2,0x20);
        uVar29 = FloatVectorAdd(uVar29,uVar30,2);
        *puVar16 = (int)uVar29;
        if (bVar5 == 0) {
          pdVar21 = (double *)&DAT_00085900;
          if (bVar2 != 0 || bVar1 != 0) {
            pdVar21 = (double *)&DAT_00085908;
          }
          dVar35 = *pdVar21;
        }
        else {
          dVar35 = DAT_000858f8;
        }
        if (dVar35 <= (double)*(float *)(*(int *)(param_1 + iVar27) + iVar25)) {
          if (bVar5 == 0) {
            pdVar21 = (double *)&DAT_00085900;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar21 = (double *)&DAT_00085908;
            }
            dVar35 = *pdVar21;
          }
          else {
            dVar35 = DAT_000858f8;
          }
        }
        else {
          dVar35 = (double)*(float *)(*(int *)puVar10 + *(int *)(param_1 + iVar27));
        }
        uVar29 = FloatVectorMult(CONCAT44((int)((ulonglong)uVar29 >> 0x20),*(undefined4 *)puVar7),
                                 0xc0000000c0000000,2,0x20);
        if (bVar2 == 0) {
          dVar34 = 15.0;
          if (bVar1 != 0) {
            dVar34 = 30.0;
          }
          dVar34 = (double)((float)uVar29 / 3.0) + dVar34;
        }
        else {
          uVar30 = FloatVectorMult(uVar29,0x3e8000003e800000,2,0x20);
          if (bVar5 == 0) {
            dVar34 = 30.0;
            if (bVar1 != 0 || bVar2 != 0) {
              dVar34 = dVar33;
            }
          }
          else {
            dVar34 = DAT_000858d8;
          }
          dVar34 = (double)(float)uVar30 - dVar34;
        }
        dVar34 = (double)_floor(SUB84(dVar34,0),(int)((ulonglong)dVar34 >> 0x20));
        if (dVar35 <= dVar34) {
          if (bVar2 == 0) {
            dVar35 = 15.0;
            if (bVar1 != 0) {
              dVar35 = 30.0;
            }
            dVar35 = (double)((float)uVar29 / 3.0) + dVar35;
          }
          else {
            uVar29 = FloatVectorMult(uVar29,0x3e8000003e800000,2,0x20);
            if (bVar5 == 0) {
              dVar35 = 30.0;
              if (bVar1 != 0 || bVar2 != 0) {
                dVar35 = dVar33;
              }
            }
            else {
              dVar35 = DAT_000858d8;
            }
            dVar35 = (double)(float)uVar29 - dVar35;
          }
          iVar24 = *(int *)(param_1 + *(int *)puVar9);
          iVar25 = *(int *)puVar10;
          dVar33 = (double)_floor(SUB84(dVar35,0),(int)((ulonglong)dVar35 >> 0x20));
        }
        else {
          iVar24 = *(int *)(param_1 + iVar27);
          dVar34 = (double)*(float *)(iVar24 + iVar25);
          dVar35 = DAT_000858f8;
          if (bVar5 == 0) {
            pdVar21 = (double *)&DAT_00085900;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar21 = (double *)&DAT_00085908;
            }
            dVar35 = *pdVar21;
          }
          dVar33 = DAT_000858f8;
          if (dVar34 < dVar35) {
            dVar33 = dVar34;
          }
          if ((dVar35 <= dVar34) && (bVar5 == 0)) {
            pdVar21 = (double *)&DAT_00085900;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar21 = (double *)&DAT_00085908;
            }
            dVar33 = *pdVar21;
          }
        }
        *(float *)(iVar24 + iVar25) = (float)dVar33;
      }
    }
  }
  return;
}



// ===== -[BungeeDrawer onTouchDownX:Y:] @ 0x85919 =====

/* Function Stack Size: 0x10 bytes */

bool BungeeDrawer::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  byte bVar1;
  byte bVar2;
  float fVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  bool bVar7;
  int iVar8;
  undefined4 uVar9;
  float in_r2;
  double *pdVar10;
  undefined4 *puVar11;
  float in_r3;
  float *pfVar12;
  bool bVar13;
  undefined4 extraout_s1;
  undefined8 uVar14;
  undefined8 extraout_d0;
  undefined4 extraout_s3;
  undefined8 uVar15;
  undefined4 extraout_s5;
  undefined8 uVar16;
  undefined4 extraout_s7;
  undefined8 uVar17;
  ID local_38;
  undefined *local_34;
  
  local_34 = PTR_BungeeDrawer_003889ec;
  local_38 = param_1;
  bVar7 = BaseElement::onTouchDownX_Y_((ID)&local_38,PTR_s_onTouchDownX_Y__00382440,param_3,param_4)
  ;
  iVar8 = bungee;
  puVar5 = PTR_pos_00320bdc;
  puVar4 = PTR_tail_00320b2c;
  bVar1 = *PTR_DAT_00320944;
  pfVar12 = (float *)(*(int *)(*(int *)(param_1 + bungee) + *(int *)PTR_tail_00320b2c) +
                     *(int *)PTR_pos_00320bdc);
  bVar2 = *PTR_DAT_00320914;
  if ((bVar1 & bVar2) == 0) {
    bVar13 = bVar1 != 0 || bVar2 != 0;
    pdVar10 = (double *)&DAT_00085b08;
    if (bVar13) {
      pdVar10 = (double *)&DAT_00085b10;
    }
    fVar3 = 15.0;
    if (bVar13) {
      fVar3 = 30.0;
    }
    puVar11 = &DAT_00085b24;
    if (bVar1 != 0 || bVar2 != 0) {
      puVar11 = &DAT_00085b28;
    }
    uVar15 = CONCAT44(extraout_s3,(float)((double)*pfVar12 - *pdVar10));
    uVar14 = CONCAT44(extraout_s1,pfVar12[1] - fVar3);
    uVar9 = *puVar11;
  }
  else {
    uVar15 = FloatVectorAdd(CONCAT44(extraout_s1,*pfVar12),CONCAT44(extraout_s3,DAT_00085b18),2);
    uVar14 = FloatVectorAdd(CONCAT44(extraout_s1,pfVar12[1]),CONCAT44(extraout_s7,DAT_00085b1c),2);
    uVar9 = DAT_00085b20;
  }
  uVar17 = FloatVectorAdd(uVar15,CONCAT44(extraout_s5,uVar9),2);
  uVar16 = FloatVectorAdd(uVar14,CONCAT44(extraout_s5,uVar9),2);
  if ((in_r3 < (float)uVar16) &&
     (((float)uVar15 <= in_r2 && in_r2 < (float)uVar17) && (float)uVar14 <= in_r3)) {
    _objc_msgSend(*(ID *)(param_1 + fadeElement),PTR_s_setEnabled__0038225c,1);
    *(undefined1 *)(param_1 + down) = 1;
    pfVar12 = (float *)(dragStart + param_1);
    *pfVar12 = in_r2;
    pfVar12[1] = in_r3;
    iVar6 = tailStart;
    iVar8 = *(int *)(*(int *)(param_1 + iVar8) + *(int *)puVar4);
    uVar9 = *(undefined4 *)(iVar8 + *(int *)puVar5 + 4);
    *(undefined4 *)(param_1 + tailStart) = *(undefined4 *)(iVar8 + *(int *)puVar5);
    *(undefined4 *)(iVar6 + param_1 + 4) = uVar9;
    onTouchMoveX_Y_(param_1,PTR_s_onTouchMoveX_Y__00382448,(float)extraout_d0,
                    (float)((ulonglong)extraout_d0 >> 0x20));
    bVar7 = 1;
  }
  return bVar7;
}



// ===== -[BungeeDrawer onTouchUpX:Y:] @ 0x85b2d =====

/* Function Stack Size: 0x10 bytes */

bool BungeeDrawer::onTouchUpX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined *op;
  int iVar1;
  bool bVar2;
  ID IVar3;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_BungeeDrawer_003889ec;
  local_1c = param_1;
  bVar2 = BaseElement::onTouchUpX_Y_((ID)&local_1c,PTR_s_onTouchUpX_Y__00382444,param_3,param_4);
  if (*(char *)(param_1 + down) != '\0') {
    *(undefined1 *)(param_1 + down) = 0;
    iVar1 = delegate;
    op = PTR_s_onButtonPressed__00382720;
    if (*(ID *)(param_1 + delegate) != 0) {
      IVar3 = _objc_msgSend(*(ID *)(param_1 + delegate),PTR_s_respondsToSelector__00382ad8,
                            PTR_s_onButtonPressed__00382720);
      if ((IVar3 & 0xff) != 0) {
        _objc_msgSend(*(ID *)(param_1 + iVar1),op,*(undefined4 *)(param_1 + bid));
      }
    }
    bVar2 = 1;
  }
  return bVar2;
}



// ===== -[BungeeDrawer onTouchMoveX:Y:] @ 0x85bbd =====

/* Function Stack Size: 0x10 bytes */

bool BungeeDrawer::onTouchMoveX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined4 in_r2;
  undefined4 *puVar4;
  float in_r3;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined8 uVar8;
  undefined4 extraout_s7;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_BungeeDrawer_003889ec;
  local_1c = param_1;
  bVar3 = BaseElement::onTouchMoveX_Y_((ID)&local_1c,PTR_s_onTouchMoveX_Y__00382448,param_3,param_4)
  ;
  iVar2 = tailStart;
  iVar1 = tailPos;
  if (*(char *)(param_1 + down) != '\0') {
    uVar8 = 0x3f8000003f800000;
    puVar4 = (undefined4 *)(param_1 + dragStart);
    uVar9 = FloatVectorMult(CONCAT44(extraout_s7,*(undefined4 *)PTR_DAT_00320924),0x3f0000003f000000
                            ,2,0x20);
    uVar10 = FloatVectorSub(CONCAT44(in_r2,in_r2),
                            CONCAT44(*(undefined4 *)(param_1 + dragStart),
                                     *(undefined4 *)(param_1 + dragStart)),2,0x20);
    iVar5 = param_1 + tailStart;
    uVar11 = FloatVectorSub(CONCAT44(in_r3,in_r3),CONCAT44(puVar4[1],puVar4[1]),2,0x20);
    if ((float)uVar9 < in_r3) {
      uVar8 = CONCAT44(0x3f800000,DAT_00085cb0);
    }
    uVar6 = *(undefined4 *)(iVar5 + 4);
    uVar9 = FloatVectorMult(uVar8,uVar10,2,0x20);
    uVar10 = FloatVectorMult(uVar8,uVar11,2,0x20);
    puVar7 = (undefined4 *)(param_1 + tailPos);
    uVar8 = FloatVectorAdd(uVar9,CONCAT44(*(undefined4 *)(param_1 + tailStart),
                                          *(undefined4 *)(param_1 + tailStart)),2);
    uVar9 = FloatVectorAdd(uVar10,CONCAT44(uVar6,uVar6),2);
    *puVar7 = (int)uVar8;
    puVar7[1] = (int)uVar9;
    *puVar4 = in_r2;
    puVar4[1] = in_r3;
    uVar6 = puVar7[1];
    *(undefined4 *)(param_1 + iVar2) = *(undefined4 *)(param_1 + iVar1);
    *(undefined4 *)(iVar5 + 4) = uVar6;
  }
  return bVar3;
}



// ===== -[BungeeDrawer dealloc] @ 0x85cb5 =====

/* Function Stack Size: 0x8 bytes */

void BungeeDrawer::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setBungee_(param_1,PTR_s_setBungee__00383604,0);
  local_10 = PTR_BungeeDrawer_003889ec;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[BungeeDrawer bungee] @ 0x85cf9 =====

/* Function Stack Size: 0x8 bytes */

ID BungeeDrawer::bungee(ID param_1,SEL param_2)

{
  ID IVar1;
  
                    /* WARNING: Could not recover jumptable at 0x002876aa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_002876ac + DAT_002876ac))(param_1,param_2,bungee,1);
  return IVar1;
}



// ===== -[BungeeDrawer setBungee:] @ 0x85d0d =====

/* Function Stack Size: 0xc bytes */

void BungeeDrawer::setBungee_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x002876b6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876b8 + DAT_002876b8))(param_1,param_2,param_3,bungee);
  return;
}



