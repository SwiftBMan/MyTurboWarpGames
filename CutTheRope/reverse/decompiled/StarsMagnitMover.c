// Cut the Rope 2.6 (iOS) -[ StarsMagnitMover ] decompiled by Ghidra

// ===== -[StarsMagnitMover initWithCandy:Pos:Speed:] @ 0x69199 =====

/* Function Stack Size: 0x18 bytes */

ID __thiscall
StarsMagnitMover::initWithCandy_Pos_Speed_
          (StarsMagnitMover *this,ID param_1,SEL param_2,ID param_3,Vector param_4,int param_5)

{
  ID IVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined8 uVar4;
  undefined4 in_stack_00000004;
  objc_super local_18;
  
  local_18.super_class = (class_t *)PTR_StarsMagnitMover_00388934;
  local_18.receiver = (ID)this;
  IVar1 = _objc_msgSendSuper2(&local_18,PTR_s_init_00382150,param_4.field0_0x0);
  if (IVar1 != 0) {
    uVar4 = FixedToFP(CONCAT44(in_stack_00000004,in_stack_00000004),0,0,0,0x20);
    iVar3 = *(int *)PTR_pos_00320bf4;
    puVar2 = (undefined4 *)(speed + IVar1);
    *(ID *)(IVar1 + iVar3) = param_3;
    *(int *)(IVar1 + iVar3 + 4) = param_5;
    *puVar2 = (int)uVar4;
    *(SEL *)(IVar1 + candy) = param_2;
  }
  return IVar1;
}



// ===== -[StarsMagnitMover setMoveSpeed:] @ 0x69215 =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::setMoveSpeed_(ID param_1,SEL param_2,float param_3)

{
  return;
}



// ===== -[StarsMagnitMover setPathFromString:andStart:] @ 0x69219 =====

/* Function Stack Size: 0x14 bytes */

void StarsMagnitMover::setPathFromString_andStart_(ID param_1,SEL param_2,ID param_3,Vector param_4)

{
  FUN_0006462c(param_4.field0_0x0,&cf_Assert,
               "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRGameObject.m",
               0x83,"-[StarsMagnitMover setPathFromString:andStart:]");
  return;
}



// ===== -[StarsMagnitMover addPathPoint:] @ 0x6923d =====

/* Function Stack Size: 0x10 bytes */

void StarsMagnitMover::addPathPoint_(ID param_1,SEL param_2,Vector param_3)

{
  return;
}



// ===== -[StarsMagnitMover start] @ 0x69241 =====

/* Function Stack Size: 0x8 bytes */

void StarsMagnitMover::start(ID param_1,SEL param_2)

{
  return;
}



// ===== -[StarsMagnitMover pause] @ 0x69245 =====

/* Function Stack Size: 0x8 bytes */

int __thiscall StarsMagnitMover::pause(StarsMagnitMover *this)

{
  this[*(int *)PTR_paused_00320e08] = (StarsMagnitMover)0x1;
  return (int)this;
}



// ===== -[StarsMagnitMover unpause] @ 0x69259 =====

/* Function Stack Size: 0x8 bytes */

void StarsMagnitMover::unpause(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + *(int *)PTR_paused_00320e08) = 0;
  return;
}



// ===== -[StarsMagnitMover setRotateSpeed:] @ 0x6926d =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::setRotateSpeed_(ID param_1,SEL param_2,float param_3)

{
  return;
}



// ===== -[StarsMagnitMover jumpToPoint:] @ 0x69271 =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::jumpToPoint_(ID param_1,SEL param_2,int param_3)

{
  return;
}



// ===== -[StarsMagnitMover setMoveSpeed:forPoint:] @ 0x69275 =====

/* Function Stack Size: 0x10 bytes */

void StarsMagnitMover::setMoveSpeed_forPoint_(ID param_1,SEL param_2,float param_3,int param_4)

{
  return;
}



// ===== -[StarsMagnitMover setMoveReverse:] @ 0x69279 =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::setMoveReverse_(ID param_1,SEL param_2,bool param_3)

{
  return;
}



// ===== -[StarsMagnitMover update:] @ 0x69281 =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::update_(ID param_1,SEL param_2,float param_3)

