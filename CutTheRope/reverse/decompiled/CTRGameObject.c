// Cut the Rope 2.6 (iOS) -[ CTRGameObject ] decompiled by Ghidra

// ===== -[CTRGameObject parseMover:] @ 0x68c61 =====

/* Function Stack Size: 0xc bytes */

void CTRGameObject::parseMover_(ID param_1,SEL param_2,ID param_3)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  ID IVar4;
  SEL self;
  float fVar5;
  ID IVar6;
  CTRMover *this;
  int iVar7;
  int iVar8;
  uint in_fpscr;
  undefined8 uVar9;
  float extraout_s1;
  Vector VVar10;
  double dVar11;
  
  puVar3 = PTR_s_objectForKey__00382178;
  puVar2 = PTR_attributes_00320a9c;
  IVar4 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c),
                        PTR_s_objectForKey__00382178,&cf_angle);
  op = PTR_s_floatValue_00382184;
  IVar4 = _objc_msgSend(IVar4,PTR_s_floatValue_00382184);
  iVar8 = *(int *)PTR_rotation_003209c0;
  *(ID *)(param_1 + iVar8) = IVar4;
  self = (SEL)_objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),puVar3,&cf_path);
  if (self == (SEL)0x0) {
    return;
  }
  IVar4 = _objc_msgSend((ID)self,PTR_s_characterAtIndex__003832b4,0);
  if (IVar4 == 0x52) {
    IVar4 = _objc_msgSend((ID)self,PTR_s_substringFromIndex__00382a08,2);
    cVar1 = *PTR_DAT_00320914;
    IVar4 = _objc_msgSend(IVar4,PTR_s_intValue_00382180);
    dVar11 = (double)VectorSignedToFloat(IVar4,(byte)(in_fpscr >> 0x16) & 3);
    if (cVar1 != '\0') {
      dVar11 = dVar11 + dVar11;
    }
    iVar7 = (int)(longlong)dVar11 / 2 + 1;
  }
  else {
    iVar7 = 100;
  }
  IVar4 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),puVar3,&cf_moveSpeed);
  fVar5 = (float)_objc_msgSend(IVar4,op);
  IVar4 = _objc_msgSend((ID)PTR_CTRMover_00388180,PTR_s_alloc_0038215c);
  if (*PTR_DAT_00320914 != '\0') {
    fVar5 = fVar5 + fVar5;
  }
  IVar6 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),puVar3,&cf_rotateSpeed);
  IVar6 = _objc_msgSend(IVar6,op);
  uVar9 = FPToFixed(CONCAT44(IVar6,IVar6),0,0,3,0x20);
  IVar4 = Mover::initWithPathCapacity_MoveSpeed_RotateSpeed_
                    (IVar4,PTR_s_initWithPathCapacity_MoveSpeed_R_003832b8,iVar7,
                     (int)(longlong)fVar5,(int)uVar9);
  this = (CTRMover *)_objc_msgSend(IVar4,PTR_s_autorelease_003822c0);
  puVar3 = PTR_y_00320968;
  puVar2 = PTR_x_00320964;
  *(double *)(this + *(int *)PTR_angle_00320bec) = (double)*(float *)(iVar8 + param_1);
  VVar10.field0_0x0 = *(float *)(param_1 + *(int *)puVar3);
  VVar10.field1_0x4 = extraout_s1;
  CTRMover::setPathFromString_andStart_
            (this,(ID)PTR_s_setPathFromString_andStart__003832bc,self,
             *(ID *)(param_1 + *(int *)puVar2),VVar10);
  GameObject::setMover_(param_1,PTR_s_setMover__003832c0,(ID)this);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(this,PTR_s_start_003830fc);
  return;
}



