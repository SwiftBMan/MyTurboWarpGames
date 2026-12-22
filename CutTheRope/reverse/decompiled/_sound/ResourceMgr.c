// Cut the Rope 2.6 (iOS) -[ ResourceMgr ] decompiled by Ghidra

// ===== -[ResourceMgr init] @ 0xc2f85 =====

/* Function Stack Size: 0x8 bytes */

ID ResourceMgr::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  ID IVar3;
  ID IVar4;
  int iVar5;
  ID local_20;
  undefined *local_1c;
  
  puVar2 = PTR_s_init_00382150;
  local_1c = PTR_ResourceMgr_00388b0c;
  local_20 = param_1;
  IVar3 = Timer::init((ID)&local_20,PTR_s_init_00382150);
  if (IVar3 != 0) {
    *(undefined4 *)(IVar3 + resList) = 0;
    op = PTR_s_alloc_0038215c;
    IVar4 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar4 = DynamicArray::init(IVar4,puVar2);
    *(ID *)(IVar3 + resources) = IVar4;
    IVar4 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op);
    IVar4 = DynamicArray::init(IVar4,puVar2);
    puVar1 = PTR_updateInterval_00321078;
    *(ID *)(IVar3 + loadQueue) = IVar4;
    iVar5 = *(int *)puVar1;
    *(undefined4 *)(IVar3 + iVar5) = 0x9999999a;
    *(undefined4 *)(iVar5 + IVar3 + 4) = 0x3fa99999;
    IVar4 = _objc_msgSend((ID)PTR_ElementFactory_003882dc,op);
    IVar4 = ElementFactory::init(IVar4,puVar2);
    *(ID *)(IVar3 + ef) = IVar4;
  }
  return IVar3;
}



// ===== -[ResourceMgr setResList:] @ 0xc3071 =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::setResList_(ID param_1,SEL param_2,ResEntry *param_3)

{
  *(ResEntry **)(param_1 + resList) = param_3;
  return;
}



// ===== -[ResourceMgr initLoading] @ 0xc3081 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::initLoading(ID param_1,SEL param_2)

{
  _objc_msgSend(*(ID *)(param_1 + loadQueue),PTR_s_removeAllObjects_00382918);
  *(undefined4 *)(param_1 + loaded) = 0;
  *(undefined4 *)(param_1 + loadCount) = 0;
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_stopTimer_00382208);
  return;
}



// ===== -[ResourceMgr addResourceToLoadQueue:] @ 0xc30d9 =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::addResourceToLoadQueue_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = resources;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + resources),PTR_s_count_00382254);
  if (((int)param_3 < (int)IVar2) &&
     (IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_objectAtIndex__00382410,param_3),
     IVar2 != 0)) {
    FUN_0006462c(&cf_Resourcealreadyloaded,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x43,"-[ResourceMgr addResourceToLoadQueue:]");
  }
  IVar2 = NSNumber::numberWithInt_
                    ((ID)PTR__OBJC_CLASS___NSNumber_00387f58,PTR_s_numberWithInt__00382480,param_3);
  iVar1 = loadCount;
  _objc_msgSend(*(ID *)(param_1 + loadQueue),PTR_s_setObject_At__00382414,IVar2,
                *(undefined4 *)(param_1 + loadCount));
  *(int *)(param_1 + iVar1) = *(int *)(param_1 + iVar1) + 1;
  return;
}



// ===== -[ResourceMgr startLoading] @ 0xc3191 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::startLoading(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_performSelectorInBackground_with_00383f78,
             PTR_s_startInterruptFreeLoading_00383f74,0);
  return;
}



