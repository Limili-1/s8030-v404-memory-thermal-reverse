void __fastcall sub_51FC(unsigned __int16 a1, __int64 a2, __int64 a3, _QWORD *a4)
{
  __int64 v4; // rax

  *(_WORD *)a3 = a1;
  if ( a1 > 5u )
  {
    if ( a1 == 6 )
    {
      *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
      *(_WORD *)(a3 + 8) = *(_WORD *)(a2 + 8);
      goto LABEL_21;
    }
    if ( a1 != 7 )
    {
      if ( a1 == 8 )
      {
        *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
        *(_WORD *)(a3 + 8) = *(_WORD *)(a2 + 8);
        *(_QWORD *)(a3 + 16) = *(_QWORD *)(a2 + 16);
        *(_QWORD *)(a3 + 24) = *(_QWORD *)(a2 + 24);
        *(_QWORD *)(a3 + 32) = *(_QWORD *)(a2 + 32);
        *(_QWORD *)(a3 + 40) = *(_QWORD *)(a2 + 40);
        *a4 = 48;
        return;
      }
      if ( a1 != 9 )
        return;
      *(_QWORD *)(a3 + 8) = *(_QWORD *)a2;
      v4 = *(_QWORD *)(a2 + 8);
LABEL_12:
      *(_QWORD *)(a3 + 16) = v4;
      *a4 = 24;
      return;
    }
    *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
    *(_WORD *)(a3 + 8) = *(_WORD *)(a2 + 8);
LABEL_10:
    *(_QWORD *)(a3 + 16) = *(_QWORD *)(a2 + 16);
    *(_QWORD *)(a3 + 24) = *(_QWORD *)(a2 + 24);
    *(_QWORD *)(a3 + 32) = *(_QWORD *)(a2 + 32);
    *a4 = 40;
    return;
  }
  if ( a1 == 5 )
  {
LABEL_9:
    *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
    *(_QWORD *)(a3 + 8) = *(_QWORD *)(a2 + 8);
    goto LABEL_10;
  }
  if ( a1 == 0 )
  {
LABEL_11:
    *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
    *(_QWORD *)(a3 + 8) = *(_QWORD *)(a2 + 8);
    v4 = *(_QWORD *)(a2 + 16);
    goto LABEL_12;
  }
  if ( a1 != 1 )
  {
    if ( a1 != 2 )
    {
      if ( a1 != 3 )
      {
        if ( a1 != 4 )
          return;
        goto LABEL_8;
      }
      goto LABEL_11;
    }
    goto LABEL_9;
  }
LABEL_8:
  *(_DWORD *)(a3 + 4) = *(_DWORD *)a2;
  *(_QWORD *)(a3 + 8) = *(_QWORD *)(a2 + 8);
LABEL_21:
  *(_QWORD *)(a3 + 16) = *(_QWORD *)(a2 + 16);
  *(_QWORD *)(a3 + 24) = *(_QWORD *)(a2 + 24);
  *a4 = 32;
}
