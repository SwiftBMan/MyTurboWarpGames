// Cut the Rope 2.6 (iOS) -[ ElementFactory ] decompiled by Ghidra

// ===== -[ElementFactory init] @ 0x2166d =====

/* Function Stack Size: 0x8 bytes */

ID ElementFactory::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  ID IVar3;
  ID local_18;
  undefined *local_14;
  
  puVar1 = PTR_s_init_00382150;
  local_14 = PTR_ElementFactory_00388908;
  local_18 = param_1;
  IVar2 = NSObject::init((ID)&local_18,PTR_s_init_00382150);
  if (IVar2 != 0) {
    IVar3 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar3 = DynamicArray::init(IVar3,puVar1);
    *(ID *)(IVar2 + postLink) = IVar3;
  }
  return IVar2;
}



// ===== -[ElementFactory dealloc] @ 0x216d1 =====

/* Function Stack Size: 0x8 bytes */

void ElementFactory::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + postLink),PTR_s_release_00382168);
  local_10 = PTR_ElementFactory_00388908;
  local_14 = param_1;
  NSObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[ElementFactory generateElement:] @ 0x2171d =====

/* Function Stack Size: 0xc bytes */

ID ElementFactory::generateElement_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *self;
  ID self_00;
  ID self_01;
  ID IVar1;
  int iVar2;
  ID IVar3;
  undefined4 uVar4;
  ID IVar5;
  uint uVar6;
  int iVar7;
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
  
  iVar2 = postLink;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  _objc_msgSend(*(ID *)(param_1 + postLink),PTR_s_removeAllObjects_00382918);
  self_00 = generateElementsRecursively_
                      (param_1,PTR_s_generateElementsRecursively__0038291c,param_3);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_74 = 0;
  local_84 = 0;
  self_01 = *(ID *)(param_1 + iVar2);
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(self_01,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64
                        ,0x10);
  op_01 = PTR_s_stringWithFormat__003822e8;
  op_00 = PTR_s_getChildWithName__00382258;
  if (IVar1 != 0) {
    iVar2 = *local_7c;
    do {
      uVar6 = 0;
      do {
        if (*local_7c != iVar2) {
          _objc_enumerationMutation(self_01);
        }
        iVar7 = *(int *)(iStack_80 + uVar6 * 4);
        IVar3 = _objc_msgSend(self_00,op_00,*(undefined4 *)(iVar7 + PostLinkData::name));
        self = PTR__OBJC_CLASS___NSString_00387f00;
        if (IVar3 == 0) {
          uVar4 = FUN_00008660(param_3);
          IVar5 = NSString::stringWithFormat_
                            ((ID)self,op_01,&cf_XMLerror____xmlstack___,
                             &cf_Can_tpostlinktimelineaction,uVar4);
          FUN_0006462c(IVar5,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                       ,0x4f,"-[ElementFactory generateElement:]");
        }
        uVar6 = uVar6 + 1;
        **(ID **)(iVar7 + PostLinkData::address) = IVar3;
      } while (uVar6 < IVar1);
      IVar1 = _objc_msgSend(self_01,op,&local_84,auStack_64,0x10);
    } while (IVar1 != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return self_00;
}



// ===== -[ElementFactory generateElementsRecursively:] @ 0x218b1 =====

/* Function Stack Size: 0xc bytes */

ID ElementFactory::generateElementsRecursively_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *puVar4;
  undefined *puVar5;
  undefined *op_05;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  ID self;
  int iVar9;
  
  puVar3 = PTR_name_00320aa8;
  IVar6 = _NSClassFromString(*(undefined4 *)(param_3 + *(int *)PTR_name_00320aa8));
  if (IVar6 == 0) {
    IVar6 = 0;
  }
  else {
    IVar6 = _objc_msgSend(IVar6,PTR_s_createFromXML__00382920,param_3);
    setBasicParams_forElement_(param_1,PTR_s_setBasicParams_forElement__00382924,param_3,IVar6);
    op_03 = PTR_s_count_00382254;
    puVar2 = PTR_childs_00320aa0;
    if (*(ID *)(param_3 + *(int *)PTR_childs_00320aa0) != 0) {
      IVar7 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_childs_00320aa0),PTR_s_count_00382254);
      op_05 = PTR_s_addTimeline_withID__0038292c;
      puVar5 = PTR_s_createTimeline_forElement__00382928;
      puVar4 = PTR_s_generateElementsRecursively__0038291c;
      op_04 = PTR_s_objectAtIndex__00382410;
      op_02 = PTR_s_addChild__00382194;
      op_01 = PTR_s_intValue_00382180;
      op_00 = PTR_s_objectForKey__00382178;
      op = PTR_s_isEqualToString__00382170;
      puVar1 = PTR_attributes_00320a9c;
      if (0 < (int)IVar7) {
        iVar9 = 0;
        do {
          IVar7 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),op_04,iVar9);
          self = *(ID *)(IVar7 + *(int *)puVar3);
          IVar8 = _objc_msgSend(self,op,&cf_Timeline);
          if (((IVar8 & 0xff) == 0) &&
             (IVar8 = _objc_msgSend(self,op,&cf_Sequence), (IVar8 & 0xff) == 0)) {
            IVar7 = generateElementsRecursively_(param_1,puVar4,IVar7);
            if (IVar7 != 0) {
              _objc_msgSend(IVar6,op_02);
            }
          }
          else {
            IVar8 = *(ID *)(IVar7 + *(int *)puVar1);
            if (IVar8 == 0) {
              FUN_0006462c(&cf_Assert,
                           "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                           ,0x6c,"-[ElementFactory generateElementsRecursively:]");
              IVar8 = *(ID *)(IVar7 + *(int *)puVar1);
            }
            IVar8 = _objc_msgSend(IVar8,op_00,&cf_ID);
            if (IVar8 == 0) {
              FUN_0006462c(&cf_Assert,
                           "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                           ,0x6e,"-[ElementFactory generateElementsRecursively:]");
            }
            IVar8 = _objc_msgSend(IVar8,op_01);
            IVar7 = createTimeline_forElement_(param_1,puVar5,IVar7,IVar6);
            _objc_msgSend(IVar6,op_05,IVar7,IVar8);
          }
          IVar7 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),op_03);
          iVar9 = iVar9 + 1;
        } while (iVar9 < (int)IVar7);
      }
    }
  }
  return IVar6;
}



