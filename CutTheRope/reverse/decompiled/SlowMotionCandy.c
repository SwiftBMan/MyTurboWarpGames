// Cut the Rope 2.6 (iOS) -[ SlowMotionCandy ] decompiled by Ghidra

// ===== -[SlowMotionCandy init] @ 0xa91b1 =====

/* Function Stack Size: 0x8 bytes */

ID SlowMotionCandy::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID self;
  ID IVar3;
  ID IVar4;
  int iVar5;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_SlowMotionCandy_00388ab8;
  local_28 = param_1;
  self = BaseElement::init((ID)&local_28,PTR_s_init_00382150);
  if (self != 0) {
    IVar3 = _objc_msgSend(self,PTR_s_createCandy_00383ad0);
    _objc_msgSend(self,PTR_s_setCandy__00383ad4,IVar3);
    iVar5 = 5;
    IVar3 = NSMutableArray::arrayWithCapacity_
                      ((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,
                       PTR_s_arrayWithCapacity__00383ad8,5);
    _objc_msgSend(self,PTR_s_setTail__00383adc,IVar3);
    _objc_msgSend(self,PTR_s_setHeadIndex__00383ae0,0);
    puVar2 = PTR__OBJC_CLASS___NSArray_00387fd8;
    puVar1 = PTR_s_numberWithInt__00382480;
    IVar3 = NSNumber::numberWithInt_
                      ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,
                       0xffffffff);
    IVar4 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,0xffffffff);
    IVar3 = NSArray::arrayWithObjects_((ID)puVar2,PTR_s_arrayWithObjects__00383200,IVar3,IVar4,0);
    puVar2 = PTR_s_tail_00383ae4;
    puVar1 = PTR_s_addObject__00382160;
    do {
      IVar4 = _objc_msgSend(self,puVar2);
      _objc_msgSend(IVar4,puVar1,IVar3);
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    _objc_msgSend(self,PTR_s_setFrameNo__00383ae8,0);
    *(undefined1 *)(self + *(int *)PTR_visible_003209d4) = 0;
  }
  return self;
}



// ===== -[SlowMotionCandy dealloc] @ 0xa9311 =====

/* Function Stack Size: 0x8 bytes */

void SlowMotionCandy::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setTail_(param_1,PTR_s_setTail__00383adc,0);
  setCandy_(param_1,PTR_s_setCandy__00383ad4,0);
  local_10 = PTR_SlowMotionCandy_00388ab8;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[SlowMotionCandy createCandy] @ 0xa9369 =====

/* Function Stack Size: 0x8 bytes */

ID SlowMotionCandy::createCandy(ID param_1,SEL param_2)

{
  undefined1 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  ID IVar8;
  int iVar9;
  ID IVar10;
  
  puVar2 = PTR_s_createWithResID_Quad__00382348;
  IVar4 = Image::createWithResID_Quad_
                    ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xdb,0);
  puVar3 = PTR_s_doRestoreCutTransparency_0038262c;
  Image::doRestoreCutTransparency(IVar4,PTR_s_doRestoreCutTransparency_0038262c);
  uVar1 = *PTR_DAT_00320938;
  iVar5 = *(int *)PTR_anchor_00320948;
  *(undefined1 *)(IVar4 + iVar5) = uVar1;
  *(undefined1 *)(IVar4 + *(int *)PTR_passTransformationsToChilds_003209bc) = 0;
  iVar6 = *(int *)PTR_scaleY_0032095c;
  *(undefined4 *)(IVar4 + iVar6) = 0x3f35c28f;
  iVar7 = *(int *)PTR_scaleX_00320958;
  *(undefined4 *)(IVar4 + iVar7) = 0x3f35c28f;
  IVar8 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xdb,1);
  iVar9 = *(int *)PTR_parentAnchor_00320954;
  *(undefined1 *)(IVar8 + iVar9) = uVar1;
  *(undefined1 *)(IVar8 + iVar5) = uVar1;
  *(undefined4 *)(IVar8 + iVar6) = 0x3f35c28f;
  *(undefined4 *)(IVar8 + iVar7) = 0x3f35c28f;
  Image::doRestoreCutTransparency(IVar8,puVar3);
  IVar10 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar2,0xdb,2);
  *(undefined1 *)(IVar10 + iVar9) = uVar1;
  *(undefined1 *)(IVar10 + iVar5) = uVar1;
  *(undefined4 *)(IVar10 + iVar6) = 0x3f35c28f;
  *(undefined4 *)(IVar10 + iVar7) = 0x3f35c28f;
  Image::doRestoreCutTransparency(IVar10,puVar3);
  puVar2 = PTR_s_addChild__00382194;
  BaseElement::addChild_(IVar4,PTR_s_addChild__00382194,IVar8);
  BaseElement::addChild_(IVar4,puVar2,IVar10);
  puVar2 = PTR_y_00320968;
  *(undefined4 *)(IVar4 + *(int *)PTR_x_00320964) = 0x42c80000;
  *(undefined4 *)(IVar4 + *(int *)puVar2) = 0x42c80000;
  return IVar4;
}