// ===== -[ResourceMgr startInterruptFreeLoading] @ 0xc31b1 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::startInterruptFreeLoading(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *puVar1;
  undefined *op_01;
  undefined *op_02;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  ID self;
  int iVar5;
  ID IVar6;
  ID self_00;
  uint uVar7;
  ID self_01;
  undefined4 uVar8;
  int iVar9;
  int *piVar10;
  undefined4 uVar11;
  uint local_98;
  undefined4 local_94;
  int iStack_90;
  int *local_8c;
  undefined4 uStack_88;
  undefined4 local_84;
  int iStack_80;
  int *piStack_7c;
  undefined4 uStack_78;
  undefined1 auStack_74 [64];
  int local_34;
  
  uVar8 = 0;
  iVar9 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  piVar10 = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uVar11 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  uVar4 = _objc_autoreleasePoolPush();
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  self = *(ID *)(param_1 + loadQueue);
  local_94 = uVar8;
  iStack_90 = iVar9;
  local_8c = piVar10;
  uStack_88 = uVar11;
  local_84 = uVar8;
  iStack_80 = iVar9;
  piStack_7c = piVar10;
  uStack_78 = uVar11;
  local_98 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_94,auStack_74
                           ,0x10);
  iVar3 = resourcesDelegate;
  iVar2 = loadCount;
  iVar9 = loaded;
  op_02 = PTR_s_allResourcesLoaded_00383f80;
  op_01 = PTR_s_resourceLoaded__00383f7c;
  puVar1 = PTR_s_loadResource__00383530;
  op_00 = PTR_s_intValue_00382180;
  if (local_98 != 0) {
    iVar5 = *local_8c;
    do {
      uVar7 = 0;
      do {
        if (*local_8c != iVar5) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(iStack_90 + uVar7 * 4);
        IVar6 = _objc_msgSend(self_00,op_00);
        IVar6 = loadResource_(param_1,puVar1,IVar6);
        if (IVar6 == 0) {
          FUN_0006462c(&cf_Assert,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                       ,0x5e,"-[ResourceMgr startInterruptFreeLoading]");
        }
        else {
          *(int *)(param_1 + iVar9) = *(int *)(param_1 + iVar9) + 1;
          self_01 = *(ID *)(param_1 + iVar3);
          IVar6 = _objc_msgSend(self_00,op_00);
          _objc_msgSend(self_01,op_01,IVar6);
          if (*(int *)(param_1 + iVar9) == *(int *)(param_1 + iVar2)) {
            _objc_msgSend(*(ID *)(param_1 + iVar3),op_02);
          }
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < local_98);
      local_98 = _objc_msgSend(self,op,&local_94,auStack_74,0x10);
    } while (local_98 != 0);
  }
  _objc_autoreleasePoolPop(uVar4);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ResourceMgr loadImmediately] @ 0xc3369 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::loadImmediately(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *puVar1;
  int iVar2;
  ID self;
  ID IVar3;
  ID IVar4;
  int iVar5;
  uint uVar6;
  undefined4 local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + loadQueue);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  iVar2 = loaded;
  puVar1 = PTR_s_loadResource__00383530;
  op_00 = PTR_s_intValue_00382180;
  if (IVar3 != 0) {
    iVar5 = *local_7c;
    do {
      uVar6 = 0;
      do {
        if (*local_7c != iVar5) {
          _objc_enumerationMutation(self);
        }
        IVar4 = _objc_msgSend(*(ID *)(iStack_80 + uVar6 * 4),op_00);
        IVar4 = loadResource_(param_1,puVar1,IVar4);
        if (IVar4 == 0) {
          FUN_0006462c(&cf_Assert,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                       ,0x6f,"-[ResourceMgr loadImmediately]");
        }
        else {
          *(int *)(param_1 + iVar2) = *(int *)(param_1 + iVar2) + 1;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < IVar3);
      IVar3 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
    } while (IVar3 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ResourceMgr loadResource:] @ 0xc348d =====

/* Function Stack Size: 0xc bytes */

ID ResourceMgr::loadResource_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  undefined **ppuVar5;
  int iVar6;
  ID IVar7;
  
  iVar2 = *(int *)(param_1 + resList);
  if (iVar2 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x76,"-[ResourceMgr loadResource:]");
    iVar2 = *(int *)(param_1 + resList);
  }
  iVar6 = iVar2 + param_3 * 0xc;
  IVar7 = *(ID *)(iVar2 + param_3 * 0xc);
  IVar3 = *(ID *)(iVar6 + 8);
  if (IVar3 == 0) {
    IVar3 = 0;
  }
  else {
    IVar3 = _objc_msgSend(IVar3,PTR_s_dataUsingEncoding__003831f4,4);
    IVar4 = _objc_msgSend((ID)PTR_XMLDocument_00388188,PTR_s_create_00382148);
    XMLParser::parseData_(IVar4,PTR_s_parseData__003832e0,IVar3);
    IVar3 = *(ID *)(IVar4 + *(int *)PTR_root_00320e10);
  }
  puVar1 = PTR_attributes_00320a9c;
  switch(*(undefined4 *)(iVar6 + 4)) {
  case 0:
    IVar4 = *(ID *)(IVar3 + *(int *)PTR_attributes_00320a9c);
    if (IVar4 == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                   ,0x89,"-[ResourceMgr loadResource:]");
      IVar4 = *(ID *)(IVar3 + *(int *)puVar1);
    }
    IVar4 = _objc_msgSend(IVar4,PTR_s_objectForKey__00382178,&cf_format);
    IVar4 = _objc_msgSend(IVar4,PTR_s_intValue_00382180);
    if (IVar4 - 5 < 2) {
      ppuVar5 = &PTR_s_loadPVRTCTextureImage_Info__003832e4;
    }
    else {
      ppuVar5 = &PTR_s_loadTextureImage_Info__003832e8;
    }
    break;
  case 1:
    ppuVar5 = &PTR_s_loadVariableFont_Info__00383f88;
    break;
  case 2:
    ppuVar5 = &PTR_s_loadSound_Info__00383f84;
    break;
  case 3:
    ppuVar5 = &PTR_s_loadBinary_Info__00383f90;
    break;
  case 4:
    ppuVar5 = &PTR_s_loadStrings_Info__00383f8c;
    break;
  case 5:
    ppuVar5 = &PTR_s_loadElement_Info__00383f94;
    break;
  default:
    IVar3 = 0;
    goto LAB_000c361e;
  }
  IVar3 = loadTextureImage_Info_(param_1,*ppuVar5,IVar7,IVar3);
LAB_000c361e:
  _objc_msgSend(*(ID *)(param_1 + resources),PTR_s_setObject_At__00382414,IVar3,param_3);
  return IVar3;
}



// ===== -[ResourceMgr loadSound:Info:] @ 0xc364d =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadSound_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ID IVar1;
  ID IVar2;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0xb1,"-[ResourceMgr loadSound:Info:]");
  }
  IVar1 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0xb4,"-[ResourceMgr loadSound:Info:]");
  }
  IVar2 = _objc_msgSend((ID)PTR_OALSound_003882e0,PTR_s_alloc_0038215c);
  IVar1 = OALSound::initWithPath_(IVar2,PTR_s_initWithPath__00383f98,IVar1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_autorelease_003822c0);
  return IVar1;
}



// ===== -[ResourceMgr loadJPEGWithAlpha:] @ 0xc3751 =====

/* Function Stack Size: 0xc bytes */

