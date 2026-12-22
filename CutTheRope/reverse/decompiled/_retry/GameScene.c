// Cut the Rope 2.6 (iOS) -[ GameScene ] recovered by DecompileRetry

// ===== -[GameScene simulationUpdate:] @ 0x2c1d1 [style=decompile] =====

/* Function Stack Size: 0xc bytes */

void GameScene::simulationUpdate_(ID param_1,SEL param_2,float param_3)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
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
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *puVar26;
  undefined1 uVar27;
  ID IVar28;
  int iVar29;
  int *piVar30;
  undefined4 *puVar31;
  ID IVar32;
  int iVar33;
  int iVar34;
  int iVar35;
  int iVar36;
  float *pfVar37;
  int iVar38;
  int iVar39;
  int iVar40;
  float fVar41;
  float fVar42;
  int iVar43;
  double *pdVar44;
  ID IVar45;
  int iVar46;
  ID IVar47;
  ID IVar48;
  int iVar49;
  int iVar50;
  int iVar51;
  int iVar52;
  uint uVar53;
  undefined **ppuVar54;
  u_int32_t uVar55;
  int iVar56;
  int iVar57;
  int iVar58;
  int iVar59;
  ID IVar60;
  char *pcVar61;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int extraout_r1_02;
  int extraout_r1_03;
  int extraout_r1_04;
  int extraout_r1_05;
  int extraout_r1_06;
  int iVar62;
  float in_r2;
  undefined *puVar63;
  int iVar64;
  int iVar65;
  int iVar66;
  int iVar67;
  int iVar68;
  ID IVar69;
  ID IVar70;
  int iVar71;
  int iVar72;
  undefined4 uVar73;
  int iVar74;
  ID IVar75;
  ID self;
  float *pfVar76;
  int iVar77;
  undefined4 *puVar78;
  int iVar79;
  uint uVar80;
  undefined4 uVar81;
  int iVar82;
  uint uVar83;
  uint uVar84;
  undefined4 uVar85;
  bool bVar86;
  float fVar87;
  undefined4 uVar88;
  float fVar89;
  undefined4 in_s1;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined4 extraout_s1_01;
  undefined4 extraout_s1_02;
  undefined4 extraout_s1_03;
  undefined4 extraout_s1_04;
  undefined4 extraout_s1_05;
  undefined4 extraout_s1_06;
  undefined4 extraout_s1_07;
  undefined4 extraout_s1_08;
  undefined4 extraout_s1_09;
  undefined8 extraout_d0;
  undefined4 extraout_s1_10;
  undefined8 extraout_d0_00;
  undefined8 extraout_d0_01;
  undefined8 extraout_d0_02;
  undefined4 extraout_s1_11;
  undefined8 extraout_d0_03;
  undefined8 extraout_d0_04;
  longlong extraout_d0_05;
  uint extraout_s1_12;
  longlong lVar90;
  longlong extraout_d0_06;
  longlong extraout_d0_07;
  undefined4 extraout_s1_13;
  undefined4 extraout_s1_14;
  undefined4 extraout_s1_15;
  undefined4 extraout_s1_16;
  undefined4 extraout_s1_17;
  undefined4 extraout_s1_18;
  undefined4 extraout_s1_19;
  undefined4 extraout_s1_20;
  undefined4 extraout_s1_21;
  uint extraout_s1_22;
  uint extraout_s1_23;
  uint extraout_s1_24;
  undefined4 extraout_s1_25;
  uint extraout_s1_26;
  undefined4 extraout_s1_27;
  undefined4 extraout_s1_28;
  undefined4 extraout_s1_29;
  undefined4 extraout_s1_30;
  undefined4 extraout_s1_31;
  undefined4 extraout_s1_32;
  longlong extraout_d0_08;
  uint extraout_s1_33;
  uint extraout_s1_34;
  uint extraout_s1_35;
  uint uVar92;
  undefined4 extraout_s1_36;
  undefined4 extraout_s1_37;
  longlong extraout_d0_09;
  longlong extraout_d0_10;
  undefined4 extraout_s1_38;
  undefined4 extraout_s1_39;
  undefined4 extraout_s1_40;
  undefined4 extraout_s1_41;
  undefined4 extraout_s1_42;
  undefined4 extraout_s1_43;
  undefined4 extraout_s1_44;
  undefined4 extraout_s1_45;
  undefined4 extraout_s1_46;
  undefined4 extraout_s1_47;
  undefined4 extraout_s1_48;
  undefined4 extraout_s1_49;
  undefined4 extraout_s1_50;
  undefined4 extraout_s1_51;
  undefined4 extraout_s1_52;
  undefined4 extraout_s1_53;
  undefined4 extraout_s1_54;
  undefined4 extraout_s1_55;
  undefined4 extraout_s1_56;
  undefined4 extraout_s1_57;
  undefined4 extraout_s1_58;
  undefined4 extraout_s1_59;
  undefined4 extraout_s1_60;
  undefined4 extraout_s1_61;
  undefined4 extraout_s1_62;
  undefined4 extraout_s1_63;
  undefined4 extraout_s1_64;
  ulonglong uVar91;
  undefined4 extraout_s1_65;
  undefined4 extraout_s3;
  undefined4 extraout_s3_00;
  undefined4 extraout_s3_01;
  undefined4 extraout_s3_02;
  undefined4 extraout_s3_03;
  undefined8 extraout_d1;
  undefined4 extraout_s3_04;
  undefined8 extraout_d1_00;
  undefined8 extraout_d1_01;
  undefined8 extraout_d1_02;
  undefined4 extraout_s3_05;
  undefined8 extraout_d1_03;
  undefined8 extraout_d1_04;
  longlong extraout_d1_05;
  uint extraout_s3_06;
  longlong lVar93;
  longlong extraout_d1_06;
  longlong extraout_d1_07;
  undefined4 extraout_s3_07;
  undefined4 extraout_s3_08;
  undefined4 extraout_s3_09;
  undefined4 extraout_s3_10;
  undefined4 extraout_s3_11;
  undefined4 extraout_s3_12;
  undefined4 extraout_s3_13;
  undefined4 extraout_s3_14;
  undefined4 extraout_s3_15;
  undefined4 extraout_s3_16;
  uint extraout_s3_17;
  uint extraout_s3_18;
  uint extraout_s3_19;
  undefined4 extraout_s3_20;
  uint extraout_s3_21;
  undefined4 extraout_s3_22;
  undefined4 extraout_s3_23;
  undefined4 extraout_s3_24;
  undefined4 extraout_s3_25;
  undefined4 extraout_s3_26;
  undefined4 extraout_s3_27;
  longlong extraout_d1_08;
  uint extraout_s3_28;
  uint extraout_s3_29;
  uint extraout_s3_30;
  uint uVar94;
  undefined4 extraout_s3_31;
  undefined4 extraout_s3_32;
  longlong extraout_d1_09;
  longlong extraout_d1_10;
  undefined4 extraout_s3_33;
  undefined4 extraout_s3_34;
  undefined4 extraout_s3_35;
  undefined4 extraout_s3_36;
  undefined4 extraout_s3_37;
  undefined4 extraout_s3_38;
  undefined4 extraout_s3_39;
  undefined4 extraout_s3_40;
  undefined4 extraout_s3_41;
  undefined8 extraout_d1_11;
  undefined8 extraout_d1_12;
  undefined8 extraout_d1_13;
  undefined8 extraout_d1_14;
  undefined8 extraout_d1_15;
  undefined8 extraout_d1_16;
  undefined8 extraout_d1_17;
  undefined8 extraout_d1_18;
  undefined4 extraout_s3_42;
  undefined4 extraout_s3_43;
  undefined4 extraout_s3_44;
  undefined4 extraout_s3_45;
  undefined4 extraout_s3_46;
  undefined4 extraout_s3_47;
  undefined4 extraout_s5;
  undefined8 extraout_d2;
  undefined4 extraout_s5_00;
  undefined8 extraout_d2_00;
  undefined8 extraout_d2_01;
  undefined8 extraout_d2_02;
  undefined4 extraout_s5_01;
  undefined4 extraout_s5_02;
  undefined4 extraout_s5_03;
  undefined8 uVar95;
  undefined4 extraout_s5_04;
  undefined4 extraout_s5_05;
  undefined4 extraout_s5_06;
  undefined4 extraout_s5_07;
  undefined4 extraout_s5_08;
  undefined4 extraout_s5_09;
  longlong extraout_d2_03;
  uint extraout_s5_10;
  longlong lVar96;
  uint extraout_s5_11;
  uint extraout_s5_12;
  uint uVar97;
  longlong extraout_d2_04;
  longlong extraout_d2_05;
  undefined4 extraout_s5_13;
  undefined4 extraout_s5_14;
  undefined4 extraout_s5_15;
  undefined4 extraout_s7;
  undefined8 uVar98;
  undefined8 extraout_d3;
  undefined4 extraout_s7_00;
  undefined8 extraout_d3_00;
  undefined8 extraout_d3_01;
  undefined8 extraout_d3_02;
  undefined4 extraout_s7_01;
  undefined4 extraout_s7_02;
  undefined8 uVar99;
  undefined4 extraout_s7_03;
  undefined4 extraout_s7_04;
  undefined4 extraout_s7_05;
  undefined4 extraout_s7_06;
  undefined4 extraout_s7_07;
  undefined4 extraout_s7_08;
  longlong extraout_d3_03;
  uint extraout_s7_09;
  longlong lVar100;
  undefined8 uVar101;
  uint extraout_s7_10;
  uint extraout_s7_11;
  uint uVar102;
  longlong extraout_d3_04;
  longlong extraout_d3_05;
  undefined4 extraout_s9;
  undefined1 auVar103 [16];
  undefined1 auVar104 [16];
  undefined1 auVar105 [16];
  undefined1 auVar106 [16];
  undefined1 auVar107 [16];
  undefined1 auVar108 [16];
  undefined1 auVar109 [16];
  undefined1 auVar110 [16];
  undefined1 auVar111 [16];
  undefined1 auVar112 [16];
  undefined1 auVar113 [16];
  undefined1 in_q5 [16];
  undefined1 auVar114 [16];
  undefined1 auVar115 [16];
  undefined1 auVar116 [16];
  undefined1 auVar117 [16];
  undefined1 auVar118 [16];
  undefined1 auVar119 [16];
  undefined1 auVar120 [16];
  undefined1 auVar121 [16];
  undefined1 auVar123 [12];
  undefined1 auVar122 [16];
  undefined1 auVar124 [16];
  undefined1 auVar125 [16];
  undefined1 auVar126 [16];
  undefined1 auVar127 [16];
  undefined8 unaff_d15;
  undefined8 uVar128;
  undefined8 uVar129;
  double dVar130;
  undefined8 uVar131;
  undefined8 uVar132;
  double dVar133;
  undefined4 uVar134;
  undefined4 uVar135;
  uint local_1854;
  uint local_1844;
  uint local_180c;
  uint local_17f8;
  uint local_17f0;
  char *local_17e4;
  char *local_17c8;
  uint local_17c4;
  uint local_17c0;
  uint local_17bc;
  undefined4 *local_17b8;
  uint local_17b4;
  undefined4 uStack_17ac;
  undefined4 local_17a8;
  undefined4 local_17a4;
  undefined4 local_17a0;
  undefined4 local_179c;
  undefined4 local_1798;
  undefined4 local_1794;
  undefined4 local_1790;
  undefined4 local_178c;
  undefined4 local_1788;
  undefined4 local_1784;
  undefined4 local_1780;
  undefined4 local_177c;
  undefined4 local_1778;
  undefined4 local_1774;
  undefined4 uStack_1770;
  undefined4 local_176c;
  undefined4 local_1768;
  undefined8 local_1764;
  undefined8 local_175c;
  undefined8 local_1754;
  undefined8 uStack_174c;
  undefined8 local_1744;
  undefined8 local_173c;
  undefined8 local_1734;
  undefined8 uStack_172c;
  undefined8 local_1724;
  undefined8 local_171c;
  undefined8 local_1714;
  undefined8 uStack_170c;
  undefined8 local_1704;
  undefined8 local_16fc;
  undefined8 local_16f4;
  undefined8 uStack_16ec;
  undefined8 local_16e4;
  undefined8 local_16dc;
  undefined8 local_16d4;
  undefined8 uStack_16cc;
  undefined8 local_16c4;
  undefined8 local_16bc;
  undefined8 local_16b4;
  undefined8 uStack_16ac;
  undefined8 local_16a4;
  undefined8 local_169c;
  undefined8 local_1694;
  undefined8 uStack_168c;
  undefined4 local_1684;
  undefined4 local_1680;
  undefined4 local_167c;
  undefined4 local_1678;
  undefined4 local_1674;
  undefined4 local_1670;
  undefined8 local_166c;
  undefined8 local_1664;
  undefined8 local_165c;
  undefined8 uStack_1654;
  undefined4 local_164c;
  undefined4 local_1648;
  undefined4 local_1644;
  undefined4 local_1640;
  undefined4 local_163c;
  undefined4 local_1638;
  undefined4 local_1634;
  undefined4 local_1630;
  undefined4 local_162c;
  undefined4 local_1628;
  undefined4 local_1624;
  undefined4 local_1620;
  undefined4 local_161c;
  undefined4 local_1618;
  undefined4 local_1614;
  undefined4 local_1610;
  undefined8 local_160c;
  undefined8 local_1604;
  undefined8 local_15fc;
  undefined8 uStack_15f4;
  undefined8 local_15ec;
  undefined8 local_15e4;
  undefined8 local_15dc;
  undefined8 uStack_15d4;
  undefined8 local_15cc;
  undefined8 local_15c4;
  undefined8 local_15bc;
  undefined8 uStack_15b4;
  undefined8 local_15ac;
  undefined8 local_15a4;
  undefined8 local_159c;
  undefined8 uStack_1594;
  undefined8 local_158c;
  undefined8 local_1584;
  undefined8 local_157c;
  undefined8 uStack_1574;
  undefined8 local_156c;
  undefined8 local_1564;
  undefined8 local_155c;
  undefined8 uStack_1554;
  undefined4 local_154c;
  float fStack_1548;
  undefined8 local_1544;
  undefined8 local_153c;
  undefined8 local_1534;
  undefined8 uStack_152c;
  undefined8 local_1524;
  undefined8 local_151c;
  undefined8 local_1514;
  undefined8 uStack_150c;
  undefined4 local_1504;
  float local_1500;
  undefined8 local_14fc;
  undefined8 local_14f4;
  undefined8 local_14ec;
  undefined8 uStack_14e4;
  undefined8 local_14dc;
  undefined8 local_14d4;
  undefined8 local_14cc;
  undefined8 uStack_14c4;
  undefined8 local_14bc;
  undefined8 local_14b4;
  undefined8 local_14ac;
  undefined8 uStack_14a4;
  undefined8 local_149c;
  undefined8 local_1494;
  undefined8 local_148c;
  undefined8 uStack_1484;
  undefined8 local_147c;
  undefined8 local_1474;
  undefined8 local_146c;
  undefined8 uStack_1464;
  undefined8 local_145c;
  undefined8 local_1454;
  undefined8 local_144c;
  undefined8 uStack_1444;
  undefined4 local_143c;
  undefined4 local_1438;
  undefined8 local_1434;
  undefined8 local_142c;
  undefined8 local_1424;
  undefined8 uStack_141c;
  undefined8 local_1414;
  undefined8 local_140c;
  undefined8 local_1404;
  undefined8 uStack_13fc;
  undefined8 local_13f4;
  undefined8 local_13ec;
  undefined8 local_13e4;
  undefined8 uStack_13dc;
  undefined8 local_13d4;
  undefined8 local_13cc;
  undefined8 local_13c4;
  undefined8 uStack_13bc;
  undefined8 local_13b4;
  undefined8 local_13ac;
  undefined8 local_13a4;
  undefined8 uStack_139c;
  undefined8 local_1394;
  undefined8 local_138c;
  undefined8 local_1384;
  undefined8 uStack_137c;
  undefined8 local_1374;
  undefined8 local_136c;
  undefined8 local_1364;
  undefined8 uStack_135c;
  undefined8 local_1354;
  undefined8 local_134c;
  undefined8 local_1344;
  undefined8 uStack_133c;
  undefined8 local_1334;
  undefined8 local_132c;
  undefined8 local_1324;
  undefined8 uStack_131c;
  undefined8 local_1314;
  undefined8 local_130c;
  undefined8 local_1304;
  undefined8 uStack_12fc;
  undefined8 local_12f4;
  undefined8 local_12ec;
  undefined8 local_12e4;
  undefined8 uStack_12dc;
  undefined8 local_12d4;
  undefined8 local_12cc;
  undefined8 local_12c4;
  undefined8 uStack_12bc;
  undefined8 local_12b4;
  undefined8 local_12ac;
  undefined8 local_12a4;
  undefined8 uStack_129c;
  undefined8 local_1294;
  undefined8 local_128c;
  undefined8 local_1284;
  undefined8 uStack_127c;
  undefined8 local_1274;
  undefined8 local_126c;
  undefined8 local_1264;
  undefined8 uStack_125c;
  undefined8 local_1254;
  undefined8 local_124c;
  undefined8 local_1244;
  undefined8 uStack_123c;
  undefined8 local_1234;
  undefined8 local_122c;
  undefined8 local_1224;
  undefined8 uStack_121c;
  undefined8 local_1214;
  undefined8 local_120c;
  undefined8 local_1204;
  undefined8 uStack_11fc;
  undefined8 local_11f4;
  undefined8 local_11ec;
  undefined8 local_11e4;
  undefined8 uStack_11dc;
  undefined8 local_11d4;
  undefined8 local_11cc;
  undefined8 local_11c4;
  undefined8 uStack_11bc;
  undefined8 local_11b4;
  undefined8 local_11ac;
  undefined8 local_11a4;
  undefined8 uStack_119c;
  undefined8 local_1194;
  undefined8 local_118c;
  undefined8 local_1184;
  undefined8 uStack_117c;
  undefined8 local_1174;
  undefined8 local_116c;
  undefined8 local_1164;
  undefined8 uStack_115c;
  undefined8 local_1154;
  undefined8 local_114c;
  undefined8 local_1144;
  undefined8 uStack_113c;
  undefined4 uStack_1134;
  undefined4 local_1130;
  undefined8 local_112c;
  undefined8 local_1124;
  undefined8 local_111c;
  undefined8 uStack_1114;
  undefined8 local_110c;
  undefined8 local_1104;
  undefined8 local_10fc;
  undefined8 uStack_10f4;
  undefined8 local_10ec;
  undefined8 local_10e4;
  undefined8 local_10dc;
  undefined8 uStack_10d4;
  undefined8 local_10cc;
  undefined8 local_10c4;
  undefined8 local_10bc;
  undefined8 uStack_10b4;
  undefined8 local_10ac;
  undefined8 local_10a4;
  undefined8 local_109c;
  undefined8 uStack_1094;
  undefined8 local_108c;
  undefined8 local_1084;
  undefined8 local_107c;
  undefined8 uStack_1074;
  undefined8 local_106c;
  undefined8 local_1064;
  undefined8 local_105c;
  undefined8 uStack_1054;
  undefined8 local_104c;
  undefined8 local_1044;
  undefined8 local_103c;
  undefined8 uStack_1034;
  undefined8 local_102c;
  undefined8 local_1024;
  undefined8 local_101c;
  undefined8 uStack_1014;
  undefined8 local_100c;
  undefined8 local_1004;
  undefined8 local_ffc;
  undefined8 uStack_ff4;
  undefined8 local_fec;
  undefined8 local_fe4;
  undefined8 local_fdc;
  undefined8 uStack_fd4;
  undefined8 local_fcc;
  undefined8 local_fc4;
  undefined8 local_fbc;
  undefined8 uStack_fb4;
  undefined8 local_fac;
  undefined8 local_fa4;
  undefined8 local_f9c;
  undefined8 uStack_f94;
  undefined8 local_f8c;
  undefined8 local_f84;
  undefined8 local_f7c;
  undefined8 uStack_f74;
  objc_super local_f6c;
  undefined1 auStack_f64 [64];
  undefined1 auStack_f24 [64];
  undefined1 auStack_ee4 [64];
  undefined1 auStack_ea4 [64];
  undefined1 auStack_e64 [64];
  undefined1 auStack_e24 [64];
  undefined1 auStack_de4 [64];
  undefined1 auStack_da4 [64];
  undefined1 auStack_d64 [64];
  undefined1 auStack_d24 [64];
  undefined1 auStack_ce4 [64];
  undefined1 auStack_ca4 [64];
  undefined1 auStack_c64 [64];
  undefined1 auStack_c24 [64];
  undefined1 auStack_be4 [64];
  undefined1 auStack_ba4 [64];
  undefined1 auStack_b64 [64];
  undefined1 auStack_b24 [64];
  undefined1 auStack_ae4 [64];
  undefined1 auStack_aa4 [64];
  undefined1 auStack_a64 [64];
  undefined1 auStack_a24 [64];
  undefined1 auStack_9e4 [64];
  undefined1 auStack_9a4 [64];
  undefined1 auStack_964 [64];
  undefined1 auStack_924 [64];
  undefined1 auStack_8e4 [64];
  undefined1 auStack_8a4 [64];
  undefined1 auStack_864 [64];
  undefined1 auStack_824 [64];
  undefined1 auStack_7e4 [64];
  undefined1 auStack_7a4 [64];
  undefined1 auStack_764 [64];
  undefined1 auStack_724 [64];
  undefined1 auStack_6e4 [64];
  undefined1 auStack_6a4 [64];
  undefined1 auStack_664 [64];
  undefined1 auStack_624 [64];
  undefined1 auStack_5e4 [64];
  undefined1 auStack_5a4 [64];
  undefined1 auStack_564 [64];
  undefined1 auStack_524 [64];
  undefined1 auStack_4e4 [64];
  undefined1 auStack_4a4 [64];
  undefined1 auStack_464 [64];
  undefined1 auStack_424 [64];
  undefined1 auStack_3e4 [64];
  undefined1 auStack_3a4 [64];
  undefined1 auStack_364 [64];
  undefined1 auStack_324 [64];
  undefined1 auStack_2e4 [64];
  undefined1 auStack_2a4 [64];
  undefined1 auStack_264 [64];
  undefined1 auStack_224 [64];
  undefined1 auStack_1e4 [64];
  undefined1 auStack_1a4 [64];
  undefined1 auStack_164 [64];
  undefined1 auStack_124 [64];
  undefined1 auStack_e4 [64];
  undefined1 auStack_a4 [84];
  undefined8 uStack_50;
  undefined8 uStack_48;
  
  uStack_50 = in_q5._0_8_;
  uStack_48 = in_q5._8_8_;
  uVar128 = CONCAT44(in_r2,in_r2);
  iVar56 = *(int *)PTR____stack_chk_guard_003208fc;
  auVar120._8_8_ = FloatVectorAdd(CONCAT44(in_s1,*(undefined4 *)(levelTime + param_1)),uVar128,2);
  *(undefined4 *)(levelTime + param_1) = (int)auVar120._8_8_;
  *(int *)(param_1 + frameNumber) = *(int *)(param_1 + frameNumber) + 1;
  local_f6c.super_class = &objc::class_t::GameScene;
  local_f6c.receiver = param_1;
  _objc_msgSendSuper2(&local_f6c,"update:",(int)auVar120._8_8_);
  iVar62 = dd;
  _objc_msgSend(*(ID *)(param_1 + dd),"update:");
  _objc_msgSend(*(ID *)(param_1 + decalsLayer),"update:");
  _objc_msgSend(*(ID *)(param_1 + pollenDrawer),"update:");
  iVar82 = param_1 + fingerCuts;
  iVar68 = 0;
  do {
    IVar28 = _objc_msgSend(*(ID *)(iVar82 + iVar68 * 4),"count");
    if (0 < (int)IVar28) {
      iVar72 = 0;
      do {
        IVar28 = _objc_msgSend(*(ID *)(iVar82 + iVar68 * 4),"objectAtIndex:",iVar72);
        iVar29 = FUN_0008297c(FingerCut::life + IVar28,0,0x41200000,in_r2);
        if (iVar29 == 1) {
          _objc_msgSend(*(ID *)(iVar82 + iVar68 * 4),"removeObject:",IVar28);
          iVar72 = iVar72 + -1;
        }
        IVar28 = _objc_msgSend(*(ID *)(iVar82 + iVar68 * 4),"count");
        iVar72 = iVar72 + 1;
      } while (iVar72 < (int)IVar28);
    }
    iVar68 = iVar68 + 1;
  } while (iVar68 != 5);
  auVar105 = (undefined1  [16])0x0;
  local_f7c = 0;
  uStack_f74 = 0;
  local_f8c = 0;
  local_f84 = 0;
  IVar69 = *(ID *)(param_1 + earthAnims);
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_f8c,auStack_a4,
                         0x10);
  if (IVar28 != 0) {
    iVar68 = *(int *)local_f84;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_f84 != iVar68) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_f8c._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_f8c,
                             auStack_a4,0x10);
    } while (IVar28 != 0);
  }
  FUN_0008297c(ropeAtOnceTimer + param_1,0,0x3f800000,in_r2);
  iVar82 = twoParts;
  iVar68 = camera;
  puVar25 = PTR_pos_00320bdc;
  if (*(int *)(param_1 + twoParts) == 2) {
    piVar30 = &candy;
  }
  else {
    piVar30 = &candyL;
  }
  auVar103 = ZEXT816(0);
  uVar131 = FloatVectorMult(CONCAT44(extraout_s3,*(undefined4 *)PTR_DAT_00320924),0x3f0000003f000000
                            ,2,0x20);
  puVar31 = (undefined4 *)
            (*(int *)(*(int *)(param_1 + *piVar30) + *(int *)PTR_matPoint_00320ad8) +
            *(int *)PTR_pos_00320bdc);
  uVar129 = FloatVectorMult(CONCAT44(extraout_s1,*(undefined4 *)PTR_DAT_00320928),0x3f0000003f000000
                            ,2,0x20);
  auVar120._8_8_ =
       FloatVectorSub(CONCAT44(extraout_s5,*(undefined4 *)(mapWidth + param_1)),
                      CONCAT44(extraout_s1,*(undefined4 *)PTR_DAT_00320928),2,0x20);
  uVar98 = FloatVectorSub(CONCAT44(extraout_s7,*puVar31),uVar129,2,0x20);
  uVar129 = FloatVectorSub(CONCAT44(extraout_s5,*(undefined4 *)(param_1 + mapHeight)),
                           CONCAT44(extraout_s3,*(undefined4 *)PTR_DAT_00320924),2,0x20);
  uVar131 = FloatVectorSub(CONCAT44(extraout_s9,puVar31[1]),uVar131,2,0x20);
  fVar87 = (float)auVar120._8_8_;
  if ((float)uVar98 < (float)auVar120._8_8_) {
    fVar87 = (float)uVar98;
  }
  fVar42 = (float)uVar129;
  if ((float)uVar131 < (float)uVar129) {
    fVar42 = (float)uVar131;
  }
  if (0.0 < fVar87) {
    auVar103 = ZEXT416((uint)fVar87) << 0x40;
  }
  uVar135 = auVar103._8_4_;
  if (0.0 < fVar42) {
    auVar103._0_4_ = fVar42;
  }
  uVar88 = auVar103._0_4_;
  uVar134 = 0;
  _objc_msgSend(*(ID *)(param_1 + camera),"moveToX:Y:Immediate:",uVar135,uVar88,0);
  if (freezeCamera[param_1] == '\0') {
LAB_0002c570:
    _objc_msgSend(*(ID *)(param_1 + camera),"update:",in_r2,param_1,uVar134);
    puVar63 = PTR_type_00320b38;
    puVar7 = PTR_pos_00320b30;
    iVar72 = *(int *)(param_1 + camera);
    puVar26 = *(undefined **)PTR_type_00320b38;
    uVar73 = extraout_s1_01;
    if (*(int *)(*(undefined **)PTR_type_00320b38 + iVar72) != 0) goto LAB_0002c594;
    puVar31 = &DAT_0002d368;
    puVar78 = &DAT_0002d370;
    pfVar37 = (float *)&UNK_0002d378;
    if (*PTR_DAT_00320914 != '\0') {
      puVar78 = &DAT_0002d374;
      puVar31 = &DAT_0002d36c;
      pfVar37 = (float *)&DAT_0002d37c;
    }
    in_q5._0_4_ = *puVar78;
    fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar72 + *(int *)PTR_pos_00320b30),
                                 *(undefined4 *)(iVar72 + *(int *)PTR_pos_00320b30 + 4),uVar135,
                                 uVar88);
    fVar42 = in_q5._0_4_;
    if (fVar87 < fVar42) {
      *(undefined1 *)(param_1 + ignoreTouches) = 0;
    }
    puVar26 = PTR_speed_00320b34;
    if (*(char *)(param_1 + fastenCamera) == '\0') {
      puVar78 = (undefined4 *)(*(int *)(param_1 + iVar68) + *(int *)PTR_speed_00320b34);
      auVar120._8_8_ = FloatVectorMult(CONCAT44(extraout_s3_00,*puVar31),uVar128,2,0x20);
      if (fVar87 <= *(float *)(initialCameraToStarDistance + param_1) * 0.5) {
        auVar120._8_8_ = FloatVectorSub(CONCAT44(extraout_s3_00,*puVar78),auVar120._8_8_,2,0x20);
        *puVar78 = (int)auVar120._8_8_;
        pfVar37 = (float *)(*(int *)puVar26 + *(int *)(param_1 + iVar68));
        fVar41 = *pfVar37;
        if (fVar41 < fVar42) {
          fVar41 = fVar42;
        }
        *pfVar37 = fVar41;
      }
      else {
        auVar120._8_8_ = FloatVectorAdd(auVar120._8_8_,CONCAT44(extraout_s3_00,*puVar78),2);
        fVar89 = *pfVar37;
        *puVar78 = (int)auVar120._8_8_;
        pfVar37 = (float *)(*(int *)puVar26 + *(int *)(param_1 + iVar68));
        fVar41 = *pfVar37;
        if (fVar89 < fVar41) {
          fVar41 = fVar89;
        }
        *pfVar37 = fVar41;
      }
    }
    else {
      puVar31 = (undefined4 *)(*(int *)PTR_speed_00320b34 + *(int *)(param_1 + iVar68));
      auVar120._8_8_ = FloatVectorMult(CONCAT44(extraout_s3_00,*puVar31),0x3fc000003fc00000,2,0x20);
      *puVar31 = (int)auVar120._8_8_;
    }
    puVar31 = (undefined4 *)(*(int *)puVar7 + *(int *)(param_1 + iVar68));
    auVar120._8_8_ =
         FloatVectorSub(CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),*puVar31),auVar103._8_8_,2
                        ,0x20);
    auVar120._8_8_ = FloatVectorNeg(auVar120._8_8_,2,2);
    if (1.0 <= (float)auVar120._8_8_) {
LAB_0002c78a:
      if ((*(char *)(param_1 + ignoreTouches) == '\0') && (fVar42 < fVar87)) goto LAB_0002c7a4;
    }
    else {
      auVar120._8_8_ =
           FloatVectorSub(CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),puVar31[1]),
                          auVar103._0_8_,2,0x20);
      auVar120._8_8_ = FloatVectorNeg(auVar120._8_8_,2,2);
      if (1.0 <= (float)auVar120._8_8_) goto LAB_0002c78a;
