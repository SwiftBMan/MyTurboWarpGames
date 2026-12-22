// Cut the Rope 2.6 (iOS) -[ XMLNode ] decompiled by Ghidra

// ===== -[XMLNode initWithName:Attributes:andParent:] @ 0x86e9 =====

/* Function Stack Size: 0x14 bytes */

ID XMLNode::initWithName_Attributes_andParent_
             (ID param_1,SEL param_2,ID param_3,ID param_4,ID param_5)

{
  ID IVar1;
  ID IVar2;
  ID local_24;
  undefined *local_20;
  
  local_20 = PTR_XMLNode_003888cc;
  local_24 = param_1;
  IVar1 = NSObject::init((ID)&local_24,PTR_s_init_00382150);
  if (IVar1 != 0) {
    if (((*(int *)(IVar1 + parent) != 0) || (*(int *)(IVar1 + name) != 0)) ||
       (*(int *)(IVar1 + attributes) != 0)) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/net/XMLDocument.m"
                   ,0x22,"-[XMLNode initWithName:Attributes:andParent:]");
    }
    *(ID *)(IVar1 + parent) = param_5;
    IVar2 = _objc_msgSend(param_3,PTR_s_copy_00382154);
    *(ID *)(IVar1 + name) = IVar2;
    IVar2 = _objc_msgSend(param_4,PTR_s_retain_00382158);
    *(ID *)(IVar1 + attributes) = IVar2;
  }
  return IVar1;
}



// ===== -[XMLNode addChild:] @ 0x87cd =====

/* Function Stack Size: 0xc bytes */

void XMLNode::addChild_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  int iVar2;
  ID IVar3;
  
  iVar1 = childs;
  iVar2 = *(int *)(param_1 + childs);
  if (iVar2 == 0) {
    IVar3 = _objc_msgSend((ID)PTR_DynamicArray_00387ec8,PTR_s_alloc_0038215c);
    IVar3 = DynamicArray::init(IVar3,PTR_s_init_00382150);
    *(ID *)(param_1 + iVar1) = IVar3;
    iVar2 = *(int *)(param_1 + childs);
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))(iVar2,PTR_s_addObject__00382160,param_3);
  return;
}



// ===== -[XMLNode setData:] @ 0x8839 =====

/* Function Stack Size: 0xc bytes */

void XMLNode::setData_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  ID IVar2;
  
  iVar1 = data;
  if (*(ID *)(param_1 + data) != 0) {
    param_3 = _objc_msgSend(*(ID *)(param_1 + data),PTR_s_stringByAppendingString__00382164);
    _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_release_00382168);
  }
  IVar2 = _objc_msgSend(param_3,PTR_s_retain_00382158);
  *(ID *)(param_1 + iVar1) = IVar2;
  return;
}



// ===== -[XMLNode findChildWithTagName:Recursively:] @ 0x889d =====

/* Function Stack Size: 0x10 bytes */

ID XMLNode::findChildWithTagName_Recursively_(ID param_1,SEL param_2,ID param_3,bool param_4)

