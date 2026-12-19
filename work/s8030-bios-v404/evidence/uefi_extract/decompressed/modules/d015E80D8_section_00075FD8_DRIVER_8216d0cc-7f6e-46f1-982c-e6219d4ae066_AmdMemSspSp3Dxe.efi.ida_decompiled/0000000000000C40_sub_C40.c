__int64 __fastcall sub_C40(__int64 a1)
{
  __int64 result; // rax
  unsigned int v3; // ecx
  _DWORD *v4; // rax
  __int64 v5; // rbx
  unsigned int v6; // r14d
  unsigned int v7; // eax
  unsigned int v8; // esi
  int v9; // eax
  int v10; // eax
  int v11; // eax
  const char *v12; // rdx
  char *v13; // r11
  unsigned int *v14; // [rsp+80h] [rbp+18h] BYREF
  __int64 v15; // [rsp+88h] [rbp+20h] BYREF

  result = (*(__int64 (__fastcall **)(void *, _QWORD, __int64 *))(qword_3B48 + 320))(&unk_2FD0, 0, &v15);
  if ( result >= 0 )
  {
    result = (*(__int64 (__fastcall **)(__int64, __int64, unsigned int **))(qword_3B48 + 64))(4, 3076, &v14);
    if ( result >= 0 )
    {
      (*(void (__fastcall **)(unsigned int *, __int64, _QWORD))(qword_3B48 + 360))(v14, 3076, 0);
      (*(void (__fastcall **)(__int64, unsigned int *, _QWORD))(v15 + 16))(v15, v14, 0);
      v3 = 0;
      if ( *v14 != 0 )
      {
        v4 = v14 + 2;
        while ( *v4 != 67185152 )
        {
          ++v3;
          v4 += 6;
          if ( v3 >= *v14 )
            goto LABEL_23;
        }
        sub_E74(0x4000000000000LL, aDumpPostPackag);
        v5 = 0;
        if ( *v14 != 0 )
        {
          while ( v14[6 * v5 + 2] != 67185152 )
          {
LABEL_22:
            v5 = (unsigned int)(v5 + 1);
            if ( (unsigned int)v5 >= *v14 )
              goto LABEL_23;
          }
          v6 = v14[6 * v5 + 3];
          v7 = v14[6 * v5 + 4];
          v8 = v7 & 0xFFFFFF;
          v9 = (v7 >> 25) & 3;
          if ( v9 != 0 )
          {
            v10 = v9 - 1;
            if ( v10 != 0 )
            {
              v11 = v10 - 1;
              if ( v11 != 0 )
              {
                if ( v11 != 1 )
                {
LABEL_19:
                  v13 = aFail;
                  if ( (v14[6 * v5 + 4] & 0x1000000) != 0 )
                    v13 = aSuccess;
                  sub_E74(
                    0x4000000000000LL,
                    "Repair Socket %d Channel %d ChipsetSelect %d RankMultiplier %d TargetDevice %d Bank %d Row %d : %a\n",
                    (v8 >> 18) & 7,
                    (v8 >> 21) & 7,
                    (v6 >> 13) & 3,
                    (unsigned __int8)v6 >> 5,
                    v6 >> 27,
                    v6 & 0x1F,
                    v8 & 0x3FFFF,
                    *(double *)&v13);
                  goto LABEL_22;
                }
                v12 = aAmdPmuBistTest;
              }
              else
              {
                v12 = aVendorSpecific;
              }
            }
            else
            {
              v12 = aVendorSpecific_0;
            }
          }
          else
          {
            v12 = aAmdBasicTest;
          }
          sub_E74(0x4000000000000LL, v12);
          goto LABEL_19;
        }
      }
LABEL_23:
      if ( a1 != 0 )
        (*(void (__fastcall **)(__int64))(qword_3B48 + 112))(a1);
      return (*(__int64 (__fastcall **)(unsigned int *))(qword_3B48 + 72))(v14);
    }
  }
  return result;
}