LAB_0002c7a4:
      *(undefined4 *)(*(int *)(param_1 + iVar68) + *(int *)puVar63) = 1;
      puVar63 = (undefined *)0x40e00000;
      *(undefined4 *)(*(int *)(param_1 + iVar68) + *(int *)PTR_speed_00320b34) = 0x40e00000;
    }
  }
  else {
    puVar26 = freezeCamera;
    uVar73 = extraout_s1_00;
    if (*(int *)(*(ID *)(param_1 + camera) + *(int *)PTR_type_00320b38) != 1) goto LAB_0002c570;
LAB_0002c594:
    puVar63 = puVar26;
    auVar120._8_8_ = FloatVectorAdd(CONCAT44(uVar73,*(float *)(time + param_1)),uVar128,2);
    fVar87 = (float)auVar120._8_8_;
    *(float *)(time + param_1) = fVar87;
  }
  iVar72 = bungees;
  IVar28 = _objc_msgSend(*(ID *)(param_1 + bungees),"count",fVar87,puVar63,param_1,uVar134);
  if (0 < (int)IVar28) {
    if (*(int *)(param_1 + iVar82) == 2) {
      iVar29 = *(int *)(param_1 + candy);
LAB_0002c846:
      *(undefined1 *)(iVar29 + *(int *)PTR_isHandledRotation_00320ad0) = 0;
    }
    else {
      if (*(int *)(param_1 + candyL) != 0) {
        *(undefined1 *)(*(int *)(param_1 + candyL) + *(int *)PTR_isHandledRotation_00320ad0) = 0;
      }
      iVar29 = *(int *)(param_1 + candyR);
      if (iVar29 != 0) goto LAB_0002c846;
    }
    iVar29 = lightBulbs;
    local_fac = auVar105._0_8_;
    local_fa4 = auVar105._8_8_;
    IVar69 = *(ID *)(param_1 + lightBulbs);
    uVar135 = 0x10;
    local_f9c = local_fac;
    uStack_f94 = local_fa4;
    IVar32 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_fac,auStack_e4
                           ,0x10);
    puVar26 = PTR_isHandledRotation_00320ad0;
    uVar129 = in_q5._0_8_;
    auVar120._8_8_ = auVar103._0_8_;
    if (IVar32 != 0) {
      iVar77 = *(int *)local_fa4;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_fa4 != iVar77) {
            _objc_enumerationMutation(IVar69);
          }
          iVar59 = uVar83 * 4;
          uVar83 = uVar83 + 1;
          *(undefined1 *)(*(int *)(local_fac._4_4_ + iVar59) + *(int *)puVar26) = 0;
        } while (uVar83 < IVar32);
        uVar135 = 0x10;
        IVar32 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_fac,
                               auStack_e4,0x10);
        uVar129 = in_q5._0_8_;
        auVar120._8_8_ = auVar103._0_8_;
      } while (IVar32 != 0);
    }
    iVar65 = ignoreTouches;
    iVar58 = noCandyR;
    iVar39 = noCandyL;
    iVar57 = noCandy;
    iVar40 = candyR;
    iVar38 = candyL;
    iVar71 = candyMain;
    iVar59 = candy;
    iVar77 = boxGaps;
    puVar24 = PTR_spiderPos_00320bb8;
    puVar23 = PTR_rope_00320ba8;
    puVar22 = PTR_radius_00320ba4;
    puVar21 = PTR_hideRadius_00320b80;
    puVar20 = PTR_hasSpider_00320b74;
    puVar19 = PTR_mover_00320b64;
    puVar18 = PTR_pin_00320b40;
    puVar17 = PTR_parts_00320b3c;
    puVar16 = PTR_type_00320b38;
    puVar15 = PTR_relaxed_00320b28;
    puVar14 = PTR_initialCandleAngle_00320b24;
    puVar13 = PTR_cutTime_00320b18;
    puVar12 = PTR_cut_00320b14;
    puVar11 = PTR_chosenOne_00320b10;
    puVar10 = PTR_bungeeAnchor_00320b0c;
    puVar9 = PTR_matPoint_00320ad8;
    puVar8 = PTR_lastRotateDelta_00320ad4;
    puVar63 = PTR_isHandledRotation_00320ad0;
    puVar7 = PTR_DAT_00320944;
    puVar26 = PTR_DAT_00320914;
    auVar103._8_8_ = 0xbf800000bf800000;
    auVar103._0_8_ = auVar120._8_8_;
    puVar31 = (undefined4 *)(ropePhysicsSpeed + param_1);
    iVar64 = 0;
    auVar105._8_8_ = 0x402e000000000000;
    auVar105._0_8_ = 0x404e000000000000;
    auVar114._8_8_ = 0x4066800000000000;
    auVar114._0_8_ = uVar129;
    unaff_d15 = 0x400921fb54442d18;
    iVar33 = *(int *)PTR_rotation_003209c0;
    iVar34 = *(int *)PTR_y_00320968;
    iVar35 = *(int *)PTR_x_00320964;
    do {
      IVar69 = _objc_msgSend(*(ID *)(param_1 + iVar72),"objectAtIndex:",iVar64,param_1,uVar135);
      _objc_msgSend(IVar69,"update:",in_r2);
      IVar70 = *(ID *)(IVar69 + *(int *)puVar23);
      IVar32 = _objc_msgSend(*(ID *)(param_1 + iVar77),"isHoldingCandy");
      if (((IVar32 == 1) && (IVar70 != 0)) && (*(int *)(IVar70 + *(int *)puVar12) == -1)) {
        _objc_msgSend(param_1,"releaseAllRopes:",1);
      }
      else {
        uVar88 = extraout_s1_02;
        if (*(int *)(IVar69 + *(int *)puVar19) != 0) {
          if (*(int *)(IVar69 + *(int *)puVar23) != 0) {
            iVar67 = *(int *)puVar25;
            uVar134 = *(undefined4 *)(IVar69 + iVar34);
            iVar36 = *(int *)(*(int *)(IVar69 + *(int *)puVar23) + *(int *)puVar10);
            *(undefined4 *)(iVar36 + iVar67) = *(undefined4 *)(IVar69 + iVar35);
            *(undefined4 *)(iVar36 + iVar67 + 4) = uVar134;
            iVar36 = *(int *)(*(int *)(IVar69 + *(int *)puVar23) + *(int *)puVar10);
            iVar67 = *(int *)puVar18;
            uVar134 = *(undefined4 *)(*(int *)puVar25 + iVar36 + 4);
            *(undefined4 *)(iVar36 + iVar67) = *(undefined4 *)(iVar36 + *(int *)puVar25);
            *(undefined4 *)(iVar36 + iVar67 + 4) = uVar134;
          }
          if (*(float *)(*(int *)puVar22 + IVar69) != auVar103._8_4_) {
            _objc_msgSend(IVar69,"reCalcCircle");
            uVar88 = extraout_s1_03;
          }
        }
        if ((IVar70 != 0) && (*(int *)(IVar69 + *(int *)puVar23) != 0)) {
          if ((*(int *)(IVar70 + *(int *)puVar12) != -1) &&
             (*(float *)(*(int *)puVar13 + IVar70) == 0.0)) {
            _objc_msgSend(IVar69,"destroyRope");
            goto LAB_0002d756;
          }
          auVar120._8_8_ = FloatVectorMult(CONCAT44(uVar88,*puVar31),uVar128,2,0x20);
          _objc_msgSend(IVar70,"update:",(int)auVar120._8_8_);
          if (*(char *)(IVar69 + *(int *)puVar20) != '\0') {
            if ((*(int *)(*(int *)(param_1 + iVar68) + *(int *)puVar16) != 0) ||
               (*(char *)(param_1 + iVar65) == '\0')) {
              _objc_msgSend(IVar69,"updateSpider:",in_r2);
            }
            if (*(float *)(*(int *)puVar24 + IVar69) == auVar103._8_4_) {
              _objc_msgSend(param_1,"spiderWon:",IVar69);
              break;
            }
          }
        }
        if (((*(float *)(*(int *)puVar22 + IVar69) != auVar103._8_4_) &&
            (*(int *)(IVar69 + *(int *)puVar23) == 0)) &&
           (IVar32 = _objc_msgSend(IVar69,"hasTimeline:",0xb), (IVar32 & 0xff) == 0)) {
          if (*(int *)(param_1 + iVar82) == 2) {
            iVar36 = *(int *)(*(int *)(param_1 + iVar59) + *(int *)puVar9);
            fVar87 = (float)FUN_0007b54c(*(undefined4 *)(IVar69 + iVar35),
                                         *(undefined4 *)(IVar69 + iVar34),
                                         *(undefined4 *)(iVar36 + *(int *)puVar25),
                                         *(undefined4 *)(*(int *)puVar25 + iVar36 + 4));
            dVar130 = auVar105._0_8_;
            if (((*puVar7 & *puVar26) == 0) &&
               (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
              dVar130 = 30.0;
            }
            if ((double)fVar87 <= (double)*(float *)(*(int *)puVar22 + IVar69) + dVar130) {
              IVar32 = _objc_msgSend((ID)&objc::class_t::Bungee,"allocAndAutorelease");
              fVar87 = *(float *)(*(int *)puVar22 + IVar69);
              iVar36 = iVar59;
LAB_0002cdee:
              local_17b8 = (undefined4 *)(iVar35 + IVar69);
              iVar36 = *(int *)(*(int *)(param_1 + iVar36) + *(int *)puVar9);
              dVar130 = auVar105._0_8_;
              uVar135 = *(undefined4 *)(IVar69 + iVar34);
              uVar88 = *(undefined4 *)(*(int *)puVar25 + iVar36);
              uVar134 = ((undefined4 *)(*(int *)puVar25 + iVar36))[1];
              if (((*puVar7 & *puVar26) == 0) &&
                 (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                dVar130 = 30.0;
              }
              fVar87 = (float)((double)fVar87 + dVar130);
              IVar32 = _objc_msgSend(IVar32,"initWithHead:AtX:Y:Tail:AtTX:TY:andLength:",uVar135,0,
                                     *local_17b8,uVar135,iVar36,uVar88,uVar134,fVar87);
              iVar43 = *(int *)puVar18;
              iVar67 = *(int *)(IVar32 + *(int *)puVar10);
              uVar73 = *(undefined4 *)(*(int *)puVar25 + iVar67 + 4);
              *(undefined4 *)(iVar67 + iVar43) = *(undefined4 *)(iVar67 + *(int *)puVar25);
              *(undefined4 *)(iVar67 + iVar43 + 4) = uVar73;
              *(undefined1 *)(IVar69 + *(int *)puVar21) = 1;
              _objc_msgSend(IVar69,"setRope:");
              _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x3b);
              if (*(int *)(IVar69 + *(int *)puVar19) != 0) {
                _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x50,param_1,uVar135,
                              iVar36,uVar88,uVar134,fVar87);
              }
            }
          }
          else {
            if (*(char *)(param_1 + iVar39) == '\0') {
              iVar36 = *(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar9);
              fVar87 = (float)FUN_0007b54c(*(undefined4 *)(IVar69 + iVar35),
                                           *(undefined4 *)(IVar69 + iVar34),
                                           *(undefined4 *)(iVar36 + *(int *)puVar25),
                                           *(undefined4 *)(*(int *)puVar25 + iVar36 + 4));
              dVar130 = auVar105._0_8_;
              if (((*puVar7 & *puVar26) == 0) &&
                 (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                dVar130 = 30.0;
              }
              if ((double)fVar87 <= (double)*(float *)(*(int *)puVar22 + IVar69) + dVar130) {
                IVar32 = _objc_msgSend((ID)&objc::class_t::Bungee,"allocAndAutorelease");
                dVar130 = auVar105._0_8_;
                uVar135 = *(undefined4 *)(IVar69 + iVar34);
                iVar36 = *(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar9);
                uVar88 = *(undefined4 *)(*(int *)puVar25 + iVar36);
                uVar134 = ((undefined4 *)(*(int *)puVar25 + iVar36))[1];
                if (((*puVar7 & *puVar26) == 0) &&
                   (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                  dVar130 = 30.0;
                }
                fVar87 = (float)((double)*(float *)(*(int *)puVar22 + IVar69) + dVar130);
                IVar32 = _objc_msgSend(IVar32,"initWithHead:AtX:Y:Tail:AtTX:TY:andLength:",0,
                                       *(undefined4 *)(iVar35 + IVar69),uVar135,iVar36,uVar88,
                                       uVar134,fVar87);
                iVar43 = *(int *)puVar18;
                iVar67 = *(int *)(IVar32 + *(int *)puVar10);
                uVar73 = *(undefined4 *)(*(int *)puVar25 + iVar67 + 4);
                *(undefined4 *)(iVar67 + iVar43) = *(undefined4 *)(iVar67 + *(int *)puVar25);
                *(undefined4 *)(iVar67 + iVar43 + 4) = uVar73;
                *(undefined1 *)(IVar69 + *(int *)puVar21) = 1;
                _objc_msgSend(IVar69,"setRope:");
                _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x3b);
                if (*(int *)(IVar69 + *(int *)puVar19) != 0) {
                  _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x50,param_1,uVar135,
                                iVar36,uVar88,uVar134,fVar87);
                }
              }
            }
            if ((*(char *)(param_1 + iVar58) == '\0') && (*(int *)(IVar69 + *(int *)puVar23) == 0))
            {
              iVar36 = *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar9);
              fVar87 = (float)FUN_0007b54c(*(undefined4 *)(IVar69 + iVar35),
                                           *(undefined4 *)(IVar69 + iVar34),
                                           *(undefined4 *)(iVar36 + *(int *)puVar25),
                                           *(undefined4 *)(*(int *)puVar25 + iVar36 + 4));
              dVar130 = auVar105._0_8_;
              if (((*puVar7 & *puVar26) == 0) &&
                 (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                dVar130 = 30.0;
              }
              if ((double)fVar87 <= (double)*(float *)(*(int *)puVar22 + IVar69) + dVar130) {
                IVar32 = _objc_msgSend((ID)&objc::class_t::Bungee,"allocAndAutorelease");
                fVar87 = *(float *)(*(int *)puVar22 + IVar69);
                iVar36 = iVar40;
                goto LAB_0002cdee;
              }
            }
          }
          local_fbc = 0;
          uStack_fb4 = 0;
          local_fcc = 0;
          local_fc4 = 0;
          IVar32 = *(ID *)(param_1 + iVar29);
          uVar135 = 0x10;
          local_17c8 = (char *)_objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",
                                             &local_fcc,auStack_124,0x10);
          if (local_17c8 != (char *)0x0) {
            iVar36 = *(int *)local_fc4;
            do {
              uVar83 = 0;
              do {
                if (*(int *)local_fc4 != iVar36) {
                  _objc_enumerationMutation(IVar32);
                }
                iVar43 = *(int *)(local_fcc._4_4_ + uVar83 * 4);
                iVar67 = *(int *)(iVar43 + *(int *)puVar9);
                fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar35 + IVar69),
                                             *(undefined4 *)(iVar34 + IVar69),
                                             *(undefined4 *)(iVar67 + *(int *)puVar25),
                                             *(undefined4 *)(*(int *)puVar25 + iVar67 + 4));
                dVar130 = auVar105._0_8_;
                if (((*puVar7 & *puVar26) == 0) &&
                   (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                  dVar130 = 30.0;
                }
                if ((double)fVar87 <= (double)*(float *)(IVar69 + *(int *)puVar22) + dVar130) {
                  IVar45 = _objc_msgSend((ID)&objc::class_t::Bungee,"allocAndAutorelease");
                  dVar130 = auVar105._0_8_;
                  iVar67 = *(int *)(iVar43 + *(int *)puVar9);
                  puVar78 = (undefined4 *)(iVar67 + *(int *)puVar25);
                  if (((*puVar7 & *puVar26) == 0) &&
                     (dVar130 = auVar105._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
                    dVar130 = 30.0;
                  }
                  IVar45 = _objc_msgSend(IVar45,"initWithHead:AtX:Y:Tail:AtTX:TY:andLength:",0,
                                         *(undefined4 *)(iVar35 + IVar69),
                                         *(undefined4 *)(iVar34 + IVar69),iVar67,*puVar78,puVar78[1]
                                         ,(float)((double)*(float *)(*(int *)puVar22 + IVar69) +
                                                 dVar130));
                  iVar43 = *(int *)puVar18;
                  iVar67 = *(int *)(IVar45 + *(int *)puVar10);
                  uVar135 = *(undefined4 *)(*(int *)puVar25 + iVar67 + 4);
                  *(undefined4 *)(iVar67 + iVar43) = *(undefined4 *)(iVar67 + *(int *)puVar25);
                  *(undefined4 *)(iVar67 + iVar43 + 4) = uVar135;
                  *(undefined1 *)(IVar69 + *(int *)puVar21) = 1;
                  _objc_msgSend(IVar69,"setRope:");
                  _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x3b);
                  if (*(int *)(IVar69 + *(int *)puVar19) != 0) {
                    _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x50);
                  }
                }
                uVar83 = uVar83 + 1;
              } while (uVar83 < local_17c8);
              uVar135 = 0x10;
              local_17c8 = (char *)_objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:"
                                                 ,&local_fcc,auStack_124,0x10);
            } while (local_17c8 != (char *)0x0);
          }
        }
        if (IVar70 != 0) {
          IVar32 = *(ID *)(IVar70 + *(int *)puVar17);
          iVar67 = *(int *)(IVar70 + *(int *)puVar10);
          IVar69 = _objc_msgSend(IVar32,"count");
          IVar69 = _objc_msgSend(IVar32,"objectAtIndex:",IVar69 - 1);
          iVar36 = *(int *)puVar25;
          uVar88 = *(undefined4 *)(iVar67 + iVar36);
          uVar134 = *(undefined4 *)(IVar69 + iVar36 + 4);
          uVar135 = *(undefined4 *)(iVar36 + iVar67 + 4);
          auVar103._0_8_ =
               FloatVectorSub(CONCAT44(uVar88,uVar88),
                              CONCAT44(*(undefined4 *)(IVar69 + iVar36),
                                       *(undefined4 *)(IVar69 + iVar36)),2,0x20);
          auVar114._0_8_ =
               FloatVectorSub(CONCAT44(uVar135,uVar135),CONCAT44(uVar134,uVar134),2,0x20);
          if (*(int *)(param_1 + iVar82) == 2) {
            if (*(char *)(param_1 + iVar57) == '\0') {
              uVar83 = (uint)(*(char *)(*(int *)(param_1 + iVar59) + *(int *)puVar63) == '\0');
            }
            else {
              uVar83 = 0;
            }
          }
          else {
            if ((IVar69 == *(ID *)(*(int *)(param_1 + iVar38) + *(int *)puVar9)) &&
               (*(char *)(param_1 + iVar39) == '\0')) {
              uVar83 = (uint)(*(char *)(*(int *)(param_1 + iVar38) + *(int *)puVar63) == '\0');
            }
            else {
              uVar83 = 0;
            }
            if ((IVar69 == *(ID *)(*(int *)(param_1 + iVar40) + *(int *)puVar9)) &&
               (*(char *)(param_1 + iVar58) == '\0')) {
              uVar83 = uVar83 | *(char *)(*(int *)(param_1 + iVar40) + *(int *)puVar63) == '\0';
            }
          }
          local_fdc = 0;
          uStack_fd4 = 0;
          local_fec = 0;
          local_fe4 = 0;
          IVar45 = *(ID *)(param_1 + iVar29);
          uVar135 = 0x10;
          IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_fec,
                                 auStack_164,0x10);
          if (IVar32 != 0) {
            iVar36 = *(int *)local_fe4;
            do {
              uVar80 = 0;
              do {
                if (*(int *)local_fe4 != iVar36) {
                  _objc_enumerationMutation(IVar45);
                }
                iVar67 = uVar80 * 4;
                uVar80 = uVar80 + 1;
                uVar83 = uVar83 | IVar69 == *(ID *)(*(int *)(local_fec._4_4_ + iVar67) +
                                                   *(int *)puVar9);
              } while (uVar80 < IVar32);
              uVar135 = 0x10;
              IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_fec,
                                     auStack_164,0x10);
            } while (IVar32 != 0);
          }
          if (*(int *)(IVar70 + *(int *)puVar15) != 0) {
            uVar80 = *(uint *)(IVar70 + *(int *)puVar12);
            bVar86 = uVar80 == 0xffffffff;
            if (bVar86) {
              uVar80 = uVar83 ^ 1;
            }
            if (bVar86 && (uVar80 & 1) == 0) {
              fVar87 = (float)_atan2f(auVar114._0_4_,auVar103._0_4_);
              auVar120._8_8_ = CONCAT44(fVar87,fVar87);
              auVar103._0_4_ = (float)(((double)fVar87 * auVar114._8_8_) / 3.141592653589793);
              uVar129 = auVar103._0_8_;
              if (*(int *)(param_1 + iVar82) == 2) {
LAB_0002d4cc:
                iVar36 = *(int *)(param_1 + iVar59);
                if (IVar69 == *(ID *)(iVar36 + *(int *)puVar9)) {
                  if (*(char *)(IVar70 + *(int *)puVar11) == '\0') {
                    auVar120._8_8_ =
                         FloatVectorSub(CONCAT44(fVar87,*(undefined4 *)
                                                         (*(int *)(param_1 + iVar71) + iVar33)),
                                        uVar129,2,0x20);
                    *(int *)(*(int *)puVar14 + IVar70) = (int)auVar120._8_8_;
                    iVar36 = *(int *)(param_1 + iVar59);
                  }
                  uVar131 = FloatVectorAdd(uVar129,CONCAT44(extraout_s3_01,
                                                            *(undefined4 *)
                                                             (IVar70 + *(int *)puVar14)),2);
                  auVar120._8_8_ =
                       FloatVectorSub(uVar131,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                       *(undefined4 *)
                                                        (*(int *)(param_1 + iVar71) + iVar33)),2,
                                      0x20);
                  *(int *)(iVar36 + *(int *)puVar8) = (int)auVar120._8_8_;
                  auVar120._8_8_ =
                       FloatVectorAdd(uVar129,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                       *(undefined4 *)(*(int *)puVar14 + IVar70)),2)
                  ;
                  *(int *)(*(int *)(param_1 + iVar71) + iVar33) = (int)auVar120._8_8_;
                  *(undefined1 *)(*(int *)(param_1 + iVar59) + *(int *)puVar63) = 1;
                }
                else {
LAB_0002d4dc:
                  local_ffc = 0;
                  uStack_ff4 = 0;
                  local_100c = 0;
                  local_1004 = 0;
                  IVar45 = *(ID *)(param_1 + iVar29);
                  uVar135 = 0x10;
                  IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",
                                         &local_100c,auStack_1a4,0x10);
                  if (IVar32 == 0) {
LAB_0002d586:
                    FUN_0006462c(&cf_Assert,
                                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/classes/GameScene.m"
                                 ,0x9d0,"-[GameScene simulationUpdate:]");
                    iVar36 = 0;
                    uVar88 = extraout_s1_05;
                    uVar134 = extraout_s3_03;
                  }
                  else {
                    iVar36 = 0;
                    iVar67 = *(int *)local_1004;
                    do {
                      uVar83 = 0;
                      do {
                        if (*(int *)local_1004 != iVar67) {
                          _objc_enumerationMutation(IVar45);
                        }
                        iVar43 = *(int *)(local_100c._4_4_ + uVar83 * 4);
                        uVar83 = uVar83 + 1;
                        if (IVar69 == *(ID *)(iVar43 + *(int *)puVar9)) {
                          iVar36 = iVar43;
                        }
                      } while (uVar83 < IVar32);
                      uVar135 = 0x10;
                      IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",
                                             &local_100c,auStack_1a4,0x10);
                    } while (IVar32 != 0);
                    uVar88 = extraout_s1_04;
                    uVar134 = extraout_s3_02;
                    if (iVar36 == 0) goto LAB_0002d586;
                  }
                  if (*(char *)(IVar70 + *(int *)puVar11) == '\0') {
                    puVar78 = (undefined4 *)(iVar33 + iVar36);
                    uVar129 = auVar103._0_8_;
                    auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar88,*puVar78),uVar129,2,0x20);
                    *(int *)(*(int *)puVar14 + IVar70) = (int)auVar120._8_8_;
                    auVar120._8_8_ =
                         FloatVectorAdd(uVar129,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                         *(undefined4 *)(*(int *)puVar14 + IVar70)),
                                        2);
                    auVar120._8_8_ =
                         FloatVectorSub(auVar120._8_8_,CONCAT44(uVar134,*puVar78),2,0x20);
                    *(int *)(*(int *)puVar8 + iVar36) = (int)auVar120._8_8_;
                    auVar120._8_8_ =
                         FloatVectorAdd(uVar129,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                         *(undefined4 *)(*(int *)puVar14 + IVar70)),
                                        2);
                    *puVar78 = (int)auVar120._8_8_;
                    *(undefined1 *)(iVar36 + *(int *)puVar63) = 1;
                  }
                }
              }
              else {
                iVar67 = *(int *)(param_1 + iVar38);
                IVar32 = *(ID *)(iVar67 + *(int *)puVar9);
                iVar36 = iVar67;
                if (IVar69 != IVar32) {
                  if (IVar69 != *(ID *)(*(int *)(param_1 + iVar40) + *(int *)puVar9)) {
                    if (*(int *)(param_1 + iVar82) == 2) goto LAB_0002d4cc;
                    goto LAB_0002d4dc;
                  }
                  iVar36 = *(int *)(param_1 + iVar40);
                }
                puVar78 = (undefined4 *)(iVar33 + iVar36);
                if (*(char *)(IVar70 + *(int *)puVar11) == '\0') {
                  auVar120._8_8_ = FloatVectorSub(CONCAT44(fVar87,*puVar78),uVar129,2,0x20);
                  *(int *)(*(int *)puVar14 + IVar70) = (int)auVar120._8_8_;
                  iVar67 = *(int *)(param_1 + iVar38);
                  IVar32 = *(ID *)(iVar67 + *(int *)puVar9);
                }
                auVar120._8_8_ =
                     FloatVectorAdd(uVar129,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                     *(undefined4 *)(*(int *)puVar14 + IVar70)),2);
                auVar120._8_8_ =
                     FloatVectorSub(auVar120._8_8_,CONCAT44(extraout_s3_01,*puVar78),2,0x20);
                if (IVar69 == IVar32) {
                  *(int *)(iVar67 + *(int *)puVar8) = (int)auVar120._8_8_;
                  iVar36 = *(int *)(param_1 + iVar38);
                }
                else {
                  *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar8) = (int)auVar120._8_8_;
                  iVar36 = *(int *)(param_1 + iVar40);
                }
                *(undefined1 *)(iVar36 + *(int *)puVar63) = 1;
                auVar120._8_8_ =
                     FloatVectorAdd(uVar129,CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),
                                                     *(undefined4 *)(*(int *)puVar14 + IVar70)),2);
                *puVar78 = (int)auVar120._8_8_;
              }
              *(undefined1 *)(IVar70 + *(int *)puVar11) = 1;
              goto LAB_0002d756;
            }
          }
          *(undefined1 *)(IVar70 + *(int *)puVar11) = 0;
        }
      }
