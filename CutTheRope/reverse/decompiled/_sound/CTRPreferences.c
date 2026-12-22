// Cut the Rope 2.6 (iOS) -[ CTRPreferences ] decompiled by Ghidra

// ===== -[CTRPreferences giftHash] @ 0xa6f15 =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::giftHash(ID param_1,SEL param_2)

{
  undefined *puVar1;
  cfstringStruct *pcVar2;
  cfstringStruct *pcVar3;
  cfstringStruct *pcVar4;
  cfstringStruct *pcVar5;
  ID IVar6;
  ID IVar7;
  
  puVar1 = PTR_s_getStringForKey__0038254c;
  pcVar2 = (cfstringStruct *)
           _objc_msgSend(param_1,PTR_s_getStringForKey__0038254c,
                         &cf_PREFS_FREE_SUPERPOWERS_LAST_CONSUMED_TIME);
  pcVar3 = (cfstringStruct *)_objc_msgSend(param_1,puVar1,&cf_PREFS_FREE_SUPERPOWERS_PENDING_TIME);
  pcVar4 = (cfstringStruct *)_objc_msgSend(param_1,puVar1,&cf_PREFS_FREE_SUPERPOWERS_PENDING_HEADER)
  ;
  pcVar5 = (cfstringStruct *)_objc_msgSend(param_1,puVar1,&cf_PREFS_FREE_SUPERPOWERS_PENDING_BODY);
  IVar6 = _objc_msgSend(param_1,PTR_s_getIntForKey__00382554,
                        &cf_PREFS_FREE_SUPERPOWERS_PENDING_AMOUNT);
  puVar1 = PTR__OBJC_CLASS___NSString_00387f00;
  IVar7 = OpenUDID::value((ID)PTR_OpenUDID_00387f48,PTR_s_value_003824a4);
  if (pcVar5 == (cfstringStruct *)0x0) {
    pcVar5 = &cf___;
  }
  if (pcVar4 == (cfstringStruct *)0x0) {
    pcVar4 = &cf___;
  }
  if (pcVar3 == (cfstringStruct *)0x0) {
    pcVar3 = &cf___;
  }
  if (pcVar2 == (cfstringStruct *)0x0) {
    pcVar2 = &cf___;
  }
  NSString::stringWithFormat_
            ((ID)puVar1,PTR_s_stringWithFormat__003822e8,
             &cf_salt___openudid___atime___ptime___pheader___pbody___pamount_d,&cf_omnomn0m,IVar7,
             pcVar2,pcVar3,pcVar4,pcVar5,IVar6);
  IVar6 = FUN_000b88ec();
  return IVar6;
}



// ===== -[CTRPreferences isGiftHashCorrect] @ 0xa702d =====

/* Function Stack Size: 0x8 bytes */

char CTRPreferences::isGiftHashCorrect(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  char cVar3;
  
  IVar1 = giftHash(param_1,PTR_s_giftHash_00383a78);
  IVar2 = _objc_msgSend(param_1,PTR_s_getStringForKey__0038254c,&cf_PREFS_FREE_SUPERPOWERS_HASH);
  cVar3 = '\0';
  if ((IVar2 != 0) && (IVar1 = _objc_msgSend(IVar1,PTR_s_compare__00382488), IVar1 == 0)) {
    cVar3 = '\x01';
  }
  return cVar3;
}



// ===== -[CTRPreferences storeFreeSuperpowersGiftHash:] @ 0xa7085 =====

/* Function Stack Size: 0xc bytes */

void CTRPreferences::storeFreeSuperpowersGiftHash_(ID param_1,SEL param_2,ID param_3)

{
  _objc_msgSend(param_1,PTR_s_setString_forKey__00382558,param_3,&cf_PREFS_FREE_SUPERPOWERS_HASH);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_savePreferences_0038267c);
  return;
}



// ===== -[CTRPreferences resetGiftState] @ 0xa70bd =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::resetGiftState(ID param_1,SEL param_2)

{
  undefined *op;
  ID self;
  ID IVar1;
  
  self = Application::sharedPreferences
                   ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
  _objc_msgSend(self,PTR_s_setInt_forKey__00382610,0,&cf_PREFS_FREE_SUPERPOWERS_PENDING_AMOUNT);
  op = PTR_s_setString_forKey__00382558;
  _objc_msgSend(self,PTR_s_setString_forKey__00382558,0,&cf_PREFS_FREE_SUPERPOWERS_PENDING_TIME);
  _objc_msgSend(self,op,0,&cf_PREFS_FREE_SUPERPOWERS_PENDING_HEADER);
  _objc_msgSend(self,op,0,&cf_PREFS_FREE_SUPERPOWERS_PENDING_BODY);
  _objc_msgSend(self,op,0,&cf_PREFS_FREE_SUPERPOWERS_LAST_CONSUMED_TIME);
  IVar1 = _objc_msgSend(self,PTR_s_giftHash_00383a78);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (self,PTR_s_storeFreeSuperpowersGiftHash__00383a7c,IVar1);
  return;
}



// ===== -[CTRPreferences superpowerProductList] @ 0xa7681 =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::superpowerProductList(ID param_1,SEL param_2)

{
  undefined *puVar1;
  ID IVar2;
  
  IVar2 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_create_00382148);
  puVar1 = PTR_s_addObject__00382160;
  DynamicArray::addObject_(IVar2,PTR_s_addObject__00382160,*(ID *)PTR_DAT_00320db0);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320db4);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320db8);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fe8);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320cf8);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fc8);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fcc);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fd0);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fd4);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320cf0);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fd8);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fdc);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fe0);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320fe4);
  DynamicArray::addObject_(IVar2,puVar1,*(ID *)PTR_DAT_00320cf4);
  return IVar2;
}