// ===== -[ElementFactory createKeyFrame:forTimeline:ofType:Element:] @ 0x21add =====

/* Function Stack Size: 0x18 bytes */

void ElementFactory::createKeyFrame_forTimeline_ofType_Element_
               (ID param_1,SEL param_2,ID param_3,ID param_4,int param_5,ID param_6)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *op_06;
  undefined *op_07;
  undefined *op_08;
  undefined *op_09;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  ID IVar6;
  undefined4 uVar7;
  ID IVar8;
  ID IVar9;
  ID IVar10;
  ID IVar11;
  ID IVar12;
  ID IVar13;
  ID IVar14;
  ID IVar15;
  ID IVar16;
  uint uVar17;
  uint uVar18;
  int iVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 local_84;
  undefined8 local_7c;
  undefined8 local_74;
  undefined8 uStack_6c;
  undefined1 auStack_64 [64];
  int local_24;
  
  puVar2 = PTR__OBJC_CLASS___NSString_00387f00;
  puVar1 = PTR_data_00320aa4;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar6 = *(ID *)(param_3 + *(int *)PTR_data_00320aa4);
  if (IVar6 == 0) {
    uVar7 = FUN_00008660(param_3);
    IVar6 = NSString::stringWithFormat_
                      ((ID)puVar2,PTR_s_stringWithFormat__003822e8,&cf_XMLerror_nodata_xmlstack___,
                       uVar7);
    FUN_0006462c(IVar6,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                 ,0x83,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
    IVar6 = *(ID *)(param_3 + *(int *)puVar1);
  }
  op_09 = PTR_s_componentsSeparatedByString__00382930;
  IVar6 = _objc_msgSend(IVar6,PTR_s_componentsSeparatedByString__00382930,&cf__);
  op_00 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_74 = 0;
  uStack_6c = 0;
  local_84 = 0;
  local_7c = 0;
  IVar8 = _objc_msgSend(IVar6,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  iVar5 = postLink;
  puVar3 = PTR_s_initWithAddress_andName__00382934;
  op_08 = PTR_s_objectAtIndex__00382410;
  op_07 = PTR_s_addKeyFrame__00382310;
  op_06 = PTR_s_stringWithFormat__003822e8;
  op_05 = PTR_s_allocAndAutorelease_003822a4;
  op_04 = PTR_s_count_00382254;
  op_03 = PTR_s_floatValue_00382184;
  op_02 = PTR_s_intValue_00382180;
  op_01 = PTR_s_isEqualToString__00382170;
  op = PTR_s_addObject__00382160;
  puVar2 = PTR_s_init_00382150;
  puVar1 = PTR_actionTarget_00320a80;
  if (IVar8 != 0) {
    iVar19 = *(int *)local_7c;
    do {
      uVar17 = 0;
      do {
        if (*(int *)local_7c != iVar19) {
          _objc_enumerationMutation(IVar6);
        }
        IVar9 = _objc_msgSend(*(ID *)(local_84._4_4_ + uVar17 * 4),op_09,&cf__);
        IVar10 = _objc_msgSend(IVar9,op_04);
        if (IVar10 != 2) {
          FUN_0006462c(&cf_Errorintimeline,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                       ,0x8a,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
        }
        IVar10 = _objc_msgSend(IVar9,op_08,1);
        IVar10 = _objc_msgSend(IVar10,op_03);
        IVar9 = _objc_msgSend(IVar9,op_08,0);
        IVar9 = _objc_msgSend(IVar9,op_09,&cf__);
        switch(param_5) {
        case 0:
          IVar11 = _objc_msgSend(IVar9,op_04);
          puVar4 = PTR__OBJC_CLASS___NSString_00387f00;
          if (IVar11 != 2) {
            uVar7 = FUN_00008660(param_3);
            IVar11 = NSString::stringWithFormat_
                               ((ID)puVar4,op_06,&cf_XMLerror____xmlstack___,&cf_Errorintimeline,
                                uVar7);
            FUN_0006462c(IVar11,
                         "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                         ,0x91,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
          }
          IVar11 = _objc_msgSend(IVar9,op_08,0);
          IVar11 = _objc_msgSend(IVar11,op_03);
          IVar9 = _objc_msgSend(IVar9,op_08,1);
          IVar9 = _objc_msgSend(IVar9,op_03);
          uVar21 = FPToFixed(CONCAT44(IVar11,IVar11),0,0,3,0x20);
          uVar7 = 0;
          uVar21 = FixedToFP(uVar21,0,0,0,0x20);
          uVar20 = FPToFixed(CONCAT44(IVar9,IVar9),0,0,3,0x20);
          IVar11 = (ID)uVar21;
          uVar21 = FixedToFP(uVar20,0,0,0,0x20);
          IVar9 = (ID)uVar21;
          goto LAB_00021e64;
        case 2:
          IVar11 = _objc_msgSend(IVar9,op_04);
          puVar4 = PTR__OBJC_CLASS___NSString_00387f00;
          if (IVar11 != 2) {
            uVar7 = FUN_00008660(param_3);
            IVar11 = NSString::stringWithFormat_
                               ((ID)puVar4,op_06,&cf_XMLerror____xmlstack___,&cf_Errorintimeline,
                                uVar7);
            FUN_0006462c(IVar11,
                         "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                         ,0x97,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
          }
          IVar11 = _objc_msgSend(IVar9,op_08,0);
          IVar11 = _objc_msgSend(IVar11,op_03);
          IVar9 = _objc_msgSend(IVar9,op_08,1);
          IVar9 = _objc_msgSend(IVar9,op_03);
          uVar7 = 2;
LAB_00021e64:
          _objc_msgSend(param_4,op_07,IVar10,uVar7,0,IVar11,IVar9);
          break;
        case 3:
          IVar11 = _objc_msgSend(IVar9,op_04);
          puVar4 = PTR__OBJC_CLASS___NSString_00387f00;
          if (IVar11 != 1) {
            uVar7 = FUN_00008660(param_3);
            IVar11 = NSString::stringWithFormat_
                               ((ID)puVar4,op_06,&cf_XMLerror____xmlstack___,&cf_Errorintimeline,
                                uVar7);
            FUN_0006462c(IVar11,
                         "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                         ,0x9d,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
          }
          IVar9 = _objc_msgSend(IVar9,op_08,0);
          IVar9 = _objc_msgSend(IVar9,op_03);
          uVar21 = FPToFixed(CONCAT44(IVar9,IVar9),0,0,3,0x20);
          uVar21 = FixedToFP(uVar21,0,0,0,0x20);
          _objc_msgSend(param_4,op_07,(int)uVar21,IVar10,3,0,(int)uVar21);
          break;
        case 4:
          IVar11 = _objc_msgSend(IVar9,op_04);
          puVar4 = PTR__OBJC_CLASS___NSString_00387f00;
          if (IVar11 != 4) {
            uVar7 = FUN_00008660(param_3);
            IVar11 = NSString::stringWithFormat_
                               ((ID)puVar4,op_06,&cf_XMLerror____xmlstack___,&cf_Errorintimeline,
                                uVar7);
            FUN_0006462c(IVar11,
                         "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                         ,0xa2,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
          }
          IVar11 = _objc_msgSend(IVar9,op_08,0);
          IVar11 = _objc_msgSend(IVar11,op_03);
          IVar12 = _objc_msgSend(IVar9,op_08,1);
          IVar12 = _objc_msgSend(IVar12,op_03);
          IVar13 = _objc_msgSend(IVar9,op_08,2);
          IVar13 = _objc_msgSend(IVar13,op_03);
          IVar9 = _objc_msgSend(IVar9,op_08,3);
          IVar9 = _objc_msgSend(IVar9,op_03);
          _objc_msgSend(param_4,op_07,IVar10,4,0,IVar11,IVar12,IVar13,IVar9);
          break;
        case 5:
          IVar11 = _objc_msgSend(IVar9,op_04);
          puVar4 = PTR__OBJC_CLASS___NSString_00387f00;
          if ((IVar11 & 3) != 0) {
            uVar7 = FUN_00008660(param_3);
            IVar11 = NSString::stringWithFormat_
                               ((ID)puVar4,op_06,&cf_XMLerror____xmlstack___,&cf_Errorintimeline,
                                uVar7);
            FUN_0006462c(IVar11,
                         "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                         ,0xaa,"-[ElementFactory createKeyFrame:forTimeline:ofType:Element:]");
          }
          IVar11 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op_05);
          IVar11 = DynamicArray::init(IVar11,puVar2);
          IVar12 = _objc_msgSend(IVar9,op_04);
          if (IVar12 != 0) {
            uVar18 = 0;
            do {
              IVar12 = _objc_msgSend(IVar9,op_08,uVar18);
              IVar13 = _objc_msgSend(IVar9,op_08,uVar18 + 1);
              IVar14 = _objc_msgSend(IVar9,op_08,uVar18 + 2);
              IVar14 = _objc_msgSend(IVar14,op_02);
              IVar15 = _objc_msgSend(IVar9,op_08,uVar18 + 3);
              IVar15 = _objc_msgSend(IVar15,op_02);
              IVar16 = _objc_msgSend(IVar13,op_01,&cf_self);
              if ((IVar16 & 0xff) == 0) {
                IVar12 = FUN_00086e98(0,IVar12,IVar14,IVar15);
                DynamicArray::addObject_(IVar11,op,IVar12);
                IVar14 = _objc_msgSend((ID)PTR_PostLinkData_00387fdc,op_05);
                IVar13 = PostLinkData::initWithAddress_andName_
                                   (IVar14,puVar3,(ID *)(IVar12 + *(int *)puVar1),IVar13);
                IVar12 = *(ID *)(param_1 + iVar5);
              }
              else {
                IVar13 = FUN_00086e98(param_6,IVar12,IVar14,IVar15);
                IVar12 = IVar11;
              }
              _objc_msgSend(IVar12,op,IVar13);
              IVar12 = _objc_msgSend(IVar9,op_04);
              uVar18 = uVar18 + 4;
            } while (uVar18 < IVar12);
          }
          _objc_msgSend(param_4,op_07,IVar10,5,0,IVar11);
        }
        uVar17 = uVar17 + 1;
      } while (uVar17 < IVar8);
      IVar8 = _objc_msgSend(IVar6,op_00,&local_84,auStack_64,0x10);
    } while (IVar8 != 0);
  }
  IVar6 = _objc_msgSend(param_4,PTR_s_getTrack__00382938,param_5);
  IVar8 = _objc_msgSend(param_3,PTR_s_hasAttr__0038293c,&cf_relative);
  if (IVar8 == 1) {
    IVar8 = _objc_msgSend(param_3,PTR_s_intAttr__00382940,&cf_relative);
    *(bool *)(IVar6 + *(int *)PTR_relative_00320a98) = IVar8 != 0;
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[ElementFactory createTimeline:forElement:] @ 0x221e5 =====

/* Function Stack Size: 0x10 bytes */

ID ElementFactory::createTimeline_forElement_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  KeyFrame KVar1;
  undefined1 auVar2 [20];
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *puVar9;
  undefined *op_06;
  undefined *op_07;
  undefined *self;
  ID IVar10;
  ID IVar11;
  undefined4 uVar12;
  ID IVar13;
  int iVar14;
  ID IVar15;
  ID IVar16;
  ID IVar17;
  SEL pcVar18;
  ID IVar19;
  uint uVar20;
  ID unaff_s20;
  int iVar21;
  undefined1 in_stack_fffffee8 [12];
  ID local_bc;
  uint local_b8;
  undefined4 local_ac;
  int local_a8;
  undefined4 local_a4;
  int iStack_a0;
  int *local_9c;
  undefined4 uStack_98;
  undefined4 local_94;
  int iStack_90;
  int *piStack_8c;
  undefined4 uStack_88;
  undefined1 auStack_84 [64];
  int local_44;
  
  puVar3 = PTR_s_hasAttr__0038293c;
  local_44 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar10 = _objc_msgSend(param_3,PTR_s_hasAttr__0038293c,&cf_maxKeyFrames);
  if (IVar10 == 1) {
    IVar10 = _objc_msgSend(param_3,PTR_s_intAttr__00382940,&cf_maxKeyFrames);
  }
  else {
    IVar10 = 0x14;
  }
  op_04 = PTR_s_allocAndAutorelease_003822a4;
  IVar11 = _objc_msgSend((ID)PTR_Timeline_00387f08,PTR_s_allocAndAutorelease_003822a4);
  IVar10 = Timeline::initWithMaxKeyFramesOnTrack_
                     (IVar11,PTR_s_initWithMaxKeyFramesOnTrack__0038230c,IVar10);
  IVar11 = _objc_msgSend(param_3,puVar3,&cf_loop);
  if (IVar11 == 1) {
    local_bc = _objc_msgSend(param_3,PTR_s_intAttr__00382940,&cf_loop);
    Timeline::setTimelineLoopType_(IVar10,PTR_s_setTimelineLoopType__00382574,local_bc);
  }
  else {
    local_bc = 0;
  }
  op_00 = PTR_s_isEqualToString__00382170;
  IVar11 = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_name_00320aa8),
                         PTR_s_isEqualToString__00382170,&cf_Sequence);
  puVar5 = PTR__OBJC_CLASS___NSString_00387f00;
  puVar4 = PTR_s_findChildWithTagName_Recursively_00382174;
  puVar6 = PTR_data_00320aa4;
  if ((IVar11 & 0xff) == 0) {
    IVar11 = _objc_msgSend(param_3,PTR_s_findChildWithTagName_Recursively_00382174,&cf_Pos,0);
    IVar13 = _objc_msgSend(param_3,puVar4,&cf_Scale,0);
    IVar15 = _objc_msgSend(param_3,puVar4,&cf_Rotation,0);
    IVar19 = _objc_msgSend(param_3,puVar4,&cf_Color,0);
    unaff_s20 = _objc_msgSend(param_3,puVar4,&cf_Action,0);
    if (IVar11 != 0) {
      createKeyFrame_forTimeline_ofType_Element_
                (param_1,PTR_s_createKeyFrame_forTimeline_ofTyp_00382948,IVar11,IVar10,0,param_4);
    }
    if (IVar13 != 0) {
      createKeyFrame_forTimeline_ofType_Element_
                (param_1,PTR_s_createKeyFrame_forTimeline_ofTyp_00382948,IVar13,IVar10,2,param_4);
    }
    iVar14 = *(int *)PTR____stack_chk_guard_003208fc;
    if (IVar15 != 0) {
      createKeyFrame_forTimeline_ofType_Element_
                (param_1,PTR_s_createKeyFrame_forTimeline_ofTyp_00382948,IVar15,IVar10,3,param_4);
    }
    if (IVar19 != 0) {
      createKeyFrame_forTimeline_ofType_Element_
                (param_1,PTR_s_createKeyFrame_forTimeline_ofTyp_00382948,IVar19,IVar10,4,param_4);
    }
    if (unaff_s20 == 0) goto LAB_0002280a;
    iVar21 = 5;
    pcVar18 = PTR_s_createKeyFrame_forTimeline_ofTyp_00382948;
    IVar11 = IVar10;
  }
  else {
    IVar11 = *(ID *)(param_3 + *(int *)PTR_data_00320aa4);
    if (IVar11 == 0) {
      uVar12 = FUN_00008660(param_3);
      IVar11 = NSString::stringWithFormat_
                         ((ID)puVar5,PTR_s_stringWithFormat__003822e8,
                          &cf_XMLerror_nodata_xmlstack___,uVar12);
      FUN_0006462c(IVar11,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                   ,0xd9,"-[ElementFactory createTimeline:forElement:]");
      IVar11 = *(ID *)(param_3 + *(int *)puVar6);
    }
    puVar6 = PTR_s_componentsSeparatedByString__00382930;
    IVar11 = _objc_msgSend(IVar11,PTR_s_componentsSeparatedByString__00382930,&cf__);
    IVar13 = _objc_msgSend(param_3,puVar3,&cf_delay);
    puVar3 = PTR__OBJC_CLASS___NSString_00387f00;
    if (IVar13 == 0) {
      uVar12 = FUN_00008660(param_3);
      IVar13 = NSString::stringWithFormat_
                         ((ID)puVar3,PTR_s_stringWithFormat__003822e8,
                          &cf_XMLerror_noattribute___xmlstack___,&cf_delay,uVar12);
      FUN_0006462c(IVar13,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                   ,0xdb,"-[ElementFactory createTimeline:forElement:]");
    }
    IVar13 = _objc_msgSend(param_3,PTR_s_floatAttr__00382944,&cf_delay);
    op = PTR_s_countByEnumeratingWithState_obje_0038216c;
    iStack_a0 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_9c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_98 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_94 = 0;
    local_a4 = 0;
    iStack_90 = iStack_a0;
    piStack_8c = local_9c;
    uStack_88 = uStack_98;
    local_b8 = _objc_msgSend(IVar11,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_a4,
                             auStack_84,0x10);
    op_07 = PTR_s_objectAtIndex__00382410;
    op_06 = PTR_s_rangeOfString__00382340;
    puVar9 = PTR_s_addKeyFrame__00382310;
    op_05 = PTR_s_stringWithFormat__003822e8;
    op_03 = PTR_s_count_00382254;
    op_02 = PTR_s_floatValue_00382184;
    op_01 = PTR_s_intValue_00382180;
    puVar8 = PTR_s_addObject__00382160;
    puVar7 = PTR_s_init_00382150;
    puVar5 = PTR_tracks_00320a94;
    puVar4 = PTR_DAT_00320a7c;
    puVar3 = PTR_DAT_00320a78;
    if (local_b8 == 0) {
      IVar15 = 0;
    }
    else {
      iVar14 = *local_9c;
      do {
        uVar20 = 0;
        do {
          if (*local_9c != iVar14) {
            _objc_enumerationMutation(IVar11);
          }
          IVar19 = *(ID *)(iStack_a0 + uVar20 * 4);
          unaff_s20 = IVar13;
          if ((local_bc == 2) && (*(int *)(*(int *)puVar5 + IVar10 + 0x14) == 0)) {
            unaff_s20 = 0;
          }
          IVar15 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,op_04);
          IVar15 = DynamicArray::init(IVar15,puVar7);
          if (IVar19 == 0) {
            local_a8 = 0;
            local_ac = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_ac,IVar19,op_06,&cf__);
            if (local_a8 != 0) {
              IVar16 = _objc_msgSend(IVar19,puVar6,&cf__);
              IVar17 = _objc_msgSend(IVar16,op_03);
              self = PTR__OBJC_CLASS___NSString_00387f00;
              if (IVar17 != 2) {
                uVar12 = FUN_00008660(param_3);
                IVar17 = NSString::stringWithFormat_
                                   ((ID)self,op_05,&cf_XMLerror____xmlstack___,&cf_Sequenceerror,
                                    uVar12);
                FUN_0006462c(IVar17,
                             "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                             ,0xec,"-[ElementFactory createTimeline:forElement:]");
              }
              IVar16 = _objc_msgSend(IVar16,op_07,1);
              IVar17 = _objc_msgSend(IVar16,op_00,&cf_p);
              if ((IVar17 & 0xff) == 0) {
                unaff_s20 = _objc_msgSend(IVar16,op_02);
              }
              else {
                IVar16 = FUN_00086e98(param_4,*(undefined4 *)puVar3,0,0);
                DynamicArray::addObject_(IVar15,puVar8,IVar16);
              }
            }
          }
          uVar12 = *(undefined4 *)puVar4;
          IVar19 = _objc_msgSend(IVar19,op_01);
          IVar19 = FUN_00086e98(param_4,uVar12,IVar19,0);
          DynamicArray::addObject_(IVar15,puVar8,IVar19);
          auVar2._4_12_ = in_stack_fffffee8;
          auVar2._0_4_ = IVar15;
          auVar2._16_4_ = 0;
          KVar1.field1_0x4 = 5;
          KVar1.field0_0x0 = (float)unaff_s20;
          KVar1.field2_0x8 = SUB204(auVar2 << 0x20,0);
          KVar1.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar2 << 0x20,4);
          Timeline::addKeyFrame_(IVar10,puVar9,KVar1);
          uVar20 = uVar20 + 1;
        } while (uVar20 < local_b8);
        local_b8 = _objc_msgSend(IVar11,op,&local_a4,auStack_84,0x10);
      } while (local_b8 != 0);
    }
    iVar14 = *(int *)PTR____stack_chk_guard_003208fc;
    if (local_bc != 1) goto LAB_0002280a;
    iVar21 = 0;
    param_1 = IVar10;
    pcVar18 = PTR_s_addKeyFrame__00382310;
    IVar11 = 5;
    param_4 = IVar15;
  }
  createKeyFrame_forTimeline_ofType_Element_(param_1,pcVar18,unaff_s20,IVar11,iVar21,param_4);
LAB_0002280a:
  if (iVar14 != local_44) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return IVar10;
}



// ===== -[ElementFactory setBasicParams:forElement:] @ 0x2282d =====

/* Function Stack Size: 0x10 bytes */

void ElementFactory::setBasicParams_forElement_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined *puVar21;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *op_06;
  undefined *op_07;
  undefined *op_08;
  undefined *puVar22;
  undefined *puVar23;
  undefined1 uVar24;
  ID self;
  ID IVar25;
  int *piVar26;
  int iVar27;
  ID IVar28;
  undefined4 uVar29;
  int iVar30;
  uint uVar31;
  undefined8 uVar32;
  
  puVar21 = PTR_attributes_00320a9c;
  if (*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c) != 0) {
    self = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c),PTR_s_allKeys_0038294c);
    op_02 = PTR_s_count_00382254;
    IVar25 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar21),PTR_s_count_00382254);
    puVar22 = PTR_s_parseAlignmentString__00382950;
    op_08 = PTR_s_floatAttr__00382944;
    op_07 = PTR_s_intAttr__00382940;
    op_06 = PTR_s_componentsSeparatedByString__00382930;
    op_05 = PTR_s_objectAtIndex__00382410;
    op_04 = PTR_s_stringWithFormat__003822e8;
    op_03 = PTR_s_setName__00382298;
    op_01 = PTR_s_floatValue_00382184;
    op_00 = PTR_s_stringAttr__0038217c;
    op = PTR_s_isEqualToString__00382170;
    puVar20 = PTR_translateY_00320a90;
    puVar19 = PTR_translateX_00320a8c;
    puVar18 = PTR_passTouchEventsToAllChilds_00320a88;
    puVar17 = PTR_passColorToChilds_00320a84;
    puVar16 = PTR_visible_003209d4;
    puVar15 = PTR_updateable_003209d0;
    puVar14 = PTR_touchable_003209cc;
    puVar13 = PTR_rotationCenterY_003209c8;
    puVar12 = PTR_rotationCenterX_003209c4;
    puVar11 = PTR_rotation_003209c0;
    puVar10 = PTR_passTransformationsToChilds_003209bc;
    puVar9 = PTR_color_003209b4;
    puVar8 = PTR_y_00320968;
    puVar7 = PTR_x_00320964;
    puVar6 = PTR_width_00320960;
    puVar5 = PTR_scaleY_0032095c;
    puVar4 = PTR_scaleX_00320958;
    puVar3 = PTR_parentAnchor_00320954;
    puVar2 = PTR_height_0032094c;
    puVar1 = PTR_anchor_00320948;
    if (IVar25 != 0) {
      uVar31 = 0;
      do {
        IVar25 = _objc_msgSend(self,op_05,uVar31);
        IVar28 = _objc_msgSend(IVar25,op,&cf_name);
        if ((IVar28 & 0xff) == 0) {
          IVar28 = _objc_msgSend(IVar25,op,&cf_color);
          if ((IVar28 & 0xff) == 0) {
            IVar28 = _objc_msgSend(IVar25,op,&cf_x);
            if ((IVar28 & 0xff) == 0) {
              IVar28 = _objc_msgSend(IVar25,op,&cf_y);
              if ((IVar28 & 0xff) == 0) {
                IVar28 = _objc_msgSend(IVar25,op,&cf_scaleX);
                if ((IVar28 & 0xff) == 0) {
                  IVar28 = _objc_msgSend(IVar25,op,&cf_scaleY);
                  if ((IVar28 & 0xff) == 0) {
                    IVar28 = _objc_msgSend(IVar25,op,&cf_scale);
                    if ((IVar28 & 0xff) != 0) {
                      IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                      *(ID *)(param_4 + *(int *)puVar5) = IVar25;
                      *(ID *)(param_4 + *(int *)puVar4) = IVar25;
                      goto LAB_00022ee6;
                    }
                    IVar28 = _objc_msgSend(IVar25,op,&cf_rotation);
                    if ((IVar28 & 0xff) == 0) {
                      IVar28 = _objc_msgSend(IVar25,op,&cf_rotationCenterX);
                      if ((IVar28 & 0xff) == 0) {
                        IVar28 = _objc_msgSend(IVar25,op,&cf_rotationCenterY);
                        if ((IVar28 & 0xff) == 0) {
                          IVar28 = _objc_msgSend(IVar25,op,&cf_translateX);
                          if ((IVar28 & 0xff) == 0) {
                            IVar28 = _objc_msgSend(IVar25,op,&cf_translateY);
                            if ((IVar28 & 0xff) == 0) {
                              IVar28 = _objc_msgSend(IVar25,op,&cf_visible);
                              if ((IVar28 & 0xff) == 0) {
                                IVar28 = _objc_msgSend(IVar25,op,&cf_touchable);
                                if ((IVar28 & 0xff) == 0) {
                                  IVar28 = _objc_msgSend(IVar25,op,&cf_updateable);
                                  if ((IVar28 & 0xff) == 0) {
                                    IVar28 = _objc_msgSend(IVar25,op,&cf_passTransformationsToChilds
                                                          );
                                    if ((IVar28 & 0xff) == 0) {
                                      IVar28 = _objc_msgSend(IVar25,op,&cf_passColorToChilds);
                                      if ((IVar28 & 0xff) == 0) {
                                        IVar28 = _objc_msgSend(IVar25,op,
                                                               &cf_passTouchEventsToAllChilds);
                                        if ((IVar28 & 0xff) == 0) {
                                          IVar28 = _objc_msgSend(IVar25,op,&cf_width);
                                          if ((IVar28 & 0xff) == 0) {
                                            IVar28 = _objc_msgSend(IVar25,op,&cf_height);
                                            if ((IVar28 & 0xff) == 0) {
                                              IVar28 = _objc_msgSend(IVar25,op,&cf_anchor);
                                              puVar23 = PTR_BaseElement_00387eec;
                                              if ((IVar28 & 0xff) == 0) {
                                                IVar28 = _objc_msgSend(IVar25,op,&cf_parentAnchor);
                                                puVar23 = PTR_BaseElement_00387eec;
                                                if ((IVar28 & 0xff) == 0) goto LAB_00022ee6;
                                                IVar25 = _objc_msgSend(param_3,op_00,IVar25);
                                                iVar27 = BaseElement::parseAlignmentString_
                                                                   ((ID)puVar23,puVar22,IVar25);
                                                uVar24 = (undefined1)iVar27;
                                                iVar30 = *(int *)puVar3;
                                              }
                                              else {
                                                IVar25 = _objc_msgSend(param_3,op_00,IVar25);
                                                iVar27 = BaseElement::parseAlignmentString_
                                                                   ((ID)puVar23,puVar22,IVar25);
                                                uVar24 = (undefined1)iVar27;
                                                iVar30 = *(int *)puVar1;
                                              }
                                              goto LAB_00022c28;
                                            }
                                            IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                            uVar32 = CONCAT44(IVar25,IVar25);
                                            piVar26 = (int *)puVar2;
                                          }
                                          else {
                                            IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                            uVar32 = CONCAT44(IVar25,IVar25);
                                            piVar26 = (int *)puVar6;
                                          }
                                          uVar32 = FixedToFP(uVar32,0,0,0,0x20);
                                          *(int *)(*piVar26 + param_4) = (int)uVar32;
                                          goto LAB_00022ee6;
                                        }
                                        IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                        piVar26 = (int *)puVar18;
                                      }
                                      else {
                                        IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                        piVar26 = (int *)puVar17;
                                      }
                                    }
                                    else {
                                      IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                      piVar26 = (int *)puVar10;
                                    }
                                  }
                                  else {
                                    IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                    piVar26 = (int *)puVar15;
                                  }
                                }
                                else {
                                  IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                  piVar26 = (int *)puVar14;
                                }
                                iVar30 = *piVar26;
                                uVar24 = 0;
                                if (IVar25 != 0) {
                                  uVar24 = 1;
                                }
                              }
                              else {
                                IVar25 = _objc_msgSend(param_3,op_07,IVar25);
                                iVar30 = *(int *)puVar16;
                                uVar24 = 0;
                                if (IVar25 != 0) {
                                  uVar24 = 1;
                                }
                              }
LAB_00022c28:
                              *(undefined1 *)(param_4 + iVar30) = uVar24;
                              goto LAB_00022ee6;
                            }
                            IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                            piVar26 = (int *)puVar20;
                          }
                          else {
                            IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                            piVar26 = (int *)puVar19;
                          }
                        }
                        else {
                          IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                          piVar26 = (int *)puVar13;
                        }
                      }
                      else {
                        IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                        piVar26 = (int *)puVar12;
                      }
                    }
                    else {
                      IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                      piVar26 = (int *)puVar11;
                    }
                  }
                  else {
                    IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                    piVar26 = (int *)puVar5;
                  }
                }
                else {
                  IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                  piVar26 = (int *)puVar4;
                }
              }
              else {
                IVar25 = _objc_msgSend(param_3,op_08,IVar25);
                piVar26 = (int *)puVar8;
              }
            }
            else {
              IVar25 = _objc_msgSend(param_3,op_08,IVar25);
              piVar26 = (int *)puVar7;
            }
            *(ID *)(param_4 + *piVar26) = IVar25;
          }
          else {
            IVar25 = _objc_msgSend(param_3,op_00,IVar25);
            IVar25 = _objc_msgSend(IVar25,op_06,&cf__);
            IVar28 = _objc_msgSend(IVar25,op_02);
            puVar23 = PTR__OBJC_CLASS___NSString_00387f00;
            if (IVar28 != 4) {
              uVar29 = FUN_00008660(param_3);
              IVar28 = NSString::stringWithFormat_
                                 ((ID)puVar23,op_04,&cf_XMLerror____xmlstack___,&cf_Wrongcolor,
                                  uVar29);
              FUN_0006462c(IVar28,
                           "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/visual/ElementFactory.m"
                           ,0x139,"-[ElementFactory setBasicParams:forElement:]");
            }
            IVar28 = _objc_msgSend(IVar25,op_05,0);
            IVar28 = _objc_msgSend(IVar28,op_01);
            *(ID *)(param_4 + *(int *)puVar9) = IVar28;
            IVar28 = _objc_msgSend(IVar25,op_05,1);
            IVar28 = _objc_msgSend(IVar28,op_01);
            *(ID *)(*(int *)puVar9 + param_4 + 4) = IVar28;
            IVar28 = _objc_msgSend(IVar25,op_05,2);
            IVar28 = _objc_msgSend(IVar28,op_01);
            *(ID *)(*(int *)puVar9 + param_4 + 8) = IVar28;
            IVar25 = _objc_msgSend(IVar25,op_05,3);
            IVar25 = _objc_msgSend(IVar25,op_01);
            *(ID *)(*(int *)puVar9 + param_4 + 0xc) = IVar25;
          }
        }
        else {
          IVar25 = _objc_msgSend(param_3,op_00,IVar25);
          _objc_msgSend(param_4,op_03,IVar25);
        }
LAB_00022ee6:
        IVar25 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar21),op_02);
        uVar31 = uVar31 + 1;
      } while (uVar31 < IVar25);
    }
  }
  return;
}



