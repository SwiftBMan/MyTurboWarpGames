// Cut the Rope 2.6 (iOS) -[ Animation ] decompiled by Ghidra

// ===== -[Animation addAnimationWithDelay:Looped:Count:Sequence:] @ 0xc4f31 =====

/* Function Stack Size: 0x18 bytes */

int Animation::addAnimationWithDelay_Looped_Count_Sequence_
              (ID param_1,SEL param_2,float param_3,bool param_4,int param_5,int param_6)

{
  ID IVar1;
  float extraout_s0;
  int in_stack_00000004;
  
  IVar1 = _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_timelines_00321080),PTR_s_count_00382254);
  addAnimationWithID_Delay_Loop_Count_First_Last_ArgumentList_
            (param_1,PTR_s_addAnimationWithID_Delay_Loop_Co_00383fc8,IVar1,extraout_s0,param_4,
             param_5,param_6,in_stack_00000004,(void *)0xffffffff);
  return IVar1;
}



// ===== -[Animation addAnimationWithID:Delay:Loop:Count:Sequence:] @ 0xc4fa1 =====

/* Function Stack Size: 0x1c bytes */

void __thiscall
Animation::addAnimationWithID_Delay_Loop_Count_Sequence_
          (Animation *this,ID param_1,SEL param_2,int param_3,float param_4,int param_5,int param_6,
          int param_7)

{
  addAnimationWithID_Delay_Loop_Count_First_Last_ArgumentList_
            ((ID)this,PTR_s_addAnimationWithID_Delay_Loop_Co_00383fc8,(int)param_2,param_4,param_3,
             param_5,param_6,param_7,(void *)0xffffffff);
  return;
}



// ===== -[Animation addAnimationDelay:Loop:First:Last:] @ 0xc4fdd =====

/* Function Stack Size: 0x18 bytes */

int Animation::addAnimationDelay_Loop_First_Last_
              (ID param_1,SEL param_2,float param_3,int param_4,int param_5,int param_6)

{
  SEL pcVar1;
  float extraout_s0;
  int in_stack_00000004;
  
  pcVar1 = (SEL)_objc_msgSend(*(ID *)(param_1 + *(int *)PTR_timelines_00321080),PTR_s_count_00382254
                             );
  addAnimationWithID_Delay_Loop_First_Last_
            ((Animation *)param_1,(ID)PTR_s_addAnimationWithID_Delay_Loop_Fi_003829dc,pcVar1,param_4
             ,extraout_s0,param_5,param_6,in_stack_00000004);
  return (int)pcVar1;
}



// ===== -[Animation addAnimationWithID:Delay:Loop:First:Last:] @ 0xc5039 =====

/* Function Stack Size: 0x1c bytes */

void __thiscall
Animation::addAnimationWithID_Delay_Loop_First_Last_
          (Animation *this,ID param_1,SEL param_2,int param_3,float param_4,int param_5,int param_6,
          int param_7)

