// Cut the Rope 2.6 (iOS) -[ OALSound ] decompiled by Ghidra

// ===== -[OALSound initWithPath:] @ 0x7b9d5 =====

/* Function Stack Size: 0xc bytes */

ID OALSound::initWithPath_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ID IVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  void *pvVar8;
  void *pvVar9;
  int iVar10;
  ID IVar11;
  size_t sVar12;
  undefined1 auStack_64 [16];
  double local_54;
  int local_4c;
  int local_38;
  int local_34;
  int local_2c;
  ID local_28;
  undefined *local_24;
  
  local_24 = PTR_OALSound_003889b0;
  local_28 = param_1;
  IVar5 = NSObject::init((ID)&local_28,PTR_s_init_00382150);
  IVar11 = 0;
  if (IVar5 != 0) {
    *(undefined1 *)(IVar5 + looped) = 0;
    *(undefined1 *)(IVar5 + stayOnChannel) = 1;
    iVar1 = data;
    if (*(int *)(IVar5 + data) != 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                   ,0xd7,"-[OALSound initWithPath:]");
    }
    iVar2 = buffer;
    _alGenBuffers(1,IVar5 + buffer);
    _alGetError();
    uVar6 = FUN_0007b674(param_3);
    uVar7 = FUN_0007b6d0();
    iVar10 = size;
    *(undefined4 *)(IVar5 + size) = uVar7;
    local_2c = FUN_0007b728(uVar6);
    FUN_0007b780(&local_54,uVar6);
    iVar3 = format;
    *(undefined4 *)(IVar5 + format) = 0xffffffff;
    if (local_34 == 8) {
      uVar7 = 0x1102;
      if (local_38 == 1) {
        uVar7 = 0x1100;
      }
    }
    else {
      uVar7 = 0x1103;
      if (local_38 == 1) {
        uVar7 = 0x1101;
      }
    }
    *(undefined4 *)(IVar5 + iVar3) = uVar7;
    if (*(int *)(IVar5 + iVar3) == -1) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                   ,0xf5,"-[OALSound initWithPath:]");
    }
    iVar4 = freq;
    *(int *)(freq + IVar5) = (int)(longlong)local_54;
    pvVar8 = _malloc(*(size_t *)(IVar5 + iVar10));
    if (local_4c == 0x696d6134) {
      if (pvVar8 == (void *)0x0) {
        FUN_0006462c(&cf_Assert,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                     ,0xff,"-[OALSound initWithPath:]");
        iVar10 = size;
      }
      _AudioFileReadPackets(uVar6,0,IVar5 + iVar10,auStack_64,0,0,&local_2c,pvVar8);
      sVar12 = local_2c << 7;
      pvVar9 = _malloc(sVar12);
      *(void **)(IVar5 + iVar1) = pvVar9;
      if (pvVar9 == (void *)0x0) {
        FUN_0006462c(&cf_Assert,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                     ,0x107,"-[OALSound initWithPath:]");
      }
      *(size_t *)(IVar5 + size) = sVar12;
      FUN_0007b92c(local_2c,local_38 == 2,pvVar8,*(undefined4 *)(IVar5 + iVar1));
      _free(pvVar8);
    }
    else {
      *(void **)(IVar5 + iVar1) = pvVar8;
      _AudioFileReadBytes(uVar6,0,0,0,IVar5 + iVar10,pvVar8);
    }
    iVar10 = _AudioFileClose(uVar6);
    if (iVar10 != 0) {
      FUN_0006462c(&cf_cannotclosefile,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                   ,0x119,"-[OALSound initWithPath:]");
    }
    FUN_0007b97c(*(undefined4 *)(IVar5 + iVar2),*(undefined4 *)(IVar5 + iVar3),
                 *(undefined4 *)(IVar5 + iVar1),*(undefined4 *)(IVar5 + size),
                 *(undefined4 *)(IVar5 + iVar4));
    IVar11 = IVar5;
  }
  return IVar11;
}



// ===== -[OALSound dealloc] @ 0x7bc75 =====

/* Function Stack Size: 0x8 bytes */

void OALSound::dealloc(ID param_1,SEL param_2)

{
  void *pvVar1;
  ID local_18;
  undefined *local_14;
  
  _alDeleteBuffers(1,param_1 + buffer);
  pvVar1 = *(void **)(param_1 + data);
  if (pvVar1 == (void *)0x0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/media/OALSound.m"
                 ,0x125,"-[OALSound dealloc]");
    pvVar1 = *(void **)(param_1 + data);
  }
  _free(pvVar1);
  local_14 = PTR_OALSound_003889b0;
  local_18 = param_1;
  NSObject::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[OALSound format] @ 0x7bcf5 =====

/* Function Stack Size: 0x8 bytes */

int OALSound::format(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + format);
}



// ===== -[OALSound data] @ 0x7bd05 =====

/* Function Stack Size: 0x8 bytes */

void * OALSound::data(ID param_1,SEL param_2)

{
  return *(void **)(param_1 + data);
}



// ===== -[OALSound size] @ 0x7bd15 =====

/* Function Stack Size: 0x8 bytes */

int OALSound::size(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + size);
}



// ===== -[OALSound freq] @ 0x7bd25 =====

/* Function Stack Size: 0x8 bytes */

int OALSound::freq(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + freq);
}



