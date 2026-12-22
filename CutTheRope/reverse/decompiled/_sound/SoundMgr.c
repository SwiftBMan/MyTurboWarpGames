// Cut the Rope 2.6 (iOS) -[ SoundMgr ] decompiled by Ghidra

// ===== -[SoundMgr init] @ 0xdf661 =====

/* Function Stack Size: 0x8 bytes */

ID SoundMgr::init(ID param_1,SEL param_2)

{
  int iVar1;
  ID self;
  void *pvVar2;
  int iVar3;
  undefined4 local_20;
  ID local_1c;
  undefined *local_18;
  
  iVar1 = isSoundError;
  *(undefined1 *)(param_1 + isSoundError) = 0;
  local_18 = PTR_SoundMgr_00388ba4;
  local_1c = param_1;
  self = NSObject::init((ID)&local_1c,PTR_s_init_00382150);
  if (self == 0) {
    return 0;
  }
  *(undefined4 *)(self + avPlayer) = 0;
  pvVar2 = _malloc(0x140);
  iVar3 = channels;
  *(void **)(self + channels) = pvVar2;
  _bzero(pvVar2,0x140);
  if (*(int *)(self + iVar3) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x27,"-[SoundMgr init]");
  }
  iVar3 = sourcePos;
  *(undefined4 *)(self + sourcePos) = 0;
  *(undefined4 *)(iVar3 + self + 4) = 0xc28c0000;
  iVar3 = listenerPos;
  *(undefined4 *)(self + listenerPos) = 0;
  *(undefined4 *)(iVar3 + self + 4) = 0;
  *(undefined4 *)(self + listenerRotation) = 0;
  iVar3 = _AudioSessionInitialize(0,0,0,self);
  if (iVar3 == 0) {
    local_20 = 0x616d6269;
    iVar3 = _AudioSessionSetProperty(0x61636174,4,&local_20);
    if (iVar3 == 0) {
      iVar3 = _AudioSessionSetActive(1);
      if (iVar3 != 0) {
        *(undefined1 *)(self + iVar1) = 1;
      }
      goto LAB_000df75e;
    }
  }
  *(undefined1 *)(self + iVar1) = 1;
LAB_000df75e:
  NSObject::initOpenAL(self,PTR_s_initOpenAL_0038443c);
  return self;
}



// ===== -[SoundMgr isExternalAudioPlaying] @ 0xdf789 =====

/* Function Stack Size: 0x8 bytes */

bool SoundMgr::isExternalAudioPlaying(ID param_1,SEL param_2)

{
  undefined4 local_10;
  int local_c;
  
  local_c = 0;
  local_10 = 4;
  _AudioSessionGetProperty(0x6f746872,&local_10,&local_c);
  return (uint)(local_c != 0);
}



// ===== -[SoundMgr dealloc] @ 0xdf7b5 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  void *pvVar2;
  ID self;
  ID local_20;
  undefined *local_1c;
  
  teardownOpenAL(param_1,PTR_s_teardownOpenAL_00384440);
  pvVar2 = *(void **)(param_1 + channels);
  if (pvVar2 == (void *)0x0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x6f,"-[SoundMgr dealloc]");
    pvVar2 = *(void **)(param_1 + channels);
  }
  _free(pvVar2);
  iVar1 = avPlayer;
  self = _objc_msgSend(*(ID *)(param_1 + avPlayer),PTR_s_delegate_0038223c);
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_release_00382168);
  _objc_msgSend(self,op);
  local_1c = PTR_SoundMgr_00388ba4;
  local_20 = param_1;
  NSObject::dealloc((ID)&local_20,PTR_s_dealloc_00382188);
  return;
}



// ===== -[SoundMgr setVolume:forChannel:] @ 0xdf875 =====

/* Function Stack Size: 0x10 bytes */

void SoundMgr::setVolume_forChannel_(ID param_1,SEL param_2,float param_3,int param_4)

