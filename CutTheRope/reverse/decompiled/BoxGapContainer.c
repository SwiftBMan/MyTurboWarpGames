// Cut the Rope 2.6 (iOS) -[ BoxGapContainer ] decompiled by Ghidra

// ===== -[BoxGapContainer canCatchCandy:] @ 0xdf0f5 =====

/* Function Stack Size: 0xc bytes */

bool BoxGapContainer::canCatchCandy_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = currentActiveGap;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + currentActiveGap),PTR_s_isActive_00382ab4);
  if (IVar2 == 1) {
    IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_canCatchCandy__00382bbc,param_3);
    return IVar2;
  }
  return 0;
}



// ===== -[BoxGapContainer catchCandy:] @ 0xdf139 =====

/* Function Stack Size: 0xc bytes */

void BoxGapContainer::catchCandy_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + currentActiveGap),PTR_s_catchCandy__00382bc0);
  return;
}



// ===== -[BoxGapContainer isHoldingCandy] @ 0xdf159 =====

/* Function Stack Size: 0x8 bytes */

bool BoxGapContainer::isHoldingCandy(ID param_1,SEL param_2)

{
  bool bVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  bVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + currentActiveGap),PTR_s_isHoldingCandy_00382b00);
  return bVar1;
}



// ===== -[BoxGapContainer releaseCandy] @ 0xdf179 =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::releaseCandy(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = currentActiveGap;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + currentActiveGap),PTR_s_isHoldingCandy_00382b00);
  if (IVar2 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (*(undefined4 *)(param_1 + iVar1),PTR_s_releaseCandy_00382ba4);
    return;
  }
  return;
}



// ===== -[BoxGapContainer levelWon] @ 0xdf1b9 =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::levelWon(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + mouseDisabled) = 1;
  return;
}



// ===== -[BoxGapContainer init] @ 0xdf1cd =====

/* Function Stack Size: 0x8 bytes */

ID BoxGapContainer::init(ID param_1,SEL param_2)

{
  ID IVar1;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_BoxGapContainer_00388ba0;
  local_10 = param_1;
  IVar1 = BaseElement::init((ID)&local_10,PTR_s_init_00382150);
  if (IVar1 != 0) {
    *(undefined4 *)(IVar1 + currentActiveGap) = 0;
    *(undefined4 *)(IVar1 + currentActiveGapIndex) = 0xffffffff;
    *(undefined4 *)(IVar1 + currentMouseAnimation) = 0xffffffff;
    *(undefined1 *)(IVar1 + mouseDisabled) = 0;
  }
  return IVar1;
}



// ===== -[BoxGapContainer addChild:withID:] @ 0xdf23d =====

/* Function Stack Size: 0x10 bytes */

void BoxGapContainer::addChild_withID_(ID param_1,SEL param_2,ID param_3,int param_4)

