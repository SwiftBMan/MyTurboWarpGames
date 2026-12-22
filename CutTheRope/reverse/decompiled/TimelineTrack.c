// Cut the Rope 2.6 (iOS) -[ TimelineTrack ] decompiled by Ghidra

// ===== -[TimelineTrack initWithTimeline:Type:andMaxKeyFrames:] @ 0x86ff9 =====

/* Function Stack Size: 0x14 bytes */

ID TimelineTrack::initWithTimeline_Type_andMaxKeyFrames_
             (ID param_1,SEL param_2,ID param_3,int param_4,int param_5)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ID IVar5;
  void *pvVar6;
  ID IVar7;
  ID local_28;
  undefined *local_24;
  
  puVar1 = PTR_s_init_00382150;
  local_24 = PTR_TimelineTrack_003889f4;
  local_28 = param_1;
  IVar5 = NSObject::init((ID)&local_28,PTR_s_init_00382150);
  iVar3 = keyFrames;
  if (IVar5 != 0) {
    if (*(int *)(IVar5 + keyFrames) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                   ,0x197,"-[TimelineTrack initWithTimeline:Type:andMaxKeyFrames:]");
    }
    if ((int)param_5 < 1) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                   ,0x198,"-[TimelineTrack initWithTimeline:Type:andMaxKeyFrames:]");
    }
    if (param_3 == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                   ,0x199,"-[TimelineTrack initWithTimeline:Type:andMaxKeyFrames:]");
    }
    *(ID *)(IVar5 + t) = param_3;
    iVar4 = type;
    iVar2 = state;
    *(int *)(IVar5 + type) = param_4;
    *(undefined4 *)(IVar5 + iVar2) = 0;
    *(undefined1 *)(IVar5 + relative) = 0;
    *(undefined4 *)(IVar5 + nextKeyFrame) = 0xffffffff;
    *(undefined4 *)(IVar5 + keyFramesCount) = 0;
    *(int *)(IVar5 + keyFramesCapacity) = param_5;
    pvVar6 = _malloc(param_5 * 0x1c);
    *(void **)(IVar5 + iVar3) = pvVar6;
    if (*(int *)(IVar5 + iVar4) == 5) {
      IVar7 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
      IVar7 = DynamicArray::init(IVar7,puVar1);
      *(ID *)(IVar5 + actionSets) = IVar7;
    }
  }
  return IVar5;
}



// ===== -[TimelineTrack dealloc] @ 0x8717d =====

/* Function Stack Size: 0x8 bytes */

void TimelineTrack::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _free(*(void **)(param_1 + keyFrames));
  if (*(int *)(param_1 + type) == 5) {
    _objc_msgSend(*(ID *)(param_1 + actionSets),PTR_s_release_00382168);
  }
  local_10 = PTR_TimelineTrack_003889f4;
  local_14 = param_1;
  NSObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[TimelineTrack addKeyFrame:] @ 0x871ed =====

/* Function Stack Size: 0x24 bytes */

void TimelineTrack::addKeyFrame_(ID param_1,SEL param_2,KeyFrame param_3)

{
  KeyFrame KVar1;
  
  KVar1.field1_0x4 = param_3.field1_0x4;
  KVar1.field0_0x0 = param_3.field0_0x0;
  KVar1.field2_0x8 = param_3.field2_0x8;
  KVar1.field3_0xc.field4.field0_0x0 = param_3.field3_0xc.field4;
  setKeyFrame_At_(param_1,PTR_s_setKeyFrame_At__00383618,KVar1,*(int *)(param_1 + keyFramesCount));
  return;
}



// ===== -[TimelineTrack setKeyFrame:At:] @ 0x87235 =====

/* Function Stack Size: 0x28 bytes */

