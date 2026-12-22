// Cut the Rope 2.6 (iOS) -[ GameObject ] decompiled by Ghidra

// ===== -[GameObject initWithTexture:] @ 0xf5a11 =====

/* Function Stack Size: 0xc bytes */

ID GameObject::initWithTexture_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 extraout_s1;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined4 extraout_s3;
  undefined8 uVar8;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GameObject_00388bf8;
  local_10 = param_1;
  IVar3 = Image::initWithTexture_((ID)&local_10,PTR_s_initWithTexture__003833dc,param_3);
  iVar4 = bb;
  if (IVar3 != 0) {
    uVar5 = *(undefined4 *)(*(int *)PTR_width_00320960 + IVar3);
    uVar7 = *(undefined4 *)(*(int *)PTR_height_0032094c + IVar3);
    *(undefined4 *)(IVar3 + bb) = 0;
    iVar4 = iVar4 + IVar3;
    *(undefined4 *)(iVar4 + 4) = 0;
    uVar8 = FloatVectorAdd(CONCAT44(extraout_s3,uVar7),0,2);
    *(undefined4 *)(iVar4 + 8) = uVar5;
    uVar6 = FloatVectorAdd(CONCAT44(extraout_s1,uVar5),0,2);
    *(undefined4 *)(iVar4 + 0xc) = uVar7;
    iVar4 = rbb;
    puVar2 = PTR_anchor_00320948;
    puVar1 = PTR_DAT_00320938;
    *(undefined4 *)(IVar3 + rbb) = 0;
    iVar4 = iVar4 + IVar3;
    *(undefined4 *)(iVar4 + 4) = 0;
    *(int *)(iVar4 + 8) = (int)uVar6;
    *(undefined4 *)(iVar4 + 0xc) = 0;
    *(undefined4 *)(iVar4 + 0x10) = 0;
    *(int *)(iVar4 + 0x14) = (int)uVar8;
    *(int *)(iVar4 + 0x18) = (int)uVar6;
    *(int *)(iVar4 + 0x1c) = (int)uVar8;
    *(char *)(IVar3 + *(int *)puVar2) = (char)*(undefined4 *)puVar1;
    *(undefined1 *)(IVar3 + rotatedBB) = 0;
    *(undefined1 *)(IVar3 + topLeftCalculated) = 0;
  }
  return IVar3;
}



// ===== -[GameObject initWithTextureID:xOff:yOff:XML:] @ 0xf5b01 =====

/* Function Stack Size: 0x18 bytes */

ID GameObject::initWithTextureID_xOff_yOff_XML_
             (ID param_1,SEL param_2,int param_3,int param_4,int param_5,ID param_6)

