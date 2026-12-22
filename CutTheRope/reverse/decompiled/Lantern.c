// Cut the Rope 2.6 (iOS) -[ Lantern ] decompiled by Ghidra

// ===== -[Lantern initWithPosition:] @ 0xcd531 =====

/* Function Stack Size: 0x10 bytes */

ID __thiscall Lantern::initWithPosition_(Lantern *this,ID param_1,SEL param_2,Vector param_3)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  KeyFrame KVar4;
  KeyFrame KVar5;
  KeyFrame KVar6;
  KeyFrame KVar7;
  KeyFrame KVar8;
  KeyFrame KVar9;
  KeyFrame KVar10;
  KeyFrame KVar11;
  KeyFrame KVar12;
  KeyFrame KVar13;
  KeyFrame KVar14;
  KeyFrame KVar15;
  KeyFrame KVar16;
  KeyFrame KVar17;
  KeyFrame KVar18;
  KeyFrame KVar19;
  KeyFrame KVar20;
  KeyFrame KVar21;
  KeyFrame KVar22;
  KeyFrame KVar23;
  KeyFrame KVar24;
  KeyFrame KVar25;
  KeyFrame KVar26;
  KeyFrame KVar27;
  KeyFrame KVar28;
  KeyFrame KVar29;
  KeyFrame KVar30;
  KeyFrame KVar31;
  KeyFrame KVar32;
  KeyFrame KVar33;
  KeyFrame KVar34;
  KeyFrame KVar35;
  KeyFrame KVar36;
  undefined1 auVar37 [28];
  undefined1 auVar38 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar43 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [20];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar49 [20];
  undefined1 auVar50 [20];
  undefined1 auVar51 [20];
  undefined1 auVar52 [20];
  undefined1 auVar53 [20];
  undefined1 auVar54 [20];
  undefined1 auVar55 [20];
  undefined1 auVar56 [20];
  undefined1 auVar57 [20];
  undefined1 auVar58 [20];
  undefined1 auVar59 [20];
  undefined1 auVar60 [20];
  undefined1 auVar61 [20];
  undefined *puVar62;
  undefined *puVar63;
  undefined *puVar64;
  undefined *puVar65;
  undefined *puVar66;
  undefined *puVar67;
  undefined *puVar68;
  undefined *puVar69;
  undefined *puVar70;
  undefined *op;
  ID IVar71;
  ID IVar72;
  undefined4 uVar73;
  ID IVar74;
  undefined4 uVar75;
  undefined4 uVar76;
  int iVar77;
  int iVar78;
  int iVar79;
  int iVar80;
  undefined4 in_r3;
  undefined4 uVar81;
  undefined4 uVar82;
  undefined8 uVar83;
  undefined8 uVar84;
  undefined4 in_stack_ffffff5c;
  undefined4 in_stack_ffffff60;
  Lantern *local_38;
  undefined *local_34;
  
  IVar71 = _objc_msgSend((ID)PTR_CTRResourceMgr_00387f14,PTR_s_getResource__0038232c,
                         param_3.field0_0x0,0xb1);
  local_34 = PTR_Lantern_00388b44;
  local_38 = this;
  IVar71 = GameObject::initWithTexture_((ID)&local_38,PTR_s_initWithTexture__003833dc,IVar71);
  if (IVar71 != 0) {
    DAT_00393c38 = 0;
    IVar72 = getAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_getAllLanterns_00382b6c);
    _objc_msgSend(IVar72,PTR_s_addObject__00382160,IVar71);
    _objc_msgSend(IVar71,PTR_s_release_00382168);
    iVar77 = *(int *)PTR_y_00320968;
    *(SEL *)(IVar71 + *(int *)PTR_x_00320964) = param_2;
    *(undefined4 *)(IVar71 + iVar77) = in_r3;
    _objc_msgSend(IVar71,PTR_s_setLanternState__003841b0,0);
    IVar72 = _objc_msgSend((ID)PTR_DelayedDispatcher_00387fe0,PTR_s_allocAndAutorelease_003822a4);
    IVar72 = DelayedDispatcher::init(IVar72,PTR_s_init_00382150);
    _objc_msgSend(IVar71,PTR_s_setDelayedDispatcher__00384144,IVar72);
    puVar66 = PTR_s_createWithResID_Quad__00382348;
    IVar72 = Image::createWithResID_Quad_
                       ((ID)PTR_Image_00387f1c,PTR_s_createWithResID_Quad__00382348,0xb1,1);
    _objc_msgSend(IVar71,PTR_s_setFire__003841b4,IVar72);
    puVar63 = PTR_s_fire_003841b8;
    IVar72 = _objc_msgSend(IVar71,PTR_s_fire_003841b8);
    iVar78 = *(int *)PTR_parentAnchor_00320954;
    uVar3 = (undefined1)*(undefined4 *)PTR_DAT_00320938;
    *(undefined1 *)(IVar72 + iVar78) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar63);
    iVar79 = *(int *)PTR_anchor_00320948;
    *(undefined1 *)(IVar72 + iVar79) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar63);
    puVar62 = PTR_DAT_00320990;
    iVar80 = *(int *)PTR_color_003209b4;
    uVar83 = *(undefined8 *)PTR_DAT_00320990;
    uVar84 = *(undefined8 *)(PTR_DAT_00320990 + 8);
    *(undefined8 *)(IVar72 + iVar80) = uVar83;
    ((undefined8 *)(IVar72 + iVar80))[1] = uVar84;
    IVar72 = _objc_msgSend(IVar71,puVar63);
    puVar69 = PTR_s_doRestoreCutTransparency_0038262c;
    Image::doRestoreCutTransparency(IVar72,PTR_s_doRestoreCutTransparency_0038262c);
    IVar72 = _objc_msgSend(IVar71,puVar63);
    puVar64 = PTR_s_addChild__00382194;
    BaseElement::addChild_(IVar71,PTR_s_addChild__00382194,IVar72);
    puVar68 = PTR_s_createWithMaxKeyFramesOnTrack__003825b4;
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_
                       ((ID)PTR_Timeline_00387f08,PTR_s_createWithMaxKeyFramesOnTrack__003825b4,3);
    puVar65 = PTR_s_addKeyFrame__00382310;
    KVar4.field3_0xc.field0.field1_0x4 = 1.0;
    KVar4._8_8_ = 0x3fb3333300000000;
    KVar4.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffff5c;
    KVar4.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffff60;
    KVar4.field0_0x0 = 0.0;
    KVar4.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,PTR_s_addKeyFrame__00382310,KVar4);
    KVar5.field3_0xc.field0.field1_0x4 = 1.3;
    KVar5._8_8_ = 0x3f86666600000003;
    KVar5.field3_0xc.field4.field0_0x0.field2_0x8 = (float)in_stack_ffffff5c;
    KVar5.field3_0xc.field4.field0_0x0.field3_0xc = (float)in_stack_ffffff60;
    KVar5.field0_0x0 = 0.5;
    KVar5.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar5);
    KVar6.field3_0xc.field0.field1_0x4 = 0.7;
    KVar6._8_8_ = 0x3f33333300000000;
    KVar6.field3_0xc.field4.field0_0x0.field2_0x8 = 0.7;
    KVar6.field3_0xc.field4.field0_0x0.field3_0xc = 0.7;
    KVar6.field0_0x0 = 0.0;
    KVar6.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar6);
    uVar81 = *(undefined4 *)(PTR_DAT_0032098c + 8);
    uVar73 = *(undefined4 *)(PTR_DAT_0032098c + 0xc);
    auVar47 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar45 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar42 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar41 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar39 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar38 = *(undefined1 (*) [16])PTR_DAT_0032098c;
    auVar49._16_4_ = 0;
    auVar49._0_16_ = *(undefined1 (*) [16])PTR_DAT_0032098c;
    KVar7.field2_0x8 = SUB204(auVar49 << 0x20,0);
    KVar7.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar49 << 0x20,4);
    KVar7.field0_0x0 = 0.5;
    KVar7.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar7);
    puVar67 = PTR_s_setTimelineLoopType__00382574;
    Timeline::setTimelineLoopType_(IVar72,PTR_s_setTimelineLoopType__00382574,2);
    IVar74 = _objc_msgSend(IVar71,puVar63);
    puVar70 = PTR_s_addTimeline_withID__0038292c;
    BaseElement::addTimeline_withID_(IVar74,PTR_s_addTimeline_withID__0038292c,IVar72,2);
    IVar72 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xb1,0);
    _objc_msgSend(IVar71,PTR_s_setIdleForm__003841bc,IVar72);
    puVar63 = PTR_s_idleForm_003841c0;
    IVar72 = _objc_msgSend(IVar71,PTR_s_idleForm_003841c0);
    *(undefined1 *)(IVar72 + iVar78) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar63);
    *(undefined1 *)(IVar72 + iVar79) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar63);
    Image::doRestoreCutTransparency(IVar72,puVar69);
    IVar72 = _objc_msgSend(IVar71,puVar63);
    BaseElement::addChild_(IVar71,puVar64,IVar72);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,2);
    auVar50._16_4_ = 0;
    auVar50._0_16_ = auVar38;
    KVar8.field2_0x8 = SUB204(auVar50 << 0x20,0);
    KVar8.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar50 << 0x20,4);
    KVar8.field0_0x0 = 0.0;
    KVar8.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar8);
    uVar82 = *(undefined4 *)(puVar62 + 8);
    uVar75 = *(undefined4 *)(puVar62 + 0xc);
    auVar48 = *(undefined1 (*) [16])puVar62;
    auVar44 = *(undefined1 (*) [16])puVar62;
    auVar43 = *(undefined1 (*) [16])puVar62;
    auVar40 = *(undefined1 (*) [16])puVar62;
    auVar38 = *(undefined1 (*) [16])puVar62;
    auVar51._16_4_ = 0;
    auVar51._0_16_ = *(undefined1 (*) [16])puVar62;
    KVar9.field2_0x8 = SUB204(auVar51 << 0x20,0);
    KVar9.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar51 << 0x20,4);
    KVar9.field0_0x0 = 0.3;
    KVar9.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar9);
    IVar74 = _objc_msgSend(IVar71,puVar63);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,0);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,2);
    auVar52._16_4_ = 0;
    auVar52._0_16_ = auVar38;
    KVar10.field2_0x8 = SUB204(auVar52 << 0x20,0);
    KVar10.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar52 << 0x20,4);
    KVar10.field0_0x0 = 0.0;
    KVar10.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar10);
    auVar53._16_4_ = 0;
    auVar53._0_16_ = auVar39;
    KVar11.field2_0x8 = SUB204(auVar53 << 0x20,0);
    KVar11.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar53 << 0x20,4);
    KVar11.field0_0x0 = 0.3;
    KVar11.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar11);
    IVar74 = _objc_msgSend(IVar71,puVar63);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,1);
    IVar72 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xb1,2);
    _objc_msgSend(IVar71,PTR_s_setActiveForm__003841c4,IVar72);
    op = PTR_s_activeForm_003841c8;
    IVar72 = _objc_msgSend(IVar71,PTR_s_activeForm_003841c8);
    *(undefined1 *)(IVar72 + iVar78) = uVar3;
    IVar72 = _objc_msgSend(IVar71,op);
    *(undefined1 *)(IVar72 + iVar79) = uVar3;
    IVar72 = _objc_msgSend(IVar71,op);
    *(undefined8 *)(IVar72 + iVar80) = uVar83;
    ((undefined8 *)(IVar72 + iVar80))[1] = uVar84;
    puVar63 = PTR_DAT_00320944;
    puVar62 = PTR_DAT_00320914;
    cVar1 = *PTR_DAT_00320944;
    cVar2 = *PTR_DAT_00320914;
    if (cVar2 == '\0' && cVar1 == '\0') {
      IVar72 = _objc_msgSend(IVar71,op);
      *(undefined4 *)(IVar72 + iVar77) = 0x3f800000;
    }
    else if (((cVar1 == '\0') && (cVar2 != '\0')) || ((cVar1 != '\0' && (cVar2 == '\0')))) {
      IVar72 = _objc_msgSend(IVar71,op);
      *(undefined4 *)(IVar72 + iVar77) = 0xbf800000;
    }
    IVar72 = _objc_msgSend(IVar71,op);
    Image::doRestoreCutTransparency(IVar72,puVar69);
    IVar72 = _objc_msgSend(IVar71,op);
    BaseElement::addChild_(IVar71,puVar64,IVar72);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,2);
    auVar54._16_4_ = 0;
    auVar54._0_16_ = auVar40;
    KVar12.field2_0x8 = SUB204(auVar54 << 0x20,0);
    KVar12.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar54 << 0x20,4);
    KVar12.field0_0x0 = 0.0;
    KVar12.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar12);
    auVar55._16_4_ = 0;
    auVar55._0_16_ = auVar41;
    KVar13.field2_0x8 = SUB204(auVar55 << 0x20,0);
    KVar13.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar55 << 0x20,4);
    KVar13.field0_0x0 = 0.3;
    KVar13.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar13);
    IVar74 = _objc_msgSend(IVar71,op);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,0);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,2);
    auVar56._16_4_ = 0;
    auVar56._0_16_ = auVar42;
    KVar14.field2_0x8 = SUB204(auVar56 << 0x20,0);
    KVar14.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar56 << 0x20,4);
    KVar14.field0_0x0 = 0.0;
    KVar14.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar14);
    auVar57._16_4_ = 0;
    auVar57._0_16_ = auVar43;
    KVar15.field2_0x8 = SUB204(auVar57 << 0x20,0);
    KVar15.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar57 << 0x20,4);
    KVar15.field0_0x0 = 0.3;
    KVar15.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar15);
    IVar74 = _objc_msgSend(IVar71,op);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,1);
    IVar72 = Application::sharedPreferences
                       ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
    IVar72 = _objc_msgSend(IVar72,PTR_s_getIntForKey__00382554,*(undefined4 *)PTR_DAT_00320d90);
    IVar72 = Image::createWithResID_Quad_((ID)PTR_Image_00387f1c,puVar66,0xb1,IVar72 + 3);
    _objc_msgSend(IVar71,PTR_s_setInnerCandy__003841cc,IVar72);
    puVar66 = PTR_s_innerCandy_003841d0;
    IVar72 = _objc_msgSend(IVar71,PTR_s_innerCandy_003841d0);
    *(undefined1 *)(IVar72 + iVar78) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar66);
    *(undefined1 *)(IVar72 + iVar79) = uVar3;
    IVar72 = _objc_msgSend(IVar71,puVar66);
    *(undefined8 *)(IVar72 + iVar80) = uVar83;
    ((undefined8 *)(IVar72 + iVar80))[1] = uVar84;
    if ((*puVar63 & *puVar62) == 0) {
      uVar76 = 0xc0800000;
      if (*puVar63 != 0 || *puVar62 != 0) {
        uVar76 = 0xc1000000;
      }
    }
    else {
      uVar76 = 0xc1800000;
    }
    IVar72 = _objc_msgSend(IVar71,puVar66);
    *(undefined4 *)(IVar72 + iVar77) = uVar76;
    IVar72 = _objc_msgSend(IVar71,puVar66);
    Image::doRestoreCutTransparency(IVar72,puVar69);
    IVar72 = _objc_msgSend(IVar71,puVar66);
    BaseElement::addChild_(IVar71,puVar64,IVar72);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,4);
    auVar58._16_4_ = 0;
    auVar58._0_16_ = auVar44;
    KVar16.field2_0x8 = SUB204(auVar58 << 0x20,0);
    KVar16.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar58 << 0x20,4);
    KVar16.field0_0x0 = 0.0;
    KVar16.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar16);
    auVar59._16_4_ = 0;
    auVar59._0_16_ = auVar45;
    KVar17.field2_0x8 = SUB204(auVar59 << 0x20,0);
    KVar17.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar59 << 0x20,4);
    KVar17.field0_0x0 = 0.2;
    KVar17.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar17);
    KVar18.field3_0xc.field0.field1_0x4 = 1.0;
    KVar18._8_8_ = 0x3f80000000000000;
    KVar18.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar81;
    KVar18.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar73;
    KVar18.field0_0x0 = 0.0;
    KVar18.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar18);
    KVar19.field3_0xc.field0.field1_0x4 = 0.8;
    KVar19._8_8_ = 0x3f80000000000000;
    KVar19.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar81;
    KVar19.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar73;
    KVar19.field0_0x0 = 0.07;
    KVar19.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar19);
    KVar20.field3_0xc.field0.field1_0x4 = 1.05;
    KVar20._8_8_ = 0x3f59999a00000000;
    KVar20.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar81;
    KVar20.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar73;
    KVar20.field0_0x0 = 0.05;
    KVar20.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar20);
    KVar21.field3_0xc.field0.field1_0x4 = 1.0;
    KVar21._8_8_ = 0x3f80000000000000;
    KVar21.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar81;
    KVar21.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar73;
    KVar21.field0_0x0 = 0.05;
    KVar21.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar21);
    if ((*puVar63 & *puVar62) == 0) {
      uVar76 = 0xc0800000;
      if (*puVar63 != 0 || *puVar62 != 0) {
        uVar76 = 0xc1000000;
      }
    }
    else {
      uVar76 = 0xc1800000;
    }
    Timeline::addKeyFrame_
              (IVar72,puVar65,(KeyFrame)(ZEXT1228(CONCAT48(uVar73,CONCAT44(uVar81,uVar76))) << 0x80)
              );
    KVar22.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar81;
    KVar22._8_12_ = ZEXT812(0);
    KVar22.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar73;
    KVar22.field0_0x0 = 0.1;
    KVar22.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar22);
    uVar76 = 0xc0800000;
    if (((*puVar63 & *puVar62) == 0) && (uVar76 = 0xbf800000, *puVar63 != 0 || *puVar62 != 0)) {
      uVar76 = 0xc0000000;
    }
    auVar46._4_4_ = uVar81;
    auVar46._0_4_ = uVar76;
    auVar46._8_4_ = uVar73;
    auVar46._12_8_ = 0;
    KVar23.field2_0x8 = SUB204(auVar46 << 0x40,0);
    KVar23.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar46 << 0x40,4);
    KVar23.field0_0x0 = 0.05;
    KVar23.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar23);
    IVar74 = _objc_msgSend(IVar71,puVar66);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,0);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,3);
    auVar60._16_4_ = 0;
    auVar60._0_16_ = auVar47;
    KVar24.field2_0x8 = SUB204(auVar60 << 0x20,0);
    KVar24.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar60 << 0x20,4);
    KVar24.field0_0x0 = 0.0;
    KVar24.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar24);
    KVar25.field3_0xc.field0.field1_0x4 = 0.6;
    KVar25._8_8_ = 0x3f19999a00000000;
    KVar25.field3_0xc.field4.field0_0x0.field2_0x8 = 0.6;
    KVar25.field3_0xc.field4.field0_0x0.field3_0xc = 0.6;
    KVar25.field0_0x0 = 0.06;
    KVar25.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar25);
    auVar61._16_4_ = 0;
    auVar61._0_16_ = auVar48;
    KVar26.field2_0x8 = SUB204(auVar61 << 0x20,0);
    KVar26.field3_0xc.field4.field0_0x0 = (ColorParams)(ColorParams)SUB2016(auVar61 << 0x20,4);
    KVar26.field0_0x0 = 0.04;
    KVar26.field1_0x4 = 4;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar26);
    KVar27.field3_0xc.field0.field1_0x4 = 1.0;
    KVar27._8_8_ = 0x3f80000000000000;
    KVar27.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar27.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar27.field0_0x0 = 0.0;
    KVar27.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar27);
    KVar28.field3_0xc.field0.field1_0x4 = 0.8;
    KVar28._8_8_ = 0x3f93333300000000;
    KVar28.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar28.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar28.field0_0x0 = 0.06;
    KVar28.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar28);
    KVar29.field3_0xc.field0.field1_0x4 = 1.0;
    KVar29._8_8_ = 0x3f80000000000000;
    KVar29.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar29.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar29.field0_0x0 = 0.04;
    KVar29.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar29);
    auVar37._12_4_ = uVar82;
    auVar37._0_12_ = ZEXT812(0);
    auVar37._16_4_ = uVar75;
    auVar37._20_8_ = 0;
    Timeline::addKeyFrame_(IVar72,puVar65,(KeyFrame)(auVar37 << 0x40));
    if ((*puVar63 & *puVar62) == 0) {
      uVar73 = 0xc0800000;
      if (*puVar63 != 0 || *puVar62 != 0) {
        uVar73 = 0xc1000000;
      }
    }
    else {
      uVar73 = 0xc1800000;
    }
    KVar30.field3_0xc.field0.field1_0x4 = (float)uVar73;
    KVar30._8_8_ = 3;
    KVar30.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar30.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar30.field0_0x0 = 0.06;
    KVar30.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar30);
    if ((*puVar63 & *puVar62) == 0) {
      uVar73 = 0x40800000;
      if (*puVar63 != 0 || *puVar62 != 0) {
        uVar73 = 0x41000000;
      }
    }
    else {
      uVar73 = 0x41800000;
    }
    KVar31.field3_0xc.field0.field1_0x4 = (float)uVar73;
    KVar31._8_8_ = 2;
    KVar31.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar31.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar31.field0_0x0 = 0.04;
    KVar31.field1_0x4 = 0;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar31);
    IVar74 = _objc_msgSend(IVar71,puVar66);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,1);
    IVar72 = Timeline::createWithMaxKeyFramesOnTrack_((ID)PTR_Timeline_00387f08,puVar68,5);
    KVar32.field3_0xc.field0.field1_0x4 = 1.0;
    KVar32._8_8_ = 0x3f80000000000001;
    KVar32.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar32.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar32.field0_0x0 = 0.0;
    KVar32.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar32);
    KVar33.field3_0xc.field0.field1_0x4 = 0.93;
    KVar33._8_8_ = 0x3f6e147b00000002;
    KVar33.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar33.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar33.field0_0x0 = 0.35;
    KVar33.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar33);
    KVar34.field3_0xc.field0.field1_0x4 = 0.87;
    KVar34._8_8_ = 0x3f5eb85200000003;
    KVar34.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar34.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar34.field0_0x0 = 0.35;
    KVar34.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar34);
    KVar35.field3_0xc.field0.field1_0x4 = 0.93;
    KVar35._8_8_ = 0x3f6e147b00000002;
    KVar35.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar35.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar35.field0_0x0 = 0.35;
    KVar35.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar35);
    KVar36.field3_0xc.field0.field1_0x4 = 1.0;
    KVar36._8_8_ = 0x3f80000000000003;
    KVar36.field3_0xc.field4.field0_0x0.field2_0x8 = (float)uVar82;
    KVar36.field3_0xc.field4.field0_0x0.field3_0xc = (float)uVar75;
    KVar36.field0_0x0 = 0.35;
    KVar36.field1_0x4 = 2;
    Timeline::addKeyFrame_(IVar72,puVar65,KVar36);
    Timeline::setTimelineLoopType_(IVar72,puVar67,1);
    IVar74 = _objc_msgSend(IVar71,puVar66);
    BaseElement::addTimeline_withID_(IVar74,puVar70,IVar72,2);
  }
  return IVar71;
}



