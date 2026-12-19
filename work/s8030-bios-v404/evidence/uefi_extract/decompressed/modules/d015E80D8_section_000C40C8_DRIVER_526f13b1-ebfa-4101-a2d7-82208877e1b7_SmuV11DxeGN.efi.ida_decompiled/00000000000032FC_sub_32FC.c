unsigned __int64 __fastcall sub_32FC(
        __int64 a1,
        __int64 a2,
        int a3,
        unsigned __int64 a4,
        unsigned __int64 a5,
        unsigned __int64 a6,
        unsigned __int64 a7)
{
  double v10; // xmm2_8
  __int64 v11; // rdi
  int v12; // r9d
  bool v13; // zf
  __int64 v14; // rcx
  __int64 v15; // r15
  __int64 v16; // rdx
  __int64 v17; // rbx
  int v18; // edx
  int v19; // ecx
  int v20; // edx
  int v22; // [rsp+40h] [rbp-C0h] BYREF
  char *v23; // [rsp+48h] [rbp-B8h] BYREF
  void (__fastcall **v24)(_QWORD, __int64 *); // [rsp+50h] [rbp-B0h] BYREF
  __int64 v25; // [rsp+58h] [rbp-A8h] BYREF
  __int64 v26; // [rsp+60h] [rbp-A0h] BYREF
  __int64 v27; // [rsp+68h] [rbp-98h] BYREF
  __int64 v28; // [rsp+70h] [rbp-90h] BYREF
  _DWORD v29[6]; // [rsp+78h] [rbp-88h] BYREF
  char v30[464]; // [rsp+90h] [rbp-70h] BYREF

  sub_4E28(0x4000000000000LL, aSmuv11launchth);
  if ( (*(__int64 (__fastcall **)(void *, _QWORD, void (__fastcall ***)(_QWORD, __int64 *)))(qword_A2A0 + 320))(
         &unk_7170,
         0,
         &v24) == 0 )
  {
    (*v24)(v24, &v25);
    v11 = sub_64F4(v25 + 24);
    v13 = v11 == 0;
    while ( !v13 )
    {
      if ( a2 == *(unsigned __int8 *)(v11 + 10) )
      {
        if ( v11 == 0 )
          break;
        sub_62D0(3, 3, a3 | ((_DWORD)a2 << 8), v12, (__int64)&v23);
        if ( v30 != v23 )
          sub_340(v30, v23, 0x1C8u);
        if ( a4 >= 8 )
          return 0x8000000000000002uLL;
        v15 = 51 * a4;
        if ( v30[51 * a4 + 48] == -1 )
          return 0x8000000000000002uLL;
        if ( a5 >= 2 )
          return 0x8000000000000002uLL;
        if ( v30[25 * a5 + 49 + v15] == -1 )
          return 0x8000000000000002uLL;
        if ( a6 >= 8 )
          return 0x8000000000000002uLL;
        v16 = a6 + 17 * a4 + 25 * a5 + 2 * (a6 + 17 * a4);
        if ( v30[v16 + 50] == -1 || a7 >= 2 || v30[v16 + 51 + a7] == 0 )
          return 0x8000000000000002uLL;
        v17 = sub_31B8(a1, a2, a3, &v28, &v27, &v26, &v23);
        if ( v17 == 0 )
        {
          sub_4D00(
            (unsigned __int8)(*(_DWORD *)(v11 + 14) >> 20),
            ((unsigned __int8)v30[v15 + 48] << 25) + 805834776,
            &v22);
          v18 = 1 << (a7 + 8 * a5 + a6 * (_BYTE)v23);
          if ( ((unsigned __int16)v22 & (unsigned __int16)v18) != 0 )
          {
            v17 = 0x8000000000000007uLL;
          }
          else
          {
            v19 = (unsigned __int16)(v22 ^ (v22 | v18));
            v20 = (unsigned __int8)v30[v15 + 48];
            v22 ^= v19;
            sub_4D5C((unsigned __int8)(*(_DWORD *)(v11 + 14) >> 20), (unsigned int)((v20 << 25) + 805834776), &v22, 0);
            sub_320(v29, 0x18u, 0);
            v29[0] = -1437226411;
            LODWORD(v23) = *(_DWORD *)(v11 + 14);
            sub_4E28(0x2000000, aNbiosmuservice);
            v17 = (unsigned int)sub_65C0(&v23, 1, v29);
          }
        }
        goto LABEL_24;
      }
      if ( (*(_DWORD *)v11 & 0x20000000) != 0 )
        break;
      v14 = *(unsigned __int16 *)(v11 + 6);
      v13 = v14 + v11 == 0;
      v11 += v14;
    }
  }
  v17 = 0x8000000000000002uLL;
LABEL_24:
  sub_4E28(0x4000000000000LL, "%a Exit\n", v10);
  return v17;
}