// ===== -[SlowMotionCandy pushNewPosition:] @ 0xa94ed =====

/* Function Stack Size: 0x10 bytes */

void __thiscall
SlowMotionCandy::pushNewPosition_(SlowMotionCandy *this,ID param_1,SEL param_2,Vector param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  ID IVar5;
  undefined4 in_r3;
  undefined8 uVar6;
  
  puVar1 = PTR_s_frameNo_00383aec;
  if (this[*(int *)PTR_visible_003209d4] != (SlowMotionCandy)0x0) {
    iVar3 = frameNo((ID)this,PTR_s_frameNo_00383aec);
    puVar2 = PTR_s_setFrameNo__00383ae8;
    setFrameNo_((ID)this,PTR_s_setFrameNo__00383ae8,iVar3 + 1);
    iVar3 = frameNo((ID)this,puVar1);
    if (4 < (int)iVar3) {
      setFrameNo_((ID)this,puVar2,0);
      puVar2 = PTR__OBJC_CLASS___NSArray_00387fd8;
      puVar1 = PTR_s_numberWithInt__00382480;
      uVar6 = FPToFixed(CONCAT44(param_2,param_2),0,0,3,0x20);
      IVar4 = NSNumber::numberWithInt_
                        ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,
                         (int)uVar6);
      uVar6 = FPToFixed(CONCAT44(in_r3,in_r3),0,0,3,0x20);
      IVar5 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,(int)uVar6);
      IVar4 = NSArray::arrayWithObjects_((ID)puVar2,PTR_s_arrayWithObjects__00383200,IVar4,IVar5,0);
      puVar1 = PTR_s_headIndex_00383af0;
      iVar3 = headIndex((ID)this,PTR_s_headIndex_00383af0);
      setHeadIndex_((ID)this,PTR_s_setHeadIndex__00383ae0,(int)(iVar3 + 1) % 5);
      IVar5 = tail((ID)this,PTR_s_tail_00383ae4);
      iVar3 = headIndex((ID)this,puVar1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))
                (IVar5,PTR_s_replaceObjectAtIndex_withObject__003833a8,iVar3,IVar4);
      return;
    }
  }
  return;
}



// ===== -[SlowMotionCandy resetTail] @ 0xa9641 =====

/* Function Stack Size: 0x8 bytes */

void SlowMotionCandy::resetTail(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  
  puVar2 = PTR__OBJC_CLASS___NSArray_00387fd8;
  puVar1 = PTR_s_numberWithInt__00382480;
  IVar3 = NSNumber::numberWithInt_
                    ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,
                     0xffffffff);
  IVar4 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,puVar1,0xffffffff);
  iVar5 = 0;
  IVar3 = NSArray::arrayWithObjects_((ID)puVar2,PTR_s_arrayWithObjects__00383200,IVar3,IVar4,0);
  puVar2 = PTR_s_tail_00383ae4;
  puVar1 = PTR_s_replaceObjectAtIndex_withObject__003833a8;
  do {
    IVar4 = tail(param_1,puVar2);
    _objc_msgSend(IVar4,puVar1,iVar5,IVar3);
    iVar5 = iVar5 + 1;
  } while (iVar5 != 5);
  return;
}



// ===== -[SlowMotionCandy draw] @ 0xa96e1 =====

/* WARNING: Restarted to delay deadcode elimination for space: register */
/* Function Stack Size: 0x8 bytes */

void SlowMotionCandy::draw(ID param_1,SEL param_2)