// ===== -[Lantern dealloc] @ 0xce069 =====

/* Function Stack Size: 0x8 bytes */

void Lantern::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  setIdleForm_(param_1,PTR_s_setIdleForm__003841bc,0);
  setActiveForm_(param_1,PTR_s_setActiveForm__003841c4,0);
  setInnerCandy_(param_1,PTR_s_setInnerCandy__003841cc,0);
  setFire_(param_1,PTR_s_setFire__003841b4,0);
  setDelayedDispatcher_(param_1,PTR_s_setDelayedDispatcher__00384144,0);
  local_10 = PTR_Lantern_00388b44;
  local_14 = param_1;
  GameObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Lantern draw] @ 0xce0fd =====

/* Function Stack Size: 0x8 bytes */

void Lantern::draw(ID param_1,SEL param_2)

{
  ID local_20;
  undefined *local_1c;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_Lantern_00388b44;
  local_18 = param_1;
  BaseElement::preDraw((ID)&local_18,PTR_s_preDraw_00382c6c);
  local_1c = PTR_Lantern_00388b44;
  local_20 = param_1;
  BaseElement::postDraw((ID)&local_20,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[Lantern update:] @ 0xce145 =====

/* Function Stack Size: 0xc bytes */

void Lantern::update_(ID param_1,SEL param_2,float param_3)

{
  Vector VVar1;
  undefined *puVar2;
  int iVar3;
  ID IVar4;
  int iVar5;
  SEL in_r2;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  float extraout_s0;
  float extraout_s0_00;
  float in_s1;
  ID local_24;
  undefined *local_20;
  
  iVar9 = *(int *)PTR_y_00320968;
  iVar8 = *(int *)PTR_x_00320964;
  VVar1.field1_0x4 = in_s1;
  VVar1.field0_0x0 = param_3;
  setPrevPos_((Lantern *)param_1,(ID)PTR_s_setPrevPos__00382bb0,*(SEL *)(param_1 + iVar8),VVar1);
  puVar2 = PTR_s_update__0038240c;
  local_20 = PTR_Lantern_00388b44;
  local_24 = param_1;
  GameObject::update_((GameObject *)&local_24,(ID)PTR_s_update__0038240c,in_r2,extraout_s0);
  IVar4 = delayedDispatcher(param_1,PTR_s_delayedDispatcher_00384174);
  update_(IVar4,puVar2,extraout_s0_00);
  iVar3 = DAT_00393c38;
  if (DAT_00393c38 != 0) {
    uVar6 = *(undefined4 *)(param_1 + iVar9);
    uVar7 = *(undefined4 *)(param_1 + iVar8);
    iVar8 = *(int *)PTR_pos_00320bdc;
    iVar9 = *(int *)PTR_prevPos_00320b44;
    *(undefined4 *)(DAT_00393c38 + iVar9) = uVar7;
    *(undefined4 *)(iVar9 + iVar3 + 4) = uVar6;
    *(undefined4 *)(iVar3 + iVar8) = uVar7;
    puVar2 = PTR_s_lanternState_00382b70;
    *(undefined4 *)(iVar3 + iVar8 + 4) = uVar6;
    iVar5 = lanternState(param_1,puVar2);
    if (iVar5 != 1) {
      setLanternState_(param_1,PTR_s_setLanternState__003841b0,1);
    }
  }
  return;
}



// ===== -[Lantern onTouchDownX:Y:] @ 0xce241 =====

/* Function Stack Size: 0x10 bytes */

bool Lantern::onTouchDownX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  float fVar1;
  int iVar2;
  double *pdVar3;
  bool bVar4;
  double dVar5;
  
  fVar1 = (float)FUN_0007b54c(param_3);
  iVar2 = lanternState(param_1,PTR_s_lanternState_00382b70);
  if (iVar2 != 1) {
    return 0;
  }
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    pdVar3 = (double *)&DAT_000ce308;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      pdVar3 = (double *)&DAT_000ce310;
    }
    dVar5 = *pdVar3;
  }
  else {
    dVar5 = DAT_000ce300;
  }
  bVar4 = 0;
  if ((double)fVar1 < dVar5) {
    if (DAT_00393c38 == 0) {
      return 0;
    }
    initiateReleasingCandy(param_1,PTR_s_initiateReleasingCandy_003841d4);
    bVar4 = 1;
  }
  return bVar4;
}