LAB_0002d756:
      iVar64 = iVar64 + 1;
    } while (iVar64 < (int)IVar28);
    if (*(int *)(param_1 + iVar82) == 2) {
      if ((*(char *)(*(int *)(param_1 + iVar59) + *(int *)puVar63) == '\0') &&
         (*(char *)(param_1 + iVar57) == '\0')) {
        fVar87 = *(float *)(*(int *)(param_1 + iVar59) + *(int *)puVar8);
        if (5.0 < fVar87) {
          fVar87 = 5.0;
        }
        pfVar37 = (float *)(*(int *)(param_1 + iVar71) + iVar33);
        *pfVar37 = fVar87 + *pfVar37;
        iVar77 = *(int *)(param_1 + iVar59);
        goto LAB_0002d8ac;
      }
    }
    else {
      iVar59 = *(int *)puVar63;
      iVar77 = *(int *)(param_1 + iVar38);
      if ((*(char *)(iVar77 + iVar59) == '\0') && (*(char *)(param_1 + iVar39) == '\0')) {
        fVar87 = *(float *)(*(int *)puVar8 + iVar77);
        if (5.0 < fVar87) {
          fVar87 = 5.0;
        }
        *(float *)(iVar77 + iVar33) = fVar87 + *(float *)(iVar77 + iVar33);
        pfVar37 = (float *)(*(int *)(param_1 + iVar38) + *(int *)puVar8);
        *pfVar37 = *pfVar37 * 0.98;
        iVar59 = *(int *)puVar63;
      }
      iVar77 = *(int *)(param_1 + iVar40);
      if ((*(char *)(iVar77 + iVar59) == '\0') && (*(char *)(param_1 + iVar58) == '\0')) {
        fVar87 = *(float *)(*(int *)puVar8 + iVar77);
        if (5.0 < fVar87) {
          fVar87 = 5.0;
        }
        *(float *)(iVar77 + iVar33) = fVar87 + *(float *)(iVar77 + iVar33);
        iVar77 = *(int *)(param_1 + iVar40);
LAB_0002d8ac:
        *(float *)(iVar77 + *(int *)puVar8) = *(float *)(iVar77 + *(int *)puVar8) * 0.98;
      }
    }
    auVar105 = (undefined1  [16])0x0;
    local_101c = 0;
    uStack_1014 = 0;
    local_102c = 0;
    local_1024 = 0;
    IVar69 = *(ID *)(param_1 + iVar29);
    uVar134 = 0x10;
    IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_102c,
                           auStack_1e4,0x10);
    if (IVar28 != 0) {
      auVar103._8_8_ = 0x40a0000040a00000;
      auVar103._0_8_ = 0x4014000000000000;
      auVar115._8_8_ = auVar114._8_8_;
      auVar115._0_8_ = 0x3fef5c28f5c28f5c;
      iVar29 = *(int *)local_1024;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_1024 != iVar29) {
            _objc_enumerationMutation(IVar69);
          }
          iVar77 = *(int *)(local_102c._4_4_ + uVar83 * 4);
          if (*(char *)(iVar77 + *(int *)puVar63) == '\0') {
            dVar130 = auVar103._0_8_;
            if (*(float *)(*(int *)puVar8 + iVar77) <= auVar103._8_4_) {
              dVar130 = (double)*(float *)(*(int *)puVar8 + iVar77);
            }
            *(float *)(iVar33 + iVar77) = (float)(dVar130 + (double)*(float *)(iVar33 + iVar77));
            *(float *)(iVar77 + *(int *)puVar8) =
                 (float)((double)*(float *)(iVar77 + *(int *)puVar8) * auVar115._0_8_);
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar28);
        uVar134 = 0x10;
        IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_102c,
                               auStack_1e4,0x10);
      } while (IVar28 != 0);
    }
  }
  iVar77 = noCandy;
  iVar29 = candy;
  if (*(char *)(param_1 + noCandy) == '\0') {
    _objc_msgSend(*(ID *)(param_1 + candy),"update:",in_r2,param_1,uVar134);
    IVar28 = _objc_msgSend(*(ID *)(param_1 + boxGaps),"isHoldingCandy");
    if (IVar28 == 0) {
      auVar120._8_8_ =
           FloatVectorMult(CONCAT44(extraout_s1_06,*(undefined4 *)(ropePhysicsSpeed + param_1)),
                           uVar128,2,0x20);
      _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar29) + *(int *)PTR_matPoint_00320ad8),"update:",
                    (int)auVar120._8_8_,param_1,uVar134);
    }
  }
  iVar29 = candyL;
  if (*(int *)(param_1 + iVar82) != 2) {
    _objc_msgSend(*(ID *)(param_1 + candyL),"update:",in_r2,param_1,uVar134);
    puVar26 = PTR_matPoint_00320ad8;
    auVar104._8_8_ = auVar103._8_8_;
    auVar104._0_8_ = uVar128;
    puVar31 = (undefined4 *)(ropePhysicsSpeed + param_1);
    auVar120._8_8_ = FloatVectorMult(CONCAT44(extraout_s1_07,*puVar31),uVar128,2,0x20);
    _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar29) + *(int *)PTR_matPoint_00320ad8),"update:",
                  (int)auVar120._8_8_);
    iVar59 = candyR;
    _objc_msgSend(*(ID *)(param_1 + candyR),"update:",in_r2);
    auVar120._8_8_ = FloatVectorMult(CONCAT44(extraout_s1_08,*puVar31),auVar104._0_8_,2,0x20);
    _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar59) + *(int *)puVar26),"update:",
                  (int)auVar120._8_8_);
    if (*(int *)(param_1 + iVar82) == 1) {
      iVar71 = 0x1e;
      do {
        FUN_0008e634(*(undefined4 *)(*(int *)(param_1 + iVar29) + *(int *)puVar26));
        FUN_0008e634(*(undefined4 *)(*(int *)(param_1 + iVar59) + *(int *)puVar26));
        iVar71 = iVar71 + -1;
      } while (iVar71 != 0);
    }
    iVar71 = partsDist;
    if (0.0 < *(float *)(partsDist + param_1)) {
      if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
        puVar31 = &DAT_0002d368;
        if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
          puVar31 = &DAT_0002d36c;
        }
        uVar135 = *puVar31;
      }
      else {
        uVar135 = 0x44480000;
      }
      iVar38 = FUN_0008297c((float *)(partsDist + param_1),0,uVar135);
      if (iVar38 == 1) {
        _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x4b);
        *(undefined4 *)(param_1 + iVar82) = 2;
        iVar38 = noCandyL;
        *(undefined1 *)(param_1 + iVar77) = 0;
        *(undefined1 *)(param_1 + iVar38) = 1;
        puVar7 = PTR_DAT_00320cc8;
        *(undefined1 *)(param_1 + noCandyR) = 1;
        IVar28 = _objc_msgSend((ID)&objc::class_t::Preferences,"getIntForKey:",*(undefined4 *)puVar7
                              );
        _objc_msgSend((ID)&objc::class_t::Preferences,"setInt:forKey:",IVar28 + 1,
                      *(undefined4 *)puVar7);
        if (IVar28 + 1 == 100) {
          IVar28 = _objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:","SPUsingMode");
          IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                                 &cf__RomanticSoul_,IVar28);
          _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",&cf_1432722351
                        ,IVar28);
        }
        iVar38 = ghosts;
        local_104c = auVar105._0_8_;
        local_1044 = auVar105._8_8_;
        IVar28 = *(ID *)(param_1 + ghosts);
        uVar135 = 0x10;
        local_103c = local_104c;
        uStack_1034 = local_1044;
        local_17c0 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_104c,
                                   auStack_224,0x10);
        iVar57 = candyBubbleR;
        iVar40 = candyBubbleL;
        if (local_17c0 == 0) {
          local_17b4 = 0;
          local_17b8 = (undefined4 *)0x0;
        }
        else {
          iVar39 = *(int *)local_1044;
          local_17b4 = 0;
          local_17b8 = (undefined4 *)0x0;
          do {
            uVar83 = 0;
            do {
              if (*(int *)local_1044 != iVar39) {
                _objc_enumerationMutation(IVar28);
              }
              IVar69 = *(ID *)(local_104c._4_4_ + uVar83 * 4);
              if ((*(int *)(param_1 + iVar40) != 0) &&
                 (IVar32 = _objc_msgSend(IVar69,"bubble"), IVar32 == *(ID *)(param_1 + iVar40))) {
                local_17b8 = (undefined4 *)0x1;
              }
              if ((*(int *)(param_1 + iVar57) != 0) &&
                 (IVar69 = _objc_msgSend(IVar69,"bubble"), IVar69 == *(ID *)(param_1 + iVar57))) {
                local_17b4 = 1;
              }
              uVar83 = uVar83 + 1;
            } while (uVar83 < local_17c0);
            uVar135 = 0x10;
            local_17c0 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",
                                       &local_104c,auStack_224,0x10);
          } while (local_17c0 != 0);
        }
        iVar57 = candyBubbleR;
        iVar40 = candyBubbleL;
        iVar39 = *(int *)(param_1 + candyBubbleL);
        if (iVar39 == 0) {
LAB_0002dece:
          iVar58 = *(int *)(param_1 + candyBubbleR);
          uVar83 = param_1;
          if (iVar58 != 0) {
            uVar83 = local_17b4;
          }
          if (iVar58 == 0 || (uVar83 & 0xff) == 0) {
            if (iVar39 != 0 || iVar58 != 0) {
              if (iVar39 != 0) {
                iVar58 = iVar39;
              }
              *(int *)(param_1 + candyBubble) = iVar58;
              _objc_msgSend(*(ID *)(param_1 + candy),"setBubble:",iVar58,iVar58,uVar135);
              local_106c = auVar105._0_8_;
              local_1064 = auVar105._8_8_;
              IVar28 = *(ID *)(param_1 + iVar38);
              uVar135 = 0x10;
              local_105c = local_106c;
              uStack_1054 = local_1064;
              local_17b8 = (undefined4 *)
                           _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",
                                         &local_106c,auStack_264,0x10);
              if (local_17b8 != (undefined4 *)0x0) {
                iVar38 = *(int *)local_1064;
                do {
                  uVar83 = 0;
                  do {
                    if (*(int *)local_1064 != iVar38) {
                      _objc_enumerationMutation(IVar28);
                    }
                    IVar69 = *(ID *)(local_106c._4_4_ + uVar83 * 4);
                    if ((*(int *)(param_1 + iVar40) != 0) &&
                       (IVar32 = _objc_msgSend(IVar69,"bubble"), IVar32 == *(ID *)(param_1 + iVar40)
                       )) {
                      _objc_msgSend(IVar69,"setCyclingEnabled:",1);
                      _objc_msgSend(IVar69,"resetToState:",1);
                    }
                    if ((*(int *)(param_1 + iVar57) != 0) &&
                       (IVar32 = _objc_msgSend(IVar69,"bubble"), IVar32 == *(ID *)(param_1 + iVar57)
                       )) {
                      _objc_msgSend(IVar69,"setCyclingEnabled:",1);
                      _objc_msgSend(IVar69,"resetToState:",1);
                    }
                    uVar83 = uVar83 + 1;
                  } while (uVar83 < local_17b8);
                  uVar135 = 0x10;
                  local_17b8 = (undefined4 *)
                               _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",
                                             &local_106c,auStack_264,0x10);
                } while (local_17b8 != (undefined4 *)0x0);
              }
            }
          }
          else {
            *(int *)(param_1 + candyBubble) = iVar58;
            _objc_msgSend(*(ID *)(param_1 + candy),"setBubble:",iVar58,iVar58,uVar135);
          }
        }
        else {
          puVar31 = (undefined4 *)0x0;
          if (*(int *)(param_1 + candyBubbleR) == 0) {
LAB_0002de92:
            if (iVar39 != 0) {
              puVar31 = local_17b8;
            }
            if (iVar39 == 0 || puVar31 == (undefined4 *)0x0) goto LAB_0002dece;
            *(int *)(param_1 + candyBubble) = iVar39;
            _objc_msgSend(*(ID *)(param_1 + candy),"setBubble:",iVar39,param_1,uVar135);
          }
          else {
            puVar31 = local_17b8;
            if (local_17b8 != (undefined4 *)0x0) {
              puVar31 = (undefined4 *)local_17b4;
            }
            if (local_17b8 == (undefined4 *)0x0 || puVar31 == (undefined4 *)0x0) goto LAB_0002de92;
            *(int *)(param_1 + candyBubble) = iVar39;
            _objc_msgSend(*(ID *)(param_1 + candy),"setBubble:",iVar39,&candy,uVar135);
            *(undefined1 *)(param_1 + shouldRestoreSecondGhost) = 1;
          }
        }
        iVar38 = candy;
        if (*(int *)(param_1 + candy) != 0) {
          *(undefined4 *)(*(int *)(param_1 + candy) + *(int *)PTR_lastRotateDelta_00320ad4) = 0;
        }
        if (*(int *)(param_1 + iVar29) != 0) {
          *(undefined4 *)(*(int *)(param_1 + iVar29) + *(int *)PTR_lastRotateDelta_00320ad4) = 0;
        }
        if (*(int *)(param_1 + iVar59) != 0) {
          *(undefined4 *)(*(int *)(param_1 + iVar59) + *(int *)PTR_lastRotateDelta_00320ad4) = 0;
        }
        *(undefined4 *)(*(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar26) + *(int *)puVar25) =
             *(undefined4 *)
              (*(int *)(*(int *)(param_1 + iVar29) + *(int *)puVar26) + *(int *)puVar25);
        *(undefined4 *)
         (*(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar26) + *(int *)puVar25 + 4) =
             *(undefined4 *)
              (*(int *)(*(int *)(param_1 + iVar29) + *(int *)puVar26) + *(int *)puVar25 + 4);
        iVar57 = *(int *)PTR_x_00320964;
        *(undefined4 *)(*(int *)(param_1 + iVar38) + iVar57) =
             *(undefined4 *)
              (*(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar26) + *(int *)puVar25);
        uVar88 = *(undefined4 *)
                  (*(int *)(*(int *)(param_1 + iVar38) + *(int *)puVar26) + *(int *)puVar25 + 4);
        iVar39 = *(int *)PTR_y_00320968;
        *(undefined4 *)(*(int *)(param_1 + iVar38) + iVar39) = uVar88;
        FUN_000b9f54(uVar88,*(undefined4 *)(param_1 + iVar38));
        iVar58 = *(int *)puVar26;
        iVar34 = *(int *)(*(int *)(param_1 + iVar29) + iVar58);
        iVar40 = *(int *)PTR_prevPos_00320b44;
        iVar33 = *(int *)(*(int *)(param_1 + iVar59) + iVar58);
        iVar65 = *(int *)puVar25;
        uVar85 = *(undefined4 *)(iVar33 + iVar40 + 4);
        iVar58 = *(int *)(*(int *)(param_1 + iVar38) + iVar58);
        uVar81 = *(undefined4 *)(iVar33 + iVar65 + 4);
        uVar73 = *(undefined4 *)(iVar34 + iVar65 + 4);
        uVar129 = FloatVectorSub(CONCAT44(*(undefined4 *)(iVar33 + iVar65),
                                          *(undefined4 *)(iVar33 + iVar65)),
                                 CONCAT44(*(undefined4 *)(iVar33 + iVar40),
                                          *(undefined4 *)(iVar33 + iVar40)),2,0x20);
        uVar88 = *(undefined4 *)(iVar34 + iVar40 + 4);
        auVar120._8_8_ =
             FloatVectorSub(CONCAT44(*(undefined4 *)(iVar34 + iVar65),
                                     *(undefined4 *)(iVar34 + iVar65)),
                            CONCAT44(*(undefined4 *)(iVar34 + iVar40),
                                     *(undefined4 *)(iVar34 + iVar40)),2,0x20);
        uVar134 = *(undefined4 *)(iVar58 + iVar65);
        uVar98 = FloatVectorSub(CONCAT44(uVar81,uVar81),CONCAT44(uVar85,uVar85),2,0x20);
        uVar131 = FloatVectorSub(CONCAT44(uVar73,uVar73),CONCAT44(uVar88,uVar88),2,0x20);
        auVar120._8_8_ = FloatVectorAdd(auVar120._8_8_,uVar129,2);
        uVar88 = *(undefined4 *)(iVar65 + iVar58 + 4);
        uVar129 = FloatVectorAdd(uVar131,uVar98,2);
        auVar120._8_8_ = FloatVectorMult(auVar120._8_8_,0x3f0000003f000000,2,0x20);
        uVar131 = FloatVectorMult(uVar129,0x3f0000003f000000,2,0x20);
        uVar129 = FloatVectorSub(CONCAT44(uVar134,uVar134),auVar120._8_8_,2,0x20);
        auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar88,uVar88),uVar131,2,0x20);
        *(undefined4 *)(iVar40 + iVar58) = (int)uVar129;
        ((undefined4 *)(iVar40 + iVar58))[1] = (int)auVar120._8_8_;
        IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar72),"count",(int)auVar120._8_8_,uVar88,uVar134,
                               uVar135);
        puVar11 = PTR_rope_00320ba8;
        puVar10 = PTR_parts_00320b3c;
        puVar9 = PTR_tail_00320b2c;
        puVar8 = PTR_initialCandleAngle_00320b24;
        puVar63 = PTR_cut_00320b14;
        puVar7 = PTR_chosenOne_00320b10;
        if (0 < (int)IVar28) {
          IVar69 = 0;
          do {
            IVar32 = _objc_msgSend(*(ID *)(param_1 + iVar72),"objectAtIndex:",IVar69);
            iVar40 = *(int *)(IVar32 + *(int *)puVar11);
            if ((iVar40 != 0) &&
               (iVar58 = *(int *)(iVar40 + *(int *)puVar63),
               IVar32 = _objc_msgSend(*(ID *)(iVar40 + *(int *)puVar10),"count"),
               iVar58 != IVar32 - 3)) {
              if ((*(int *)(iVar40 + *(int *)puVar9) ==
                   *(int *)(*(int *)(param_1 + iVar29) + *(int *)puVar26)) ||
                 (*(int *)(iVar40 + *(int *)puVar9) ==
                  *(int *)(*(int *)(param_1 + iVar59) + *(int *)puVar26))) {
                IVar70 = *(ID *)(iVar40 + *(int *)puVar10);
                IVar32 = _objc_msgSend(IVar70,"count");
                IVar32 = _objc_msgSend(IVar70,"objectAtIndex:",IVar32 - 2);
                IVar70 = _objc_msgSend(*(ID *)(iVar40 + *(int *)puVar9),"restLengthFor:");
                auVar120._8_8_ = FPToFixed(CONCAT44(IVar70,IVar70),0,0,3,0x20);
                auVar120._8_8_ = FixedToFP(auVar120._8_8_,0,0,0,0x20);
                _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar38) + *(int *)puVar26),
                              "addConstraint:withRestLength:ofType:",IVar32,(int)auVar120._8_8_,0);
                *(undefined4 *)(iVar40 + *(int *)puVar9) =
                     *(undefined4 *)(*(int *)(param_1 + iVar38) + *(int *)puVar26);
                IVar70 = *(ID *)(iVar40 + *(int *)puVar10);
                uVar135 = *(undefined4 *)(*(int *)(param_1 + iVar38) + *(int *)puVar26);
                IVar32 = _objc_msgSend(IVar70,"count");
                _objc_msgSend(IVar70,"setObject:At:",uVar135,IVar32 - 1);
                *(undefined4 *)(iVar40 + *(int *)puVar8) = 0;
                *(undefined1 *)(iVar40 + *(int *)puVar7) = 0;
              }
            }
            IVar69 = IVar69 + 1;
          } while (IVar28 != IVar69);
        }
        IVar28 = _objc_msgSend((ID)&objc::class_t::Animation,"createWithResID:",0xe0);
        _objc_msgSend(IVar28,"doRestoreCutTransparency");
        puVar63 = PTR_anchor_00320948;
        puVar7 = PTR_DAT_00320938;
        *(undefined4 *)(IVar28 + iVar57) = *(undefined4 *)(*(int *)(param_1 + iVar38) + iVar57);
        uVar135 = *(undefined4 *)puVar7;
        uVar88 = *(undefined4 *)(*(int *)(param_1 + iVar38) + iVar39);
        *(undefined4 *)(IVar28 + iVar39) = uVar88;
        *(char *)(IVar28 + *(int *)puVar63) = (char)uVar135;
        IVar69 = _objc_msgSend(IVar28,"addAnimationDelay:Loop:First:Last:",uVar88,0x3d4ccccd,0,0,4);
        IVar69 = _objc_msgSend(IVar28,"getTimeline:",IVar69);
        iVar38 = aniPool;
        _objc_msgSend(IVar69,"setDelegate:",*(undefined4 *)(param_1 + aniPool));
        _objc_msgSend(IVar28,"playTimeline:",0);
        _objc_msgSend(*(ID *)(param_1 + iVar38),"addChild:",IVar28);
      }
      else {
        _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar29) + *(int *)puVar26),
                      "changeRestLengthTo:For:",*(undefined4 *)(param_1 + iVar71),
                      *(undefined4 *)(*(int *)(param_1 + iVar59) + *(int *)puVar26));
        _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar59) + *(int *)puVar26),
                      "changeRestLengthTo:For:",*(undefined4 *)(param_1 + iVar71),
                      *(undefined4 *)(*(int *)(param_1 + iVar29) + *(int *)puVar26));
      }
    }
    if ((((*(char *)(param_1 + noCandyL) == '\0') && (*(char *)(param_1 + noCandyR) == '\0')) &&
        (iVar38 = FUN_000f5720(*(undefined4 *)(param_1 + iVar29),*(undefined4 *)(param_1 + iVar59)),
        iVar38 == 1)) && (*(int *)(param_1 + iVar82) == 0)) {
      *(undefined4 *)(param_1 + iVar82) = 1;
      iVar57 = *(int *)puVar25;
      iVar38 = *(int *)(*(int *)(param_1 + iVar59) + *(int *)puVar26);
      iVar40 = *(int *)(*(int *)(param_1 + iVar29) + *(int *)puVar26);
      uVar135 = FUN_0007b54c(*(undefined4 *)(iVar40 + iVar57),*(undefined4 *)(iVar40 + iVar57 + 4),
                             *(undefined4 *)(iVar38 + iVar57),*(undefined4 *)(iVar38 + iVar57 + 4));
      *(undefined4 *)(param_1 + iVar71) = uVar135;
      _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar29) + *(int *)puVar26),
                    "addConstraint:withRestLength:ofType:",
                    *(undefined4 *)(*(int *)(param_1 + iVar59) + *(int *)puVar26),uVar135,1);
      _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar59) + *(int *)puVar26),
                    "addConstraint:withRestLength:ofType:",
                    *(undefined4 *)(*(int *)(param_1 + iVar29) + *(int *)puVar26),
                    *(undefined4 *)(param_1 + iVar71),1);
    }
  }
  iVar29 = lightBulbs;
  local_108c = auVar105._0_8_;
  local_1084 = auVar105._8_8_;
  IVar28 = *(ID *)(param_1 + lightBulbs);
  auVar124 = auVar105;
  local_107c = local_108c;
  uStack_1074 = local_1084;
  local_17b4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_108c,
                             auStack_2a4,0x10);
  puVar26 = PTR_matPoint_00320ad8;
  if (local_17b4 != 0) {
    iVar59 = *(int *)local_1084;
    puVar31 = (undefined4 *)(ropePhysicsSpeed + param_1);
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_1084 != iVar59) {
          _objc_enumerationMutation(IVar28,iVar59,in_r2);
        }
        IVar69 = *(ID *)(local_108c._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar69,"update:",in_r2);
        auVar120._8_8_ = FloatVectorMult(CONCAT44(extraout_s1_09,*puVar31),uVar128,2,0x20);
        _objc_msgSend(*(ID *)(IVar69 + *(int *)puVar26),"update:",(int)auVar120._8_8_);
        iVar71 = 0x1e;
        do {
          FUN_0008e634(*(undefined4 *)(IVar69 + *(int *)puVar26));
          iVar71 = iVar71 + -1;
        } while (iVar71 != 0);
        uVar83 = uVar83 + 1;
      } while (uVar83 < local_17b4);
      local_17b4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_108c,
                                 auStack_2a4,0x10);
    } while (local_17b4 != 0);
  }
  iVar59 = target;
  _objc_msgSend(*(ID *)(param_1 + target),"update:",in_r2);
  iVar38 = targetex;
  _objc_msgSend(*(ID *)(param_1 + targetex),"update:",in_r2);
  fVar87 = isLitByLightBulb;
  iVar71 = nightLevel;
  if ((*(char *)(param_1 + nightLevel) != '\0') && (*(int *)(param_1 + activeSuperPower) == 0)) {
    *(undefined1 *)(param_1 + (int)isLitByLightBulb) = 0;
    local_10ac = auVar105._0_8_;
    local_10a4 = auVar105._8_8_;
    IVar28 = *(ID *)(param_1 + iVar29);
    local_109c = local_10ac;
    uStack_1094 = local_10a4;
    local_17f0 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_10ac,
                               auStack_2e4,0x10);
    iVar33 = noCandyR;
    iVar65 = noCandyL;
    iVar58 = candyR;
    iVar39 = candyL;
    iVar57 = candy;
    iVar40 = stars;
    puVar9 = PTR_litRadius_00320bcc;
    puVar8 = PTR_targetSock_00320ae0;
    puVar63 = PTR_matPoint_00320ad8;
    puVar7 = PTR_DAT_00320944;
    puVar26 = PTR_DAT_00320914;
    if (local_17f0 != 0) {
      auVar124._0_4_ = 0x43080000;
      iVar34 = *(int *)local_10a4;
      iVar35 = *(int *)PTR_y_00320968;
      iVar64 = *(int *)PTR_x_00320964;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_10a4 != iVar34) {
            _objc_enumerationMutation(IVar28);
          }
          iVar36 = *(int *)(local_10ac._4_4_ + uVar83 * 4);
          fVar41 = (float)FUN_0007b54c(*(undefined4 *)
                                        (*(int *)(iVar36 + *(int *)puVar63) + *(int *)puVar25),
                                       *(undefined4 *)
                                        (*(int *)(iVar36 + *(int *)puVar63) + *(int *)puVar25 + 4),
                                       *(undefined4 *)(*(int *)(param_1 + iVar59) + iVar64),
                                       *(undefined4 *)(*(int *)(param_1 + iVar59) + iVar35));
          pfVar37 = (float *)(*(int *)puVar9 + iVar36);
          fVar89 = *pfVar37;
          fVar42 = fVar41;
          if (fVar41 < fVar89) {
            pfVar37 = (float *)0x1;
            fVar42 = fVar87;
          }
          if (fVar41 < fVar89) {
            *(char *)(param_1 + (int)fVar42) = (char)pfVar37;
          }
          local_10cc = auVar105._0_8_;
          local_10c4 = auVar105._8_8_;
          IVar32 = *(ID *)(param_1 + iVar40);
          local_10bc = local_10cc;
          uStack_10b4 = local_10c4;
          IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_10cc,
                                 auStack_324,0x10);
          if (IVar69 != 0) {
            iVar67 = *(int *)local_10c4;
            do {
              uVar80 = 0;
              do {
                if (*(int *)local_10c4 != iVar67) {
                  _objc_enumerationMutation(IVar32);
                }
                IVar70 = *(ID *)(local_10cc._4_4_ + uVar80 * 4);
                fVar42 = (float)FUN_0007b54c(*(undefined4 *)
                                              (*(int *)(iVar36 + *(int *)puVar63) + *(int *)puVar25)
                                             ,*(undefined4 *)
                                               (*(int *)puVar25 + *(int *)(iVar36 + *(int *)puVar63)
                                               + 4),*(undefined4 *)(IVar70 + iVar64),
                                             *(undefined4 *)(IVar70 + iVar35));
                _objc_msgSend(IVar70,"setIsLitByLightBulb:",
                              (uint)(fVar42 < *(float *)(iVar36 + *(int *)puVar9)));
                uVar80 = uVar80 + 1;
              } while (uVar80 < IVar69);
              IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_10cc
                                     ,auStack_324,0x10);
            } while (IVar69 != 0);
          }
          iVar67 = *(int *)puVar8;
          if (*(int *)(iVar36 + iVar67) == 0) {
            uVar135 = auVar124._0_4_;
            if (*(int *)(param_1 + iVar82) == 2) {
              if ((*(char *)(param_1 + iVar77) == '\0') &&
                 (*(int *)(*(int *)(param_1 + iVar57) + iVar67) == 0)) {
                uVar134 = *(undefined4 *)(*(int *)(param_1 + iVar57) + *(int *)puVar63);
                uVar88 = *(undefined4 *)(iVar36 + *(int *)puVar63);
                if ((*puVar7 & *puVar26) == 0) {
                  bVar86 = *puVar7 == 0 && *puVar26 == 0;
                  goto LAB_0002e8dc;
                }
                goto LAB_0002e8e8;
              }
            }
            else {
              if ((*(char *)(param_1 + iVar65) == '\0') &&
                 (iVar43 = *(int *)(param_1 + iVar39), *(int *)(iVar43 + iVar67) == 0)) {
                if ((*puVar7 & *puVar26) == 0) {
                  puVar31 = &DAT_0002e81c;
                  if (*puVar7 != 0 || *puVar26 != 0) {
                    puVar31 = &DAT_0002e820;
                  }
                  uVar135 = *puVar31;
                }
                _objc_msgSend(param_1,"handleBallCollisionsC1:C2:delta:diameter:",
                              *(undefined4 *)(iVar36 + *(int *)puVar63),
                              *(undefined4 *)(iVar43 + *(int *)puVar63),in_r2,uVar135);
              }
              if ((*(char *)(param_1 + iVar33) == '\0') &&
                 (*(int *)(*(int *)(param_1 + iVar58) + *(int *)puVar8) == 0)) {
                uVar135 = auVar124._0_4_;
                uVar134 = *(undefined4 *)(*(int *)(param_1 + iVar39) + *(int *)puVar63);
                uVar88 = *(undefined4 *)(iVar36 + *(int *)puVar63);
                if ((*puVar7 & *puVar26) == 0) {
                  bVar86 = *puVar7 == 0 && *puVar26 == 0;
LAB_0002e8dc:
                  puVar31 = &DAT_0002e81c;
                  if (!bVar86) {
                    puVar31 = &DAT_0002e820;
                  }
                  uVar135 = *puVar31;
                }
LAB_0002e8e8:
                _objc_msgSend(param_1,"handleBallCollisionsC1:C2:delta:diameter:",uVar88,uVar134,
                              in_r2,uVar135);
              }
            }
            local_10ec = auVar105._0_8_;
            local_10e4 = auVar105._8_8_;
            IVar32 = *(ID *)(param_1 + iVar29);
            local_10dc = local_10ec;
            uStack_10d4 = local_10e4;
            IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_10ec,
                                   auStack_364,0x10);
            if (IVar69 != 0) {
              iVar67 = *(int *)local_10e4;
              do {
                uVar80 = 0;
                do {
                  if (*(int *)local_10e4 != iVar67) {
                    _objc_enumerationMutation(IVar32);
                  }
                  iVar43 = *(int *)(local_10ec._4_4_ + uVar80 * 4);
                  if ((iVar36 != iVar43) && (*(int *)(iVar43 + *(int *)puVar8) == 0)) {
                    uVar135 = auVar124._0_4_;
                    if ((*puVar7 & *puVar26) == 0) {
                      puVar31 = &DAT_0002e81c;
                      if (*puVar7 != 0 || *puVar26 != 0) {
                        puVar31 = &DAT_0002e820;
                      }
                      uVar135 = *puVar31;
                    }
                    _objc_msgSend(param_1,"handleBallCollisionsC1:C2:delta:diameter:",
                                  *(undefined4 *)(iVar36 + *(int *)puVar63),
                                  *(undefined4 *)(iVar43 + *(int *)puVar63),in_r2,uVar135);
                  }
                  uVar80 = uVar80 + 1;
                } while (uVar80 < IVar69);
                IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",
                                       &local_10ec,auStack_364,0x10);
              } while (IVar69 != 0);
            }
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < local_17f0);
        local_17f0 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_10ac,
                                   auStack_2e4,0x10);
      } while (local_17f0 != 0);
    }
  }
  iVar40 = stars;
  if ((*(int *)(*(int *)(param_1 + iVar68) + *(int *)PTR_type_00320b38) != 0) ||
     (*(char *)(param_1 + ignoreTouches) == '\0')) {
    local_110c = auVar105._0_8_;
    local_1104 = auVar105._8_8_;
    IVar28 = *(ID *)(param_1 + stars);
    uVar135 = 0x10;
    local_10fc = local_110c;
    uStack_10f4 = local_1104;
    local_180c = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_110c,
                               auStack_3a4,0x10);
    iVar64 = activeSuperPower;
    iVar35 = noCandyR;
    iVar34 = noCandyL;
    iVar33 = candyR;
    iVar65 = candyL;
    iVar58 = candy;
    iVar39 = isCandyInLantern;
    iVar57 = powerUpCandyMagnetActivate;
    puVar11 = PTR_timeout_00320ca0;
    puVar10 = PTR_time_00320c98;
    puVar9 = PTR_isMagnetForCandy_00320c94;
    puVar8 = PTR_pos_00320bf4;
    puVar63 = PTR_mover_00320b64;
    puVar7 = PTR_DAT_00320944;
    puVar26 = PTR_DAT_00320914;
    if (local_180c != 0) {
      auVar124._0_8_ = 0x4079000000000000;
      iVar36 = *(int *)local_1104;
      iVar67 = *(int *)PTR_y_00320968;
      iVar43 = *(int *)PTR_x_00320964;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_1104 != iVar36) {
            _objc_enumerationMutation(IVar28);
          }
          IVar32 = *(ID *)(local_110c._4_4_ + uVar83 * 4);
          _objc_msgSend(IVar32,"update:",in_r2,uVar83,uVar135);
          IVar69 = _objc_msgSend((ID)&_OBJC_CLASS___NSMutableArray,"create");
          if (*(char *)(param_1 + iVar77) == '\0') {
            iVar66 = *(int *)(param_1 + iVar58);
LAB_0002ec50:
            _objc_msgSend(IVar69,"addObject:",iVar66);
          }
          else if (*(int *)(param_1 + iVar82) != 2) {
            if (*(int *)(param_1 + iVar65) != 0) {
              _objc_msgSend(IVar69,"addObject:");
            }
            iVar66 = *(int *)(param_1 + iVar33);
            if (iVar66 != 0) goto LAB_0002ec50;
          }
          if (((*(char *)(param_1 + iVar57) != '\0') && (*(char *)(IVar32 + *(int *)puVar9) == '\0')
              ) && (*(char *)(param_1 + iVar39) == '\0')) {
            local_112c = auVar105._0_8_;
            local_1124 = auVar105._8_8_;
            uVar135 = 0x10;
            local_111c = local_112c;
            uStack_1114 = local_1124;
            local_17bc = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",
                                       &local_112c,auStack_3e4,0x10);
            if (local_17bc != 0) {
              iVar66 = *(int *)local_1124;
              auVar120._8_8_ = extraout_d0;
              uVar129 = extraout_d1;
              uVar131 = extraout_d2;
              uVar98 = extraout_d3;
              do {
                uVar80 = 0;
                do {
                  uVar73 = (undefined4)((ulonglong)uVar98 >> 0x20);
                  uVar134 = (undefined4)((ulonglong)uVar129 >> 0x20);
                  uVar88 = (undefined4)((ulonglong)uVar131 >> 0x20);
                  uVar135 = (undefined4)((ulonglong)auVar120._8_8_ >> 0x20);
                  if (*(int *)local_1124 != iVar66) {
                    _objc_enumerationMutation(IVar69);
                    uVar135 = extraout_s1_10;
                    uVar88 = extraout_s5_00;
                    uVar134 = extraout_s3_04;
                    uVar73 = extraout_s7_00;
                  }
                  iVar79 = *(int *)(local_112c._4_4_ + uVar80 * 4);
                  uVar131 = CONCAT44(uVar88,*(undefined4 *)(iVar67 + iVar79));
                  uVar129 = CONCAT44(uVar134,*(undefined4 *)(iVar43 + IVar32));
                  auVar120._8_8_ =
                       FloatVectorSub(uVar131,CONCAT44(uVar135,*(undefined4 *)(iVar67 + IVar32)),2,
                                      0x20);
                  bVar1 = *puVar26;
                  uVar98 = CONCAT44(uVar73,*(undefined4 *)(iVar43 + iVar79));
                  auVar120._8_8_ = FloatVectorMult(auVar120._8_8_,auVar120._8_8_,2,0x20);
                  uVar132 = FloatVectorSub(uVar98,uVar129,2,0x20);
                  bVar2 = *puVar7;
                  uVar132 = FloatVectorMult(uVar132,uVar132,2,0x20);
                  uVar132 = FloatVectorAdd(uVar132,auVar120._8_8_,2);
                  auVar120._8_8_ = CONCAT44((int)((ulonglong)uVar132 >> 0x20),SQRT((float)uVar132));
                  dVar130 = 340.0;
                  if ((bVar2 & bVar1) == 0) {
                    pdVar44 = (double *)&DAT_0002e838;
                    if (bVar2 != 0 || bVar1 != 0) {
                      pdVar44 = (double *)&DAT_0002e840;
                    }
                    dVar130 = *pdVar44;
                  }
                  if ((double)SQRT((float)uVar132) < dVar130) {
                    iVar74 = *(int *)(IVar32 + *(int *)puVar63);
                    IVar70 = _objc_msgSend((ID)&objc::class_t::StarsMagnitMover,"alloc");
                    if (iVar74 == 0) {
                      uVar135 = *(undefined4 *)(iVar67 + IVar32);
                      IVar70 = _objc_msgSend(IVar70,"initWithCandy:Pos:Speed:",uVar135,iVar79,
                                             *(undefined4 *)(iVar43 + IVar32),uVar135,500);
                      *(ID *)(IVar32 + *(int *)puVar63) = IVar70;
                      auVar120._8_8_ = extraout_d0_01;
                      uVar129 = extraout_d1_01;
                      uVar131 = extraout_d2_01;
                      uVar98 = extraout_d3_01;
                    }
                    else {
                      iVar74 = *(int *)puVar8;
                      IVar70 = _objc_msgSend(IVar70,"initWithCandy:Pos:Speed:",iVar79,
                                             *(undefined4 *)
                                              (*(int *)(IVar32 + *(int *)puVar63) + iVar74),
                                             *(undefined4 *)
                                              (*(int *)(IVar32 + *(int *)puVar63) + iVar74 + 4),500)
                      ;
                      _objc_msgSend(*(ID *)(IVar32 + *(int *)puVar63),"release");
                      *(ID *)(IVar32 + *(int *)puVar63) = IVar70;
                      auVar120._8_8_ = extraout_d0_00;
                      uVar129 = extraout_d1_00;
                      uVar131 = extraout_d2_00;
                      uVar98 = extraout_d3_00;
                    }
                    *(undefined1 *)(IVar32 + *(int *)puVar9) = 1;
                  }
                  uVar80 = uVar80 + 1;
                } while (uVar80 < local_17bc);
                uVar135 = 0x10;
                local_17bc = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",
                                           &local_112c,auStack_3e4,0x10);
                auVar120._8_8_ = extraout_d0_02;
                uVar129 = extraout_d1_02;
                uVar131 = extraout_d2_02;
                uVar98 = extraout_d3_02;
              } while (local_17bc != 0);
            }
          }
          if ((0.0 < *(float *)(*(int *)puVar11 + IVar32)) &&
             (*(float *)(*(int *)puVar10 + IVar32) == 0.0)) {
            IVar28 = _objc_msgSend(IVar32,"getTimeline:",1,param_1,uVar135);
            iVar57 = aniPool;
            _objc_msgSend(IVar28,"setDelegate:",*(undefined4 *)(param_1 + aniPool));
            _objc_msgSend(*(ID *)(param_1 + iVar57),"addChild:",IVar32);
            _objc_msgSend(*(ID *)(param_1 + iVar40),"removeObject:",IVar32);
            _objc_msgSend(param_1,"removeObjectFromTransporters:",IVar32);
            _objc_msgSend(*(ID *)(IVar32 + *(int *)PTR_timedAnim_00320c9c),"playTimeline:",1);
            _objc_msgSend(IVar32,"playTimeline:",1);
            goto LAB_0002f1da;
          }
          if (*(int *)(param_1 + iVar82) == 2) {
            iVar66 = FUN_000f5720(*(undefined4 *)(param_1 + iVar58),IVar32);
            if (iVar66 == 1) {
              bVar86 = *(char *)(param_1 + iVar77) != '\x01';
            }
            else {
LAB_0002ee84:
              bVar86 = false;
            }
          }
          else {
            iVar66 = FUN_000f5720(*(undefined4 *)(param_1 + iVar65),IVar32);
            if ((iVar66 == 1) && (*(char *)(param_1 + iVar34) == '\0')) {
              bVar86 = true;
            }
            else {
              iVar66 = FUN_000f5720(*(undefined4 *)(param_1 + iVar33),IVar32);
              if (iVar66 != 1) goto LAB_0002ee84;
              bVar86 = *(char *)(param_1 + iVar35) == '\0';
            }
          }
          if ((((*(char *)(param_1 + iVar71) != '\0') &&
               (IVar70 = _objc_msgSend(IVar32,"isLitByLightBulb"), IVar70 == 0)) &&
              (*(char *)(param_1 + iVar71) != '\0')) && (*(int *)(param_1 + iVar64) == 0)) {
            bVar86 = false;
          }
          IVar69 = _objc_msgSend(IVar69,"count");
          if (((IVar69 == 0) && (*(char *)(IVar32 + *(int *)puVar9) != '\0')) &&
             ((iVar66 = *(int *)(IVar32 + *(int *)puVar63), iVar66 != 0 &&
              (*(ID *)(param_1 + iVar58) != 0)))) {
            iVar79 = *(int *)puVar8;
            _objc_msgSend_stret((undefined *)&uStack_1134,*(ID *)(param_1 + iVar58),"position");
            uVar88 = *(undefined4 *)(iVar66 + iVar79);
            uVar134 = *(undefined4 *)(iVar66 + iVar79 + 4);
            auVar120._8_8_ =
                 FloatVectorSub(CONCAT44(uVar88,uVar88),CONCAT44(extraout_s1_11,uStack_1134),2,0x20)
            ;
            uVar129 = FloatVectorSub(CONCAT44(uVar134,uVar134),CONCAT44(extraout_s3_05,local_1130),2
                                     ,0x20);
            fVar87 = (float)FUN_0007b4b4((int)auVar120._8_8_,(int)uVar129);
            dVar130 = auVar124._0_8_;
            bVar1 = *puVar7;
            bVar2 = *puVar26;
            if ((bVar1 & bVar2) == 0) {
              pdVar44 = (double *)&DAT_0002e848;
              if (bVar1 != 0 || bVar2 != 0) {
                pdVar44 = (double *)&DAT_0002e850;
              }
              dVar130 = *pdVar44;
            }
            if ((double)fVar87 < dVar130 || bVar86) goto LAB_0002ef94;
          }
          else if (bVar86) {
LAB_0002ef94:
            _objc_msgSend(*(ID *)(param_1 + candyBlink),"playTimeline:",1);
            iVar39 = starsCollected;
            iVar57 = *(int *)(param_1 + starsCollected);
            *(int *)(param_1 + starsCollected) = iVar57 + 1;
            _objc_msgSend(*(ID *)(hudStar + param_1 + iVar57 * 4),"playTimeline:",0);
            IVar28 = _objc_msgSend((ID)&objc::class_t::Animation,"createWithResID:",0xd0);
            _objc_msgSend(IVar28,"doRestoreCutTransparency");
            *(undefined4 *)(IVar28 + iVar43) = *(undefined4 *)(iVar43 + IVar32);
            uVar135 = *(undefined4 *)(iVar67 + IVar32);
            *(undefined4 *)(IVar28 + iVar67) = uVar135;
            *(char *)(IVar28 + *(int *)PTR_anchor_00320948) = (char)*(undefined4 *)PTR_DAT_00320938;
            IVar69 = _objc_msgSend(IVar28,"addAnimationDelay:Loop:First:Last:",uVar135,0x3d4ccccd,0,
                                   0,0xc);
            IVar69 = _objc_msgSend(IVar28,"getTimeline:",IVar69);
            iVar57 = aniPool;
            _objc_msgSend(IVar69,"setDelegate:",*(undefined4 *)(param_1 + aniPool));
            _objc_msgSend(IVar28,"playTimeline:",0);
            _objc_msgSend(*(ID *)(param_1 + iVar57),"addChild:",IVar28);
            _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",
                          *(int *)(param_1 + iVar39) + 0x3b);
            IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar59),"getCurrentTimelineIndex");
            if (IVar28 == 0) {
              _objc_msgSend(*(ID *)(param_1 + iVar59),"playTimeline:",3);
            }
            _objc_msgSend(*(ID *)(param_1 + iVar40),"removeObject:",IVar32);
            _objc_msgSend(param_1,"removeObjectFromTransporters:",IVar32);
            goto LAB_0002f1da;
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < local_180c);
        uVar135 = 0x10;
        local_180c = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_110c,
                                   auStack_3a4,0x10);
      } while (local_180c != 0);
    }
  }
