// Cut the Rope 2.6 (iOS) -[ MonsterSlot ] decompiled by Ghidra

// ===== -[MonsterSlot init] @ 0x443b5 =====

/* Function Stack Size: 0x8 bytes */

ID MonsterSlot::init(ID param_1,SEL param_2)

{
  ID IVar1;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_MonsterSlot_00388918;
  local_10 = param_1;
  IVar1 = BaseElement::init((ID)&local_10,PTR_s_init_00382150);
  if (IVar1 != 0) {
    *(undefined4 *)(IVar1 + scissorRange) = 0x42f00000;
  }
  return IVar1;
}



// ===== -[MonsterSlot draw] @ 0x443f9 =====

/* Function Stack Size: 0x8 bytes */

void MonsterSlot::draw(ID param_1,SEL param_2)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  float fVar4;
  float fVar5;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined8 uVar6;
  undefined4 extraout_s5;
  undefined8 unaff_d8;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined4 local_28;
  undefined4 local_24;
  
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  _glDisable(0xde1);
  iVar2 = *(int *)PTR_color_003209b4 + param_1;
  FUN_0009f158(*(undefined4 *)(param_1 + *(int *)PTR_drawX_00320ab8),
               *(undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc),
               *(undefined4 *)(param_1 + *(int *)PTR_width_00320960),
               *(undefined4 *)(param_1 + *(int *)PTR_height_0032094c),
               *(undefined4 *)(param_1 + *(int *)PTR_color_003209b4),*(undefined4 *)(iVar2 + 4),
               *(undefined4 *)(iVar2 + 8),*(undefined4 *)(iVar2 + 0xc));
  _glEnable(0xde1);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  if (*(ID *)(param_1 + c) == 0) {
    uVar6 = 0;
    local_24 = 0;
    local_28 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_28,*(ID *)(param_1 + c),PTR_s_getScroll_00382d58);
    uVar6 = CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),local_28);
  }
  pfVar1 = (float *)(param_1 + s);
  if (*pfVar1 <= (float)uVar6) {
    pfVar3 = (float *)(param_1 + e);
    if ((float)uVar6 < *pfVar3) {
      _glEnable(0xc11);
      uVar8 = FloatVectorAdd(CONCAT44(extraout_s5,*pfVar1),CONCAT44(extraout_s3,*pfVar3),2);
      uVar7 = FloatVectorMult(uVar8,0xbf000000bf000000,2,0x20);
      fVar4 = *(float *)(scissorRange + param_1);
      uVar8 = CONCAT44(extraout_s1,fVar4);
      uVar6 = FloatVectorAdd(uVar6,uVar7,2);
      if (*PTR_DAT_00320914 == '\0') {
        uVar8 = FloatVectorAdd(uVar8,0xc1200000c1200000,2);
        fVar5 = (float)uVar8;
      }
      else {
        fVar4 = fVar4 + fVar4;
        uVar8 = FloatVectorAdd(uVar8,0xc1200000c1200000,2);
        fVar5 = (float)uVar8 + (float)uVar8;
      }
      FUN_0009fb94(fVar4 - (float)uVar6,0,fVar5,*(undefined4 *)PTR_DAT_00320924);
      BaseElement::postDraw(param_1,PTR_s_postDraw_00382ca0);
      _glDisable(0xc11);
    }
  }
  return;
}