// ===== -[CTRPreferences superpowerValueForProductID:] @ 0xa79e9 =====

/* Function Stack Size: 0xc bytes */

int CTRPreferences::superpowerValueForProductID_(ID param_1,SEL param_2,ID param_3)

{
  undefined *puVar1;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  ID IVar2;
  ID IVar3;
  ID IVar4;
  int iVar5;
  uint uVar6;
  ID self;
  int iVar7;
  cfstringStruct *local_88;
  ID local_84;
  int iStack_80;
  int *local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  int iStack_70;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [64];
  int local_24;
  
  puVar1 = PTR_s_superpowerProducts_00383a88;
  iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
  local_24 = iVar5;
  IVar2 = _objc_msgSend(param_1,PTR_s_superpowerProducts_00383a88);
  if (IVar2 != 0) {
    iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_74 = 0;
    local_84 = 0;
    iStack_70 = iStack_80;
    piStack_6c = local_7c;
    uStack_68 = uStack_78;
    IVar2 = _objc_msgSend(param_1,puVar1);
    puVar1 = PTR_s_countByEnumeratingWithState_obje_0038216c;
    IVar3 = _objc_msgSend(IVar2,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64
                          ,0x10);
    op_00 = PTR_s_productIdentifier_00382374;
    op = PTR_s_isEqualToString__00382170;
    if (IVar3 != 0) {
      iVar7 = *local_7c;
      do {
        uVar6 = 0;
        do {
          if (*local_7c != iVar7) {
            _objc_enumerationMutation(IVar2);
          }
          self = *(ID *)(iStack_80 + uVar6 * 4);
          IVar4 = _objc_msgSend(self,op_00);
          IVar4 = _objc_msgSend(IVar4,op,param_3);
          op_01 = PTR_s_localizedTitle_00383a8c;
          if ((IVar4 & 0xff) != 0) {
            if (self == 0) {
              IVar4 = 0;
            }
            else {
              IVar2 = _objc_msgSend(self,PTR_s_localizedTitle_00383a8c);
              puVar1 = PTR__OBJC_CLASS___NSScanner_00388274;
              if (IVar2 == 0) {
                IVar4 = defaultValueForProductID_
                                  (param_1,PTR_s_defaultValueForProductID__00383aa0,param_3);
              }
              else {
                local_88 = &cf___;
                IVar2 = _objc_msgSend(self,op_01);
                IVar2 = NSScanner::scannerWithString_
                                  ((ID)puVar1,PTR_s_scannerWithString__00383a90,IVar2);
                IVar3 = NSCharacterSet::characterSetWithCharactersInString_
                                  ((ID)PTR__OBJC_CLASS___NSCharacterSet_00388278,
                                   PTR_s_characterSetWithCharactersInStri_00383a94,&cf_0123456789);
                NSScanner::scanUpToCharactersFromSet_intoString_
                          (IVar2,PTR_s_scanUpToCharactersFromSet_intoSt_00383a98,IVar3,0);
                IVar2 = NSScanner::scanCharactersFromSet_intoString_
                                  (IVar2,PTR_s_scanCharactersFromSet_intoString_00383a9c,IVar3,
                                   &local_88);
                if ((IVar2 & 0xff) == 0) {
                  IVar4 = 999;
                }
                else {
                  IVar4 = _objc_msgSend((ID)local_88,PTR_s_intValue_00382180);
                }
              }
            }
            iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
            goto LAB_000a7bcc;
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 < IVar3);
        IVar3 = _objc_msgSend(IVar2,puVar1,&local_84,auStack_64,0x10);
        IVar4 = 0;
        iVar5 = *(int *)PTR____stack_chk_guard_003208fc;
      } while (IVar3 != 0);
      goto LAB_000a7bcc;
    }
  }
  IVar4 = 0;
LAB_000a7bcc:
  if (iVar5 != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return IVar4;
}



// ===== -[CTRPreferences defaultValueForProductID:] @ 0xa7be1 =====

/* Function Stack Size: 0xc bytes */

int CTRPreferences::defaultValueForProductID_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  ID IVar1;
  
  op = PTR_s_isEqualToString__00382170;
  IVar1 = _objc_msgSend(param_3,PTR_s_isEqualToString__00382170,*(undefined4 *)PTR_DAT_00320db0);
  if ((IVar1 & 0xff) != 0) {
    return 0x14;
  }
  IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320db4);
  if ((IVar1 & 0xff) != 0) {
    return 0x32;
  }
  IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320db8);
  if (((IVar1 & 0xff) != 0) ||
     (IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fe8), (IVar1 & 0xff) != 0)) {
    return 0x96;
  }
  IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320cf8);
  if ((IVar1 & 0xff) == 0) {
    IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fc8);
    if ((IVar1 & 0xff) != 0) {
      return 4;
    }
    IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fcc);
    if ((IVar1 & 0xff) != 0) {
      return 10;
    }
    IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fd0);
    if ((IVar1 & 0xff) != 0) {
      return 0x32;
    }
    IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fd4);
    if ((IVar1 & 0xff) != 0) {
      return 0x32;
    }
    IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320cf0);
    if ((IVar1 & 0xff) == 0) {
      IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fd8);
      if ((IVar1 & 0xff) != 0) {
        return 0x1e;
      }
      IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fdc);
      if ((IVar1 & 0xff) != 0) {
        return 0x50;
      }
      IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fe0);
      if (((IVar1 & 0xff) != 0) ||
         (IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320fe4), (IVar1 & 0xff) != 0)) {
        return 200;
      }
      IVar1 = _objc_msgSend(param_3,op,*(undefined4 *)PTR_DAT_00320cf4);
      if ((IVar1 & 0xff) == 0) {
        FUN_0006462c(&cf_Unexpectedproductid,
                     "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/Superpowers/CTRPreferences+Superpowers.m"
                     ,0x132,"-[CTRPreferences(Superpowers) defaultValueForProductID:]");
        return 0;
      }
    }
  }
  return 999;
}