void TimelineTrack::setKeyFrame_At_(ID param_1,SEL param_2,KeyFrame param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (((int)param_4 < 0) || (*(int *)(param_1 + keyFramesCapacity) <= (int)param_4)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x1bf,"-[TimelineTrack setKeyFrame:At:]");
  }
  if (param_3.field0_0x0 < 0.0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x1c0,"-[TimelineTrack setKeyFrame:At:]");
  }
  iVar1 = *(int *)(param_1 + keyFrames);
  *(float *)(iVar1 + param_4 * 0x1c) = param_3.field0_0x0;
  iVar1 = iVar1 + param_4 * 0x1c;
  *(int *)(iVar1 + 4) = param_3.field1_0x4;
  *(int *)(iVar1 + 8) = param_3.field2_0x8;
  *(int *)(iVar1 + 0xc) = param_3.field3_0xc._0_4_;
  *(int *)(iVar1 + 0x10) = param_3.field3_0xc._4_4_;
  *(int *)(iVar1 + 0x14) = param_3.field3_0xc._8_4_;
  *(int *)(iVar1 + 0x18) = param_3.field3_0xc._12_4_;
  iVar2 = *(int *)(param_1 + keyFramesCount);
  iVar1 = iVar2;
  if (iVar2 <= (int)param_4) {
    iVar1 = param_4 + 1;
  }
  if (iVar2 <= (int)param_4) {
    *(int *)(param_1 + keyFramesCount) = iVar1;
  }
  if (*(int *)(param_1 + type) != 5) {
    return;
  }
  iVar1 = *(int *)(param_1 + actionSets);
  if (iVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x1cb,"-[TimelineTrack setKeyFrame:At:]");
    iVar1 = *(int *)(param_1 + actionSets);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (iVar1,PTR_s_addObject__00382160,param_3.field3_0xc._0_4_);
  return;
}



// ===== -[TimelineTrack getFrameTime:] @ 0x87371 =====

/* Function Stack Size: 0xc bytes */

float TimelineTrack::getFrameTime_(ID param_1,SEL param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined4 in_s3;
  undefined4 extraout_s3;
  
  if ((int)param_3 < 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x1d2,"-[TimelineTrack getFrameTime:]");
    uVar3 = 0;
  }
  else {
    if (*(int *)(param_1 + keyFramesCount) <= (int)param_3) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                   ,0x1d2,"-[TimelineTrack getFrameTime:]");
      in_s3 = extraout_s3;
    }
    uVar3 = 0;
    iVar2 = param_3 + 1;
    puVar1 = *(undefined4 **)(param_1 + keyFrames);
    do {
      uVar4 = *puVar1;
      puVar1 = puVar1 + 7;
      iVar2 = iVar2 + -1;
      uVar3 = FloatVectorAdd(uVar3,CONCAT44(in_s3,uVar4),2);
    } while (iVar2 != 0);
  }
  return (float)uVar3;
}



// ===== -[TimelineTrack updateRange] @ 0x8740d =====

/* Function Stack Size: 0x8 bytes */

void TimelineTrack::updateRange(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined4 extraout_r0;
  undefined4 extraout_r0_00;
  
  puVar1 = PTR_s_getFrameTime__0038361c;
  getFrameTime_(param_1,PTR_s_getFrameTime__0038361c,0);
  *(undefined4 *)(param_1 + startTime) = extraout_r0;
  getFrameTime_(param_1,puVar1,*(int *)(param_1 + keyFramesCount) - 1);
  *(undefined4 *)(param_1 + endTime) = extraout_r0_00;
  return;
}



// ===== -[TimelineTrack setElementFromKeyFrame:] @ 0x87461 =====

/* Function Stack Size: 0xc bytes */

void TimelineTrack::setElementFromKeyFrame_(ID param_1,SEL param_2,KeyFrame *param_3)