// ===== -[Lantern captureCandy:] @ 0xce321 =====

/* Function Stack Size: 0xc bytes */

void Lantern::captureCandy_(ID param_1,SEL param_2,ID param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  undefined *op_04;
  undefined *op_05;
  undefined *op_06;
  undefined4 uVar8;
  ID self;
  int iVar9;
  int iVar10;
  ID IVar11;
  ID IVar12;
  u_int32_t uVar13;
  undefined4 uVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  ID self_00;
  uint in_fpscr;
  float fVar18;
  double dVar19;
  uint local_bc;
  undefined8 local_b4;
  undefined8 local_ac;
  undefined8 local_a4;
  undefined8 uStack_9c;
  undefined1 auStack_94 [64];
  int local_54;
  
  local_54 = *(int *)PTR____stack_chk_guard_003208fc;
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5b);
  puVar7 = PTR_y_00320968;
  puVar6 = PTR_x_00320964;
  DAT_00393c38 = param_3;
  *(undefined1 *)(param_3 + *(int *)PTR_disableGravity_00320bd4) = 1;
  iVar16 = *(int *)PTR_pos_00320bdc;
  uVar8 = *(undefined4 *)(param_1 + *(int *)puVar7);
  iVar15 = *(int *)PTR_prevPos_00320b44;
  uVar14 = *(undefined4 *)(param_1 + *(int *)puVar6);
  *(undefined4 *)(param_3 + iVar15) = uVar14;
  *(undefined4 *)(iVar15 + param_3 + 4) = uVar8;
  *(undefined4 *)(param_3 + iVar16) = uVar14;
  *(undefined4 *)(param_3 + iVar16 + 4) = uVar8;
  local_a4 = 0;
  uStack_9c = 0;
  local_b4 = 0;
  local_ac = 0;
  self = getAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_getAllLanterns_00382b6c);
  puVar6 = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_bc = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_b4,auStack_94
                           ,0x10);
  op_06 = PTR_s_innerCandy_003841d0;
  op_05 = PTR_s_activeForm_003841c8;
  op_04 = PTR_s_idleForm_003841c0;
  op_03 = PTR_s_fire_003841b8;
  op_02 = PTR_s_setLanternState__003841b0;
  op_01 = PTR_s_delayedDispatcher_00384174;
  op_00 = PTR_s_callObject_Selector_Param_afterD_00382a78;
  op = PTR_s_cancelAllDispatches_003829a4;
  puVar7 = PTR_s_playTimeline__00382318;
  dVar5 = DAT_000ce6a0;
  dVar4 = DAT_000ce698;
  dVar3 = DAT_000ce690;
  uVar2 = DAT_000ce688;
  uVar1 = DAT_000ce680;
  if (local_bc != 0) {
    iVar15 = *(int *)local_ac;
    iVar16 = *(int *)PTR_color_003209b4;
    iVar9 = *(int *)PTR_scaleY_0032095c;
    iVar10 = *(int *)PTR_scaleX_00320958;
    do {
      uVar17 = 0;
      do {
        if (*(int *)local_ac != iVar15) {
          _objc_enumerationMutation(self);
        }
        self_00 = *(ID *)(local_b4._4_4_ + uVar17 * 4);
        _objc_msgSend(self_00,op_02,1);
        IVar11 = _objc_msgSend(self_00,op_04);
        _objc_msgSend(IVar11,puVar7,0);
        IVar11 = _objc_msgSend(self_00,op_05);
        _objc_msgSend(IVar11,puVar7,0);
        IVar11 = _objc_msgSend(self_00,op_06);
        _objc_msgSend(IVar11,puVar7,0);
        IVar11 = _objc_msgSend(self_00,op_03);
        *(undefined4 *)(IVar11 + iVar10) = 0x3fb33333;
        IVar11 = _objc_msgSend(self_00,op_03);
        *(undefined4 *)(IVar11 + iVar9) = 0x3f800000;
        IVar11 = _objc_msgSend(self_00,op_03);
        *(undefined8 *)(IVar11 + iVar16) = uVar1;
        ((undefined8 *)(IVar11 + iVar16))[1] = uVar2;
        IVar11 = _objc_msgSend(self_00,op_01);
        _objc_msgSend(IVar11,op);
        IVar11 = _objc_msgSend(self_00,op_01);
        IVar12 = _objc_msgSend(self_00,op_03);
        uVar13 = _arc4random();
        dVar19 = (double)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
        _objc_msgSend(IVar11,op_00,IVar12,puVar7,2,(float)(dVar19 * dVar3 * dVar4));
        IVar11 = _objc_msgSend(self_00,op_01);
        IVar12 = _objc_msgSend(self_00,op_06);
        uVar13 = _arc4random();
        dVar19 = (double)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
        fVar18 = (float)(dVar19 * dVar3 * dVar5 + dVar5);
        _objc_msgSend(IVar11,op_00,IVar12,puVar7,2,fVar18);
        uVar17 = uVar17 + 1;
      } while (uVar17 < local_bc);
      local_bc = _objc_msgSend(self,puVar6,&local_b4,auStack_94,0x10,fVar18);
    } while (local_bc != 0);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != local_54) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Lantern initiateReleasingCandy] @ 0xce6a9 =====