// ===== -[CTRPreferences loadSuperpowerProducts] @ 0xa7de9 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::loadSuperpowerProducts(ID param_1,SEL param_2)

{
  ID IVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *(int *)PTR_iap_0032096c;
  IVar1 = _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_checkInAppPurchaseEnabled_00382264);
  if (IVar1 == 1) {
    _objc_msgSend(*(ID *)(param_1 + iVar2),PTR_s_setDelegate__00382240,param_1);
    uVar3 = *(undefined4 *)(param_1 + iVar2);
    IVar1 = superpowerProductList(param_1,PTR_s_superpowerProductList_00383aa4);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (uVar3,PTR_s_requestDataForProducts__0038226c,IVar1);
    return;
  }
  return;
}



// ===== -[CTRPreferences zero114SuperpowersCount] @ 0xa7fcd =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::zero114SuperpowersCount(ID param_1,SEL param_2)

{
  _objc_msgSend(param_1,PTR_s_setInt_forKey__00382610,0,DAT_00391a5c);
  _objc_msgSend(param_1,PTR_s_setBoolean_forKey__00382878,0,&cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING)
  ;
  set114SuperpowerHash(param_1,PTR_s_set114SuperpowerHash_00382888);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_savePreferences_0038267c);
  return;
}



// ===== -[CTRPreferences superpower114String] @ 0xa8039 =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::superpower114String(ID param_1,SEL param_2)

{
  ID IVar1;
  ID IVar2;
  ID self;
  
  IVar1 = _objc_msgSend(param_1,PTR_s_getIntForKey__00382554,DAT_00391a5c);
  IVar2 = _objc_msgSend(param_1,PTR_s_getBooleanForKey__00382550,
                        &cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING);
  self = OpenUDID::value((ID)PTR_OpenUDID_00387f48,PTR_s_value_003824a4);
  IVar1 = _objc_msgSend(self,PTR_s_stringByAppendingFormat__00382e28,&cf__c_s_d_d,0x51,"nomomo23",
                        IVar1,IVar2);
  return IVar1;
}



// ===== -[CTRPreferences is114SuperpowerHashValid] @ 0xa80cd =====

/* Function Stack Size: 0x8 bytes */

char CTRPreferences::is114SuperpowerHashValid(ID param_1,SEL param_2)

{
  char cVar1;
  undefined4 uVar2;
  ID IVar3;
  
  superpower114String(param_1,PTR_s_superpower114String_00383aa8);
  uVar2 = FUN_000b88ec();
  IVar3 = _objc_msgSend(param_1,PTR_s_getStringForKey__0038254c,DAT_00391a60);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  cVar1 = (*(code *)((int)&DAT_00287634 + DAT_00287634))
                    (uVar2,PTR_s_isEqualToString__00382170,IVar3);
  return cVar1;
}



// ===== -[CTRPreferences set114SuperpowerHash] @ 0xa8121 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::set114SuperpowerHash(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  
  superpower114String(param_1,PTR_s_superpower114String_00383aa8);
  uVar1 = FUN_000b88ec();
  _objc_msgSend(param_1,PTR_s_setString_forKey__00382558,uVar1,DAT_00391a60);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_savePreferences_0038267c);
  return;
}



// ===== -[CTRPreferences is114GiftPending] @ 0xa8175 =====

/* Function Stack Size: 0x8 bytes */

char CTRPreferences::is114GiftPending(ID param_1,SEL param_2)

{
  char cVar1;
  ID IVar2;
  
  cVar1 = is114SuperpowerHashValid(param_1,PTR_s_is114SuperpowerHashValid_00383230);
  if (cVar1 == '\0') {
    zero114SuperpowersCount(param_1,PTR_s_zero114SuperpowersCount_00383234);
  }
  IVar2 = _objc_msgSend(param_1,PTR_s_getBooleanForKey__00382550,
                        &cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING);
  return (char)IVar2;
}



// ===== -[CTRPreferences trigger114Gift] @ 0xa81c5 =====

/* Function Stack Size: 0x8 bytes */

char CTRPreferences::trigger114Gift(ID param_1,SEL param_2)

{
  char cVar1;
  
  cVar1 = is114GiftPending(param_1,PTR_s_is114GiftPending_00383aac);
  if (cVar1 == '\0') {
    return '\0';
  }
  _objc_msgSend(param_1,PTR_s_setInt_forKey__00382610,3,DAT_00391a5c);
  _objc_msgSend(param_1,PTR_s_setBoolean_forKey__00382878,0,&cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING)
  ;
  set114SuperpowerHash(param_1,PTR_s_set114SuperpowerHash_00382888);
  return '\x01';
}