ID ResourceMgr::loadJPEGWithAlpha_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  
  puVar1 = PTR_s_fullPathFromRelativePath__003832ec;
  IVar3 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  puVar2 = PTR_ResourceMgr_0038818c;
  IVar4 = _objc_msgSend(param_3,PTR_s_stringByReplacingOccurrencesOfSt_003825d4,&cf__jpeg,
                        &cf__alpha_png);
  IVar4 = fullPathFromRelativePath_((ID)puVar2,puVar1,IVar4);
  IVar5 = UIColor::blackColor((ID)PTR__OBJC_CLASS___UIColor_00388194,PTR_s_blackColor_00383308);
  puVar1 = PTR_s_imageWithContentsOfFile__003832f0;
  IVar4 = UIImage::imageWithContentsOfFile_
                    ((ID)PTR__OBJC_CLASS___UIImage_00388190,PTR_s_imageWithContentsOfFile__003832f0,
                     IVar4);
  IVar3 = UIImage::imageWithContentsOfFile_((ID)PTR__OBJC_CLASS___UIImage_00388190,puVar1,IVar3);
  IVar3 = UIImage::mh_combineWithAlphaImage_backgroundColor_
                    (IVar3,PTR_s_mh_combineWithAlphaImage_backgro_0038330c,IVar4,IVar5);
  IVar4 = _objc_msgSend((ID)PTR_Texture2D_00387edc,PTR_s_alloc_0038215c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar3 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar4,PTR_s_initWithImage__00383304,IVar3);
  return IVar3;
}



// ===== -[ResourceMgr loadTextureImage:Info:] @ 0xc3845 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadTextureImage_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ushort uVar1;
  ushort uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *op;
  undefined *puVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  void *pvVar9;
  SEL pcVar10;
  Texture2D *this;
  undefined **ppuVar11;
  undefined1 *puVar12;
  uint uVar13;
  uint uVar14;
  CGSize CVar15;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0xd9,"-[ResourceMgr loadTextureImage:Info:]");
  }
  puVar3 = PTR_attributes_00320a9c;
  IVar6 = *(ID *)(param_4 + *(int *)PTR_attributes_00320a9c);
  if (IVar6 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0xda,"-[ResourceMgr loadTextureImage:Info:]");
    IVar6 = *(ID *)(param_4 + *(int *)puVar3);
  }
  puVar4 = PTR_s_objectForKey__00382178;
  IVar6 = _objc_msgSend(IVar6,PTR_s_objectForKey__00382178,&cf_filter);
  op = PTR_s_intValue_00382180;
  IVar6 = _objc_msgSend(IVar6,PTR_s_intValue_00382180);
  IVar7 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar3),puVar4,&cf_format);
  IVar7 = _objc_msgSend(IVar7,op);
  IVar8 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  if (IVar6 == 1) {
    ppuVar11 = &PTR_s_setAntiAliasTexParameters_00383584;
  }
  else {
    ppuVar11 = &PTR_s_setAliasTexParameters_00383f9c;
  }
  Texture2D::setAliasTexParameters((ID)PTR_Texture2D_00387edc,*ppuVar11);
  puVar5 = PTR_s_setDefaultAlphaPixelFormat__00383588;
  Texture2D::setDefaultAlphaPixelFormat_
            ((ID)PTR_Texture2D_00387edc,PTR_s_setDefaultAlphaPixelFormat__00383588,IVar7);
  IVar6 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar3),puVar4,&cf_fileFormat);
  IVar6 = _objc_msgSend(IVar6,op);
  puVar3 = PTR_s_alloc_0038215c;
  if (IVar6 == 4) {
    IVar6 = NSData::alloc((ID)PTR__OBJC_CLASS___NSData_003881f4,PTR_s_alloc_0038215c);
    IVar6 = NSData::initWithContentsOfFile_(IVar6,PTR_s_initWithContentsOfFile__003823d0,IVar8);
    puVar4 = PTR_s_length_003822e0;
    IVar7 = NSData::length(IVar6,PTR_s_length_003822e0);
    pvVar9 = _malloc(IVar7);
    IVar7 = NSData::length(IVar6,puVar4);
    NSData::getBytes_length_(IVar6,PTR_s_getBytes_length__00383fa4,pvVar9,IVar7);
    NSData::release(IVar6,PTR_s_release_00382168);
    uVar1 = *(ushort *)((int)pvVar9 + 2);
    uVar2 = *(ushort *)((int)pvVar9 + 4);
    puVar12 = (undefined1 *)(uint)*(byte *)((int)pvVar9 + 6);
    uVar13 = (uint)uVar1;
    uVar14 = (uint)uVar2;
    if (puVar12 + -1 < (undefined1 *)0x3) {
      pcVar10 = (SEL)FUN_000c3700((int)pvVar9 + 7,uVar13,uVar14,2);
    }
    else if (puVar12 == &DAT_00000004) {
      pcVar10 = (SEL)FUN_000c3700((int)pvVar9 + 7,uVar13,uVar14,1);
    }
    else if (puVar12 == (undefined1 *)0x0) {
      pcVar10 = (SEL)FUN_000c3700((int)pvVar9 + 7,uVar13,uVar14,4);
    }
    else {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                   ,0x11c,"-[ResourceMgr loadTextureImage:Info:]");
      pcVar10 = (SEL)0x0;
    }
    _free(pvVar9);
    Texture2D::setDefaultAlphaPixelFormat_((ID)PTR_Texture2D_00387edc,puVar5,(int)puVar12);
    this = (Texture2D *)_objc_msgSend((ID)PTR_Texture2D_00387edc,puVar3);
    CVar15 = (CGSize)FixedToFP((ulonglong)CONCAT24(uVar1,uVar13),0,1,0,0x20);
    FixedToFP((ulonglong)CONCAT24(uVar2,uVar14),0,1,0,0x20);
    IVar6 = Texture2D::initWithData_pixelFormat_pixelsWide_pixelsHigh_contentSize_
                      (this,(ID)PTR_s_initWithData_pixelFormat_pixelsW_003821fc,pcVar10,puVar12,
                       uVar13,uVar14,(unsigned_int)CVar15.field0_0x0,CVar15);
    _free(pcVar10);
  }
  else if (IVar6 == 3) {
    IVar6 = loadJPEGWithAlpha_(param_1,PTR_s_loadJPEGWithAlpha__00383fa0,param_3);
  }
  else {
    IVar6 = UIImage::imageWithContentsOfFile_
                      ((ID)PTR__OBJC_CLASS___UIImage_00388190,
                       PTR_s_imageWithContentsOfFile__003832f0,IVar8);
    IVar7 = _objc_msgSend((ID)PTR_Texture2D_00387edc,PTR_s_alloc_0038215c);
    IVar6 = Texture2D::initWithImage_(IVar7,PTR_s_initWithImage__00383304,IVar6);
  }
  Texture2D::setDefaultAlphaPixelFormat_((ID)PTR_Texture2D_00387edc,puVar5,0);
  setQuads_Info_(param_1,PTR_s_setQuads_Info__00383fa8,IVar6,param_4);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar6 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar6,PTR_s_autorelease_003822c0);
  return IVar6;
}