/* Function Stack Size: 0x8 bytes */

void Lantern::initiateReleasingCandy(ID param_1,SEL param_2)

{
  undefined *puVar1;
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
  undefined *puVar2;
  ID IVar3;
  int iVar4;
  int iVar5;
  ID IVar6;
  uint uVar7;
  ID self;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined4 uVar10;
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
  
  local_34 = *(int *)PTR____stack_chk_guard_003208fc;
  CTRSoundMgr::playSound_((ID)PTR_CTRSoundMgr_00387f70,PTR_s_playSound__00382698,0x5c);
  iStack_90 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_8c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_88 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_84 = 0;
  local_94 = 0;
  iStack_80 = iStack_90;
  piStack_7c = local_8c;
  uStack_78 = uStack_88;
  IVar3 = getAllLanterns((ID)PTR_Lantern_0038804c,PTR_s_getAllLanterns_00382b6c);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_98 = _objc_msgSend(IVar3,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_94,
                           auStack_74,0x10);
  puVar2 = PTR_s_becomeCandyAware_003841d8;
  op_09 = PTR_s_innerCandy_003841d0;
  op_08 = PTR_s_activeForm_003841c8;
  op_07 = PTR_s_idleForm_003841c0;
  op_06 = PTR_s_fire_003841b8;
  op_05 = PTR_s_delayedDispatcher_00384174;
  op_04 = PTR_s_stopCurrentTimeline_00382ae0;
  op_03 = PTR_s_callObject_Selector_Param_afterD_00382a78;
  op_02 = PTR_s_cancelAllDispatches_003829a4;
  op_01 = PTR_s_playTimeline__00382318;
  op_00 = PTR_s_getTimeline__00382284;
  puVar1 = PTR_state_00320cbc;
  if (local_98 != 0) {
    iVar4 = *local_8c;
    iVar5 = *(int *)PTR_color_003209b4;
    uVar8 = *(undefined8 *)PTR_DAT_00320990;
    uVar9 = *(undefined8 *)(PTR_DAT_00320990 + 8);
    do {
      uVar7 = 0;
      do {
        if (*local_8c != iVar4) {
          _objc_enumerationMutation(IVar3);
        }
        self = *(ID *)(iStack_90 + uVar7 * 4);
        IVar6 = _objc_msgSend(self,op_07);
        _objc_msgSend(IVar6,op_01,1);
        IVar6 = _objc_msgSend(self,op_08);
        _objc_msgSend(IVar6,op_01,1);
        IVar6 = _objc_msgSend(self,op_09);
        _objc_msgSend(IVar6,op_01,1);
        IVar6 = _objc_msgSend(self,op_06);
        IVar6 = _objc_msgSend(IVar6,op_00,2);
        if (*(int *)(IVar6 + *(int *)puVar1) == 1) {
          IVar6 = _objc_msgSend(self,op_06);
          _objc_msgSend(IVar6,op_04);
        }
        IVar6 = _objc_msgSend(self,op_06);
        *(undefined8 *)(IVar6 + iVar5) = uVar8;
        ((undefined8 *)(IVar6 + iVar5))[1] = uVar9;
        IVar6 = _objc_msgSend(self,op_05);
        _objc_msgSend(IVar6,op_02);
        IVar6 = _objc_msgSend(self,op_05);
        uVar10 = 0x3f000000;
        _objc_msgSend(IVar6,op_03,self,puVar2,0,0x3f000000);
        uVar7 = uVar7 + 1;
      } while (uVar7 < local_98);
      local_98 = _objc_msgSend(IVar3,op,&local_94,auStack_74,0x10,uVar10);
    } while (local_98 != 0);
  }
  IVar3 = delayedDispatcher(param_1,PTR_s_delayedDispatcher_00384174);
  _objc_msgSend(IVar3,PTR_s_callObject_Selector_Param_afterD_00382a78,param_1,
                PTR_s_releaseCandy_00382ba4,0,0x3c23d70a);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_34) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Lantern releaseCandy] @ 0xce941 =====

