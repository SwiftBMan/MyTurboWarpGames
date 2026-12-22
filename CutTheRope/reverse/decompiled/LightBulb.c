// Cut the Rope 2.6 (iOS) -[ LightBulb ] decompiled by Ghidra

// ===== -[LightBulb dealloc] @ 0xc68d9 =====

/* Function Stack Size: 0x8 bytes */

void LightBulb::dealloc(ID param_1,SEL param_2)

{
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_LightBulb_00388b14;
  local_10 = param_1;
  BindableGameObject::dealloc((ID)&local_10,PTR_s_dealloc_00382188);
  return;
}



// ===== -[LightBulb init] @ 0xc6905 =====

/* Function Stack Size: 0x8 bytes */

ID LightBulb::init(ID param_1,SEL param_2)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  ID IVar9;
  ID IVar10;
  undefined8 *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  float extraout_s0;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_LightBulb_00388b14;
  local_28 = param_1;
  IVar9 = BindableGameObject::init((ID)&local_28,PTR_s_init_00382150);
  puVar3 = PTR_DAT_00320944;
  puVar2 = PTR_DAT_00320914;
  if (IVar9 != 0) {
    *(undefined4 *)(IVar9 + litRadius) = 0x42480000;
    puVar6 = PTR_DAT_003209a8;
    puVar5 = PTR_DAT_00320980;
    puVar4 = PTR_anchor_00320948;
    if ((*puVar3 & *puVar2) == 0) {
      uVar15 = 0x41880000;
      if (*puVar3 != 0 || *puVar2 != 0) {
        uVar15 = DAT_000c6bbc;
      }
    }
    else {
      uVar15 = DAT_000c6bb8;
    }
    *(undefined4 *)(selfRadius + IVar9) = uVar15;
    iVar13 = *(int *)puVar4;
    *(byte *)(IVar9 + iVar13) = (byte)*(undefined4 *)puVar6 | (byte)*(undefined4 *)puVar5;
    puVar3 = PTR_s_createWithResID_Quad__00382348;
    IVar10 = Image::createWithResID_Quad_
                       ((ID)PTR_GameObject_00388014,PTR_s_createWithResID_Quad__00382348,0xb3,0);
    iVar7 = light;
    *(ID *)(IVar9 + light) = IVar10;
    iVar14 = *(int *)PTR_DAT_00320938;
    BaseElement::setAnchors_(IVar10,PTR_s_setAnchors__00382d94,iVar14);
    iVar12 = *(int *)PTR_blendingMode_003209b0;
    *(undefined4 *)(*(int *)(IVar9 + iVar7) + iVar12) = 2;
    uVar1 = DAT_00317388;
    puVar11 = (undefined8 *)(*(int *)PTR_color_003209b4 + *(int *)(IVar9 + iVar7));
    *puVar11 = DAT_00317380;
    puVar11[1] = uVar1;
    _objc_msgSend(*(ID *)(IVar9 + iVar7),PTR_s_setScale__003824c8,0x4009999a);
    puVar2 = PTR_s_addChild__00382194;
    BaseElement::addChild_(IVar9,PTR_s_addChild__00382194,*(ID *)(IVar9 + iVar7));
    IVar10 = Image::createWithResID_Quad_((ID)PTR_GameObject_00388014,puVar3,0xb3,1);
    iVar7 = bottle;
    *(ID *)(IVar9 + bottle) = IVar10;
    FUN_00072228(IVar10,0xb3,0,iVar14,1,iVar14,1);
    *(undefined4 *)(*(int *)(IVar9 + iVar7) + iVar12) = 1;
    BaseElement::addChild_(IVar9,puVar2,*(ID *)(IVar9 + iVar7));
    IVar10 = Image::createWithResID_Quad_((ID)PTR_GameObject_00388014,puVar3,0xb3,2);
    iVar8 = top;
    *(ID *)(IVar9 + top) = IVar10;
    FUN_00072228(IVar10,0xb3,1,iVar14,2,iVar14,1);
    *(undefined4 *)(*(int *)(IVar9 + iVar8) + iVar12) = 1;
    _objc_msgSend(*(ID *)(IVar9 + iVar7),puVar2,*(undefined4 *)(IVar9 + iVar8));
    IVar10 = Image::createWithResID_
                       ((ID)PTR_Animation_00388018,PTR_s_createWithResID__0038229c,0xb3);
    Image::doRestoreCutTransparency(IVar10,PTR_s_doRestoreCutTransparency_0038262c);
    Animation::addAnimationDelay_Loop_First_Last_
              (IVar10,PTR_s_addAnimationDelay_Loop_First_Las_00382a14,extraout_s0,0x3d4ccccd,1,3);
    BaseElement::playTimeline_(IVar10,PTR_s_playTimeline__00382318,0);
    *(char *)(IVar10 + *(int *)PTR_parentAnchor_00320954) = (char)iVar14;
    *(char *)(IVar10 + iVar13) = (char)iVar14;
    _objc_msgSend(*(ID *)(IVar9 + iVar7),puVar2,IVar10);
  }
  return IVar9;
}



