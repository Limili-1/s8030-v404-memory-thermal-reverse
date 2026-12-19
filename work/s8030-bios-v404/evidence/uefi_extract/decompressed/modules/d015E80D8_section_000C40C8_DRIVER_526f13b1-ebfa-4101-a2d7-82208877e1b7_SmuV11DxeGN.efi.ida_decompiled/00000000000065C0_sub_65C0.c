__int64 __fastcall sub_65C0(int *a1, int a2, _WORD *a3, int a4)
{
  unsigned int v7; // ebx
  __int64 v8; // r9
  __int64 v9; // rdx
  int v10; // edx
  __int64 v11; // rcx
  int v13; // [rsp+90h] [rbp+48h] BYREF
  int v14; // [rsp+98h] [rbp+50h] BYREF
  int v15; // [rsp+A0h] [rbp+58h] BYREF
  unsigned int v16; // [rsp+A8h] [rbp+60h] BYREF

  v14 = a2;
  v13 = -1;
  sub_4E28(0x2000000, "  Service Request 0x%x\n", a2);
  sub_4E28(
    0x2000000,
    "  Service Request Argument 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x\n",
    *(_DWORD *)a3,
    *((_DWORD *)a3 + 1),
    *((_DWORD *)a3 + 2),
    *((_DWORD *)a3 + 3),
    *((_DWORD *)a3 + 4),
    *((_DWORD *)a3 + 5));
  v7 = 3;
  sub_4B30(*a1 | 0xB8, 61932924, 3u, (__int16 *)&v16);
  v16 = 0;
  if ( a4 == 1 )
    v7 = 131;
  sub_4B8C(*a1 | 0xB8, 61932924, v7, &v16);
  sub_4B8C(*a1 | 0xB8, 61934020, v7, a3);
  sub_4B8C(*a1 | 0xB8, 61934024, v7, a3 + 2);
  sub_4B8C(*a1 | 0xB8, 61934028, v7, a3 + 4);
  sub_4B8C(*a1 | 0xB8, 61934032, v7, a3 + 6);
  sub_4B8C(*a1 | 0xB8, 61934036, v7, a3 + 8);
  sub_4B8C(*a1 | 0xB8, 61934040, v7, a3 + 10);
  sub_4B8C(*a1 | 0xB8, 61932848, v7, &v14);
  do
  {
    sub_4B30(*a1 | 0xB8, 61932924, 3u, (__int16 *)&v16);
    sub_4E28(0x2000000, "Poll SMU Message Response until non-zero!! Current SMU Message Response 0x%x\n", v16);
  }
  while ( v16 == 0 );
  sub_4E28(0x2000000, aAfterSmuMessag);
  if ( a4 != 0 )
  {
    v9 = *a1 & 0xFFFFF47;
    v15 = 61932924;
    sub_5078(3, qword_A2E0 + (v9 | 0xB8), (__int64)&v15, v8);
    v10 = *a1;
    v13 = -1;
    sub_50F0(v11, qword_A2E0 + (v10 & 0xFFFFF43 | 0xBCLL), (__int64)&v16, (__int64)&v13);
  }
  while ( v16 == 252 )
    sub_4E28(0x100000, aSmuAssertAcces);
  sub_4B30(*a1 | 0xB8, 61934020, 3u, a3);
  sub_4B30(*a1 | 0xB8, 61934024, 3u, a3 + 2);
  sub_4B30(*a1 | 0xB8, 61934028, 3u, a3 + 4);
  sub_4B30(*a1 | 0xB8, 61934032, 3u, a3 + 6);
  sub_4B30(*a1 | 0xB8, 61934036, 3u, a3 + 8);
  sub_4B30(*a1 | 0xB8, 61934040, 3u, a3 + 10);
  sub_4E28(0x2000000, aNbiosmuservice_1);
  return v16;
}