{
  double *pdVar1;
  undefined4 in_r2;
  undefined4 *puVar2;
  int iVar3;
  undefined4 in_s1;
  undefined8 uVar4;
  undefined4 extraout_s1;
  undefined8 in_d1;
  undefined8 uVar5;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  double dVar6;
  undefined4 local_2c;
  undefined4 local_28;
  
  if (*(char *)(param_1 + *(int *)PTR_paused_00320e08) == '\0') {
    iVar3 = *(int *)PTR_pos_00320bf4;
    puVar2 = (undefined4 *)(param_1 + iVar3);
    uVar5 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                    *(undefined4 *)
                                     (*(int *)PTR_y_00320968 + *(int *)(param_1 + candy))),
                           CONCAT44(puVar2[1],puVar2[1]),2,0x20);
    uVar4 = FloatVectorSub(CONCAT44(in_s1,*(undefined4 *)
                                           (*(int *)(param_1 + candy) + *(int *)PTR_x_00320964)),
                           CONCAT44(*(undefined4 *)(param_1 + iVar3),
                                    *(undefined4 *)(param_1 + iVar3)),2,0x20);
    param_3 = (float)FUN_0007b494((int)uVar4,(int)uVar5);
    if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
      pdVar1 = (double *)&DAT_00069400;
      if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
        pdVar1 = (double *)&DAT_00069408;
      }
      dVar6 = *pdVar1;
    }
    else {
      dVar6 = DAT_000693f8;
    }
    if ((double)param_3 < dVar6) {
      soundActive_(param_1,PTR_s_soundActive__003832c8,1);
      FUN_0007b4d0(&local_2c,(int)uVar4,(int)uVar5);
      uVar4 = FloatVectorMult(CONCAT44(extraout_s5,*(undefined4 *)(speed + param_1)),
                              CONCAT44(extraout_s1,local_2c),2,0x20);
      uVar5 = FloatVectorMult(CONCAT44(extraout_s5,*(undefined4 *)(speed + param_1)),
                              CONCAT44(extraout_s3,local_28),2,0x20);
      uVar4 = FloatVectorMult(uVar4,CONCAT44(in_r2,in_r2),2,0x20);
      uVar5 = FloatVectorMult(uVar5,CONCAT44(in_r2,in_r2),2,0x20);
      uVar4 = FloatVectorAdd(uVar4,CONCAT44(*(undefined4 *)(param_1 + iVar3),
                                            *(undefined4 *)(param_1 + iVar3)),2);
      uVar5 = FloatVectorAdd(uVar5,CONCAT44(puVar2[1],puVar2[1]),2);
      *puVar2 = (int)uVar4;
      puVar2[1] = (int)uVar5;
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_3,param_1,PTR_s_soundActive__003832c8,0);
  return;
}



// ===== -[StarsMagnitMover soundActive:] @ 0x69411 =====

/* Function Stack Size: 0xc bytes */

void StarsMagnitMover::soundActive_(ID param_1,SEL param_2,bool param_3)

{
  if (param_3 == 1) {
    if (*(char *)(param_1 + soundPlay) == '\0') {
      if (DAT_0039352c == 0) {
        CTRSoundMgr::playSoundLooped_
                  ((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSoundLooped__003832cc,0x68);
      }
      *(undefined1 *)(param_1 + soundPlay) = 1;
      DAT_0039352c = DAT_0039352c + 1;
      return;
    }
  }
  else {
    if (*(char *)(param_1 + soundPlay) == '\0') {
      return;
    }
    *(undefined1 *)(param_1 + soundPlay) = 0;
    DAT_0039352c = DAT_0039352c + -1;
    if (DAT_0039352c == 0) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))
                (PTR_CTRSoundMgr_00387f70,PTR_s_stopSound__00382794,0x68);
      return;
    }
  }
  return;
}



// ===== -[StarsMagnitMover dealloc] @ 0x694a5 =====

/* Function Stack Size: 0x8 bytes */

void StarsMagnitMover::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  soundActive_(param_1,PTR_s_soundActive__003832c8,0);
  local_10 = PTR_StarsMagnitMover_00388934;
  local_14 = param_1;
  Mover::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[StarsMagnitMover isInRadius] @ 0x694e9 =====

/* Function Stack Size: 0x8 bytes */

bool StarsMagnitMover::isInRadius(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  float fVar2;
  double *pdVar3;
  undefined4 uVar4;
  undefined8 in_d0;
  undefined8 uVar5;
  undefined8 in_d1;
  undefined8 uVar6;
  double dVar7;
  
  uVar4 = *(undefined4 *)(param_1 + *(int *)PTR_pos_00320bf4);
  uVar1 = *(undefined4 *)(param_1 + *(int *)PTR_pos_00320bf4 + 4);
  uVar6 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d1 >> 0x20),
                                  *(undefined4 *)
                                   (*(int *)(param_1 + candy) + *(int *)PTR_y_00320968)),
                         CONCAT44(uVar1,uVar1),2,0x20);
  uVar5 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d0 >> 0x20),
                                  *(undefined4 *)
                                   (*(int *)(param_1 + candy) + *(int *)PTR_x_00320964)),
                         CONCAT44(uVar4,uVar4),2,0x20);
  fVar2 = (float)FUN_0007b4b4((int)uVar5,(int)uVar6);
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar3 = (double *)&DAT_000695b0;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar3 = (double *)&DAT_000695b8;
    }
    dVar7 = *pdVar3;
  }
  else {
    dVar7 = DAT_000695a8;
  }
  return (uint)((double)fVar2 < dVar7 * dVar7);
}



