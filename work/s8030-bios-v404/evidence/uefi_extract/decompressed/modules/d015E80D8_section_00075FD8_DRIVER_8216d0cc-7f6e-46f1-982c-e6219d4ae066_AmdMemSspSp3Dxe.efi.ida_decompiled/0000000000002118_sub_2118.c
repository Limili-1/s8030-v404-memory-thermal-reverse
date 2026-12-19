unsigned __int64 __fastcall sub_2118(__int64 a1, __int16 a2, char *a3, char **a4, _BYTE **a5, char *a6)
{
  char *v6; // rbx
  unsigned __int64 v8; // r14
  int v9; // edi
  char *v10; // rsi
  int v11; // eax
  char *v12; // rbx
  bool v13; // r12
  bool v14; // r15
  __int64 v15; // rcx
  bool v16; // zf
  char *v17; // rdx
  unsigned __int64 v18; // rcx
  __int64 v19; // rcx
  _BYTE **v20; // r12
  char *v21; // r15
  unsigned __int64 v22; // rcx
  __int64 v23; // rcx
  __int64 v24; // r15
  char *v25; // rdx
  unsigned __int64 v26; // r8
  char *v27; // rcx
  char *v28; // rsi
  int v29; // edi
  __int64 v30; // rcx
  unsigned __int64 v31; // r14
  char *v32; // rdx
  unsigned __int64 v33; // r8
  __int64 v35; // [rsp+60h] [rbp+40h] BYREF
  __int16 v36; // [rsp+68h] [rbp+48h] BYREF
  char **v37; // [rsp+78h] [rbp+58h]

  v37 = a4;
  v36 = a2;
  v35 = a1;
  v6 = a6;
  v8 = 4;
  if ( a6 != a3 )
    sub_300(a6, a3, 4u);
  v9 = 4;
  v10 = v6 + 4;
  if ( &v35 != (__int64 *)a3 )
    sub_300((char *)&v35, a3, 4u);
  v11 = v35;
  v12 = a3 + 4;
  v13 = false;
  v14 = false;
  while ( 1 )
  {
    if ( v8 >= (v11 & 0xFFFFFFu) )
      return 0x800000000000000EuLL;
    if ( (v12[1] & 0x7F) != 0 && v10 != v12 )
    {
      sub_300(v10, v12, v12[1] & 0x7F);
      v11 = v35;
    }
    v15 = v12[1] & 0x7F;
    v10 += v15;
    v9 += v15;
    if ( *v12 == 14 )
    {
      v13 = *(_QWORD *)(v12 + 2) == qword_3030 && *(_QWORD *)(v12 + 10) == qword_3038;
    }
    else if ( *v12 == 1 || *v12 == 93 )
    {
      v14 = true;
      if ( v12 + 2 != (char *)&v36 )
      {
        v16 = sub_360(v12 + 2, &v36, 2) == 0;
        v11 = v35;
        if ( !v16 )
          v14 = false;
      }
    }
    if ( v13 && v14 )
    {
      v17 = *v37;
      if ( (((unsigned __int8)(*v37)[1] ^ (unsigned __int8)v12[1]) & 0x7F) == 0 )
      {
        if ( (v17[1] & 0x7F) == 0 || v12 == v17 )
        {
          v18 = 0;
        }
        else
        {
          v18 = sub_360(v12, v17, v17[1] & 0x7F);
          v11 = v35;
        }
        if ( v18 == 0 )
          break;
      }
    }
    v19 = v12[1] & 0x7F;
    v8 += v19;
    v12 += v19;
  }
  v20 = a5;
  if ( a5 != nullptr )
  {
    v21 = *a5;
    while ( 1 )
    {
      v23 = v12[1] & 0x7F;
      v8 += v23;
      v12 += v23;
      if ( v8 >= (v11 & 0xFFFFFFuLL) )
        break;
      if ( (((unsigned __int8)v21[1] ^ (unsigned __int8)v12[1]) & 0x7F) == 0 )
      {
        if ( (v21[1] & 0x7F) == 0 || v12 == v21 )
        {
          v22 = 0;
        }
        else
        {
          v22 = sub_360(v12, v21, v21[1] & 0x7F);
          v11 = v35;
        }
        if ( v22 == 0 )
          break;
      }
    }
    if ( v8 >= (v11 & 0xFFFFFFuLL) )
      return 0x800000000000000EuLL;
  }
  v24 = (*v37)[1] & 0x7F;
  v25 = &(*v37)[v24];
  v26 = (unsigned __int64)&v37[2][-v24];
  if ( v26 != 0 && v10 != v25 )
  {
    sub_300(v10, v25, v26);
    v11 = v35;
  }
  v27 = &v37[2][-v24];
  v28 = &v10[(_QWORD)v27];
  v29 = (_DWORD)v27 + v9;
  if ( v20 != nullptr )
  {
    if ( (v12[1] & 0x7F) != 0 && v28 != v12 )
    {
      sub_300(v28, v12, v12[1] & 0x7F);
      v11 = v35;
    }
    v30 = v12[1] & 0x7F;
    v28 += v30;
    v29 += v30;
  }
  v31 = (v12[1] & 0x7F) + v8;
  v32 = &a3[v31];
  v33 = (v11 & 0xFFFFFFLL) - v31;
  if ( v33 != 0 && v28 != v32 )
  {
    sub_300(v28, v32, v33);
    v11 = v35;
  }
  LODWORD(v35) = (v11 ^ ((v11 & 0xFFFFFF) - v31 + v29)) & 0xFFFFFF ^ v11;
  if ( a6 != (char *)&v35 )
    sub_300(a6, (char *)&v35, 4u);
  return 0;
}
