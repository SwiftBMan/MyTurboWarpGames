// Cut the Rope 2.6 (iOS) -[ CTRResourceMgr ] decompiled by Ghidra

// ===== -[CTRResourceMgr init] @ 0x695c1 =====

/* Function Stack Size: 0x8 bytes */

ID CTRResourceMgr::init(ID param_1,SEL param_2)

{
  ID IVar1;
  ID local_14;
  undefined *local_10;
  
  local_10 = PTR_CTRResourceMgr_00388938;
  local_14 = param_1;
  IVar1 = ResourceMgr::init((ID)&local_14,PTR_s_init_00382150);
  if (IVar1 != 0) {
    ResourceMgr::setResList_(IVar1,PTR_s_setResList__003832d0,(ResEntry *)&DAT_00322050);
  }
  return IVar1;
}



// ===== -[CTRResourceMgr getResource:] @ 0x6a4d9 =====

/* Function Stack Size: 0xc bytes */

ID CTRResourceMgr::getResource_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID local_1c;
  undefined *local_18;
  
  puVar1 = PTR_CTRResourceMgr_00387f14;
  iVar2 = handleRetinaResource_
                    ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_handleRetinaResource__003832d4,param_3);
  iVar2 = handleLocalizedResource_((ID)puVar1,PTR_s_handleLocalizedResource__003832d8,iVar2);
  local_18 = PTR_CTRResourceMgr_00388938;
  local_1c = param_1;
  IVar3 = ResourceMgr::getResource_((ID)&local_1c,PTR_s_getResource__0038232c,iVar2);
  if (param_3 == 10) {
    IVar4 = DAT_00393534;
    if (DAT_00393534 == 0) {
      IVar4 = _objc_msgSend((ID)PTR_SystemFont_00388184,PTR_s_alloc_0038215c);
      DAT_00393534 = SystemFont::initWithFontID_andFirstPlaceFont_
                               (IVar4,PTR_s_initWithFontID_andFirstPlaceFont_003832dc,1,IVar3);
      IVar4 = DAT_00393534;
    }
  }
  else if (param_3 == 9) {
    IVar4 = DAT_00393530;
    if (DAT_00393530 == 0) {
      IVar4 = _objc_msgSend((ID)PTR_SystemFont_00388184,PTR_s_alloc_0038215c);
      DAT_00393530 = SystemFont::initWithFontID_andFirstPlaceFont_
                               (IVar4,PTR_s_initWithFontID_andFirstPlaceFont_003832dc,0,IVar3);
      IVar4 = DAT_00393530;
    }
  }
  else {
    IVar4 = IVar3;
  }
  return IVar4;
}



// ===== -[CTRResourceMgr UIImageFromResource:] @ 0x6a665 =====

/* Function Stack Size: 0xc bytes */

ID CTRResourceMgr::UIImageFromResource_(ID param_1,SEL param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  ID IVar4;
  ID IVar5;
  undefined **ppuVar6;
  ID IVar7;
  
  puVar1 = PTR_CTRResourceMgr_00387f14;
  iVar2 = handleRetinaResource_
                    ((ID)PTR_CTRResourceMgr_00387f14,PTR_s_handleRetinaResource__003832d4,param_3);
  iVar2 = handleLocalizedResource_((ID)puVar1,PTR_s_handleLocalizedResource__003832d8,iVar2);
  puVar1 = PTR_resList_00320e0c;
  iVar3 = *(int *)(param_1 + *(int *)PTR_resList_00320e0c);
  if (iVar3 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                 ,0x1f6,"-[CTRResourceMgr UIImageFromResource:]");
    iVar3 = *(int *)(param_1 + *(int *)puVar1);
  }
  IVar7 = *(ID *)(iVar3 + iVar2 * 0xc);
  IVar4 = *(ID *)(iVar3 + iVar2 * 0xc + 8);
  if (IVar4 == 0) {
    IVar4 = 0;
  }
  else {
    IVar4 = _objc_msgSend(IVar4,PTR_s_dataUsingEncoding__003831f4,4);
    IVar5 = _objc_msgSend((ID)PTR_XMLDocument_00388188,PTR_s_create_00382148);
    XMLParser::parseData_(IVar5,PTR_s_parseData__003832e0,IVar4);
    IVar4 = *(ID *)(IVar5 + *(int *)PTR_root_00320e10);
  }
  puVar1 = PTR_attributes_00320a9c;
  IVar5 = *(ID *)(IVar4 + *(int *)PTR_attributes_00320a9c);
  if (IVar5 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                 ,0x208,"-[CTRResourceMgr UIImageFromResource:]");
    IVar5 = *(ID *)(IVar4 + *(int *)puVar1);
  }
  IVar5 = _objc_msgSend(IVar5,PTR_s_objectForKey__00382178,&cf_format);
  IVar5 = _objc_msgSend(IVar5,PTR_s_intValue_00382180);
  if (IVar5 - 5 < 2) {
    ppuVar6 = &PTR_s_loadPVRTCTextureImage_Info__003832e4;
  }
  else {
    ppuVar6 = &PTR_s_loadTextureImage_Info__003832e8;
  }
  ResourceMgr::loadTextureImage_Info_(param_1,*ppuVar6,IVar7,IVar4);
  if (IVar7 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                 ,0x213,"-[CTRResourceMgr UIImageFromResource:]");
  }
  if (*(int *)(IVar4 + *(int *)puVar1) == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                 ,0x214,"-[CTRResourceMgr UIImageFromResource:]");
  }
  IVar4 = ResourceMgr::fullPathFromRelativePath_
                    ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,IVar7);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar4 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (PTR__OBJC_CLASS___UIImage_00388190,PTR_s_imageWithContentsOfFile__003832f0,
                     IVar4);
  return IVar4;
}