{
  ulonglong uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *op;
  undefined *op_00;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 uVar14;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 uVar15;
  undefined4 extraout_s5;
  undefined4 extraout_s5_00;
  undefined4 uVar16;
  undefined4 extraout_s7;
  undefined4 extraout_s7_00;
  undefined4 uVar17;
  undefined8 uVar18;
  undefined1 auVar19 [16];
  undefined8 uVar20;
  
  IVar5 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar5 = _objc_msgSend(IVar5,PTR_s_getResource__0038232c,param_3);
  IVar5 = initWithTexture_(param_1,PTR_s_initWithTexture__003833dc,IVar5);
  op = PTR_s_objectForKey__00382178;
  puVar4 = PTR_attributes_00320a9c;
  if (IVar5 != 0) {
    IVar6 = _objc_msgSend(*(ID *)(param_6 + *(int *)PTR_attributes_00320a9c),
                          PTR_s_objectForKey__00382178,&cf_x);
    op_00 = PTR_s_intValue_00382180;
    IVar6 = _objc_msgSend(IVar6,PTR_s_intValue_00382180);
    IVar7 = _objc_msgSend(*(ID *)(param_6 + *(int *)puVar4),op,&cf_y);
    puVar2 = PTR_x_00320964;
    uVar20 = FixedToFP(CONCAT44(IVar6,IVar6),0,0,0,0x20);
    uVar18 = FixedToFP(CONCAT44(param_4,param_4),0,0,0,0x20);
    uVar1 = FloatVectorAdd(uVar18,uVar20,2);
    IVar6 = _objc_msgSend(IVar7,op_00);
    puVar3 = PTR_y_00320968;
    uVar20 = FixedToFP(CONCAT44(param_5,param_5),0,0,0,0x20);
    uVar18 = FixedToFP(CONCAT44(IVar6,IVar6),0,0,0,0x20);
    *(int *)(*(int *)puVar2 + IVar5) = (int)uVar1;
    uVar18 = FloatVectorAdd(uVar20,uVar18,2);
    *(int *)(*(int *)puVar3 + IVar5) = (int)uVar18;
    *(int *)(IVar5 + type) = param_3;
    IVar6 = _objc_msgSend(*(ID *)(param_6 + *(int *)puVar4),op,(int)uVar18,&cf_bb);
    if (IVar6 == 0) {
      uVar12 = *(undefined4 *)(*(int *)PTR_height_0032094c + IVar5);
      iVar10 = IVar5 + bb;
      uVar15 = *(undefined4 *)(IVar5 + *(int *)PTR_width_00320960);
      *(undefined4 *)(IVar5 + bb) = 0;
      *(undefined4 *)(iVar10 + 4) = 0;
      *(undefined4 *)(iVar10 + 8) = uVar15;
      *(undefined4 *)(iVar10 + 0xc) = uVar12;
      uVar12 = extraout_s3;
      uVar15 = extraout_s1;
      uVar16 = extraout_s5;
      uVar17 = extraout_s7;
    }
    else {
      IVar6 = _objc_msgSend(IVar6,PTR_s_componentsSeparatedByString__00382930,&cf__);
      iVar10 = bb;
      puVar4 = PTR_s_objectAtIndex__00382410;
      IVar7 = _objc_msgSend(IVar6,PTR_s_objectAtIndex__00382410,0);
      IVar7 = _objc_msgSend(IVar7,op_00);
      IVar8 = _objc_msgSend(IVar6,puVar4,1);
      _objc_msgSend(IVar8,op_00);
      IVar8 = _objc_msgSend(IVar6,puVar4,2);
      IVar8 = _objc_msgSend(IVar8,op_00);
      IVar6 = _objc_msgSend(IVar6,puVar4,3);
      _objc_msgSend(IVar6,op_00);
      uVar1 = CONCAT44((int)((uVar1 & 0xffffffffffff0000) >> 0x20),
                       (uint)(uVar1 & 0xffffffffffff0000) | IVar8 & 0xffff) & 0xffff0000ffffffff;
      auVar19._8_4_ = (int)uVar1;
      auVar19._0_8_ = CONCAT44(param_5,param_5) & 0xffff0000ffff0000 | (ulonglong)IVar7 & 0xffff;
      auVar19._12_4_ = (int)(uVar1 >> 0x20);
      auVar19 = FixedToFP(auVar19,0,0,0,0x20);
      *(undefined8 *)(iVar10 + IVar5) = auVar19._0_8_;
      ((undefined8 *)(iVar10 + IVar5))[1] = auVar19._8_8_;
      uVar12 = extraout_s3_00;
      uVar15 = extraout_s1_00;
      uVar16 = extraout_s5_00;
      uVar17 = extraout_s7_00;
    }
    puVar9 = (undefined4 *)(bb + IVar5);
    puVar11 = (undefined4 *)(rbb + IVar5);
    uVar13 = *puVar9;
    uVar14 = puVar9[1];
    uVar18 = FloatVectorAdd(CONCAT44(uVar15,uVar13),CONCAT44(uVar16,puVar9[2]),2);
    uVar20 = FloatVectorAdd(CONCAT44(uVar12,uVar14),CONCAT44(uVar17,puVar9[3]),2);
    *puVar11 = uVar13;
    puVar11[1] = uVar14;
    puVar11[2] = (int)uVar18;
    puVar11[3] = uVar14;
    puVar11[4] = uVar13;
    puVar11[5] = (int)uVar20;
    puVar11[6] = (int)uVar18;
    puVar11[7] = (int)uVar20;
    parseMover_(IVar5,PTR_s_parseMover__00382a00,param_6);
  }
  return IVar5;
}



// ===== -[GameObject setBBFromFirstQuad] @ 0xf5db9 =====

/* Function Stack Size: 0x8 bytes */

