__int64 __fastcall sub_23DC(__int64 a1, __int64 a2, __int16 a3, __int64 a4, _BYTE **a5)
{
  char *v7; // rdi
  char *v8; // r15
  __int64 result; // rax
  __int64 v10; // rsi
  __int64 v11; // rbx
  __int64 v12; // rcx
  unsigned int v13; // r12d
  char *v14; // r14
  char v15; // r13
  char **v16; // rdi
  char *v17; // rbx
  __int64 v18; // r8
  unsigned int v19; // [rsp+30h] [rbp-28h]
  char *v20; // [rsp+38h] [rbp-20h] BYREF
  __int64 v21; // [rsp+40h] [rbp-18h]
  __int64 v23; // [rsp+A8h] [rbp+50h] BYREF
  __int16 v24; // [rsp+B0h] [rbp+58h]
  char **v25; // [rsp+B8h] [rbp+60h]

  v25 = (char **)a4;
  v24 = a3;
  v23 = a2;
  v7 = nullptr;
  v20 = nullptr;
  v8 = nullptr;
  result = (*(__int64 (__fastcall **)(__int64, __int64, char **, _QWORD))(qword_3B70 + 32))(qword_3B70, a1, &v20, 0);
  if ( result == 0x8000000000000005uLL )
  {
    v10 = sub_272C(0x8000000000000005uLL, v20);
    if ( v10 == 0 )
      return 0x8000000000000009uLL;
    v11 = (*(__int64 (__fastcall **)(__int64, __int64, char **, __int64))(qword_3B70 + 32))(qword_3B70, a1, &v20, v10);
    if ( v11 >= 0 )
    {
      v20 += *(_QWORD *)(a4 + 16);
      v21 = sub_275C(v20);
      v7 = (char *)v21;
      if ( v21 != 0 && (v8 = (char *)sub_275C(v20)) != nullptr )
      {
        v13 = 20;
        if ( v7 != (char *)v10 )
          sub_300(v7, (char *)v10, 0x14u);
        v14 = v7 + 20;
        v15 = 0;
        v19 = *(_DWORD *)(v10 + 16);
        if ( v19 <= 0x14 )
          goto LABEL_25;
        v16 = v25;
        do
        {
          v17 = (char *)(v10 + v13);
          if ( &v23 != (__int64 *)v17 )
            sub_300((char *)&v23, (char *)(v10 + v13), 4u);
          v13 += *(_DWORD *)v17 & 0xFFFFFF;
          if ( v17[3] == 2 && (sub_2118(v12, v24, v17, v16, a5, v8) & 0x8000000000000000uLL) == 0LL )
          {
            v15 = 1;
            v17 = v8;
          }
          if ( &v23 != (__int64 *)v17 )
            sub_300((char *)&v23, v17, 4u);
          if ( (v23 & 0xFFFFFF) != 0 && v14 != v17 )
            sub_300(v14, v17, v23 & 0xFFFFFF);
          v14 += v23 & 0xFFFFFF;
        }
        while ( v13 < v19 );
        v7 = (char *)v21;
        if ( v15 != 0 )
        {
          v20 = &v14[-v21];
          v18 = v21;
          *(_DWORD *)(v21 + 16) = (_DWORD)v14 - v21;
          v11 = (*(__int64 (__fastcall **)(__int64, __int64, __int64))(qword_3B70 + 16))(qword_3B70, a1, v18);
        }
        else
        {
LABEL_25:
          v11 = 0x800000000000000EuLL;
        }
      }
      else
      {
        v11 = 0x8000000000000009uLL;
      }
    }
    (*(void (__fastcall **)(__int64))(qword_3B48 + 72))(v10);
    if ( v7 != nullptr )
      (*(void (__fastcall **)(char *))(qword_3B48 + 72))(v7);
    if ( v8 != nullptr )
      (*(void (__fastcall **)(char *))(qword_3B48 + 72))(v8);
    return v11;
  }
  return result;
}