// ===== -[ResourceMgr loadPVRTCTextureImage:Info:] @ 0xc3bd5 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadPVRTCTextureImage_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  ID IVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID self;
  const_void__ pvVar8;
  undefined **ppuVar9;
  int iVar10;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x13b,"-[ResourceMgr loadPVRTCTextureImage:Info:]");
  }
  puVar1 = PTR_attributes_00320a9c;
  IVar3 = *(ID *)(param_4 + *(int *)PTR_attributes_00320a9c);
  if (IVar3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x13c,"-[ResourceMgr loadPVRTCTextureImage:Info:]");
    IVar3 = *(ID *)(param_4 + *(int *)puVar1);
  }
  puVar2 = PTR_s_objectForKey__00382178;
  IVar3 = _objc_msgSend(IVar3,PTR_s_objectForKey__00382178,&cf_filter);
  op = PTR_s_intValue_00382180;
  IVar3 = _objc_msgSend(IVar3,PTR_s_intValue_00382180);
  IVar4 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),puVar2,&cf_format);
  IVar4 = _objc_msgSend(IVar4,op);
  IVar5 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),puVar2,&cf_alpha);
  IVar5 = _objc_msgSend(IVar5,op);
  IVar6 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),puVar2,&cf_size);
  IVar6 = _objc_msgSend(IVar6,op);
  IVar7 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  puVar1 = PTR_s_alloc_0038215c;
  self = NSData::alloc((ID)PTR__OBJC_CLASS___NSData_003881f4,PTR_s_alloc_0038215c);
  IVar7 = NSData::initWithContentsOfFile_(self,PTR_s_initWithContentsOfFile__003823d0,IVar7);
  puVar2 = PTR_s_autorelease_003822c0;
  IVar7 = NSData::autorelease(IVar7,PTR_s_autorelease_003822c0);
  iVar10 = 4;
  if (IVar4 == 5) {
    iVar10 = 2;
  }
  if (IVar3 == 1) {
    ppuVar9 = &PTR_s_setAntiAliasTexParameters_00383584;
  }
  else {
    ppuVar9 = &PTR_s_setAliasTexParameters_00383f9c;
  }
  Texture2D::setAliasTexParameters((ID)PTR_Texture2D_00387edc,*ppuVar9);
  IVar3 = _objc_msgSend((ID)PTR_Texture2D_00387edc,puVar1);
  pvVar8 = (const_void__)NSData::bytes(IVar7,PTR_s_bytes_003831fc);
  IVar3 = Texture2D::initWithPVRTCData_level_bpp_hasAlpha_length_
                    (IVar3,PTR_s_initWithPVRTCData_level_bpp_hasA_00383fac,pvVar8,0,iVar10,
                     IVar5 == 1,IVar6);
  setQuads_Info_(param_1,PTR_s_setQuads_Info__00383fa8,IVar3,param_4);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar3 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar3,puVar2);
  return IVar3;
}



// ===== -[ResourceMgr setQuads:Info:] @ 0xc3ded =====

/* Function Stack Size: 0x10 bytes */