// ===== -[CTRPreferences checkForUnlockIAP] @ 0x1cad1 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::checkForUnlockIAP(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  undefined *op_00;
  ID IVar2;
  ID IVar3;
  int iVar4;
  
  puVar1 = PTR_s_getBooleanForKey__00382550;
  IVar2 = _objc_msgSend(param_1,PTR_s_getBooleanForKey__00382550,DAT_003914a0);
  if (((IVar2 != 0) || (IVar2 = _objc_msgSend(param_1,puVar1,DAT_003914a4), IVar2 != 0)) ||
     (IVar2 = _objc_msgSend(param_1,puVar1,DAT_003914a8), IVar2 == 1)) {
    op_00 = PTR_s_setInt_forKey__00382610;
    op = PTR_s_getIntForKey__00382554;
    puVar1 = PTR_s_stringWithFormat__003822e8;
    iVar4 = 0;
    do {
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar1,&cf____d__d,DAT_00391374,
                         iVar4,0);
      IVar3 = _objc_msgSend(param_1,op,IVar2);
      if (IVar3 == 0) {
        _objc_msgSend(param_1,op_00,2,IVar2);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 != 0x11);
  }
  return;
}



// ===== -[CTRPreferences notSuperpowerProductList] @ 0x1cbb5 =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::notSuperpowerProductList(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *op;
  ID IVar2;
  ID IVar3;
  ID *pIVar4;
  
  IVar2 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_create_00382148);
  puVar1 = PTR_s_addObject__00382160;
  DynamicArray::addObject_(IVar2,PTR_s_addObject__00382160,DAT_003914ac);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914b0);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914b4);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914b8);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914bc);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914c0);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914c4);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914c8);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914cc);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914d0);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914d4);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914d8);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914dc);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914e0);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914e4);
  DynamicArray::addObject_(IVar2,puVar1,DAT_003914e8);
  op = PTR_s_getIntForKey__00382554;
  IVar3 = _objc_msgSend(param_1,PTR_s_getIntForKey__00382554,DAT_0039135c);
  if (IVar3 == 2) {
    pIVar4 = &DAT_003914a8;
  }
  else {
    IVar3 = _objc_msgSend(param_1,op,DAT_0039135c);
    if (IVar3 == 1) {
      pIVar4 = &DAT_003914a4;
    }
    else {
      pIVar4 = &DAT_003914a0;
    }
  }
  DynamicArray::addObject_(IVar2,puVar1,*pIVar4);
  return IVar2;
}



// ===== -[CTRPreferences loadNotSuperpowerProducts] @ 0x1cd95 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::loadNotSuperpowerProducts(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  undefined4 uVar3;
  
  iVar1 = iap;
  IVar2 = _objc_msgSend(*(ID *)(param_1 + iap),PTR_s_checkInAppPurchaseEnabled_00382264);
  if (IVar2 == 1) {
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_setDelegate__00382240,param_1);
    uVar3 = *(undefined4 *)(param_1 + iVar1);
    IVar2 = notSuperpowerProductList(param_1,PTR_s_notSuperpowerProductList_00382268);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int)&DAT_00287634 + DAT_00287634))
              (uVar3,PTR_s_requestDataForProducts__0038226c,IVar2);
    return;
  }
  return;
}



// ===== -[CTRPreferences didReceiveProductResponse:] @ 0x1ce01 =====

/* Function Stack Size: 0xc bytes */

