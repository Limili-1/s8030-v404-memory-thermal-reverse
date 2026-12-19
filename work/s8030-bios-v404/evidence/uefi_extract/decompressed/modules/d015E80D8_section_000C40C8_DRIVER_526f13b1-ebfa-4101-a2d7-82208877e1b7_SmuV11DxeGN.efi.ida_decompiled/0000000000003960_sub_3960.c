char __fastcall sub_3960(__int64 a1, _BYTE *a2, double a3)
{
  unsigned int v5; // eax
  int v6; // esi
  __int64 v7; // rdx
  __int64 v8; // rbx
  __int64 v9; // rcx
  unsigned __int8 v10; // r15
  char v11; // r12
  _BYTE *v12; // rax
  int v13; // ebp
  int v14; // r8d
  unsigned int v15; // r14d
  int v16; // r8d
  char *v17; // rcx
  __int64 i; // rdx
  __int64 v19; // rdx
  unsigned int v20; // eax
  int v21; // r8d
  __int64 v22; // rdx
  __int64 v23; // r9
  __int64 v24; // r8
  __int64 v25; // rcx
  int v27; // [rsp+60h] [rbp+8h]
  int v28; // [rsp+60h] [rbp+8h]
  int v29; // [rsp+60h] [rbp+8h]

  sub_4E28(0x100000, "%a Enter\n", a3);
  LOBYTE(v5) = *(_BYTE *)(a1 + 21);
  if ( (_BYTE)v5 == 2 || (_BYTE)v5 == 5 )
  {
    sub_4E28(0x100000, aFoundServerHot);
    sub_4E28(0x100000, "  Port.PortId = %d\n", *(unsigned __int8 *)(a1 + 29) >> 4);
    sub_4E28(0x100000, "  Port.PcieBridgeId = %d\n", *(_BYTE *)(a1 + 34) & 0xF);
    sub_4E28(0x100000, "  Port.Address = %x\n", *(_DWORD *)(a1 + 30));
    sub_4E28(0x100000, aType);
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
    v10 = 0;
    v11 = 0;
    if ( *a2 != 0 )
    {
      v12 = a2 + 8;
      do
      {
        if ( *(_DWORD *)(a1 + 30) == *((_DWORD *)v12 - 1) )
        {
          v6 = *(_DWORD *)v12;
          v10 = v12[4];
          v11 = v12[5];
        }
        v12 += 12;
        --v9;
      }
      while ( v9 != 0 );
    }
    sub_4E28(0x100000, "  Found SlotNum     = %d\n", v6);
    sub_4E28(0x100000, "        Mask        = 0x%02x\n", v10);
    v13 = -1;
    v14 = -1;
    v15 = (*(unsigned __int8 *)(a1 + 19) << 12) | 0x6C;
    if ( (v15 | (unsigned __int64)*(unsigned int *)(v8 + 14)) < 0x10000000 )
      v14 = *(_DWORD *)(((*(unsigned __int8 *)(a1 + 19) << 12) | 0x6Cu | (unsigned __int64)*(unsigned int *)(v8 + 14))
                      + 0xE0000000);
    v27 = v14;
    sub_4E28(0x100000, "  SlotCap (in)      = %x\n", v14);
    v16 = v27;
    v17 = (char *)&unk_7361;
    for ( i = 8; i != 0; --i )
    {
      if ( v11 == *(v17 - 1) && (v10 & (unsigned __int8)*v17) != 0 )
        v16 &= ~*(_DWORD *)(v17 + 3);
      v17 += 8;
    }
    v28 = v16;
    sub_4E28(0x100000, "  SlotCap (out)     = %x\n", v16);
    v20 = v15 | *(_DWORD *)(v8 + 14);
    if ( v20 < 0x10000000 )
      *(_DWORD *)(v20 + 0xE0000000LL) = v28;
    sub_4AF0(v15 | *(_DWORD *)(v8 + 14), v19, 0x7FFFF, (unsigned int)(v6 << 19));
    v21 = -1;
    if ( (*(unsigned int *)(v8 + 14) | (unsigned __int64)(*(unsigned __int8 *)(a1 + 19) << 12) | 0x70) < 0x10000000 )
      v21 = *(_DWORD *)((*(unsigned int *)(v8 + 14) | (unsigned __int64)(*(unsigned __int8 *)(a1 + 19) << 12) | 0x70)
                      + 0xE0000000);
    v29 = v21;
    sub_4E28(0x100000, "  SlotCtl           = %x\n", v21);
    if ( (v29 & 0x400000) != 0 )
    {
      sub_4E28(0x100000, aFoundEndpointP);
      v23 = 299;
      v24 = 4294966484LL;
    }
    else
    {
      sub_4E28(0x100000, aNoEndpointPowe);
      v23 = 1065;
      v24 = 4294966230LL;
    }
    sub_4AF0(*(_DWORD *)(v8 + 14) | (*(unsigned __int8 *)(a1 + 19) << 12) | 0x70u, v22, v24, v23);
    if ( (*(unsigned int *)(v8 + 14) | (unsigned __int64)(*(unsigned __int8 *)(a1 + 19) << 12) | 0x70) < 0x10000000 )
      v13 = *(_DWORD *)((*(unsigned int *)(v8 + 14) | (unsigned __int64)(*(unsigned __int8 *)(a1 + 19) << 12) | 0x70)
                      + 0xE0000000);
    sub_4E28(0x100000, "  SlotCtl (out)     = %x\n", v13);
    v5 = *(_DWORD *)(v8 + 14) | (*(unsigned __int8 *)(a1 + 19) << 12) | 0x70;
    if ( v5 < 0x10000000 )
    {
      v25 = v5;
      *(_DWORD *)(v25 + 3758096384LL) = v13;
      LOBYTE(v5) = v13;
    }
  }
  return v5;
}
