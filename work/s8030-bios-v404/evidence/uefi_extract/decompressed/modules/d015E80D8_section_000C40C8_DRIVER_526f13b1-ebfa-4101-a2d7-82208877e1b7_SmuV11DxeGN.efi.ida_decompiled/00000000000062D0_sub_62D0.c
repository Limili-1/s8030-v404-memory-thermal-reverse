unsigned __int64 __fastcall sub_62D0(int a1, int a2, int a3, __int64 a4, __int64 *a5)
{
  __int64 *v5; // r13
  unsigned int v8; // edi
  __int64 v9; // rbp
  _QWORD *v10; // r14
  _DWORD *v11; // rsi
  _DWORD *v12; // rbx
  int v13; // eax
  __int64 *v14; // rdx
  __int64 i; // r8
  unsigned __int8 *v17; // [rsp+30h] [rbp-838h] BYREF
  _QWORD v18[256]; // [rsp+40h] [rbp-828h] BYREF

  v5 = a5;
  v8 = 0;
  *a5 = 0;
  v9 = 0;
  sub_4E28(0x80000000LL, "AmdPspGetApobEntryInstance %x %x %x\n", a1, a2, a3);
  v18[0] = 0;
  v10 = v18;
  sub_4E28(0x80000000LL, "AmdPspGetApobEntry %x %x\n", a1, a2);
  if ( (sub_6288(&v17) & 0x8000000000000000uLL) != 0LL )
  {
    sub_4E28(0x80000000LL, aApoblibInfoDat);
LABEL_23:
    sub_4E28(0x80000000LL, aNoEntryFound);
    return 0x800000000000000EuLL;
  }
  if ( *v17 == 0 )
  {
    sub_4E28(0x80000000LL, aErrorDetectedI);
    goto LABEL_23;
  }
  v11 = *((_DWORD **)v17 + 1);
  sub_4E28(
    0x80000000LL,
    "ApobInfoPtr %x Supported %x ApobAddr %x ApobSize %x\n",
    (_DWORD)v17,
    *v17,
    (_DWORD)v11,
    *((_DWORD *)v17 + 1));
  sub_4E28(0x80000000LL, "AmdPspGetApobEntry %x %x\n", a1, a2);
  sub_4E28(0x80000000LL, "APOB Addr %x\n", (_DWORD)v11);
  if ( v11[1] < 5u )
  {
    sub_4E28(0x80000000LL, aApobVersionIsN);
    goto LABEL_23;
  }
  v12 = (_DWORD *)((char *)v11 + (unsigned int)v11[3]);
  if ( v12 < (_DWORD *)((char *)v11 + (unsigned int)v11[2]) )
  {
    do
    {
      if ( *v12 == a1 && v12[1] == a2 )
      {
        *v10++ = v12;
        ++v8;
        sub_4E28(0x80000000LL, "Type found @0x%x\n", (_DWORD)v12);
      }
      v12 = (_DWORD *)((char *)v12 + (unsigned int)v12[3]);
    }
    while ( v12 < (_DWORD *)((char *)v11 + (unsigned int)v11[2]) );
    v5 = a5;
  }
  sub_4E28(0x80000000LL, "Total  %d entries found\n", v8);
  if ( v8 == 0 )
  {
    sub_4E28(0x80000000LL, aApobentryNotFo, 0);
    goto LABEL_23;
  }
  v13 = 0;
  v14 = v18;
  for ( i = v8; i != 0; --i )
  {
    if ( *(_DWORD *)(*v14 + 8) == a3 )
    {
      ++v13;
      v9 = *v14;
    }
    ++v14;
  }
  if ( v13 == 0 )
    return 0x800000000000000EuLL;
  if ( v13 != 1 )
    return 0x8000000000000003uLL;
  sub_4E28(0x80000000LL, "Instance found @0x%x\n", v9);
  *v5 = v9;
  return 0;
}