{
  float fVar1;
  undefined *puVar2;
  undefined *op;
  undefined *op_00;
  ID IVar3;
  PosParams *pPVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  undefined **ppuVar11;
  float fVar12;
  undefined8 in_d0;
  undefined4 uVar14;
  undefined8 uVar13;
  undefined4 in_s3;
  
  iVar8 = t;
  op = PTR_s_count_00382254;
  puVar2 = PTR_color_003209b4;
  uVar14 = (undefined4)((ulonglong)in_d0 >> 0x20);
  switch(*(undefined4 *)(param_1 + type)) {
  case 0:
    uVar13 = CONCAT44(uVar14,(param_3->field3_0xc).field0.field0_0x0);
    if (*(char *)(param_1 + relative) == '\0') {
      iVar10 = *(int *)(param_1 + t);
      ppuVar11 = &PTR_y_00320968;
      piVar6 = (int *)PTR_x_00320964;
LAB_000877f8:
      piVar9 = (int *)*ppuVar11;
      *(int *)(*piVar6 + *(int *)(iVar10 + Timeline::element)) = (int)uVar13;
      *(float *)(*(int *)(*(int *)(param_1 + iVar8) + Timeline::element) + *piVar9) =
           (param_3->field3_0xc).field0.field1_0x4;
      return;
    }
    iVar7 = *(int *)(param_1 + t);
    iVar10 = *(int *)PTR_x_00320964;
    ppuVar11 = &PTR_y_00320968;
    break;
  case 1:
    uVar13 = CONCAT44(uVar14,(param_3->field3_0xc).field0.field0_0x0);
    if (*(char *)(param_1 + relative) == '\0') {
      iVar10 = *(int *)(param_1 + t);
      ppuVar11 = &PTR_height_0032094c;
      piVar6 = (int *)PTR_width_00320960;
      goto LAB_000877f8;
    }
    iVar7 = *(int *)(param_1 + t);
    iVar10 = *(int *)PTR_width_00320960;
    ppuVar11 = &PTR_height_0032094c;
    break;
  case 2:
    uVar13 = CONCAT44(uVar14,(param_3->field3_0xc).field0.field0_0x0);
    if (*(char *)(param_1 + relative) == '\0') {
      iVar10 = *(int *)(param_1 + t);
      ppuVar11 = &PTR_scaleY_0032095c;
      piVar6 = (int *)PTR_scaleX_00320958;
      goto LAB_000877f8;
    }
    iVar7 = *(int *)(param_1 + t);
    iVar10 = *(int *)PTR_scaleX_00320958;
    ppuVar11 = &PTR_scaleY_0032095c;
    break;
  case 3:
    fVar12 = (param_3->field3_0xc).field0.field0_0x0;
    if (*(char *)(param_1 + relative) == '\0') {
      *(float *)(*(int *)(*(int *)(param_1 + t) + Timeline::element) + *(int *)PTR_rotation_003209c0
                ) = fVar12;
      return;
    }
    uVar13 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)(param_1 + elementPrevState + 0xc)),
                            CONCAT44(uVar14,fVar12),2);
    uVar14 = (undefined4)uVar13;
    iVar8 = *(int *)(*(int *)(param_1 + t) + Timeline::element);
    iVar10 = *(int *)PTR_rotation_003209c0;
    goto LAB_00087622;
  case 4:
    if (*(char *)(param_1 + relative) == '\0') {
      fVar12 = (param_3->field3_0xc).field4.field0_0x0.field2_0x8;
      fVar1 = (param_3->field3_0xc).field4.field0_0x0.field3_0xc;
      pPVar4 = (PosParams *)
               (*(int *)(*(int *)(param_1 + t) + Timeline::element) + *(int *)PTR_color_003209b4);
      *pPVar4 = (param_3->field3_0xc).field0;
      pPVar4[1].field0_0x0 = fVar12;
      pPVar4[1].field1_0x4 = fVar1;
      return;
    }
    iVar10 = elementPrevState + param_1;
    uVar13 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)(iVar10 + 0xc)),
                            CONCAT44(uVar14,(param_3->field3_0xc).field0.field0_0x0),2);
    *(int *)(*(int *)(*(int *)(param_1 + t) + Timeline::element) + *(int *)PTR_color_003209b4) =
         (int)uVar13;
    uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*(undefined4 *)(iVar10 + 0x10)
                                    ),CONCAT44(in_s3,(param_3->field3_0xc).field0.field1_0x4),2);
    *(int *)(*(int *)(*(int *)(param_1 + iVar8) + Timeline::element) + *(int *)puVar2 + 4) =
         (int)uVar13;
    uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*(undefined4 *)(iVar10 + 0x14)
                                    ),
                            CONCAT44(in_s3,(param_3->field3_0xc).field4.field0_0x0.field2_0x8),2);
    *(int *)(*(int *)(*(int *)(param_1 + iVar8) + Timeline::element) + *(int *)puVar2 + 8) =
         (int)uVar13;
    uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*(undefined4 *)(iVar10 + 0x18)
                                    ),
                            CONCAT44(in_s3,(param_3->field3_0xc).field4.field0_0x0.field3_0xc),2);
    *(int *)(*(int *)(*(int *)(param_1 + iVar8) + Timeline::element) + *(int *)puVar2 + 0xc) =
         (int)uVar13;
    return;
  case 5:
    IVar3 = _objc_msgSend((ID)(param_3->field3_0xc).field0.field0_0x0,PTR_s_count_00382254);
    op_00 = PTR_s_handleAction__003833f4;
    puVar2 = PTR_s_objectAtIndex__00382410;
    if (0 < (int)IVar3) {
      iVar8 = 0;
      do {
        IVar3 = _objc_msgSend((ID)(param_3->field3_0xc).field0.field0_0x0,puVar2,iVar8);
        _objc_msgSend(*(ID *)(IVar3 + Action::actionTarget),op_00,
                      *(undefined4 *)(IVar3 + Action::data),
                      *(undefined4 *)(IVar3 + Action::data + 4),
                      *(undefined4 *)(IVar3 + Action::data + 8));
        IVar3 = _objc_msgSend((ID)(param_3->field3_0xc).field0.field0_0x0,op);
        iVar8 = iVar8 + 1;
      } while (iVar8 < (int)IVar3);
    }
  default:
    goto switchD_00087480_default;
  }
  iVar5 = elementPrevState + param_1;
  uVar13 = FloatVectorAdd(CONCAT44(in_s3,*(undefined4 *)(iVar5 + 0xc)),uVar13,2);
  piVar6 = (int *)*ppuVar11;
  *(int *)(iVar10 + *(int *)(iVar7 + Timeline::element)) = (int)uVar13;
  iVar10 = *piVar6;
  iVar8 = *(int *)(*(int *)(param_1 + iVar8) + Timeline::element);
  uVar13 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar13 >> 0x20),*(undefined4 *)(iVar5 + 0x10)),
                          CONCAT44(in_s3,(param_3->field3_0xc).field0.field1_0x4),2);
  uVar14 = (undefined4)uVar13;