{
  int iVar1;
  uint in_r3;
  
  if (0xf < in_r3) {
    param_3 = (float)FUN_0006462c(&cf_Assert,
                                  "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                                  ,0x7b,"-[SoundMgr setVolume:forChannel:]");
  }
  iVar1 = *(int *)(param_1 + channels);
  *(int *)(iVar1 + in_r3 * 0x14 + 8) = param_4;
                    /* WARNING: Could not recover jumptable at 0x00287782. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287784 + DAT_00287784))
            (param_3,*(undefined4 *)(iVar1 + in_r3 * 0x14),0x100a,param_4);
  return;
}



// ===== -[SoundMgr initSources] @ 0xdf8e5 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::initSources(ID param_1,SEL param_2)

{
  int iVar1;
  SEL extraout_r1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  
  iVar1 = channels;
  iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  local_24 = iVar3;
  if (*(char *)(param_1 + isSoundError) == '\0') {
    iVar2 = 0;
    uVar4 = *(undefined4 *)(sourcePos + param_1);
    local_2c = ((undefined4 *)(sourcePos + param_1))[1];
    local_28 = 0x41c80000;
    local_30 = uVar4;
    do {
      _alGenSources(uVar4,1,*(int *)(param_1 + iVar1) + iVar2);
      _alSourcefv(*(undefined4 *)(*(int *)(param_1 + iVar1) + iVar2),0x1004,&local_30);
      _alSourcef(*(undefined4 *)(*(int *)(param_1 + iVar1) + iVar2),0x1020,0x42480000);
      uVar4 = _alGetError();
      iVar2 = iVar2 + 0x14;
      param_2 = extraout_r1;
    } while (iVar2 != 0x140);
  }
  if (iVar3 - local_24 != 0) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(iVar3 - local_24,param_2);
  }
  return;
}



// ===== -[SoundMgr initOpenAL] @ 0xdf99d =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::initOpenAL(ID param_1,SEL param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + isSoundError) != '\0') {
    return;
  }
  iVar1 = _alcOpenDevice(0);
  *(int *)(param_1 + newDevice) = iVar1;
  if (iVar1 != 0) {
    iVar1 = _alcCreateContext(iVar1,0);
    *(int *)(param_1 + newContext) = iVar1;
    if (iVar1 != 0) {
      _alcMakeContextCurrent();
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_initSources_00384444);
  return;
}



// ===== -[SoundMgr suspend] @ 0xdfa01 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::suspend(ID param_1,SEL param_2)

{
  _alcMakeContextCurrent(0);
  _alcSuspendContext(*(undefined4 *)(param_1 + newContext));
                    /* WARNING: Could not recover jumptable at 0x0028778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287790 + DAT_00287790))();
  return;
}



// ===== -[SoundMgr resume] @ 0xdfa29 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::resume(ID param_1,SEL param_2)

{
  int iVar1;
  
  _AudioSessionSetActive(1);
  iVar1 = newContext;
  _alcMakeContextCurrent(*(undefined4 *)(param_1 + newContext));
  _alcProcessContext(*(undefined4 *)(param_1 + iVar1));
  _objc_msgSend(*(ID *)(param_1 + avPlayer),PTR_s_play_00384284);
                    /* WARNING: Could not recover jumptable at 0x0028778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287790 + DAT_00287790))();
  return;
}



// ===== -[SoundMgr teardownOpenAL] @ 0xdfa75 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::teardownOpenAL(ID param_1,SEL param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = channels;
  iVar4 = 0;
  do {
    _alDeleteSources(1,*(int *)(param_1 + iVar1) + iVar4);
    iVar4 = iVar4 + 0x14;
  } while (iVar4 != 0x140);
  uVar2 = _alcGetCurrentContext();
  uVar3 = _alcGetContextsDevice();
  _alcDestroyContext(uVar2);
  _alcCloseDevice(uVar3);
                    /* WARNING: Could not recover jumptable at 0x0028778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287790 + DAT_00287790))();
  return;
}



// ===== -[SoundMgr bind:] @ 0xdfabd =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::bind_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  IVar4 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar4 = _objc_msgSend(IVar4,PTR_s_getResource__0038232c,param_3);
  if (IVar4 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0xe7,"-[SoundMgr bind:]");
  }
  iVar3 = channels;
  puVar2 = PTR_looped_00321188;
  puVar1 = PTR_buffer_00321184;
  iVar7 = 0;
  do {
    iVar5 = *(int *)(param_1 + iVar3);
    iVar6 = iVar5 + iVar7;
    if (*(int *)(iVar6 + 4) == 0) {
      *(undefined4 *)(iVar6 + 4) = *(undefined4 *)(IVar4 + *(int *)puVar1);
      _alSourcei(*(undefined4 *)(iVar5 + iVar7),0x1009);
      _alSourcei(*(undefined4 *)(*(int *)(param_1 + iVar3) + iVar7),0x1007,
                 *(undefined1 *)(IVar4 + *(int *)puVar2));
    }
    iVar7 = iVar7 + 0x14;
  } while (iVar7 != 0x140);
  return;
}



// ===== -[SoundMgr stopAllSounds] @ 0xdfb8d =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::stopAllSounds(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = channels;
  iVar3 = 0;
  iVar2 = *(int *)(param_1 + channels);
  do {
    if (*(int *)(iVar2 + iVar3 + 4) != 0) {
      _alSourceStop(*(undefined4 *)(iVar2 + iVar3));
      iVar2 = *(int *)(param_1 + iVar1);
      *(undefined1 *)(iVar2 + iVar3 + 0x10) = 0;
    }
    iVar3 = iVar3 + 0x14;
  } while (iVar3 != 0x140);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_stopAVPlayer_00383340);
  return;
}



// ===== -[SoundMgr playLowPrioritySound:atChannel:Looped:] @ 0xdfbe1 =====

/* Function Stack Size: 0x14 bytes */

void SoundMgr::playLowPrioritySound_atChannel_Looped_
               (ID param_1,SEL param_2,int param_3,int param_4,bool param_5)

{
  int local_18;
  
  _alGetSourcei(*(undefined4 *)(*(int *)(param_1 + channels) + param_4 * 0x14),0x1010,&local_18);
  if (local_18 != 0x1012) {
    playSound_atChannel_Looped_
              (param_1,PTR_s_playSound_atChannel_Looped__00383334,param_3,param_4,param_5);
  }
  return;
}



// ===== -[SoundMgr playSound:atChannel:Looped:] @ 0xdfc35 =====

/* Function Stack Size: 0x14 bytes */

void SoundMgr::playSound_atChannel_Looped_
               (ID param_1,SEL param_2,int param_3,int param_4,bool param_5)

{
  undefined *puVar1;
  ID IVar2;
  int iVar3;
  int iVar4;
  
  if (*(char *)(param_1 + isSoundError) != '\0') {
    return;
  }
  IVar2 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar2 = _objc_msgSend(IVar2,PTR_s_getResource__0038232c,param_3);
  if (IVar2 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x112,"-[SoundMgr playSound:atChannel:Looped:]");
  }
  puVar1 = PTR_looped_00321188;
  *(char *)(IVar2 + *(int *)PTR_looped_00321188) = (char)param_5;
  iVar3 = *(int *)(param_1 + channels);
  if (*(int *)(iVar3 + param_4 * 0x14 + 4) == 0) {
    iVar4 = 0;
  }
  else {
    _alSourceStop(*(undefined4 *)(iVar3 + param_4 * 0x14));
    iVar3 = *(int *)(param_1 + channels);
    iVar4 = *(int *)(iVar3 + param_4 * 0x14 + 4);
  }
  if (iVar4 != *(int *)(IVar2 + *(int *)PTR_buffer_00321184)) {
    *(int *)(iVar3 + param_4 * 0x14 + 4) = *(int *)(IVar2 + *(int *)PTR_buffer_00321184);
    _alSourcei(*(undefined4 *)(iVar3 + param_4 * 0x14),0x1009);
    iVar3 = *(int *)(param_1 + channels);
  }
  _alSourcei(*(undefined4 *)(iVar3 + param_4 * 0x14),0x1007,*(undefined1 *)(IVar2 + *(int *)puVar1))
  ;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playChannel__00384448,param_4);
  return;
}