/* Function Stack Size: 0x8 bytes */

void Lantern::releaseCandy(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_20;
  undefined4 local_1c;
  
  puVar3 = PTR_pos_00320bdc;
  puVar2 = PTR_y_00320968;
  puVar1 = PTR_x_00320964;
  uVar5 = 0;
  *(undefined1 *)(DAT_00393c38 + *(int *)PTR_disableGravity_00320bd4) = 0;
  iVar4 = DAT_00393c38;
  iVar6 = *(int *)puVar3;
  uVar7 = *(undefined4 *)(param_1 + *(int *)puVar2);
  *(undefined4 *)(DAT_00393c38 + iVar6) = *(undefined4 *)(param_1 + *(int *)puVar1);
  puVar1 = PTR_prevPos_00320b44;
  *(undefined4 *)(iVar6 + iVar4 + 4) = uVar7;
  iVar6 = *(int *)puVar1;
  if (param_1 == 0) {
    local_1c = 0;
  }
  else {
    prevPos((ID)&local_20,(SEL)param_1);
    uVar5 = local_20;
  }
  *(undefined4 *)(iVar4 + iVar6) = uVar5;
  *(undefined4 *)(iVar4 + iVar6 + 4) = local_1c;
  DAT_00393c38 = 0;
  return;
}