LAB_0002f1da:
  iVar40 = bubbles;
  local_1154 = auVar105._0_8_;
  local_114c = auVar105._8_8_;
  IVar28 = *(ID *)(param_1 + bubbles);
  auVar107 = auVar105;
  local_1144 = local_1154;
  uStack_113c = local_114c;
  local_1854 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1154,
                             auStack_424,0x10);
  iVar67 = noCandyR;
  iVar36 = noCandyL;
  iVar64 = candyBubbleR;
  iVar35 = candyBubbleL;
  iVar34 = candyBubble;
  iVar33 = candyR;
  iVar65 = candyL;
  iVar58 = candy;
  iVar39 = ghosts;
  iVar57 = rotatedCircles;
  puVar9 = PTR_sizeInPixels_00320c3c;
  puVar8 = PTR_withoutShadow_00320b08;
  puVar63 = PTR_popped_00320b04;
  puVar7 = PTR_DAT_00320944;
  puVar26 = PTR_DAT_00320914;
  if (local_1854 != 0) {
    auVar106._0_8_ = auVar105._0_8_;
    auVar106._8_8_ = 0x41f0000041f00000;
    auVar124._0_4_ = 0x42f00000;
    iVar43 = *(int *)local_114c;
    iVar66 = *(int *)PTR_y_00320968;
    iVar79 = *(int *)PTR_x_00320964;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_114c != iVar43) {
          _objc_enumerationMutation(IVar28);
        }
        IVar69 = *(ID *)(local_1154._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar69,"update:",in_r2);
        auVar124._8_8_ = auVar124._0_8_;
        if (((*puVar7 & *puVar26) == 0) &&
           (auVar124._8_8_ = auVar106._8_8_, *puVar7 != 0 || *puVar26 != 0)) {
          auVar124._12_4_ = auVar106._12_4_;
          auVar124._8_4_ = 0x42700000;
        }
        uVar135 = (undefined4)((ulonglong)extraout_d0_03 >> 0x20);
        uVar88 = (undefined4)((ulonglong)extraout_d1_03 >> 0x20);
        auVar120._8_8_ = auVar124._8_8_;
        if (*(int *)(param_1 + iVar82) == 2) {
          if ((*(char *)(param_1 + iVar77) == '\0') && (*(char *)(IVar69 + *(int *)puVar63) == '\0')
             ) {
            uVar98 = FloatVectorAdd(auVar120._8_8_,auVar120._8_8_,2);
            uVar129 = FloatVectorSub(CONCAT44(uVar135,*(undefined4 *)(IVar69 + iVar66)),
                                     auVar120._8_8_,2,0x20);
            auVar120._8_8_ =
                 FloatVectorSub(CONCAT44(uVar88,*(undefined4 *)(IVar69 + iVar79)),auVar120._8_8_,2,
                                0x20);
            uVar131 = FloatVectorAdd(uVar98,uVar129,2);
            fVar87 = *(float *)(*(int *)(param_1 + iVar58) + iVar79);
            uVar98 = FloatVectorAdd(uVar98,auVar120._8_8_,2);
            fVar42 = *(float *)(*(int *)(param_1 + iVar58) + iVar66);
            if ((fVar42 < (float)uVar131) &&
               (((float)auVar120._8_8_ <= fVar87 && fVar87 < (float)uVar98) &&
                (float)uVar129 <= fVar42)) {
              if (*(int *)(param_1 + iVar34) != 0) {
                _objc_msgSend(param_1,"popBubbleAtX:Y:",*(undefined4 *)(IVar69 + iVar79),
                              *(undefined4 *)(IVar69 + iVar66));
                _objc_msgSend(*(ID *)(param_1 + iVar58),"setBubble:",0);
                local_11f4 = auVar107._0_8_;
                local_11ec = auVar107._8_8_;
                IVar70 = *(ID *)(param_1 + iVar39);
                local_11e4 = local_11f4;
                uStack_11dc = local_11ec;
                IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                       &local_11f4,auStack_564,0x10);
                if (IVar32 != 0) {
                  iVar74 = *(int *)local_11ec;
                  do {
                    uVar80 = 0;
                    do {
                      if (*(int *)local_11ec != iVar74) {
                        _objc_enumerationMutation(IVar70);
                      }
                      IVar75 = *(ID *)(local_11f4._4_4_ + uVar80 * 4);
                      IVar45 = _objc_msgSend(IVar75,"bubble");
                      if (IVar45 == *(ID *)(param_1 + iVar34)) {
                        _objc_msgSend(IVar75,"setCyclingEnabled:",1);
                        _objc_msgSend(IVar75,"resetToState:",1);
                      }
                      uVar80 = uVar80 + 1;
                    } while (uVar80 < IVar32);
                    IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                           &local_11f4,auStack_564,0x10);
                  } while (IVar32 != 0);
                }
              }
              local_1214 = auVar107._0_8_;
              local_120c = auVar107._8_8_;
              IVar70 = *(ID *)(param_1 + iVar39);
              local_1204 = local_1214;
              uStack_11fc = local_120c;
              IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1214
                                     ,auStack_5a4,0x10);
              if (IVar32 != 0) {
                iVar74 = *(int *)local_120c;
                do {
                  uVar80 = 0;
                  do {
                    if (*(int *)local_120c != iVar74) {
                      _objc_enumerationMutation(IVar70);
                    }
                    IVar75 = *(ID *)(local_1214._4_4_ + uVar80 * 4);
                    IVar45 = _objc_msgSend(IVar75,"bubble");
                    if (IVar45 == IVar69) {
                      _objc_msgSend(IVar75,"setCyclingEnabled:",0);
                    }
                    uVar80 = uVar80 + 1;
                  } while (uVar80 < IVar32);
                  IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                         &local_1214,auStack_5a4,0x10);
                } while (IVar32 != 0);
              }
              *(ID *)(param_1 + iVar34) = IVar69;
              iVar74 = iVar58;
              goto LAB_0002f9d2;
            }
          }
        }
        else {
          uVar129 = extraout_d0_03;
          uVar131 = extraout_d1_03;
          if ((*(char *)(param_1 + iVar36) == '\0') && (*(char *)(IVar69 + *(int *)puVar63) == '\0')
             ) {
            uVar95 = FloatVectorAdd(auVar120._8_8_,auVar120._8_8_,2);
            uVar129 = CONCAT44(uVar135,*(undefined4 *)(IVar69 + iVar66));
            uVar131 = CONCAT44(uVar88,*(undefined4 *)(IVar69 + iVar79));
            uVar98 = FloatVectorSub(uVar129,auVar120._8_8_,2,0x20);
            auVar120._8_8_ = FloatVectorSub(uVar131,auVar120._8_8_,2,0x20);
            uVar132 = FloatVectorAdd(uVar95,uVar98,2);
            fVar87 = *(float *)(*(int *)(param_1 + iVar65) + iVar79);
            uVar95 = FloatVectorAdd(uVar95,auVar120._8_8_,2);
            fVar42 = *(float *)(*(int *)(param_1 + iVar65) + iVar66);
            if ((fVar42 < (float)uVar132) &&
               (((float)auVar120._8_8_ <= fVar87 && fVar87 < (float)uVar95) &&
                (float)uVar98 <= fVar42)) {
              if (*(int *)(param_1 + iVar35) != 0) {
                _objc_msgSend(param_1,"popBubbleAtX:Y:",*(undefined4 *)(IVar69 + iVar79),
                              *(undefined4 *)(IVar69 + iVar66));
                _objc_msgSend(*(ID *)(param_1 + iVar65),"setBubble:",0);
                local_1174 = auVar107._0_8_;
                local_116c = auVar107._8_8_;
                IVar70 = *(ID *)(param_1 + iVar39);
                local_1164 = local_1174;
                uStack_115c = local_116c;
                IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                       &local_1174,auStack_464,0x10);
                if (IVar32 != 0) {
                  iVar74 = *(int *)local_116c;
                  do {
                    uVar80 = 0;
                    do {
                      if (*(int *)local_116c != iVar74) {
                        _objc_enumerationMutation(IVar70);
                      }
                      IVar75 = *(ID *)(local_1174._4_4_ + uVar80 * 4);
                      IVar45 = _objc_msgSend(IVar75,"bubble");
                      if (IVar45 == *(ID *)(param_1 + iVar35)) {
                        _objc_msgSend(IVar75,"setCyclingEnabled:",1);
                        _objc_msgSend(IVar75,"resetToState:",1);
                      }
                      uVar80 = uVar80 + 1;
                    } while (uVar80 < IVar32);
                    IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                           &local_1174,auStack_464,0x10);
                  } while (IVar32 != 0);
                }
              }
              local_1194 = auVar107._0_8_;
              local_118c = auVar107._8_8_;
              IVar70 = *(ID *)(param_1 + iVar39);
              local_1184 = local_1194;
              uStack_117c = local_118c;
              IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1194
                                     ,auStack_4a4,0x10);
              if (IVar32 != 0) {
                iVar74 = *(int *)local_118c;
                do {
                  uVar80 = 0;
                  do {
                    if (*(int *)local_118c != iVar74) {
                      _objc_enumerationMutation(IVar70);
                    }
                    IVar75 = *(ID *)(local_1194._4_4_ + uVar80 * 4);
                    IVar45 = _objc_msgSend(IVar75,"bubble");
                    if (IVar45 == IVar69) {
                      _objc_msgSend(IVar75,"setCyclingEnabled:",0);
                    }
                    uVar80 = uVar80 + 1;
                  } while (uVar80 < IVar32);
                  IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                         &local_1194,auStack_4a4,0x10);
                } while (IVar32 != 0);
              }
              *(ID *)(param_1 + iVar35) = IVar69;
              _objc_msgSend(*(ID *)(param_1 + iVar65),"setBubble:",IVar69);
              _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x31);
              *(undefined1 *)(IVar69 + *(int *)puVar63) = 1;
              _objc_msgSend(IVar69,"removeChildWithID:",0);
              _objc_msgSend(param_1,"unbindObectFromTransporters:",IVar69);
              uVar129 = extraout_d0_04;
              uVar131 = extraout_d1_04;
            }
          }
          if ((*(char *)(param_1 + iVar67) == '\0') && (*(char *)(IVar69 + *(int *)puVar63) == '\0')
             ) {
            uVar98 = auVar124._8_8_;
            uVar132 = FloatVectorAdd(uVar98,uVar98,2);
            auVar120._8_8_ =
                 FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),
                                         *(undefined4 *)(IVar69 + iVar66)),uVar98,2,0x20);
            uVar129 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar131 >> 0x20),
                                              *(undefined4 *)(IVar69 + iVar79)),uVar98,2,0x20);
            uVar131 = FloatVectorAdd(uVar132,auVar120._8_8_,2);
            fVar87 = *(float *)(*(int *)(param_1 + iVar33) + iVar79);
            uVar98 = FloatVectorAdd(uVar132,uVar129,2);
            fVar42 = *(float *)(*(int *)(param_1 + iVar33) + iVar66);
            if ((fVar42 < (float)uVar131) &&
               (((float)uVar129 <= fVar87 && fVar87 < (float)uVar98) &&
                (float)auVar120._8_8_ <= fVar42)) {
              if (*(int *)(param_1 + iVar64) != 0) {
                _objc_msgSend(param_1,"popBubbleAtX:Y:",*(undefined4 *)(IVar69 + iVar79),
                              *(undefined4 *)(IVar69 + iVar66));
                _objc_msgSend(*(ID *)(param_1 + iVar33),"setBubble:",0);
                local_11b4 = auVar107._0_8_;
                local_11ac = auVar107._8_8_;
                IVar70 = *(ID *)(param_1 + iVar39);
                local_11a4 = local_11b4;
                uStack_119c = local_11ac;
                IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                       &local_11b4,auStack_4e4,0x10);
                if (IVar32 != 0) {
                  iVar74 = *(int *)local_11ac;
                  do {
                    uVar80 = 0;
                    do {
                      if (*(int *)local_11ac != iVar74) {
                        _objc_enumerationMutation(IVar70);
                      }
                      IVar75 = *(ID *)(local_11b4._4_4_ + uVar80 * 4);
                      IVar45 = _objc_msgSend(IVar75,"bubble");
                      if (IVar45 == *(ID *)(param_1 + iVar64)) {
                        _objc_msgSend(IVar75,"setCyclingEnabled:",1);
                        _objc_msgSend(IVar75,"resetToState:",1);
                      }
                      uVar80 = uVar80 + 1;
                    } while (uVar80 < IVar32);
                    IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                           &local_11b4,auStack_4e4,0x10);
                  } while (IVar32 != 0);
                }
              }
              local_11d4 = auVar107._0_8_;
              local_11cc = auVar107._8_8_;
              IVar70 = *(ID *)(param_1 + iVar39);
              local_11c4 = local_11d4;
              uStack_11bc = local_11cc;
              IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_11d4
                                     ,auStack_524,0x10);
              if (IVar32 != 0) {
                iVar74 = *(int *)local_11cc;
                do {
                  uVar80 = 0;
                  do {
                    if (*(int *)local_11cc != iVar74) {
                      _objc_enumerationMutation(IVar70);
                    }
                    IVar75 = *(ID *)(local_11d4._4_4_ + uVar80 * 4);
                    IVar45 = _objc_msgSend(IVar75,"bubble");
                    if (IVar45 == IVar69) {
                      _objc_msgSend(IVar75,"setCyclingEnabled:",0);
                    }
                    uVar80 = uVar80 + 1;
                  } while (uVar80 < IVar32);
                  IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",
                                         &local_11d4,auStack_524,0x10);
                } while (IVar32 != 0);
              }
              *(ID *)(param_1 + iVar64) = IVar69;
              iVar74 = iVar33;