// ===== -[LightBulb draw] @ 0xc6bc1 =====

/* Function Stack Size: 0x8 bytes */

void LightBulb::draw(ID param_1,SEL param_2)

{
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[LightBulb setLitRadius:] @ 0xc6bf1 =====

/* Function Stack Size: 0xc bytes */

void LightBulb::setLitRadius_(ID param_1,SEL param_2,float param_3)

{
  double *pdVar1;
  undefined4 in_r2;
  undefined4 in_s1;
  undefined8 uVar2;
  double dVar3;
  
  uVar2 = FloatVectorMult(CONCAT44(in_r2,in_r2),CONCAT44(in_s1,DAT_000c6c98),2,0x20);
  *(undefined4 *)(param_1 + litRadius) = in_r2;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar1 = (double *)&DAT_000c6c88;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar1 = (double *)&DAT_000c6c90;
    }
    dVar3 = *pdVar1;
  }
  else {
    dVar3 = DAT_000c6c80;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + light),PTR_s_setScale__003824c8,
             (float)((double)(float)uVar2 / dVar3));
  return;
}



// ===== -[LightBulb minScale] @ 0xc6c9d =====

/* Function Stack Size: 0x8 bytes */

float LightBulb::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[LightBulb maxScale] @ 0xc6ca5 =====

/* Function Stack Size: 0x8 bytes */

float LightBulb::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[LightBulb collisionRadius] @ 0xc6cb1 =====

/* Function Stack Size: 0x8 bytes */

float LightBulb::collisionRadius(ID param_1,SEL param_2)

{
  return (float)((double)*(float *)(param_1 + *(int *)PTR_width_00320960) * DAT_000c6ce0);
}



// ===== -[LightBulb bindPoint] @ 0xc6ce9 =====

/* Function Stack Size: 0x8 bytes */

Vector LightBulb::bindPoint(ID param_1,SEL param_2)

{
  Vector in_d0;
  Vector extraout_d0;
  
  if (param_2 == (SEL)0x0) {
    *(undefined4 *)param_1 = 0;
    *(undefined4 *)(param_1 + 4) = 0;
    return in_d0;
  }
  _objc_msgSend_stret((undefined *)param_1,(ID)param_2,PTR_s_position_003827e8);
  return extraout_d0;
}



// ===== -[LightBulb setBindPoint:] @ 0xc6d09 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall LightBulb::setBindPoint_(LightBulb *this,ID param_1,SEL param_2,Vector param_3)

{
  BaseElement::setPosition_((BaseElement *)this,(ID)PTR_s_setPosition__003827c8,param_2,param_3);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(this + *(int *)PTR_matPoint_00320ad8),PTR_s_setPos__00382bac,param_2);
  return;
}



// ===== -[LightBulb willBind] @ 0xc6d4d =====

/* Function Stack Size: 0x8 bytes */

void LightBulb::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[LightBulb isDrawnByTransporter] @ 0xc6d61 =====

/* Function Stack Size: 0x8 bytes */

bool LightBulb::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[LightBulb positionOnTransporter] @ 0xc6d71 =====

/* Function Stack Size: 0x8 bytes */

float LightBulb::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[LightBulb setPositionOnTransporter:] @ 0xc6d81 =====

/* Function Stack Size: 0xc bytes */

void LightBulb::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