void ResourceMgr::setQuads_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ulonglong uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op;
  undefined *op_00;
  ID IVar8;
  int iVar9;
  ID IVar10;
  ID IVar11;
  ID IVar12;
  undefined4 *puVar13;
  int iVar14;
  int iVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined4 unaff_s16;
  undefined4 unaff_s17;
  ulonglong unaff_d9;
  undefined1 auVar18 [16];
  undefined8 local_40;
  undefined8 uStack_38;
  
  puVar5 = PTR_s_findChildWithTagName_Recursively_00382174;
  IVar8 = _objc_msgSend(param_4,PTR_s_findChildWithTagName_Recursively_00382174,&cf_quads,0);
  puVar4 = PTR_preCutSize_00320d70;
  iVar9 = *(int *)PTR_preCutSize_00320d70;
  *(undefined4 *)(param_3 + iVar9) = 0x4f000000;
  *(undefined4 *)(iVar9 + param_3 + 4) = 0x4f000000;
  puVar2 = PTR_data_00320aa4;
  if (IVar8 != 0) {
    IVar10 = *(ID *)(IVar8 + *(int *)PTR_data_00320aa4);
    if (IVar10 == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                   ,0x167,"-[ResourceMgr setQuads:Info:]");
      IVar10 = *(ID *)(IVar8 + *(int *)puVar2);
    }
    op = PTR_s_componentsSeparatedByString__00382930;
    IVar8 = _objc_msgSend(IVar10,PTR_s_componentsSeparatedByString__00382930,&cf__);
    puVar6 = PTR_s_count_00382254;
    IVar10 = _objc_msgSend(IVar8,PTR_s_count_00382254);
    _objc_msgSend(param_3,PTR_s_setQuadsCapacity__0038358c);
    op_00 = PTR_s_setQuad_At__00383594;
    puVar7 = PTR_s_objectAtIndex__00382410;
    puVar3 = PTR_s_intValue_00382180;
    if (IVar10 >> 2 != 0) {
      iVar14 = 0;
      iVar9 = 3;
      do {
        IVar11 = _objc_msgSend(IVar8,puVar7,iVar9 + -3);
        IVar11 = _objc_msgSend(IVar11,puVar3);
        IVar12 = _objc_msgSend(IVar8,puVar7,iVar9 + -2);
        _objc_msgSend(IVar12,puVar3);
        uVar1 = CONCAT44(unaff_s17,unaff_s16) & 0xffffffffffff0000;
        uVar1 = CONCAT44((int)(uVar1 >> 0x20),(uint)uVar1 | IVar11 & 0xffff) & 0xffff0000ffffffff;
        unaff_s16 = (undefined4)uVar1;
        unaff_s17 = (undefined4)(uVar1 >> 0x20);
        IVar11 = _objc_msgSend(IVar8,puVar7,iVar9 + -1);
        IVar11 = _objc_msgSend(IVar11,puVar3);
        IVar12 = _objc_msgSend(IVar8,puVar7,iVar9);
        _objc_msgSend(IVar12,puVar3);
        unaff_d9 = unaff_d9 & 0xffff0000ffff0000 | (ulonglong)IVar11 & 0xffff;
        auVar18._8_8_ = unaff_d9;
        auVar18._0_8_ = uVar1;
        auVar18 = FixedToFP(auVar18,0,0,0,0x20);
        local_40 = auVar18._0_8_;
        uStack_38 = auVar18._8_8_;
        _objc_msgSend(param_3,op_00,&local_40,iVar14);
        iVar9 = iVar9 + 4;
        iVar14 = iVar14 + 1;
      } while (iVar14 < (int)(IVar10 >> 2));
    }
    IVar8 = _objc_msgSend(param_4,puVar5,&cf_offsets,0);
    if (IVar8 != 0) {
      IVar10 = *(ID *)(IVar8 + *(int *)puVar2);
      if (IVar10 == 0) {
        FUN_0006462c(&cf_Assert,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                     ,0x17e,"-[ResourceMgr setQuads:Info:]");
        IVar10 = *(ID *)(IVar8 + *(int *)puVar2);
      }
      IVar8 = _objc_msgSend(IVar10,op,&cf__);
      IVar10 = _objc_msgSend(IVar8,puVar6);
      puVar7 = PTR_s_objectAtIndex__00382410;
      puVar6 = PTR_s_intValue_00382180;
      puVar3 = PTR_quadOffsets_00320cac;
      if (IVar10 >> 1 != 0) {
        iVar9 = 0;
        iVar15 = 1;
        iVar14 = 4;
        do {
          IVar11 = _objc_msgSend(IVar8,puVar7,iVar15 + -1);
          IVar11 = _objc_msgSend(IVar11,puVar6);
          uVar16 = FixedToFP(CONCAT44(IVar11,IVar11),0,0,0,0x20);
          *(int *)(*(int *)(param_3 + *(int *)puVar3) + iVar14 + -4) = (int)uVar16;
          IVar11 = _objc_msgSend(IVar8,puVar7,(int)uVar16,iVar15);
          IVar11 = _objc_msgSend(IVar11,puVar6);
          uVar16 = FixedToFP(CONCAT44(IVar11,IVar11),0,0,0,0x20);
          iVar15 = iVar15 + 2;
          iVar9 = iVar9 + 1;
          puVar13 = (undefined4 *)(*(int *)(param_3 + *(int *)puVar3) + iVar14);
          iVar14 = iVar14 + 8;
          *puVar13 = (int)uVar16;
        } while (iVar9 < (int)(IVar10 >> 1));
      }
      IVar8 = _objc_msgSend(param_4,puVar5,&cf_preCutWidth,0);
      IVar10 = _objc_msgSend(param_4,puVar5,&cf_preCutHeight,0);
      puVar5 = PTR_s_intValue_00382180;
      if (IVar8 != 0 && IVar10 != 0) {
        iVar9 = *(int *)puVar4;
        IVar8 = _objc_msgSend(*(ID *)(IVar8 + *(int *)puVar2),PTR_s_intValue_00382180);
        uVar16 = FixedToFP(CONCAT44(IVar8,IVar8),0,0,0,0x20);
        IVar8 = _objc_msgSend(*(ID *)(IVar10 + *(int *)puVar2),puVar5);
        uVar17 = FixedToFP(CONCAT44(IVar8,IVar8),0,0,0,0x20);
        *(undefined4 *)(param_3 + iVar9) = (int)uVar16;
        ((undefined4 *)(param_3 + iVar9))[1] = (int)uVar17;
      }
    }
  }
  return;
}