void GameObject::setBBFromFirstQuad(ID param_1,SEL param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  undefined8 unaff_d8;
  undefined4 uVar9;
  undefined8 unaff_d9;
  
  iVar3 = *(int *)(param_1 + *(int *)PTR_texture_00320d18);
  puVar1 = *(undefined4 **)(iVar3 + *(int *)PTR_quadOffsets_00320cac);
  uVar5 = puVar1[1];
  uVar2 = _roundf(*puVar1);
  iVar3 = *(int *)(iVar3 + *(int *)PTR_quadRects_00320cb0);
  uVar8 = *(undefined4 *)(iVar3 + 8);
  iVar4 = param_1 + bb;
  uVar9 = *(undefined4 *)(iVar3 + 0xc);
  *(undefined4 *)(param_1 + bb) = uVar2;
  uVar5 = _roundf(uVar5);
  iVar3 = rbb;
  uVar6 = FloatVectorAdd(CONCAT44(uVar5,uVar5),CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar9),2)
  ;
  *(undefined4 *)(iVar4 + 4) = uVar5;
  uVar7 = FloatVectorAdd(CONCAT44(uVar2,uVar2),CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),uVar8),2)
  ;
  *(undefined4 *)(iVar4 + 8) = uVar8;
  *(undefined4 *)(iVar4 + 0xc) = uVar9;
  *(undefined4 *)(param_1 + iVar3) = uVar2;
  iVar3 = iVar3 + param_1;
  *(undefined4 *)(iVar3 + 4) = uVar5;
  *(int *)(iVar3 + 8) = (int)uVar7;
  *(undefined4 *)(iVar3 + 0xc) = uVar5;
  *(undefined4 *)(iVar3 + 0x10) = uVar2;
  *(int *)(iVar3 + 0x14) = (int)uVar6;
  *(int *)(iVar3 + 0x18) = (int)uVar7;
  *(int *)(iVar3 + 0x1c) = (int)uVar6;
  return;
}



// ===== -[GameObject parseMover:] @ 0xf5e89 =====

/* Function Stack Size: 0xc bytes */

void GameObject::parseMover_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  ID IVar3;
  SEL self;
  int iVar4;
  ID IVar5;
  Mover *this;
  int iVar6;
  undefined8 uVar7;
  float extraout_s1;
  Vector VVar8;
  undefined8 uVar9;
  
  puVar2 = PTR_s_objectForKey__00382178;
  puVar1 = PTR_attributes_00320a9c;
  IVar3 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c),
                        PTR_s_objectForKey__00382178,&cf_angle);
  op = PTR_s_floatValue_00382184;
  IVar3 = _objc_msgSend(IVar3,PTR_s_floatValue_00382184);
  iVar6 = *(int *)PTR_rotation_003209c0;
  *(ID *)(param_1 + iVar6) = IVar3;
  self = (SEL)_objc_msgSend(*(ID *)(param_3 + *(int *)puVar1),puVar2,&cf_path);
  if (self == (SEL)0x0) {
    return;
  }
  IVar3 = _objc_msgSend((ID)self,PTR_s_characterAtIndex__003832b4,0);
  if (IVar3 == 0x52) {
    IVar3 = _objc_msgSend((ID)self,PTR_s_substringFromIndex__00382a08,2);
    IVar3 = _objc_msgSend(IVar3,PTR_s_intValue_00382180);
    iVar4 = (int)IVar3 / 2 + 1;
  }
  else {
    iVar4 = 100;
  }
  IVar3 = _objc_msgSend((ID)PTR_Mover_00388198,PTR_s_alloc_0038215c);
  IVar5 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar1),puVar2,&cf_moveSpeed);
  IVar5 = _objc_msgSend(IVar5,op);
  uVar9 = FPToFixed(CONCAT44(IVar5,IVar5),0,0,3,0x20);
  IVar5 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar1),puVar2,&cf_rotateSpeed);
  IVar5 = _objc_msgSend(IVar5,op);
  uVar7 = FPToFixed(CONCAT44(IVar5,IVar5),0,0,3,0x20);
  IVar3 = Mover::initWithPathCapacity_MoveSpeed_RotateSpeed_
                    (IVar3,PTR_s_initWithPathCapacity_MoveSpeed_R_003832b8,iVar4,(int)uVar9,
                     (int)uVar7);
  this = (Mover *)_objc_msgSend(IVar3,PTR_s_autorelease_003822c0);
  puVar2 = PTR_y_00320968;
  puVar1 = PTR_x_00320964;
  *(double *)(this + *(int *)PTR_angle_00320bec) = (double)*(float *)(iVar6 + param_1);
  VVar8.field0_0x0 = *(float *)(param_1 + *(int *)puVar2);
  VVar8.field1_0x4 = extraout_s1;
  Mover::setPathFromString_andStart_
            (this,(ID)PTR_s_setPathFromString_andStart__003832bc,self,
             *(ID *)(param_1 + *(int *)puVar1),VVar8);
  setMover_(param_1,PTR_s_setMover__003832c0,(ID)this);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(this,PTR_s_start_003830fc);
  return;
}