LAB_00087622:
  *(undefined4 *)(iVar8 + iVar10) = uVar14;
switchD_00087480_default:
  return;
}



// ===== -[TimelineTrack setKeyFrameFromElement:] @ 0x87895 =====

/* Function Stack Size: 0xc bytes */

void __thiscall
TimelineTrack::setKeyFrameFromElement_(TimelineTrack *this,ID param_1,SEL param_2,KeyFrame *param_3)

{
  int iVar1;
  undefined8 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  int iVar6;
  undefined **ppuVar7;
  undefined8 uVar8;
  
  iVar1 = t;
  switch(*(undefined4 *)(this + type)) {
  case 0:
    ppuVar7 = &PTR_y_00320968;
    puVar4 = (undefined4 *)
             (*(int *)(*(int *)(this + t) + Timeline::element) + *(int *)PTR_x_00320964);
    goto LAB_0008796e;
  case 1:
    iVar3 = *(int *)PTR_width_00320960;
    iVar6 = *(int *)(*(int *)(this + t) + Timeline::element);
    ppuVar7 = &PTR_height_0032094c;
    break;
  case 2:
    iVar3 = *(int *)PTR_scaleX_00320958;
    iVar6 = *(int *)(*(int *)(this + t) + Timeline::element);
    ppuVar7 = &PTR_scaleY_0032095c;
    break;
  case 3:
    *(undefined4 *)(param_2 + 0xc) =
         *(undefined4 *)
          (*(int *)(*(int *)(this + t) + Timeline::element) + *(int *)PTR_rotation_003209c0);
    return;
  case 4:
    puVar2 = (undefined8 *)
             (*(int *)(*(int *)(this + t) + Timeline::element) + *(int *)PTR_color_003209b4);
    uVar8 = puVar2[1];
    *(undefined8 *)(param_2 + 0xc) = *puVar2;
    *(undefined8 *)(param_2 + 0x14) = uVar8;
    return;
  default:
    return;
  }
  puVar4 = (undefined4 *)(iVar3 + iVar6);
LAB_0008796e:
  piVar5 = (int *)*ppuVar7;
  *(undefined4 *)(param_2 + 0xc) = *puVar4;
  *(undefined4 *)(param_2 + 0x10) =
       *(undefined4 *)(*(int *)(*(int *)(this + iVar1) + Timeline::element) + *piVar5);
  return;
}



// ===== -[TimelineTrack initKeyFrameStepFrom:To:withTime:] @ 0x87a09 =====

/* Function Stack Size: 0x14 bytes */

void TimelineTrack::initKeyFrameStepFrom_To_withTime_
               (ID param_1,SEL param_2,KeyFrame *param_3,KeyFrame *param_4,float param_5)