// ===== -[ResourceMgr loadVariableFont:Info:] @ 0xc4141 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadVariableFont_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  ID IVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  int iVar9;
  ID IVar10;
  ID IVar11;
  uint uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  ID local_24;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x196,"-[ResourceMgr loadVariableFont:Info:]");
  }
  puVar1 = PTR_attributes_00320a9c;
  if (*(int *)(param_4 + *(int *)PTR_attributes_00320a9c) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x197,"-[ResourceMgr loadVariableFont:Info:]");
  }
  if (*(int *)(param_4 + *(int *)PTR_childs_00320aa0) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x198,"-[ResourceMgr loadVariableFont:Info:]");
  }
  puVar2 = PTR_s_objectForKey__00382178;
  IVar4 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),PTR_s_objectForKey__00382178,&cf_charoff);
  puVar3 = PTR_s_intValue_00382180;
  IVar4 = _objc_msgSend(IVar4,PTR_s_intValue_00382180);
  IVar5 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),puVar2,&cf_lineoff);
  IVar5 = _objc_msgSend(IVar5,puVar3);
  IVar6 = _objc_msgSend(*(ID *)(param_4 + *(int *)puVar1),puVar2,&cf_space);
  IVar6 = _objc_msgSend(IVar6,puVar3);
  puVar1 = PTR_s_findChildWithTagName_Recursively_00382174;
  IVar7 = _objc_msgSend(param_4,PTR_s_findChildWithTagName_Recursively_00382174,&cf_chars,0);
  IVar8 = _objc_msgSend(param_4,puVar1,&cf_kerning,0);
  puVar1 = PTR_data_00320aa4;
  iVar9 = *(int *)PTR_data_00320aa4;
  IVar11 = *(ID *)(IVar7 + iVar9);
  if (IVar11 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1a1,"-[ResourceMgr loadVariableFont:Info:]");
    iVar9 = *(int *)puVar1;
    IVar11 = *(ID *)(IVar7 + iVar9);
  }
  IVar7 = 0;
  if (IVar8 != 0) {
    IVar7 = *(ID *)(IVar8 + iVar9);
  }
  if ((IVar8 != 0 && IVar7 != 0) && (IVar8 = _objc_msgSend(IVar7,PTR_s_length_003822e0), IVar8 != 0)
     ) {
    IVar7 = _objc_msgSend(IVar7,PTR_s_componentsSeparatedByString__00382930,&cf__);
    IVar8 = NSMutableDictionary::allocAndAutorelease
                      ((ID)PTR__OBJC_CLASS___NSMutableDictionary_00387f40,
                       PTR_s_allocAndAutorelease_003822a4);
    puVar1 = PTR_s_count_00382254;
    IVar10 = _objc_msgSend(IVar7,PTR_s_count_00382254);
    local_24 = NSMutableDictionary::initWithCapacity_
                         (IVar8,PTR_s_initWithCapacity__003827c0,IVar10 >> 1);
    IVar8 = _objc_msgSend(IVar7,puVar1);
    puVar3 = PTR_s_setObject_forKey__00382484;
    puVar2 = PTR_s_objectAtIndex__00382410;
    if (IVar8 != 0) {
      uVar12 = 0;
      do {
        IVar8 = _objc_msgSend(IVar7,puVar2,uVar12 + 1);
        IVar10 = _objc_msgSend(IVar7,puVar2,uVar12);
        NSMutableDictionary::setObject_forKey_(local_24,puVar3,IVar8,IVar10);
        IVar8 = _objc_msgSend(IVar7,puVar1);
        uVar12 = uVar12 + 2;
      } while (uVar12 < IVar8);
    }
  }
  else {
    local_24 = 0;
  }
  IVar7 = _objc_msgSend((ID)PTR_Font_003882e4,PTR_s_alloc_0038215c);
  IVar8 = loadTextureImage_Info_(param_1,PTR_s_loadTextureImage_Info__003832e8,param_3,param_4);
  IVar7 = Font::initWithVariableSizeChars_charMapFile_Kerning_
                    (IVar7,PTR_s_initWithVariableSizeChars_charMa_00383fb0,IVar11,IVar8,local_24);
  FixedToFP(CONCAT44(IVar4,IVar4),0,0,0,0x20);
  uVar14 = FixedToFP(CONCAT44(IVar5,IVar5),0,0,0,0x20);
  uVar13 = FixedToFP(CONCAT44(IVar6,IVar6),0,0,0,0x20);
  FontGeneric::setCharOffset_LineOffset_SpaceWidth_
            (IVar7,PTR_s_setCharOffset_LineOffset_SpaceWi_0038355c,(float)uVar13,
             (float)((ulonglong)uVar13 >> 0x20),(float)uVar14);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar4 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar7,PTR_s_autorelease_003822c0);
  return IVar4;
}



// ===== -[ResourceMgr loadBinary:Info:] @ 0xc4481 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadBinary_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ID IVar1;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1bb,"-[ResourceMgr loadBinary:Info:]");
  }
  IVar1 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1be,"-[ResourceMgr loadBinary:Info:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (PTR__OBJC_CLASS___NSData_003881f4,PTR_s_dataWithContentsOfFile__00383c94,IVar1)
  ;
  return IVar1;
}



// ===== -[ResourceMgr loadStrings:Info:] @ 0xc4519 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadStrings_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ID IVar1;
  ID IVar2;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1c6,"-[ResourceMgr loadStrings:Info:]");
  }
  IVar1 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1c9,"-[ResourceMgr loadStrings:Info:]");
  }
  IVar1 = NSData::dataWithContentsOfFile_
                    ((ID)PTR__OBJC_CLASS___NSData_003881f4,PTR_s_dataWithContentsOfFile__00383c94,
                     IVar1);
  IVar2 = _objc_msgSend((ID)PTR_XMLDocument_00388188,PTR_s_create_00382148);
  XMLParser::parseData_(IVar2,PTR_s_parseData__003832e0,IVar1);
  IVar2 = *(ID *)(IVar2 + *(int *)PTR_root_00320e10);
  IVar1 = _objc_msgSend((ID)PTR_Strings_003882e8,PTR_s_alloc_0038215c);
  IVar1 = Strings::initWithXML_(IVar1,PTR_s_initWithXML__00383fb4,IVar2);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_autorelease_003822c0);
  return IVar1;
}



