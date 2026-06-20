/* 
 * This program attaches to the process whose PID is provided
 * in argv[1] to trace it. The implementation herein was largely
 * based on the analogous program found in [1].
 * 
 * References:
 *
 * [1] https://www.systemshardening.com/articles/linux/linux-ptrace-yama-hardening/
 * [2] https://www.man7.org/linux/man-pages/man2/ptrace.2.html
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/user.h> // struct user_regs_struct
#include <sys/wait.h> // waitpid()

int main(int argc, char *argv[])
{
	pid_t pid; // Used to read argv[1] (target's PID)
	/*
	 * unsigned long is the standard type for representing
	 * memory address in the Linux kernel.
	 */
	unsigned long sp, // Target's stack pointer
		      off; // Memory offset (B)
	struct user_regs_struct regs; // Target's registers
	int i; // Counter of memory words
	long word; // This assumes a 64-bit system where word = 8 B

	pid = atoi(argv[1]);
	printf("Target PID: %d (0x%x)\n", pid, pid);

	/*
	 * Try to attach to target process for tracing.
	 * Bear in mind that this sends SIGSTOP to target 
	 * process, but the tracee is not guaranteed to 
	 * stop by the completion of the call, hence the 
	 * need for waitpid() [2].
	 */
	if (ptrace(PTRACE_ATTACH, pid, NULL, NULL) == -1) {
		printf("Error: failed to attach to %d", pid);
		return -1; // PTRACE_ATTACH returns -1 on failure [2]
	}
	waitpid(pid, NULL, 0);

	/*
	 * Get the address of the target process' stack pointer.
	 */
    	ptrace(PTRACE_GETREGS, pid, NULL, &regs);
    	sp = regs.rsp;

	/*
	 * Read 64 words from the target process' memory space
	 * starting from sp.
	 */
	for (i = 0; i < 64; ++i) {
		off = sp + i * 8; // Compute offset in B
		word = ptrace(PTRACE_PEEKDATA, pid,
			      (void *) off, NULL);
		printf("%016lx: %016lx\n", off, word);
	}

	/*
	 * Detach from target process.
	 */
	ptrace(PTRACE_DETACH, pid, NULL, NULL);

	return 0;
}