void CTRPreferences::didReceiveProductResponse_(ID param_1,SEL param_2,ID param_3)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  ID IVar1;
  ID IVar2;
  ID IVar3;
  undefined **ppuVar4;
  uint uVar5;
  int iVar6;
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
  
  op_01 = PTR_s_products_00382304;
  iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
  local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
  uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  local_74 = 0;
  local_84 = 0;
  iStack_70 = iStack_80;
  piStack_6c = local_7c;
  uStack_68 = uStack_78;
  IVar1 = _objc_msgSend(param_3,PTR_s_products_00382304);
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  IVar2 = _objc_msgSend(IVar1,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                        0x10);
  op_02 = PTR_s_productIdentifier_00382374;
  op_00 = PTR_s_isEqualToString__00382170;
  if (IVar2 != 0) {
    iVar6 = *local_7c;
    do {
      uVar5 = 0;
      do {
        if (*local_7c != iVar6) {
          _objc_enumerationMutation(IVar1);
        }
        IVar3 = _objc_msgSend(*(ID *)(iStack_80 + uVar5 * 4),op_02);
        IVar3 = _objc_msgSend(IVar3,op_00,DAT_00391424);
        if ((IVar3 & 0xff) != 0) {
          IVar1 = _objc_msgSend(param_3,op_01);
          ppuVar4 = &PTR_s_setSuperpowerProducts__00382874;
          goto LAB_0001cf04;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < IVar2);
      IVar2 = _objc_msgSend(IVar1,op,&local_84,auStack_64,0x10);
    } while (IVar2 != 0);
  }
  IVar1 = _objc_msgSend(param_3,op_01);
  ppuVar4 = &PTR_s_setNotSuperpowerProducts__00382308;
LAB_0001cf04:
  setSuperpowerProducts_(param_1,*ppuVar4,IVar1);
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[CTRPreferences init] @ 0x1cfa5 =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::init(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  ID self;
  ID IVar6;
  ID IVar7;
  ID IVar8;
  ID IVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  ID local_28;
  undefined *local_24;
  
  puVar1 = PTR_s_init_00382150;
  local_24 = PTR_CTRPreferences_00388900;
  local_28 = param_1;
  self = Preferences::init((ID)&local_28,PTR_s_init_00382150);
  puVar4 = PTR_s_getBooleanForKey__00382550;
  if (self == 0) {
    return 0;
  }
  IVar6 = _objc_msgSend(self,PTR_s_getBooleanForKey__00382550,DAT_00391360);
  puVar2 = PTR_s_setBoolean_forKey__00382878;
  puVar5 = PTR_s_getIntForKey__00382554;
  if (IVar6 == 0) {
    _objc_msgSend(self,PTR_s_setBoolean_forKey__00382878,1,DAT_003913f8);
    _objc_msgSend(self,PTR_s_setInt_forKey__00382610,2,DAT_0039135c);
    puVar5 = PTR_s_getAppVersion_0038287c;
    IVar6 = CTRRootController::getAppVersion
                      ((ID)PTR_CTRRootController_00387f6c,PTR_s_getAppVersion_0038287c);
    puVar4 = PTR_s_setString_forKey__00382558;
    _objc_msgSend(self,PTR_s_setString_forKey__00382558,IVar6,DAT_003913e4);
    IVar6 = CTRRootController::getAppVersion((ID)PTR_CTRRootController_00387f6c,puVar5);
    _objc_msgSend(self,puVar4,IVar6,DAT_003913e8);
    _objc_msgSend(self,puVar2,1,DAT_00391360);
    _objc_msgSend(self,PTR_s_resetToDefaults_00382880);
    _objc_msgSend(self,PTR_s_resetMusicSound_00382884);
    *(undefined1 *)(self + firstLaunch) = 1;
    *(undefined1 *)(self + firstLaunchAfterUpdate) = 0;
    *(undefined1 *)(self + playLevelScroll) = 0;
    *(undefined1 *)(self + showUpdatePopup) = 0;
    goto LAB_0001d540;
  }
  IVar6 = _objc_msgSend(self,PTR_s_getIntForKey__00382554,DAT_003913dc);
  iVar11 = firstLaunchAfterUpdate;
  *(undefined1 *)(self + firstLaunchAfterUpdate) = 0;
  puVar2 = PTR_s_getStringForKey__0038254c;
  IVar7 = _objc_msgSend(self,PTR_s_getStringForKey__0038254c,DAT_003913e8);
  if (IVar7 == 0) {
LAB_0001d098:
    IVar7 = CTRRootController::getAppVersion
                      ((ID)PTR_CTRRootController_00387f6c,PTR_s_getAppVersion_0038287c);
    puVar3 = PTR_s_setString_forKey__00382558;
    _objc_msgSend(self,PTR_s_setString_forKey__00382558,IVar7,DAT_003913e8);
    _objc_msgSend(self,puVar3,&cf___,&cf_KEY_XML_HASH);
    *(undefined1 *)(self + iVar11) = 1;
  }
  else {
    IVar8 = CTRRootController::getAppVersion
                      ((ID)PTR_CTRRootController_00387f6c,PTR_s_getAppVersion_0038287c);
    IVar7 = _objc_msgSend(IVar7,PTR_s_isEqualToString__00382170,IVar8);
    if ((IVar7 & 0xff) == 0) goto LAB_0001d098;
  }
  IVar7 = _objc_msgSend(self,puVar2,DAT_003913e4);
  if (IVar7 != 0) {
    IVar7 = _objc_msgSend(IVar7,PTR_s_stringByReplacingOccurrencesOfSt_003825d4,&cf__,&cf___);
    puVar2 = PTR_s_length_003822e0;
    IVar8 = _objc_msgSend(0x32e768,PTR_s_length_003822e0);
    IVar9 = _objc_msgSend(IVar7,puVar2);
    puVar3 = PTR_s_stringWithFormat__003822e8;
    if (IVar9 < IVar8) {
      do {
        IVar7 = NSString::stringWithFormat_
                          ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar3,&cf____i,IVar7,0);
        IVar8 = _objc_msgSend(0x32e768,puVar2);
        IVar9 = NSString::length(IVar7,puVar2);
      } while (IVar9 < IVar8);
    }
    puVar2 = PTR_s_intValue_00382180;
    IVar8 = NSString::intValue(IVar7,PTR_s_intValue_00382180);
    IVar9 = _objc_msgSend(0x32e768,puVar2);
    if ((int)IVar8 < (int)IVar9) {
      _objc_msgSend(self,PTR_s_setInt_forKey__00382610,0,DAT_0039135c);
    }
    else {
      IVar7 = NSString::intValue(IVar7,puVar2);
      IVar8 = _objc_msgSend(0x32e788,puVar2);
      if ((int)IVar7 < (int)IVar8) {
        uVar10 = 1;
      }
      else {
        uVar10 = 2;
      }
      _objc_msgSend(self,PTR_s_setInt_forKey__00382610,uVar10,DAT_0039135c);
    }
  }
  puVar3 = PTR_s_setInt_forKey__00382610;
  *(bool *)(self + showUpdatePopup) = (int)IVar6 < 8;
  _objc_msgSend(self,puVar3,1,DAT_003913e0);
  puVar2 = PTR_s_stringWithFormat__003822e8;
  if ((int)IVar6 < 1) {
    iVar11 = 0;
    do {
      iVar13 = 0;
      iVar12 = 0;
      do {
        IVar7 = NSString::stringWithFormat_
                          ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar2,&cf____d__d,DAT_0039136c,
                           iVar11,iVar13);
        IVar7 = _objc_msgSend(self,puVar5,IVar7);
        if (5999 < (int)IVar7) goto LAB_0001d41e;
        iVar13 = iVar13 + 1;
        iVar12 = iVar12 + IVar7;
      } while (iVar13 < 0x19);
      if (149999 < iVar12) {
LAB_0001d41e:
        _objc_msgSend(self,PTR_s_resetToDefaults_00382880);
        _objc_msgSend(self,PTR_s_resetMusicSound_00382884);
        break;
      }
      iVar11 = iVar11 + 1;
    } while (iVar11 < 0x11);
    _objc_msgSend(self,PTR_s_setScoreHash_00382684);
  }
  if ((int)IVar6 < 8) {
    _objc_msgSend(self,puVar3,0,*(undefined4 *)PTR_DAT_00320a74);
    _objc_msgSend(self,PTR_s_setBoolean_forKey__00382878,1,&cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING);
    _objc_msgSend(self,PTR_s_set114SuperpowerHash_00382888);
  }
  _objc_msgSend(self,PTR_s_checkForUnlockIAP_0038288c);
  *(undefined1 *)(self + firstLaunch) = 0;
  *(undefined1 *)(self + playLevelScroll) = 0;
  IVar6 = _objc_msgSend(self,PTR_s_isGiftHashCorrect_00382890);
  if ((IVar6 & 0xff) == 0) {
    _objc_msgSend(self,PTR_s_resetGiftState_00382894);
  }
  IVar6 = _objc_msgSend(self,puVar4,DAT_003913f8);
  if (IVar6 == 0) {
    _objc_msgSend(self,PTR_s_swapMaps_00382898);
    _objc_msgSend(self,PTR_s_setBoolean_forKey__00382878,1,DAT_003913f8);
  }
