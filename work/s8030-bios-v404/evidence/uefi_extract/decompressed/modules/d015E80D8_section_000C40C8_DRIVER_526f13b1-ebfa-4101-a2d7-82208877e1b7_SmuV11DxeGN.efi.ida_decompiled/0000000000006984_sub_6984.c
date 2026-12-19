__int64 __fastcall sub_6984(__int16 a1, _QWORD *a2, __int64 a3, __int64 a4)
{
  unsigned int v4; // ebx
  unsigned int v7; // edi
  char v8; // r9
  unsigned __int64 v9; // rcx
  unsigned __int64 v10; // rax
  _BYTE *v11; // rdx
  int v12; // eax
  __int64 v13; // r14
  __int64 v15; // rdx
  __int64 v16; // rcx
  __int64 v17; // r8
  __int16 *i; // rcx
  __int64 v19; // rax
  __int16 v20; // r9
  unsigned int v21[2]; // [rsp+30h] [rbp-20h] BYREF
  _QWORD v22[3]; // [rsp+38h] [rbp-18h]
  __int64 v23; // [rsp+90h] [rbp+40h] BYREF

  v4 = 0;
  v23 = 0;
  v7 = 1;
  if ( (sub_62D0(1, 16, 0, a4, &v23) & 0x8000000000000000uLL) != 0LL || (v8 = *(_BYTE *)(v23 + 439)) == 0 )
  {
LABEL_10:
    v22[0] = 0;
    v21[0] = 1413764686;
    v12 = sub_59E0((__int64)v21);
    v13 = v22[0];
    if ( v12 != 0 )
    {
      LODWORD(v23) = 0;
      sub_6FF4(0, &v23);
      if ( (_DWORD)v23 == 0 )
      {
        sub_4E28(1024, aIdsnvtablesize);
        return v7;
      }
      sub_4E28(1024, "Get IdsNV table size 0x%x\n", v23);
      v21[1] = 1413764686;
      v21[0] = v23 + 104;
      LOBYTE(v22[0]) = 7;
      *(_QWORD *)((char *)v22 + 1) = 0;
      v7 = sub_5920(v21, v15);
      if ( v7 != 0 )
      {
        sub_4E28(1024, aAllocateHeapFa);
        return v7;
      }
      v13 = *(_QWORD *)((char *)v22 + 1);
      v16 = *(_QWORD *)((char *)v22 + 1);
      *(_DWORD *)((unsigned int)v23 + *(_QWORD *)((char *)v22 + 1) + 100LL) = 21930;
      if ( (unsigned int)sub_6FF4(v16, &v23) != 0 )
      {
        sub_4E28(1024, aGetidsnvtableS);
        return 7;
      }
      if ( *(_DWORD *)((unsigned int)v23 + v13 + 100) != 21930 )
      {
        sub_4E28(1024, aCbsDataExceedT);
        return 2;
      }
    }
    v17 = 0;
    for ( i = (__int16 *)(v13 + 32); ; i = (__int16 *)((char *)i + v17) )
    {
      v20 = *i;
      if ( *i == -1 )
      {
LABEL_34:
        LOBYTE(v4) = *i == -1;
        return v4;
      }
      if ( (i[1] & 3) != 0 )
      {
        switch ( i[1] & 3 )
        {
          case 1:
            v19 = *(unsigned __int16 *)((char *)i + 3);
            v17 = 5;
            break;
          case 2:
            v19 = *(unsigned int *)((char *)i + 3);
            v17 = 7;
            break;
          case 3:
            v19 = *(_QWORD *)((char *)i + 3);
            v17 = 11;
            break;
          default:
            goto LABEL_31;
        }
      }
      else
      {
        v19 = *((unsigned __int8 *)i + 3);
        v17 = 4;
      }
      *a2 = v19;
LABEL_31:
      if ( v20 == a1 )
        goto LABEL_34;
    }
  }
  v9 = 0;
  while ( 1 )
  {
    if ( a1 == *(_WORD *)((char *)&unk_7820 + v9) )
    {
      v10 = 0;
      if ( *((_BYTE *)&unk_7820 + v9 + 16) != 0 )
        break;
    }
LABEL_9:
    v9 += 24LL;
    if ( v9 >= 0x138 )
      goto LABEL_10;
  }
  v11 = *(_BYTE **)((char *)&unk_7820 + v9 + 8);
  while ( *v11 != v8 )
  {
    ++v10;
    v11 += 16;
    if ( v10 >= *((unsigned __int8 *)&unk_7820 + v9 + 16) )
      goto LABEL_9;
  }
  *a2 = *(_QWORD *)(*(_QWORD *)((char *)&unk_7820 + v9 + 8) + 16 * v10 + 8);
  return 0;
}
