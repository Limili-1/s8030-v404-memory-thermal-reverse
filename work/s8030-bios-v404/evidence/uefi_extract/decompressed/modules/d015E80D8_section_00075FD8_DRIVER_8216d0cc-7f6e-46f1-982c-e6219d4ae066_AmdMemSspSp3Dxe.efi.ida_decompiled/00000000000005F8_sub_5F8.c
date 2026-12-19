unsigned __int64 sub_5F8()
{
  __int64 i; // rax
  __int64 v1; // rsi
  __int64 v2; // r15
  __int64 v3; // rdi
  int v4; // r8d
  __int64 v5; // rbx
  int v6; // edx
  unsigned __int16 v7; // r14
  unsigned __int16 v8; // cx
  unsigned __int16 v9; // r12
  __int16 v10; // r13
  unsigned __int16 v11; // bx
  __int64 v12; // rdi
  __int64 v13; // rbx
  int v14; // r8d
  int v15; // edx
  unsigned __int16 v16; // r9
  __int16 v17; // r8
  unsigned __int16 v18; // bx
  __int16 v19; // di
  int v20; // eax
  char v21; // al
  unsigned __int16 v22; // r13
  __int64 v23; // r14
  __int64 v24; // rdi
  __int64 v25; // r12
  __int64 v26; // rcx
  __int16 *v27; // r9
  __int64 v28; // rdx
  unsigned __int16 v29; // ax
  __int64 v30; // rdx
  __int64 v31; // r8
  __int64 v32; // rbx
  int v33; // edx
  __int64 v35; // [rsp+30h] [rbp-89h] BYREF
  __int16 v36; // [rsp+38h] [rbp-81h]
  __int16 v37; // [rsp+3Ah] [rbp-7Fh]
  unsigned __int16 v38; // [rsp+3Ch] [rbp-7Dh]
  __int16 v39; // [rsp+3Eh] [rbp-7Bh]
  __int64 v40; // [rsp+40h] [rbp-79h] BYREF
  __int64 v41; // [rsp+48h] [rbp-71h] BYREF
  char v42; // [rsp+54h] [rbp-65h]
  __int16 v43; // [rsp+55h] [rbp-64h]
  int v44; // [rsp+58h] [rbp-61h]
  __int64 v45; // [rsp+60h] [rbp-59h]
  __int64 v46; // [rsp+68h] [rbp-51h]
  __int64 v47; // [rsp+70h] [rbp-49h]
  __int64 v48; // [rsp+78h] [rbp-41h]
  __int64 v49; // [rsp+80h] [rbp-39h]
  _BYTE v50[128]; // [rsp+90h] [rbp-29h] BYREF
  unsigned __int16 v51; // [rsp+120h] [rbp+67h]
  __int16 v52; // [rsp+128h] [rbp+6Fh]
  __int16 v53; // [rsp+130h] [rbp+77h]

  v35 = 0;
  v40 = 0;
  for ( i = sub_1C78(); ; i += *(unsigned __int16 *)(i + 2) )
  {
    if ( *(_WORD *)i == 0xFFFF )
    {
      i = 0;
    }
    else if ( *(_WORD *)i != 4 )
    {
      continue;
    }
    if ( i == 0 || qword_3040 == *(_QWORD *)(i + 8) && qword_3048 == *(_QWORD *)(i + 16) )
      break;
  }
  v1 = i + 24;
  v48 = i + 24 + *(unsigned __int16 *)(i + 108);
  v49 = i + 24 + *(unsigned __int16 *)(i + 110);
  v45 = i + 24 + *(unsigned __int16 *)(i + 112);
  v46 = i + 24 + *(unsigned __int16 *)(i + 114);
  v47 = i + 24 + *(unsigned __int16 *)(i + 116);
  v2 = sub_1DFC(&qword_3030, 0, &unk_2900, &unk_3060, 0);
  if ( v2 == 0 || sub_4C4(&v35, &v40, 4660) == 0 )
    return 0x8000000000000009uLL;
  sub_340((char *)&v41, 0xFu);
  v3 = v35;
  *(_DWORD *)((char *)&v41 + 2) = 393221;
  HIWORD(v41) = 24608;
  v43 = 24608;
  LOBYTE(v4) = 15;
  v42 = 0;
  sub_1FF8(v35, (unsigned int)&v41, v4, 15, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 8), 0x14u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 12), 0x15u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 16), 0x16u, 1);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 20), 0x17u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 24), 0x18u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 28), 0x19u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 32), 0x1Au, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 36), 0x1Bu, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 40), 0x1Cu, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 44), 0x1Du, 1);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 48), 0x1Eu, 1);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 52), 0x1Fu, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 56), 0x20u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 60), 0x21u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 64), 0x22u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 68), 0x23u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 72), 0x24u, 1);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 76), 0x25u, 0);
  sub_558(v2, v3, (unsigned __int16 *)(v1 + 80), 0x26u, 0);
  v5 = v40;
  sub_23DC(v2, v6, 24576, v3, v40);
  sub_1F6C(v3);
  sub_1F6C(v5);
  v7 = 0;
  v53 = 0;
  if ( *(_BYTE *)(v1 + 4) == 0 )
    return 0;
  while ( 1 )
  {
    LOBYTE(v8) = *(_BYTE *)(v1 + 5);
    v9 = 0;
    v52 = 0;
    if ( (_BYTE)v8 != 0 )
      break;
LABEL_26:
    v53 = ++v7;
    if ( v7 >= *(unsigned __int8 *)(v1 + 4) )
      return 0;
  }
  v10 = v7 != 0 ? 12852 : 8756;
  v37 = v10;
  while ( 1 )
  {
    v11 = v9 + v7 * (unsigned __int8)v8;
    if ( sub_4C4(&v35, &v40, v10) == 0 )
      return 0x8000000000000009uLL;
    v12 = v35;
    sub_558(v2, v35, (unsigned __int16 *)(v45 + 4LL * v11), 0x11u, 0);
    sub_558(v2, v12, (unsigned __int16 *)(v46 + 4LL * v11), 0x12u, 0);
    sub_558(v2, v12, (unsigned __int16 *)(v47 + 4LL * v11), 0x13u, 1);
    v13 = v40;
    LOWORD(v14) = v7 != 0 ? 24608 : 24592;
    sub_23DC(v2, v15, v14, v12, v40);
    sub_1F6C(v12);
    sub_1F6C(v13);
    LOBYTE(v16) = *(_BYTE *)(v1 + 6);
    v17 = v7 != 0 ? 24609 : 24593;
    v39 = v17;
    v51 = 0;
    v18 = 0;
    if ( (_BYTE)v16 != 0 )
    {
      v19 = (v7 != 0 ? 12853 : 8757) - v17;
      v36 = v19;
      do
      {
        v20 = (unsigned __int8)v16 * (unsigned __int16)(v9 + v7 * *(unsigned __int8 *)(v1 + 5));
        LOWORD(v20) = v18 + v20;
        v44 = v20;
        v38 = v17 + v18;
        if ( sub_4C4(&v35, &v40, v17 + v18 + v19) == 0 )
          return 0x8000000000000009uLL;
        v21 = *(_BYTE *)(v1 + 7);
        if ( v21 != 0 )
        {
          v22 = 0;
          v26 = v7;
          v23 = v48;
          v41 = v26;
          v24 = v9;
          v25 = v26;
          LOBYTE(v26) = v21;
          do
          {
            v27 = aAbsent;
            if ( ((*(_WORD *)(v23 + 2 * (v24 + v25 * *(unsigned __int8 *)(v1 + 5))) >> (v22 + v18 * v26)) & 1) != 0 )
              v27 = aPresent;
            sub_EC4(v50, 64, aS, v27);
            v29 = sub_1CE4(v2, v28, v50);
            LOWORD(v30) = (v22 != 0) + 39;
            sub_20B0(v35, v30, v31, v29);
            LOWORD(v26) = *(unsigned __int8 *)(v1 + 7);
            ++v22;
          }
          while ( v22 < (unsigned __int16)v26 );
          v7 = v53;
          v9 = v52;
          v19 = v36;
          v10 = v37;
        }
        sub_558(v2, v35, (unsigned __int16 *)(v49 + 4LL * (unsigned __int16)v44), 0x10u, 0);
        v32 = v40;
        sub_23DC(v2, v33, v38, v35, v40);
        sub_1F6C(v35);
        sub_1F6C(v32);
        v16 = *(unsigned __int8 *)(v1 + 6);
        v18 = v51 + 1;
        v17 = v39;
        v51 = v18;
      }
      while ( v18 < v16 );
    }
    v8 = *(unsigned __int8 *)(v1 + 5);
    v52 = ++v9;
    if ( v9 >= v8 )
      goto LABEL_26;
  }
}