LAB_0001d540:
  puVar4 = PTR_s_setInt_forKey__00382610;
  _objc_msgSend(self,PTR_s_setInt_forKey__00382610,8,DAT_003913dc);
  IVar6 = _objc_msgSend((ID)PTR_InAppPurchase_00387fc8,PTR_s_alloc_0038215c);
  IVar6 = ::InAppPurchase::init(IVar6,puVar1);
  *(ID *)(self + iap) = IVar6;
  _objc_msgSend(self,PTR_s_loadSuperpowerProducts_0038289c);
  _objc_msgSend(self,PTR_s_loadNotSuperpowerProducts_003828a0);
  puVar2 = PTR_s_getObjectForKey__003828a4;
  puVar5 = PTR_s_setBoolean_forKey__00382878;
  puVar1 = PTR_s_stringWithFormat__003822e8;
  iVar11 = 1;
  do {
    IVar6 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,puVar1,&cf_____i,&cf_BANNER_PARAMS,
                       iVar11);
    IVar7 = _objc_msgSend(self,puVar2,IVar6);
    if (((IVar7 == 0) && (iVar11 != 0x80)) && (iVar11 != 0x100 && iVar11 != 0x200)) {
      _objc_msgSend(self,puVar5,1,IVar6);
    }
    iVar11 = iVar11 * 2;
  } while (iVar11 < 0x201);
  IVar6 = _objc_msgSend(self,puVar2,&cf_BANNER_SYSTEM_STATE);
  if (IVar6 == 0) {
    _objc_msgSend(self,puVar4,1,&cf_BANNER_SYSTEM_STATE);
  }
  return self;
}



// ===== -[CTRPreferences dealloc] @ 0x1d679 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  objc_super local_18;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + iap),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + superpowerProducts),op);
  _objc_msgSend(*(ID *)(param_1 + notSuperpowerProducts),op);
  local_18.super_class = (class_t *)PTR_CTRPreferences_00388900;
  local_18.receiver = param_1;
  _objc_msgSendSuper2(&local_18,PTR_s_dealloc_00382188);
  return;
}