// ===== -[CTRResourceMgr loadPack:] @ 0x6a875 =====

/* Function Stack Size: 0xc bytes */

void CTRResourceMgr::loadPack_(ID param_1,SEL param_2,int *param_3)

{
  undefined *op;
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int *piVar4;
  bool bVar5;
  ID IVar6;
  int iVar7;
  
  piVar4 = handleRetinaPack_((ID)PTR_CTRResourceMgr_00387f14,PTR_s_handleRetinaPack__003832f4,
                             param_3);
  puVar3 = PTR_s_addResourceToLoadQueue__003832f8;
  puVar2 = PTR_s_handleLocalizedResource__003832d8;
  puVar1 = PTR_s_hasResource__003830e8;
  op = PTR_s_stringWithFormat__003822e8;
  iVar7 = *piVar4;
  while (iVar7 != 0xffffffff) {
    piVar4 = piVar4 + 1;
    iVar7 = handleLocalizedResource_((ID)PTR_CTRResourceMgr_00387f14,puVar2,iVar7);
    bVar5 = ResourceMgr::hasResource_(param_1,puVar1,iVar7);
    if (bVar5 == 0) {
      ResourceMgr::addResourceToLoadQueue_(param_1,puVar3,iVar7);
    }
    else {
      IVar6 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,
                         &cf_ResourceID_distryingtoloadtwice,iVar7);
      FUN_0006462c(IVar6,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                   ,0x228,"-[CTRResourceMgr loadPack:]");
    }
    iVar7 = *piVar4;
  }
  return;
}



// ===== -[CTRResourceMgr freePack:] @ 0x6a951 =====

/* Function Stack Size: 0xc bytes */

void CTRResourceMgr::freePack_(ID param_1,SEL param_2,int *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  bool bVar7;
  int iVar8;
  
  piVar5 = handleRetinaPack_((ID)PTR_CTRResourceMgr_00387f14,PTR_s_handleRetinaPack__003832f4,
                             param_3);
  puVar3 = PTR_s_freeResource__003832fc;
  puVar2 = PTR_s_handleLocalizedResource__003832d8;
  puVar1 = PTR_s_hasResource__003830e8;
  iVar4 = 0;
  do {
    iVar8 = iVar4;
    iVar4 = iVar8 + 1;
  } while (piVar5[iVar8] != 0xffffffff);
  while (0 < iVar8) {
    iVar8 = iVar8 + -1;
    iVar6 = handleLocalizedResource_((ID)PTR_CTRResourceMgr_00387f14,puVar2,piVar5[iVar8]);
    bVar7 = ResourceMgr::hasResource_(param_1,puVar1,iVar6);
    if (bVar7 != 0) {
      ResourceMgr::freeResource_(param_1,puVar3,iVar6);
    }
  }
  return;
}



// ===== -[CTRResourceMgr loadJPEGWithAlpha:] @ 0x6aa01 =====

/* Function Stack Size: 0xc bytes */