LAB_0002f9d2:
              _objc_msgSend(*(ID *)(param_1 + iVar74),"setBubble:",IVar69);
              _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x31);
              *(undefined1 *)(IVar69 + *(int *)puVar63) = 1;
              _objc_msgSend(IVar69,"removeChildWithID:",0);
              _objc_msgSend(param_1,"unbindObectFromTransporters:",IVar69);
            }
          }
        }
        local_1234 = auVar107._0_8_;
        local_122c = auVar107._8_8_;
        IVar70 = *(ID *)(param_1 + iVar29);
        local_1224 = local_1234;
        uStack_121c = local_122c;
        IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1234,
                               auStack_5e4,0x10);
        if (IVar32 != 0) {
          auVar106._0_8_ = FloatVectorAdd(auVar124._8_8_,auVar124._8_8_,2);
          iVar74 = *(int *)local_122c;
          lVar90 = extraout_d0_05;
          lVar93 = extraout_d1_05;
          do {
            uVar80 = 0;
            do {
              if (*(int *)local_122c != iVar74) {
                _objc_enumerationMutation(IVar70);
                lVar93 = (ulonglong)extraout_s3_06 << 0x20;
                lVar90 = (ulonglong)extraout_s1_12 << 0x20;
              }
              if (*(char *)(IVar69 + *(int *)puVar63) == '\0') {
                lVar90 = FloatVectorSub(CONCAT44((int)((ulonglong)lVar90 >> 0x20),
                                                 *(undefined4 *)(iVar79 + IVar69)),auVar124._8_8_,2,
                                        0x20);
                IVar45 = *(ID *)(local_1234._4_4_ + uVar80 * 4);
                uVar129 = FloatVectorAdd(auVar106._0_8_,lVar90,2);
                lVar93 = FloatVectorSub(CONCAT44((int)((ulonglong)lVar93 >> 0x20),
                                                 *(undefined4 *)(iVar66 + IVar69)),auVar124._8_8_,2,
                                        0x20);
                auVar120._8_8_ = FloatVectorAdd(auVar106._0_8_,lVar93,2);
                if ((*(float *)(iVar66 + IVar45) < (float)auVar120._8_8_) &&
                   (((float)lVar90 <= *(float *)(iVar79 + IVar45) &&
                    *(float *)(iVar79 + IVar45) < (float)uVar129) &&
                    (float)lVar93 <= *(float *)(iVar66 + IVar45))) {
                  IVar75 = _objc_msgSend(IVar45,"bubble");
                  if (IVar75 != 0) {
                    local_1254 = auVar107._0_8_;
                    local_124c = auVar107._8_8_;
                    IVar60 = *(ID *)(param_1 + iVar39);
                    uVar135 = 0x10;
                    local_1244 = local_1254;
                    uStack_123c = local_124c;
                    IVar75 = _objc_msgSend(IVar60,"countByEnumeratingWithState:objects:count:",
                                           &local_1254,auStack_624,0x10);
                    if (IVar75 != 0) {
                      iVar46 = *(int *)local_124c;
                      do {
                        uVar84 = 0;
                        do {
                          if (*(int *)local_124c != iVar46) {
                            _objc_enumerationMutation(IVar60);
                          }
                          self = *(ID *)(local_1254._4_4_ + uVar84 * 4);
                          IVar47 = _objc_msgSend(self,"bubble");
                          IVar48 = _objc_msgSend(IVar45,"bubble");
                          if (IVar47 == IVar48) {
                            _objc_msgSend(self,"setCyclingEnabled:",1);
                            _objc_msgSend(self,"resetToState:",1);
                          }
                          uVar84 = uVar84 + 1;
                        } while (uVar84 < IVar75);
                        uVar135 = 0x10;
                        IVar75 = _objc_msgSend(IVar60,"countByEnumeratingWithState:objects:count:",
                                               &local_1254,auStack_624,0x10);
                      } while (IVar75 != 0);
                    }
                    _objc_msgSend(param_1,"popBubbleAtX:Y:",*(undefined4 *)(iVar79 + IVar69),
                                  *(undefined4 *)(iVar66 + IVar69),uVar135);
                    _objc_msgSend(IVar45,"setBubble:",0);
                  }
                  local_1274 = auVar107._0_8_;
                  local_126c = auVar107._8_8_;
                  IVar60 = *(ID *)(param_1 + iVar39);
                  local_1264 = local_1274;
                  uStack_125c = local_126c;
                  IVar75 = _objc_msgSend(IVar60,"countByEnumeratingWithState:objects:count:",
                                         &local_1274,auStack_664,0x10);
                  if (IVar75 != 0) {
                    iVar46 = *(int *)local_126c;
                    do {
                      uVar84 = 0;
                      do {
                        if (*(int *)local_126c != iVar46) {
                          _objc_enumerationMutation(IVar60);
                        }
                        IVar48 = *(ID *)(local_1274._4_4_ + uVar84 * 4);
                        IVar47 = _objc_msgSend(IVar48,"bubble");
                        if (IVar47 == IVar69) {
                          _objc_msgSend(IVar48,"setCyclingEnabled:",0);
                        }
                        uVar84 = uVar84 + 1;
                      } while (uVar84 < IVar75);
                      IVar75 = _objc_msgSend(IVar60,"countByEnumeratingWithState:objects:count:",
                                             &local_1274,auStack_664,0x10);
                    } while (IVar75 != 0);
                  }
                  _objc_msgSend(IVar45,"setBubble:",IVar69);
                  _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x31);
                  *(undefined1 *)(IVar69 + *(int *)puVar63) = 1;
                  _objc_msgSend(IVar69,"removeChildWithID:",0);
                  lVar90 = extraout_d0_06;
                  lVar93 = extraout_d1_06;
                }
              }
              uVar80 = uVar80 + 1;
            } while (uVar80 < IVar32);
            IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1234,
                                   auStack_5e4,0x10);
            lVar90 = extraout_d0_07;
            lVar93 = extraout_d1_07;
          } while (IVar32 != 0);
        }
        if (*(char *)(IVar69 + *(int *)puVar8) == '\0') {
          local_1294 = auVar107._0_8_;
          local_128c = auVar107._8_8_;
          IVar70 = *(ID *)(param_1 + iVar57);
          local_1284 = local_1294;
          uStack_127c = local_128c;
          IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1294,
                                 auStack_6a4,0x10);
          if (IVar32 != 0) {
            iVar74 = *(int *)local_128c;
            do {
              uVar80 = 0;
              do {
                if (*(int *)local_128c != iVar74) {
                  _objc_enumerationMutation(IVar70);
                }
                iVar46 = *(int *)(local_1294._4_4_ + uVar80 * 4);
                fVar87 = (float)FUN_0007b54c(*(undefined4 *)(IVar69 + iVar79),
                                             *(undefined4 *)(iVar66 + IVar69),
                                             *(undefined4 *)(iVar46 + iVar79),
                                             *(undefined4 *)(iVar46 + iVar66));
                if (fVar87 < *(float *)(*(int *)puVar9 + iVar46)) {
                  *(undefined1 *)(IVar69 + *(int *)puVar8) = 1;
                }
                uVar80 = uVar80 + 1;
              } while (uVar80 < IVar32);
              IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1294
                                     ,auStack_6a4,0x10);
            } while (IVar32 != 0);
          }
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < local_1854);
      local_1854 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1154,
                                 auStack_424,0x10);
    } while (local_1854 != 0);
  }
  local_12b4 = auVar107._0_8_;
  local_12ac = auVar107._8_8_;
  IVar69 = *(ID *)(param_1 + ghosts);
  auVar116 = auVar107;
  local_12a4 = local_12b4;
  uStack_129c = local_12ac;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12b4,auStack_6e4
                         ,0x10);
  if (IVar28 != 0) {
    iVar57 = *(int *)local_12ac;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_12ac != iVar57) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_12b4._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12b4,
                             auStack_6e4,0x10);
    } while (IVar28 != 0);
  }
  iVar57 = tutorials;
  local_12d4 = auVar107._0_8_;
  local_12cc = auVar107._8_8_;
  IVar69 = *(ID *)(param_1 + tutorials);
  local_12c4 = local_12d4;
  uStack_12bc = local_12cc;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12d4,auStack_724
                         ,0x10);
  if (IVar28 != 0) {
    iVar39 = *(int *)local_12cc;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_12cc != iVar39) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_12d4._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12d4,
                             auStack_724,0x10);
    } while (IVar28 != 0);
  }
  iVar39 = tutorialImages;
  local_12f4 = auVar107._0_8_;
  local_12ec = auVar107._8_8_;
  IVar69 = *(ID *)(param_1 + tutorialImages);
  local_12e4 = local_12f4;
  uStack_12dc = local_12ec;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12f4,auStack_764
                         ,0x10);
  if (IVar28 != 0) {
    iVar58 = *(int *)local_12ec;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_12ec != iVar58) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_12f4._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_12f4,
                             auStack_764,0x10);
    } while (IVar28 != 0);
  }
  local_1314 = auVar107._0_8_;
  local_130c = auVar107._8_8_;
  IVar69 = *(ID *)(param_1 + tutorialImages2);
  local_1304 = local_1314;
  uStack_12fc = local_130c;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1314,auStack_7a4
                         ,0x10);
  if (IVar28 != 0) {
    iVar58 = *(int *)local_130c;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_130c != iVar58) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_1314._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1314,
                             auStack_7a4,0x10);
    } while (IVar28 != 0);
  }
  local_1334 = auVar107._0_8_;
  local_132c = auVar107._8_8_;
  IVar28 = *(ID *)(param_1 + pumps);
  local_1324 = local_1334;
  uStack_131c = local_132c;
  IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1334,auStack_7e4
                         ,0x10);
  puVar26 = PTR_pumpTouchTimer_00320c08;
  if (IVar69 != 0) {
    iVar58 = *(int *)local_132c;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_132c != iVar58) {
          _objc_enumerationMutation(IVar28);
        }
        IVar32 = *(ID *)(local_1334._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar32,"update:",in_r2);
        iVar65 = FUN_0008297c(*(int *)puVar26 + IVar32,0,0x3f800000,in_r2);
        if (iVar65 == 1) {
          _objc_msgSend(param_1,"operatePump:",IVar32);
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar69);
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1334,
                             auStack_7e4,0x10);
    } while (IVar69 != 0);
  }
  local_1354 = auVar107._0_8_;
  local_134c = auVar107._8_8_;
  IVar28 = *(ID *)(param_1 + tubes);
  local_1344 = local_1354;
  uStack_133c = local_134c;
  IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1354,auStack_824
                         ,0x10);
  puVar26 = PTR_touchTimer_00320ca8;
  if (IVar69 != 0) {
    iVar58 = *(int *)local_134c;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_134c != iVar58) {
          _objc_enumerationMutation(IVar28);
        }
        IVar70 = *(ID *)(local_1354._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar70,"update:",in_r2);
        IVar32 = _objc_msgSend(IVar70,"steamState");
        if (IVar32 != 3) {
          _objc_msgSend(param_1,"operateSteamTube:",IVar70);
        }
        iVar65 = FUN_0008297c(*(int *)puVar26 + IVar70,0,0x3f800000,in_r2);
        if (iVar65 == 1) {
          _objc_msgSend(IVar70,"operateTube");
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar69);
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1354,
                             auStack_824,0x10);
    } while (IVar69 != 0);
  }
  local_1374 = auVar107._0_8_;
  local_136c = auVar107._8_8_;
  local_1364 = local_1374;
  uStack_135c = local_136c;
  IVar28 = _objc_msgSend((ID)&objc::class_t::Lantern,"getAllLanterns");
  local_17c4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1374,
                             auStack_864,0x10);
  iVar64 = candyBubble;
  iVar35 = special;
  iVar34 = candyTop;
  iVar33 = candyMain;
  iVar65 = candy;
  iVar58 = isCandyInLantern;
  puVar9 = PTR_matPoint_00320ad8;
  puVar8 = PTR_DAT_00320990;
  puVar63 = PTR_DAT_0032098c;
  puVar7 = PTR_DAT_00320944;
  puVar26 = PTR_DAT_00320914;
  if (local_17c4 != 0) {
    auVar124._0_8_ = 0x4060000000000000;
    iVar36 = *(int *)local_136c;
    iVar67 = *(int *)PTR_scaleX_00320958;
    iVar43 = *(int *)PTR_scaleY_0032095c;
    iVar66 = *(int *)PTR_passTransformationsToChilds_003209bc;
    iVar79 = *(int *)PTR_y_00320968;
    iVar74 = *(int *)PTR_x_00320964;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_136c != iVar36) {
          _objc_enumerationMutation(IVar28);
        }
        IVar69 = *(ID *)(local_1374._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar69,"update:",in_r2);
        if ((*(char *)(param_1 + iVar58) == '\0') &&
           (IVar32 = _objc_msgSend(IVar69,"lanternState"), IVar32 == 0)) {
          iVar46 = *(int *)(*(int *)(param_1 + iVar65) + *(int *)puVar9);
          fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar46 + *(int *)puVar25),
                                       *(undefined4 *)(iVar46 + *(int *)puVar25 + 4),
                                       *(undefined4 *)(IVar69 + iVar74),
                                       *(undefined4 *)(IVar69 + iVar79));
          dVar130 = auVar124._0_8_;
          if ((*puVar7 & *puVar26) == 0) {
            pdVar44 = (double *)&DAT_000303c8;
            if (*puVar7 != 0 || *puVar26 != 0) {
              pdVar44 = (double *)&DAT_000303d0;
            }
            dVar130 = *pdVar44;
          }
          if ((double)fVar87 < dVar130) {
            *(undefined1 *)(param_1 + iVar58) = 1;
            *(undefined1 *)(*(int *)(param_1 + iVar65) + iVar66) = 1;
            *(undefined4 *)(*(int *)(param_1 + iVar33) + iVar43) = 0x3f800000;
            *(undefined4 *)(*(int *)(param_1 + iVar33) + iVar67) = 0x3f800000;
            *(undefined4 *)(*(int *)(param_1 + iVar34) + iVar43) = 0x3f800000;
            *(undefined4 *)(*(int *)(param_1 + iVar34) + iVar67) = 0x3f800000;
            IVar32 = _objc_msgSend((ID)&objc::class_t::Timeline,"allocAndAutorelease");
            IVar32 = _objc_msgSend(IVar32,"initWithMaxKeyFramesOnTrack:",2);
            auVar120._8_8_ =
                 FPToFixed(CONCAT44(extraout_s1_13,
                                    *(undefined4 *)(*(int *)(param_1 + iVar65) + iVar79)),0,0,3,0x20
                          );
            uVar129 = FPToFixed(CONCAT44(extraout_s3_07,
                                         *(undefined4 *)(*(int *)(param_1 + iVar65) + iVar74)),0,0,3
                                ,0x20);
            auVar120._8_8_ = FixedToFP(auVar120._8_8_,0,0,0,0x20);
            uVar129 = FixedToFP(uVar129,0,0,0,0x20);
            _objc_msgSend(IVar32,"addKeyFrame:",(int)auVar120._8_8_,0,0,0,(int)uVar129,
                          (int)auVar120._8_8_);
            auVar120._8_8_ =
                 FPToFixed(CONCAT44(extraout_s1_14,*(undefined4 *)(IVar69 + iVar74)),0,0,3,0x20);
            uVar129 = FPToFixed(CONCAT44(extraout_s3_08,*(undefined4 *)(iVar79 + IVar69)),0,0,3,0x20
                               );
            auVar120._8_8_ = FixedToFP(auVar120._8_8_,0,0,0,0x20);
            uVar129 = FixedToFP(uVar129,0,0,0,0x20);
            _objc_msgSend(IVar32,"addKeyFrame:",(int)auVar120._8_8_,0x3dcccccd,0,0,
                          (int)auVar120._8_8_,(int)uVar129);
            _objc_msgSend(IVar32,"addKeyFrame:",0,2,0,0x3f35c28f,0x3f35c28f);
            _objc_msgSend(IVar32,"addKeyFrame:",0x3dcccccd,2,0,0x3e99999a,0x3e99999a);
            _objc_msgSend(IVar32,"addKeyFrame:",0,4,0,*(undefined4 *)puVar63,
                          *(undefined4 *)(puVar63 + 4),*(undefined4 *)(puVar63 + 8),
                          *(undefined4 *)(puVar63 + 0xc));
            uVar135 = *(undefined4 *)puVar8;
            uVar88 = *(undefined4 *)(puVar8 + 4);
            uVar134 = *(undefined4 *)(puVar8 + 8);
            uVar73 = *(undefined4 *)(puVar8 + 0xc);
            uVar81 = 0;
            _objc_msgSend(IVar32,"addKeyFrame:",0x3dcccccd,4,0,uVar135,uVar88,uVar134,uVar73);
            IVar70 = _objc_msgSend(*(ID *)(param_1 + iVar65),"hasTimeline:",0);
            if ((IVar70 & 0xff) == 1) {
              _objc_msgSend(*(ID *)(param_1 + iVar65),"removeTimeline:",0);
            }
            _objc_msgSend(*(ID *)(param_1 + iVar65),"addTimeline:withID:",IVar32,0,uVar81,uVar135,
                          uVar88,uVar134,uVar73);
            _objc_msgSend(*(ID *)(param_1 + iVar65),"playTimeline:",0);
            _objc_msgSend(param_1,"releaseAllRopes:",0);
            if (*(int *)(param_1 + iVar64) != 0) {
              _objc_msgSend(param_1,"popBubble:");
            }
            uVar135 = 0x3d4ccccd;
            _objc_msgSend(*(ID *)(param_1 + iVar62),"callObject:Selector:Param:afterDelay:",IVar69,
                          "captureCandy:",
                          *(undefined4 *)(*(int *)(param_1 + iVar65) + *(int *)puVar9),0x3d4ccccd);
            if (*(int *)(param_1 + iVar35) == 3) {
              *(undefined4 *)(param_1 + iVar35) = 0;
              local_1394 = auVar107._0_8_;
              local_138c = auVar107._8_8_;
              IVar32 = *(ID *)(param_1 + iVar57);
              local_1384 = local_1394;
              uStack_137c = local_138c;
              IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_1394
                                     ,auStack_8a4,0x10,uVar135);
              if (IVar69 != 0) {
                iVar46 = *(int *)local_138c;
                do {
                  uVar80 = 0;
                  do {
                    if (*(int *)local_138c != iVar46) {
                      _objc_enumerationMutation(IVar32);
                    }
                    IVar70 = *(ID *)(local_1394._4_4_ + uVar80 * 4);
                    if (*(int *)(IVar70 + TutorialText::special) == 3) {
                      _objc_msgSend(IVar70,"playTimeline:",0);
                    }
                    else {
                      IVar70 = _objc_msgSend(IVar70,"getCurrentTimeline");
                      _objc_msgSend(IVar70,"jumpToTrack:KeyFrame:",4,2);
                    }
                    uVar80 = uVar80 + 1;
                  } while (uVar80 < IVar69);
                  IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",
                                         &local_1394,auStack_8a4,0x10);
                } while (IVar69 != 0);
              }
              local_13b4 = auVar107._0_8_;
              local_13ac = auVar107._8_8_;
              IVar32 = *(ID *)(param_1 + iVar39);
              local_13a4 = local_13b4;
              uStack_139c = local_13ac;
              IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_13b4
                                     ,auStack_8e4,0x10,uVar135);
              if (IVar69 != 0) {
                iVar46 = *(int *)local_13ac;
                do {
                  uVar80 = 0;
                  do {
                    if (*(int *)local_13ac != iVar46) {
                      _objc_enumerationMutation(IVar32);
                    }
                    IVar70 = *(ID *)(local_13b4._4_4_ + uVar80 * 4);
                    if (*(int *)(IVar70 + GameObjectSpecial::special) == 3) {
                      _objc_msgSend(IVar70,"playTimeline:",0);
                    }
                    else {
                      IVar70 = _objc_msgSend(IVar70,"getCurrentTimeline");
                      _objc_msgSend(IVar70,"jumpToTrack:KeyFrame:",4,2);
                    }
                    uVar80 = uVar80 + 1;
                  } while (uVar80 < IVar69);
                  IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",
                                         &local_13b4,auStack_8e4,0x10);
                } while (IVar69 != 0);
              }
            }
          }
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < local_17c4);
      local_17c4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1374,
                                 auStack_864,0x10);
    } while (local_17c4 != 0);
  }
  iVar58 = rotatedCircles;
  local_13d4 = auVar107._0_8_;
  local_13cc = auVar107._8_8_;
  IVar28 = *(ID *)(param_1 + rotatedCircles);
  local_13c4 = local_13d4;
  uStack_13bc = local_13cc;
  local_17f8 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_13d4,
                             auStack_924,0x10);
  puVar9 = PTR_sizeInPixels_00320c3c;
  puVar8 = PTR_removeOnNextUpdate_00320c34;
  puVar63 = PTR_containedObjects_00320c20;
  puVar7 = PTR_DAT_00320944;
  puVar26 = PTR_DAT_00320914;
  if (local_17f8 != 0) {
    IVar69 = 0;
    auVar107._8_8_ = 10.0;
    iVar65 = *(int *)local_13cc;
    auVar124._8_8_ = 0x4014000000000000;
    auVar124._0_8_ = 0x4044000000000000;
    iVar33 = *(int *)PTR_y_00320968;
    iVar34 = *(int *)PTR_x_00320964;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_13cc != iVar65) {
          _objc_enumerationMutation(IVar28);
        }
        IVar45 = *(ID *)(local_13d4._4_4_ + uVar83 * 4);
        local_13e4 = 0;
        uStack_13dc = 0;
        local_13f4 = 0;
        local_13ec = 0;
        IVar70 = *(ID *)(param_1 + iVar72);
        IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_13f4,
                               auStack_964,0x10);
        if (IVar32 != 0) {
          iVar35 = *(int *)local_13ec;
          do {
            uVar80 = 0;
            do {
              if (*(int *)local_13ec != iVar35) {
                _objc_enumerationMutation(IVar70);
              }
              iVar64 = *(int *)(local_13f4._4_4_ + uVar80 * 4);
              fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar64 + iVar34),
                                           *(undefined4 *)(iVar64 + iVar33),
                                           *(undefined4 *)(iVar34 + IVar45),
                                           *(undefined4 *)(iVar33 + IVar45));
              auVar107._0_8_ = (double)fVar87;
              bVar1 = *puVar26;
              bVar2 = *puVar7;
              dVar130 = 20.0;
              if (((bVar2 & bVar1) == 0) && (dVar130 = auVar124._8_8_, bVar2 != 0 || bVar1 != 0)) {
                dVar130 = auVar107._8_8_;
              }
              auVar116._0_8_ = (double)*(float *)(IVar45 + *(int *)puVar9) + dVar130;
              IVar75 = _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"getObjectIndex:",iVar64);
              if (auVar107._0_8_ <= auVar116._0_8_) {
                if (IVar75 == 0xffffffff) {
                  _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"addObject:",iVar64);
                }
              }
              else if (IVar75 != 0xffffffff) {
                _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"removeObject:",iVar64);
              }
              uVar80 = uVar80 + 1;
            } while (uVar80 < IVar32);
            IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_13f4,
                                   auStack_964,0x10);
          } while (IVar32 != 0);
        }
        local_1404 = 0;
        uStack_13fc = 0;
        local_1414 = 0;
        local_140c = 0;
        IVar70 = *(ID *)(param_1 + iVar40);
        IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1414,
                               auStack_9a4,0x10);
        if (IVar32 != 0) {
          iVar35 = *(int *)local_140c;
          do {
            uVar80 = 0;
            do {
              if (*(int *)local_140c != iVar35) {
                _objc_enumerationMutation(IVar70);
              }
              iVar64 = *(int *)(local_1414._4_4_ + uVar80 * 4);
              fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar64 + iVar34),
                                           *(undefined4 *)(iVar64 + iVar33),
                                           *(undefined4 *)(iVar34 + IVar45),
                                           *(undefined4 *)(iVar33 + IVar45));
              auVar107._0_8_ = (double)fVar87;
              bVar1 = *puVar26;
              bVar2 = *puVar7;
              dVar130 = auVar124._0_8_;
              if (((bVar2 & bVar1) == 0) && (dVar130 = auVar107._8_8_, bVar2 != 0 || bVar1 != 0)) {
                dVar130 = 20.0;
              }
              auVar116._0_8_ = (double)*(float *)(IVar45 + *(int *)puVar9) + dVar130;
              IVar75 = _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"getObjectIndex:",iVar64);
              if (auVar107._0_8_ <= auVar116._0_8_) {
                if (IVar75 == 0xffffffff) {
                  _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"addObject:",iVar64);
                }
              }
              else if (IVar75 != 0xffffffff) {
                _objc_msgSend(*(ID *)(IVar45 + *(int *)puVar63),"removeObject:",iVar64);
              }
              uVar80 = uVar80 + 1;
            } while (uVar80 < IVar32);
            IVar32 = _objc_msgSend(IVar70,"countByEnumeratingWithState:objects:count:",&local_1414,
                                   auStack_9a4,0x10);
          } while (IVar32 != 0);
        }
        cVar3 = *(char *)(IVar45 + *(int *)puVar8);
        _objc_msgSend(IVar45,"update:",in_r2);
        if (cVar3 != '\0') {
          IVar69 = IVar45;
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < local_17f8);
      local_17f8 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_13d4,
                                 auStack_924,0x10);
    } while (local_17f8 != 0);
    if (IVar69 != 0) {
      _objc_msgSend(*(ID *)(param_1 + iVar58),"removeObject:",IVar69);
    }
  }
  iVar72 = rockets;
  auVar105 = (undefined1  [16])0x0;
  local_1424 = 0;
  uStack_141c = 0;
  local_1434 = 0;
  local_142c = 0;
  IVar69 = *(ID *)(param_1 + rockets);
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1434,auStack_9e4
                         ,0x10);
  iVar58 = candyMain;
  iVar40 = candy;
  puVar13 = PTR_time_00320c18;
  puVar12 = PTR_startCandyRotation_00320c14;
  puVar11 = PTR_impulse_00320c10;
  puVar10 = PTR_angle_00320c0c;
  puVar9 = PTR_gravity_00320bd8;
  puVar8 = PTR_disableGravity_00320bd4;
  puVar63 = PTR_state_00320b68;
  puVar7 = PTR_prevPos_00320b44;
  puVar26 = PTR_matPoint_00320ad8;
  if (IVar28 != 0) {
    auVar107._8_8_ = 3.0517585287270776e-05;
    auVar107._0_8_ = -0.007812505573383532;
    iVar65 = *(int *)local_142c;
    auVar124._0_8_ = 0x400921fb54442d18;
    iVar33 = *(int *)PTR_rotation_003209c0;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_142c != iVar65) {
          _objc_enumerationMutation(IVar69);
        }
        IVar32 = *(ID *)(local_1434._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar32,"update:",in_r2);
        if (*(int *)(IVar32 + *(int *)puVar63) == 1) {
          auVar120._8_8_ =
               FloatVectorSub(CONCAT44(extraout_s1_15,
                                       *(undefined4 *)(*(int *)(param_1 + iVar58) + iVar33)),
                              CONCAT44(extraout_s3_09,*(undefined4 *)(IVar32 + *(int *)puVar12)),2,
                              0x20);
          dVar130 = *(double *)(*(int *)puVar10 + IVar32) +
                    ((double)(float)auVar120._8_8_ * auVar124._0_8_) / 180.0;
          FUN_0007b57c(&local_143c,0,0xbf800000,SUB84(dVar130,0),(int)((ulonglong)dVar130 >> 0x20));
          auVar120._8_8_ = CONCAT44(extraout_s5_01,*(undefined4 *)(*(int *)puVar11 + IVar32));
          uVar129 = FloatVectorMult(auVar120._8_8_,CONCAT44(extraout_s3_10,local_1438),2,0x20);
          auVar120._8_8_ =
               FloatVectorMult(auVar120._8_8_,CONCAT44(extraout_s1_16,local_143c),2,0x20);
          _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar40) + *(int *)puVar26),"applyImpulse:Delta:",
                        in_r2,(int)auVar120._8_8_,(int)uVar129,in_r2);
          iVar35 = *(int *)puVar9;
          iVar34 = *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar26);
          *(undefined4 *)(iVar34 + iVar35) = 0;
          *(undefined4 *)(iVar34 + iVar35 + 4) = 0;
          if ((*(float *)(*(int *)puVar13 + IVar32) != auVar107._0_4_) &&
             (iVar34 = FUN_0008297c((float *)(*(int *)puVar13 + IVar32),0,0x3f800000,in_r2),
             iVar34 == 1)) {
            *(undefined4 *)(IVar32 + *(int *)puVar63) = 2;
            *(undefined1 *)(*(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar26) + *(int *)puVar8)
                 = 0;
          }
        }
        if ((*(int *)(IVar32 + *(int *)puVar63) == 0) &&
           (iVar34 = FUN_000f5720(IVar32,*(undefined4 *)(param_1 + iVar40)), iVar34 == 1)) {
          local_145c = auVar105._0_8_;
          local_1454 = auVar105._8_8_;
          IVar45 = *(ID *)(param_1 + iVar72);
          local_144c = local_145c;
          uStack_1444 = local_1454;
          IVar70 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_145c,
                                 auStack_a24,0x10);
          if (IVar70 != 0) {
            iVar34 = *(int *)local_1454;
            do {
              uVar80 = 0;
              do {
                if (*(int *)local_1454 != iVar34) {
                  _objc_enumerationMutation(IVar45);
                }
                iVar35 = *(int *)(local_145c._4_4_ + uVar80 * 4);
                uVar80 = uVar80 + 1;
                iVar64 = *(int *)(iVar35 + *(int *)puVar63);
                bVar86 = iVar64 == 1;
                if (bVar86) {
                  iVar64 = 2;
                }
                if (bVar86) {
                  *(int *)(iVar35 + *(int *)puVar63) = iVar64;
                }
              } while (uVar80 < IVar70);
              IVar70 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_145c
                                     ,auStack_a24,0x10);
            } while (IVar70 != 0);
          }
          *(undefined1 *)(*(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar26) + *(int *)puVar8) =
               1;
          iVar34 = *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar26);
          uVar88 = *(undefined4 *)(iVar34 + *(int *)puVar7);
          uVar134 = *(undefined4 *)(iVar34 + *(int *)puVar25);
          puVar31 = (undefined4 *)(iVar34 + *(int *)puVar7);
          uVar135 = *(undefined4 *)(*(int *)puVar25 + iVar34 + 4);
          auVar120._8_8_ = CONCAT44(uVar88,uVar88);
          uVar129 = FloatVectorSub(CONCAT44(uVar134,uVar134),auVar120._8_8_,2,0x20);
          uVar131 = CONCAT44(puVar31[1],puVar31[1]);
          uVar98 = FloatVectorSub(CONCAT44(uVar135,uVar135),uVar131,2,0x20);
          uVar129 = FloatVectorMult(uVar129,auVar107._8_8_,2,0x20);
          uVar98 = FloatVectorMult(uVar98,auVar107._8_8_,2,0x20);
          auVar120._8_8_ = FloatVectorAdd(auVar120._8_8_,uVar129,2);
          uVar129 = FloatVectorAdd(uVar131,uVar98,2);
          *puVar31 = (int)auVar120._8_8_;
          puVar31[1] = (int)uVar129;
          *(undefined4 *)(IVar32 + *(int *)puVar63) = 1;
          *(undefined4 *)(IVar32 + *(int *)puVar12) =
               *(undefined4 *)(*(int *)(param_1 + iVar58) + iVar33);
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1434,
                             auStack_9e4,0x10);
    } while (IVar28 != 0);
  }
  iVar72 = transporters;
  IVar28 = _objc_msgSend(*(ID *)(param_1 + transporters),"count");
  auVar103 = auVar105;
  if (0 < (int)IVar28) {
    local_147c = auVar105._0_8_;
    local_1474 = auVar105._8_8_;
    IVar69 = *(ID *)(param_1 + iVar72);
    local_146c = local_147c;
    uStack_1464 = local_1474;
    IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_147c,
                           auStack_a64,0x10);
    if (IVar28 != 0) {
      iVar40 = *(int *)local_1474;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_1474 != iVar40) {
            _objc_enumerationMutation(IVar69);
          }
          _objc_msgSend(*(ID *)(local_147c._4_4_ + uVar83 * 4),"update:",in_r2);
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar28);
        IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_147c,
                               auStack_a64,0x10);
      } while (IVar28 != 0);
    }
    IVar28 = _objc_msgSend((ID)&objc::class_t::DynamicArray,"alloc");
    IVar69 = _objc_msgSend(*(ID *)(param_1 + iVar72),"count");
    IVar28 = _objc_msgSend(IVar28,"initWithCapacity:",IVar69);
    local_149c = auVar105._0_8_;
    local_1494 = auVar105._8_8_;
    IVar32 = *(ID *)(param_1 + iVar72);
    local_148c = local_149c;
    uStack_1484 = local_1494;
    IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_149c,
                           auStack_aa4,0x10);
    if (IVar69 != 0) {
      iVar40 = *(int *)local_1494;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_1494 != iVar40) {
            _objc_enumerationMutation(IVar32);
          }
          IVar45 = *(ID *)(local_149c._4_4_ + uVar83 * 4);
          IVar70 = _objc_msgSend(IVar45,"isManual");
          if ((IVar70 == 1) && (IVar70 = _objc_msgSend(IVar45,"isActive"), IVar70 == 0)) {
            _objc_msgSend(IVar28,"addObject:",IVar45);
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar69);
        IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_149c,
                               auStack_aa4,0x10);
      } while (IVar69 != 0);
    }
    local_14bc = auVar105._0_8_;
    local_14b4 = auVar105._8_8_;
    IVar69 = *(ID *)(param_1 + iVar72);
    local_14ac = local_14bc;
    uStack_14a4 = local_14b4;
    IVar32 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_14bc,
                           auStack_ae4,0x10);
    if (IVar32 != 0) {
      iVar40 = *(int *)local_14b4;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_14b4 != iVar40) {
            _objc_enumerationMutation(IVar69);
          }
          IVar45 = *(ID *)(local_14bc._4_4_ + uVar83 * 4);
          IVar70 = _objc_msgSend(IVar45,"isManual");
          if ((IVar70 == 1) && (IVar70 = _objc_msgSend(IVar45,"isActive"), IVar70 == 1)) {
            _objc_msgSend(IVar28,"addObject:",IVar45);
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar32);
        IVar32 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_14bc,
                               auStack_ae4,0x10);
      } while (IVar32 != 0);
    }
    local_14dc = auVar105._0_8_;
    local_14d4 = auVar105._8_8_;
    IVar32 = *(ID *)(param_1 + iVar72);
    auVar103 = auVar105;
    local_14cc = local_14dc;
    uStack_14c4 = local_14d4;
    IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_14dc,
                           auStack_b24,0x10);
    if (IVar69 != 0) {
      iVar40 = *(int *)local_14d4;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_14d4 != iVar40) {
            _objc_enumerationMutation(IVar32);
          }
          IVar45 = *(ID *)(local_14dc._4_4_ + uVar83 * 4);
          IVar70 = _objc_msgSend(IVar45,"isManual");
          if (IVar70 == 0) {
            _objc_msgSend(IVar28,"addObject:",IVar45);
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar69);
        IVar69 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_14dc,
                               auStack_b24,0x10);
      } while (IVar69 != 0);
    }
    _objc_msgSend(*(ID *)(param_1 + iVar72),"removeAllObjects");
    _objc_msgSend(*(ID *)(param_1 + iVar72),"release");
    *(ID *)(param_1 + iVar72) = IVar28;
    auVar107 = auVar105;
  }
  iVar72 = socks;
  puVar7 = PTR_DAT_00320944;
  puVar26 = PTR_DAT_00320914;
  auVar108._0_8_ = auVar107._0_8_;
  if ((*PTR_DAT_00320944 & *PTR_DAT_00320914) == 0) {
    auVar108._8_8_ = 0x4120000041200000;
    if (*PTR_DAT_00320944 != 0 || *PTR_DAT_00320914 != 0) {
      auVar108._8_4_ = 0x41a00000;
      auVar108._12_4_ = 0x41200000;
    }
  }
  else {
    auVar108._12_4_ = auVar107._12_4_;
    auVar108._8_4_ = 0x42200000;
  }
  local_14fc = auVar103._0_8_;
  local_14f4 = auVar103._8_8_;
  IVar28 = *(ID *)(param_1 + socks);
  local_14ec = local_14fc;
  uStack_14e4 = local_14f4;
  local_180c = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_14fc,
                             auStack_b64,0x10);
  iVar40 = candy;
  puVar20 = PTR_DAT_00320cd0;
  puVar19 = PTR_t2_00320c5c;
  puVar18 = PTR_t1_00320c58;
  puVar17 = PTR_light_00320c54;
  puVar16 = PTR_idleTimeout_00320c50;
  puVar15 = PTR_group_00320c4c;
  puVar14 = PTR_b2_00320c48;
  puVar13 = PTR_b1_00320c44;
  puVar12 = PTR_v_00320be4;
  puVar11 = PTR_posDelta_00320be0;
  puVar10 = PTR_state_00320b68;
  puVar9 = PTR_targetSock_00320ae0;
  puVar8 = PTR_savedSockSpeed_00320adc;
  puVar63 = PTR_matPoint_00320ad8;
  if (local_180c != 0) {
    auVar124._8_8_ = FloatVectorAdd(auVar108._8_8_,auVar108._8_8_,2);
    unaff_d15 = 0xc066800000000000;
    auVar124._0_8_ = 0x3feccccccccccccd;
    iVar58 = *(int *)local_14f4;
    iVar65 = *(int *)PTR_visible_003209d4;
    iVar33 = *(int *)PTR_rotation_003209c0;
LAB_0003145c:
    uVar83 = 0;
LAB_0003145e:
    if (*(int *)local_14f4 != iVar58) {
      _objc_enumerationMutation(IVar28);
    }
    IVar69 = *(ID *)(local_14fc._4_4_ + uVar83 * 4);
    _objc_msgSend(IVar69,"update:",in_r2);
    iVar34 = FUN_0008297c(*(int *)puVar16 + IVar69,0,0x3f800000,in_r2);
    if (iVar34 == 1) {
      *(undefined4 *)(IVar69 + *(int *)puVar10) = 2;
    }
    puVar31 = (undefined4 *)(IVar69 + iVar33);
    auVar108._0_4_ = *puVar31;
    *(undefined4 *)(IVar69 + iVar33) = 0;
    _objc_msgSend(IVar69,"updateRotation");
    iVar35 = *(int *)puVar11;
    iVar34 = *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar63);
    dVar130 = ((double)auVar108._0_4_ * 3.141592653589793) / -180.0;
    uVar135 = (undefined4)((ulonglong)dVar130 >> 0x20);
    uVar134 = SUB84(dVar130,0);
    uVar88 = FUN_0007b57c(&local_1504,*(undefined4 *)(iVar34 + iVar35),
                          *(undefined4 *)(iVar34 + iVar35 + 4),uVar134,uVar135);
    *puVar31 = auVar108._0_4_;
    _objc_msgSend(IVar69,"updateRotation",uVar88);
    if ((0.0 <= local_1500) && (*(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar9) == 0)) {
      iVar34 = *(int *)puVar19;
      iVar35 = *(int *)puVar18;
      puVar31 = (undefined4 *)
                (*(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar63) + *(int *)puVar25);
      auVar120._8_8_ = FloatVectorSub(CONCAT44(extraout_s1_17,*puVar31),auVar108._8_8_,2,0x20);
      uVar129 = FloatVectorSub(CONCAT44(extraout_s3_11,puVar31[1]),auVar108._8_8_,2,0x20);
      iVar34 = FUN_000b85bc((int)auVar120._8_8_,*(undefined4 *)(IVar69 + iVar35),
                            *(undefined4 *)(IVar69 + iVar35 + 4),*(undefined4 *)(IVar69 + iVar34),
                            *(undefined4 *)(iVar34 + IVar69 + 4),(int)auVar120._8_8_,(int)uVar129,
                            auVar124._8_4_,auVar124._8_4_);
      if (iVar34 == 0) {
        iVar34 = *(int *)puVar13;
        iVar35 = *(int *)puVar14;
        puVar31 = (undefined4 *)
                  (*(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar63) + *(int *)puVar25);
        auVar120._8_8_ = FloatVectorSub(CONCAT44(extraout_s1_18,*puVar31),auVar108._8_8_,2,0x20);
        uVar129 = FloatVectorSub(CONCAT44(extraout_s3_12,puVar31[1]),auVar108._8_8_,2,0x20);
        iVar34 = FUN_000b85bc((int)auVar120._8_8_,*(undefined4 *)(IVar69 + iVar34),
                              *(undefined4 *)(iVar34 + IVar69 + 4),*(undefined4 *)(IVar69 + iVar35),
                              *(undefined4 *)(iVar35 + IVar69 + 4),(int)auVar120._8_8_,(int)uVar129,
                              auVar124._8_4_,auVar124._8_4_);
        if (iVar34 != 1) goto LAB_000315ee;
      }
      if (*(int *)(IVar69 + *(int *)puVar10) == 2) {
        local_1524 = auVar103._0_8_;
        local_151c = auVar103._8_8_;
        IVar28 = *(ID *)(param_1 + iVar72);
        IVar70 = 0x10;
        local_1514 = local_1524;
        uStack_150c = local_151c;
        IVar32 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1524,
                               auStack_ba4,0x10);
        if (IVar32 == 0) goto LAB_00031ba6;
        iVar72 = *(int *)local_151c;
        goto LAB_000319c2;
      }
    }
LAB_000315ee:
    local_1544 = auVar103._0_8_;
    local_153c = auVar103._8_8_;
    IVar32 = *(ID *)(param_1 + iVar29);
    local_1534 = local_1544;
    uStack_152c = local_153c;
    local_17b4 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_1544,
                               auStack_be4,0x10);
    if (local_17b4 != 0) {
      iVar34 = *(int *)local_153c;
      do {
        uVar80 = 0;
        do {
          if (*(int *)local_153c != iVar34) {
            _objc_enumerationMutation(IVar32);
          }
          iVar35 = *(int *)puVar11;
          iVar64 = *(int *)(local_1544._4_4_ + uVar80 * 4);
          FUN_0007b57c(&local_154c,*(undefined4 *)(*(int *)(iVar64 + *(int *)puVar63) + iVar35),
                       *(undefined4 *)(*(int *)(iVar64 + *(int *)puVar63) + iVar35 + 4),uVar134,
                       uVar135);
          local_1504 = local_154c;
          local_1500 = fStack_1548;
          if ((0.0 <= fStack_1548) && (*(int *)(iVar64 + *(int *)puVar9) == 0)) {
            iVar35 = *(int *)puVar19;
            puVar31 = (undefined4 *)(*(int *)(iVar64 + *(int *)puVar63) + *(int *)puVar25);
            iVar36 = *(int *)puVar18;
            auVar120._8_8_ = FloatVectorSub(CONCAT44(fStack_1548,*puVar31),auVar108._8_8_,2,0x20);
            uVar129 = FloatVectorSub(CONCAT44(extraout_s3_13,puVar31[1]),auVar108._8_8_,2,0x20);
            iVar35 = FUN_000b85bc((int)auVar120._8_8_,*(undefined4 *)(IVar69 + iVar36),
                                  *(undefined4 *)(IVar69 + iVar36 + 4),
                                  *(undefined4 *)(IVar69 + iVar35),
                                  *(undefined4 *)(iVar35 + IVar69 + 4),(int)auVar120._8_8_,
                                  (int)uVar129,auVar124._8_4_,auVar124._8_4_);
            if (iVar35 == 0) {
              iVar35 = *(int *)puVar14;
              puVar31 = (undefined4 *)(*(int *)(iVar64 + *(int *)puVar63) + *(int *)puVar25);
              iVar36 = *(int *)puVar13;
              auVar120._8_8_ =
                   FloatVectorSub(CONCAT44(extraout_s1_19,*puVar31),auVar108._8_8_,2,0x20);
              uVar129 = FloatVectorSub(CONCAT44(extraout_s3_14,puVar31[1]),auVar108._8_8_,2,0x20);
              iVar35 = FUN_000b85bc((int)auVar120._8_8_,*(undefined4 *)(IVar69 + iVar36),
                                    *(undefined4 *)(IVar69 + iVar36 + 4),
                                    *(undefined4 *)(IVar69 + iVar35),
                                    *(undefined4 *)(iVar35 + IVar69 + 4),(int)auVar120._8_8_,
                                    (int)uVar129,auVar124._8_4_,auVar124._8_4_);
              if (iVar35 != 1) goto LAB_0003173a;
            }
            if (*(int *)(IVar69 + *(int *)puVar10) == 2) {
              local_156c = auVar103._0_8_;
              local_1564 = auVar103._8_8_;
              IVar45 = *(ID *)(param_1 + iVar72);
              IVar70 = 0x10;
              local_155c = local_156c;
              uStack_1554 = local_1564;
              IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_156c
                                     ,auStack_c24,0x10);
              if (IVar32 == 0) goto LAB_00031962;
              iVar34 = *(int *)local_1564;
              goto LAB_0003179a;
            }
          }
LAB_0003173a:
          uVar80 = uVar80 + 1;
        } while (uVar80 < local_17b4);
        local_17b4 = _objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_1544,
                                   auStack_be4,0x10);
      } while (local_17b4 != 0);
    }
    goto LAB_00031962;
  }
  goto LAB_00031ba6;
LAB_0003179a:
  do {
    uVar80 = 0;
    do {
      if (*(int *)local_1564 != iVar34) {
        _objc_enumerationMutation(IVar45);
      }
      IVar75 = *(ID *)(local_156c._4_4_ + uVar80 * 4);
      if ((IVar75 != IVar69) &&
         (iVar35 = *(int *)puVar15, *(int *)(IVar75 + iVar35) == *(int *)(IVar69 + iVar35))) {
        *(undefined4 *)(IVar75 + *(int *)puVar10) = 1;
        *(undefined4 *)(IVar75 + *(int *)puVar16) = 0x3f4ccccd;
        _objc_msgSend(param_1,"releaseAllRopesForObject:",iVar64,IVar69,IVar70);
        IVar32 = _objc_msgSend((ID)&objc::class_t::CTRPreferences,"getIntForKey:",
                               *(undefined4 *)puVar20);
        _objc_msgSend((ID)&objc::class_t::CTRPreferences,"setInt:forKey:",IVar32 + 1,
                      *(undefined4 *)puVar20);
        if (IVar32 + 1 == 200) {
          IVar70 = _objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:","SPUsingMode");
          IVar32 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                                 &cf__Magician_,IVar70);
          _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",&cf_1515796440
                        ,IVar32);
        }
        iVar34 = *(int *)puVar12;
        fVar87 = (float)FUN_0007b494(*(undefined4 *)(*(int *)(iVar64 + *(int *)puVar63) + iVar34),
                                     *(undefined4 *)
                                      (iVar34 + *(int *)(iVar64 + *(int *)puVar63) + 4));
        *(float *)(*(int *)puVar8 + iVar64) = (float)((double)fVar87 * auVar124._0_8_);
        if (*puVar7 != 0 || *puVar26 != 0) {
          pdVar44 = (double *)&DAT_00031260;
          if ((*puVar7 & *puVar26) != 0) {
            pdVar44 = (double *)&DAT_00031268;
          }
          *(float *)(*(int *)puVar8 + iVar64) =
               (float)(*pdVar44 * (double)*(float *)(*(int *)puVar8 + iVar64));
        }
        *(ID *)(iVar64 + *(int *)puVar9) = IVar75;
        _objc_msgSend(*(ID *)(IVar69 + *(int *)puVar17),"playTimeline:",0,puVar8,IVar70);
        *(undefined1 *)(*(int *)(IVar69 + *(int *)puVar17) + iVar65) = 1;
        _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x4c);
        _objc_msgSend(*(ID *)(param_1 + iVar62),"callObject:Selector:Param:afterDelay:",param_1,
                      "teleport:",iVar64,0x3dcccccd);
        goto LAB_00031962;
      }
      uVar80 = uVar80 + 1;
    } while (uVar80 < IVar32);
    IVar70 = 0x10;
    IVar32 = _objc_msgSend(IVar45,"countByEnumeratingWithState:objects:count:",&local_156c,
                           auStack_c24,0x10);
  } while (IVar32 != 0);
LAB_00031962:
  uVar83 = uVar83 + 1;
  if (local_180c <= uVar83) goto code_r0x00031972;
  goto LAB_0003145e;
code_r0x00031972:
  local_180c = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_14fc,
                             auStack_b64,0x10);
  if (local_180c == 0) goto LAB_00031ba6;
  goto LAB_0003145c;
LAB_00032b9c:
  auVar120._0_8_ = uVar129;
  goto LAB_00032bb8;
code_r0x00032b74:
  auVar120._0_8_ = auVar119._0_8_;
LAB_00032bb8:
  *(undefined4 *)(IVar69 + *(int *)puVar10) = 0;
LAB_00032e40:
  local_165c = 0;
  uStack_1654 = 0;
  local_166c = 0;
  local_1664 = 0;
  IVar32 = *(ID *)(param_1 + iVar29);
  uVar135 = 0x10;
  local_17e4 = (char *)_objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",&local_166c
                                     ,auStack_da4,0x10);
  if (local_17e4 != (char *)0x0) {
    uVar129 = FloatVectorAdd(auVar124._0_8_,auVar124._0_8_,2);
    auVar109._0_8_ = FloatVectorSub(auVar120._8_8_,CONCAT44(uVar134,uVar134),2,0x20);
    iVar64 = *(int *)local_1664;
    auVar120._0_8_ = FloatVectorSub(auVar124._8_8_,CONCAT44(local_17bc,local_17bc),2,0x20);
    lVar90 = extraout_d0_08;
    lVar93 = extraout_d1_08;
    lVar96 = extraout_d2_03;
    lVar100 = extraout_d3_03;
    do {
      uVar80 = 0;
      do {
        if (*(int *)local_1664 != iVar64) {
          _objc_enumerationMutation(IVar32);
          lVar100 = (ulonglong)extraout_s7_09 << 0x20;
          lVar96 = (ulonglong)extraout_s5_10 << 0x20;
          lVar93 = (ulonglong)extraout_s3_28 << 0x20;
          lVar90 = (ulonglong)extraout_s1_33 << 0x20;
        }
        if ((int)local_17b8 < 1) {
LAB_00033004:
          *(undefined4 *)(IVar69 + *(int *)puVar10) = 0;
        }
        else {
          uVar84 = 0;
          iVar36 = *(int *)(local_166c._4_4_ + uVar80 * 4);
          iVar67 = 0;
          do {
            uVar131 = FixedToFP(CONCAT44(iVar67,iVar67),0,0,0,0x20);
            auVar120._8_8_ = FloatVectorMult(unaff_d15,uVar131,2,0x20);
            auVar124._8_8_ = FloatVectorMult(auVar109._8_8_,uVar131,2,0x20);
            uVar132 = FloatVectorAdd(auVar120._8_8_,
                                     CONCAT44((int)((ulonglong)lVar93 >> 0x20),
                                              ((undefined4 *)(*(int *)puVar11 + IVar69))[1]),2);
            uVar131 = FloatVectorAdd(auVar124._8_8_,
                                     CONCAT44((int)((ulonglong)lVar90 >> 0x20),
                                              *(undefined4 *)(*(int *)puVar11 + IVar69)),2);
            uVar99 = FloatVectorAdd(auVar124._8_8_,
                                    CONCAT44((int)((ulonglong)lVar96 >> 0x20),
                                             *(undefined4 *)(IVar69 + *(int *)puVar12)),2);
            uVar101 = FloatVectorAdd(auVar120._8_8_,
                                     CONCAT44((int)((ulonglong)lVar100 >> 0x20),
                                              ((undefined4 *)(IVar69 + *(int *)puVar12))[1]),2);
            puVar31 = (undefined4 *)(*(int *)puVar25 + *(int *)(iVar36 + *(int *)puVar63));
            uVar98 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar131 >> 0x20),*puVar31),
                                    auVar124._0_8_,2,0x20);
            uVar95 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar132 >> 0x20),puVar31[1]),
                                    auVar124._0_8_,2,0x20);
            uVar135 = (undefined4)uVar129;
            iVar43 = FUN_000b85bc((int)uVar98,(int)uVar131,(int)uVar132,(int)uVar99,(int)uVar101,
                                  (int)uVar98,(int)uVar95,uVar135,uVar135);
            if (iVar43 == 0) {
              uVar131 = FloatVectorAdd(auVar124._8_8_,
                                       CONCAT44(extraout_s1_34,
                                                *(undefined4 *)(*(int *)puVar8 + IVar69)),2);
              uVar132 = FloatVectorAdd(auVar120._8_8_,
                                       CONCAT44(extraout_s3_29,
                                                ((undefined4 *)(*(int *)puVar8 + IVar69))[1]),2);
              uVar99 = FloatVectorAdd(auVar124._8_8_,
                                      CONCAT44(extraout_s5_11,
                                               *(undefined4 *)(IVar69 + *(int *)puVar9)),2);
              uVar101 = FloatVectorAdd(auVar120._8_8_,
                                       CONCAT44(extraout_s7_10,
                                                ((undefined4 *)(IVar69 + *(int *)puVar9))[1]),2);
              puVar31 = (undefined4 *)(*(int *)(iVar36 + *(int *)puVar63) + *(int *)puVar25);
              uVar98 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar131 >> 0x20),*puVar31),
                                      auVar124._0_8_,2,0x20);
              uVar95 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar132 >> 0x20),puVar31[1]),
                                      auVar124._0_8_,2,0x20);
              uVar53 = FUN_000b85bc((int)uVar98,(int)uVar131,(int)uVar132,(int)uVar99,(int)uVar101,
                                    (int)uVar98,(int)uVar95,uVar135,uVar135);
              uVar92 = extraout_s1_35;
              uVar94 = extraout_s3_30;
              uVar97 = extraout_s5_12;
              uVar102 = extraout_s7_11;
            }
            else {
              uVar53 = 1;
              uVar92 = extraout_s1_34;
              uVar94 = extraout_s3_29;
              uVar97 = extraout_s5_11;
              uVar102 = extraout_s7_10;
            }
            lVar100 = (ulonglong)uVar102 << 0x20;
            lVar96 = (ulonglong)uVar97 << 0x20;
            lVar93 = (ulonglong)uVar94 << 0x20;
            lVar90 = (ulonglong)uVar92 << 0x20;
            iVar67 = iVar67 + 1;
            uVar84 = uVar84 | uVar53;
          } while (local_17b8 != (undefined4 *)iVar67);
          if ((uVar84 & 1) == 0) goto LAB_00033004;
          IVar70 = *(ID *)(iVar36 + *(int *)puVar63);
          if (IVar70 == 0) {
            local_1674 = 0;
            uVar131 = 0;
            local_1670 = 0;
            uVar98 = uVar131;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_1674,IVar70,"pos");
            uVar131 = CONCAT44(extraout_s1_36,local_1670);
            uVar98 = CONCAT44(extraout_s3_31,local_1674);
          }
          uVar98 = FloatVectorAdd(auVar120._0_8_,uVar98,2);
          uVar131 = FloatVectorAdd(auVar109._0_8_,uVar131,2);
          _objc_msgSend(IVar70,"setPos:",(int)uVar98,(int)uVar131);
          IVar70 = *(ID *)(iVar36 + *(int *)puVar63);
          if (IVar70 == 0) {
            local_167c = 0;
            uVar131 = 0;
            local_1678 = 0;
            uVar98 = uVar131;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_167c,IVar70,"prevPos");
            uVar131 = CONCAT44(extraout_s1_37,local_1678);
            uVar98 = CONCAT44(extraout_s3_32,local_167c);
          }
          uVar98 = FloatVectorAdd(auVar120._0_8_,uVar98,2);
          uVar131 = FloatVectorAdd(auVar109._0_8_,uVar131,2);
          _objc_msgSend(IVar70,"setPrevPos:",(int)uVar98,(int)uVar131);
          _objc_msgSend(param_1,"handleBounce:Pt:Delta:",in_r2,IVar69,
                        *(undefined4 *)(iVar36 + *(int *)puVar63),in_r2);
          lVar90 = extraout_d0_09;
          lVar93 = extraout_d1_09;
          lVar96 = extraout_d2_04;
          lVar100 = extraout_d3_04;
        }
        uVar80 = uVar80 + 1;
      } while (uVar80 < local_17e4);
      uVar135 = 0x10;
      local_17e4 = (char *)_objc_msgSend(IVar32,"countByEnumeratingWithState:objects:count:",
                                         &local_166c,auStack_da4,0x10);
      lVar90 = extraout_d0_10;
      lVar93 = extraout_d1_10;
      lVar96 = extraout_d2_05;
      lVar100 = extraout_d3_05;
    } while (local_17e4 != (char *)0x0);
  }
  if (IVar69 == 0) {
    local_1684 = 0;
    local_1680 = 0;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_1684,IVar69,"position");
  }
  _objc_msgSend(IVar69,"setPrevPosition2:",local_1684,local_1680,uVar135);
  uVar83 = uVar83 + 1;
  if (local_1844 <= uVar83) goto code_r0x000330fc;
  goto LAB_00032676;