// ===== -[CTRPreferences swapMaps] @ 0x1d6f1 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::swapMaps(ID param_1,SEL param_2)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  undefined *op_02;
  undefined *op_03;
  ID IVar6;
  int iVar7;
  ID IVar8;
  ID IVar9;
  ID IVar10;
  ID IVar11;
  ID IVar12;
  int iVar13;
  int local_3c;
  
  puVar3 = PTR_s_alloc_0038215c;
  IVar6 = NSMutableArray::alloc((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,PTR_s_alloc_0038215c);
  puVar2 = PTR_s_init_00382150;
  IVar6 = NSMutableArray::init(IVar6,PTR_s_init_00382150);
  puVar5 = PTR_s_autorelease_003822c0;
  IVar6 = NSMutableArray::autorelease(IVar6,PTR_s_autorelease_003822c0);
  op_02 = PTR_s_getIntForKey__00382554;
  op_01 = PTR_s_setObject_forKey__00382484;
  op_00 = PTR_s_numberWithInt__00382480;
  op = PTR_s_stringWithFormat__003822e8;
  puVar4 = PTR_s_addObject__00382160;
  iVar7 = 0;
  do {
    IVar8 = NSMutableArray::alloc((ID)PTR__OBJC_CLASS___NSMutableArray_00387fcc,puVar3);
    IVar8 = NSMutableArray::init(IVar8,puVar2);
    IVar8 = NSMutableArray::autorelease(IVar8,puVar5);
    iVar13 = 0;
    do {
      IVar9 = NSMutableDictionary::alloc((ID)PTR__OBJC_CLASS___NSMutableDictionary_00387f40,puVar3);
      IVar9 = NSMutableDictionary::init(IVar9,puVar2);
      IVar9 = NSMutableDictionary::autorelease(IVar9,puVar5);
      IVar10 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_0039136c,iVar7,
                          iVar13);
      IVar10 = _objc_msgSend(param_1,op_02,IVar10);
      IVar11 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391370,iVar7,
                          iVar13);
      IVar11 = _objc_msgSend(param_1,op_02,IVar11);
      IVar12 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391374,iVar7,
                          iVar13);
      IVar12 = _objc_msgSend(param_1,op_02,IVar12);
      IVar10 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,op_00,IVar10);
      NSMutableDictionary::setObject_forKey_(IVar9,op_01,IVar10,DAT_0039136c);
      IVar10 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,op_00,IVar11);
      NSMutableDictionary::setObject_forKey_(IVar9,op_01,IVar10,DAT_00391370);
      IVar10 = NSNumber::numberWithInt_((ID)PTR__OBJC_CLASS___NSNumber_00387f58,op_00,IVar12);
      NSMutableDictionary::setObject_forKey_(IVar9,op_01,IVar10,DAT_00391374);
      NSMutableArray::addObject_(IVar8,puVar4,IVar9);
      iVar13 = iVar13 + 1;
    } while (iVar13 != 0x19);
    NSMutableArray::addObject_(IVar6,puVar4,IVar8);
    op_03 = PTR_s_exchangeObjectAtIndex_withObject_003828a8;
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x11);
  NSMutableArray::exchangeObjectAtIndex_withObjectAtIndex_
            (IVar6,PTR_s_exchangeObjectAtIndex_withObject_003828a8,3,6);
  NSMutableArray::exchangeObjectAtIndex_withObjectAtIndex_(IVar6,op_03,4,5);
  NSMutableArray::exchangeObjectAtIndex_withObjectAtIndex_(IVar6,op_03,5,7);
  puVar5 = PTR_s_setInt_forKey__00382610;
  puVar4 = PTR_s_objectAtIndex__00382410;
  puVar3 = PTR_s_intValue_00382180;
  puVar2 = PTR_s_objectForKey__00382178;
  local_3c = 0;
  do {
    IVar8 = NSMutableArray::objectAtIndex_(IVar6,puVar4,local_3c);
    iVar7 = 0;
    do {
      IVar9 = NSMutableArray::objectAtIndex_(IVar8,puVar4,iVar7);
      IVar10 = NSMutableArray::objectForKey_(IVar9,puVar2,DAT_0039136c);
      IVar10 = NSMutableArray::intValue(IVar10,puVar3);
      IVar11 = NSMutableArray::objectForKey_(IVar9,puVar2,DAT_00391370);
      IVar11 = NSMutableArray::intValue(IVar11,puVar3);
      IVar9 = NSMutableArray::objectForKey_(IVar9,puVar2,DAT_00391374);
      IVar9 = NSMutableArray::intValue(IVar9,puVar3);
      IVar12 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_0039136c,
                          local_3c,iVar7);
      _objc_msgSend(param_1,puVar5,IVar10,IVar12);
      IVar10 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391370,
                          local_3c,iVar7);
      _objc_msgSend(param_1,puVar5,IVar11,IVar10);
      IVar10 = NSString::stringWithFormat_
                         ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391374,
                          local_3c,iVar7);
      _objc_msgSend(param_1,puVar5,IVar9,IVar10);
      iVar7 = iVar7 + 1;
    } while (iVar7 != 0x19);
    local_3c = local_3c + 1;
  } while (local_3c != 0x11);
  iVar7 = 0x18;
  bVar1 = false;
  do {
    IVar6 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391374,iVar7,0);
    if (bVar1) {
      _objc_msgSend(param_1,puVar5,1);
    }
    else {
      IVar6 = _objc_msgSend(param_1,op_02,IVar6);
      bVar1 = false;
      if (0 < (int)IVar6) {
        bVar1 = true;
      }
    }
    iVar7 = iVar7 + -1;
  } while (0 < iVar7);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,PTR_s_setScoreHash_00382684);
  return;
}



// ===== -[CTRPreferences isScoreHashValid] @ 0x1db4d =====

/* Function Stack Size: 0x8 bytes */

bool CTRPreferences::isScoreHashValid(ID param_1,SEL param_2)

{
  int iVar1;
  ID IVar2;
  ID IVar3;
  
  iVar1 = getTotalScore(param_1,PTR_s_getTotalScore_003828ac);
  NSString::stringWithFormat_
            ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,&cf__d,iVar1);
  IVar2 = FUN_000b88ec();
  IVar3 = _objc_msgSend(param_1,PTR_s_getStringForKey__0038254c,DAT_003913d8);
  IVar2 = _objc_msgSend(IVar2,PTR_s_isEqualToString__00382170,IVar3);
  return (uint)((IVar2 & 0xff) != 0);
}



// ===== -[CTRPreferences setScoreHash] @ 0x1dbd1 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::setScoreHash(ID param_1,SEL param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = getTotalScore(param_1,PTR_s_getTotalScore_003828ac);
  NSString::stringWithFormat_
            ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,&cf__d,iVar1);
  uVar2 = FUN_000b88ec();
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_setString_forKey__00382558,uVar2,DAT_003913d8);
  return;
}



// ===== -[CTRPreferences getTotalScore] @ 0x1f0d9 =====

/* Function Stack Size: 0x8 bytes */

int CTRPreferences::getTotalScore(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  ID IVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  op_00 = PTR_s_getIntForKey__00382554;
  op = PTR_s_stringWithFormat__003822e8;
  iVar4 = 0;
  iVar2 = 0;
  do {
    iVar3 = 0;
    do {
      IVar1 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_0039136c,iVar4,
                         iVar3);
      IVar1 = _objc_msgSend(param_1,op_00,IVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + IVar1;
    } while (iVar3 != 0x19);
    iVar4 = iVar4 + 1;
  } while (iVar4 != 0x11);
  return iVar2;
}



// ===== -[CTRPreferences resetMusicSound] @ 0x1f1c5 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::resetMusicSound(ID param_1,SEL param_2)