// ===== -[SoundMgr isChannelPlaying:] @ 0xdfd59 =====

/* Function Stack Size: 0xc bytes */

bool SoundMgr::isChannelPlaying_(ID param_1,SEL param_2,int param_3)

{
  int local_c;
  
  _alGetSourcei(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14),0x1010,&local_c);
  return (uint)(local_c == 0x1012);
}



// ===== -[SoundMgr isChannelPaused:] @ 0xdfd91 =====

/* Function Stack Size: 0xc bytes */

bool SoundMgr::isChannelPaused_(ID param_1,SEL param_2,int param_3)

{
  int local_c;
  
  _alGetSourcei(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14),0x1010,&local_c);
  return (uint)(local_c == 0x1013);
}



// ===== -[SoundMgr playChannel:] @ 0xdfdc9 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::playChannel_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  
  iVar1 = channels;
  _alSourcePlay(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14));
  _alGetError();
  *(undefined1 *)(*(int *)(param_1 + iVar1) + param_3 * 0x14 + 0x10) = 1;
  return;
}



// ===== -[SoundMgr playSound:Looped:] @ 0xdfdf9 =====

/* Function Stack Size: 0x10 bytes */

void SoundMgr::playSound_Looped_(ID param_1,SEL param_2,int param_3,bool param_4)

