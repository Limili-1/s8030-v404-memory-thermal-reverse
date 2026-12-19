__int64 sub_1DFC(_QWORD *a1, __int64 a2, ...)
{
  _DWORD *v2; // rdi
  int v5; // ebx
  _DWORD *v6; // rax
  va_list v7; // r8
  unsigned int v8; // ebx
  _QWORD *v9; // rax
  _QWORD *v10; // rsi
  __int64 v11; // rax
  va_list v12; // r14
  char *v13; // rbx
  char *v14; // rdx
  __int64 v15; // rbp
  __int64 v16; // rax
  __int64 v17; // rcx
  _QWORD v19[9]; // [rsp+20h] [rbp-48h] BYREF
  _DWORD *v20; // [rsp+80h] [rbp+18h] BYREF
  va_list va; // [rsp+80h] [rbp+18h]
  va_list va1; // [rsp+88h] [rbp+20h] BYREF

  va_start(va1, a2);
  va_start(va, a2);
  v20 = va_arg(va1, _DWORD *);
  v2 = v20;
  v5 = 0;
  v6 = v20;
  if ( v20 == nullptr )
    return 0;
  va_copy(v7, va);
  do
  {
    ++v7;
    v5 += *v6 - 4;
    v6 = *v7;
  }
  while ( *v7 != nullptr );
  if ( v5 == 0 )
    return 0;
  v8 = v5 + 24;
  v9 = (_QWORD *)sub_275C(v8);
  v10 = v9;
  if ( v9 == nullptr )
    return 0;
  *v9 = *a1;
  v11 = a1[1];
  va_copy(v12, va);
  v10[1] = v11;
  *((_DWORD *)v10 + 4) = v8;
  v13 = (char *)v10 + 20;
  do
  {
    v14 = (char *)(v2 + 1);
    v15 = (unsigned int)(*v2 - 4);
    if ( *v2 != 4 && v13 != v14 )
      sub_300(v13, v14, (unsigned int)v15);
    ++v12;
    v13 += v15;
    v2 = *v12;
  }
  while ( *v12 != nullptr );
  if ( v13 != byte_3B18 )
    sub_300(v13, byte_3B18, 4u);
  v16 = (*(__int64 (__fastcall **)(__int64, _QWORD *, __int64, _QWORD *))qword_3B70)(qword_3B70, v10, a2, v19);
  v17 = v19[0];
  if ( v16 < 0 )
    v17 = 0;
  v19[0] = v17;
  (*(void (__fastcall **)(_QWORD *))(qword_3B48 + 72))(v10);
  return v19[0];
}
