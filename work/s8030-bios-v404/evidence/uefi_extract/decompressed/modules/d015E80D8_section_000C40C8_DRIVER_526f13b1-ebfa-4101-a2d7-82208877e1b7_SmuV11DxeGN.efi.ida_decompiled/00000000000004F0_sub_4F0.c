__int64 __fastcall sub_4F0(__int64 a1, __int64 a2)
{
  __int64 v2; // rax
  __int64 v3; // rbx
  _BYTE *v4; // rdi
  __int64 i; // rsi
  __int64 j; // rdx
  char *v7; // rdx
  char *v8; // rcx
  __int64 v9; // rax
  __int64 v10; // rsi
  int v11; // r8d
  _QWORD *v12; // rdx
  unsigned __int64 k; // rcx
  __int64 v15; // [rsp+40h] [rbp+20h] BYREF
  __int64 v16; // [rsp+48h] [rbp+28h] BYREF
  __int64 v17; // [rsp+50h] [rbp+30h] BYREF

  v15 = a1;
  v2 = *(_QWORD *)(a2 + 96);
  qword_A298 = a2;
  qword_A2A0 = v2;
  (*(void (__fastcall **)(void *, _QWORD, __int64 *))(v2 + 320))(&unk_71F0, 0, &qword_A2B8);
  sub_55F4();
  sub_4D00(0, 381256, &v15);
  sub_4D00(0, 381260, &v16);
  v3 = 0;
  if ( (_DWORD)v15 != 0 || (_DWORD)v16 != 0 )
  {
    v4 = &unk_73A4;
    for ( i = 36; i != 0; --i )
    {
      sub_4D00(0, *((unsigned int *)v4 - 1), &v15);
      if ( (*(_DWORD *)v4 & (unsigned int)v15) != 0 )
      {
        ++byte_A2E8;
        v4[4] = 1;
      }
      v4 += 16;
    }
  }
  else
  {
    byte_A2E8 = 0;
  }
  sub_5800();
  sub_4FB0(&unk_7290, &unk_A2F8);
  v16 = 0;
  if ( (*(__int64 (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_71E0, 0, &v16) >= 0 )
  {
    qword_A300 = v16 + 8;
  }
  else
  {
    v15 = 0;
    qword_75E8 = (__int64)&qword_75E8;
    qword_75F0 = (__int64)&qword_75E8;
    qword_A300 = (__int64)&qword_75E8;
    for ( j = sub_5800(); ; j = v10 + *(unsigned __int16 *)(v10 + 2) )
    {
      v9 = sub_5830(&unk_7140, j);
      v10 = v9;
      if ( v9 == 0 )
        break;
      if ( *(_DWORD *)(v9 + 24) == 1346454856 && *(_BYTE *)(v9 + 37) == 1 )
      {
        sub_586C(v9 + 24, &v15);
        v7 = (char *)(v10 + 40);
        v8 = (char *)(v15 + 32);
        if ( *(_DWORD *)(v10 + 32) != 0 && v8 != v7 )
          sub_340(v8, v7, *(unsigned int *)(v10 + 32));
      }
    }
    v17 = 0;
    (*(void (__fastcall **)(__int64 *, void *, _QWORD, void *))(qword_A2A0 + 128))(&v17, &unk_71E0, 0, &unk_75E0);
  }
  if ( (unsigned int)sub_4F40() == 16 )
  {
    sub_4D00(0, 381256, &v15);
    v11 = v15;
    v12 = &unk_9AD8;
    for ( k = 0; k < 4; ++k )
    {
      if ( ((2048 << k) & v11) == 0 )
      {
        ++v3;
        *(v12 - 1) = k + 24;
        *v12 = k + 24;
        v12 += 2;
      }
    }
    *(_QWORD *)(sub_5A2C(k, v12) + 4) = v3;
  }
  return sub_5B90();
}