// ===== -[ElementFactory setVarsAutomatically:forElement:] @ 0x22f09 =====

/* Function Stack Size: 0x10 bytes */

void ElementFactory::setVarsAutomatically_forElement_(ID param_1,SEL param_2,ID param_3,ID param_4)

{
  char cVar1;
  undefined *puVar2;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *puVar3;
  undefined *op_02;
  undefined *op_03;
  ID self;
  ID IVar4;
  char *pcVar5;
  ID IVar6;
  SEL op_04;
  uint uVar7;
  ID local_28;
  ID local_24;
  
  puVar2 = PTR_attributes_00320a9c;
  self = _objc_msgSend(*(ID *)(param_3 + *(int *)PTR_attributes_00320a9c),PTR_s_allKeys_0038294c);
  op = PTR_s_count_00382254;
  IVar4 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),PTR_s_count_00382254);
  op_03 = PTR_s_setIVar_withValue__00382958;
  op_02 = PTR_s_getIVarType__00382954;
  puVar3 = PTR_s_floatAttr__00382944;
  op_01 = PTR_s_intAttr__00382940;
  op_00 = PTR_s_objectAtIndex__00382410;
  if (IVar4 != 0) {
    uVar7 = 0;
    do {
      IVar4 = _objc_msgSend(self,op_00,uVar7);
      pcVar5 = (char *)_objc_msgSend(param_1,op_02,IVar4);
      if (pcVar5 != (char *)0x0) {
        cVar1 = *pcVar5;
        if (cVar1 < 'c') {
          if (cVar1 != 'B') goto LAB_0002301e;
          IVar6 = _objc_msgSend(param_3,op_01,IVar4);
          local_24 = CONCAT31(local_24._1_3_,IVar6 != 0);
          IVar6 = local_24;
        }
        else if (cVar1 == 'c') {
          IVar6 = _objc_msgSend(param_3,op_01,IVar4);
          local_28 = CONCAT31(local_28._1_3_,IVar6 != 0);
          IVar6 = local_28;
        }
        else {
          if (cVar1 == 'f') {
            op_04 = puVar3;
          }
          else {
            if (cVar1 != 'i') goto LAB_0002301e;
            op_04 = op_01;
          }
          IVar6 = _objc_msgSend(param_3,op_04,IVar4);
        }
        _objc_msgSend(param_4,op_03,IVar4,IVar6);
      }
LAB_0002301e:
      IVar4 = _objc_msgSend(*(ID *)(param_3 + *(int *)puVar2),op);
      uVar7 = uVar7 + 1;
    } while (uVar7 < IVar4);
  }
  return;
}