code_r0x000330fc:
  uVar135 = 0x10;
  local_1844 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_160c,
                             auStack_d64,0x10);
  if (local_1844 == 0) goto LAB_00033116;
  goto LAB_00032674;
LAB_000319c2:
  do {
    uVar83 = 0;
    do {
      if (*(int *)local_151c != iVar72) {
        _objc_enumerationMutation(IVar28);
      }
      IVar45 = *(ID *)(local_1524._4_4_ + uVar83 * 4);
      if ((IVar45 != IVar69) &&
         (iVar58 = *(int *)puVar15, *(int *)(IVar45 + iVar58) == *(int *)(IVar69 + iVar58))) {
        *(undefined4 *)(IVar45 + *(int *)puVar10) = 1;
        *(undefined4 *)(IVar45 + *(int *)puVar16) = 0x3f4ccccd;
        _objc_msgSend(param_1,"releaseAllRopes:",0,0x3f4ccccd,IVar70);
        IVar28 = _objc_msgSend((ID)&objc::class_t::Preferences,"getIntForKey:",
                               *(undefined4 *)puVar20);
        _objc_msgSend((ID)&objc::class_t::Preferences,"setInt:forKey:",IVar28 + 1,
                      *(undefined4 *)puVar20);
        if (IVar28 + 1 == 200) {
          IVar70 = _objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:","SPUsingMode");
          IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                                 &cf__Magician_,IVar70);
          _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",&cf_1515796440
                        ,IVar28);
        }
        iVar58 = *(int *)puVar12;
        iVar72 = *(int *)(*(int *)(param_1 + iVar40) + *(int *)puVar63);
        fVar87 = (float)FUN_0007b494(*(undefined4 *)(iVar72 + iVar58),
                                     *(undefined4 *)(iVar72 + iVar58 + 4));
        *(float *)(*(int *)puVar8 + *(int *)(param_1 + iVar40)) =
             (float)((double)fVar87 * auVar124._0_8_);
        if (*puVar7 != 0 || *puVar26 != 0) {
          pdVar44 = (double *)&DAT_00031260;
          pfVar37 = (float *)(*(int *)(param_1 + iVar40) + *(int *)puVar8);
          if ((*puVar7 & *puVar26) != 0) {
            pdVar44 = (double *)&DAT_00031268;
          }
          *pfVar37 = (float)(*pdVar44 * (double)*pfVar37);
        }
        *(ID *)(*(int *)(param_1 + iVar40) + *(int *)puVar9) = IVar45;
        _objc_msgSend(*(ID *)(IVar69 + *(int *)puVar17),"playTimeline:",0,param_1,IVar70);
        *(undefined1 *)(*(int *)(IVar69 + *(int *)puVar17) + iVar65) = 1;
        _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x4c);
        _objc_msgSend(*(ID *)(param_1 + iVar62),"callObject:Selector:Param:afterDelay:",param_1,
                      "teleport:",*(undefined4 *)(param_1 + iVar40),0x3dcccccd);
        goto LAB_00031ba6;
      }
      uVar83 = uVar83 + 1;
    } while (uVar83 < IVar32);
    IVar70 = 0x10;
    IVar32 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1524,
                           auStack_ba4,0x10);
  } while (IVar32 != 0);
LAB_00031ba6:
  local_158c = auVar103._0_8_;
  local_1584 = auVar103._8_8_;
  IVar69 = *(ID *)(param_1 + razors);
  local_157c = local_158c;
  uStack_1574 = local_1584;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_158c,auStack_c64
                         ,0x10);
  if (IVar28 != 0) {
    iVar72 = *(int *)local_1584;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_1584 != iVar72) {
          _objc_enumerationMutation(IVar69);
        }
        IVar32 = *(ID *)(local_158c._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar32,"update:",in_r2);
        uVar135 = 0;
        uVar88 = 0;
        uVar134 = 0;
        _objc_msgSend(param_1,"cutWithRazor:OrLine1:Line2:Immediate:",IVar32,0,0,0,0,0);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_158c,
                             auStack_c64,0x10,uVar135,uVar88,uVar134);
    } while (IVar28 != 0);
  }
  iVar72 = spikes;
  local_15ac = auVar103._0_8_;
  local_15a4 = auVar103._8_8_;
  IVar69 = *(ID *)(param_1 + spikes);
  auVar120 = auVar103;
  local_159c = local_15ac;
  uStack_1594 = local_15a4;
  IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_15ac,auStack_ca4
                         ,0x10);
  if (IVar28 != 0) {
    iVar40 = *(int *)local_15a4;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_15a4 != iVar40) {
          _objc_enumerationMutation(IVar69);
        }
        _objc_msgSend(*(ID *)(local_15ac._4_4_ + uVar83 * 4),"update:",in_r2);
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar28);
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_15ac,
                             auStack_ca4,0x10);
    } while (IVar28 != 0);
  }
  iVar40 = activeSuperPower;
  auVar109._0_8_ = auVar103._0_8_;
  if ((*puVar7 & *puVar26) == 0) {
    auVar109._8_8_ = 0x4120000041200000;
    if (*puVar7 != 0 || *puVar26 != 0) {
      auVar109._8_4_ = 20.0;
      auVar109._12_4_ = 0x41200000;
    }
  }
  else {
    auVar109._12_4_ = auVar103._12_4_;
    auVar109._8_4_ = 40.0;
  }
  uVar129 = auVar120._0_8_;
  if ((*(byte *)(param_1 + activeSuperPower) & 1) == 0) {
    if (*(char *)(param_1 + isCandyInLantern) == '\0') {
      IVar28 = *(ID *)(param_1 + iVar72);
      uVar135 = 0x10;
      local_15ec = uVar129;
      local_15e4 = auVar120._8_8_;
      local_15dc = uVar129;
      uStack_15d4 = auVar120._8_8_;
      local_17b4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_15ec,
                                 auStack_d24,0x10);
      iVar74 = noCandyR;
      iVar79 = noCandyL;
      iVar66 = candyBubbleR;
      iVar43 = candyBubbleL;
      iVar67 = candyBubble;
      iVar36 = candyR;
      iVar64 = candyL;
      iVar35 = candy;
      iVar34 = boxGaps;
      iVar33 = gravityNormal;
      iVar65 = gravityButton;
      iVar58 = aniPool;
      iVar72 = restartState;
      puVar12 = PTR_electroOn_00320c68;
      puVar11 = PTR_electro_00320c64;
      puVar10 = PTR_gravity_00320bfc;
      puVar9 = PTR_angle_00320bf8;
      puVar8 = PTR_prevPos_00320b44;
      puVar63 = PTR_matPoint_00320ad8;
      if (local_17b4 != 0) {
        iVar46 = *(int *)local_15e4;
        iVar49 = *(int *)PTR_y_00320968;
        iVar50 = *(int *)PTR_x_00320964;
        do {
          uVar83 = 0;
          do {
            if (*(int *)local_15e4 != iVar46) {
              _objc_enumerationMutation(IVar28);
            }
            IVar69 = *(ID *)(local_15ec._4_4_ + uVar83 * 4);
            if ((*(char *)(IVar69 + *(int *)puVar11) == '\0') ||
               (*(char *)(IVar69 + *(int *)puVar12) != '\0')) {
              uVar88 = auVar109._8_4_;
              if (*(int *)(param_1 + iVar82) == 2) {
                iVar51 = *(int *)(*(int *)(param_1 + iVar35) + *(int *)puVar63);
                uVar135 = *(undefined4 *)(iVar51 + *(int *)puVar8);
                IVar69 = _objc_msgSend(IVar69,"isHittingRectWithPos:PrevPos:Size:",
                                       *(undefined4 *)(iVar51 + *(int *)puVar25),
                                       *(undefined4 *)(*(int *)puVar25 + iVar51 + 4),uVar135,
                                       *(undefined4 *)(iVar51 + *(int *)puVar8 + 4),uVar88);
                if (((IVar69 & 0xff) != 0) && (*(char *)(param_1 + iVar77) != '\x01')) {
                  iVar51 = 0;
                  bVar86 = false;
                  goto LAB_00032320;
                }
              }
              else {
                if (*(char *)(param_1 + iVar79) == '\0') {
                  iVar51 = *(int *)(*(int *)(param_1 + iVar64) + *(int *)puVar63);
                  IVar32 = _objc_msgSend(IVar69,"isHittingRectWithCenter:Size:",
                                         *(undefined4 *)(iVar51 + *(int *)puVar25),
                                         *(undefined4 *)(iVar51 + *(int *)puVar25 + 4),uVar88);
                  iVar51 = 0;
                  uVar135 = uVar88;
                  if ((IVar32 & 0xff) != 0) {
                    iVar51 = 1;
                  }
                }
                else {
                  iVar51 = 0;
                }
                if (*(char *)(param_1 + iVar74) == '\0') {
                  iVar52 = *(int *)(*(int *)(param_1 + iVar36) + *(int *)puVar63);
                  uVar135 = auVar109._8_4_;
                  IVar69 = _objc_msgSend(IVar69,"isHittingRectWithCenter:Size:",
                                         *(undefined4 *)(iVar52 + *(int *)puVar25),
                                         *(undefined4 *)(iVar52 + *(int *)puVar25 + 4),uVar135);
                  bVar86 = false;
                  if ((IVar69 & 0xff) != 0) {
                    bVar86 = true;
                  }
                }
                else {
                  bVar86 = false;
                }
                if (iVar51 != 0 || bVar86) {
LAB_00032320:
                  if (*(int *)(param_1 + iVar82) == 2) {
                    iVar52 = iVar67;
LAB_0003234a:
                    if (*(int *)(param_1 + iVar52) != 0) {
                      _objc_msgSend(param_1,"popBubble:",*(int *)(param_1 + iVar52),param_1,uVar135)
                      ;
                    }
                  }
                  else {
                    if ((iVar51 == 1) && (*(int *)(param_1 + iVar43) != 0)) {
                      _objc_msgSend(param_1,"popBubble:",*(int *)(param_1 + iVar43),param_1,uVar135)
                      ;
                    }
                    if (bVar86) {
                      iVar52 = iVar66;
                      goto LAB_0003234a;
                    }
                  }
                  IVar69 = _objc_msgSend((ID)&objc::class_t::Image,"createWithResID:",0xdb,param_1,
                                         uVar135);
                  _objc_msgSend(IVar69,"doRestoreCutTransparency");
                  IVar32 = _objc_msgSend((ID)&objc::class_t::CandyBreak,"allocAndAutorelease");
                  IVar69 = _objc_msgSend(IVar32,"initWithTotalParticles:andImageGrid:",5,IVar69);
                  if ((*(int *)(param_1 + iVar65) != 0) && (*(char *)(param_1 + iVar33) == '\0')) {
                    *(undefined4 *)(*(int *)puVar10 + IVar69 + 4) = 0xc3fa0000;
                    *(undefined4 *)(IVar69 + *(int *)puVar9) = 0x42b40000;
                  }
                  _objc_msgSend(IVar69,"setParticlesDelegate:",*(undefined4 *)(param_1 + iVar58));
                  if (*(int *)(param_1 + iVar82) == 2) {
                    *(undefined4 *)(iVar50 + IVar69) =
                         *(undefined4 *)
                          (*(int *)(*(int *)(param_1 + iVar35) + *(int *)puVar63) + *(int *)puVar25)
                    ;
                    *(undefined4 *)(iVar49 + IVar69) =
                         *(undefined4 *)
                          (*(int *)(*(int *)(param_1 + iVar35) + *(int *)puVar63) + *(int *)puVar25
                          + 4);
                    iVar52 = iVar77;
LAB_00032478:
                    *(undefined1 *)(param_1 + iVar52) = 1;
                  }
                  else {
                    if (iVar51 == 1) {
                      *(undefined4 *)(IVar69 + iVar50) =
                           *(undefined4 *)(*(int *)(param_1 + iVar64) + iVar50);
                      *(undefined4 *)(IVar69 + iVar49) =
                           *(undefined4 *)(*(int *)(param_1 + iVar64) + iVar49);
                      *(undefined1 *)(param_1 + iVar79) = 1;
                    }
                    if (bVar86) {
                      *(undefined4 *)(IVar69 + iVar50) =
                           *(undefined4 *)(*(int *)(param_1 + iVar36) + iVar50);
                      *(undefined4 *)(IVar69 + iVar49) =
                           *(undefined4 *)(*(int *)(param_1 + iVar36) + iVar49);
                      iVar52 = iVar74;
                      goto LAB_00032478;
                    }
                  }
                  _objc_msgSend(IVar69,"startSystem:",5);
                  _objc_msgSend(*(ID *)(param_1 + iVar58),"addChild:",IVar69);
                  _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x32);
                  _objc_msgSend(param_1,"releaseAllRopes:",iVar51);
                  if (*(int *)(param_1 + iVar72) != 0) {
                    _objc_msgSend(param_1,"postGameEventToFlurry:andAdditionalParams:",
                                  &cf_LEVSCR_LEVEL_LOST,0);
                    uVar135 = 0;
                    _objc_msgSend(*(ID *)(param_1 + iVar62),"callObject:Selector:Param:afterDelay:",
                                  param_1,"gameLost",0,0x3e99999a);
                  }
                  _objc_msgSend(*(ID *)(param_1 + iVar34),"releaseCandy");
                }
              }
            }
            uVar83 = uVar83 + 1;
          } while (uVar83 < local_17b4);
          uVar135 = 0x10;
          local_17b4 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_15ec
                                     ,auStack_d24,0x10);
        } while (local_17b4 != 0);
      }
    }
  }
  else if (*(char *)(param_1 + isCandyInLantern) == '\0') {
    IVar28 = *(ID *)(param_1 + iVar72);
    local_15cc = uVar129;
    local_15c4 = auVar120._8_8_;
    local_15bc = uVar129;
    uStack_15b4 = auVar120._8_8_;
    IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_15cc,
                           auStack_ce4,0x10);
    iVar34 = noCandyR;
    iVar33 = noCandyL;
    iVar65 = candyR;
    iVar58 = candyL;
    iVar72 = candy;
    puVar10 = PTR_skip_00320c84;
    puVar9 = PTR_electroOn_00320c68;
    puVar8 = PTR_electro_00320c64;
    puVar63 = PTR_matPoint_00320ad8;
    if (IVar69 != 0) {
      iVar35 = *(int *)local_15c4;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_15c4 != iVar35) {
            _objc_enumerationMutation(IVar28);
          }
          IVar32 = *(ID *)(local_15cc._4_4_ + uVar83 * 4);
          if ((*(char *)(IVar32 + *(int *)puVar8) == '\0') ||
             (*(char *)(IVar32 + *(int *)puVar9) != '\0')) {
            if (*(int *)(param_1 + iVar82) == 2) {
              iVar64 = *(int *)(*(int *)(param_1 + iVar72) + *(int *)puVar63);
              IVar70 = _objc_msgSend(IVar32,"isHittingRectWithCenter:Size:",
                                     *(undefined4 *)(iVar64 + *(int *)puVar25),
                                     *(undefined4 *)(iVar64 + *(int *)puVar25 + 4),auVar109._8_4_);
              if (((IVar70 & 0xff) == 0) || (*(char *)(param_1 + iVar77) != '\0')) {
LAB_00031f5c:
                *(undefined1 *)(IVar32 + *(int *)puVar10) = 0;
              }
              else {
                _objc_msgSend(param_1,"handleSpikeSuperpowerBounce:Pt:Delta:",in_r2,IVar32,
                              *(undefined4 *)(*(int *)(param_1 + iVar72) + *(int *)puVar63),in_r2);
              }
            }
            else {
              iVar64 = *(int *)(*(int *)(param_1 + iVar58) + *(int *)puVar63);
              IVar70 = _objc_msgSend(IVar32,"isHittingRectWithCenter:Size:",
                                     *(undefined4 *)(iVar64 + *(int *)puVar25),
                                     *(undefined4 *)(iVar64 + *(int *)puVar25 + 4),auVar109._8_4_);
              if ((IVar70 & 0xff) == 0) {
                bVar86 = false;
              }
              else if (*(char *)(param_1 + iVar33) == '\0') {
                _objc_msgSend(param_1,"handleSpikeSuperpowerBounce:Pt:Delta:",in_r2,IVar32,
                              *(undefined4 *)(*(int *)(param_1 + iVar58) + *(int *)puVar63),in_r2);
                bVar86 = true;
              }
              else {
                bVar86 = false;
              }
              iVar64 = *(int *)(*(int *)(param_1 + iVar65) + *(int *)puVar63);
              IVar70 = _objc_msgSend(IVar32,"isHittingRectWithCenter:Size:",
                                     *(undefined4 *)(iVar64 + *(int *)puVar25),
                                     *(undefined4 *)(iVar64 + *(int *)puVar25 + 4),auVar109._8_4_);
              if (((IVar70 & 0xff) == 0) || (*(char *)(param_1 + iVar34) != '\0')) {
                if (!bVar86) goto LAB_00031f5c;
              }
              else {
                _objc_msgSend(param_1,"handleSpikeSuperpowerBounce:Pt:Delta:",in_r2,IVar32,
                              *(undefined4 *)(*(int *)(param_1 + iVar65) + *(int *)puVar63),in_r2);
              }
            }
          }
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar69);
        IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_15cc,
                               auStack_ce4,0x10);
      } while (IVar69 != 0);
    }
  }
  local_160c = auVar120._0_8_;
  local_1604 = auVar120._8_8_;
  IVar28 = *(ID *)(param_1 + bouncers);
  uVar135 = 0x10;
  local_15fc = local_160c;
  uStack_15f4 = local_1604;
  local_1844 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_160c,
                             auStack_d64,0x10);
  iVar34 = noCandyR;
  iVar33 = noCandyL;
  iVar65 = candyR;
  iVar58 = candyL;
  iVar72 = candy;
  puVar12 = PTR_t2_00320af8;
  puVar11 = PTR_t1_00320af4;
  puVar10 = PTR_skip_00320af0;
  puVar9 = PTR_b2_00320aec;
  puVar8 = PTR_b1_00320ae8;
  puVar63 = PTR_matPoint_00320ad8;
  if (local_1844 != 0) {
    iVar35 = *(int *)local_1604;
LAB_00032674:
    uVar83 = 0;
LAB_00032676:
    if (*(int *)local_1604 != iVar35) {
      _objc_enumerationMutation(IVar28);
    }
    IVar69 = *(ID *)(local_160c._4_4_ + uVar83 * 4);
    _objc_msgSend(IVar69,"update:",in_r2);
    uVar129 = auVar120._0_8_;
    uVar131 = auVar124._0_8_;
    if (IVar69 == 0) {
      local_161c = 0;
      auVar120._8_8_ = 0;
      local_1614 = 0;
      local_1618 = 0;
      local_1610 = 0;
      uVar98 = auVar120._8_8_;
      uVar132 = auVar120._8_8_;
      uVar95 = auVar120._8_8_;
    }
    else {
      _objc_msgSend_stret((undefined *)&local_1614,IVar69,"position");
      _objc_msgSend_stret((undefined *)&local_161c,IVar69,"prevPosition2");
      uVar129 = auVar120._0_8_;
      uVar131 = auVar124._0_8_;
      auVar120._8_8_ = CONCAT44(extraout_s1_20,local_1618);
      uVar98 = CONCAT44(extraout_s3_15,local_161c);
      uVar132 = CONCAT44(extraout_s5_02,local_1610);
      uVar95 = CONCAT44(extraout_s7_01,local_1614);
    }
    auVar125._8_8_ = FloatVectorSub(uVar95,uVar98,2,0x20);
    auVar125._0_8_ = uVar131;
    auVar120._8_8_ = FloatVectorSub(uVar132,auVar120._8_8_,2,0x20);
    auVar120._0_8_ = uVar129;
    fVar87 = (float)FUN_0007b494((int)auVar125._8_8_,(int)auVar120._8_8_);
    lVar90 = 0x3f8000003f800000;
    if (1.0 <= fVar87) {
      uVar129 = FPToFixed(CONCAT44(fVar87,fVar87),0,0,3,0x20);
      lVar90 = FixedToFP(uVar129,0,0,0,0x20);
      local_17b8 = (undefined4 *)uVar129;
      unaff_d15 = CONCAT44((int)((ulonglong)unaff_d15 >> 0x20),auVar120._8_4_ / (float)lVar90);
      auVar109._8_4_ = auVar125._8_4_ / (float)lVar90;
    }
    else {
      uVar129 = 0;
      local_17b8 = (undefined4 *)0x1;
      auVar109._8_8_ = 0;
      unaff_d15 = uVar129;
    }
    uVar135 = (undefined4)((ulonglong)uVar129 >> 0x20);
    lVar93 = CONCAT44(uVar135,0x42a00000);
    auVar124._8_8_ = auVar125._8_8_;
    auVar124._0_8_ = lVar93;
    if ((*puVar7 & *puVar26) == 0) {
      auVar124._0_8_ = 0x41a0000041a00000;
      lVar93 = CONCAT44(uVar135,0x42200000);
      if (*puVar7 != 0 || *puVar26 != 0) {
        auVar124._0_4_ = 0x42200000;
      }
    }
    uVar129 = auVar124._0_8_;
    if (*(int *)(param_1 + iVar82) == 2) {
      if ((int)local_17b8 < 1) goto LAB_000329f4;
      auVar109._0_8_ = FloatVectorAdd(uVar129,uVar129,2);
      iVar64 = 0;
      uVar135 = extraout_s5_03;
      uVar88 = extraout_s7_02;
      do {
        uVar129 = FixedToFP(CONCAT44(iVar64,iVar64),0,0,0,0x20);
        auVar117._0_8_ = FloatVectorMult(auVar109._8_8_,uVar129,2,0x20);
        auVar117._8_8_ = FloatVectorMult(unaff_d15,uVar129,2,0x20);
        uVar98 = FloatVectorAdd(auVar117._8_8_,
                                CONCAT44((int)((ulonglong)lVar90 >> 0x20),
                                         ((undefined4 *)(*(int *)puVar11 + IVar69))[1]),2);
        uVar95 = FloatVectorAdd(auVar117._0_8_,
                                CONCAT44(uVar135,*(undefined4 *)(IVar69 + *(int *)puVar12)),2);
        uVar129 = FloatVectorAdd(auVar117._0_8_,
                                 CONCAT44((int)((ulonglong)lVar93 >> 0x20),
                                          *(undefined4 *)(*(int *)puVar11 + IVar69)),2);
        uVar99 = FloatVectorAdd(auVar117._8_8_,
                                CONCAT44(uVar88,((undefined4 *)(IVar69 + *(int *)puVar12))[1]),2);
        puVar31 = (undefined4 *)
                  (*(int *)(*(int *)(param_1 + iVar72) + *(int *)puVar63) + *(int *)puVar25);
        uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_
                                 ,2,0x20);
        uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),
                                 auVar124._0_8_,2,0x20);
        iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                              (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
        auVar123 = auVar117._0_12_;
        if (iVar36 != 0) {
LAB_000329fe:
          uVar129 = auVar123._0_8_;
          uVar134 = auVar123._8_4_;
          local_17bc = auVar123._0_4_;
          if (*(char *)(param_1 + iVar77) == '\x01') goto LAB_00032b9c;
          goto LAB_00032baa;
        }
        uVar129 = FloatVectorAdd(auVar117._0_8_,
                                 CONCAT44(extraout_s1_21,*(undefined4 *)(*(int *)puVar8 + IVar69)),2
                                );
        uVar98 = FloatVectorAdd(auVar117._8_8_,
                                CONCAT44(extraout_s3_16,((undefined4 *)(*(int *)puVar8 + IVar69))[1]
                                        ),2);
        uVar95 = FloatVectorAdd(auVar117._0_8_,
                                CONCAT44(extraout_s5_04,*(undefined4 *)(IVar69 + *(int *)puVar9)),2)
        ;
        uVar99 = FloatVectorAdd(auVar117._8_8_,
                                CONCAT44(extraout_s7_03,((undefined4 *)(IVar69 + *(int *)puVar9))[1]
                                        ),2);
        puVar31 = (undefined4 *)
                  (*(int *)(*(int *)(param_1 + iVar72) + *(int *)puVar63) + *(int *)puVar25);
        uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_
                                 ,2,0x20);
        uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),
                                 auVar124._0_8_,2,0x20);
        iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                              (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
        auVar123 = auVar117._0_12_;
        lVar90 = (ulonglong)extraout_s3_17 << 0x20;
        lVar93 = (ulonglong)extraout_s1_22 << 0x20;
        if (iVar36 == 1) goto LAB_000329fe;
        iVar64 = iVar64 + 1;
        uVar135 = extraout_s5_05;
        uVar88 = extraout_s7_04;
      } while (iVar64 < (int)local_17b8);
      local_17bc = 0;
      uVar134 = 0;
      auVar120._0_8_ = auVar117._0_8_;
      goto LAB_00032bb8;
    }
    if ((int)local_17b8 < 1) {
LAB_000329f4:
      uVar134 = 0;
      local_17bc = 0;
      goto LAB_00032bb8;
    }
    auVar109._0_8_ = FloatVectorAdd(uVar129,uVar129,2);
    iVar64 = 0;
    uVar135 = extraout_s5_03;
    uVar88 = extraout_s7_02;
    do {
      uVar129 = FixedToFP(CONCAT44(iVar64,iVar64),0,0,0,0x20);
      auVar118._0_8_ = FloatVectorMult(auVar109._8_8_,uVar129,2,0x20);
      auVar118._8_8_ = FloatVectorMult(unaff_d15,uVar129,2,0x20);
      uVar98 = FloatVectorAdd(auVar118._8_8_,
                              CONCAT44((int)((ulonglong)lVar90 >> 0x20),
                                       ((undefined4 *)(*(int *)puVar11 + IVar69))[1]),2);
      uVar95 = FloatVectorAdd(auVar118._0_8_,
                              CONCAT44(uVar135,*(undefined4 *)(IVar69 + *(int *)puVar12)),2);
      uVar129 = FloatVectorAdd(auVar118._0_8_,
                               CONCAT44((int)((ulonglong)lVar93 >> 0x20),
                                        *(undefined4 *)(*(int *)puVar11 + IVar69)),2);
      uVar99 = FloatVectorAdd(auVar118._8_8_,
                              CONCAT44(uVar88,((undefined4 *)(IVar69 + *(int *)puVar12))[1]),2);
      puVar31 = (undefined4 *)
                (*(int *)(*(int *)(param_1 + iVar58) + *(int *)puVar63) + *(int *)puVar25);
      uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_,2
                               ,0x20);
      uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),auVar124._0_8_,
                               2,0x20);
      iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                            (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
      auVar123 = auVar118._0_12_;
      lVar90 = (ulonglong)extraout_s3_18 << 0x20;
      lVar93 = (ulonglong)extraout_s1_23 << 0x20;
      uVar135 = extraout_s5_06;
      uVar88 = extraout_s7_05;
      if (iVar36 != 0) {
LAB_00032a20:
        uVar129 = auVar123._0_8_;
        uVar134 = auVar123._8_4_;
        local_17bc = auVar123._0_4_;
        if (*(char *)(param_1 + iVar33) != '\0') goto LAB_00032a3e;
        bVar86 = true;
        goto LAB_00032bc4;
      }
      uVar129 = FloatVectorAdd(auVar118._0_8_,
                               CONCAT44(extraout_s1_23,*(undefined4 *)(*(int *)puVar8 + IVar69)),2);
      uVar98 = FloatVectorAdd(auVar118._8_8_,
                              CONCAT44(extraout_s3_18,((undefined4 *)(*(int *)puVar8 + IVar69))[1]),
                              2);
      uVar95 = FloatVectorAdd(auVar118._0_8_,
                              CONCAT44(extraout_s5_06,*(undefined4 *)(IVar69 + *(int *)puVar9)),2);
      uVar99 = FloatVectorAdd(auVar118._8_8_,
                              CONCAT44(extraout_s7_05,((undefined4 *)(IVar69 + *(int *)puVar9))[1]),
                              2);
      puVar31 = (undefined4 *)
                (*(int *)(*(int *)(param_1 + iVar58) + *(int *)puVar63) + *(int *)puVar25);
      uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_,2
                               ,0x20);
      uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),auVar124._0_8_,
                               2,0x20);
      iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                            (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
      auVar123 = auVar118._0_12_;
      uVar129 = auVar118._0_8_;
      lVar90 = (ulonglong)extraout_s3_19 << 0x20;
      lVar93 = (ulonglong)extraout_s1_24 << 0x20;
      uVar135 = extraout_s5_07;
      uVar88 = extraout_s7_06;
      if (iVar36 == 1) goto LAB_00032a20;
      iVar64 = iVar64 + 1;
    } while (iVar64 < (int)local_17b8);
    uVar134 = 0;
    local_17bc = 0;
LAB_00032a3e:
    auVar120._0_8_ = uVar129;
    if ((int)local_17b8 < 1) goto LAB_00032bb8;
    auVar109._0_8_ = FloatVectorAdd(auVar124._0_8_,auVar124._0_8_,2);
    iVar64 = 0;
    while( true ) {
      uVar129 = FixedToFP(CONCAT44(iVar64,iVar64),0,0,0,0x20);
      auVar119._0_8_ = FloatVectorMult(auVar109._8_8_,uVar129,2,0x20);
      auVar119._8_8_ = FloatVectorMult(unaff_d15,uVar129,2,0x20);
      uVar98 = FloatVectorAdd(auVar119._8_8_,
                              CONCAT44((int)((ulonglong)lVar90 >> 0x20),
                                       ((undefined4 *)(*(int *)puVar11 + IVar69))[1]),2);
      uVar95 = FloatVectorAdd(auVar119._0_8_,
                              CONCAT44(uVar135,*(undefined4 *)(IVar69 + *(int *)puVar12)),2);
      uVar129 = FloatVectorAdd(auVar119._0_8_,
                               CONCAT44((int)((ulonglong)lVar93 >> 0x20),
                                        *(undefined4 *)(*(int *)puVar11 + IVar69)),2);
      uVar99 = FloatVectorAdd(auVar119._8_8_,
                              CONCAT44(uVar88,((undefined4 *)(IVar69 + *(int *)puVar12))[1]),2);
      puVar31 = (undefined4 *)
                (*(int *)(*(int *)(param_1 + iVar65) + *(int *)puVar63) + *(int *)puVar25);
      uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_,2
                               ,0x20);
      uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),auVar124._0_8_,
                               2,0x20);
      iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                            (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
      auVar123 = auVar119._0_12_;
      if (iVar36 != 0) break;
      uVar129 = FloatVectorAdd(auVar119._0_8_,
                               CONCAT44(extraout_s1_25,*(undefined4 *)(*(int *)puVar8 + IVar69)),2);
      uVar98 = FloatVectorAdd(auVar119._8_8_,
                              CONCAT44(extraout_s3_20,((undefined4 *)(*(int *)puVar8 + IVar69))[1]),
                              2);
      uVar95 = FloatVectorAdd(auVar119._0_8_,
                              CONCAT44(extraout_s5_08,*(undefined4 *)(IVar69 + *(int *)puVar9)),2);
      uVar99 = FloatVectorAdd(auVar119._8_8_,
                              CONCAT44(extraout_s7_07,((undefined4 *)(IVar69 + *(int *)puVar9))[1]),
                              2);
      puVar31 = (undefined4 *)
                (*(int *)(*(int *)(param_1 + iVar65) + *(int *)puVar63) + *(int *)puVar25);
      uVar131 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),*puVar31),auVar124._0_8_,2
                               ,0x20);
      uVar132 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar98 >> 0x20),puVar31[1]),auVar124._0_8_,
                               2,0x20);
      iVar36 = FUN_000b85bc((int)uVar131,(int)uVar129,(int)uVar98,(int)uVar95,(int)uVar99,
                            (int)uVar131,(int)uVar132,auVar109._0_4_,auVar109._0_4_);
      auVar123 = auVar119._0_12_;
      lVar90 = (ulonglong)extraout_s3_21 << 0x20;
      lVar93 = (ulonglong)extraout_s1_26 << 0x20;
      if (iVar36 == 1) break;
      iVar64 = iVar64 + 1;
      uVar135 = extraout_s5_09;
      uVar88 = extraout_s7_08;
      if ((int)local_17b8 <= iVar64) goto code_r0x00032b74;
    }
    uVar129 = auVar123._0_8_;
    uVar134 = auVar123._8_4_;
    local_17bc = auVar123._0_4_;
    if (*(char *)(param_1 + iVar34) != '\0') goto LAB_00032b9c;
