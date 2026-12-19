unsigned __int64 __fastcall sub_F28(
        _BYTE *a1,
        unsigned __int64 a2,
        __int16 a3,
        unsigned __int8 *a4,
        unsigned __int16 *a5)
{
  unsigned __int8 *v5; // r13
  __int64 v6; // r14
  unsigned __int64 v7; // r12
  __int64 v8; // r8
  __int64 v10; // rsi
  int v11; // r11d
  unsigned __int64 v12; // rax
  __int64 v13; // r8
  __int64 v14; // r10
  unsigned int v15; // r11d
  unsigned __int64 v16; // r9
  unsigned __int64 v17; // rax
  unsigned __int64 v18; // r9
  unsigned __int64 v19; // r15
  _BYTE *v20; // r9
  __int64 i; // rax
  __int64 v22; // rcx
  unsigned __int8 *v23; // rdx
  unsigned __int8 *v24; // r8
  unsigned __int64 v25; // r11
  unsigned __int64 v26; // r15
  char v27; // di
  char *v28; // rbx
  unsigned __int16 *v29; // r9
  unsigned __int8 *v30; // rdx
  int v31; // eax
  unsigned __int64 v32; // rcx
  unsigned __int64 v33; // rax
  int v34; // eax
  unsigned __int8 *v35; // rdx
  unsigned __int64 v36; // rcx
  unsigned __int64 v37; // rcx
  unsigned __int64 v38; // rcx
  unsigned __int64 v39; // rcx
  unsigned __int64 v40; // rcx
  unsigned __int64 v41; // rcx
  int v42; // eax
  int v43; // eax
  unsigned __int64 v44; // r15
  unsigned __int64 v45; // rcx
  unsigned __int64 v46; // rcx
  unsigned __int64 v47; // rcx
  unsigned __int64 v48; // rcx
  unsigned __int64 v49; // rcx
  unsigned __int16 *v50; // r9
  unsigned __int64 v51; // rcx
  __int64 v52; // rax
  __int64 v53; // rbx
  __int64 v54; // rcx
  char v55; // si
  bool v56; // r10
  unsigned int v57; // r9d
  unsigned __int64 v58; // r8
  _BYTE *v59; // r11
  unsigned __int64 v60; // rtt
  unsigned __int64 v61; // rdx
  int v62; // eax
  __int64 v63; // rsi
  _BYTE *j; // r8
  __int64 v65; // r10
  unsigned __int64 v66; // r9
  __int64 v67; // r15
  unsigned __int64 v68; // rdx
  _BYTE *v69; // rax
  unsigned __int64 v70; // r10
  __int64 k; // rcx
  __int64 v72; // r8
  __int64 v73; // r11
  __int64 v74; // rdi
  __int64 v75; // r8
  __int64 v76; // r10
  _BYTE *v77; // rax
  __int64 v78; // rcx
  unsigned __int64 v79; // rax
  unsigned __int64 v80; // r8
  unsigned __int64 v81; // rdx
  unsigned __int64 v82; // r15
  __int64 v83; // r13
  __int16 v84; // cx
  unsigned __int64 v85; // rax
  __int64 m; // rdx
  __int64 n; // rax
  bool v88; // zf
  int v89; // eax
  unsigned __int64 v90; // rcx
  __int64 v91; // rdx
  _BYTE *v92; // rax
  unsigned __int64 v93; // [rsp+80h] [rbp-80h]
  __int64 v94; // [rsp+88h] [rbp-78h]
  unsigned int v95; // [rsp+90h] [rbp-70h]
  char v96; // [rsp+94h] [rbp-6Ch]
  unsigned __int64 v97; // [rsp+98h] [rbp-68h]
  __int64 v98; // [rsp+A0h] [rbp-60h]
  unsigned __int64 v99; // [rsp+A0h] [rbp-60h]
  unsigned __int64 v100; // [rsp+B0h] [rbp-50h] BYREF
  unsigned __int64 v101; // [rsp+B8h] [rbp-48h]
  unsigned __int64 v102; // [rsp+C0h] [rbp-40h]
  __int64 v103; // [rsp+C8h] [rbp-38h]
  __int64 v104; // [rsp+D0h] [rbp-30h] BYREF
  __int64 v105; // [rsp+D8h] [rbp-28h]
  unsigned __int64 v106; // [rsp+E0h] [rbp-20h]
  _BYTE v107[40]; // [rsp+E8h] [rbp-18h] BYREF
  __int64 v108; // [rsp+110h] [rbp+10h]
  bool v109; // [rsp+168h] [rbp+68h]
  __int16 v110; // [rsp+170h] [rbp+70h]
  unsigned __int8 *v111; // [rsp+178h] [rbp+78h]

  v111 = a4;
  v5 = a4;
  LOWORD(v6) = a3;
  v7 = (unsigned __int64)a1;
  if ( a2 != 0 )
  {
    v8 = a3 & 0x2000;
    if ( (_DWORD)v8 == 0 && a1 == nullptr )
      return 0;
  }
  else
  {
    v8 = a3 & 0x2000;
    if ( (_DWORD)v8 == 0 )
      goto LABEL_7;
  }
  if ( a4 == nullptr )
    return 0;
LABEL_7:
  v10 = 2;
  if ( (v6 & 0x40) != 0 )
  {
    if ( a2 > 0x5F5E100 )
      return 0;
    v11 = 2;
  }
  else
  {
    if ( a2 > 0x5F5E100 )
      return 0;
    v11 = 1;
  }
  v95 = v11;
  if ( (v6 & 0x100) != 0 )
  {
    v12 = sub_26A0(a4, a2, v8, 100000000);
    if ( v12 > v16 )
      return 0;
    v103 = 0xFFFF;
  }
  else
  {
    v17 = sub_26CC(a4, a2, v8, 100000000);
    if ( v17 > v18 )
      return 0;
    v10 = 1;
    v103 = 255;
  }
  v105 = v10;
  if ( v13 == 0 )
  {
    if ( v14 != 0 )
      goto LABEL_20;
    return 0;
  }
  v7 &= -(__int64)(v14 != 0);
LABEL_20:
  v106 = 0;
  v19 = 0;
  v20 = nullptr;
  v94 = 0;
  v93 = 0;
  if ( v7 != 0 )
  {
    v106 = v7;
    v20 = (_BYTE *)(v7 + v15 * (v14 - 1));
    v93 = (unsigned __int64)v20;
  }
  if ( v10 == 1 )
    LODWORD(i) = 0;
  else
    LODWORD(i) = (char)v5[1] << 8;
  v22 = *v5;
  for ( i = (int)i; ; i = *v5 )
  {
    v90 = v103 & (i | v22);
    v100 = v90;
    if ( v90 == 0 )
      break;
    v23 = v5;
    v24 = v5;
    if ( v7 != 0 && v7 >= (unsigned __int64)v20 )
      break;
    v101 = 0;
    v25 = 0;
    v102 = 0;
    v6 &= 0x2140u;
    v98 = 1;
    v26 = 1;
    v110 = v6;
    v27 = 0;
    v96 = 0;
    v109 = false;
    v97 = 0;
    if ( v90 == 10 )
    {
      v5 += v10;
      v28 = asc_3794;
      if ( v10 == 1 )
        v62 = 0;
      else
        v62 = (char)v5[1] << 8;
      v100 = v103 & (*v5 | (unsigned __int64)v62);
      if ( v100 != 13 )
        v5 = v23;
      v111 = v5;
      goto LABEL_159;
    }
    if ( v90 == 13 )
    {
LABEL_82:
      v5 += v10;
      v111 = v5;
      if ( v10 == 1 )
        v42 = 0;
      else
        v42 = (char)v5[1] << 8;
      v100 = v103 & (*v5 | (unsigned __int64)v42);
      if ( v100 == 10 )
      {
        v28 = asc_3794;
      }
      else
      {
        v28 = asc_3798;
        v111 = v24;
        v5 = v24;
      }
      goto LABEL_159;
    }
    if ( v90 != 37 )
      goto LABEL_31;
    v29 = a5;
    while ( 1 )
    {
      while ( 1 )
      {
        v30 = v5;
        v5 += v10;
        v111 = v5;
        v31 = v10 == 1 ? 0 : (char)v5[1] << 8;
        v32 = v103 & (v31 | (unsigned __int64)*v5);
        v100 = v32;
        if ( v32 <= 0x2D )
          break;
        if ( v32 == 46 )
        {
          v6 |= 0x800uLL;
          goto LABEL_69;
        }
        if ( v32 == 48 )
        {
          if ( (v6 & 0x800) == 0 )
          {
            v6 |= 0x20uLL;
            v110 = v6;
          }
          goto LABEL_59;
        }
        if ( v32 <= 0x30 )
          goto LABEL_71;
        if ( v32 <= 0x39 )
        {
LABEL_59:
          v25 = 0;
          do
          {
            if ( v32 > 0x39 )
              break;
            v5 += v10;
            v25 = v32 + 2 * (5 * v25 - 24);
            v34 = v10 == 1 ? 0 : (char)v5[1] << 8;
            v32 = v103 & (v34 | (unsigned __int64)*v5);
          }
          while ( v32 >= 0x30 );
          v97 = v25;
          v5 -= v10;
          if ( (v6 & 0x800) != 0 )
          {
            v26 = v25;
            v98 = v25;
          }
          else
          {
            v6 |= 0x200uLL;
            v101 = v25;
            v110 = v6;
          }
        }
        else
        {
          if ( ((v32 - 76) & 0xFFFFFFFFFFFFFFDFuLL) != 0 )
            goto LABEL_71;
          v6 |= 0x10uLL;
LABEL_69:
          v110 = v6;
        }
      }
      if ( v32 == 45 )
      {
        v6 |= 1uLL;
        goto LABEL_69;
      }
      if ( v32 == 0 )
        break;
      if ( v32 == 32 )
      {
        v6 |= 4uLL;
        goto LABEL_69;
      }
      if ( v32 != 42 )
      {
        if ( v32 == 43 )
        {
          v6 |= 2uLL;
        }
        else
        {
          if ( v32 != 44 )
            goto LABEL_71;
          v6 |= 8uLL;
        }
        goto LABEL_69;
      }
      if ( (v6 & 0x800) != 0 )
      {
        v26 = *(_QWORD *)v29;
        v29 += 4;
        a5 = v29;
        v98 = v26;
      }
      else
      {
        v6 |= 0x200uLL;
        v110 = v6;
        v33 = *(_QWORD *)v29;
        v29 += 4;
        a5 = v29;
        v101 = v33;
      }
    }
    v26 = 0;
    v111 = v30;
    v98 = 0;
    v5 = v30;
LABEL_71:
    v35 = v5;
    v24 = v5;
    if ( v32 > 0x67 )
    {
      v45 = v32 - 112;
      if ( v45 == 0 )
      {
        LOWORD(v6) = v6 & 0xFFC9 | 0x10;
LABEL_119:
        LOWORD(v6) = v6 | 0x20;
        goto LABEL_120;
      }
      v46 = v45 - 2;
      if ( v46 != 0 )
      {
        v47 = v46 - 1;
        if ( v47 == 0 )
        {
LABEL_107:
          LOWORD(v6) = v6 | 0x400;
          v110 = v6;
LABEL_108:
          v28 = *(char **)v29;
          a5 = v29 + 4;
          if ( *(_QWORD *)v29 == 0 )
          {
            LOWORD(v6) = v6 & 0xFBFF;
            v28 = aNullString;
            v110 = v6;
          }
          v26 &= -(__int64)((v6 & 0x800) != 0);
          goto LABEL_159;
        }
        v48 = v47 - 1;
        if ( v48 != 0 )
        {
          v49 = v48 - 1;
          if ( v49 != 0 )
          {
            if ( v49 != 3 )
            {
LABEL_31:
              v28 = (char *)&v100;
LABEL_32:
              LOWORD(v6) = v6 | 0x400;
              v110 = v6;
              goto LABEL_159;
            }
LABEL_120:
            LOWORD(v6) = v6 | 0x80;
          }
          if ( (v6 & 0x80u) == 0LL )
            LOWORD(v6) = v6 & 0xBFFD | 0x4000;
          goto LABEL_123;
        }
        a5 = v29 + 4;
        v50 = *(unsigned __int16 **)v29;
        if ( v50 == nullptr )
        {
          v28 = aNullTime;
          goto LABEL_159;
        }
        sub_1C54(
          v107,
          38,
          0,
          "%02d/%02d/%04d  %02d:%02d",
          *((unsigned __int8 *)v50 + 2),
          *((unsigned __int8 *)v50 + 3),
          *v50,
          *((unsigned __int8 *)v50 + 4),
          *((unsigned __int8 *)v50 + 5));
        v28 = v107;
LABEL_106:
        v25 = v97;
        goto LABEL_159;
      }
      v51 = *(_QWORD *)v29;
      a5 = v29 + 4;
      v28 = v107;
      if ( *(__int64 *)v29 >= 0 )
      {
        if ( v51 <= 5 )
        {
          v53 = 25 * v51;
          v52 = (__int64)aSuccess_0;
          goto LABEL_116;
        }
      }
      else if ( (v51 & 0x7FFFFFFFFFFFFFFFLL) - 1 <= 0x20 )
      {
        v52 = 21 * (v51 & 0x7FFFFFFFFFFFFFFFLL);
        v53 = (__int64)aData;
LABEL_116:
        v28 = (char *)(v52 + v53);
        if ( v28 != v107 )
          goto LABEL_159;
      }
      sub_1C54(v107, 38, 0, "%08X", v51);
      goto LABEL_106;
    }
    if ( v32 == 103 )
    {
      a5 = v29 + 4;
      if ( *(_QWORD *)v29 != 0 )
      {
        v44 = *(_QWORD *)v29;
        sub_1C54(
          v107,
          38,
          0,
          "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
          *(_DWORD *)v44,
          *(unsigned __int16 *)(v44 + 4),
          *(unsigned __int16 *)(v44 + 6),
          *(unsigned __int8 *)(v44 + 8),
          *(unsigned __int8 *)(v44 + 9),
          *(unsigned __int8 *)(v44 + 10),
          *(unsigned __int8 *)(v44 + 11),
          *(unsigned __int8 *)(v44 + 12),
          *(unsigned __int8 *)(v44 + 13),
          *(unsigned __int8 *)(v44 + 14),
          *(unsigned __int8 *)(v44 + 15));
        v25 = v97;
        v28 = v107;
        v27 = 0;
      }
      else
      {
        v28 = aNullGuid;
      }
      v26 = v98;
      goto LABEL_159;
    }
    v36 = v32 - 10;
    if ( v36 == 0 )
    {
      v5 += v10;
      v28 = asc_3794;
      v111 = v5;
      if ( v10 == 1 )
        v43 = 0;
      else
        v43 = (char)v5[1] << 8;
      v100 = v103 & (*v5 | (unsigned __int64)v43);
      if ( v100 != 13 )
      {
        v5 = v35;
        v111 = v35;
      }
      goto LABEL_159;
    }
    v37 = v36 - 3;
    if ( v37 == 0 )
      goto LABEL_82;
    v38 = v37 - 70;
    if ( v38 == 0 )
      goto LABEL_107;
    v39 = v38 - 5;
    if ( v39 == 0 )
      goto LABEL_119;
    v40 = v39 - 9;
    if ( v40 == 0 )
      goto LABEL_108;
    v41 = v40 - 2;
    if ( v41 == 0 )
    {
      a5 = v29 + 4;
      v104 = *v29;
      v28 = (char *)&v104;
      goto LABEL_32;
    }
    if ( v41 != 1 )
      goto LABEL_31;
LABEL_123:
    if ( (v6 & 0x10) != 0 )
      v54 = *(_QWORD *)v29;
    else
      v54 = *(int *)v29;
    a5 = v29 + 4;
    v55 = (8 * v6) & 0x20;
    if ( (v6 & 2) != 0 )
      v55 = 43;
    v96 = v55;
    v56 = (v6 & 8) != 0;
    v109 = v56;
    if ( (v6 & 0x80u) == 0LL )
    {
      v57 = 10;
      if ( (v6 & 8) != 0 )
      {
        LOWORD(v6) = v6 & 0xFFDF;
        v26 = 1;
      }
      if ( v54 < 0 && (v6 & 0x4000) == 0 )
      {
        LOWORD(v6) = v6 | 2;
        v96 = 45;
        v54 = -v54;
        goto LABEL_139;
      }
      if ( (v6 & 0x4010) != 0x4000 )
        goto LABEL_139;
LABEL_138:
      v54 = (unsigned int)v54;
      goto LABEL_139;
    }
    v56 = false;
    v57 = 16;
    v109 = false;
    if ( (v6 & 0x10) == 0 && v54 < 0 )
      goto LABEL_138;
LABEL_139:
    v58 = v54;
    v107[0] = 0;
    v59 = v107;
    do
    {
      v60 = v58;
      ++v59;
      v58 /= v57;
      *v59 = byte_3B00[v60 % v57];
    }
    while ( v58 != 0 );
    v25 = v59 - v107;
    v97 = v25;
    if ( v54 == 0 )
    {
      v25 &= -(__int64)(v26 != 0);
      v97 = v25;
    }
    v28 = &v107[v25];
    v61 = 3 - v25 % 3;
    if ( v25 % 3 == 0 )
      v61 = 0;
    v102 = v61;
    if ( v56 && v25 != 0 )
    {
      v25 += (v25 - 1) / 3;
      v61 = v102;
      v97 = v25;
    }
    if ( v96 != 0 )
    {
      v97 = ++v25;
      ++v26;
    }
    LOWORD(v6) = v6 | 0x1000;
    v27 = 1;
    v110 = v6;
    if ( (v6 & 0xA21) == 0x220 )
    {
      v26 = v101;
      v102 = v61;
    }
LABEL_159:
    if ( (v6 & 0x1000) != 0 )
    {
      v63 = (unsigned __int128)-(__int128)__PAIR128__(1, v6 & 0x400) >> 64;
    }
    else
    {
      v25 = 0;
      for ( j = v28 + 1; ; j += ((v6 & 0x400) != 0) + 1 )
      {
        if ( *(j - 1) == 0 )
        {
          v63 = ((v6 & 0x400) != 0) + 1LL;
          if ( (v6 & 0x400) == 0 || *j == 0 )
            break;
        }
        if ( v25 >= v26 )
        {
          v63 = ((v6 & 0x400) != 0) + 1LL;
          if ( (v6 & 0x800) != 0 )
            break;
        }
        v63 = ((v6 & 0x400) != 0) + 1LL;
        if ( (((unsigned __int8)*(j - 1) | (unsigned __int64)((char)*j << 8)) & ((v6 & 0x400) != 0 ? 0xFFFFLL : 255LL)) == 0 )
          break;
        ++v25;
      }
      v97 = v25;
    }
    v65 = v94;
    if ( v26 < v25 )
      v26 = v25;
    v99 = v26;
    v66 = v26;
    v67 = v6 & 0x201;
    v108 = v67;
    if ( v67 != 512 || (v65 = v95 * (v101 - v66) + v94, v94 = v65, (v6 & 0x2000) != 0) )
    {
      v68 = v93;
    }
    else
    {
      v68 = v93;
      if ( v7 != 0 )
      {
        v69 = sub_EF4((_BYTE *)v7, v93, v101 - v66, 32, v95);
        v65 = v94;
        v7 = (unsigned __int64)v69;
        v66 = v99;
      }
    }
    if ( v27 != 0 )
    {
      if ( v96 == 0 || (v94 = v95 + v65, (v6 & 0x2000) != 0) )
      {
        v70 = v93;
      }
      else
      {
        v70 = v93;
        if ( v7 != 0 )
        {
          for ( k = 0; k < 1; ++k )
          {
            if ( v7 >= v93 )
              break;
            *(_BYTE *)v7 = v96;
            if ( v95 != 1 )
              *(_BYTE *)(v7 + 1) = 0;
            v7 += v95;
          }
        }
      }
      v72 = v66 - v25;
      v73 = v95;
      v94 += v95 * v72;
      v74 = v6 & 0x2000;
      if ( (v6 & 0x2000) == 0 && v7 != 0 )
        v7 = (unsigned __int64)sub_EF4((_BYTE *)v7, v70, v72, (unsigned __int16)v74 + 48, v95);
    }
    else
    {
      v75 = v66 - v25;
      v73 = v95;
      v76 = v95 * v75 + v65;
      v94 = v76;
      v74 = v6 & 0x2000;
      if ( (v6 & 0x2000) == 0 && v7 != 0 )
      {
        v77 = sub_EF4((_BYTE *)v7, v68, v75, (unsigned __int16)v74 + 32, v95);
        v76 = v94;
        v7 = (unsigned __int64)v77;
      }
      if ( v96 != 0 )
      {
        v94 = v73 + v76;
        if ( (v6 & 0x2000) == 0 && v7 != 0 )
        {
          v78 = 0;
          v79 = v93;
          do
          {
            if ( v7 >= v79 )
              break;
            *(_BYTE *)v7 = v96;
            if ( v73 != 1 )
            {
              *(_BYTE *)(v7 + 1) = 0;
              v79 = v93;
            }
            v7 += v73;
            ++v78;
          }
          while ( v78 < 1 );
        }
      }
    }
    v80 = v96 != 0;
    if ( v80 < v97 )
    {
      v81 = v93;
      v82 = v102;
      v83 = v94;
      do
      {
        if ( *v28 == 0 && (v63 <= 1 || v28[1] == 0) )
          break;
        v83 += v73;
        v84 = ((v6 & 0x400) != 0 ? -1 : 255) & *(_WORD *)v28;
        if ( v74 == 0 && v7 != 0 )
        {
          v85 = v93;
          for ( m = 0; m < 1; ++m )
          {
            if ( v7 >= v85 )
              break;
            *(_BYTE *)v7 = v84;
            if ( v73 != 1 )
            {
              *(_BYTE *)(v7 + 1) = HIBYTE(v84);
              v85 = v93;
            }
            v7 += v73;
          }
          v81 = v93;
        }
        v28 += v63;
        ++v80;
        if ( v109 && ++v82 == 3 )
        {
          v82 = 0;
          if ( ++v80 >= v97 )
            break;
          v83 += v73;
          if ( v74 == 0 && v7 != 0 )
          {
            for ( n = 0; n < 1; ++n )
            {
              if ( v7 >= v81 )
                break;
              *(_BYTE *)v7 = 44;
              if ( v73 != 1 )
                *(_BYTE *)(v7 + 1) = 0;
              v7 += v73;
            }
          }
        }
      }
      while ( v80 < v97 );
      LOWORD(v6) = v110;
      v67 = v108;
      v94 = v83;
      v5 = v111;
    }
    v88 = v67 == 513;
    v19 = v94;
    if ( v88 )
    {
      v19 = v73 * (v101 - v99) + v94;
      v94 = v19;
      if ( v74 == 0 && v7 != 0 )
        v7 = (unsigned __int64)sub_EF4((_BYTE *)v7, v93, v101 - v99, 32, v73);
    }
    v10 = v105;
    v5 += v105;
    v111 = v5;
    if ( v105 == 1 )
      v89 = 0;
    else
      v89 = (char)v5[1] << 8;
    v20 = (_BYTE *)v93;
    v22 = v89;
  }
  v91 = 0;
  if ( (v6 & 0x2000) != 0 )
    return v19 / v95;
  v92 = (_BYTE *)v7;
  do
  {
    if ( v92 >= &v20[v95] )
      break;
    *v92 = 0;
    if ( v95 != 1 )
      v92[1] = 0;
    v92 += v95;
    ++v91;
  }
  while ( v91 < 1 );
  return (__int64)(v7 - v106) / v95;
}