{
  double dVar1;
  undefined *op;
  undefined *puVar2;
  undefined *op_00;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ID IVar10;
  ID IVar11;
  ID IVar12;
  int iVar13;
  float fVar14;
  undefined8 uVar15;
  
  puVar5 = PTR_s_candy_00383af4;
  puVar4 = PTR_s_headIndex_00383af0;
  puVar3 = PTR_s_tail_00383ae4;
  op_00 = PTR_s_objectAtIndex__00382410;
  puVar2 = PTR_s_draw_003821dc;
  op = PTR_s_intValue_00382180;
  dVar1 = DAT_000a98b8;
  if (*(char *)(param_1 + *(int *)PTR_visible_003209d4) != '\0') {
    iVar13 = 0;
    iVar6 = *(int *)PTR_color_003209b4;
    iVar7 = *(int *)PTR_y_00320968;
    iVar8 = *(int *)PTR_x_00320964;
    do {
      iVar9 = headIndex(param_1,puVar4);
      IVar10 = tail(param_1,puVar3);
      IVar10 = _objc_msgSend(IVar10,op_00,(int)(iVar9 + iVar13 + 1) % 5);
      IVar11 = _objc_msgSend(IVar10,op_00,0);
      IVar10 = _objc_msgSend(IVar10,op_00,1);
      IVar12 = _objc_msgSend(IVar11,op);
      if (IVar12 != 0xffffffff) {
        IVar12 = _objc_msgSend(IVar10,op);
        if (IVar12 != 0xffffffff) {
          IVar11 = _objc_msgSend(IVar11,op);
          uVar15 = FixedToFP(CONCAT44(IVar11,IVar11),0,0,0,0x20);
          IVar11 = candy(param_1,puVar5);
          *(int *)(IVar11 + iVar8) = (int)uVar15;
          IVar10 = _objc_msgSend(IVar10,op);
          uVar15 = FixedToFP(CONCAT44(iVar13,iVar13),0,0,0,0x20);
          fVar14 = (float)(((double)(float)uVar15 * dVar1) / 5.0);
          uVar15 = FixedToFP(CONCAT44(IVar10,IVar10),0,0,0,0x20);
          IVar10 = candy(param_1,puVar5);
          *(int *)(IVar10 + iVar7) = (int)uVar15;
          IVar10 = candy(param_1,puVar5);
          uVar15 = CONCAT44(fVar14,fVar14);
          *(undefined8 *)(IVar10 + iVar6) = uVar15;
          ((undefined8 *)(IVar10 + iVar6))[1] = uVar15;
          IVar10 = candy(param_1,puVar5);
          draw(IVar10,puVar2);
        }
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 != 5);
  }
  return;
}



// ===== -[SlowMotionCandy tail] @ 0xa98c1 =====

/* Function Stack Size: 0x8 bytes */

ID SlowMotionCandy::tail(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _tail);
}



// ===== -[SlowMotionCandy setTail:] @ 0xa98d1 =====

/* Function Stack Size: 0xc bytes */

void SlowMotionCandy::setTail_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_tail);
  return;
}



// ===== -[SlowMotionCandy headIndex] @ 0xa98e1 =====

/* Function Stack Size: 0x8 bytes */

int SlowMotionCandy::headIndex(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _headIndex);
}



// ===== -[SlowMotionCandy setHeadIndex:] @ 0xa98f1 =====

/* Function Stack Size: 0xc bytes */

void SlowMotionCandy::setHeadIndex_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _headIndex) = param_3;
  return;
}



// ===== -[SlowMotionCandy candy] @ 0xa9901 =====

/* Function Stack Size: 0x8 bytes */

ID SlowMotionCandy::candy(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _candy);
}



// ===== -[SlowMotionCandy setCandy:] @ 0xa9911 =====

/* Function Stack Size: 0xc bytes */

void SlowMotionCandy::setCandy_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_candy);
  return;
}



// ===== -[SlowMotionCandy frameNo] @ 0xa9921 =====

/* Function Stack Size: 0x8 bytes */

int SlowMotionCandy::frameNo(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _frameNo);
}



// ===== -[SlowMotionCandy setFrameNo:] @ 0xa9931 =====

/* Function Stack Size: 0xc bytes */

void SlowMotionCandy::setFrameNo_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _frameNo) = param_3;
  return;
}