LAB_00032baa:
    bVar86 = false;
LAB_00032bc4:
    if (*(int *)(param_1 + iVar82) == 2) {
      IVar32 = *(ID *)(*(int *)(param_1 + iVar72) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_1644 = 0;
        local_1640 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_1644,IVar32,"pos");
        uVar131 = CONCAT44(extraout_s1_27,local_1640);
        uVar129 = CONCAT44(extraout_s3_22,local_1644);
      }
      auVar120._0_8_ = FloatVectorSub(auVar120._8_8_,CONCAT44(uVar134,uVar134),2,0x20);
      auVar109._0_8_ = FloatVectorSub(auVar124._8_8_,CONCAT44(local_17bc,local_17bc),2,0x20);
      uVar131 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      uVar129 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      _objc_msgSend(IVar32,"setPos:",(int)uVar129,(int)uVar131);
      IVar32 = *(ID *)(*(int *)(param_1 + iVar72) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_164c = 0;
        local_1648 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_164c,IVar32,"prevPos");
        uVar131 = CONCAT44(extraout_s1_30,local_1648);
        uVar129 = CONCAT44(extraout_s3_25,local_164c);
      }
      uVar98 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      uVar129 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      _objc_msgSend(IVar32,"setPrevPos:",(int)uVar98,(int)uVar129);
      iVar64 = iVar72;
    }
    else if (bVar86) {
      IVar32 = *(ID *)(*(int *)(param_1 + iVar58) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_1624 = 0;
        local_1620 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_1624,IVar32,"pos");
        uVar131 = CONCAT44(extraout_s1_28,local_1620);
        uVar129 = CONCAT44(extraout_s3_23,local_1624);
      }
      auVar120._0_8_ = FloatVectorSub(auVar120._8_8_,CONCAT44(uVar134,uVar134),2,0x20);
      auVar109._0_8_ = FloatVectorSub(auVar124._8_8_,CONCAT44(local_17bc,local_17bc),2,0x20);
      uVar131 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      uVar129 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      _objc_msgSend(IVar32,"setPos:",(int)uVar129,(int)uVar131);
      IVar32 = *(ID *)(*(int *)(param_1 + iVar58) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_162c = 0;
        local_1628 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_162c,IVar32,"prevPos");
        uVar131 = CONCAT44(extraout_s1_31,local_1628);
        uVar129 = CONCAT44(extraout_s3_26,local_162c);
      }
      uVar98 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      uVar129 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      _objc_msgSend(IVar32,"setPrevPos:",(int)uVar98,(int)uVar129);
      iVar64 = iVar58;
    }
    else {
      IVar32 = *(ID *)(*(int *)(param_1 + iVar65) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_1634 = 0;
        local_1630 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_1634,IVar32,"pos");
        uVar131 = CONCAT44(extraout_s1_29,local_1630);
        uVar129 = CONCAT44(extraout_s3_24,local_1634);
      }
      auVar120._0_8_ = FloatVectorSub(auVar120._8_8_,CONCAT44(uVar134,uVar134),2,0x20);
      auVar109._0_8_ = FloatVectorSub(auVar124._8_8_,CONCAT44(local_17bc,local_17bc),2,0x20);
      uVar131 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      uVar129 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      _objc_msgSend(IVar32,"setPos:",(int)uVar129,(int)uVar131);
      IVar32 = *(ID *)(*(int *)(param_1 + iVar65) + *(int *)puVar63);
      if (IVar32 == 0) {
        uVar131 = 0;
        local_163c = 0;
        local_1638 = 0;
        uVar129 = uVar131;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_163c,IVar32,"prevPos");
        uVar131 = CONCAT44(extraout_s1_32,local_1638);
        uVar129 = CONCAT44(extraout_s3_27,local_163c);
      }
      uVar98 = FloatVectorAdd(auVar109._0_8_,uVar129,2);
      uVar129 = FloatVectorAdd(auVar120._0_8_,uVar131,2);
      _objc_msgSend(IVar32,"setPrevPos:",(int)uVar98,(int)uVar129);
      iVar64 = iVar65;
    }
    _objc_msgSend(param_1,"handleBounce:Pt:Delta:",in_r2,IVar69,
                  *(undefined4 *)(*(int *)(param_1 + iVar64) + *(int *)puVar63),in_r2);
    goto LAB_00032e40;
  }
LAB_00033116:
  iVar72 = boxGaps;
  _objc_msgSend(*(ID *)(param_1 + boxGaps),"update:",in_r2);
  IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar72),"isHoldingCandy");
  iVar58 = candy;
  puVar63 = PTR_matPoint_00320ad8;
  if (((IVar28 == 0) && (*(int *)(param_1 + iVar40) == 0)) &&
     (IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar72),"canCatchCandy:",
                             *(undefined4 *)
                              (*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8),
                             *(int *)PTR_matPoint_00320ad8,uVar135), IVar28 == 1)) {
    _objc_msgSend(*(ID *)(param_1 + iVar72),"catchCandy:",
                  *(undefined4 *)(*(int *)(param_1 + iVar58) + *(int *)puVar63));
    _objc_msgSend(param_1,"releaseAllRopes:",1);
    *(undefined4 *)(*(int *)(param_1 + iVar58) + *(int *)PTR_lastRotateDelta_00320ad4) = 0;
    if (*(int *)(param_1 + special) == 4) {
      auVar109 = (undefined1  [16])0x0;
      *(undefined4 *)(param_1 + special) = 0;
      local_1694 = 0;
      uStack_168c = 0;
      local_16a4 = 0;
      local_169c = 0;
      IVar28 = *(ID *)(param_1 + iVar57);
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_16a4,
                             auStack_de4,0x10);
      if (IVar69 != 0) {
        iVar58 = *(int *)local_169c;
        do {
          uVar83 = 0;
          do {
            if (*(int *)local_169c != iVar58) {
              _objc_enumerationMutation(IVar28);
            }
            IVar32 = *(ID *)(local_16a4._4_4_ + uVar83 * 4);
            if (*(int *)(IVar32 + TutorialText::special) == 4) {
              _objc_msgSend(IVar32,"playTimeline:",0);
            }
            else {
              IVar32 = _objc_msgSend(IVar32,"getCurrentTimeline");
              _objc_msgSend(IVar32,"jumpToTrack:KeyFrame:",4,2);
            }
            uVar83 = uVar83 + 1;
          } while (uVar83 < IVar69);
          IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_16a4,
                                 auStack_de4,0x10);
        } while (IVar69 != 0);
      }
      local_16c4 = auVar109._0_8_;
      local_16bc = auVar109._8_8_;
      IVar69 = *(ID *)(param_1 + iVar39);
      local_16b4 = local_16c4;
      uStack_16ac = local_16bc;
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_16c4,
                             auStack_e24,0x10);
      if (IVar28 != 0) {
        iVar58 = *(int *)local_16bc;
        do {
          uVar83 = 0;
          do {
            if (*(int *)local_16bc != iVar58) {
              _objc_enumerationMutation(IVar69);
            }
            IVar32 = *(ID *)(local_16c4._4_4_ + uVar83 * 4);
            if (*(int *)(IVar32 + GameObjectSpecial::special) == 4) {
              _objc_msgSend(IVar32,"playTimeline:",0);
            }
            else {
              IVar32 = _objc_msgSend(IVar32,"getCurrentTimeline");
              _objc_msgSend(IVar32,"jumpToTrack:KeyFrame:",4,2);
            }
            uVar83 = uVar83 + 1;
          } while (uVar83 < IVar28);
          IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_16c4,
                                 auStack_e24,0x10);
        } while (IVar28 != 0);
      }
    }
  }
  local_16d4 = 0;
  uStack_16cc = 0;
  local_16e4 = 0;
  local_16dc = 0;
  IVar28 = *(ID *)(param_1 + hiddenElements);
  uVar135 = 0x10;
  IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_16e4,auStack_e64
                         ,0x10);
  iVar64 = blueStarCollected;
  iVar35 = noCandyR;
  iVar34 = noCandyL;
  iVar33 = candyR;
  iVar65 = candyL;
  iVar58 = candy;
  puVar8 = PTR_radius_00320bc4;
  puVar63 = PTR_matPoint_00320ad8;
  auVar120._8_8_ = auVar109._0_8_;
  if (IVar69 != 0) {
    auVar124._0_8_ = 0x4034000000000000;
    local_17e4 = "showBlueStar";
    local_17c8 = "hideBlueStar";
    auVar110._8_8_ = 0x403e000000000000;
    auVar110._0_8_ = 0x4044000000000000;
    auVar121._8_8_ = 0x402e000000000000;
    auVar121._0_8_ = 0x404e000000000000;
    iVar43 = *(int *)local_16dc;
    iVar36 = *(int *)PTR_y_00320968;
    iVar67 = *(int *)PTR_x_00320964;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_16dc != iVar43) {
          _objc_enumerationMutation(IVar28);
        }
        IVar32 = *(ID *)(local_16e4._4_4_ + uVar83 * 4);
        _objc_msgSend(IVar32,"update:",in_r2);
        if (*(char *)(param_1 + iVar64) != '\0') goto LAB_000336ac;
        if (*(int *)(param_1 + iVar82) == 2) {
          iVar66 = *(int *)(*(int *)(param_1 + iVar58) + *(int *)puVar63);
          fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar66 + *(int *)puVar25),
                                       *(undefined4 *)(iVar66 + *(int *)puVar25 + 4),
                                       *(undefined4 *)(IVar32 + iVar67),
                                       *(undefined4 *)(IVar32 + iVar36));
          dVar133 = auVar121._0_8_;
          dVar130 = auVar110._0_8_;
          if ((*puVar7 & *puVar26) == 0) {
            dVar130 = 10.0;
            dVar133 = auVar121._8_8_;
            if (*puVar7 != 0 || *puVar26 != 0) {
              dVar130 = auVar124._0_8_;
              dVar133 = auVar110._8_8_;
            }
          }
          if ((dVar133 + dVar130 < (double)fVar87) || (*(int *)(param_1 + iVar40) == 0)) {
            if ((*(float *)(*(int *)puVar8 + IVar32) < fVar87) || (*(int *)(param_1 + iVar40) == 0))
            {
              pcVar61 = local_17c8;
            }
            else {
              pcVar61 = local_17e4;
            }
            _objc_msgSend(IVar32,pcVar61);
            goto LAB_000336ac;
          }
          iVar58 = hudStar + param_1;
          *(undefined1 *)(*(int *)(iVar58 + 0xc) + *(int *)PTR_visible_003209d4) = 1;
          _objc_msgSend(*(ID *)(iVar58 + 0xc),"playTimeline:",0);
          _objc_msgSend(*(ID *)(param_1 + starsBox),"playTimeline:",0);
          _objc_msgSend(IVar32,"collectBlueStar");
          *(undefined1 *)(param_1 + iVar64) = 1;
LAB_000337d8:
          _objc_msgSend(param_1,"postGameEventToFlurry:andAdditionalParams:",
                        &cf_LEVSCR_BLUE_STAR_COLLECTED,0);
          auVar120._8_8_ = auVar110._0_8_;
          goto LAB_000337ec;
        }
        if (*(char *)(param_1 + iVar34) == '\0') {
          iVar66 = *(int *)(*(int *)(param_1 + iVar65) + *(int *)puVar63);
          fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar66 + *(int *)puVar25),
                                       *(undefined4 *)(iVar66 + *(int *)puVar25 + 4),
                                       *(undefined4 *)(IVar32 + iVar67),
                                       *(undefined4 *)(IVar32 + iVar36));
          dVar133 = auVar121._0_8_;
          dVar130 = auVar110._0_8_;
          if ((*puVar7 & *puVar26) == 0) {
            dVar130 = 10.0;
            dVar133 = auVar121._8_8_;
            if (*puVar7 != 0 || *puVar26 != 0) {
              dVar130 = auVar124._0_8_;
              dVar133 = auVar110._8_8_;
            }
          }
          if ((dVar133 + dVar130 < (double)fVar87) || (*(int *)(param_1 + iVar40) == 0)) {
            if ((*(float *)(*(int *)puVar8 + IVar32) < fVar87) || (*(int *)(param_1 + iVar40) == 0))
            {
              pcVar61 = local_17c8;
            }
            else {
              pcVar61 = local_17e4;
            }
            _objc_msgSend(IVar32,pcVar61);
            goto LAB_00033610;
          }
LAB_00033764:
          iVar58 = hudStar + param_1;
          *(undefined1 *)(*(int *)(iVar58 + 0xc) + *(int *)PTR_visible_003209d4) = 1;
          _objc_msgSend(*(ID *)(iVar58 + 0xc),"playTimeline:",0);
          _objc_msgSend(*(ID *)(param_1 + starsBox),"playTimeline:",0);
          _objc_msgSend(IVar32,"collectBlueStar");
          *(undefined1 *)(param_1 + iVar64) = 1;
          goto LAB_000337d8;
        }
LAB_00033610:
        if (*(char *)(param_1 + iVar35) == '\0') {
          iVar66 = *(int *)(*(int *)(param_1 + iVar33) + *(int *)puVar63);
          fVar87 = (float)FUN_0007b54c(*(undefined4 *)(iVar66 + *(int *)puVar25),
                                       *(undefined4 *)(iVar66 + *(int *)puVar25 + 4),
                                       *(undefined4 *)(IVar32 + iVar67),
                                       *(undefined4 *)(IVar32 + iVar36));
          dVar133 = auVar121._0_8_;
          dVar130 = auVar110._0_8_;
          if ((*puVar7 & *puVar26) == 0) {
            dVar130 = 10.0;
            dVar133 = auVar121._8_8_;
            if (*puVar7 != 0 || *puVar26 != 0) {
              dVar130 = auVar124._0_8_;
              dVar133 = auVar110._8_8_;
            }
          }
          if (((double)fVar87 <= dVar133 + dVar130) && (*(int *)(param_1 + iVar40) != 0))
          goto LAB_00033764;
          if ((*(float *)(*(int *)puVar8 + IVar32) < fVar87) || (*(int *)(param_1 + iVar40) == 0)) {
            pcVar61 = local_17c8;
          }
          else {
            pcVar61 = local_17e4;
          }
          _objc_msgSend(IVar32,pcVar61);
        }
LAB_000336ac:
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar69);
      uVar135 = 0x10;
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_16e4,
                             auStack_e64,0x10);
      auVar120._8_8_ = auVar110._0_8_;
    } while (IVar69 != 0);
  }
LAB_000337ec:
  iVar58 = loads;
  auVar111._8_8_ = 0xc1900000c1900000;
  auVar111._0_8_ = auVar120._8_8_;
  auVar126._8_8_ = auVar124._8_8_;
  auVar126._0_8_ = 0x41a0000041a00000;
  if (*puVar26 != '\0') {
    auVar126._0_4_ = 0x41600000;
    auVar111._8_4_ = 0xc20c0000;
    auVar111._12_4_ = 0xc1900000;
  }
  IVar28 = _objc_msgSend(*(ID *)(param_1 + loads),"count",0x41600000);
  iVar65 = candy;
  uVar88 = extraout_s1_38;
  uVar134 = extraout_s3_33;
  if (0 < (int)IVar28) {
    iVar33 = 0;
    do {
      IVar69 = _objc_msgSend(*(ID *)(param_1 + iVar58),"objectAtIndex:",iVar33,param_1,uVar135);
      iVar34 = FUN_000f5720(*(undefined4 *)(param_1 + iVar65),IVar69);
      if (iVar34 == 1) {
        _objc_msgSend(*(ID *)(param_1 + iVar58),"removeObject:",IVar69);
        IVar28 = *(ID *)(*(int *)(param_1 + iVar65) + *(int *)PTR_matPoint_00320ad8);
        auVar120._8_8_ =
             FloatVectorAdd(CONCAT44(extraout_s1_40,
                                     *(undefined4 *)(*(int *)PTR_weight_00320be8 + IVar28)),
                            0x4040000040400000,2);
        _objc_msgSend(IVar28,"setWeight:",(int)auVar120._8_8_);
        uVar135 = *(undefined4 *)(PTR_DAT_00320ce4 + 4);
        uVar88 = *(undefined4 *)(PTR_DAT_00320ce4 + 8);
        uVar134 = *(undefined4 *)(PTR_DAT_00320ce4 + 0xc);
        puVar31 = (undefined4 *)(*(int *)PTR_color_003209b4 + *(int *)(param_1 + iVar65));
        *puVar31 = *(undefined4 *)PTR_DAT_00320ce4;
        puVar31[1] = uVar135;
        puVar31[2] = uVar88;
        puVar31[3] = uVar134;
        uVar88 = extraout_s1_41;
        uVar134 = extraout_s3_35;
        break;
      }
      iVar33 = iVar33 + 1;
      uVar88 = extraout_s1_39;
      uVar134 = extraout_s3_34;
    } while (iVar33 < (int)IVar28);
  }
  if (*(int *)(param_1 + iVar82) == 0) {
    if (*(int *)(param_1 + candyBubbleL) != 0) {
      fVar87 = auVar126._0_4_;
      if ((*(int *)(param_1 + gravityButton) == 0) || (*(char *)(param_1 + gravityNormal) != '\0'))
      {
        IVar28 = *(ID *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
        auVar120._8_8_ =
             FloatVectorNeg(CONCAT44(uVar88,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),2,2);
        fVar42 = (float)auVar120._8_8_;
        auVar120._8_8_ =
             FloatVectorSub(auVar111._8_8_,
                            CONCAT44(uVar134,(float)((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)
                                                    )[1] / fVar87),2,0x20);
        uVar135 = (undefined4)auVar120._8_8_;
      }
      else {
        IVar28 = *(ID *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
        uVar129 = FloatVectorNeg(CONCAT44(uVar134,((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4))
                                                  [1]),2,2);
        auVar120._8_8_ =
             FloatVectorNeg(CONCAT44(uVar88,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),2,2);
        fVar42 = (float)auVar120._8_8_;
        auVar120._8_8_ =
             FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),(float)uVar129 / fVar87),
                            auVar111._8_8_,2,0x20);
        uVar135 = (undefined4)auVar120._8_8_;
      }
      _objc_msgSend(IVar28,"applyImpulse:Delta:",in_r2,fVar42 / fVar87,uVar135,in_r2);
      uVar88 = extraout_s1_42;
      uVar134 = extraout_s3_36;
    }
    if (*(int *)(param_1 + candyBubbleR) != 0) {
      fVar87 = auVar126._0_4_;
      if ((*(int *)(param_1 + gravityButton) == 0) || (*(char *)(param_1 + gravityNormal) != '\0'))
      {
        IVar28 = *(ID *)(*(int *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8);
        auVar120._8_8_ =
             FloatVectorNeg(CONCAT44(uVar88,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),2,2);
        fVar42 = (float)auVar120._8_8_;
        auVar120._8_8_ =
             FloatVectorSub(auVar111._8_8_,
                            CONCAT44(uVar134,(float)((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)
                                                    )[1] / fVar87),2,0x20);
        uVar135 = (undefined4)auVar120._8_8_;
      }
      else {
        IVar28 = *(ID *)(*(int *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8);
        uVar129 = FloatVectorNeg(CONCAT44(uVar134,((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4))
                                                  [1]),2,2);
        auVar120._8_8_ =
             FloatVectorNeg(CONCAT44(uVar88,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),2,2);
        fVar42 = (float)auVar120._8_8_;
        auVar120._8_8_ =
             FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),(float)uVar129 / fVar87),
                            auVar111._8_8_,2,0x20);
        uVar135 = (undefined4)auVar120._8_8_;
      }
      _objc_msgSend(IVar28,"applyImpulse:Delta:",in_r2,fVar42 / fVar87,uVar135,in_r2);
      uVar88 = extraout_s1_43;
      uVar134 = extraout_s3_37;
    }
  }
  puVar8 = PTR_v_00320be4;
  puVar63 = PTR_matPoint_00320ad8;
  if (*(int *)(param_1 + iVar82) == 1) {
    if ((*(int *)(param_1 + candyBubbleR) != 0) || (*(int *)(param_1 + candyBubbleL) != 0)) {
      fVar87 = auVar126._0_4_;
      if ((*(int *)(param_1 + gravityButton) != 0) && (*(char *)(param_1 + gravityNormal) == '\0'))
      {
        IVar28 = *(ID *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
        puVar31 = (undefined4 *)(IVar28 + *(int *)PTR_v_00320be4);
        uVar129 = FloatVectorNeg(CONCAT44(uVar134,puVar31[1]),2,2);
        auVar120._8_8_ = FloatVectorNeg(CONCAT44(uVar88,*puVar31),2,2);
        auVar111._0_8_ = uVar128;
        fVar42 = (float)auVar120._8_8_ / fVar87;
        auVar120._8_8_ =
             FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),(float)uVar129 / fVar87),
                            auVar111._8_8_,2,0x20);
        _objc_msgSend(IVar28,"applyImpulse:Delta:",fVar42,fVar42,(int)auVar120._8_8_,in_r2);
        IVar28 = *(ID *)(*(int *)(param_1 + candyR) + *(int *)puVar63);
        puVar31 = (undefined4 *)(IVar28 + *(int *)puVar8);
        uVar129 = FloatVectorNeg(CONCAT44(extraout_s3_40,puVar31[1]),2,2);
        auVar120._8_8_ = FloatVectorNeg(CONCAT44(extraout_s1_46,*puVar31),2,2);
        fVar42 = (float)auVar120._8_8_ / auVar126._0_4_;
        auVar120._8_8_ =
             FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),
                                     (float)uVar129 / auVar126._0_4_),auVar111._8_8_,2,0x20);
        uVar135 = (undefined4)auVar120._8_8_;
        fVar87 = fVar42;
        fVar41 = auVar111._0_4_;
        goto LAB_00033da8;
      }
      IVar28 = *(ID *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
      puVar31 = (undefined4 *)(IVar28 + *(int *)PTR_v_00320be4);
      auVar120._8_8_ = FloatVectorNeg(CONCAT44(uVar88,*puVar31),2,2);
      fVar42 = (float)auVar120._8_8_ / fVar87;
      auVar120._8_8_ =
           FloatVectorSub(auVar111._8_8_,CONCAT44(uVar134,(float)puVar31[1] / fVar87),2,0x20);
      auVar111._0_8_ = uVar128;
      _objc_msgSend(IVar28,"applyImpulse:Delta:",fVar42,fVar42,(int)auVar120._8_8_,in_r2);
      IVar28 = *(ID *)(*(int *)(param_1 + candyR) + *(int *)puVar63);
      puVar31 = (undefined4 *)(IVar28 + *(int *)puVar8);
      auVar120._8_8_ = FloatVectorNeg(CONCAT44(extraout_s1_44,*puVar31),2,2);
      fVar87 = (float)auVar120._8_8_ / auVar126._0_4_;
      auVar120._8_8_ =
           FloatVectorSub(auVar111._8_8_,CONCAT44(extraout_s3_38,(float)puVar31[1] / auVar126._0_4_)
                          ,2,0x20);
      _objc_msgSend(IVar28,"applyImpulse:Delta:",fVar87,fVar87,(int)auVar120._8_8_,auVar111._0_4_);
    }
  }
  else if ((*(int *)(param_1 + candyBubble) != 0) &&
          (IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar72),"isHoldingCandy"), IVar28 == 0)) {
    fVar87 = auVar126._0_4_;
    if ((*(int *)(param_1 + gravityButton) == 0) || (*(char *)(param_1 + gravityNormal) != '\0')) {
      IVar28 = *(ID *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
      auVar120._8_8_ =
           FloatVectorNeg(CONCAT44(extraout_s1_45,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),
                          2,2);
      fVar42 = (float)auVar120._8_8_;
      auVar120._8_8_ =
           FloatVectorSub(auVar111._8_8_,
                          CONCAT44(extraout_s3_39,
                                   (float)((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4))[1] /
                                   fVar87),2,0x20);
      uVar135 = (undefined4)auVar120._8_8_;
    }
    else {
      IVar28 = *(ID *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
      uVar129 = FloatVectorNeg(CONCAT44(extraout_s3_39,
                                        ((undefined4 *)(IVar28 + *(int *)PTR_v_00320be4))[1]),2,2);
      auVar120._8_8_ =
           FloatVectorNeg(CONCAT44(extraout_s1_45,*(undefined4 *)(IVar28 + *(int *)PTR_v_00320be4)),
                          2,2);
      fVar42 = (float)auVar120._8_8_;
      auVar120._8_8_ =
           FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),(float)uVar129 / fVar87),
                          auVar111._8_8_,2,0x20);
      uVar135 = (undefined4)auVar120._8_8_;
    }
    fVar42 = fVar42 / fVar87;
    fVar87 = in_r2;
    fVar41 = in_r2;
LAB_00033da8:
    _objc_msgSend(IVar28,"applyImpulse:Delta:",fVar87,fVar42,uVar135,fVar41);
  }
  auVar105 = (undefined1  [16])0x0;
  local_16f4 = 0;
  uStack_16ec = 0;
  local_1704 = 0;
  local_16fc = 0;
  IVar28 = *(ID *)(param_1 + iVar29);
  fVar87 = 2.24208e-44;
  IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1704,auStack_ea4
                         ,0x10);
  iVar58 = gravityNormal;
  iVar72 = gravityButton;
  puVar8 = PTR_v_00320be4;
  puVar63 = PTR_matPoint_00320ad8;
  if (IVar69 != 0) {
    iVar65 = *(int *)local_16fc;
    do {
      uVar83 = 0;
      do {
        if (*(int *)local_16fc != iVar65) {
          _objc_enumerationMutation(IVar28);
        }
        IVar70 = *(ID *)(local_1704._4_4_ + uVar83 * 4);
        IVar32 = _objc_msgSend(IVar70,"bubble");
        if (IVar32 != 0) {
          fVar87 = auVar126._0_4_;
          if ((*(int *)(param_1 + iVar72) == 0) || (*(char *)(param_1 + iVar58) != '\0')) {
            IVar32 = *(ID *)(IVar70 + *(int *)puVar63);
            puVar31 = (undefined4 *)(*(int *)puVar8 + IVar32);
            auVar120._8_8_ = FloatVectorNeg(CONCAT44(extraout_s1_47,*puVar31),2,2);
            fVar42 = (float)auVar120._8_8_;
            auVar120._8_8_ =
                 FloatVectorSub(auVar111._8_8_,CONCAT44(extraout_s3_41,(float)puVar31[1] / fVar87),2
                                ,0x20);
            uVar135 = (undefined4)auVar120._8_8_;
          }
          else {
            IVar32 = *(ID *)(IVar70 + *(int *)puVar63);
            puVar31 = (undefined4 *)(*(int *)puVar8 + IVar32);
            uVar129 = FloatVectorNeg(CONCAT44(extraout_s3_41,puVar31[1]),2,2);
            auVar120._8_8_ = FloatVectorNeg(CONCAT44(extraout_s1_47,*puVar31),2,2);
            fVar42 = (float)auVar120._8_8_;
            auVar120._8_8_ =
                 FloatVectorSub(CONCAT44((int)((ulonglong)uVar129 >> 0x20),(float)uVar129 / fVar87),
                                auVar111._8_8_,2,0x20);
            uVar135 = (undefined4)auVar120._8_8_;
          }
          _objc_msgSend(IVar32,"applyImpulse:Delta:",in_r2,fVar42 / fVar87,uVar135,in_r2);
        }
        uVar83 = uVar83 + 1;
      } while (uVar83 < IVar69);
      fVar87 = 2.24208e-44;
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1704,
                             auStack_ea4,0x10);
    } while (IVar69 != 0);
  }
  iVar58 = mouthCloseTimer;
  iVar72 = mouthOpen;
  if (*(char *)(param_1 + iVar77) == '\0') {
    if (*(char *)(param_1 + mouthOpen) == '\0') {
      IVar28 = _objc_msgSend(param_1,"canOpenMouth");
      if ((IVar28 & 0xff) != 0) {
        *(undefined1 *)(param_1 + iVar72) = 1;
        iVar72 = *(int *)PTR_visible_003209d4;
        *(undefined1 *)(*(int *)(param_1 + iVar59) + iVar72) = 1;
        *(undefined1 *)(*(int *)(param_1 + iVar38) + iVar72) = 0;
        _objc_msgSend(*(ID *)(param_1 + iVar59),"playTimeline:",7,param_1,fVar87);
        if (*(int *)(param_1 + iVar40) != 0) {
          *(undefined1 *)(*(int *)(param_1 + iVar38) + iVar72) = 1;
          _objc_msgSend(*(ID *)(param_1 + iVar38),"playTimeline:",4);
        }
        _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x35);
        *(undefined4 *)(param_1 + mouthCloseTimer) = 0x3f800000;
      }
    }
    else {
      pfVar37 = (float *)(param_1 + mouthCloseTimer);
      if ((0.0 < *pfVar37) && (FUN_0008297c(pfVar37,0,0x3f800000,in_r2), *pfVar37 <= 0.0)) {
        IVar28 = _objc_msgSend(param_1,"canCloseMouth");
        if ((IVar28 & 0xff) == 0) {
          *(undefined4 *)(param_1 + iVar58) = 0x3f800000;
        }
        else {
          *(undefined1 *)(param_1 + iVar72) = 0;
          iVar72 = *(int *)PTR_visible_003209d4;
          *(undefined1 *)(*(int *)(param_1 + iVar59) + iVar72) = 1;
          *(undefined1 *)(*(int *)(param_1 + iVar38) + iVar72) = 0;
          _objc_msgSend(*(ID *)(param_1 + iVar59),"playTimeline:",8,&PTR_s_playTimeline__00382318,
                        fVar87);
          _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",0x34);
          iVar72 = *(int *)(param_1 + tummyTeasers);
          *(int *)(param_1 + tummyTeasers) = iVar72 + 1;
          if (8 < iVar72) {
            fVar87 = (float)_objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:",
                                          "SPUsingMode");
            IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                                   &cf__TummyTeaser_,fVar87);
            _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",
                          &cf_1058281905,IVar28);
          }
        }
      }
    }
    if ((*(char *)(param_1 + iVar71) != '\0') && (*(int *)(param_1 + iVar40) == 0)) {
      if (*(char *)(param_1 + sleep) == '\0') {
        if (*(char *)(param_1 + (int)isLitByLightBulb) == '\0') {
LAB_000341a8:
          ppuVar54 = &PTR_s_goTargetSleep_00382a88;
          goto LAB_000341b2;
        }
      }
      else if (*(char *)(param_1 + (int)isLitByLightBulb) == '\0') {
        if ((*(char *)(param_1 + noLightBulbs) == '\0') &&
           (IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar59),"getCurrentTimelineIndex"),
           IVar28 != 0xb)) goto LAB_000341a8;
      }
      else {
        ppuVar54 = &PTR_s_goTargetWakeUp_00382bd8;
LAB_000341b2:
        _objc_msgSend(param_1,*ppuVar54);
      }
    }
    if (((*(int *)(param_1 + restartState) != 0) &&
        (iVar72 = FUN_000f5720(*(undefined4 *)(param_1 + candy),*(undefined4 *)(param_1 + iVar59)),
        iVar72 == 1)) &&
       ((*(char *)(param_1 + iVar71) == '\0' ||
        ((*(char *)(param_1 + (int)isLitByLightBulb) != '\0' || (*(int *)(param_1 + iVar40) != 0))))
       )) {
      _objc_msgSend(param_1,"gameWon");
      goto LAB_0003561e;
    }
  }
  IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar29),"count");
  iVar72 = extraout_r1;
  auVar120._8_8_ = extraout_d1_11;
  uVar135 = extraout_s1_48;
  if (0 < (int)IVar28) {
    local_1724 = auVar105._0_8_;
    local_171c = auVar105._8_8_;
    IVar28 = *(ID *)(param_1 + iVar29);
    fVar87 = 2.24208e-44;
    local_1714 = local_1724;
    uStack_170c = local_171c;
    IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1724,
                           auStack_ee4,0x10);
    puVar63 = PTR_matPoint_00320ad8;
    iVar72 = extraout_r1_00;
    auVar120._8_8_ = extraout_d1_12;
    uVar135 = extraout_s1_49;
    if (IVar69 != 0) {
      iVar29 = *(int *)local_171c;
      do {
        uVar83 = 0;
        do {
          if (*(int *)local_171c != iVar29) {
            _objc_enumerationMutation(IVar28);
          }
          IVar32 = _objc_msgSend(param_1,"pointOutOfScreen:",
                                 *(undefined4 *)
                                  (*(int *)(local_1724._4_4_ + uVar83 * 4) + *(int *)puVar63));
          iVar72 = extraout_r1_01;
          auVar120._8_8_ = extraout_d1_13;
          uVar135 = extraout_s1_50;
          if (IVar32 != 1) goto LAB_0003431a;
          uVar83 = uVar83 + 1;
        } while (uVar83 < IVar69);
        fVar87 = 2.24208e-44;
        IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1724,
                               auStack_ee4,0x10);
        iVar72 = extraout_r1_02;
        auVar120._8_8_ = extraout_d1_14;
        uVar135 = extraout_s1_51;
      } while (IVar69 != 0);
    }
    if (*(int *)(param_1 + iVar40) == 0) {
      cVar3 = *(char *)(param_1 + noLightBulbs);
      *(undefined1 *)(param_1 + noLightBulbs) = 1;
      iVar72 = 0;
      if (*(int *)(param_1 + restartState) != 0) {
        if ((cVar3 == '\0') && (*(char *)(param_1 + iVar77) == '\0')) {
          _objc_msgSend(param_1,"gameLost",&restartState,1,fVar87);
        }
        goto LAB_0003561e;
      }
    }
  }