// ===== -[Lantern becomeCandyAware] @ 0xce9e9 =====

/* Function Stack Size: 0x8 bytes */

void Lantern::becomeCandyAware(ID param_1,SEL param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setLanternState__003841b0,0);
  return;
}



// ===== -[Lantern lanternState] @ 0xce9fd =====

/* Function Stack Size: 0x8 bytes */

int Lantern::lanternState(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _lanternState);
}



// ===== -[Lantern setLanternState:] @ 0xcea0d =====

/* Function Stack Size: 0xc bytes */

void Lantern::setLanternState_(ID param_1,SEL param_2,int param_3)

{
  *(int *)(param_1 + _lanternState) = param_3;
  return;
}



// ===== -[Lantern idleForm] @ 0xcea1d =====

/* Function Stack Size: 0x8 bytes */

ID Lantern::idleForm(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _idleForm);
}



// ===== -[Lantern setIdleForm:] @ 0xcea2d =====

/* Function Stack Size: 0xc bytes */

void Lantern::setIdleForm_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_idleForm);
  return;
}



// ===== -[Lantern activeForm] @ 0xcea3d =====

/* Function Stack Size: 0x8 bytes */

ID Lantern::activeForm(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _activeForm);
}



// ===== -[Lantern setActiveForm:] @ 0xcea4d =====