{
  undefined *puVar1;
  undefined1 (*pauVar2) [16];
  int iVar3;
  uint uVar4;
  SEL pcVar5;
  int iVar6;
  float *pfVar7;
  undefined8 uVar8;
  undefined1 in_register_00000304 [12];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar43 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined4 extraout_s5;
  float in_stack_00000000;
  
  puVar1 = PTR_s_setKeyFrameFromElement__00383620;
  pfVar7 = (float *)(param_1 + keyFrameTimeLeft);
  auVar47._4_12_ = in_register_00000304;
  auVar47._0_4_ = in_stack_00000000;
  pcVar5 = (SEL)(param_1 + elementPrevState);
  *pfVar7 = in_stack_00000000;
  auVar9._0_8_ = auVar47._0_8_;
  auVar9._8_8_ = in_register_00000304._4_8_;
  setKeyFrameFromElement_((TimelineTrack *)param_1,(ID)puVar1,pcVar5,param_4);
  setElementFromKeyFrame_(param_1,PTR_s_setElementFromKeyFrame__00383610,param_3);
  iVar6 = type;
  auVar10._4_12_ = auVar9._4_12_;
  auVar11._12_4_ = auVar9._12_4_;
  switch(*(undefined4 *)(param_1 + type)) {
  case 0:
  case 1:
  case 2:
    auVar10._0_4_ = (param_3->field3_0xc).field0.field0_0x0;
    auVar11._0_8_ = auVar10._0_8_;
    auVar11._8_4_ = (param_4->field3_0xc).field0.field0_0x0;
    auVar12._8_8_ = auVar11._8_8_;
    auVar12._0_8_ = FloatVectorSub(auVar12._8_8_,auVar11._0_8_,2,0x20);
    auVar13._4_12_ = auVar12._4_12_;
    auVar13._0_4_ = (float)auVar12._0_8_ / *pfVar7;
    iVar3 = currentStepPerSecond + param_1;
    *(float *)(iVar3 + 0xc) = auVar13._0_4_;
    auVar14._0_8_ = auVar13._0_8_;
    auVar14._8_4_ = (param_3->field3_0xc).field0.field1_0x4;
    auVar14._12_4_ = auVar11._12_4_;
    auVar15._4_12_ = auVar14._4_12_;
    auVar15._0_4_ = *pfVar7;
    auVar16._0_8_ = auVar15._0_8_;
    auVar16._8_8_ =
         FloatVectorSub(CONCAT44(extraout_s5,(param_4->field3_0xc).field0.field1_0x4),auVar14._8_8_,
                        2,0x20);
    auVar10._4_12_ = auVar16._4_12_;
    *(float *)(iVar3 + 0x10) = (float)auVar16._8_8_ / auVar15._0_4_;
    break;
  case 3:
    auVar17._0_4_ = (param_3->field3_0xc).field0.field0_0x0;
    auVar17._4_12_ = auVar10._4_12_;
    auVar18._0_8_ = auVar17._0_8_;
    auVar18._8_4_ = (param_4->field3_0xc).field0.field0_0x0;
    auVar18._12_4_ = auVar11._12_4_;
    auVar19._8_8_ = auVar18._8_8_;
    auVar19._0_8_ = FloatVectorSub(auVar19._8_8_,auVar18._0_8_,2,0x20);
    auVar10._4_12_ = auVar19._4_12_;
    *(float *)(currentStepPerSecond + param_1 + 0xc) = (float)auVar19._0_8_ / *pfVar7;
    break;
  case 4:
    auVar20._0_4_ = (param_3->field3_0xc).field0.field0_0x0;
    auVar20._4_12_ = auVar10._4_12_;
    auVar21._0_8_ = auVar20._0_8_;
    auVar21._8_4_ = (param_4->field3_0xc).field0.field0_0x0;
    auVar21._12_4_ = auVar11._12_4_;
    auVar22._8_8_ = auVar21._8_8_;
    auVar22._0_8_ = FloatVectorSub(auVar22._8_8_,auVar21._0_8_,2,0x20);
    auVar23._4_12_ = auVar22._4_12_;
    auVar23._0_4_ = (float)auVar22._0_8_ / *pfVar7;
    iVar3 = currentStepPerSecond + param_1;
    *(float *)(iVar3 + 0xc) = auVar23._0_4_;
    auVar24._0_8_ = auVar23._0_8_;
    auVar24._8_4_ = (param_3->field3_0xc).field0.field1_0x4;
    auVar24._12_4_ = auVar11._12_4_;
    auVar25._4_12_ = auVar24._4_12_;
    auVar25._0_4_ = *pfVar7;
    auVar26._0_8_ = auVar25._0_8_;
    auVar26._8_8_ =
         FloatVectorSub(CONCAT44(extraout_s5,(param_4->field3_0xc).field0.field1_0x4),auVar24._8_8_,
                        2,0x20);
    auVar27._4_12_ = auVar26._4_12_;
    auVar27._0_4_ = (float)auVar26._8_8_ / auVar25._0_4_;
    *(float *)(iVar3 + 0x10) = auVar27._0_4_;
    auVar28._12_4_ = (undefined4)((ulonglong)auVar26._8_8_ >> 0x20);
    auVar28._0_8_ = auVar27._0_8_;
    auVar28._8_4_ = (param_3->field3_0xc).field4.field0_0x0.field2_0x8;
    auVar29._4_12_ = auVar28._4_12_;
    auVar29._0_4_ = *pfVar7;
    auVar30._0_8_ = auVar29._0_8_;
    auVar30._8_8_ =
         FloatVectorSub(CONCAT44(extraout_s5,(param_4->field3_0xc).field4.field0_0x0.field2_0x8),
                        auVar28._8_8_,2,0x20);
    auVar31._4_12_ = auVar30._4_12_;
    auVar31._0_4_ = (float)auVar30._8_8_ / auVar29._0_4_;
    *(float *)(iVar3 + 0x14) = auVar31._0_4_;
    auVar32._12_4_ = (undefined4)((ulonglong)auVar30._8_8_ >> 0x20);
    auVar32._0_8_ = auVar31._0_8_;
    auVar32._8_4_ = (param_3->field3_0xc).field4.field0_0x0.field3_0xc;
    auVar33._4_12_ = auVar32._4_12_;
    auVar33._0_4_ = *pfVar7;
    auVar34._0_8_ = auVar33._0_8_;
    auVar34._8_8_ =
         FloatVectorSub(CONCAT44(extraout_s5,(param_4->field3_0xc).field4.field0_0x0.field3_0xc),
                        auVar32._8_8_,2,0x20);
    auVar10._4_12_ = auVar34._4_12_;
    *(float *)(iVar3 + 0x18) = (float)auVar34._8_8_ / auVar33._0_4_;
  }
  uVar4 = param_4->field2_0x8;
  if ((uVar4 & 0xfffffffe) == 2) {
    auVar44._8_8_ = auVar10._8_8_;
    switch(*(undefined4 *)(param_1 + iVar6)) {
    case 0:
    case 1:
    case 2:
      iVar6 = currentStepPerSecond + param_1;
      auVar35._0_4_ = *(undefined4 *)(iVar6 + 0xc);
      auVar35._4_12_ = auVar10._4_12_;
      auVar36._0_8_ = FloatVectorAdd(auVar35._0_8_,auVar35._0_8_,2);
      *(float *)(iVar6 + 0xc) = (float)auVar36._0_8_;
      auVar36._12_4_ = auVar10._12_4_;
      auVar36._8_4_ = *(undefined4 *)(iVar6 + 0x10);
      auVar37._8_8_ = FloatVectorAdd(auVar36._8_8_,auVar36._8_8_,2);
      auVar37._0_8_ = auVar36._0_8_;
      *(int *)(iVar6 + 0x10) = (int)auVar37._8_8_;
      auVar38._4_12_ = auVar37._4_12_;
      iVar3 = currentStepAcceleration + param_1;
      *(float *)(iVar3 + 0xc) = (float)auVar36._0_8_ / *pfVar7;
      auVar38._0_4_ = *(float *)(iVar6 + 0x10) / *pfVar7;
      *(float *)(iVar3 + 0x10) = auVar38._0_4_;
      auVar39._0_8_ = auVar38._0_8_;
      auVar39._8_8_ = auVar37._8_8_;
      if (uVar4 == 2) {
        *(undefined4 *)(iVar6 + 0xc) = 0;
        *(undefined4 *)(iVar6 + 0x10) = 0;
      }
      else {
        auVar40._4_12_ = auVar39._4_12_;
        auVar40._0_4_ = *(undefined4 *)(iVar3 + 0xc);
        auVar41._0_8_ = FloatVectorNeg(auVar40._0_8_,2,2);
        auVar41._8_8_ = auVar37._8_8_;
        *(int *)(iVar3 + 0xc) = (int)auVar41._0_8_;
        auVar42._4_12_ = auVar41._4_12_;
        auVar42._0_4_ = *(undefined4 *)(iVar3 + 0x10);
        uVar8 = FloatVectorNeg(auVar42._0_8_,2,2);
        *(int *)(iVar3 + 0x10) = (int)uVar8;
      }
      break;
    case 3:
      iVar6 = currentStepPerSecond + param_1;
      auVar43._0_4_ = *(undefined4 *)(iVar6 + 0xc);
      auVar43._4_12_ = auVar10._4_12_;
      auVar44._0_8_ = FloatVectorAdd(auVar43._0_8_,auVar43._0_8_,2);
      *(float *)(iVar6 + 0xc) = (float)auVar44._0_8_;
      auVar45._4_12_ = auVar44._4_12_;
      auVar45._0_4_ = (float)auVar44._0_8_ / *pfVar7;
      iVar3 = currentStepAcceleration + param_1;
      *(float *)(iVar3 + 0xc) = auVar45._0_4_;
      auVar46._0_8_ = auVar45._0_8_;
      auVar46._8_8_ = auVar44._8_8_;
      if (uVar4 == 2) {
        *(undefined4 *)(iVar6 + 0xc) = 0;
      }
      else {
        auVar48._4_12_ = auVar46._4_12_;
        auVar48._0_4_ = *(undefined4 *)(iVar3 + 0xc);
        uVar8 = FloatVectorNeg(auVar48._0_8_,2,2);
        *(int *)(iVar3 + 0xc) = (int)uVar8;
      }
      break;
    case 4:
      iVar3 = currentStepPerSecond + param_1;
      pauVar2 = (undefined1 (*) [16])(iVar3 + 0xc);
      auVar47 = FloatVectorAdd(*pauVar2,*pauVar2,2);
      *(longlong *)*pauVar2 = auVar47._0_8_;
      *(longlong *)(iVar3 + 0x14) = auVar47._8_8_;
      iVar6 = currentStepAcceleration + param_1;
      *(float *)(iVar6 + 0xc) = auVar47._0_4_ / *pfVar7;
      *(float *)(iVar6 + 0x10) = *(float *)(iVar3 + 0x10) / *pfVar7;
      *(float *)(iVar6 + 0x14) = *(float *)(iVar3 + 0x14) / *pfVar7;
      *(float *)(iVar6 + 0x18) = *(float *)(iVar3 + 0x18) / *pfVar7;
      if (uVar4 == 2) {
        auVar47 = (undefined1  [16])0x0;
      }
      else {
        pauVar2 = (undefined1 (*) [16])(iVar6 + 0xc);
        auVar47 = FloatVectorNeg(*pauVar2,2,2);
      }
      *(longlong *)*pauVar2 = auVar47._0_8_;
      *(longlong *)(*pauVar2 + 8) = auVar47._8_8_;
    }
  }
  iVar6 = overrun;
  if (0.0 < *(float *)(param_1 + overrun)) {
    FUN_000860f8(param_1,*(float *)(param_1 + overrun));
    *(undefined4 *)(param_1 + iVar6) = 0;
  }
  return;
}



// ===== -[TimelineTrack initActionKeyFrame:andTime:] @ 0x87cfd =====

/* Function Stack Size: 0x10 bytes */

void TimelineTrack::initActionKeyFrame_andTime_
               (ID param_1,SEL param_2,KeyFrame *param_3,float param_4)

{
  undefined *puVar1;
  int iVar2;
  undefined4 in_r3;
  
  puVar1 = PTR_s_setElementFromKeyFrame__00383610;
  *(undefined4 *)(param_1 + keyFrameTimeLeft) = in_r3;
  setElementFromKeyFrame_(param_1,puVar1,param_3);
  iVar2 = overrun;
  if (*(float *)(param_1 + overrun) <= 0.0) {
    return;
  }
  FUN_00085d20(param_1,*(float *)(param_1 + overrun));
  *(undefined4 *)(param_1 + iVar2) = 0;
  return;
}



