char __fastcall sub_3CC0(__int64 a1, _BYTE *a2, double a3)
{
  char result; // al
  int v6; // edi
  __int64 v7; // r14
  __int64 v8; // rbx
  __int64 v9; // rcx
  int *v10; // rax
  unsigned int v11; // ebp
  int v12; // r9d
  __int64 v13; // rdx

  sub_4E28(0x100000, "%a Enter\n", a3);
  result = *(_BYTE *)(a1 + 21);
  if ( result == 2 || result == 5 )
  {
    sub_4E28(0x100000, aFoundServerHot);
    sub_4E28(0x100000, "  Port.PortId = %d\n", *(unsigned __int8 *)(a1 + 29) >> 4);
    sub_4E28(0x100000, "  Port.PcieBridgeId = %d\n", *(_BYTE *)(a1 + 34) & 0xF);
    sub_4E28(0x100000, "  Port.Address = %x\n", *(_DWORD *)(a1 + 30));
    v6 = 0;
    v7 = a1;
    if ( (*(_DWORD *)a1 & 0x1000000) == 0 )
    {
      while ( *(_WORD *)(v7 + 4) != 0 )
      {
        v7 -= *(unsigned __int16 *)(v7 + 4);
        if ( (*(_DWORD *)v7 & 0x1000000) != 0 )
          goto LABEL_8;
      }
      v7 = 0;
    }
LABEL_8:
    v8 = a1;
    if ( (*(_DWORD *)a1 & 0x2000000) == 0 )
    {
      while ( *(_WORD *)(v8 + 4) != 0 )
      {
        v8 -= *(unsigned __int16 *)(v8 + 4);
        if ( (*(_DWORD *)v8 & 0x2000000) != 0 )
          goto LABEL_13;
      }
      v8 = 0;
    }
LABEL_13:
    sub_4DCC(
      (unsigned __int8)(*(_DWORD *)(v8 + 14) >> 20),
      (*(unsigned __int8 *)(v8 + 12) << 20) + 286785600 + (*(unsigned __int8 *)(v7 + 10) << 22),
      4294967294LL,
      0);
    sub_4E28(0x100000, "  PROG DevNum = %d\n", *(unsigned __int8 *)(a1 + 19) >> 3);
    sub_4E28(0x100000, "  PROG FunNum = %d\n", *(_BYTE *)(a1 + 19) & 7);
    sub_4E28(0x100000, "  PROG Addr = %x\n", *(_DWORD *)(a1 + 30));
    v9 = (unsigned __int8)*a2;
    if ( *a2 != 0 )
    {
      v10 = (int *)(a2 + 8);
      do
      {
        if ( *(_DWORD *)(a1 + 30) == *(v10 - 1) )
          v6 = *v10;
        v10 += 3;
        --v9;
      }
      while ( v9 != 0 );
    }
    sub_4E28(0x100000, "  Found SlotNum     = %d\n", v6);
    v11 = (*(unsigned __int8 *)(a1 + 19) << 12) | 0x6C;
    if ( (v11 | (unsigned __int64)*(unsigned int *)(v8 + 14)) < 0x10000000 )
      v12 = *(_DWORD *)(((*(unsigned __int8 *)(a1 + 19) << 12) | 0x6Cu | (unsigned __int64)*(unsigned int *)(v8 + 14))
                      + 0xE0000000);
    else
      v12 = -1;
    sub_4E28(0x100000, "  Addr/Val= %x/%x\n", v11, v12);
    sub_4AF0(v11 | *(_DWORD *)(v8 + 14), v13, 0x7FFFF, (unsigned int)(v6 << 19));
    return sub_4DCC(
             (unsigned __int8)(*(_DWORD *)(v8 + 14) >> 20),
             (*(unsigned __int8 *)(v8 + 12) << 20)
           + 286524268
           + (((*(unsigned __int8 *)(a1 + 29) >> 4) & 7) << 12)
           + (*(unsigned __int8 *)(v7 + 10) << 22),
             0,
             v6 | 0x80000000);
  }
  return result;
}
