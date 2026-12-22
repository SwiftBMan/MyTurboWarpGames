// Cut the Rope 2.6 (iOS) -[ Timeline ] decompiled by Ghidra

// ===== -[Timeline initWithMaxKeyFramesOnTrack:] @ 0x87d9d =====

/* Function Stack Size: 0xc bytes */

ID Timeline::initWithMaxKeyFramesOnTrack_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_Timeline_003889f8;
  local_18 = param_1;
  IVar1 = NSObject::init((ID)&local_18,PTR_s_init_00382150);
  if (IVar1 != 0) {
    if ((int)param_3 < 1) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                   ,0x305,"-[Timeline initWithMaxKeyFramesOnTrack:]");
    }
    *(int *)(IVar1 + maxKeyFrames) = param_3;
    *(undefined4 *)(IVar1 + time) = 0;
    *(undefined4 *)(IVar1 + length) = 0;
    *(undefined4 *)(IVar1 + loopsLimit) = 0xffffffff;
    *(undefined4 *)(IVar1 + state) = 0;
    *(undefined4 *)(IVar1 + timelineLoopType) = 0;
  }
  return IVar1;
}



// ===== -[Timeline dealloc] @ 0x87e59 =====

/* Function Stack Size: 0x8 bytes */

void Timeline::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  int iVar2;
  ID local_20;
  undefined *local_1c;
  
  op = PTR_s_release_00382168;
  iVar1 = 0;
  iVar2 = param_1 + tracks;
  do {
    _objc_msgSend(*(ID *)(iVar2 + iVar1 * 4),op);
    iVar1 = iVar1 + 1;
  } while (iVar1 != 6);
  local_1c = PTR_Timeline_003889f8;
  local_20 = param_1;
  NSObject::dealloc((ID)&local_20,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Timeline setTimelineLoopType:] @ 0x87ec1 =====

/* Function Stack Size: 0xc bytes */

void Timeline::setTimelineLoopType_(ID param_1,SEL param_2,int param_3)

{
  if (2 < *(uint *)(param_1 + timelineLoopType)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x31c,"-[Timeline setTimelineLoopType:]");
  }
  *(int *)(param_1 + timelineLoopType) = param_3;
  return;
}



// ===== -[Timeline addKeyFrame:] @ 0x87f09 =====

/* Function Stack Size: 0x24 bytes */

void Timeline::addKeyFrame_(ID param_1,SEL param_2,KeyFrame param_3)

{
  KeyFrame KVar1;
  int iVar2;
  int iVar3;
  
  if (param_3.field0_0x0 < 0.0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x322,"-[Timeline addKeyFrame:]");
  }
  iVar2 = *(int *)(tracks + param_1 + param_3.field1_0x4 * 4);
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)(iVar2 + TimelineTrack::keyFramesCount);
  }
  KVar1.field1_0x4 = param_3.field1_0x4;
  KVar1.field0_0x0 = param_3.field0_0x0;
  KVar1.field2_0x8 = param_3.field2_0x8;
  KVar1.field3_0xc.field4.field0_0x0 = param_3.field3_0xc.field4;
  setKeyFrame_At_(param_1,PTR_s_setKeyFrame_At__00383618,KVar1,iVar3);
  return;
}



// ===== -[Timeline setKeyFrame:At:] @ 0x87fad =====

/* Function Stack Size: 0x28 bytes */

void Timeline::setKeyFrame_At_(ID param_1,SEL param_2,KeyFrame param_3,int param_4)

{
  ID IVar1;
  int iVar2;
  
  if (param_3.field0_0x0 < 0.0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x32a,"-[Timeline setKeyFrame:At:]");
  }
  iVar2 = param_1 + tracks;
  IVar1 = *(ID *)(iVar2 + param_3.field1_0x4 * 4);
  if (IVar1 == 0) {
    IVar1 = _objc_msgSend((ID)PTR_TimelineTrack_003881ec,PTR_s_alloc_0038215c);
    IVar1 = TimelineTrack::initWithTimeline_Type_andMaxKeyFrames_
                      (IVar1,PTR_s_initWithTimeline_Type_andMaxKeyF_00383624,param_1,
                       param_3.field1_0x4,*(int *)(param_1 + maxKeyFrames));
    *(ID *)(iVar2 + param_3.field1_0x4 * 4) = IVar1;
    IVar1 = *(ID *)(tracks + param_1 + param_3.field1_0x4 * 4);
  }
  _objc_msgSend(IVar1,PTR_s_setKeyFrame_At__00383618,param_3.field0_0x0);
  return;
}



