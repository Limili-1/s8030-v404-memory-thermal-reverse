__int64 __fastcall sub_3E0(unsigned int a1, _DWORD *a2, _DWORD *a3, _DWORD *a4, _DWORD *a5)
{
  __int64 v11; // [rsp-8h] [rbp-10h]

  v11 = a1;
  __asm { cpuid }
  if ( a4 != nullptr )
    *a4 = _RCX;
  if ( a2 != nullptr )
    *a2 = _RAX;
  if ( a3 != nullptr )
    *a3 = _RBX;
  if ( a5 != nullptr )
    *a5 = _RDX;
  return v11;
}
