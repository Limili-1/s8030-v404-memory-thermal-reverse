int *sub_5A2C()
{
  int v0; // ecx
  int *v1; // rax
  int v2; // ecx
  __int64 v3; // r8
  __int64 v4; // rdx
  int *v5; // rdx

  v0 = sub_4F40();
  if ( v0 == 4 )
  {
    v1 = (int *)&unk_9870;
  }
  else
  {
    v1 = (int *)&unk_9CC0;
    if ( v0 != 128 )
      v1 = (int *)&unk_9B30;
  }
  v2 = *v1;
  v3 = 0;
  v4 = 0;
  while ( v2 < 11 && v2 != 5 )
  {
    ++v4;
    v2 = v1[5 * v4];
  }
  v5 = &v1[5 * v4];
  if ( *v5 == 5 )
    return v5;
  return (int *)v3;
}