/* Function Stack Size: 0xc bytes */

void Lantern::setActiveForm_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_activeForm);
  return;
}



// ===== -[Lantern innerCandy] @ 0xcea5d =====

/* Function Stack Size: 0x8 bytes */

ID Lantern::innerCandy(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _innerCandy);
}



// ===== -[Lantern setInnerCandy:] @ 0xcea6d =====

/* Function Stack Size: 0xc bytes */

void Lantern::setInnerCandy_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_innerCandy);
  return;
}



// ===== -[Lantern fire] @ 0xcea7d =====

/* Function Stack Size: 0x8 bytes */

ID Lantern::fire(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _fire);
}



// ===== -[Lantern setFire:] @ 0xcea8d =====

/* Function Stack Size: 0xc bytes */

void Lantern::setFire_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_fire);
  return;
}



// ===== -[Lantern delayedDispatcher] @ 0xcea9d =====

/* Function Stack Size: 0x8 bytes */

ID Lantern::delayedDispatcher(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _delayedDispatcher);
}



// ===== -[Lantern setDelayedDispatcher:] @ 0xceaad =====

/* Function Stack Size: 0xc bytes */

void Lantern::setDelayedDispatcher_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,_delayedDispatcher);
  return;
}



// ===== -[Lantern prevPos] @ 0xceabd =====

/* Function Stack Size: 0x8 bytes */

Vector Lantern::prevPos(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  Vector in_d0;
  
  uVar1 = *(undefined4 *)(param_2 + _prevPos + 4);
  *(undefined4 *)param_1 = *(undefined4 *)(param_2 + _prevPos);
  *(undefined4 *)(param_1 + 4) = uVar1;
  return in_d0;
}



// ===== -[Lantern setPrevPos:] @ 0xcead9 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Lantern::setPrevPos_(Lantern *this,ID param_1,SEL param_2,Vector param_3)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = _prevPos;
  *(SEL *)(this + _prevPos) = param_2;
  *(undefined4 *)(this + iVar1 + 4) = in_r3;
  return;
}