LAB_0003431a:
  if (*(int *)(param_1 + iVar82) == 2) {
    IVar28 = _objc_msgSend(param_1,"pointOutOfScreen:",
                           *(undefined4 *)
                            (*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8),
                           *(int *)PTR_matPoint_00320ad8,fVar87);
    bVar86 = false;
    iVar72 = extraout_r1_03;
    auVar120._8_8_ = extraout_d1_15;
    uVar135 = extraout_s1_52;
    if (IVar28 == 1) {
      bVar86 = *(char *)(param_1 + iVar77) != '\x01';
    }
  }
  else {
    bVar86 = false;
  }
  if (*(int *)(param_1 + iVar82) == 2) {
    bVar6 = false;
  }
  else {
    IVar28 = _objc_msgSend(param_1,"pointOutOfScreen:",
                           *(undefined4 *)
                            (*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8),
                           *(int *)PTR_matPoint_00320ad8,fVar87);
    bVar6 = false;
    iVar72 = extraout_r1_04;
    auVar120._8_8_ = extraout_d1_16;
    uVar135 = extraout_s1_53;
    if ((IVar28 == 1) && (*(char *)(param_1 + noCandyL) == '\0')) {
      bVar6 = true;
    }
  }
  if (*(int *)(param_1 + iVar82) == 2) {
    bVar5 = false;
  }
  else {
    IVar28 = _objc_msgSend(param_1,"pointOutOfScreen:",
                           *(undefined4 *)
                            (*(int *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8));
    bVar5 = false;
    iVar72 = extraout_r1_05;
    auVar120._8_8_ = extraout_d1_17;
    uVar135 = extraout_s1_54;
    if ((IVar28 == 1) && (*(char *)(param_1 + noCandyR) != '\x01')) {
      bVar5 = true;
    }
  }
  if ((bool)(bVar6 | bVar5 | bVar86)) {
    if (*(int *)(param_1 + iVar82) == 2) {
      bVar4 = false;
      _objc_msgSend(param_1,"releaseAllRopes:",0);
      uVar83 = *(uint *)(param_1 + twoParts);
      iVar72 = extraout_r1_06;
      auVar120._8_8_ = extraout_d1_18;
      uVar135 = extraout_s1_55;
      if (uVar83 != 2) goto LAB_0003446e;
    }
    else {
LAB_0003446e:
      uVar83 = (uint)*(byte *)(param_1 + noCandyL);
      if ((uVar83 == 0) && (uVar83 = (uint)*(byte *)(param_1 + noCandyR), uVar83 == 0)) {
        bVar4 = false;
      }
      else {
        bVar4 = true;
      }
    }
    uVar27 = (undefined1)uVar83;
    if (bVar86) {
      uVar27 = 1;
      iVar72 = iVar77;
    }
    if (bVar86) {
      *(undefined1 *)(param_1 + iVar72) = uVar27;
    }
    if (bVar6) {
      *(undefined1 *)(param_1 + noCandyL) = 1;
    }
    if (bVar5) {
      *(undefined1 *)(param_1 + noCandyR) = 1;
    }
    puVar63 = PTR_DAT_00320cc4;
    if (*(int *)(param_1 + restartState) != 0) {
      IVar28 = _objc_msgSend((ID)&objc::class_t::Preferences,"getIntForKey:",
                             *(undefined4 *)PTR_DAT_00320cc4);
      _objc_msgSend((ID)&objc::class_t::Preferences,"setInt:forKey:",IVar28 + 1,
                    *(undefined4 *)puVar63);
      if (IVar28 == 199) {
        IVar28 = _objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:","SPUsingMode");
        IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                               &cf__CalorieMinimizer_,IVar28);
        _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",&cf_1058341297,
                      IVar28);
      }
      else if (IVar28 == 0x31) {
        IVar28 = _objc_msgSend((ID)&objc::class_t::CTRResourceMgr,"getString:","SPUsingMode");
        IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",&cf_____,
                               &cf__WeightLoser_,IVar28);
        _objc_msgSend((ID)&objc::class_t::CTRRootController,"postAchievement:Name:",&cf_681497443,
                      IVar28);
      }
      if (!bVar4) {
        IVar28 = _objc_msgSend((ID)&_OBJC_CLASS___NSDictionary,"dictionaryWithObjectsAndKeys:",
                               &cf_candyoutofscreen,&cf_reason,0);
        _objc_msgSend(param_1,"postGameEventToFlurry:andAdditionalParams:",&cf_LEVSCR_LEVEL_LOST,
                      IVar28);
        _objc_msgSend(param_1,"gameLost");
      }
      goto LAB_0003561e;
    }
  }
  bVar1 = *puVar26;
  bVar2 = *puVar7;
  if ((bVar2 & bVar1) == 0) {
    puVar31 = &DAT_00034908;
    if (bVar2 != 0 || bVar1 != 0) {
      puVar31 = &DAT_0003490c;
    }
    uVar88 = *puVar31;
  }
  else {
    uVar88 = 0x43c80000;
  }
  if (*PTR_DAT_003209a4 != '\0') {
    auVar120._8_8_ = CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),0x42b00000);
  }
  auVar120._8_8_ = FloatVectorAdd(CONCAT44(uVar135,uVar88),auVar120._8_8_,2);
  if ((((*(int *)(param_1 + special) == 1) && (*(char *)(param_1 + iVar77) == '\0')) &&
      (*(int *)(param_1 + candyBubble) != 0)) &&
     (*(float *)(*(int *)PTR_y_00320968 + *(int *)(param_1 + candy)) < (float)auVar120._8_8_)) {
    if ((bVar2 & bVar1) == 0) {
      pdVar44 = (double *)&DAT_00034920;
      if (bVar1 != 0 || bVar2 != 0) {
        pdVar44 = (double *)&DAT_00034928;
      }
      dVar130 = *pdVar44;
    }
    else {
      dVar130 = 800.0;
    }
    if (dVar130 < (double)*(float *)(*(int *)(param_1 + candy) + *(int *)PTR_x_00320964)) {
      *(undefined4 *)(param_1 + special) = 0;
      local_1744 = auVar105._0_8_;
      local_173c = auVar105._8_8_;
      IVar28 = *(ID *)(param_1 + iVar57);
      auVar120 = auVar105;
      local_1734 = local_1744;
      uStack_172c = local_173c;
      IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1744,
                             auStack_f24,0x10);
      auVar111 = auVar105;
      if (IVar69 != 0) {
        iVar72 = *(int *)local_173c;
        do {
          uVar83 = 0;
          do {
            if (*(int *)local_173c != iVar72) {
              _objc_enumerationMutation(IVar28);
            }
            IVar32 = *(ID *)(local_1744._4_4_ + uVar83 * 4);
            if (*(int *)(IVar32 + TutorialText::special) == 1) {
              _objc_msgSend(IVar32,"playTimeline:",0);
            }
            uVar83 = uVar83 + 1;
          } while (uVar83 < IVar69);
          IVar69 = _objc_msgSend(IVar28,"countByEnumeratingWithState:objects:count:",&local_1744,
                                 auStack_f24,0x10);
        } while (IVar69 != 0);
      }
      auVar105 = auVar120;
      local_1764 = auVar111._0_8_;
      local_175c = auVar111._8_8_;
      IVar69 = *(ID *)(param_1 + iVar39);
      fVar87 = 2.24208e-44;
      local_1754 = local_1764;
      uStack_174c = local_175c;
      IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1764,
                             auStack_f64,0x10);
      if (IVar28 != 0) {
        iVar72 = *(int *)local_175c;
        do {
          uVar83 = 0;
          do {
            if (*(int *)local_175c != iVar72) {
              _objc_enumerationMutation(IVar69);
            }
            IVar32 = *(ID *)(local_1764._4_4_ + uVar83 * 4);
            if (*(int *)(IVar32 + GameObjectSpecial::special) == 1) {
              _objc_msgSend(IVar32,"playTimeline:",0);
            }
            uVar83 = uVar83 + 1;
          } while (uVar83 < IVar28);
          fVar87 = 2.24208e-44;
          IVar28 = _objc_msgSend(IVar69,"countByEnumeratingWithState:objects:count:",&local_1764,
                                 auStack_f64,0x10);
        } while (IVar28 != 0);
      }
    }
  }
  iVar72 = dimTime;
  iVar29 = FUN_0008297c(param_1 + dimTime,0,0x3f800000,in_r2);
  uVar135 = extraout_s1_56;
  if (iVar29 == 1) {
    if (*(int *)(param_1 + restartState) == 0) {
      *(undefined4 *)(param_1 + restartState) = 1;
      _objc_msgSend(*(ID *)(param_1 + iVar62),"cancelAllDispatches",1,param_1,fVar87);
      _objc_msgSend(param_1,"hide");
      _objc_msgSend(param_1,"show");
      *(undefined4 *)(param_1 + iVar72) = 0x3e19999a;
      uVar135 = extraout_s1_57;
    }
    else {
      *(undefined4 *)(param_1 + restartState) = 0xffffffff;
    }
  }
  if ((*(byte *)(param_1 + iVar40) & 1) != 0) {
    if (*(int *)(param_1 + candyL) != 0) {
      _objc_msgSend(param_1,"handleBoundsSuperpoweBounceWithPoint:",
                    *(undefined4 *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8),
                    *(int *)PTR_matPoint_00320ad8,fVar87);
      uVar135 = extraout_s1_58;
    }
    if (*(int *)(param_1 + candyR) != 0) {
      _objc_msgSend(param_1,"handleBoundsSuperpoweBounceWithPoint:",
                    *(undefined4 *)(*(int *)(param_1 + candyR) + *(int *)PTR_matPoint_00320ad8));
      uVar135 = extraout_s1_59;
    }
    if (*(int *)(param_1 + candy) != 0) {
      _objc_msgSend(param_1,"handleBoundsSuperpoweBounceWithPoint:",
                    *(undefined4 *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8));
      uVar135 = extraout_s1_60;
    }
  }
  iVar62 = dragging;
  if ((*(byte *)(param_1 + iVar40) & 4) != 0) {
    pfVar37 = (float *)(param_1 + antimagnetTime);
    auVar120._8_8_ = FloatVectorAdd(CONCAT44(uVar135,*pfVar37),uVar128,2);
    *pfVar37 = (float)auVar120._8_8_;
    iVar72 = antimagnetFlash;
    if (*(char *)(param_1 + iVar62) != '\0') {
      IVar28 = _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),"isActive",(float)auVar120._8_8_);
      auVar123 = auVar105._4_12_;
      if ((IVar28 & 0xff) == 0) {
        IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar59),"getCurrentTimelineIndex");
        if ((IVar28 != 8) &&
           (IVar28 = _objc_msgSend(*(ID *)(param_1 + iVar59),"getCurrentTimelineIndex"), IVar28 != 7
           )) {
          iVar29 = *(int *)PTR_visible_003209d4;
          *(undefined1 *)(*(int *)(param_1 + iVar59) + iVar29) = 0;
          *(undefined1 *)(*(int *)(param_1 + iVar38) + iVar29) = 1;
          _objc_msgSend(*(ID *)(param_1 + iVar38),"playTimeline:",2);
        }
        _objc_msgSend(*(ID *)(param_1 + iVar72),"setIsActive:",1);
        auVar123 = auVar105._4_12_;
      }
      dVar130 = (double)*pfVar37;
      if (0.3 < dVar130) {
        uVar134 = *(undefined4 *)(param_1 + prevStartPos);
        uVar73 = *(undefined4 *)(*(int *)(param_1 + iVar68) + *(int *)PTR_pos_00320b30);
        uVar135 = *(undefined4 *)(prevStartPos + param_1 + 4);
        uVar88 = *(undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + iVar68) + 4);
        auVar127._8_8_ = auVar126._8_8_;
        auVar127._0_8_ = FloatVectorAdd(CONCAT44(uVar134,uVar134),CONCAT44(uVar73,uVar73),2);
        bVar1 = *puVar7;
        auVar111._0_8_ = FloatVectorAdd(CONCAT44(uVar135,uVar135),CONCAT44(uVar88,uVar88),2);
        bVar2 = *puVar26;
        if (0.15 <= dVar130) {
          if ((bVar1 & bVar2) == 0) {
            pfVar37 = (float *)&DAT_000357d0;
            if (bVar2 != 0 || bVar1 != 0) {
              pfVar37 = (float *)&DAT_000357d4;
            }
            fVar42 = *pfVar37;
          }
          else {
            fVar42 = 280.0;
          }
        }
        else {
          if ((bVar1 & bVar2) == 0) {
            pdVar44 = (double *)&DAT_000357c0;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar44 = (double *)&DAT_000357c8;
            }
            dVar133 = *pdVar44;
          }
          else {
            dVar133 = 280.0;
          }
          fVar42 = (float)(dVar133 * ((dVar130 + -0.3) / 0.15));
        }
        auVar122._4_12_ = auVar123;
        auVar122._0_4_ = fVar42;
        IVar28 = *(ID *)(param_1 + iVar72);
        if (*(int *)(param_1 + iVar82) == 2) {
          if (IVar28 == 0) {
            local_176c = 0;
            local_1768 = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_176c,IVar28,"pulsePosition");
          }
          iVar72 = candy;
          piVar30 = (int *)PTR_matPoint_00320ad8;
          iVar29 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
          fVar42 = (float)FUN_0007b54c(local_176c,local_1768,
                                       *(undefined4 *)(iVar29 + *(int *)puVar25),
                                       *(undefined4 *)(iVar29 + *(int *)puVar25 + 4));
          iVar29 = *(int *)(*(int *)(param_1 + iVar72) + *piVar30);
          uVar88 = *(undefined4 *)(iVar29 + *(int *)puVar25);
          uVar135 = *(undefined4 *)(iVar29 + *(int *)puVar25 + 4);
          auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar88,uVar88),auVar127._0_8_,2,0x20);
          uVar129 = FloatVectorSub(CONCAT44(uVar135,uVar135),auVar111._0_8_,2,0x20);
          FUN_0007b4d0(&local_1774,(int)auVar120._8_8_,(int)uVar129);
          bVar1 = *puVar26;
          bVar2 = *puVar7;
          if ((bVar2 & bVar1) == 0) {
            pdVar44 = (double *)&DAT_000357b0;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar44 = (double *)&DAT_000357b8;
            }
            dVar130 = *pdVar44;
          }
          else {
            dVar130 = 800.0;
          }
          if ((double)fVar42 <= dVar130) {
            if ((bVar2 & bVar1) == 0) {
              pdVar44 = (double *)&DAT_000357b0;
              if (bVar1 != 0 || bVar2 != 0) {
                pdVar44 = (double *)&DAT_000357b8;
              }
              dVar130 = *pdVar44;
            }
            else {
              dVar130 = 800.0;
            }
            auVar120._8_8_ =
                 CONCAT44(fVar42,(float)((double)auVar122._0_4_ *
                                        (1.0 - (double)fVar42 * (1.0 / dVar130))));
            uVar129 = FloatVectorMult(CONCAT44(local_1774,local_1774),auVar120._8_8_,2,0x20);
            auVar120._8_8_ =
                 FloatVectorMult(CONCAT44(uStack_1770,uStack_1770),auVar120._8_8_,2,0x20);
            iVar72 = *(int *)(param_1 + iVar72);
            uVar88 = (undefined4)uVar129;
            uVar135 = (undefined4)auVar120._8_8_;
            goto LAB_00034fbc;
          }
        }
        else {
          if (IVar28 == 0) {
            local_177c = 0;
            local_1778 = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_177c,IVar28,"pulsePosition",uVar134);
          }
          iVar29 = candyL;
          piVar30 = (int *)PTR_matPoint_00320ad8;
          iVar38 = *(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
          uVar135 = FUN_0007b54c(local_177c,local_1778,*(undefined4 *)(iVar38 + *(int *)puVar25),
                                 *(undefined4 *)(iVar38 + *(int *)puVar25 + 4));
          auVar112._0_8_ = auVar111._0_8_;
          auVar112._12_4_ = uVar135;
          auVar112._8_4_ = uVar135;
          if (*(ID *)(param_1 + iVar72) == 0) {
            local_1784 = 0;
            local_1780 = 0;
          }
          else {
            _objc_msgSend_stret((undefined *)&local_1784,*(ID *)(param_1 + iVar72),"pulsePosition");
          }
          iVar72 = candyR;
          iVar38 = *(int *)(*(int *)(param_1 + candyR) + *piVar30);
          uVar135 = FUN_0007b54c(local_1784,local_1780,*(undefined4 *)(iVar38 + *(int *)puVar25),
                                 *(undefined4 *)(iVar38 + *(int *)puVar25 + 4));
          iVar39 = *(int *)puVar25;
          iVar57 = *(int *)(*(int *)(param_1 + iVar29) + *piVar30);
          iVar38 = *(int *)(*(int *)(param_1 + iVar72) + *piVar30);
          uVar134 = *(undefined4 *)(iVar57 + iVar39);
          uVar73 = *(undefined4 *)(iVar38 + iVar39);
          uVar88 = *(undefined4 *)(iVar57 + iVar39 + 4);
          uVar81 = *(undefined4 *)(iVar38 + iVar39 + 4);
          auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar134,uVar134),auVar127._0_8_,2,0x20);
          uVar129 = FloatVectorSub(CONCAT44(uVar88,uVar88),auVar112._0_8_,2,0x20);
          FUN_0007b4d0(&local_178c,(int)auVar120._8_8_,(int)uVar129);
          auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar73,uVar73),auVar127._0_8_,2,0x20);
          uVar129 = FloatVectorSub(CONCAT44(uVar81,uVar81),auVar112._0_8_,2,0x20);
          FUN_0007b4d0(&local_1794,(int)auVar120._8_8_,(int)uVar129);
          fVar42 = auVar122._0_4_;
          bVar1 = *puVar26;
          bVar2 = *puVar7;
          auVar111._8_8_ = auVar112._8_8_;
          auVar111._4_4_ = uVar135;
          auVar111._0_4_ = uVar135;
          if ((bVar2 & bVar1) == 0) {
            pdVar44 = (double *)&DAT_000357b0;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar44 = (double *)&DAT_000357b8;
            }
            dVar130 = *pdVar44;
          }
          else {
            dVar130 = 800.0;
          }
          uVar135 = extraout_s1_61;
          if ((double)auVar112._8_4_ <= dVar130) {
            if ((bVar2 & bVar1) == 0) {
              pdVar44 = (double *)&DAT_000357b0;
              if (bVar1 != 0 || bVar2 != 0) {
                pdVar44 = (double *)&DAT_000357b8;
              }
              dVar130 = *pdVar44;
            }
            else {
              dVar130 = 800.0;
            }
            auVar120._8_8_ =
                 CONCAT44(extraout_s1_61,
                          (float)((double)fVar42 * (1.0 - (double)auVar112._8_4_ * (1.0 / dVar130)))
                         );
            uVar129 = FloatVectorMult(CONCAT44(local_178c,local_178c),auVar120._8_8_,2,0x20);
            auVar120._8_8_ = FloatVectorMult(CONCAT44(local_1788,local_1788),auVar120._8_8_,2,0x20);
            fVar87 = in_r2;
            _objc_msgSend(*(ID *)(*(int *)(param_1 + iVar29) + *piVar30),"applyImpulse:Delta:",in_r2
                          ,(int)uVar129,(int)auVar120._8_8_,in_r2);
            fVar42 = auVar122._0_4_;
            bVar2 = *puVar7;
            bVar1 = *puVar26;
            uVar135 = extraout_s1_62;
          }
          if ((bVar2 & bVar1) == 0) {
            pdVar44 = (double *)&DAT_000357b0;
            if (bVar2 != 0 || bVar1 != 0) {
              pdVar44 = (double *)&DAT_000357b8;
            }
            dVar130 = *pdVar44;
          }
          else {
            dVar130 = 800.0;
          }
          if ((double)auVar111._0_4_ <= dVar130) {
            if ((bVar2 & bVar1) == 0) {
              pdVar44 = (double *)&DAT_000357b0;
              if (bVar1 != 0 || bVar2 != 0) {
                pdVar44 = (double *)&DAT_000357b8;
              }
              dVar130 = *pdVar44;
            }
            else {
              dVar130 = 800.0;
            }
            auVar120._8_8_ =
                 CONCAT44(uVar135,(float)((double)fVar42 *
                                         (1.0 - (double)auVar111._0_4_ * (1.0 / dVar130))));
            iVar72 = *(int *)(param_1 + iVar72);
            uVar129 = FloatVectorMult(CONCAT44(local_1794,local_1794),auVar120._8_8_,2,0x20);
            auVar120._8_8_ = FloatVectorMult(CONCAT44(local_1790,local_1790),auVar120._8_8_,2,0x20);
            uVar88 = (undefined4)uVar129;
            uVar135 = (undefined4)auVar120._8_8_;
LAB_00034fbc:
            fVar87 = in_r2;
            _objc_msgSend(*(ID *)(iVar72 + *piVar30),"applyImpulse:Delta:",in_r2,uVar88,uVar135,
                          in_r2);
          }
        }
      }
    }
    iVar29 = candyL;
    iVar72 = candy;
    puVar8 = PTR_prevPos_00320b44;
    puVar63 = PTR_matPoint_00320ad8;
    if (*(char *)(param_1 + iVar62) != '\0') {
      if (*(int *)(param_1 + iVar82) == 2) {
        iVar62 = *(int *)(*(int *)(param_1 + candy) + *(int *)PTR_matPoint_00320ad8);
        uVar73 = *(undefined4 *)(iVar62 + *(int *)PTR_prevPos_00320b44);
        uVar134 = *(undefined4 *)(iVar62 + *(int *)puVar25);
        uVar135 = *(undefined4 *)(*(int *)puVar25 + iVar62 + 4);
        uVar88 = *(undefined4 *)(iVar62 + *(int *)PTR_prevPos_00320b44 + 4);
        auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar134,uVar134),CONCAT44(uVar73,uVar73),2,0x20);
        uVar129 = FloatVectorSub(CONCAT44(uVar135,uVar135),CONCAT44(uVar88,uVar88),2,0x20);
        fVar42 = (float)FUN_0007b494((int)auVar120._8_8_,(int)uVar129);
        if ((*puVar7 & *puVar26) == 0) {
          fVar41 = 3.0;
          if (*puVar7 != 0 || *puVar26 != 0) {
            fVar41 = 6.0;
          }
        }
        else {
          fVar41 = 12.0;
        }
        if (fVar41 < fVar42) {
          iVar82 = *(int *)puVar8;
          iVar72 = *(int *)(*(int *)(param_1 + iVar72) + *(int *)puVar63);
          iVar62 = *(int *)puVar25;
          FUN_0007b4d0(&local_179c,(int)auVar120._8_8_,(int)uVar129);
          puVar31 = (undefined4 *)(iVar72 + iVar82);
          if ((*puVar7 & *puVar26) == 0) {
            uVar135 = 0x40c00000;
            auVar120._8_8_ = 0x4040000040400000;
            if (*puVar7 != 0 || *puVar26 != 0) {
              auVar120._8_8_ = 0x4040000040c00000;
            }
          }
          else {
            auVar120._8_8_ = 0x4140000041400000;
            uVar135 = extraout_s3_42;
          }
          uVar129 = CONCAT44(uVar135,local_179c);
          uVar131 = CONCAT44(extraout_s5_13,local_1798);
          goto LAB_000352e6;
        }
      }
      else {
        iVar62 = *(int *)(*(int *)(param_1 + candyL) + *(int *)PTR_matPoint_00320ad8);
        uVar73 = *(undefined4 *)(iVar62 + *(int *)PTR_prevPos_00320b44);
        uVar134 = *(undefined4 *)(iVar62 + *(int *)puVar25);
        uVar135 = *(undefined4 *)(*(int *)puVar25 + iVar62 + 4);
        uVar88 = *(undefined4 *)(iVar62 + *(int *)PTR_prevPos_00320b44 + 4);
        auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar134,uVar134),CONCAT44(uVar73,uVar73),2,0x20);
        uVar129 = FloatVectorSub(CONCAT44(uVar135,uVar135),CONCAT44(uVar88,uVar88),2,0x20);
        fVar42 = (float)FUN_0007b494((int)auVar120._8_8_,(int)uVar129);
        if ((*puVar7 & *puVar26) == 0) {
          fVar41 = 3.0;
          if (*puVar7 != 0 || *puVar26 != 0) {
            fVar41 = 6.0;
          }
        }
        else {
          fVar41 = 12.0;
        }
        if (fVar41 < fVar42) {
          iVar62 = *(int *)puVar25;
          iVar82 = *(int *)(*(int *)(param_1 + iVar29) + *(int *)puVar63);
          iVar72 = *(int *)puVar8;
          FUN_0007b4d0(&local_17a4,(int)auVar120._8_8_,(int)uVar129);
          puVar31 = (undefined4 *)(iVar82 + iVar72);
          if ((*puVar7 & *puVar26) == 0) {
            uVar135 = 0x40c00000;
            auVar120._8_8_ = 0x4040000040400000;
            if (*puVar7 != 0 || *puVar26 != 0) {
              auVar120._8_8_ = 0x4040000040c00000;
            }
          }
          else {
            auVar120._8_8_ = 0x4140000041400000;
            uVar135 = extraout_s3_43;
          }
          uVar88 = *puVar31;
          uVar129 = FloatVectorMult(auVar120._8_8_,CONCAT44(uVar135,local_17a4),2,0x20);
          uVar135 = puVar31[1];
          auVar120._8_8_ =
               FloatVectorMult(auVar120._8_8_,CONCAT44(extraout_s5_14,local_17a0),2,0x20);
          puVar31 = (undefined4 *)(iVar82 + iVar62);
          uVar129 = FloatVectorAdd(uVar129,CONCAT44(uVar88,uVar88),2);
          auVar120._8_8_ = FloatVectorAdd(auVar120._8_8_,CONCAT44(uVar135,uVar135),2);
          *puVar31 = (int)uVar129;
          puVar31[1] = (int)auVar120._8_8_;
        }
        iVar62 = candyR;
        iVar82 = *(int *)(*(int *)(param_1 + candyR) + *(int *)puVar63);
        uVar134 = *(undefined4 *)(iVar82 + *(int *)puVar25);
        uVar73 = *(undefined4 *)(iVar82 + *(int *)puVar8);
        uVar88 = *(undefined4 *)(*(int *)puVar25 + iVar82 + 4);
        uVar135 = *(undefined4 *)(iVar82 + *(int *)puVar8 + 4);
        auVar120._8_8_ = FloatVectorSub(CONCAT44(uVar134,uVar134),CONCAT44(uVar73,uVar73),2,0x20);
        uVar129 = FloatVectorSub(CONCAT44(uVar88,uVar88),CONCAT44(uVar135,uVar135),2,0x20);
        fVar42 = (float)FUN_0007b494((int)auVar120._8_8_,(int)uVar129);
        if ((*puVar7 & *puVar26) == 0) {
          fVar41 = 3.0;
          if (*puVar7 != 0 || *puVar26 != 0) {
            fVar41 = 6.0;
          }
        }
        else {
          fVar41 = 12.0;
        }
        if (fVar41 < fVar42) {
          iVar82 = *(int *)puVar8;
          iVar72 = *(int *)(*(int *)(param_1 + iVar62) + *(int *)puVar63);
          iVar62 = *(int *)puVar25;
          FUN_0007b4d0(&uStack_17ac,(int)auVar120._8_8_,(int)uVar129);
          puVar31 = (undefined4 *)(iVar72 + iVar82);
          if ((*puVar7 & *puVar26) == 0) {
            uVar135 = 0x40c00000;
            auVar120._8_8_ = 0x4040000040400000;
            if (*puVar7 != 0 || *puVar26 != 0) {
              auVar120._8_8_ = 0x4040000040c00000;
            }
          }
          else {
            auVar120._8_8_ = 0x4140000041400000;
            uVar135 = extraout_s3_44;
          }
          uVar129 = CONCAT44(uVar135,uStack_17ac);
          uVar131 = CONCAT44(extraout_s5_15,local_17a8);
LAB_000352e6:
          uVar129 = FloatVectorMult(auVar120._8_8_,uVar129,2,0x20);
          auVar120._8_8_ = FloatVectorMult(auVar120._8_8_,uVar131,2,0x20);
          uVar129 = FloatVectorAdd(uVar129,CONCAT44(*puVar31,*puVar31),2);
          auVar120._8_8_ = FloatVectorAdd(auVar120._8_8_,CONCAT44(puVar31[1],puVar31[1]),2);
          *(undefined4 *)(iVar72 + iVar62) = (int)uVar129;
          ((undefined4 *)(iVar72 + iVar62))[1] = (int)auVar120._8_8_;
        }
      }
    }
  }
  if (*(char *)(param_1 + dragging) != '\0') {
    uVar134 = *(undefined4 *)(*(int *)(param_1 + iVar68) + *(int *)PTR_pos_00320b30);
    uVar135 = *(undefined4 *)(prevStartPos + param_1 + 4);
    uVar88 = *(undefined4 *)(*(int *)PTR_pos_00320b30 + *(int *)(param_1 + iVar68) + 4);
    auVar120._8_8_ =
         FloatVectorAdd(CONCAT44(*(undefined4 *)(param_1 + prevStartPos),
                                 *(undefined4 *)(param_1 + prevStartPos)),CONCAT44(uVar134,uVar134),
                        2);
    uVar129 = FloatVectorAdd(CONCAT44(uVar135,uVar135),CONCAT44(uVar88,uVar88),2);
    _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),"setPulsePosition:",(int)auVar120._8_8_,
                  (int)uVar129,fVar87);
  }
  _objc_msgSend(*(ID *)(param_1 + antimagnetFlash),"update:",in_r2,param_1,fVar87);
  _objc_msgSend(*(ID *)(param_1 + bounceFlash),"update:",in_r2);
  _objc_msgSend(*(ID *)(param_1 + superpowerTip),"update:",in_r2);
  uVar135 = extraout_s1_63;
  uVar88 = extraout_s3_45;
  if (*(char *)(param_1 + powerUpCandyMagnetActivate) != '\0') {
    _objc_msgSend(*(ID *)(param_1 + magnetEffect),"update:",in_r2);
    uVar135 = extraout_s1_64;
    uVar88 = extraout_s3_46;
  }
  if (((*(char *)(param_1 + iVar71) != '\0') && (*(char *)(param_1 + iVar77) == '\0')) &&
     ((*(char *)(param_1 + noLightBulbs) == '\0' &&
      ((*(char *)(param_1 + sleep) != '\0' && (*(int *)(param_1 + iVar40) == 0)))))) {
    auVar113._8_8_ = auVar111._8_8_;
    auVar113._0_8_ = uVar128;
    auVar120._8_8_ = FloatVectorAdd(CONCAT44(uVar135,DAT_00391510),uVar128,2);
    pfVar37 = (float *)(currentTimeToPlaySleepSound + param_1);
    DAT_00391510 = (float)auVar120._8_8_;
    auVar120._8_8_ =
         FloatVectorAdd(CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),*pfVar37),uVar128,2);
    *pfVar37 = (float)auVar120._8_8_;
    uVar91 = CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),DAT_00391510);
    if (*(float *)(&DAT_00321668 + DAT_00393520 * 0x40) <= DAT_00391510) {
      uVar91 = FloatVectorSub(uVar91,CONCAT44(uVar88,*(float *)(&DAT_00321668 + DAT_00393520 * 0x40)
                                             ),2,0x20);
      DAT_00393520 = *(int *)(&DAT_0032165c + DAT_00393520 * 0x40);
      DAT_00391510 = (float)uVar91;
      if (4.0 <= *pfVar37) {
        *pfVar37 = 0.0;
        uVar55 = _arc4random();
        _objc_msgSend((ID)&objc::class_t::CTRSoundMgr,"playSound:",uVar55 % 3 + 0x62);
        uVar91 = (ulonglong)(uint)DAT_00391510;
      }
    }
    FUN_000357d8((int)uVar91,*(undefined4 *)(param_1 + iVar59),&DAT_0032165c + DAT_00393520 * 0x40);
    iVar62 = zz_state1;
    pfVar37 = (float *)(param_1 + zz_time1);
    auVar120._8_8_ = FloatVectorAdd(CONCAT44(extraout_s1_65,*pfVar37),auVar113._0_8_,2);
    *pfVar37 = (float)auVar120._8_8_;
    if (*(float *)(&DAT_003216e8 + *(int *)(param_1 + iVar62) * 0x40) <= (float)auVar120._8_8_) {
      auVar120._8_8_ =
           FloatVectorSub(auVar120._8_8_,
                          CONCAT44(extraout_s3_47,
                                   *(float *)(&DAT_003216e8 + *(int *)(param_1 + iVar62) * 0x40)),2,
                          0x20);
      *pfVar37 = (float)auVar120._8_8_;
      *(undefined4 *)(param_1 + iVar62) =
           *(undefined4 *)(&DAT_003216dc + *(int *)(param_1 + iVar62) * 0x40);
    }
    iVar68 = zz_state2;
    pfVar76 = (float *)(param_1 + zz_time2);
    auVar120._8_8_ =
         FloatVectorAdd(CONCAT44((int)((ulonglong)auVar120._8_8_ >> 0x20),*pfVar76),auVar113._0_8_,2
                       );
    *pfVar76 = (float)auVar120._8_8_;
    if (*(float *)(&DAT_003216e8 + *(int *)(param_1 + iVar68) * 0x40) <= (float)auVar120._8_8_) {
      auVar120._8_8_ =
           FloatVectorSub(auVar120._8_8_,
                          CONCAT44(extraout_s3_47,
                                   *(float *)(&DAT_003216e8 + *(int *)(param_1 + iVar68) * 0x40)),2,
                          0x20);
      *pfVar76 = (float)auVar120._8_8_;
      *(undefined4 *)(param_1 + iVar68) =
           *(undefined4 *)(&DAT_003216dc + *(int *)(param_1 + iVar68) * 0x40);
    }
    FUN_000357d8(*pfVar37,*(undefined4 *)(param_1 + zz1),
                 &DAT_003216dc + *(int *)(param_1 + iVar62) * 0x40);
    FUN_000357d8(*pfVar76,*(undefined4 *)(param_1 + zz2),
                 &DAT_003216dc + *(int *)(param_1 + iVar68) * 0x40);
  }
LAB_0003561e:
  if (*(int *)PTR____stack_chk_guard_003208fc != iVar56) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