{
  undefined *puVar1;
  
  puVar1 = PTR_s_setBoolean_forKey__00382878;
  _objc_msgSend(param_1,PTR_s_setBoolean_forKey__00382878,1,DAT_00391364);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(param_1,puVar1,1,DAT_00391368);
  return;
}



// ===== -[CTRPreferences resetToDefaults] @ 0x1f209 =====

/* Function Stack Size: 0x8 bytes */

void CTRPreferences::resetToDefaults(ID param_1,SEL param_2)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  int iVar1;
  ID IVar2;
  int iVar3;
  int iVar4;
  
  op_01 = PTR_s_setBoolean_forKey__00382878;
  op_00 = PTR_s_setInt_forKey__00382610;
  op = PTR_s_stringWithFormat__003822e8;
  iVar1 = 0;
  do {
    iVar3 = 0;
    do {
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_0039136c,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_00,0,IVar2);
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391370,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_00,0,IVar2);
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_0039137c,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_00,0,IVar2);
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391380,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_00,0,IVar2);
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391374,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_00,(uint)(((iVar1 == 0 || iVar1 == 5) || iVar1 == 10) && iVar3 == 0),
                    IVar2);
      iVar4 = iVar3;
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d__d,DAT_00391378,iVar1,
                         iVar3);
      _objc_msgSend(param_1,op_01,0,IVar2);
      iVar3 = iVar3 + 1;
    } while (iVar3 != 0x19);
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x11);
  iVar1 = 0;
  do {
    IVar2 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d,DAT_003913a0,iVar1,iVar4)
    ;
    _objc_msgSend(param_1,op_00,0,IVar2);
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x15);
  iVar1 = 0;
  _objc_msgSend(param_1,op_00,0,DAT_00391384);
  _objc_msgSend(param_1,op_00,0,DAT_003913a8);
  _objc_msgSend(param_1,op_00,0,DAT_003913ac);
  _objc_msgSend(param_1,op_00,0,DAT_003913b0);
  _objc_msgSend(param_1,op_00,0,DAT_003913b4);
  _objc_msgSend(param_1,op_00,0,DAT_003913b8);
  _objc_msgSend(param_1,op_00,0,DAT_003913bc);
  _objc_msgSend(param_1,op_00,0,DAT_003913d0);
  _objc_msgSend(param_1,op_01,1,DAT_003913d4);
  _objc_msgSend(param_1,op_01,0,DAT_003913c8);
  _objc_msgSend(param_1,op_00,0,DAT_003913a4);
  _objc_msgSend(param_1,op_00,0,DAT_003913c0);
  do {
    IVar2 = NSString::stringWithFormat_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____d,DAT_003913c4,iVar1);
    _objc_msgSend(param_1,op_00,0,IVar2);
    iVar1 = iVar1 + 1;
  } while (iVar1 != 3);
  _objc_msgSend(param_1,op_01,0,DAT_003914f0);
  checkForUnlockIAP(param_1,PTR_s_checkForUnlockIAP_0038288c);
  _objc_msgSend(param_1,op_00,0,*(undefined4 *)PTR_DAT_00320a74);
  _objc_msgSend(param_1,op_01,1,&cf_PREFS_FREE_SUPERPOWERS_1_14_PENDING);
  set114SuperpowerHash(param_1,PTR_s_set114SuperpowerHash_00382888);
  setScoreHash(param_1,PTR_s_setScoreHash_00382684);
  IVar2 = EpisodeListManager::sharedInstance
                    ((ID)PTR_EpisodeListManager_00387fd4,PTR_s_sharedInstance_0038259c);
  EpisodeListManager::resetWatchedStatusForAllEpisodes
            (IVar2,PTR_s_resetWatchedStatusForAllEpisodes_003828e4);
  _objc_msgSend(param_1,op_01,0,DAT_0039149c);
  IVar2 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____i,DAT_00391354,0);
  _objc_msgSend(param_1,op_01,1,IVar2);
  IVar2 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____i,DAT_00391354,1);
  _objc_msgSend(param_1,op_01,0,IVar2);
  IVar2 = NSString::stringWithFormat_
                    ((ID)PTR__OBJC_CLASS___NSString_00387f00,op,&cf____i,DAT_00391354,2);
  _objc_msgSend(param_1,op_01,0,IVar2);
  IVar2 = Application::sharedPreferences
                    ((ID)PTR_Application_00387ed8,PTR_s_sharedPreferences_00382238);
  if (IVar2 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (PTR_CTRPreferences_00387f18,PTR_s_updateSeasonsUnlockState_003828e8);
  return;
}



// ===== -[CTRPreferences superpowerProducts] @ 0x2157d =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::superpowerProducts(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + superpowerProducts);
}



// ===== -[CTRPreferences setSuperpowerProducts:] @ 0x2158d =====

/* Function Stack Size: 0xc bytes */

void CTRPreferences::setSuperpowerProducts_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,superpowerProducts);
  return;
}



// ===== -[CTRPreferences notSuperpowerProducts] @ 0x2159d =====

/* Function Stack Size: 0x8 bytes */

ID CTRPreferences::notSuperpowerProducts(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + notSuperpowerProducts);
}



// ===== -[CTRPreferences setNotSuperpowerProducts:] @ 0x215ad =====

/* Function Stack Size: 0xc bytes */

void CTRPreferences::setNotSuperpowerProducts_(ID param_1,SEL param_2,ID param_3)

{
                    /* WARNING: Could not recover jumptable at 0x0028769e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876a0 + DAT_002876a0))(param_1,param_2,param_3,notSuperpowerProducts);
  return;
}



