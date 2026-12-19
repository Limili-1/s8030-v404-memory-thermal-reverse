__int64 __fastcall sub_3EFC(__int64 a1, __int64 a2, double a3)
{
  __int64 v3; // r12
  int v4; // ebx
  __int64 v5; // r14
  __int64 result; // rax
  __int64 v7; // rdi
  __int64 v8; // r8
  __int64 v9; // r9
  unsigned __int8 v10; // r10
  char v11; // r11
  __int64 v12; // r15
  int v13; // edx
  int v14; // eax
  __int64 v15; // rsi
  int v16; // eax
  int v17; // r12d
  __int64 v18; // r13
  __int64 v19; // rax
  unsigned __int8 v20; // al
  __int64 v21; // rdx
  __int64 v22; // r12
  char *v23; // rcx
  char *v24; // rcx
  char *v25; // rcx
  int v26; // eax
  _DWORD *v27; // rcx
  __int64 v28; // rax
  int v29; // edi
  int *v30; // rsi
  unsigned int v31; // eax
  int v32; // edi
  int v33; // edi
  __int64 v34; // rcx
  unsigned int v35; // eax
  unsigned int v36; // eax
  int v37; // edi
  __int64 v38; // r15
  int v39; // r14d
  __int64 v40; // rax
  __int64 v41; // rax
  unsigned int v42; // eax
  __int64 v43; // rax
  __int64 v44; // rax
  __int64 v45; // rax
  __int64 v46; // rax
  unsigned int v47; // eax
  __int64 v48; // rcx
  double v49; // xmm2_8
  _QWORD v50[3]; // [rsp+20h] [rbp-E0h] BYREF
  __int64 v51; // [rsp+38h] [rbp-C8h]
  _BYTE v52[1232]; // [rsp+40h] [rbp-C0h] BYREF
  int v54; // [rsp+528h] [rbp+428h] BYREF
  __int64 v55; // [rsp+530h] [rbp+430h] BYREF
  __int64 v56; // [rsp+538h] [rbp+438h] BYREF

  v3 = a1;
  sub_4E28(0x100000, "%a\n", a3);
  v4 = 0;
  if ( (*(__int64 (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_7220, 0, &v56) >= 0 )
  {
    v5 = *(_QWORD *)(v56 + 8);
    result = (*(__int64 (__fastcall **)(__int64, __int64, __int64 *))(qword_A2A0 + 64))(6, 1152, &v55);
    v51 = result;
    if ( result < 0 )
      return result;
    (*(void (__fastcall **)(__int64, __int64, _QWORD))(qword_A2A0 + 360))(v55, 1152, 0);
    v52[0] = 0;
    v7 = 0;
    if ( v5 != 0 )
    {
      do
      {
        v9 = sub_64F4(v3);
        v12 = v9;
        if ( v9 != 0 )
        {
          while ( 1 )
          {
            if ( *(_BYTE *)(v5 + 6) == *(_BYTE *)(v9 + 10) )
            {
              v7 = v9;
              if ( (*(_DWORD *)v9 & 0x1000000) != 0 )
              {
LABEL_10:
                v8 = *(unsigned __int8 *)(v5 + 4);
                v13 = *(unsigned __int16 *)(v9 + 18);
                while ( (unsigned int)v8 < v13 + (unsigned int)*(unsigned __int8 *)(v7 + 12)
                     || *(unsigned __int8 *)(v5 + 5) > v13 + (unsigned int)*(unsigned __int8 *)(v7 + 13) )
                {
                  v14 = *(_DWORD *)v7;
                  v7 += 18;
                  if ( v14 < 0 )
                    v7 = 0;
                  if ( v7 == 0 )
                    goto LABEL_19;
                }
                v11 = 1;
              }
              else
              {
                while ( *(_WORD *)(v7 + 8) != 0 )
                {
                  v7 += *(unsigned __int16 *)(v7 + 8);
                  if ( (*(_DWORD *)v7 & 0x1000000) != 0 )
                    goto LABEL_10;
                }
                v7 = 0;
              }
            }
LABEL_19:
            if ( v11 == 1 )
              break;
            if ( (*(_DWORD *)v9 & 0x20000000) == 0 )
            {
              v9 += *(unsigned __int16 *)(v9 + 6);
              if ( v9 != 0 )
                continue;
            }
            goto LABEL_50;
          }
          v15 = v7;
          if ( (*(_DWORD *)v7 & 0x800000) != 0 )
          {
LABEL_26:
            while ( *(unsigned __int8 *)(v5 + 4) != *(_WORD *)(v15 + 11)
                 || *(unsigned __int8 *)(v5 + 5) != *(_WORD *)(v15 + 13)
                 || *(_BYTE *)(v15 + 21) == 0 )
            {
              v16 = *(_DWORD *)v15;
              v15 += 105;
              if ( v16 < 0 )
                v15 = 0;
              if ( v15 == 0 )
                goto LABEL_50;
            }
            v17 = *(unsigned __int8 *)(v5 + 7);
            v52[12 * v10 + 12] = *(_DWORD *)(v5 + 12) >> 18;
            v52[12 * v52[0] + 13] = *(_BYTE *)(v5 + 8) & 7;
            *(_DWORD *)&v52[12 * v52[0] + 8] = v17;
            *(_DWORD *)&v52[12 * v52[0]++ + 4] = *(_DWORD *)(v15 + 30);
            sub_4E28(0x100000, "  SlotNum: %x\n", v17);
            sub_4E28(0x100000, "  Addr: %x\n", *(_DWORD *)(v15 + 30));
            sub_4E28(0x100000, "  Entries: %x\n", v52[0]);
            sub_4E28(
              0x100000,
              "Found this slot at StartLane %d and EndLane %d\n",
              *(unsigned __int16 *)(v15 + 11),
              *(unsigned __int16 *)(v15 + 13));
            sub_4E28(0x100000, "  SlotNum: %x\n", v17);
            v18 = v15;
            if ( (*(_DWORD *)v15 & 0x2000000) == 0 )
            {
              while ( *(_WORD *)(v18 + 4) != 0 )
              {
                v18 -= *(unsigned __int16 *)(v18 + 4);
                if ( (*(_DWORD *)v18 & 0x2000000) != 0 )
                  goto LABEL_38;
              }
              v18 = 0;
            }
LABEL_38:
            v7 = v15;
            if ( (*(_DWORD *)v15 & 0x1000000) == 0 )
            {
              while ( *(_WORD *)(v7 + 4) != 0 )
              {
                v7 -= *(unsigned __int16 *)(v7 + 4);
                if ( (*(_DWORD *)v7 & 0x1000000) != 0 )
                  goto LABEL_43;
              }
              v7 = 0;
            }
LABEL_43:
            v19 = sub_4958();
            v20 = (*(__int64 (__fastcall **)(__int64))(v19 + 8))(782);
            v21 = v55;
            v22 = v17 - (unsigned int)v20;
            v23 = (char *)(v55 + 4 * v22);
            if ( v23 != (char *)(v5 + 8) )
            {
              sub_340(v23, (char *)(v5 + 8), 4u);
              v21 = v55;
            }
            v24 = (char *)(v21 + 4 * (v22 + 96));
            if ( v24 != (char *)(v5 + 12) )
            {
              sub_340(v24, (char *)(v5 + 12), 4u);
              v21 = v55;
            }
            v25 = (char *)(v21 + 4 * (v22 + 192));
            if ( v25 != (char *)(v5 + 16) )
            {
              sub_340(v25, (char *)(v5 + 16), 4u);
              v21 = v55;
            }
            *(_DWORD *)(v21 + 4 * v22) ^= (*(_DWORD *)(v21 + 4 * v22)
                                         ^ ((*(unsigned __int8 *)(v18 + 12) | (4 * *(unsigned __int8 *)(v7 + 10))) << 12))
                                        & 0x7000;
            sub_4E28(
              0x100000,
              "  PcieTileInstance: %x\n",
              *(unsigned __int8 *)(v18 + 12) | (4 * *(unsigned __int8 *)(v7 + 10)));
            *(_DWORD *)(v55 + 4 * v22) ^= (*(_DWORD *)(v55 + 4 * v22) ^ (32 * *(unsigned __int8 *)(v15 + 29))) & 0xE00;
            sub_4E28(0x100000, "  PciePortInstance: %x\n", (*(unsigned __int8 *)(v15 + 29) >> 4) & 7);
            *(_DWORD *)(v55 + 4 * v22) ^= (*(_DWORD *)(v55 + 4 * v22) ^ (*(unsigned __int8 *)(v18 + 10) << 8)) & 0x100;
            sub_4E28(0x100000, "  DieID: %x\n", *(unsigned __int8 *)(v18 + 10));
            *(_DWORD *)(v55 + 4 * v22) ^= (*(_DWORD *)(v55 + 4 * v22)
                                         ^ (*(unsigned __int8 *)(v15 + 35) << 15))
                                        & 0xF8000;
            sub_4E28(0x100000, "  LogicalBridgeId: %x\n", *(unsigned __int8 *)(v15 + 35));
            v10 = v52[0];
            v3 = a1;
          }
          else
          {
            while ( *(_WORD *)(v15 + 8) != 0 )
            {
              v15 += *(unsigned __int16 *)(v15 + 8);
              if ( (*(_DWORD *)v15 & 0x800000) != 0 )
                goto LABEL_26;
            }
          }
        }
LABEL_50:
        v26 = *(_DWORD *)v5;
        v27 = (_DWORD *)v5;
        v5 += 20;
        if ( v26 < 0 )
          v5 = 0;
      }
      while ( v5 != 0 );
      if ( v10 != 0 )
      {
        if ( *v27 != 0x80000000 )
          sub_4E28(0x100000, aFailHotplugDes, v8, v9);
        LOBYTE(v9) = 8;
        LOBYTE(v8) = 3;
        sub_4BE8(v55, 1152, v8, v9);
        sub_320(v50, 0x18u, 0);
        v28 = sub_4958();
        v29 = (*(unsigned __int8 (__fastcall **)(__int64))(v28 + 8))(781);
        LODWORD(v50[0]) = v29;
        sub_4E28(0x100000, "  HotplugI2cAddress: %x\n", v29);
        v30 = (int *)(v12 + 14);
        v54 = *(_DWORD *)(v12 + 14);
        sub_4E28(0x2000000, aNbiosmuservice);
        v31 = sub_65C0(&v54, 26, v50);
        if ( v31 != 1 )
          goto LABEL_57;
        sub_320(v50, 0x18u, 0);
        v32 = (v29 + 1) | 0x100;
        LODWORD(v50[0]) = v32;
        sub_4E28(0x100000, "  HotplugI2cAddress: %x\n", v32);
        v54 = *v30;
        sub_4E28(0x2000000, aNbiosmuservice);
        v31 = sub_65C0(&v54, 26, v50);
        if ( v31 != 1 )
          goto LABEL_57;
        sub_320(v50, 0x18u, 0);
        v33 = (unsigned __int8)(v32 + 1) | 0x200;
        LODWORD(v50[0]) = v33;
        sub_4E28(0x100000, "  HotplugI2cAddress: %x\n", v33);
        v54 = *v30;
        sub_4E28(0x2000000, aNbiosmuservice);
        v31 = sub_65C0(&v54, 26, v50);
        if ( v31 != 1 )
          goto LABEL_57;
        sub_320(v50, 0x18u, 0);
        LODWORD(v50[0]) = (v33 + 1) | 0x300;
        sub_4E28(0x100000, "  HotplugI2cAddress: %x\n", LODWORD(v50[0]));
        v54 = *v30;
        sub_4E28(0x2000000, aNbiosmuservice);
        v31 = sub_65C0(&v54, 26, v50);
        if ( v31 == 1 )
        {
          LOBYTE(v34) = -1;
          do
          {
            if ( (_BYTE)v34 != *(_BYTE *)(v12 + 10) )
            {
              v50[0] = v55;
              v54 = *(_DWORD *)(v12 + 14);
              sub_4E28(0x2000000, aNbiosmuservice);
              v35 = sub_65C0(&v54, 71, v50);
              if ( v35 != 1 )
              {
                sub_4E28(0x100000, aSmcMsgSetbiosd, v35);
                return 0x8000000000000002uLL;
              }
              sub_320(v50, 0x18u, 0);
              v54 = *(_DWORD *)(v12 + 14);
              sub_4E28(0x2000000, aNbiosmuservice);
              v36 = sub_65C0(&v54, 18, v50);
              if ( v36 != 1 )
              {
                sub_4E28(0x100000, aSmcMsgTransfer, v36);
                return 0x8000000000000002uLL;
              }
            }
            LOBYTE(v34) = *(_BYTE *)(v12 + 10);
            if ( (*(_DWORD *)v12 & 0x20000000) != 0 )
              break;
            v12 += *(unsigned __int16 *)(v12 + 6);
          }
          while ( v12 != 0 );
          sub_651C(v34, sub_3CC0, v52, v3);
          v37 = 1000;
          v38 = sub_64F4(v3);
          sub_4D00((unsigned __int8)(*(_DWORD *)(v38 + 14) >> 20), 286786696, &v54);
          v39 = v54;
          do
          {
            sub_4D00((unsigned __int8)(*(_DWORD *)(v38 + 14) >> 20), 286786696, &v54);
            --v37;
          }
          while ( v37 != 0 && (unsigned int)(v54 - v39) < 0x186A0 );
          sub_320(v50, 0x18u, 0);
          v40 = sub_491C();
          if ( (*(unsigned __int8 (__fastcall **)(void *, __int64))(v40 + 8))(&unk_7270, 327846) != 0 )
            LODWORD(v50[0]) |= 1u;
          v41 = sub_491C();
          if ( (*(unsigned __int8 (__fastcall **)(void *, __int64))(v41 + 8))(&unk_7270, 327854) != 0 )
            LODWORD(v50[0]) |= 0x80u;
          v54 = *v30;
          sub_4E28(0x2000000, aNbiosmuservice);
          v42 = sub_65C0(&v54, 29, v50);
          if ( v42 != 1 )
          {
            sub_4E28(0x100000, aBiossmcMsgSeth, v42);
            return 0x8000000000000002uLL;
          }
          sub_320(v50, 0x18u, 0);
          v43 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v43 + 8))(632) != 0 )
            v4 = 16;
          v44 = sub_491C();
          if ( (*(unsigned __int8 (__fastcall **)(void *, __int64))(v44 + 8))(&unk_7270, 327841) == 3 )
            v4 |= 0x20u;
          v45 = sub_491C();
          if ( (*(unsigned __int8 (__fastcall **)(void *, __int64))(v45 + 8))(&unk_7270, 327847) == 1 )
            v4 |= 0x40u;
          v46 = sub_4958();
          LODWORD(v50[0]) = v4 | (*(__int64 (__fastcall **)(__int64))(v46 + 8))(782) & 0xF;
          v54 = *v30;
          sub_4E28(0x2000000, aNbiosmuservice);
          v47 = sub_65C0(&v54, 24, v50);
          if ( v47 == 1 )
          {
            sub_651C(v48, sub_3960, v52, v3);
            sub_4E28(0x100000, "%a Exit Status = %d\n", v49, v51);
            return v51;
          }
          sub_4E28(0x100000, aSmcMsgEnableho, v47);
        }
        else
        {
LABEL_57:
          sub_4E28(0x100000, aSmcMsgSeti2cbu, v31);
        }
        return 0x8000000000000002uLL;
      }
    }
    sub_4E28(0x100000, aServerhotplugi_1);
    (*(void (__fastcall **)(__int64))(qword_A2A0 + 72))(v55);
  }
  else
  {
    sub_4E28(0x100000, aServerhotplugi_0);
  }
  return 0;
}
