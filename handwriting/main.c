// russian-handwriting: adds Russian (ru_RU) to xochitl's handwriting
// conversion language list by replacing the Icelandic entry in memory at
// startup. Nothing on disk is modified. If the list isn't recognized, or
// ru_RU is already present, it does nothing.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <link.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/mman.h>
#include "xovi.h"

struct seg { uintptr_t start, end; int prot; };
static struct seg segs[16];
static int nsegs = 0;

// Collect the PT_LOAD segments of the main executable (first dl entry).
static int collect(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size; (void)data;
    for (int i = 0; i < info->dlpi_phnum && nsegs < 16; i++) {
        const ElfW(Phdr) *p = &info->dlpi_phdr[i];
        if (p->p_type != PT_LOAD) continue;
        int prot = 0;
        if (p->p_flags & PF_R) prot |= PROT_READ;
        if (p->p_flags & PF_W) prot |= PROT_WRITE;
        if (p->p_flags & PF_X) prot |= PROT_EXEC;
        segs[nsegs].start = info->dlpi_addr + p->p_vaddr;
        segs[nsegs].end = segs[nsegs].start + p->p_memsz;
        segs[nsegs].prot = prot;
        nsegs++;
    }
    return 1;
}

// Count occurrences of the NUL-delimited string s; return it if unique.
static char *find_unique(const char *s, int *count, int *segidx) {
    char pat[64];
    size_t n = strlen(s);
    pat[0] = 0; memcpy(pat + 1, s, n); pat[n + 1] = 0;
    char *hit = NULL;
    *count = 0;
    for (int i = 0; i < nsegs; i++) {
        char *p = (char *)segs[i].start, *e = (char *)segs[i].end;
        while (p < e) {
            char *f = memmem(p, (size_t)(e - p), pat, n + 2);
            if (!f) break;
            (*count)++; hit = f + 1; *segidx = i;
            p = f + 1;
        }
    }
    return *count == 1 ? hit : NULL;
}

static int write_str(char *dst, const char *src, size_t field, const struct seg *sg) {
    long pg = sysconf(_SC_PAGESIZE);
    uintptr_t a = (uintptr_t)dst & ~(uintptr_t)(pg - 1);
    size_t len = ((uintptr_t)dst + field) - a;
    if (mprotect((void *)a, len, PROT_READ | PROT_WRITE) != 0) return -1;
    memset(dst, 0, field);
    memcpy(dst, src, strlen(src));
    mprotect((void *)a, len, sg->prot);
    return 0;
}

void _xovi_construct(void) {
    char exe[256];
    ssize_t l = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (l <= 0) return;
    exe[l] = 0;
    if (strcmp(exe, "/usr/bin/xochitl") != 0) return;

    dl_iterate_phdr(collect, NULL);
    int c, ci, cn, si, sn;
    find_unique("ru_RU", &c, &si);
    if (c > 0) return;
    char *code = find_unique("is_IS", &ci, &si);
    char *name = find_unique("Icelandic", &cn, &sn);
    if (!code || !name) return;
    if (write_str(code, "ru_RU", 5, &segs[si]) == 0)
        write_str(name, "Russian", 9, &segs[sn]);
}