{
  Animation AVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  int iVar4;
  int iVar5;
  ID IVar6;
  Animation *this;
  undefined4 uVar7;
  float extraout_s0;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_BoxGapContainer_00388ba0;
  local_28 = param_1;
  BaseElement::addChild_withID_((ID)&local_28,PTR_s_addChild_withID__00382568,param_3,param_4);
  _objc_msgSend(param_3,PTR_s_setDelegate__00382240,param_1);
  iVar4 = currentActiveGapIndex;
  if (param_4 == 1) {
    *(undefined4 *)(param_1 + currentActiveGapIndex) = 1;
    puVar2 = PTR_s_createWithResID__0038229c;
    IVar6 = Image::createWithResID_
                      ((ID)PTR_GameObject_00388014,PTR_s_createWithResID__0038229c,0xb2);
    iVar5 = gapMouse;
    *(ID *)(param_1 + gapMouse) = IVar6;
    _objc_msgSend(IVar6,PTR_s_retain_00382158);
    puVar3 = PTR_s_doRestoreCutTransparency_0038262c;
    _objc_msgSend(*(ID *)(param_1 + iVar5),PTR_s_doRestoreCutTransparency_0038262c);
    op = PTR_s_addAnimationWithID_Delay_Loop_Co_003829e0;
    _objc_msgSend(*(ID *)(param_1 + iVar5),PTR_s_addAnimationWithID_Delay_Loop_Co_003829e0,0,
                  0x3d4ccccd,0,4,1,2,3,0xe);
    _objc_msgSend(*(ID *)(param_1 + iVar5),op,4,0x3d4ccccd,0,4,0xe,0xf,0x10,0x12);
    _objc_msgSend(*(ID *)(param_1 + iVar5),op,1,0x3d4ccccd,0,4,0x11,0x13,0x15,0x18);
    _objc_msgSend(*(ID *)(param_1 + iVar5),op,5,0x3d4ccccd,0,4,0x18,0x1a,0x1c,0x12);
    _objc_msgSend(*(ID *)(param_1 + iVar5),op,2,0x3d4ccccd,0,1,4);
    this = (Animation *)Image::createWithResID_((ID)PTR_Animation_00388018,puVar2,0xb2);
    Image::doRestoreCutTransparency((ID)this,puVar3);
    AVar1 = (Animation)*PTR_DAT_00320938;
    this[*(int *)PTR_parentAnchor_00320954] = AVar1;
    this[*(int *)PTR_anchor_00320948] = AVar1;
    Animation::addAnimationWithID_Delay_Loop_First_Last_
              (this,(ID)PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc,(SEL)0x0,0x3d4ccccd,
               extraout_s0,0,5,0xd);
    _objc_msgSend(*(ID *)(param_1 + iVar5),PTR_s_addChild__00382194,this);
    _objc_msgSend(*(ID *)(param_1 + iVar5),op,3,0x3d4ccccd,0,1,0x18);
    uVar7 = *(undefined4 *)(param_1 + iVar5);
    IVar6 = _objc_msgSend(param_3,PTR_s_candyPoint_00384434);
    _objc_msgSend(param_3,PTR_s_makeActiveWithMouse_candyPoint__00384438,uVar7,IVar6);
    *(ID *)(param_1 + currentActiveGap) = param_3;
    *(undefined4 *)(param_1 + iVar4) = 1;
  }
  return;
}



// ===== -[BoxGapContainer onTouchDownX:Y:] @ 0xdf4a9 =====

/* Function Stack Size: 0x10 bytes */

bool BoxGapContainer::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  int iVar1;
  ID IVar2;
  bool bVar3;
  
  iVar1 = currentActiveGap;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + currentActiveGap),PTR_s_isActive_00382ab4);
  if (((IVar2 == 1) &&
      (IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_isHoldingCandy_00382b00), IVar2 == 1))
     && (IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_onTouchDownX_Y__00382440), IVar2 == 1)
     ) {
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_releaseCandy_00382ba4);
    bVar3 = 1;
  }
  else {
    bVar3 = 0;
  }
  return bVar3;
}



// ===== -[BoxGapContainer dealloc] @ 0xdf529 =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + gapMouse),PTR_s_release_00382168);
  local_10 = PTR_BoxGapContainer_00388ba0;
  local_14 = param_1;
  BaseElement::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[BoxGapContainer gapBecameActive] @ 0xdf575 =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::gapBecameActive(ID param_1,SEL param_2)

{
  return;
}



// ===== -[BoxGapContainer gapBecameInactive] @ 0xdf579 =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::gapBecameInactive(ID param_1,SEL param_2)

{
  return;
}



// ===== -[BoxGapContainer gapEndedDissapear] @ 0xdf57d =====

/* Function Stack Size: 0x8 bytes */

void BoxGapContainer::gapEndedDissapear(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID self;
  undefined4 uVar4;
  int iVar5;
  
  iVar2 = currentActiveGapIndex;
  puVar1 = PTR_s_getChild__003822bc;
  if (*(char *)(param_1 + mouseDisabled) == '\0') {
    IVar3 = BaseElement::getChild_
                      (param_1,PTR_s_getChild__003822bc,*(int *)(param_1 + currentActiveGapIndex));
    iVar5 = *(int *)(param_1 + iVar2) + 1;
    if (*(int *)(*(ID *)(param_1 + *(int *)PTR_childs_00320ed8) + *(int *)PTR_highestIndex_00320f1c)
        < (int)iVar5) {
      iVar5 = 1;
    }
    self = _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_childs_00320ed8),
                         PTR_s_objectAtIndex__00382410,iVar5);
    uVar4 = *(undefined4 *)(param_1 + gapMouse);
    IVar3 = _objc_msgSend(IVar3,PTR_s_candyPoint_00384434);
    _objc_msgSend(self,PTR_s_makeActiveWithMouse_candyPoint__00384438,uVar4,IVar3);
    *(int *)(param_1 + iVar2) = iVar5;
    IVar3 = BaseElement::getChild_(param_1,puVar1,iVar5);
    *(ID *)(param_1 + currentActiveGap) = IVar3;
  }
  return;
}



