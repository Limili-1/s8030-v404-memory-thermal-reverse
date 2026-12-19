__int64 __fastcall sub_31B8(__int64 a1, int a2, int a3, _QWORD *a4, _QWORD *a5, _QWORD *a6, _QWORD *a7)
{
  double v7; // xmm2_8
  int v11; // r9d
  double v12; // xmm2_8
  _QWORD *v13; // r8
  char *v14; // rcx
  _QWORD *v15; // r10
  unsigned int v16; // eax
  _QWORD *v17; // r9
  unsigned int v18; // edx
  unsigned int v19; // edx
  char *v20; // rcx
  unsigned int v21; // edx
  char *v22; // rcx
  char *v23; // rcx
  char v25[48]; // [rsp+30h] [rbp-1D8h] BYREF
  char v26; // [rsp+60h] [rbp-1A8h] BYREF
  char v27; // [rsp+61h] [rbp-1A7h] BYREF
  char v28; // [rsp+62h] [rbp-1A6h] BYREF
  char v29; // [rsp+63h] [rbp-1A5h] BYREF
  char *v30; // [rsp+218h] [rbp+10h] BYREF

  sub_4E28(0x4000000000000LL, "%a Entry\n", v7);
  sub_62D0(3, 3, a3 | (a2 << 8), v11, (__int64)&v30);
  if ( v25 != v30 )
    sub_340(v25, v30, 0x1C8u);
  v13 = a5;
  v14 = &v26;
  v15 = a6;
  v16 = 0;
  v17 = a7;
  v18 = 0;
  *a4 = 0;
  *v13 = 0;
  *v15 = 0;
  *v17 = 0;
  do
  {
    if ( *v14 == -1 )
      break;
    ++*a4;
    ++v18;
    v14 += 51;
  }
  while ( v18 < 8 );
  v19 = 0;
  v20 = &v27;
  do
  {
    if ( *v20 == -1 )
      break;
    ++*v13;
    ++v19;
    v20 += 25;
  }
  while ( v19 < 2 );
  v21 = 0;
  v22 = &v28;
  do
  {
    if ( *v22 == -1 )
      break;
    ++*v15;
    ++v21;
    v22 += 3;
  }
  while ( v21 < 8 );
  v23 = &v29;
  do
  {
    if ( *v23 != 1 )
      break;
    ++*v17;
    ++v16;
    ++v23;
  }
  while ( v16 < 2 );
  sub_4E28(0x4000000000000LL, "%a Exit\n", v12);
  return 0;
}
