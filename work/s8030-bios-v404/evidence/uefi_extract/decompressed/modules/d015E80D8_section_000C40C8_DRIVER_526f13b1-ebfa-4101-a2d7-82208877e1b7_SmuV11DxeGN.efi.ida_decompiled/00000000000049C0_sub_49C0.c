__int64 __fastcall sub_49C0(unsigned int a1, int a2, _WORD *a3)
{
  __int64 v3; // rdi
  __int64 result; // rax
  int v7; // ebx
  int v8; // ebx
  int v9; // ebx
  int v10; // ebx
  int v11; // ebx

  v3 = a1;
  if ( a2 >= 129 )
  {
    sub_5078((unsigned int)(a2 - 128), qword_A2E0 + (a1 & 0xFFFFFFF));
    result = sub_4E28(0x2000000, "  R S3 SAVE Script: Address 0x%08x, Width 0x%08x \n", v3, a2);
  }
  v7 = a2 - 1;
  if ( v7 != 0 )
  {
    v8 = v7 - 1;
    if ( v8 == 0 )
    {
LABEL_11:
      if ( (unsigned int)v3 < 0x10000000 )
        *(_WORD *)(v3 + 3758096384LL) = *a3;
      return result;
    }
    v9 = v8 - 1;
    if ( v9 == 0 )
    {
LABEL_9:
      if ( (unsigned int)v3 < 0x10000000 )
        *(_DWORD *)(v3 + 3758096384LL) = *(_DWORD *)a3;
      return result;
    }
    v10 = v9 - 126;
    if ( v10 != 0 )
    {
      v11 = v10 - 1;
      if ( v11 != 0 )
      {
        if ( v11 != 1 )
          return result;
        goto LABEL_9;
      }
      goto LABEL_11;
    }
  }
  if ( (unsigned int)v3 < 0x10000000 )
    *(_BYTE *)(v3 + 3758096384LL) = *(_BYTE *)a3;
  return result;
}