// ===== -[GameObject setMover:] @ 0xf6095 =====

/* Function Stack Size: 0xc bytes */

void GameObject::setMover_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = mover;
  if (*(int *)(param_1 + mover) != 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/helpers/GameObject.m"
                 ,0xa1,"-[GameObject setMover:]");
  }
  IVar2 = _objc_msgSend(param_3,PTR_s_retain_00382158);
  *(ID *)(param_1 + iVar1) = IVar2;
  return;
}



// ===== -[GameObject update:] @ 0xf60e9 =====

/* Function Stack Size: 0xc bytes */

void __thiscall GameObject::update_(GameObject *this,ID param_1,SEL param_2,float param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  GameObject *local_20;
  undefined *local_1c;
  
  puVar1 = PTR_s_update__0038240c;
  local_1c = PTR_GameObject_00388bf8;
  local_20 = this;
  BaseElement::update_((ID)&local_20,PTR_s_update__0038240c,param_3);
  iVar3 = topLeftCalculated;
  if (this[topLeftCalculated] == (GameObject)0x0) {
    FUN__FUN_b9f54(this);
    this[iVar3] = (GameObject)0x1;
  }
  iVar3 = mover;
  if (*(ID *)(this + mover) != 0) {
    _objc_msgSend(*(ID *)(this + mover),puVar1,param_2);
    puVar2 = PTR_pos_00320bf4;
    iVar4 = *(int *)PTR_y_00320968;
    *(undefined4 *)(this + *(int *)PTR_x_00320964) =
         *(undefined4 *)(*(int *)(this + iVar3) + *(int *)PTR_pos_00320bf4);
    puVar1 = PTR_angle_00320bec;
    *(undefined4 *)(this + iVar4) = *(undefined4 *)(*(int *)(this + iVar3) + *(int *)puVar2 + 4);
    if (this[rotatedBB] == (GameObject)0x0) {
      *(float *)(this + *(int *)PTR_rotation_003209c0) =
           (float)*(double *)(*(int *)(this + iVar3) + *(int *)puVar1);
    }
    else {
      rotateWithBB_((ID)this,PTR_s_rotateWithBB__0038472c,
                    (float)*(double *)(*(int *)(this + iVar3) + *(int *)puVar1));
    }
  }
  return;
}



// ===== -[GameObject rotateWithBB:] @ 0xf6201 =====

/* Function Stack Size: 0xc bytes */

void GameObject::rotateWithBB_(ID param_1,SEL param_2,float param_3)