// ===== -[Timeline getTrack:] @ 0x880ad =====

/* Function Stack Size: 0xc bytes */

ID Timeline::getTrack_(ID param_1,SEL param_2,int param_3)

{
  if (5 < param_3) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x336,"-[Timeline getTrack:]");
  }
  return *(ID *)(tracks + param_1 + param_3 * 4);
}



// ===== -[Timeline playTimeline] @ 0x880f5 =====

/* Function Stack Size: 0x8 bytes */

void Timeline::playTimeline(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID self;
  int iVar2;
  int iVar3;
  float fVar4;
  
  if (*(int *)(param_1 + element) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x33e,"-[Timeline playTimeline]");
  }
  if (*(int *)(param_1 + state) != 2) {
    iVar3 = 0;
    *(undefined4 *)(param_1 + time) = 0;
    *(undefined1 *)(param_1 + timelineDirReverse) = 0;
    iVar1 = length;
    *(undefined4 *)(param_1 + length) = 0;
    op = PTR_s_updateRange_00383628;
    iVar2 = param_1 + tracks;
    do {
      self = *(ID *)(iVar2 + iVar3 * 4);
      if (self != 0) {
        _objc_msgSend(self,op);
        fVar4 = *(float *)(*(int *)(iVar2 + iVar3 * 4) + TimelineTrack::endTime);
        if (*(float *)(param_1 + iVar1) < fVar4) {
          *(float *)(param_1 + iVar1) = fVar4;
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 != 6);
  }
  *(undefined4 *)(param_1 + state) = 1;
  FUN_00086af8(param_1,0);
  return;
}



// ===== -[Timeline pauseTimeline] @ 0x881fd =====

/* Function Stack Size: 0x8 bytes */

void Timeline::pauseTimeline(ID param_1,SEL param_2)

{
  if (*(int *)(param_1 + state) != 1) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x359,"-[Timeline pauseTimeline]");
  }
  *(undefined4 *)(param_1 + state) = 2;
  return;
}



// ===== -[Timeline jumpToTrack:KeyFrame:] @ 0x88245 =====

/* Function Stack Size: 0x10 bytes */

void Timeline::jumpToTrack_KeyFrame_(ID param_1,SEL param_2,int param_3,int param_4)

{
  ID IVar1;
  int iVar2;
  bool bVar3;
  undefined4 extraout_s1;
  undefined8 uVar4;
  
  iVar2 = *(int *)(param_1 + state);
  bVar3 = iVar2 == 0;
  if (bVar3) {
    iVar2 = 2;
  }
  if (bVar3) {
    *(int *)(param_1 + state) = iVar2;
  }
  IVar1 = *(ID *)(tracks + param_1 + param_3 * 4);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/Timeline.m"
                 ,0x364,"-[Timeline jumpToTrack:KeyFrame:]");
    IVar1 = *(ID *)(tracks + param_1 + param_3 * 4);
  }
  IVar1 = _objc_msgSend(IVar1,PTR_s_getFrameTime__0038361c,param_4);
  uVar4 = FloatVectorSub(CONCAT44(IVar1,IVar1),CONCAT44(extraout_s1,*(undefined4 *)(param_1 + time))
                         ,2,0x20);
  FUN_00086af8(param_1,(int)uVar4);
  return;
}



// ===== -[Timeline stopTimeline] @ 0x882ed =====

/* Function Stack Size: 0x8 bytes */

void Timeline::stopTimeline(ID param_1,SEL param_2)

{
  *(undefined4 *)(param_1 + state) = 0;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_deactivateTracks_0038362c);
  return;
}



// ===== -[Timeline deactivateTracks] @ 0x8830d =====

/* Function Stack Size: 0x8 bytes */

void Timeline::deactivateTracks(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = param_1 + tracks;
  do {
    iVar2 = *(int *)(iVar1 + iVar3 * 4);
    iVar3 = iVar3 + 1;
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + TimelineTrack::state) = 0;
    }
  } while (iVar3 != 6);
  return;
}



// ===== -[Timeline delegate] @ 0x88345 =====

/* Function Stack Size: 0x8 bytes */

ID Timeline::delegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + delegate);
}



// ===== -[Timeline setDelegate:] @ 0x88355 =====

/* Function Stack Size: 0xc bytes */

void Timeline::setDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + delegate) = param_3;
  return;
}



