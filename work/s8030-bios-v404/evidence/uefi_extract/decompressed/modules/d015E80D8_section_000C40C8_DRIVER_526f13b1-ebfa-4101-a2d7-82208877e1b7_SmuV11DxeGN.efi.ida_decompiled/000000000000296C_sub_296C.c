__int64 __fastcall sub_296C(int a1)
{
  char *v2; // rbx
  double v3; // xmm2_8
  char *v4; // r8
  char *v5; // r8
  char *v6; // r8
  char *v7; // r8
  char *v8; // r8
  char *v9; // r8
  char *v10; // r8
  char *v11; // r8
  char *v12; // r8
  char *v13; // r8
  char *v14; // r8
  char *v15; // r8
  char *v16; // r8
  char *v17; // r8
  char *v18; // r8
  char *v19; // r8
  char *v20; // r8
  char *v21; // r8
  char *v22; // r8
  char *v23; // r8
  char *v24; // r8
  char *v25; // r8
  char *v26; // r8
  char *v27; // r8
  char *v28; // r8

  sub_4E28(0x100000, "Smu Feature Control(0x%x):\n", a1);
  v2 = aDisable;
  sub_4E28(0x100000, " FEATURE_DATA_CALCULATION     %a\n", v3);
  v4 = aDisable;
  if ( (a1 & 2) != 0 )
    v4 = aEnable;
  sub_4E28(0x100000, aFeaturePptA, v4);
  v5 = aDisable;
  if ( (a1 & 4) != 0 )
    v5 = aEnable;
  sub_4E28(0x100000, aFeatureTdcA, v5);
  v6 = aDisable;
  if ( (a1 & 8) != 0 )
    v6 = aEnable;
  sub_4E28(0x100000, aFeatureThermal, v6);
  v7 = aDisable;
  if ( (a1 & 0x10) != 0 )
    v7 = aEnable;
  sub_4E28(0x100000, aFeatureFitA, v7);
  v8 = aDisable;
  if ( (a1 & 0x20) != 0 )
    v8 = aEnable;
  sub_4E28(0x100000, aFeatureEdcA, v8);
  v9 = aDisable;
  if ( (a1 & 0x40) != 0 )
    v9 = aEnable;
  sub_4E28(0x100000, aFeatureCstateB, v9);
  v10 = aDisable;
  if ( (a1 & 0x80u) != 0 )
    v10 = aEnable;
  sub_4E28(0x100000, aFeatureProchot, v10);
  v11 = aDisable;
  if ( (a1 & 0x100) != 0 )
    v11 = aEnable;
  sub_4E28(0x100000, aFeatureCclkDpm, v11);
  v12 = aDisable;
  if ( (a1 & 0x200) != 0 )
    v12 = aEnable;
  sub_4E28(0x100000, aFeatureFclkDpm, v12);
  v13 = aDisable;
  if ( (a1 & 0x400) != 0 )
    v13 = aEnable;
  sub_4E28(0x100000, aFeatureLclkDpm, v13);
  v14 = aDisable;
  if ( (a1 & 0x800) != 0 )
    v14 = aEnable;
  sub_4E28(0x100000, aFeatureDlwmA, v14);
  v15 = aDisable;
  if ( (a1 & 0x1000) != 0 )
    v15 = aEnable;
  sub_4E28(0x100000, aFeatureDldoA, v15);
  v16 = aDisable;
  if ( (a1 & 0x2000) != 0 )
    v16 = aEnable;
  sub_4E28(0x100000, aFeatureSocclkD, v16);
  v17 = aDisable;
  if ( (a1 & 0x4000) != 0 )
    v17 = aEnable;
  sub_4E28(0x100000, aFeatureLclkDee, v17);
  v18 = aDisable;
  if ( (a1 & 0x8000) != 0 )
    v18 = aEnable;
  sub_4E28(0x100000, aFeatureShubclk, v18);
  v19 = aDisable;
  if ( (a1 & 0x20000) != 0 )
    v19 = aEnable;
  sub_4E28(0x100000, aFeatureCc6A, v19);
  v20 = aDisable;
  if ( (a1 & 0x40000) != 0 )
    v20 = aEnable;
  sub_4E28(0x100000, aFeaturePc6A, v20);
  v21 = aDisable;
  if ( (a1 & 0x80000) != 0 )
    v21 = aEnable;
  sub_4E28(0x100000, aFeatureDfCstat, v21);
  v22 = aDisable;
  if ( (a1 & 0x100000) != 0 )
    v22 = aEnable;
  sub_4E28(0x100000, aFeatureClockGa, v22);
  v23 = aDisable;
  if ( (a1 & 0x200000) != 0 )
    v23 = aEnable;
  sub_4E28(0x100000, aFeatureFanCont, v23);
  v24 = aDisable;
  if ( (a1 & 0x400000) != 0 )
    v24 = aEnable;
  sub_4E28(0x100000, aFeatureCppcA, v24);
  v25 = aDisable;
  if ( (a1 & 0x800000) != 0 )
    v25 = aEnable;
  sub_4E28(0x100000, aFeatureDldoDro, v25);
  v26 = aDisable;
  if ( (a1 & 0x1000000) != 0 )
    v26 = aEnable;
  sub_4E28(0x100000, aFeatureCppcPre, v26);
  v27 = aDisable;
  if ( (a1 & 0x2000000) != 0 )
    v27 = aEnable;
  sub_4E28(0x100000, aFeatureDvoA, v27);
  v28 = aDisable;
  if ( (a1 & 0x4000000) != 0 )
    v28 = aEnable;
  sub_4E28(0x100000, aFeatureAgeA, v28);
  if ( (a1 & 0x8000000) != 0 )
    v2 = aEnable;
  return sub_4E28(0x100000, aFeatureDiagnos, v2);
}
