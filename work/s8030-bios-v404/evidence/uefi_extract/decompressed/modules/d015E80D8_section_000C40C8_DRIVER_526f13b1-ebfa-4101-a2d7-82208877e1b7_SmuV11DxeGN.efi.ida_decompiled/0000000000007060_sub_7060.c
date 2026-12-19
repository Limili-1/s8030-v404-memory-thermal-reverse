__int16 sub_7060()
{
  unsigned __int64 v0; // kr00_8

  v0 = __getcallerseflags();
  _RAX = 3133984779LL;
  __asm { cpuid }
  __writeeflags(v0);
  return 0;
}