{
  ID IVar1;
  
  IVar1 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar1 = _objc_msgSend(IVar1,PTR_s_getResource__0038232c,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x13f,"-[SoundMgr playSound:Looped:]");
  }
  *(char *)(IVar1 + *(int *)PTR_looped_00321188) = (char)param_4;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playSound__00382698,param_3);
  return;
}



// ===== -[SoundMgr playSound:inChannelFrom:To:Looped:] @ 0xdfe8d =====

/* Function Stack Size: 0x18 bytes */

void SoundMgr::playSound_inChannelFrom_To_Looped_
               (ID param_1,SEL param_2,int param_3,int param_4,int param_5,bool param_6)

{
  ID IVar1;
  
  IVar1 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar1 = _objc_msgSend(IVar1,PTR_s_getResource__0038232c,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x147,"-[SoundMgr playSound:inChannelFrom:To:Looped:]");
  }
  *(char *)(IVar1 + *(int *)PTR_looped_00321188) = (char)param_6;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_playSound_inChannelFrom_To__0038331c,param_3,param_4);
  return;
}



// ===== -[SoundMgr playSound:inChannelFrom:To:] @ 0xdff29 =====

/* Function Stack Size: 0x14 bytes */

void SoundMgr::playSound_inChannelFrom_To_
               (ID param_1,SEL param_2,int param_3,int param_4,int param_5)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  ID IVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  if (*(char *)(param_1 + isSoundError) != '\0') {
    return;
  }
  IVar5 = Application::sharedResourceMgr
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
  IVar5 = _objc_msgSend(IVar5,PTR_s_getResource__0038232c,param_3);
  if (IVar5 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x151,"-[SoundMgr playSound:inChannelFrom:To:]");
  }
  iVar4 = channels;
  puVar3 = PTR_s_isChannelPlaying__00383330;
  puVar2 = PTR_buffer_00321184;
  if ((int)param_4 <= (int)param_5) {
    iVar10 = param_4 * 0x14;
    iVar7 = iVar10;
    iVar9 = param_4;
    do {
      iVar8 = *(int *)(*(int *)(param_1 + channels) + iVar7 + 4);
      if ((*(char *)(IVar5 + *(int *)PTR_stayOnChannel_0032118c) != '\0') &&
         (iVar8 == *(int *)(IVar5 + *(int *)PTR_buffer_00321184))) {
        _alSourceStop(*(undefined4 *)(*(int *)(param_1 + channels) + iVar7));
        goto LAB_000e00e0;
      }
      if (iVar8 == 0 || param_5 == iVar9) {
        if (iVar8 == 0) goto LAB_000e009e;
        iVar9 = param_4;
        goto LAB_000e003e;
      }
      iVar7 = iVar7 + 0x14;
      bVar1 = (int)iVar9 < (int)param_5;
      iVar9 = iVar9 + 1;
    } while (bVar1);
  }
  iVar9 = 0xffffffff;
  goto LAB_000e00e0;
  while( true ) {
    iVar10 = iVar10 + 0x14;
    bVar1 = (int)param_5 <= (int)iVar9;
    iVar9 = iVar9 + 1;
    if (bVar1) break;
LAB_000e003e:
    bVar6 = isChannelPlaying_(param_1,puVar3,iVar9);
    if (bVar6 == 0) {
      _alSourceStop(*(undefined4 *)(*(int *)(param_1 + iVar4) + iVar10));
      if (iVar9 != 0xffffffff) goto LAB_000e009e;
      break;
    }
  }
  FUN_0006462c(&cf_Toomanysoundsareplayingsimultaneosly,
               "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
               ,0x171,"-[SoundMgr playSound:inChannelFrom:To:]");
  iVar9 = 0xffffffff;