{
  uint uVar1;
  
  uVar1 = param_7 - param_6;
  if ((int)uVar1 < 0) {
    uVar1 = -uVar1;
  }
  if (0x7fffffff < uVar1) {
    param_4 = (float)FUN_0006462c(&cf_Assert,
                                  "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                                  ,0x30,"-[Animation addAnimationWithID:Delay:Loop:First:Last:]");
  }
  addAnimationWithID_Delay_Loop_Count_First_Last_ArgumentList_
            ((ID)this,PTR_s_addAnimationWithID_Delay_Loop_Co_00383fc8,(int)param_2,param_4,param_3,
             param_5,uVar1 + 1,param_6,(void *)param_7);
  return;
}



// ===== -[Animation addAnimationWithID:Delay:Loop:Count:First:Last:ArgumentList:] @ 0xc50b1 =====

/* Function Stack Size: 0x24 bytes */

void Animation::addAnimationWithID_Delay_Loop_Count_First_Last_ArgumentList_
               (ID param_1,SEL param_2,int param_3,float param_4,int param_5,int param_6,int param_7
               ,int param_8,void *param_9)

{
  KeyFrame KVar1;
  KeyFrame KVar2;
  KeyFrame KVar3;
  KeyFrame KVar4;
  int iVar5;
  undefined1 auVar6 [20];
  undefined1 auVar7 [20];
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *op;
  undefined *puVar11;
  ID IVar12;
  ID IVar13;
  ID IVar14;
  int extraout_r0;
  int iVar15;
  int iVar16;
  int *piVar17;
  int *in_stack_00000010;
  undefined4 in_stack_ffffffac;
  undefined4 in_stack_ffffffb0;
  undefined4 in_stack_ffffffb4;
  
  op = PTR_s_allocAndAutorelease_003822a4;
  IVar12 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar12 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar12,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,param_7 + 2);
  IVar13 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
  puVar9 = PTR_s_init_00382150;
  IVar13 = DynamicArray::init(IVar13,PTR_s_init_00382150);
  puVar8 = PTR_DAT_00320a7c;
  IVar14 = FUN_00086e98(param_1,*(undefined4 *)PTR_DAT_00320a7c,param_8,0);
  puVar10 = PTR_s_addObject__00382160;
  DynamicArray::addObject_(IVar13,PTR_s_addObject__00382160,IVar14);
  puVar11 = PTR_s_addKeyFrame__00382310;
  auVar6._4_4_ = in_stack_ffffffac;
  auVar6._0_4_ = IVar13;
  auVar6._8_4_ = in_stack_ffffffb0;
  auVar6._12_4_ = in_stack_ffffffb4;
  auVar6._16_4_ = 0;
  KVar1.field2_0x8 = SUB204(auVar6 << 0x20,0);
  KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar6 << 0x20,4);
  KVar1.field0_0x0 = 0.0;
  KVar1.field1_0x4 = 5;
  Timeline::addKeyFrame_(IVar12,PTR_s_addKeyFrame__00382310,KVar1);
  iVar16 = param_8;
  if (1 < (int)param_7) {
    iVar15 = 2 - param_7;
    do {
      if (in_stack_00000010 == (int *)0x0) {
        piVar17 = (int *)0x0;
        if ((int)param_8 < (int)param_9) {
          iVar16 = iVar16 + 1;
        }
        else {
          iVar16 = iVar16 - 1;
        }
      }
      else {
        piVar17 = in_stack_00000010 + 1;
        iVar16 = *in_stack_00000010;
      }
      IVar13 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
      IVar13 = DynamicArray::init(IVar13,puVar9);
      IVar14 = FUN_00086e98(param_1,*(undefined4 *)puVar8,iVar16,0);
      DynamicArray::addObject_(IVar13,puVar10,IVar14);
      in_stack_ffffffac = 0;
      in_stack_ffffffb0 = 0;
      in_stack_ffffffb4 = 0;
      KVar2.field1_0x4 = 5;
      KVar2.field0_0x0 = (float)param_5;
      KVar2.field2_0x8 = SUB204(ZEXT420(IVar13) << 0x20,0);
      KVar2.field3_0xc.field4.field0_0x0 =
           (ColorParams)(ColorParams)SUB2016(ZEXT420(IVar13) << 0x20,4);
      Timeline::addKeyFrame_(IVar12,puVar11,KVar2);
      iVar5 = extraout_r0;
      if (iVar15 == 0) {
        iVar5 = param_6;
      }
      if (iVar15 == 0 && iVar5 == 1) {
        in_stack_ffffffac = 0;
        in_stack_ffffffb0 = 0;
        in_stack_ffffffb4 = 0;
        KVar3.field1_0x4 = 5;
        KVar3.field0_0x0 = (float)param_5;
        KVar3.field2_0x8 = SUB204(ZEXT420(IVar13) << 0x20,0);
        KVar3.field3_0xc.field4.field0_0x0 =
             (ColorParams)(ColorParams)SUB2016(ZEXT420(IVar13) << 0x20,4);
        Timeline::addKeyFrame_(IVar12,puVar11,KVar3);
      }
      iVar15 = iVar15 + 1;
      in_stack_00000010 = piVar17;
    } while (iVar15 != 1);
  }
  if (param_7 == 1) {
    IVar13 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    IVar13 = DynamicArray::init(IVar13,puVar9);
    IVar14 = FUN_00086e98(param_1,*(undefined4 *)puVar8,iVar16,0);
    DynamicArray::addObject_(IVar13,puVar10,IVar14);
    auVar7._4_4_ = in_stack_ffffffac;
    auVar7._0_4_ = IVar13;
    auVar7._8_4_ = in_stack_ffffffb0;
    auVar7._12_4_ = in_stack_ffffffb4;
    auVar7._16_4_ = 0;
    KVar4.field1_0x4 = 5;
    KVar4.field0_0x0 = (float)param_5;
    KVar4.field2_0x8 = SUB204(auVar7 << 0x20,0);
    KVar4.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar7 << 0x20,4);
    Timeline::addKeyFrame_(IVar12,puVar11,KVar4);
  }
  if (param_6 != 0) {
    Timeline::setTimelineLoopType_(IVar12,PTR_s_setTimelineLoopType__00382574,param_6);
  }
  BaseElement::addTimeline_withID_(param_1,PTR_s_addTimeline_withID__0038292c,IVar12,param_3);
  return;
}



// ===== -[Animation setDelay:atIndex:forAnimation:] @ 0xc52b5 =====

/* Function Stack Size: 0x14 bytes */