{
  double dVar1;
  undefined *puVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  undefined4 *puVar6;
  int iVar7;
  char cVar8;
  float *pfVar9;
  undefined4 uVar10;
  float in_r2;
  bool bVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined8 unaff_d9;
  undefined4 uVar15;
  undefined8 unaff_d10;
  undefined4 uVar16;
  undefined8 unaff_d11;
  undefined4 uVar17;
  undefined8 unaff_d12;
  undefined4 uVar18;
  double dVar19;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  cVar8 = *(char *)(param_1 + rotatedBB);
  dVar19 = (double)in_r2 * DAT_000f6498;
  bVar11 = cVar8 == '\0';
  if (bVar11) {
    cVar8 = '\x01';
  }
  if (bVar11) {
    *(char *)(param_1 + rotatedBB) = cVar8;
  }
  puVar2 = PTR_height_0032094c;
  dVar1 = DAT_000f64a0;
  *(float *)(*(int *)PTR_rotation_003209c0 + param_1) = in_r2;
  dVar19 = dVar19 / dVar1;
  pfVar3 = (float *)(*(int *)puVar2 + param_1);
  pfVar4 = (float *)(*(int *)PTR_width_00320960 + param_1);
  pfVar5 = (float *)(*(int *)PTR_rotationCenterX_003209c4 + param_1);
  pfVar9 = (float *)(*(int *)PTR_rotationCenterY_003209c8 + param_1);
  uVar10 = (undefined4)((ulonglong)dVar19 >> 0x20);
  uVar18 = SUB84(dVar19,0);
  puVar6 = (undefined4 *)(bb + param_1);
  uVar14 = puVar6[1];
  uVar16 = *puVar6;
  uVar17 = puVar6[2];
  uVar15 = puVar6[3];
  FUN_0007b5ec(&local_58,uVar16,uVar14,uVar18,uVar10,*pfVar4 * 0.5 + *pfVar5,*pfVar3 * 0.5 + *pfVar9
              );
  uVar12 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d11 >> 0x20),uVar16),
                          CONCAT44((int)((ulonglong)unaff_d12 >> 0x20),uVar17),2);
  FUN_0007b5ec(&local_60,(int)uVar12,uVar14,uVar18,uVar10,*pfVar4 * 0.5 + *pfVar5,
               *pfVar3 * 0.5 + *pfVar9);
  uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)unaff_d9 >> 0x20),uVar14),
                          CONCAT44((int)((ulonglong)unaff_d10 >> 0x20),uVar15),2);
  FUN_0007b5ec(&local_68,(int)uVar12,(int)uVar13,uVar18,uVar10,*pfVar4 * 0.5 + *pfVar5,
               *pfVar3 * 0.5 + *pfVar9);
  FUN_0007b5ec(&local_70,uVar16,(int)uVar13,uVar18,uVar10,*pfVar4 * 0.5 + *pfVar5,
               *pfVar3 * 0.5 + *pfVar9);
  iVar7 = rbb;
  *(undefined4 *)(param_1 + rbb) = local_58;
  iVar7 = iVar7 + param_1;
  *(undefined4 *)(iVar7 + 4) = local_54;
  *(undefined4 *)(iVar7 + 8) = local_60;
  *(undefined4 *)(iVar7 + 0xc) = local_5c;
  *(undefined4 *)(iVar7 + 0x10) = local_70;
  *(undefined4 *)(iVar7 + 0x14) = local_6c;
  *(undefined4 *)(iVar7 + 0x18) = local_68;
  *(undefined4 *)(iVar7 + 0x1c) = local_64;
  return;
}



// ===== -[GameObject drawBB] @ 0xf64a9 =====

/* Function Stack Size: 0x8 bytes */