// ===== -[ResourceMgr loadElement:Info:] @ 0xc4635 =====

/* Function Stack Size: 0x10 bytes */

ID ResourceMgr::loadElement_Info_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  ID IVar1;
  ID IVar2;
  
  if (param_3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1d5,"-[ResourceMgr loadElement:Info:]");
  }
  IVar1 = fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1d8,"-[ResourceMgr loadElement:Info:]");
  }
  IVar1 = NSData::dataWithContentsOfFile_
                    ((ID)PTR__OBJC_CLASS___NSData_003881f4,PTR_s_dataWithContentsOfFile__00383c94,
                     IVar1);
  IVar2 = _objc_msgSend((ID)PTR_XMLDocument_00388188,PTR_s_create_00382148);
  XMLParser::parseData_(IVar2,PTR_s_parseData__003832e0,IVar1);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + ef),PTR_s_generateElement__00383fb8,
                     *(undefined4 *)(IVar2 + *(int *)PTR_root_00320e10));
  return IVar1;
}



// ===== -[ResourceMgr update] @ 0xc4731 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::update(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  
  iVar1 = loaded;
  IVar3 = _objc_msgSend(*(ID *)(param_1 + loadQueue),PTR_s_objectAtIndex__00382410,
                        *(undefined4 *)(param_1 + loaded));
  IVar3 = _objc_msgSend(IVar3,PTR_s_intValue_00382180);
  IVar4 = loadResource_(param_1,PTR_s_loadResource__00383530,IVar3);
  if (IVar4 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x1fc,"-[ResourceMgr update]");
    return;
  }
  *(int *)(param_1 + iVar1) = *(int *)(param_1 + iVar1) + 1;
  iVar2 = resourcesDelegate;
  if (*(ID *)(param_1 + resourcesDelegate) != 0) {
    _objc_msgSend(*(ID *)(param_1 + resourcesDelegate),PTR_s_resourceLoaded__00383f7c,IVar3);
  }
  if (*(int *)(param_1 + iVar1) != *(int *)(param_1 + loadCount)) {
    return;
  }
  if (*(ID *)(param_1 + iVar2) != 0) {
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_allResourcesLoaded_00383f80);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_stopTimer_00382208);
  return;
}



// ===== -[ResourceMgr getPercentLoaded] @ 0xc4835 =====

/* Function Stack Size: 0x8 bytes */

int ResourceMgr::getPercentLoaded(ID param_1,SEL param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + loadCount) == 0) {
    return 100;
  }
  iVar1 = ___divsi3(*(int *)(param_1 + loaded) * 100);
  return iVar1;
}



// ===== -[ResourceMgr isBusy] @ 0xc4869 =====

/* Function Stack Size: 0x8 bytes */

bool ResourceMgr::isBusy(ID param_1,SEL param_2)

{
  return (uint)(*(int *)(param_1 + *(int *)PTR_updateTimer_0032107c) != 0);
}



// ===== -[ResourceMgr hasResource:] @ 0xc4881 =====

/* Function Stack Size: 0xc bytes */

bool ResourceMgr::hasResource_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
  if (0x7fffffff < param_3) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x213,"-[ResourceMgr hasResource:]");
  }
  IVar1 = _objc_msgSend(*(ID *)(param_1 + resources),PTR_s_count_00382254);
  if ((int)param_3 < (int)IVar1) {
    IVar1 = getResource_(param_1,PTR_s_getResource__0038232c,param_3);
    return (uint)(IVar1 != 0);
  }
  return 0;
}



// ===== -[ResourceMgr getResource:] @ 0xc48f9 =====

/* Function Stack Size: 0xc bytes */

ID ResourceMgr::getResource_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
  if (((int)param_3 < 0) ||
     (IVar1 = _objc_msgSend(*(ID *)(param_1 + resources),PTR_s_count_00382254),
     (int)IVar1 <= (int)param_3)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x21e,"-[ResourceMgr getResource:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (*(undefined4 *)(param_1 + resources),PTR_s_objectAtIndex__00382410,param_3);
  return IVar1;
}



// ===== -[ResourceMgr getString:] @ 0xc4975 =====

/* Function Stack Size: 0xc bytes */

ID ResourceMgr::getString_(ID param_1,SEL param_2,int param_3)

{
  ID IVar1;
  
  IVar1 = getResource_(param_1,PTR_s_getResource__0038232c,(int)param_3 >> 0x10);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x227,"-[ResourceMgr getString:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (IVar1,PTR_s_getString__00382334,param_3 & 0xffff);
  return IVar1;
}



// ===== -[ResourceMgr freeResource:] @ 0xc49d1 =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::freeResource_(ID param_1,SEL param_2,int param_3)

{
  bool bVar1;
  ID IVar2;
  ID IVar3;
  
  bVar1 = hasResource_(param_1,PTR_s_hasResource__003830e8,param_3);
  if (bVar1 != 1) {
    return;
  }
  IVar2 = getResource_(param_1,PTR_s_getResource__0038232c,param_3);
  IVar3 = _objc_msgSend(IVar2,PTR_s_retainCount_003833a0);
  if (IVar2 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x234,"-[ResourceMgr freeResource:]");
  }
  if (1 < (int)IVar3) {
    IVar2 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                       &cf_ResourceID__d____notfreedbecauseretainCount__d,param_3,
                       *(undefined4 *)(*(int *)(param_1 + resList) + param_3 * 0xc),IVar3);
    FUN_0006462c(IVar2,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x238,"-[ResourceMgr freeResource:]");
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (*(undefined4 *)(param_1 + resources),PTR_s_unsetObjectAtIndex__00383960,param_3);
  return;
}