void Animation::setDelay_atIndex_forAnimation_
               (ID param_1,SEL param_2,float param_3,int param_4,int param_5)

{
  ID IVar1;
  int in_stack_00000000;
  
  IVar1 = BaseElement::getTimeline_(param_1,PTR_s_getTimeline__00382284,in_stack_00000000);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x6d,"-[Animation setDelay:atIndex:forAnimation:]");
  }
  IVar1 = _objc_msgSend(IVar1,PTR_s_getTrack__00382938,5);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x6f,"-[Animation setDelay:atIndex:forAnimation:]");
  }
  if (((int)param_5 < 0) || (*(int *)(IVar1 + *(int *)PTR_keyFramesCount_00321084) <= (int)param_5))
  {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x70,"-[Animation setDelay:atIndex:forAnimation:]");
  }
  *(int *)(*(int *)(IVar1 + *(int *)PTR_keyFrames_00320fbc) + param_5 * 0x1c) = param_4;
  return;
}



// ===== -[Animation setPauseAtIndex:forAnimation:] @ 0xc53a1 =====

/* Function Stack Size: 0x10 bytes */

void Animation::setPauseAtIndex_forAnimation_(ID param_1,SEL param_2,int param_3,int param_4)

{
  setAction_Target_Param_SubParam_AtIndex_forAnimation_
            (param_1,PTR_s_setAction_Target_Param_SubParam__00382a84,*(ID *)PTR_DAT_00320a78,param_1
             ,0,0,param_3,param_4);
  return;
}



// ===== -[Animation setAction:Target:Param:SubParam:AtIndex:forAnimation:] @ 0xc53e5 =====

/* Function Stack Size: 0x20 bytes */

void Animation::setAction_Target_Param_SubParam_AtIndex_forAnimation_
               (ID param_1,SEL param_2,ID param_3,ID param_4,int param_5,int param_6,int param_7,
               int param_8)

{
  ID IVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  IVar1 = BaseElement::getTimeline_(param_1,PTR_s_getTimeline__00382284,param_8);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x7d,"-[Animation setAction:Target:Param:SubParam:AtIndex:forAnimation:]");
  }
  IVar1 = _objc_msgSend(IVar1,PTR_s_getTrack__00382938,5);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x7f,"-[Animation setAction:Target:Param:SubParam:AtIndex:forAnimation:]");
  }
  if (((int)param_7 < 0) || (*(int *)(IVar1 + *(int *)PTR_keyFramesCount_00321084) <= (int)param_7))
  {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x80,"-[Animation setAction:Target:Param:SubParam:AtIndex:forAnimation:]");
  }
  uVar3 = *(undefined4 *)(*(int *)(IVar1 + *(int *)PTR_keyFrames_00320fbc) + param_7 * 0x1c + 0xc);
  uVar2 = FUN_00086e98(param_4,param_3,param_5,param_6);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(uVar3,PTR_s_addObject__00382160,uVar2);
  return;
}



// ===== -[Animation switchToAnimation:atEndOfAnimation:Delay:] @ 0xc54f1 =====

/* Function Stack Size: 0x14 bytes */

void Animation::switchToAnimation_atEndOfAnimation_Delay_
               (ID param_1,SEL param_2,int param_3,int param_4,float param_5)

{
  ID self;
  ID IVar1;
  ID IVar2;
  undefined4 in_stack_00000000;
  
  self = BaseElement::getTimeline_(param_1,PTR_s_getTimeline__00382284,param_4);
  if (self == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x89,"-[Animation switchToAnimation:atEndOfAnimation:Delay:]");
  }
  IVar1 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_allocAndAutorelease_003822a4);
  IVar1 = DynamicArray::init(IVar1,PTR_s_init_00382150);
  if (((int)param_3 < 0) ||
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + *(int *)PTR_timelines_00321080),PTR_s_count_00382254),
     (int)IVar2 <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x8b,"-[Animation switchToAnimation:atEndOfAnimation:Delay:]");
  }
  IVar2 = FUN_00086e98(param_1,*(undefined4 *)PTR_DAT_00320aac,0,param_3);
  DynamicArray::addObject_(IVar1,PTR_s_addObject__00382160,IVar2);
  _objc_msgSend(self,PTR_s_addKeyFrame__00382310,in_stack_00000000,5,0,IVar1);
  return;
}



// ===== -[Animation jumpTo:] @ 0xc5615 =====

/* Function Stack Size: 0xc bytes */

void Animation::jumpTo_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
  IVar1 = BaseElement::getCurrentTimeline(param_1,PTR_s_getCurrentTimeline_003829e4);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Animation.m"
                 ,0x95,"-[Animation jumpTo:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (IVar1,PTR_s_jumpToTrack_KeyFrame__00382b7c,5,param_3);
  return;
}



