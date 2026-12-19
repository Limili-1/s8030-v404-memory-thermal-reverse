__int64 __fastcall sub_6BAC(__int64 a1, __int64 a2, __int64 a3)
{
  __int64 v5; // rax
  unsigned int v6; // ebx
  __int64 v7; // r8
  __int64 v8; // r9
  __int64 v9; // r8
  __int64 v10; // r9
  __int64 v11; // r8
  __int64 v12; // r9
  __int64 v13; // r8
  __int64 v14; // r9
  __int64 v15; // r8
  __int64 v16; // r9
  __int64 v17; // r8
  __int64 v18; // r9
  __int64 v19; // r8
  __int64 v20; // r9
  __int64 v21; // r8
  __int64 v22; // r9
  __int64 v23; // rax
  unsigned int i; // ebx
  __int64 v25; // r8
  __int64 v26; // r9
  unsigned __int8 v27; // cl
  int v28; // r8d
  char *v29; // r10
  __int64 v30; // r8
  __int64 v31; // r9
  __int64 v32; // r8
  __int64 v33; // r9
  __int64 v34; // rax
  __int64 v35; // r8
  __int64 v36; // r9
  __int64 v37; // rbx
  __int64 v38; // rax
  __int64 v39; // rdx
  __int64 v40; // rax
  __int64 v41; // rdx
  __int64 v43; // [rsp+78h] [rbp+28h] BYREF

  v5 = sub_4958();
  v6 = (*(__int64 (__fastcall **)(__int64))(v5 + 24))(298);
  if ( (unsigned int)sub_6984(53567, &v43, v7, v8) == 0 && v43 != 15 )
  {
    v6 &= ~0x80000u;
    if ( v43 == 1 )
      v6 |= 0x80000u;
  }
  if ( (unsigned int)sub_6984(53569, &v43, v9, v10) == 0 && v43 != 15 )
  {
    v6 &= ~0x400000u;
    if ( v43 == 1 )
      v6 |= 0x400000u;
  }
  if ( (unsigned int)sub_6984(53571, &v43, v11, v12) == 0 && v43 != 15 )
  {
    v6 &= ~0x8000000u;
    if ( v43 == 1 )
      v6 |= 0x8000000u;
  }
  if ( (unsigned int)sub_6984(53572, &v43, v13, v14) == 0 && v43 != 15 )
  {
    v6 &= ~0x800u;
    if ( v43 == 1 )
      v6 |= 0x800u;
  }
  sub_4994(298, v6);
  sub_4E28(0x100000, "PcdSmuFeatureControlDefines(0x%08x)\n", v6);
  if ( (unsigned int)sub_6984(53555, &v43, v15, v16) == 0 )
  {
    if ( v43 != 0 )
    {
      if ( v43 == 1 )
        *(_BYTE *)(a3 + 62) = 100;
    }
    else
    {
      *(_BYTE *)(a3 + 62) = 0;
    }
  }
  if ( (unsigned int)sub_6984(53580, &v43, v17, v18) == 0 && v43 == 1 )
  {
    if ( (unsigned int)sub_6984(53581, &v43, v19, v20) == 0 )
      *(_DWORD *)(a3 + 12) = v43;
    if ( (unsigned int)sub_6984(53582, &v43, v21, v22) == 0 )
      *(_DWORD *)(a3 + 32) = v43;
  }
  sub_4E28(0x100000, aLclkFrequencyC);
  v23 = sub_4958();
  for ( i = (*(__int64 (__fastcall **)(__int64))(v23 + 24))(393); a2 != 0; a2 += *(unsigned __int16 *)(a2 + 6) )
  {
    v27 = 0;
    while ( *(_BYTE *)(a2 + 10) != *((_BYTE *)&unk_7A50 + 4 * v27)
         || *(_BYTE *)(a2 + 12) != *((_BYTE *)&unk_7A50 + 4 * v27 + 1) )
    {
      if ( ++v27 >= 8u )
        goto LABEL_37;
    }
    if ( (unsigned int)sub_6984(*((_WORD *)&unk_7A50 + 2 * v27 + 1), &v43, v25, v26) == 0 && v43 != 15 )
      i = ((v43 & 0xF) << (4 * (*(_BYTE *)(a2 + 12) + 4 * *(_BYTE *)(a2 + 10))))
        | ~(15 << (4 * (*(_BYTE *)(a2 + 12) + 4 * *(_BYTE *)(a2 + 10)))) & i;
LABEL_37:
    v28 = ((unsigned __int16)(i >> (16 * *(_BYTE *)(a2 + 10))) >> (4 * *(_BYTE *)(a2 + 12))) & 0xF;
    if ( v28 == 15 )
    {
      v29 = aAuto;
    }
    else
    {
      v29 = aUnknown;
      if ( v28 == 2 )
        v29 = a593mhz;
    }
    sub_4E28(
      0x100000,
      "Socket%x RootComplex 0x%02X (NBIO%x) LclkFreq=%a, PCD(BitField[%d:%d]=%x)\n",
      *(unsigned __int8 *)(a2 + 10),
      (unsigned __int8)(*(_DWORD *)(a2 + 14) >> 20),
      *(unsigned __int8 *)(a2 + 12),
      *(double *)&v29,
      4 * (*(unsigned __int8 *)(a2 + 12) + 4 * *(unsigned __int8 *)(a2 + 10)) + 3,
      4 * (*(unsigned __int8 *)(a2 + 12) + 4 * *(unsigned __int8 *)(a2 + 10)),
      v28);
    if ( (*(_DWORD *)a2 & 0x20000000) != 0 )
      break;
  }
  sub_4E28(0x100000, "-- PcdAmdNbioLclkDpmLevel = 0x%08x --\n", i);
  sub_4994(393, i);
  if ( (unsigned int)sub_6984(53524, &v43, v30, v31) == 0
    && v43 != 15
    && (unsigned int)sub_6984(53525, &v43, v32, v33) == 0
    && v43 != 0xFFFF )
  {
    v34 = sub_4958();
    (*(void (__fastcall **)(__int64, _QWORD))(v34 + 128))(408, (unsigned __int16)v43);
    if ( (unsigned int)sub_6984(53526, &v43, v35, v36) == 0 )
    {
      v37 = v43;
      if ( v43 != 15 )
      {
        v38 = sub_4958();
        LOBYTE(v39) = v37 != 0;
        (*(void (__fastcall **)(__int64, __int64))(v38 + 160))(361, v39);
      }
    }
  }
  if ( (unsigned int)sub_6984(53570, &v43, v32, v33) == 0 && v43 != 15 )
  {
    v40 = sub_4958();
    LOBYTE(v41) = v43;
    (*(void (__fastcall **)(__int64, __int64))(v40 + 120))(776, v41);
  }
  return 0;
}