// ===== -[ResourceMgr freePack:] @ 0xc4add =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::freePack_(ID param_1,SEL param_2,int *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  bool bVar4;
  int iVar5;
  
  puVar2 = PTR_s_freeResource__003832fc;
  puVar1 = PTR_s_hasResource__003830e8;
  iVar3 = 0;
  do {
    iVar5 = iVar3;
    iVar3 = iVar5 + 1;
  } while (param_3[iVar5] != 0xffffffff);
  while (0 < iVar5) {
    iVar5 = iVar5 + -1;
    bVar4 = hasResource_(param_1,puVar1,param_3[iVar5]);
    if (bVar4 != 0) {
      freeResource_(param_1,puVar2,param_3[iVar5]);
    }
  }
  return;
}



// ===== -[ResourceMgr loadPack:] @ 0xc4b45 =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::loadPack_(ID param_1,SEL param_2,int *param_3)

{
  undefined *op;
  undefined *puVar1;
  undefined *puVar2;
  bool bVar3;
  ID IVar4;
  int iVar5;
  
  puVar2 = PTR_s_addResourceToLoadQueue__003832f8;
  puVar1 = PTR_s_hasResource__003830e8;
  op = PTR_s_stringWithFormat__003822e8;
  iVar5 = *param_3;
  while (iVar5 != 0xffffffff) {
    bVar3 = hasResource_(param_1,puVar1,iVar5);
    if (bVar3 == 0) {
      addResourceToLoadQueue_(param_1,puVar2,*param_3);
    }
    else {
      IVar4 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,
                         &cf_ResourceID_distryingtoloadtwice,*param_3);
      FUN_0006462c(IVar4,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                   ,0x259,"-[ResourceMgr loadPack:]");
    }
    iVar5 = param_3[1];
    param_3 = param_3 + 1;
  }
  return;
}



// ===== -[ResourceMgr getResourceIDFromPath:] @ 0xc4bed =====

/* Function Stack Size: 0xc bytes */

int ResourceMgr::getResourceIDFromPath_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  int iVar1;
  ID IVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + resList) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/core/ResourceMgr.m"
                 ,0x260,"-[ResourceMgr getResourceIDFromPath:]");
  }
  iVar1 = resList;
  op = PTR_s_isEqualToString__00382170;
  iVar4 = 0xffffffff;
  iVar3 = 0;
  do {
    IVar2 = _objc_msgSend(param_3,op,*(undefined4 *)(*(int *)(param_1 + iVar1) + iVar3));
    iVar3 = iVar3 + 0xc;
    iVar4 = iVar4 + 1;
  } while ((IVar2 & 0xff) == 0);
  return iVar4;
}



// ===== -[ResourceMgr dealloc] @ 0xc4ce9 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  ID local_18;
  undefined *local_14;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + loadQueue),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + resources),op);
  _objc_msgSend(*(ID *)(param_1 + ef),op);
  local_14 = PTR_ResourceMgr_00388b0c;
  local_18 = param_1;
  Timer::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[ResourceMgr dumpResources] @ 0xc4d61 =====

/* Function Stack Size: 0x8 bytes */

void ResourceMgr::dumpResources(ID param_1,SEL param_2)

{
  double dVar1;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID self;
  ID IVar2;
  ID IVar3;
  ID self_00;
  uint uVar4;
  int iVar5;
  uint in_fpscr;
  double dVar6;
  undefined8 local_8c;
  undefined8 local_84;
  undefined8 local_7c;
  undefined8 uStack_74;
  undefined1 auStack_6c [64];
  int local_2c;
  
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_2c = *(int *)PTR____stack_chk_guard_003208fc;
  local_7c = 0;
  uStack_74 = 0;
  local_8c = 0;
  local_84 = 0;
  self = *(ID *)(param_1 + resources);
  IVar2 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_8c,auStack_6c,
                        0x10);
  op_01 = PTR_s_inMemorySize_00383fc4;
  op_00 = PTR_s_respondsToSelector__00382ad8;
  dVar1 = DAT_000c4e80;
  if (IVar2 != 0) {
    iVar5 = *(int *)local_84;
    do {
      uVar4 = 0;
      do {
        if (*(int *)local_84 != iVar5) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(local_8c._4_4_ + uVar4 * 4);
        if ((self_00 != 0) && (IVar3 = _objc_msgSend(self_00,op_00,op_01), (IVar3 & 0xff) != 0)) {
          IVar3 = _objc_msgSend(self_00,op_01);
          dVar6 = (double)VectorSignedToFloat(IVar3,(byte)(in_fpscr >> 0x16) & 3);
          dVar6 = dVar6 * dVar1 * dVar1;
          _NSLog(&cf____inMemorySize___2fMBytes_,self_00,SUB84(dVar6,0),
                 (int)((ulonglong)dVar6 >> 0x20));
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < IVar2);
      IVar2 = _objc_msgSend(self,op,&local_8c,auStack_6c,0x10);
    } while (IVar2 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_2c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ResourceMgr resourcesDelegate] @ 0xc4e89 =====

/* Function Stack Size: 0x8 bytes */

ID ResourceMgr::resourcesDelegate(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + resourcesDelegate);
}



// ===== -[ResourceMgr setResourcesDelegate:] @ 0xc4e99 =====

/* Function Stack Size: 0xc bytes */

void ResourceMgr::setResourcesDelegate_(ID param_1,SEL param_2,ID param_3)

{
  *(ID *)(param_1 + resourcesDelegate) = param_3;
  return;
}



