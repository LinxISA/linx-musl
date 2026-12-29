#include <features.h>
#include "libc.h"

#define START "_start"

#include "crt_arch.h"

#if defined(__linx)
#include "pto_startup.h"
#endif

int main();
weak void _init();
weak void _fini();
int __libc_start_main(int (*)(), int, char **,
	void (*)(), void(*)(), void(*)());

hidden void _start_c(long *p)
{
#if defined(__linx)
	if (__builtin_linx_get_thread_idx() != 0) __pto_startup_fault();
#endif
	int argc = p[0];
	char **argv = (void *)(p+1);
	__libc_start_main(main, argc, argv, _init, _fini, 0);
}