void GameObject::drawBB(ID param_1,SEL param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 extraout_s1;
  undefined8 uVar8;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s5;
  undefined8 uVar9;
  undefined4 extraout_s5_00;
  undefined4 extraout_s5_01;
  undefined4 extraout_s5_02;
  undefined4 extraout_s7;
  undefined8 uVar10;
  undefined4 extraout_s7_00;
  undefined4 extraout_s7_01;
  undefined4 extraout_s7_02;
  undefined4 extraout_s9;
  undefined8 uVar11;
  undefined4 extraout_s9_00;
  undefined4 extraout_s9_01;
  undefined4 extraout_s9_02;
  undefined4 extraout_s11;
  undefined4 extraout_s11_00;
  undefined4 extraout_s11_01;
  undefined4 extraout_s11_02;
  
  _glDisable(0xde1);
  puVar1 = (undefined4 *)(*(int *)PTR_drawX_00320ab8 + param_1);
  uVar8 = CONCAT44(extraout_s1,*puVar1);
  if (*(char *)(param_1 + rotatedBB) == '\0') {
    puVar1 = (undefined4 *)(param_1 + bb);
    uVar8 = FloatVectorAdd(uVar8,CONCAT44(extraout_s5,*puVar1),2);
    uVar9 = FloatVectorAdd(CONCAT44(extraout_s5,
                                    *(undefined4 *)(*(int *)PTR_drawY_00320abc + param_1)),
                           CONCAT44(extraout_s3,puVar1[1]),2);
    FUN__FUN_9f0a4((int)uVar8,(int)uVar9,puVar1[2],puVar1[3],*(undefined4 *)PTR_DAT_00320ce4,
                   *(undefined4 *)(PTR_DAT_00320ce4 + 4),*(undefined4 *)(PTR_DAT_00320ce4 + 8),
                   *(undefined4 *)(PTR_DAT_00320ce4 + 0xc));
  }
  else {
    puVar7 = (undefined4 *)(param_1 + rbb);
    puVar2 = (undefined4 *)(*(int *)PTR_drawY_00320abc + param_1);
    uVar10 = FloatVectorAdd(uVar8,CONCAT44(extraout_s7,puVar7[2]),2);
    uVar8 = FloatVectorAdd(uVar8,CONCAT44(extraout_s3,*puVar7),2);
    uVar9 = FloatVectorAdd(CONCAT44(extraout_s11,*puVar2),CONCAT44(extraout_s5,puVar7[1]),2);
    uVar11 = FloatVectorAdd(CONCAT44(extraout_s11,*puVar2),CONCAT44(extraout_s9,puVar7[3]),2);
    uVar3 = *(undefined4 *)PTR_DAT_00320ce4;
    uVar6 = *(undefined4 *)(PTR_DAT_00320ce4 + 4);
    uVar5 = *(undefined4 *)(PTR_DAT_00320ce4 + 8);
    uVar4 = *(undefined4 *)(PTR_DAT_00320ce4 + 0xc);
    FUN_0009f9a0((int)uVar8,(int)uVar9,(int)uVar10,(int)uVar11,uVar3,uVar6,uVar5,uVar4);
    uVar8 = FloatVectorAdd(CONCAT44(extraout_s9_00,*puVar2),CONCAT44(extraout_s1_00,puVar7[3]),2);
    uVar11 = FloatVectorAdd(CONCAT44(extraout_s9_00,*puVar2),CONCAT44(extraout_s7_00,puVar7[7]),2);
    uVar9 = FloatVectorAdd(CONCAT44(extraout_s11_00,*puVar1),CONCAT44(extraout_s3_00,puVar7[2]),2);
    uVar10 = FloatVectorAdd(CONCAT44(extraout_s11_00,*puVar1),CONCAT44(extraout_s5_00,puVar7[6]),2);
    FUN_0009f9a0((int)uVar9,(int)uVar8,(int)uVar10,(int)uVar11,uVar3,uVar6,uVar5,uVar4);
    uVar9 = FloatVectorAdd(CONCAT44(extraout_s11_01,*puVar1),CONCAT44(extraout_s3_01,puVar7[4]),2);
    uVar10 = FloatVectorAdd(CONCAT44(extraout_s11_01,*puVar1),CONCAT44(extraout_s7_01,puVar7[6]),2);
    uVar11 = FloatVectorAdd(CONCAT44(extraout_s1_01,*puVar2),CONCAT44(extraout_s9_01,puVar7[7]),2);
    uVar8 = FloatVectorAdd(CONCAT44(extraout_s1_01,*puVar2),CONCAT44(extraout_s5_01,puVar7[5]),2);
    FUN_0009f9a0((int)uVar10,(int)uVar11,(int)uVar9,(int)uVar8,uVar3,uVar6,uVar5,uVar4);
    uVar8 = FloatVectorAdd(CONCAT44(extraout_s11_02,*puVar2),CONCAT44(extraout_s1_02,puVar7[1]),2);
    uVar11 = FloatVectorAdd(CONCAT44(extraout_s11_02,*puVar2),CONCAT44(extraout_s7_02,puVar7[5]),2);
    uVar9 = FloatVectorAdd(CONCAT44(extraout_s9_02,*puVar1),CONCAT44(extraout_s3_02,*puVar7),2);
    uVar10 = FloatVectorAdd(CONCAT44(extraout_s9_02,*puVar1),CONCAT44(extraout_s5_02,puVar7[4]),2);
    FUN_0009f9a0((int)uVar10,(int)uVar11,(int)uVar9,(int)uVar8,uVar3,uVar6,uVar5,uVar4);
  }
  _glEnable(0xde1);
                    /* WARNING: Could not recover jumptable at 0x002876e6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876e8 + DAT_002876e8))(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  return;
}



// ===== -[GameObject draw] @ 0xf66cd =====

/* Function Stack Size: 0x8 bytes */

void GameObject::draw(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  local_10 = PTR_GameObject_00388bf8;
  local_14 = param_1;
  Image::draw((ID)&local_14,PTR_s_draw_003821dc);
  if (*(char *)(param_1 + isDrawBB) != '\0') {
    drawBB(param_1,PTR_s_drawBB_00384730);
  }
  return;
}



// ===== -[GameObject dealloc] @ 0xf671d =====

/* Function Stack Size: 0x8 bytes */

void GameObject::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + mover),PTR_s_release_00382168);
  local_10 = PTR_GameObject_00388bf8;
  local_14 = param_1;
  Image::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



