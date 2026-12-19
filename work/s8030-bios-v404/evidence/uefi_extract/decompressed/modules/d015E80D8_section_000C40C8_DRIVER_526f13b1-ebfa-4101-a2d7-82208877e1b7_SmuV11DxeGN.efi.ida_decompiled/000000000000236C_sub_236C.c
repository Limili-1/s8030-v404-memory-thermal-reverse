__int64 __fastcall sub_236C(__int64 a1, __int64 a2, double a3)
{
  __int64 v3; // rbx
  __int64 v4; // r12
  double v5; // xmm2_8
  unsigned __int64 i; // rdi
  unsigned __int64 j; // rsi
  unsigned __int64 v8; // rcx
  unsigned __int64 v9; // r15
  unsigned __int64 v10; // r8
  unsigned __int64 v11; // rdx
  unsigned __int64 v12; // rax
  unsigned __int64 v13; // r13
  unsigned __int64 v14; // r14
  unsigned __int64 v15; // rdx
  unsigned __int8 k; // al
  unsigned int v17; // eax
  unsigned __int8 v18; // bl
  char v19; // al
  char v20; // r8
  char v21; // r9
  unsigned __int64 m; // rax
  unsigned __int64 v23; // rax
  char v24; // r8
  char n; // dl
  __int64 v26; // rdx
  char v27; // cl
  bool v28; // cf
  double v29; // xmm2_8
  _WORD *v31; // [rsp+40h] [rbp-39h]
  __int64 v32; // [rsp+48h] [rbp-31h]
  unsigned __int64 v33; // [rsp+50h] [rbp-29h] BYREF
  unsigned __int64 v34; // [rsp+58h] [rbp-21h] BYREF
  unsigned __int64 v35; // [rsp+60h] [rbp-19h] BYREF
  unsigned __int64 v36; // [rsp+68h] [rbp-11h] BYREF
  unsigned __int64 v37; // [rsp+70h] [rbp-9h] BYREF
  unsigned __int64 v38; // [rsp+78h] [rbp-1h] BYREF
  void (__fastcall **v39)(_QWORD, unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *, unsigned __int64 *, unsigned __int64 *); // [rsp+80h] [rbp+7h] BYREF
  unsigned int v41; // [rsp+E8h] [rbp+6Fh] BYREF
  unsigned int v42; // [rsp+F0h] [rbp+77h]
  __int64 v43; // [rsp+F8h] [rbp+7Fh] BYREF

  v3 = a1;
  v4 = 0;
  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  sub_320((void *)(v3 + 132), 0x200u, 255);
  (*(void (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_7240, 0, &v43);
  (*(void (__fastcall **)(void *, _QWORD, void (__fastcall ***)(_QWORD, unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *, unsigned __int64 *, unsigned __int64 *)))(qword_A2A0 + 320))(
    &unk_7110,
    0,
    &v39);
  (*(void (__fastcall **)(__int64, unsigned __int64 *, _QWORD, _QWORD, _QWORD, _QWORD))v43)(v43, &v38, 0, 0, 0, 0);
  for ( i = 0; i < v38; ++i )
  {
    (*(void (__fastcall **)(__int64, unsigned __int64, unsigned __int64 *, _QWORD))(v43 + 8))(v43, i, &v37, 0);
    for ( j = 0; j < v37; ++j )
    {
      (*v39)(v39, i, j, &v36, &v35, &v34, &v33);
      v8 = v36;
      v9 = 0;
      if ( v36 != 0 )
      {
        v10 = v33;
        v11 = v34;
        v12 = v35;
        do
        {
          v13 = 0;
          if ( v12 != 0 )
          {
            do
            {
              v14 = 0;
              if ( v11 != 0 )
              {
                do
                {
                  v32 = 0;
                  if ( v10 != 0 )
                  {
                    v31 = (_WORD *)(v3 + 2 * (v4 + 66));
                    do
                    {
                      v15 = MEMORY[0xE00C1300];
                      for ( k = 0; k < 0x40u; ++k )
                      {
                        if ( (v15 & 1) != 0 )
                          break;
                        v15 >>= 1;
                      }
                      sub_4D00(0, (((k & 7) + (k >> 3 << 6)) << 17) + 536883180, &v41);
                      v17 = v41 >> 21;
                      LOBYTE(v17) = (v41 >> 21) & 0xF;
                      v42 = v17;
                      v18 = BYTE2(v41) & 0xF;
                      v19 = sub_6FC0();
                      v20 = 0;
                      v21 = v19 - 1;
                      for ( m = v18; m != 0; m >>= 1 )
                        ++v20;
                      v23 = (unsigned __int8)v42;
                      v24 = v21 + v20;
                      for ( n = 0; v23 != 0; v23 >>= 1 )
                        ++n;
                      v26 = i << (n + v24);
                      ++v4;
                      v27 = v24;
                      v10 = v33;
                      *v31 = (unsigned __int8)(v32 | (v14 << v21) | (v9 << v27) | v26);
                      v28 = ++v32 < v10;
                      ++v31;
                    }
                    while ( v28 );
                    v11 = v34;
                    v3 = a1;
                  }
                  ++v14;
                }
                while ( v14 < v11 );
                v12 = v35;
              }
              ++v13;
            }
            while ( v13 < v12 );
            v8 = v36;
          }
          ++v9;
        }
        while ( v9 < v8 );
      }
    }
  }
  *(_WORD *)(v3 + 128) = v4;
  sub_4E28(0x4000000000000LL, "%a Found %d Logical CPUs\n", v5, v4);
  return sub_4E28(0x4000000000000LL, "%a Exit\n", v29);
}