{
  undefined *op;
  undefined *op_00;
  undefined *op_01;
  int iVar1;
  int iVar2;
  ID IVar3;
  ID IVar4;
  ID self;
  int iVar5;
  ID self_00;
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
  
  iVar2 = childs;
  op = PTR_s_countByEnumeratingWithState_obje_0038216c;
  local_24 = *(int *)PTR____stack_chk_guard_003208fc;
  self = *(ID *)(param_1 + childs);
  if (self != 0) {
    iStack_80 = *(int *)((undefined1  [16])0x0 + (undefined1  [16])0x4);
    local_7c = *(int **)((undefined1  [16])0x0 + (undefined1  [16])0x8);
    uStack_78 = *(undefined4 *)((undefined1  [16])0x0 + (undefined1  [16])0xc);
    local_74 = 0;
    local_84 = 0;
    iStack_70 = iStack_80;
    piStack_6c = local_7c;
    uStack_68 = uStack_78;
    IVar3 = _objc_msgSend(self,PTR_s_countByEnumeratingWithState_obje_0038216c,&local_84,auStack_64,
                          0x10);
    iVar1 = name;
    op_01 = PTR_s_findChildWithTagName_Recursively_00382174;
    op_00 = PTR_s_isEqualToString__00382170;
    if (IVar3 != 0) {
      iVar5 = *local_7c;
      do {
        uVar6 = 0;
        do {
          if (*local_7c != iVar5) {
            _objc_enumerationMutation(self);
          }
          self_00 = *(ID *)(iStack_80 + uVar6 * 4);
          IVar4 = _objc_msgSend(*(ID *)(self_00 + iVar1),op_00,param_3);
          if (((IVar4 & 0xff) != 0) ||
             (((param_4 == 1 && (*(int *)(self_00 + iVar2) != 0)) &&
              (self_00 = _objc_msgSend(self_00,op_01,param_3,1), self_00 != 0)))) goto LAB_000089a8;
          uVar6 = uVar6 + 1;
        } while (uVar6 < IVar3);
        IVar3 = _objc_msgSend(self,op,&local_84,auStack_64,0x10);
        self_00 = 0;
      } while (IVar3 != 0);
      goto LAB_000089a8;
    }
  }
  self_00 = 0;
LAB_000089a8:
  if (*(int *)PTR____stack_chk_guard_003208fc != local_24) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return self_00;
}



// ===== -[XMLNode hasAttr:] @ 0x89cd =====

/* Function Stack Size: 0xc bytes */

bool XMLNode::hasAttr_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  if (*(ID *)(param_1 + attributes) == 0) {
    return 0;
  }
  IVar1 = _objc_msgSend(*(ID *)(param_1 + attributes),PTR_s_objectForKey__00382178);
  return (uint)(IVar1 != 0);
}



// ===== -[XMLNode intAttr:] @ 0x8a01 =====

/* Function Stack Size: 0xc bytes */

int XMLNode::intAttr_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  int iVar2;
  
  IVar1 = stringAttr_(param_1,PTR_s_stringAttr__0038217c,param_3);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar2 = (*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_intValue_00382180);
  return iVar2;
}



// ===== -[XMLNode floatAttr:] @ 0x8a29 =====

/* Function Stack Size: 0xc bytes */

float XMLNode::floatAttr_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  float fVar2;
  
  IVar1 = stringAttr_(param_1,PTR_s_stringAttr__0038217c,param_3);
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  fVar2 = (float)(*(code *)((int)&DAT_00287634 + DAT_00287634))(IVar1,PTR_s_floatValue_00382184);
  return fVar2;
}



// ===== -[XMLNode stringAttr:] @ 0x8a51 =====

/* Function Stack Size: 0xc bytes */

ID XMLNode::stringAttr_(ID param_1,SEL param_2,ID param_3)

{
  ID IVar1;
  
  IVar1 = *(ID *)(param_1 + attributes);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/net/XMLDocument.m"
                 ,0x75,"-[XMLNode stringAttr:]");
    IVar1 = *(ID *)(param_1 + attributes);
  }
  IVar1 = _objc_msgSend(IVar1,PTR_s_objectForKey__00382178,param_3);
  if (IVar1 == 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/net/XMLDocument.m"
                 ,0x77,"-[XMLNode stringAttr:]");
  }
  return IVar1;
}



// ===== -[XMLNode dealloc] @ 0x8ad1 =====

/* Function Stack Size: 0x8 bytes */

void XMLNode::dealloc(ID param_1,SEL param_2)

{
  undefined *op;
  ID local_18;
  undefined *local_14;
  
  op = PTR_s_release_00382168;
  _objc_msgSend(*(ID *)(param_1 + name),PTR_s_release_00382168);
  _objc_msgSend(*(ID *)(param_1 + attributes),op);
  _objc_msgSend(*(ID *)(param_1 + data),op);
  _objc_msgSend(*(ID *)(param_1 + childs),op);
  local_14 = PTR_XMLNode_003888cc;
  local_18 = param_1;
  NSObject::dealloc((ID)&local_18,PTR_s_dealloc_00382188);
  return;
}