LAB_000e009e:
  iVar7 = *(int *)(param_1 + iVar4);
  *(undefined4 *)(iVar7 + iVar9 * 0x14 + 4) = *(undefined4 *)(IVar5 + *(int *)puVar2);
  _alSourcei(*(undefined4 *)(iVar7 + iVar9 * 0x14),0x1009);
  _alSourcei(*(undefined4 *)(*(int *)(param_1 + iVar4) + iVar9 * 0x14),0x1007,
             *(undefined1 *)(IVar5 + *(int *)PTR_looped_00321188));
LAB_000e00e0:
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_playChannel__00384448,iVar9);
  return;
}



// ===== -[SoundMgr playSound:] @ 0xe0101 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::playSound_(ID param_1,SEL param_2,int param_3)

{
  playSound_inChannelFrom_To_(param_1,PTR_s_playSound_inChannelFrom_To__0038331c,param_3,0,0xf);
  return;
}



// ===== -[SoundMgr vibrate] @ 0xe0121 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::vibrate(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x0028779a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_0028779c + DAT_0028779c))(0xfff);
  return;
}



// ===== -[SoundMgr stopSound:] @ 0xe0129 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::stopSound_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  int *piVar2;
  int iVar3;
  
  if (*(char *)(param_1 + isSoundError) == '\0') {
    IVar1 = Application::sharedResourceMgr
                      ((ID)PTR_Application_00387ed8,PTR_s_sharedResourceMgr_00382844);
    IVar1 = _objc_msgSend(IVar1,PTR_s_getResource__0038232c,param_3);
    if (IVar1 == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                   ,0x193,"-[SoundMgr stopSound:]");
    }
    iVar3 = 0;
    piVar2 = (int *)(*(int *)(param_1 + channels) + 4);
    while (*piVar2 != *(int *)(IVar1 + *(int *)PTR_buffer_00321184)) {
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 5;
      if (0xf < iVar3) {
        return;
      }
    }
    if (iVar3 != -1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_stopChannel__00383338);
      return;
    }
  }
  return;
}



// ===== -[SoundMgr pause] @ 0xe01ed =====

/* Function Stack Size: 0x8 bytes */

int __thiscall SoundMgr::pause(SoundMgr *this)

{
  undefined *puVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = channels;
  puVar1 = PTR_s_isChannelPlaying__00383330;
  iVar4 = 0;
  iVar5 = 0;
  do {
    bVar2 = isChannelPlaying_((ID)this,puVar1,iVar5);
    if (bVar2 == 1) {
      _alSourcePause(*(undefined4 *)(*(int *)(this + iVar3) + iVar4));
      _alGetError();
    }
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 0x14;
  } while (iVar5 != 0x10);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar3 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(this + avPlayer),PTR_s_stop_0038425c);
  return iVar3;
}



// ===== -[SoundMgr unpause] @ 0xe0261 =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::unpause(ID param_1,SEL param_2)

{
  undefined *puVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = channels;
  puVar1 = PTR_s_isChannelPaused__0038444c;
  iVar4 = 0;
  iVar5 = 0;
  do {
    bVar3 = isChannelPaused_(param_1,puVar1,iVar5);
    if (bVar3 == 1) {
      _alSourcePlay(*(undefined4 *)(*(int *)(param_1 + iVar2) + iVar4));
      _alGetError();
    }
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 0x14;
  } while (iVar5 != 0x10);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + avPlayer),PTR_s_play_00384284);
  return;
}



// ===== -[SoundMgr stopChannel:] @ 0xe02d5 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::stopChannel_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  SEL extraout_r1;
  
  if (0xf < param_3) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/SoundMgr.m"
                 ,0x1ca,"-[SoundMgr stopChannel:]");
    param_2 = extraout_r1;
  }
  iVar1 = channels;
  _alSourceStop(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14),param_2);
  _alGetError();
  *(undefined1 *)(*(int *)(param_1 + iVar1) + param_3 * 0x14 + 0x10) = 0;
  return;
}



// ===== -[SoundMgr pauseChannel:] @ 0xe0331 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::pauseChannel_(ID param_1,SEL param_2,int param_3)