ID CTRResourceMgr::loadJPEGWithAlpha_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  char cVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  
  IVar5 = _NSSearchPathForDirectoriesInDomains(0xd,1,1);
  IVar6 = _objc_msgSend(IVar5,PTR_s_count_00382254);
  if (IVar6 == 0) {
    IVar5 = 0;
  }
  else {
    IVar5 = _objc_msgSend(IVar5,PTR_s_objectAtIndex__00382410,0);
  }
  puVar1 = PTR_s_stringByReplacingOccurrencesOfSt_003825d4;
  IVar6 = _objc_msgSend(param_3,PTR_s_stringByReplacingOccurrencesOfSt_003825d4,&cf__jpeg,
                        &cf__processed_png);
  IVar5 = _objc_msgSend(IVar5,PTR_s_stringByAppendingPathComponent__00382e20,IVar6);
  IVar6 = NSFileManager::defaultManager
                    ((ID)PTR__OBJC_CLASS___NSFileManager_00388150,PTR_s_defaultManager_00383128);
  IVar6 = NSFileManager::fileExistsAtPath_(IVar6,PTR_s_fileExistsAtPath__0038312c,IVar5);
  if (((IVar6 & 0xff) == 0) ||
     (cVar4 = CTRPreferences::isFirstLaunchAfterUpdate
                        ((ID)PTR_CTRPreferences_00387f18,PTR_s_isFirstLaunchAfterUpdate_00383300),
     cVar4 != '\0')) {
    puVar2 = PTR_s_fullPathFromRelativePath__003832ec;
    IVar6 = ResourceMgr::fullPathFromRelativePath_
                      ((ID)PTR_ResourceMgr_0038818c,PTR_s_fullPathFromRelativePath__003832ec,param_3
                      );
    puVar3 = PTR_ResourceMgr_0038818c;
    IVar7 = _objc_msgSend(param_3,puVar1,&cf__jpeg,&cf__alpha_png);
    IVar7 = ResourceMgr::fullPathFromRelativePath_((ID)puVar3,puVar2,IVar7);
    IVar8 = UIColor::blackColor((ID)PTR__OBJC_CLASS___UIColor_00388194,PTR_s_blackColor_00383308);
    puVar1 = PTR_s_imageWithContentsOfFile__003832f0;
    IVar7 = UIImage::imageWithContentsOfFile_
                      ((ID)PTR__OBJC_CLASS___UIImage_00388190,
                       PTR_s_imageWithContentsOfFile__003832f0,IVar7);
    IVar6 = UIImage::imageWithContentsOfFile_((ID)PTR__OBJC_CLASS___UIImage_00388190,puVar1,IVar6);
    IVar6 = UIImage::mh_combineWithAlphaImage_backgroundColor_
                      (IVar6,PTR_s_mh_combineWithAlphaImage_backgro_0038330c,IVar7,IVar8);
    IVar7 = _UIImagePNGRepresentation();
    _objc_msgSend(IVar7,PTR_s_writeToFile_atomically__00383310,IVar5,1);
  }
  else {
    IVar6 = UIImage::imageWithContentsOfFile_
                      ((ID)PTR__OBJC_CLASS___UIImage_00388190,
                       PTR_s_imageWithContentsOfFile__003832f0,IVar5);
  }
  IVar5 = _objc_msgSend((ID)PTR_Texture2D_00387edc,PTR_s_alloc_0038215c);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  IVar5 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar5,PTR_s_initWithImage__00383304,IVar6);
  return IVar5;
}



// ===== -[CTRResourceMgr loadRes:forPack:] @ 0x6abf9 =====

/* Function Stack Size: 0x10 bytes */

char CTRResourceMgr::loadRes_forPack_(ID param_1,SEL param_2,int param_3,int param_4)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  puVar1 = PTR_s_handleRetinaResource__003832d4;
  iVar2 = *(int *)(&DAT_00316c14 + param_4 * 0x48);
  piVar3 = (int *)(&DAT_00316c18 + param_4 * 0x48);
  do {
    iVar2 = handleRetinaResource_((ID)PTR_CTRResourceMgr_00387f14,puVar1,iVar2);
    if (iVar2 == param_3) {
      return '\x01';
    }
    iVar2 = *piVar3;
    piVar3 = piVar3 + 1;
  } while (iVar2 != 0xffffffff);
  return '\0';
}



// ===== -[CTRResourceMgr loadResPack:forPack:] @ 0x6ac55 =====

/* Function Stack Size: 0x10 bytes */

void CTRResourceMgr::loadResPack_forPack_(ID param_1,SEL param_2,int *param_3,int param_4)

{
  undefined *op;
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  char cVar5;
  int *piVar6;
  bool bVar7;
  ID IVar8;
  int iVar9;
  
  piVar6 = handleRetinaPack_((ID)PTR_CTRResourceMgr_00387f14,PTR_s_handleRetinaPack__003832f4,
                             param_3);
  puVar4 = PTR_s_loadRes_forPack__00383314;
  puVar3 = PTR_s_addResourceToLoadQueue__003832f8;
  puVar2 = PTR_s_handleLocalizedResource__003832d8;
  puVar1 = PTR_s_hasResource__003830e8;
  op = PTR_s_stringWithFormat__003822e8;
  iVar9 = *piVar6;
  while (iVar9 != 0xffffffff) {
    piVar6 = piVar6 + 1;
    iVar9 = handleLocalizedResource_((ID)PTR_CTRResourceMgr_00387f14,puVar2,iVar9);
    cVar5 = loadRes_forPack_(param_1,puVar4,iVar9,param_4);
    if (cVar5 != '\0') {
      bVar7 = ResourceMgr::hasResource_(param_1,puVar1,iVar9);
      if (bVar7 == 0) {
        ResourceMgr::addResourceToLoadQueue_(param_1,puVar3,iVar9);
      }
      else {
        IVar8 = NSString::stringWithFormat_
                          ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,
                           &cf_ResourceID_distryingtoloadtwice,iVar9);
        FUN_0006462c(IVar8,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/CTRResourceMgr.m"
                     ,0x277,"-[CTRResourceMgr loadResPack:forPack:]");
      }
    }
    iVar9 = *piVar6;
  }
  return;
}



