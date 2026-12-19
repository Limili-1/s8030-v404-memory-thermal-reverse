__int64 __fastcall sub_163C(__int64 a1, __int64 a2, double a3)
{
  __int64 v4; // rax
  __int64 v5; // rax
  char v6; // di
  __int64 v7; // rbx
  __int64 v8; // rbx
  __int64 v9; // rax
  unsigned __int8 v10; // al
  int v11; // edi
  __int64 v12; // rax
  __int64 v13; // rbx
  __int64 v14; // rax
  unsigned __int8 v15; // di
  __int64 v16; // rax
  int v17; // eax
  int v18; // ebx
  __int64 v19; // rax
  int v20; // ebx
  __int64 v21; // rax
  int v22; // edi
  __int64 v23; // rax
  double v24; // xmm2_8
  __int64 v25; // rax
  unsigned __int8 v26; // al
  __int64 v27; // rax
  unsigned __int8 v28; // al
  _DWORD v30[6]; // [rsp+40h] [rbp-30h] BYREF
  _DWORD v31[6]; // [rsp+58h] [rbp-18h] BYREF
  int v32; // [rsp+A0h] [rbp+30h] BYREF
  int v33; // [rsp+A8h] [rbp+38h] BYREF

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  v4 = sub_4958();
  if ( (*(unsigned int (__fastcall **)(__int64))(v4 + 24))(347) != 0 )
  {
    sub_320(v30, 0x18u, 0);
    v5 = sub_4958();
    v30[0] = (*(__int64 (__fastcall **)(__int64))(v5 + 24))(347);
    v32 = *(_DWORD *)(a1 + 14);
    sub_4E28(0x2000000, aNbiosmuservice);
    sub_65C0(&v32, 43, v30);
  }
  v6 = *(_BYTE *)(a1 + 10);
  v7 = a1;
  do
  {
    if ( *(_BYTE *)(v7 + 10) != v6 )
      break;
    sub_4DCC(
      (unsigned __int8)(*(_DWORD *)(v7 + 14) >> 20),
      (*(unsigned __int8 *)(v7 + 12) << 20) + 25235456,
      4294965247LL,
      2048);
    if ( (*(_DWORD *)v7 & 0x20000000) != 0 )
      break;
    v7 += *(unsigned __int16 *)(v7 + 6);
  }
  while ( v7 != 0 );
  v8 = a1;
  v9 = sub_4958();
  v10 = (*(__int64 (__fastcall **)(__int64))(v9 + 8))(759);
  if ( v10 != 15 )
  {
    v11 = v10;
    do
    {
      sub_27EC(v8, 53, v11, 0, 0);
      if ( v8 == 0 )
        break;
      if ( (*(_DWORD *)v8 & 0x20000000) != 0 )
        break;
      v8 += *(unsigned __int16 *)(v8 + 6);
    }
    while ( v8 != 0 );
  }
  v12 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v12 + 8))(756) != 15 )
    sub_4E28(0x100000, "CacWeightAdj <bus: %02x>\n", (unsigned __int8)(*(_DWORD *)(a1 + 14) >> 20));
  v13 = a1;
  sub_4E28(0x4000000000000LL, aSetstaticpower);
  v14 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v14 + 48))(112) != 0 )
  {
    v15 = 0;
    do
    {
      if ( v15 >= 4u )
        break;
      sub_4D00((unsigned __int8)(*(_DWORD *)(v13 + 14) >> 20), (*(unsigned __int8 *)(v13 + 12) << 20) + 278086144, &v32);
      sub_4E28(0x4000000000000LL, "   bus/value: %02x/%08x\n", (unsigned __int8)(*(_DWORD *)(v13 + 14) >> 20), v32);
      sub_4E28(0x4000000000000LL, "   Index    %d\n", v15);
      if ( (v32 & 0x10000000) == 0 )
      {
        sub_320(v31, 0x18u, 0);
        v31[0] = v15 & 0xF | 0x120;
        sub_4E28(0x4000000000000LL, "     Enable nbif %d clock gating\n", v15);
        v33 = *(_DWORD *)(v13 + 14);
        sub_4E28(0x2000000, aNbiosmuservice);
        sub_65C0(&v33, 42, v31);
      }
      ++v15;
      if ( (*(_DWORD *)v13 & 0x20000000) != 0 )
        break;
      v13 += *(unsigned __int16 *)(v13 + 6);
    }
    while ( v13 != 0 );
  }
  v16 = sub_491C();
  v17 = (*(__int64 (__fastcall **)(void *, __int64))(v16 + 24))(&unk_7270, 327848);
  v18 = v17;
  if ( v17 != 15 )
  {
    sub_4E28(0x100000, "VIDCap: %08x\n", v17);
    sub_27EC(a1, 68, v18, 0, 0);
  }
  v19 = sub_491C();
  v20 = (*(unsigned __int16 (__fastcall **)(void *, __int64))(v19 + 16))(&unk_7270, 327852);
  v21 = sub_491C();
  v22 = v20 | ((*(unsigned __int16 (__fastcall **)(void *, __int64))(v21 + 16))(&unk_7270, 327853) << 16);
  sub_4E28(0x100000, "SetEDCExcursionReporting <socket: %02x> value=0x%08X\n", *(unsigned __int8 *)(a1 + 10), v22);
  sub_27EC(a1, 69, v22, 0, 0);
  v23 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v23 + 48))(433) != 0 )
  {
    v25 = sub_4958();
    v26 = (*(__int64 (__fastcall **)(__int64))(v25 + 48))(433);
    sub_4E28(0x100000, "SetL1IoDropChainEn Socket%d value=%d\n", *(unsigned __int8 *)(a1 + 10), v26);
    v27 = sub_4958();
    v28 = (*(__int64 (__fastcall **)(__int64))(v27 + 48))(433);
    sub_27EC(a1, 72, v28, 0, 0);
  }
  return sub_4E28(0x4000000000000LL, "%a End\n", v24);
}