{
  bool bVar1;
  
  bVar1 = isChannelPlaying_(param_1,PTR_s_isChannelPlaying__00383330,param_3);
  if (bVar1 == 1) {
    _alSourcePause(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14));
                    /* WARNING: Could not recover jumptable at 0x0028778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287790 + DAT_00287790))();
    return;
  }
  return;
}



// ===== -[SoundMgr unpauseChannel:] @ 0xe0375 =====

/* Function Stack Size: 0xc bytes */

void SoundMgr::unpauseChannel_(ID param_1,SEL param_2,int param_3)

{
  bool bVar1;
  
  bVar1 = isChannelPaused_(param_1,PTR_s_isChannelPaused__0038444c,param_3);
  if (bVar1 == 1) {
    _alSourcePlay(*(undefined4 *)(*(int *)(param_1 + channels) + param_3 * 0x14));
                    /* WARNING: Could not recover jumptable at 0x0028778e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287790 + DAT_00287790))();
    return;
  }
  return;
}



// ===== -[SoundMgr playWithAVPlayer:Looped:] @ 0xe03b9 =====

/* Function Stack Size: 0x10 bytes */

void SoundMgr::playWithAVPlayer_Looped_(ID param_1,SEL param_2,ID param_3,bool param_4)

{
  undefined *puVar1;
  undefined *self;
  int iVar2;
  ID IVar3;
  ID IVar4;
  undefined1 auStack_24 [4];
  
  self = PTR__OBJC_CLASS___NSURL_00387f94;
  puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
  IVar3 = NSBundle::mainBundle((ID)PTR__OBJC_CLASS___NSBundle_00387fd0,PTR_s_mainBundle_003828b0);
  IVar3 = NSBundle::resourcePath(IVar3,PTR_s_resourcePath_00384450);
  IVar3 = NSString::stringWithFormat_
                    ((ID)puVar1,PTR_s_stringWithFormat__003822e8,&cf______,IVar3,param_3);
  IVar3 = NSURL::fileURLWithPath_((ID)self,PTR_s_fileURLWithPath__003834dc,IVar3);
  iVar2 = avPlayer;
  IVar4 = _objc_msgSend(*(ID *)(param_1 + avPlayer),PTR_s_delegate_0038223c);
  puVar1 = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_release_00382168);
  _objc_msgSend(IVar4,puVar1);
  puVar1 = PTR_s_alloc_0038215c;
  IVar4 = AVAudioPlayer::alloc((ID)PTR__OBJC_CLASS___AVAudioPlayer_00388388,PTR_s_alloc_0038215c);
  IVar3 = AVAudioPlayer::initWithContentsOfURL_error_
                    (IVar4,PTR_s_initWithContentsOfURL_error__00384454,IVar3,auStack_24);
  *(ID *)(param_1 + iVar2) = IVar3;
  IVar4 = _objc_msgSend((ID)PTR_MyAVAudioPlayerDelegate_0038838c,puVar1);
  IVar4 = _objc_msgSend(IVar4,PTR_s_init_00382150);
  AVAudioPlayer::setDelegate_(IVar3,PTR_s_setDelegate__00382240,IVar4);
  _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_setNumberOfLoops__00384458,
                (int)(param_4 << 0x1f) >> 0x1f);
  if (*(ID *)(param_1 + iVar2) != 0) {
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_prepareToPlay_00384240);
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_play_00384284);
  }
  return;
}



// ===== -[SoundMgr stopAVPlayer] @ 0xe053d =====

/* Function Stack Size: 0x8 bytes */

void SoundMgr::stopAVPlayer(ID param_1,SEL param_2)

{
  undefined *op;
  int iVar1;
  ID self;
  
  iVar1 = avPlayer;
  _objc_msgSend(*(ID *)(param_1 + avPlayer),PTR_s_stop_0038425c);
  self = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_delegate_0038223c);
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_release_00382168);
  _objc_msgSend(self,op);
  *(undefined4 *)(param_1 + iVar1) = 0;
  return;
}



// ===== -[SoundMgr isAVPlayerPlaying] @ 0xe05a1 =====

/* Function Stack Size: 0x8 bytes */

bool SoundMgr::isAVPlayerPlaying(ID param_1,SEL param_2)

{
  ID IVar1;
  
  IVar1 = _objc_msgSend(*(ID *)(param_1 + avPlayer),PTR_s_isPlaying_0038445c);
  return (uint)((IVar1 & 0xff) != 0);
}



// ===== -[SoundMgr isSoundError] @ 0xe05cd =====

/* Function Stack Size: 0x8 bytes */

bool SoundMgr::isSoundError(ID param_1,SEL param_2)

{
  return *(byte *)(param_1 + isSoundError) & 1;
}



